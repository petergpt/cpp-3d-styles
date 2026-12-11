"""Run from the checkout root with python3 -m unittest discover -s tests."""

import contextlib
import json
from pathlib import Path
import re
import subprocess
import sys
import tempfile
import unittest
import zipfile

ROOT = Path(__file__).resolve().parents[1]
SKILL = ROOT / "skills/code-to-video-cpp"
sys.path.insert(0, str(SKILL / "scripts"))
sys.path.insert(0, str(ROOT / "tools"))
import styles
import build_viewer
import index


def cli(*args, expect=0, cwd=ROOT):
    r = subprocess.run(
        [sys.executable, "-B", ROOT / "styles.py", *args], cwd=cwd, capture_output=True, text=True
    )
    if r.returncode != expect:
        raise AssertionError(r.stderr or f"Unexpected status {r.returncode}")
    return r.stdout


class StyleLibrary(unittest.TestCase):
    def test_routes_and_bounds(self):
        self.assertEqual(
            [426, 300, 50],
            [row["n"] for row in json.loads(cli("find", "paper theatre lamp", "--json"))],
        )
        for words in ["rain soaked neon reflections", "paper theatre", "light dancing under water"]:
            suggestions = cli("find", words)
            self.assertLessEqual(len(suggestions.splitlines()), 3)
            self.assertLess(len(suggestions), 1200)
        self.assertIn("#503", cli("find", "rain soaked neon reflections").splitlines()[0])
        for key in ("#503", "Wet streets at night", "126c", "https://example.org/#126c"):
            self.assertEqual(cli("show", key), cli("show", "503"))
        self.assertIn("coach.hpp:46", cli("code", "503"))
        self.assertEqual(113, json.loads(cli("show", "Bauhaus", "--json"))["number"])
        self.assertIn("frame 73", cli("show", "113", "--full"))
        self.assertTrue(cli("related", "113", "--limit", "1").startswith("#"))
        cli("show", "99999", expect=1)
        cli("find", "paper", "--limit", "100", expect=2)

    def test_every_recipe_and_extraction(self):
        with contextlib.closing(styles.connect()) as db, tempfile.TemporaryDirectory() as folder:
            self.assertEqual(db.execute("pragma integrity_check").fetchone()[0], "ok")
            self.assertFalse(
                db.execute("SELECT 1 FROM sqlite_master WHERE name='sample'").fetchone()
            )
            rows = db.execute("SELECT n,name,id FROM look ORDER BY n").fetchall()
            self.assertEqual(len(rows), len(list(styles.LIBRARY.glob("recipes/*.json"))))
            self.assertEqual(len(rows), len(build_viewer.load("scenes")))
            for n, name, key in rows:
                with self.subTest(number=n):
                    recipe = styles.record(db, str(n))
                    self.assertEqual((name, key), (recipe["style"], recipe["id"]))
                    for match in [name, key, "#" + str(n)]:
                        self.assertEqual(n, styles.identify(db, match))
                    self.assertEqual(6, len(styles.summary(recipe).splitlines()))
                    self.assertLess(len(styles.summary(recipe)), 1800)
                    self.assertIn(recipe["recipe"]["frame"], range(144))
                    out = Path(folder) / str(n)
                    styles.extract(db, recipe, out)
                    self.assertTrue((out / "run.sh").is_file())
                    self.assertTrue((out / "reference.webp").is_file())
                    for line in ("start", "main"):
                        f, at = styles.entry(recipe)[line].split(":")
                        lines = (out / f).read_bytes().splitlines()
                        self.assertIn(int(at), range(1, len(lines) + 1))
                    if recipe.get("other"):
                        alt = Path(folder) / f"{n}-other"
                        styles.extract(db, recipe, alt, True)
                        self.assertTrue((alt / "run.sh").is_file())

    def test_fresh_index(self):
        with tempfile.TemporaryDirectory() as tmp:
            dbfile = Path(tmp) / "index.sqlite"
            index.build(dbfile)
            with contextlib.closing(styles.connect()) as db:
                db.execute("ATTACH ? AS rebuilt", (str(dbfile),))
                for (table,) in db.execute(
                    "SELECT name FROM main.sqlite_master WHERE type='table'"
                ):
                    for a, b in [("main", "rebuilt"), ("rebuilt", "main")]:
                        self.assertIsNone(
                            db.execute(
                                f"SELECT * FROM {a}.{table} EXCEPT SELECT * FROM {b}.{table} LIMIT 1"
                            ).fetchone(),
                            table,
                        )

    def test_copy_does_not_overwrite(self):
        with tempfile.TemporaryDirectory() as tmp:
            cli("extract", "113", "study", cwd=tmp)
            target = Path(tmp, "study/run.sh")
            target.write_text("preserve this")
            cli("extract", "503", "study", expect=1, cwd=tmp)
            self.assertEqual(target.read_text(), "preserve this")
            cli("sample", "113", "clip.mp4", cwd=tmp)
            clip = Path(tmp, "clip.mp4")
            self.assertEqual(clip.read_bytes()[4:8], b"ftyp")
            cli("sample", "503", "clip.mp4", expect=1, cwd=tmp)
            self.assertEqual(clip.read_bytes(), (styles.LIBRARY / "previews/113.mp4").read_bytes())
            cli("extract", "503", "no-second", "--new-subject", expect=1, cwd=tmp)
            self.assertFalse(Path(tmp, "no-second").exists())

    def test_no_media_while_choosing(self):
        from trace_lookup import PROBE

        for args, expected in [
            (("find", "rain soaked neon reflections"), []),
            (("find", "airport"), []),
            (("show", "503"), ["503.json"]),
            (("code", "113"), ["113.json"]),
        ]:
            proc = subprocess.run(
                [sys.executable, "-B", "-c", PROBE, *args],
                cwd=ROOT,
                text=True,
                capture_output=True,
                check=True,
            )
            resources = [Path(p).name for p in json.loads(proc.stderr)]
            self.assertCountEqual(resources, ["index.sqlite", *expected])

    def test_viewer(self):
        html = build_viewer.html()
        self.assertNotIn("@@", html)
        self.assertNotIn("data-personal>", html)
        if (ROOT / "index.html").is_file():
            self.assertEqual(html, (ROOT / "index.html").read_text(encoding="utf-8"))
            for name in build_viewer.required_files():
                self.assertTrue((ROOT / name).is_file(), str(name))
            for item in build_viewer.items():
                data = styles.portable_clip(item, False)
                self.assertEqual(data[4:8], b"ftyp")
                if item.get("other"):
                    self.assertEqual(styles.portable_clip(item, True)[4:8], b"ftyp")
                with zipfile.ZipFile(ROOT / "viewer/media/builds" / (item["id"] + ".zip")) as z:
                    self.assertTrue(any(k.endswith("/run.sh") for k in z.namelist()))

    def test_guides(self):
        complete = (ROOT / "index.html").is_file()
        paths = [
            ROOT / "AGENTS.md",
            ROOT / "README.md",
            SKILL / "SKILL.md",
            *(SKILL / "references").glob("*.md"),
        ]
        for path in paths:
            for url in re.findall(r"\]\(([^)]+)\)", path.read_text(encoding="utf-8")):
                if "://" in url or url.startswith("#"):
                    continue
                if not complete and url.startswith(("footage/", "render-library/assets/")):
                    continue
                rel = url.split("#", 1)[0].replace("%20", " ")
                self.assertTrue((path.parent / rel).exists(), f"{path.name} -> {url}")


if __name__ == "__main__":
    unittest.main()

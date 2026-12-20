"""Run from the checkout root with python3 -m unittest discover -s tests."""

import contextlib
import json
from pathlib import Path
import re
import hashlib
import os
import shutil
import signal
import subprocess
import sys
import tempfile
import time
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


FAKE_RENDER = """#!/usr/bin/env python3
import glob, sys, time
w, h, first, count = map(int, sys.argv[2:6])
if SLOW and first == 0:
    time.sleep(2)
if first >= HANG:
    time.sleep(30)
with open("../../waiting.log", "a") as log:
    log.write(f"{len(glob.glob('../../.render-*/*.rgb'))}\\n")
for f in range(first, first + count):
    if f >= FAIL:
        sys.exit(1)
    frame = bytes((f * 37 + i) % 256 for i in range(w * h * 3))
    sys.stdout.buffer.write(frame[: len(frame) // 2] if f >= SHORT else frame)
"""


def fake_study(tmp, fail_from=None, short_from=None, slow_first=False, hang_from=None):
    tmp = Path(tmp)
    (tmp / "tools").mkdir()
    shutil.copy(SKILL / "library/print_study.py", tmp / "tools/render.py")
    unit = tmp / "src/99"
    unit.mkdir(parents=True)
    body = (FAKE_RENDER.replace("FAIL", str(fail_from or 10**9)).replace("SHORT", str(short_from or 10**9))
            .replace("SLOW", str(slow_first)).replace("HANG", str(10**9 if hang_from is None else hang_from)))
    (unit / "render.src").write_text(body)
    (unit / "build.sh").write_text("cp render.src render\nchmod +x render\n")
    return tmp


def print_study(tmp, *args, env=None):
    return subprocess.run(
        [sys.executable, "-B", Path(tmp, "tools/render.py"), "99a", "--width", "64", *args],
        cwd=tmp, capture_output=True, text=True, env=env, timeout=120,
    )


def scenes_running(tmp):
    return subprocess.run(["pgrep", "-f", str(Path(tmp, "src/99/render"))], capture_output=True).returncode == 0


def frame_count(path):
    out = subprocess.check_output(
        ["ffprobe", "-v", "error", "-count_frames", "-select_streams", "v:0",
         "-show_entries", "stream=nb_read_frames", "-of", "csv=p=0", str(path)], text=True)
    return int(out)


@unittest.skipUnless(shutil.which("ffmpeg") and shutil.which("ffprobe"), "needs FFmpeg")
class StudyPrinter(unittest.TestCase):
    def test_parallel_print_matches_single(self):
        with tempfile.TemporaryDirectory() as tmp:
            fake_study(tmp)
            for jobs, name in [("1", "one.mp4"), ("3", "three.mp4")]:
                r = print_study(tmp, "--frames", "10", "--output", name, "--title", "same", "--jobs", jobs)
                self.assertEqual(r.returncode, 0, r.stderr)
            digest = [hashlib.sha256(Path(tmp, n).read_bytes()).hexdigest() for n in ("one.mp4", "three.mp4")]
            self.assertEqual(digest[0], digest[1])
            self.assertEqual(frame_count(Path(tmp, "three.mp4")), 10)

    def test_parallel_print_more_jobs_than_frames(self):
        with tempfile.TemporaryDirectory() as tmp:
            fake_study(tmp)
            r = print_study(tmp, "--frames", "3", "--output", "few.mp4", "--jobs", "8")
            self.assertEqual(r.returncode, 0, r.stderr)
            self.assertEqual(frame_count(Path(tmp, "few.mp4")), 3)

    def test_parallel_print_reports_failed_block(self):
        # The message tells a failing scene (exit code) from short output such as a full disk (bytes written).
        for fault, cause in (({"fail_from": 5}, "C++ 1, 13824 of 20736 bytes"), ({"short_from": 5}, "C++ 0, 17280 of 20736 bytes")):
            with self.subTest(**fault), tempfile.TemporaryDirectory() as tmp:
                fake_study(tmp, **fault)
                r = print_study(tmp, "--frames", "10", "--output", "bad.mp4", "--jobs", "2")
                self.assertNotEqual(r.returncode, 0)
                self.assertIn(f"Render failed at frames 3–5 ({cause}).", r.stderr)
                self.assertFalse(Path(tmp, "bad.mp4").exists())

    def test_parallel_print_bounds_waiting_blocks(self):
        # A slow first block must not let every later block pile up on disk.
        with tempfile.TemporaryDirectory() as tmp:
            fake_study(tmp, slow_first=True)
            r = print_study(tmp, "--frames", "144", "--output", "long.mp4", "--jobs", "2")
            self.assertEqual(r.returncode, 0, r.stderr)
            waiting = [int(n) for n in Path(tmp, "waiting.log").read_text().split()]
            self.assertLessEqual(max(waiting), 4)

    def test_parallel_print_from_later_start(self):
        with tempfile.TemporaryDirectory() as tmp:
            fake_study(tmp)
            for jobs in ("1", "3"):
                r = print_study(tmp, "--start", "5", "--frames", "7", "--output", f"s{jobs}.mp4", "--title", "same", "--jobs", jobs)
                self.assertEqual(r.returncode, 0, r.stderr)
            self.assertEqual(Path(tmp, "s1.mp4").read_bytes(), Path(tmp, "s3.mp4").read_bytes())

    def test_failed_block_stops_the_others(self):
        # Blocks after the failing one hang for 30 s. The print must stop them, not wait.
        with tempfile.TemporaryDirectory() as tmp:
            fake_study(tmp, fail_from=12, hang_from=24)
            started = time.monotonic()
            r = print_study(tmp, "--frames", "48", "--output", "bad.mp4", "--jobs", "2")
            self.assertLess(time.monotonic() - started, 10)
            self.assertIn("Render failed at frames 12–23", r.stderr)
            self.assertFalse(scenes_running(tmp))

    def test_encoder_failure_is_reported(self):
        with tempfile.TemporaryDirectory() as tmp:
            fake_study(tmp)
            shim = Path(tmp, "bin")
            shim.mkdir()
            (shim / "ffmpeg").write_text("#!/bin/sh\nexit 1\n")
            (shim / "ffmpeg").chmod(0o755)
            env = dict(os.environ, PATH=f"{shim}:{os.environ['PATH']}")
            r = print_study(tmp, "--frames", "48", "--output", "bad.mp4", "--jobs", "2", env=env)
            self.assertNotEqual(r.returncode, 0)
            self.assertIn("Render failed. FFmpeg", r.stderr)
            self.assertNotIn("Traceback", r.stderr)

    def test_stop_signal_cleans_up(self):
        # A signal sent to the printer alone, as timeout or a task runner does, must not orphan scene processes.
        for sig in (signal.SIGTERM, signal.SIGINT):
            with self.subTest(signal=sig.name), tempfile.TemporaryDirectory() as tmp:
                fake_study(tmp, hang_from=0)
                p = subprocess.Popen(
                    [sys.executable, "-B", Path(tmp, "tools/render.py"), "99a", "--width", "64",
                     "--frames", "48", "--output", "stop.mp4", "--jobs", "2"],
                    cwd=tmp, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
                deadline = time.monotonic() + 30
                while not scenes_running(tmp) and time.monotonic() < deadline:  # signal only once blocks are rendering
                    time.sleep(0.1)
                self.assertTrue(scenes_running(tmp))
                p.send_signal(sig)
                p.wait(timeout=15)
                time.sleep(0.5)
                self.assertFalse(scenes_running(tmp))
                self.assertEqual(list(Path(tmp).glob(".render-*")), [])

    def test_jobs_rejected_with_preview(self):
        with tempfile.TemporaryDirectory() as tmp:
            fake_study(tmp)
            r = print_study(tmp, "--preview", "0", "--jobs", "2")
            self.assertEqual(r.returncode, 2)
            self.assertIn("separately from the movie options", r.stderr)


def render_region(text):
    start = text.index("    tmpfile=tmp/'shot.mp4'\n")
    return text[start:text.index("    s=json.loads(sp.check_output(['ffprobe'", start)]


class StudyPrinterCopies(unittest.TestCase):
    def test_printers_share_parallel_render(self):
        shared = (SKILL / "library/print_study.py").read_text(encoding="utf-8")
        copies = sorted((SKILL / "library/source").glob("*/tools/print_study.py"))
        self.assertEqual(len(copies), 130)
        for f in copies:
            text = f.read_text(encoding="utf-8")
            self.assertEqual(render_region(text), render_region(shared), f)
            self.assertIn("p.add_argument('--jobs'", text, f)
            self.assertIn("from concurrent.futures import ThreadPoolExecutor", text, f)

    def test_printer_copies_start(self):
        # Each per-study printer must build its argument parser, not only share the render block.
        for f in sorted((SKILL / "library/source").glob("*/tools/print_study.py")):
            r = subprocess.run([sys.executable, "-B", f, "--help"], capture_output=True, text=True)
            self.assertEqual(r.returncode, 0, f"{f}: {r.stderr[-200:]}")


if __name__ == "__main__":
    unittest.main()

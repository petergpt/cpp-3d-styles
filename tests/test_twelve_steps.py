"""Check the film's edit and public entry points without compiling or loading media."""
import itertools
import json
from pathlib import Path
import re
import subprocess
import sys
import unittest


FILM = Path(__file__).resolve().parents[1] / "films/twelve-steps-from-the-sea"
CUT = json.loads((FILM / "cut.json").read_text(encoding="utf-8"))
SCENES = CUT["scenes"]


def preview(*args):
    return subprocess.run(
        [sys.executable, "-B", FILM / "tools/preview.py", *args],
        cwd=FILM, text=True, capture_output=True,
    )


class TwelveSteps(unittest.TestCase):
    def test_score_matches_picture(self):
        boundaries = [0, *itertools.accumulate(s["frames"] for s in SCENES)]
        self.assertEqual((len(SCENES), CUT["fps"], boundaries[-1]), (20, 24, 2946))
        self.assertEqual(len({s["id"] for s in SCENES}), len(SCENES))
        cues = (FILM / "score/cues.hpp").read_text(encoding="utf-8")
        values = re.search(r"\bframe\s*=\s*\{([^}]+)\}", cues).group(1)
        self.assertEqual(boundaries, [int(n) for n in re.findall(r"\d+", values)])
        for s in SCENES:
            self.assertLessEqual(s.get("start", 0) + s["frames"], s.get("total", s["frames"]))

    def test_shot_index(self):
        result = preview("--list")
        self.assertEqual(result.returncode, 0, result.stderr)
        rows = result.stdout.splitlines()
        self.assertEqual(len(rows), len(SCENES))
        first = 0
        for s, row in zip(SCENES, rows):
            seconds, frame = divmod(first, CUT["fps"])
            time = f"{seconds // 60:02}:{seconds % 60:02}:{frame:02}"
            source = {"02": "rainfall", "07": "watch"}.get(s["id"], s["unit"])
            self.assertEqual(row.split(maxsplit=4), [s["id"], time, f"{s['frames']}f", source, s["note"]])
            self.assertTrue((FILM / source / "build.sh").is_file())
            first += s["frames"]

    def test_out_of_range_rejected_before_build(self):
        for args in [("99",), ("09", "--frame", "60"), ("09", "--width", "321")]:
            result = preview(*args)
            self.assertEqual(result.returncode, 2, result.stderr)
            self.assertNotIn("build ", result.stdout)

    def test_local_guide_links(self):
        for path in FILM.rglob("*.md"):
            for url in re.findall(r"\]\(([^)]+)\)", path.read_text(encoding="utf-8")):
                if "://" not in url and not url.startswith("#"):
                    self.assertTrue((path.parent / url.split("#")[0]).exists(), f"{path.name} -> {url}")

"""Check the public Parkour entry points without the keynote or a C++ build."""

import importlib.util
from pathlib import Path
import re
import subprocess
import sys
import tempfile
import unittest


FILM = Path(__file__).resolve().parents[1] / "films" / "parkour"
SPEC = importlib.util.spec_from_file_location("comparison", FILM / "reveal" / "compare.py")
comparison = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(comparison)


def run(tool, *args):
    return subprocess.run([sys.executable, "-B", FILM / tool, *args],
                          text=True, capture_output=True, cwd=FILM)


class Parkour(unittest.TestCase):
    def test_shots_fill_the_export_clock(self):
        result = run("tools/print.py", "--list")
        self.assertEqual(result.returncode, 0, result.stderr)
        cuts = [0, *comparison.CUTS, comparison.COUNT]
        self.assertEqual(cuts, [0, 107, 257, 335, 465, 554])
        lines = result.stdout.splitlines()
        self.assertEqual(len(lines), len(cuts) - 1)
        for line, start, end in zip(lines, cuts, cuts[1:]):
            a, b, folder = line.split()
            self.assertEqual((int(a), int(b)), (start, end))
            self.assertTrue((FILM / folder / "build.sh").is_file())

    def test_invalid_prints_rejected_before_rendering(self):
        for args in [("--width", "1279"), ("--end", "555"), ("--first", "4", "--end", "4")]:
            result = run("tools/print.py", "out.mp4", *args)
            self.assertEqual(result.returncode, 2)
            self.assertNotIn("Traceback", result.stderr)
            self.assertNotIn("build.sh", result.stderr)

    def test_comparison_geometry(self):
        for width, height in [(1920, 2400), (3072, 3840), (3840, 4800)]:
            filters = comparison.filters(width, "yuv420p10le" if width == 3840 else "yuv420p")
            self.assertIn("[top][p0][middle][p1]vstack", filters)
            self.assertEqual(filters.count(f"scale={width}:{width * 9 // 16}:"), 2)
            self.assertEqual(filters.count(f"crop={width}:{width // 16}:"), 2)
            self.assertEqual(2 * (width * 9 // 16 + width // 16), height)
            codec = "libx265" if width == 3840 else "libx264"
            self.assertIn(codec, comparison.encoder(width, False))

    def test_comparison_protects_inputs(self):
        with tempfile.TemporaryDirectory() as tmp:
            original, render = (Path(tmp) / n for n in ("source.mp4", "render.mp4"))
            for path in (original, render):
                path.write_bytes(b"keep")
                result = run("reveal/compare.py", render, path, "--reference", original)
                self.assertEqual(result.returncode, 2)
                self.assertIn("separate files", result.stderr)
                self.assertEqual(path.read_bytes(), b"keep")

    def test_guide_links(self):
        text = (FILM / "README.md").read_text(encoding="utf-8")
        for url in re.findall(r"\]\(([^)]+)\)", text):
            if "://" not in url and not url.startswith("#"):
                self.assertTrue((FILM / url.split("#")[0]).exists(), url)

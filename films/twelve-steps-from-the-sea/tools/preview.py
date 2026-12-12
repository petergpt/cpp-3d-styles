#!/usr/bin/env python3
"""Build one shot from the edit, including the grade and its exact slice of the score."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import sys
from tempfile import TemporaryDirectory
from types import SimpleNamespace

from smoke import film, still

SHOTS = {s["id"]: s for s in film.SHOTS}
OUTPUT = film.ROOT / "work" / "previews"
PORTABLE = {"market", "keepsakes", "pace", "touch"}


def timeline():
    first = 0
    for scene in film.SHOTS:
        yield first, scene
        first += scene["frames"]


def build_units(scene, sound):
    # The moving tin reads the light transport baked by shells/build.sh.
    units = film.names(scene)
    if scene["id"] in ("16", "17"):
        units.insert(0, "shells")
    if sound:
        units.append("score")
    return units


def preview(scene, width, output):
    """Keep both the trimmed picture clock and the absolute sound clock."""
    start = next(first for first, s in timeline() if s["id"] == scene["id"])
    frames = scene["frames"]
    opts = SimpleNamespace(width=width, codec="h264", crf=15, preset="medium",
                           vthreads=2, force=False)
    with TemporaryDirectory(dir=output.parent) as temp:
        picture = film.render(scene, Path(temp), opts)
        sound = subprocess.check_output(
            ["./render", str(film.COUNT / film.FPS), str(start / film.FPS),
             str(frames / film.FPS)],
            cwd=film.ROOT / "score",
            env={k: v for k, v in os.environ.items() if k != "SCORE_STEM"},
        )
        if len(sound) != frames * 48000 // film.FPS * 8:
            raise RuntimeError("The score length differs from the selected shot")
        movie = Path(temp) / "preview.mp4"
        subprocess.run(
            ["ffmpeg", "-nostdin", "-v", "error", "-i", picture,
             "-f", "f32le", "-ar", "48000", "-ac", "2", "-i", "pipe:0",
             "-map", "0:v:0", "-map", "1:a:0", "-c:v", "copy",
             "-af", "volume=1.5dB", "-c:a", "aac", "-b:a", "256k",
             "-movflags", "+faststart", movie],
            input=sound, check=True,
        )
        film.check(movie, width, frames, sound=True)
        movie.replace(output)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("shot", nargs="?", default="09", help="shot ID, default 09 (market)")
    parser.add_argument("--list", action="store_true", help="show shot times and source folders")
    parser.add_argument("--frame", type=int, help="render one PNG instead, zero-based within this shot")
    parser.add_argument("--width", type=int, default=960, help="output width, default 960")
    args = parser.parse_args()
    if args.list:
        for first, scene in timeline():
            sec, frame = divmod(first, film.FPS)
            print(f"{scene['id']:3} {sec//60:02}:{sec%60:02}:{frame:02}  "
                  f"{scene['frames']:3}f  {film.names(scene)[0]:10}  {scene['note']}")
        return

    scene = SHOTS.get(args.shot.lower().zfill(2))
    if not scene:
        parser.error("unknown shot ID, use --list to see the edit")
    if not (320 <= args.width <= 3840 and args.width % 4 == 0):
        parser.error("width must be a multiple of 4 from 320 to 3840")
    if args.frame is not None and not 0 <= args.frame < scene["frames"]:
        parser.error(f"shot {scene['id']} has frames 0 through {scene['frames'] - 1}")
    env = os.environ.copy()
    if sys.platform != "darwin":
        if film.names(scene)[0] not in PORTABLE:
            options = ", ".join(s["id"] for s in film.SHOTS if film.names(s)[0] in PORTABLE)
            parser.error(f"this shot requires macOS. Try one of the CPU-only shots ({options})")
        env.setdefault("CXX", "g++")
    for program in ("ffmpeg", "ffprobe", env.get("CXX", "clang++")):
        if not shutil.which(program):
            parser.error(f"missing {program} on PATH. See README.md for requirements")
    for unit in build_units(scene, args.frame is None):
        film.report("build", unit)
        subprocess.run(["sh", "build.sh"], cwd=film.ROOT / unit, env=env, check=True)

    OUTPUT.mkdir(parents=True, exist_ok=True)
    name = f"{scene['id']}-{scene['shot']}"
    if args.frame is None:
        output = OUTPUT / f"{name}.mp4"
        preview(scene, args.width, output)
    else:
        output = OUTPUT / f"{name}-{args.frame:03}.png"
        still(scene, args.width, args.frame, output)
    print(output)


if __name__ == "__main__":
    main()

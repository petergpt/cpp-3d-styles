"""Check a still from each set in both material passes, without opening any reference media."""

import argparse
from pathlib import Path
import subprocess


ROOT = Path(__file__).resolve().parents[1]
WIDTH, HEIGHT = 960, 540
SAMPLES = {48: "atrium", 214: "descent", 294: "crossing", 407: "return", 553: "stage"}


def sample(program, frame):
    command = [program, str(WIDTH), str(HEIGHT), str(frame), "1"]
    rgb = subprocess.check_output(command, cwd=ROOT)
    if len(rgb) != WIDTH * HEIGHT * 3 or max(rgb) - min(rgb) < 50:
        raise RuntimeError(f"{program} returned an incomplete or flat frame at {frame}")
    return rgb


def save(rgb, path):
    subprocess.run([
        "ffmpeg", "-nostdin", "-v", "error", "-y", "-f", "rawvideo", "-s",
        f"{WIDTH}x{HEIGHT}", "-pix_fmt", "rgb24", "-i", "pipe:0", "-frames:v", "1", path,
    ], input=rgb, check=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--stills", type=Path, help="keep the paired PNGs in this directory")
    args = parser.parse_args()
    if not all((ROOT / name).is_file() for name in ("bin/print", "bin/reveal/film")):
        parser.error("Run sh build.sh and sh reveal/build.sh first.")
    if args.stills:
        args.stills.mkdir(parents=True, exist_ok=True)
    for frame, unit in SAMPLES.items():
        colour = sample("bin/print", frame)
        breakdown = sample("bin/reveal/film", frame)
        # Materials should change in each reveal. The stage is deliberately untouched.
        if (colour == breakdown) != (unit == "stage"):
            raise RuntimeError(f"Unexpected material pass at frame {frame} in {unit}")
        if args.stills:
            save(colour, args.stills / f"{frame:03}-{unit}-colour.png")
            save(breakdown, args.stills / f"{frame:03}-{unit}-breakdown.png")
        print(f"{frame:03}  {unit:9}  {'colour restored' if unit == 'stage' else 'reveal visible'}", flush=True)


if __name__ == "__main__":
    main()

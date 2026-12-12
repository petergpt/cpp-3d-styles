#!/usr/bin/env python3
"""Render a graded frame from each shot and a sound excerpt from source."""
from importlib import import_module
from pathlib import Path
import argparse, array, math, os, subprocess as sp, sys, re, itertools

film = import_module("print")

def frame(scene, width, local):
    if not 0 <= local < scene["frames"]:
        raise ValueError(f"Requested frame {local} outside shot {scene['id']}")
    data = None
    for unit, args in film.processes(scene, width):
        # Preserve the full shot clock while rendering just one frame.
        args[-2] += local
        args[-1] = 1
        data = sp.check_output(list(map(str, args)), cwd=film.ROOT / unit,
                               input=data, stderr=None)
        if len(data) != width * (width // 2) * 3:
            raise ValueError(f"{unit} returned {len(data)} bytes for shot {scene['id']}")
    return data

def still(scene, width, local, path):
    data = frame(scene, width, local)
    if path:
        path.parent.mkdir(parents=True, exist_ok=True)
        sp.run(["ffmpeg","-nostdin","-v","error","-y","-f","rawvideo","-pix_fmt","rgb24",
                "-s",f"{width}x{width//2}","-i","pipe:0","-frames:v","1","-threads","1",
                "-update","1",path], input=data, check=True)
    return data

def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--build", action="store_true", help="compile the production before testing")
    ap.add_argument("--width", type=int, default=640)
    ap.add_argument("--select", help="one or more shot IDs, separated by commas")
    ap.add_argument("--frame", type=int, help="zero-based frame within one selected shot")
    ap.add_argument("--stills", type=Path, help="optional directory for graded PNG files")
    a = ap.parse_args()
    if a.width % 4 or not 320 <= a.width <= 6144:
        ap.error("Use a width between 320 and 6144 divisible by 4.")
    if a.build:
        film.build()
    take = {s['id']:s for s in film.SHOTS}
    shots = list(take.values()) if not a.select else [take[i.strip().zfill(2)] for i in a.select.split(',')]
    if a.frame is not None and len(shots) != 1:
        ap.error("--frame needs one --select ID")
    for scene in shots:
        local = scene['frames']//2 if a.frame is None else a.frame
        name = f"{scene['id']}-{scene['shot']}-{local:03d}"
        path = a.stills / (name + ".png") if a.stills else None
        rgb = still(scene,a.width,local,path)
        lo, hi = min(rgb), max(rgb)
        if a.frame is None and hi-lo < 32:
            raise RuntimeError("Flat frame in " + name)
        film.report(name, f"RGB {lo}..{hi}", path or "")
    cuts = [0, *itertools.accumulate(s['frames'] for s in film.SHOTS)]
    cues = (film.ROOT/"score/cues.hpp").read_text()
    times = re.search(r"\bframe\s*=\s*\{([^}]+)\}",cues).group(1)
    if [int(n) for n in re.findall(r"\d+", times)] != cuts:
        raise RuntimeError("Edit points differ between cut.json and score/cues.hpp")
    env = os.environ.copy()
    env.pop("SCORE_STEM",None)
    env.pop("SCORE_REPORT",None)
    pcm = sp.check_output(["./render",str(film.COUNT/film.FPS),"41","1"],
                          cwd=film.ROOT/"score", env=env)
    audio = array.array("f",pcm)
    if len(audio)!=96000 or not all(math.isfinite(x) for x in audio) or not 0.003 < max(map(abs,audio)) < 1:
        raise RuntimeError("Unexpected stereo PCM result")
    film.report("OK",len(shots),"graded frames,",len(cuts)-1,"matched edit points, 48 kHz stereo.")
if __name__=="__main__":
    main()

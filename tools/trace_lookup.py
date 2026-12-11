#!/usr/bin/env python3
"""Measure the visible text and local resources for one typical style lookup."""

import argparse
from pathlib import Path
import os
import subprocess
import sys
import time

ROOT = Path(__file__).resolve().parents[1]
SKILL = ROOT / "skills/code-to-video-cpp"
# Trace the child so measurement covers the same CLI as an ordinary invocation.
PROBE = r"""
import json, os, runpy, sys
from pathlib import Path
root = Path.cwd()
resources = set()
def observe(action, args):
    if action not in ("open", "sqlite3.connect") or not isinstance(args[0], (str, bytes)):
        return
    name = os.fsdecode(args[0])
    if action == "sqlite3.connect":
        name = name.split("?")[0].split("/")[-1]
        resources.add(name)
    else:
        path = Path(name)
        if "library" in path.parts or "assets" in path.parts or "references" in path.parts:
            resources.add(str(path.relative_to(root)) if path.is_relative_to(root) else str(path))
sys.addaudithook(observe)
runpy.run_path("styles.py", run_name="__main__")
print(json.dumps(sorted(resources)), file=sys.stderr)
"""


def measure(query, number, tokens):
    if tokens:
        import tiktoken

        encode = tiktoken.get_encoding("o200k_base").encode
    total_chars = total_tokens = 0
    for name, command in [
        ("Skill", None),
        ("Shortlist", ["find", query]),
        ("Recipe", ["show", number]),
    ]:
        start = time.perf_counter()
        if command:
            child = subprocess.run(
                [sys.executable, "-B", "-c", PROBE, *command],
                text=True,
                encoding="utf-8",
                capture_output=True,
                cwd=ROOT,
                check=True,
                env={k: v for k, v in os.environ.items() if k != "CPP_STYLE_ATLAS"},
            )
            text = child.stdout
            read = child.stderr.strip().replace("skills/code-to-video-cpp/library/", "")
        else:
            text = (SKILL / "SKILL.md").read_text(encoding="utf-8")
            read = "SKILL.md"
        duration = round((time.perf_counter() - start) * 1000)
        details = f"{len(text)} characters"
        total_chars += len(text)
        if tokens:
            size = len(encode(text))
            total_tokens += size
            details += f", {size} tokens"
        print(f"{name:10} {details}, {duration} ms  {read}")
    detail = f", {total_tokens} tokens (o200k_base)" if tokens else ""
    print(f"Total      {total_chars} characters{detail}")
    print("Only skill text and command output are counted. Timings include Python startup.")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--query", default="rain soaked neon reflections")
    parser.add_argument("--number", default="503")
    parser.add_argument(
        "--tokens", action="store_true", help="Also count tokens using optional tiktoken"
    )
    args = parser.parse_args()
    measure(args.query, args.number, args.tokens)

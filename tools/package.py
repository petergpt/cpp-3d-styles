#!/usr/bin/env python3
"""Create the complete offline edition from a tracked checkout with release media."""

import argparse
import hashlib
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import zipfile

from build_viewer import ROOT, SKILL, html, required_files


def collect():
    if subprocess.check_output(["git", "status", "--porcelain", "--untracked-files=no"], cwd=ROOT):
        raise SystemExit("Commit the tracked changes before packaging.")
    paths = {
        Path(name.decode())
        for name in subprocess.check_output(["git", "ls-files", "-z"], cwd=ROOT).split(b"\0")
        if name
    }
    paths.update(required_files())
    # The teaching media are identified by their pinned digests, never by a directory scan.
    for line in (ROOT / "viewer/data/teaching.sha256").read_text(encoding="utf-8").splitlines():
        digest, name = line.split("  ", 1)
        path = SKILL / "references" / name
        if ".." in path.parts or path.is_absolute() or (ROOT / path).is_symlink():
            raise ValueError("Invalid media path")
        if hashlib.sha256((ROOT / path).read_bytes()).hexdigest() != digest:
            raise ValueError(f"Teaching example changed: {name}")
        paths.add(path)
    return sorted(paths)


def main(target):
    if target.exists() or target.is_symlink():
        raise SystemExit("Choose a new output path.")
    files = collect()
    target.parent.mkdir(exist_ok=True, parents=True)
    with TemporaryDirectory(dir=target.parent) as d:
        temp = Path(d) / "edition.zip"
        with zipfile.ZipFile(
            temp, "x", compression=zipfile.ZIP_DEFLATED, compresslevel=3
        ) as archive:
            archive.writestr("cpp-3d-styles/index.html", html())
            for rel in files:
                src = ROOT / rel
                if (
                    not src.is_file()
                    or src.is_symlink()
                    or not src.resolve().is_relative_to(ROOT)
                    or rel.is_absolute()
                    or ".." in rel.parts
                    or rel.suffix == ".local"
                ):
                    raise ValueError(f"Invalid or missing release file: {rel}")
                store = rel.suffix in (".mp4", ".jpg", ".zip", ".webp", ".png")
                archive.write(
                    src,
                    (Path("cpp-3d-styles") / rel).as_posix(),
                    compress_type=zipfile.ZIP_STORED if store else zipfile.ZIP_DEFLATED,
                )
        with zipfile.ZipFile(temp) as archive:
            corrupt = archive.testzip()
            if corrupt:
                raise ValueError(f"Damaged member {corrupt}")
        temp.rename(target)
    print(f"{len(files) + 1} files, {target.stat().st_size:,} bytes in {target}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path)
    main(parser.parse_args().output)

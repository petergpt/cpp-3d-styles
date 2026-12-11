#!/usr/bin/env python3
"""Build index.html from the templates, existing media and individual recipes."""

from pathlib import Path
import json
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
VIEWER = ROOT / "viewer"
DATA = VIEWER / "data"
SKILL = Path("skills/code-to-video-cpp")
MEDIA = Path("viewer/media")


def load(name):
    return json.loads((DATA / (name + ".json")).read_bytes())


def items():
    meta = load("metadata")
    for number in range(1, len(meta) + 1):
        recipe = ROOT / SKILL / "library/recipes" / f"{number}.json"
        x = json.loads(recipe.read_bytes())
        x.update(meta[x["id"]])
        x.pop("variant", None)  # Comparison takes can be rendered from the C++.
        x["movie"] = (SKILL / "assets/clips" / f"{number}.js").as_posix()
        x["image"] = (SKILL / "library/stills" / f"{number}.webp").as_posix()
        x["visual"].update(tile=x["image"], mini=x["image"])
        if "other" in x:
            x["other"].update(
                file=(SKILL / "assets/clips" / f"{number}-second.mp4").as_posix(),
                tile=(MEDIA / f"second/{number}.webp").as_posix(),
                code=(MEDIA / f"second/{number}.zip").as_posix(),
            )
        yield x


def textures():
    textures = load("textures")
    textures["urls"] = [f"viewer/media/{s}" for s in textures["urls"]]

    def prefix(o):
        if isinstance(o, dict):
            o.pop("url", None)
            if "page" in o:
                o["page"] = "viewer/media/" + o["page"]
            for v in o.values():
                prefix(v)

    prefix(textures)
    return textures


def required_files():
    yield MEDIA / "source.zip"
    for x in items():
        yield Path(x["movie"])
        yield Path(x["image"])
        yield MEDIA / "builds" / (x["id"] + ".zip")
        yield MEDIA / "tiles/native" / (x["id"] + "-" + x["posterHash"][:14] + ".js")
        if "other" in x:
            for key in ("tile", "file", "code"):
                yield Path(x["other"][key])
    t = textures()
    for page in t["urls"]:
        yield Path(page)
    yield Path(t["first"]["page"])
    m = t["motion"]
    for tier in (m, m["clear"], m["standard"], m["mobile"]):
        yield Path(tier["page"])


def html():
    obj = {"ITEMS": list(items()), "SCENES": load("scenes"), "TEXTURES": textures()}

    def insert(match):
        key = match[1]
        if key in obj:
            return json.dumps(obj[key], ensure_ascii=False, separators=(",", ":")).replace(
                "<", r"\u003c"
            )
        return template(key)

    def template(name):
        text = (VIEWER / name).read_text(encoding="utf-8")
        return re.sub(r"@@([a-zA-Z0-9_.-]+)@@", insert, text)

    return template("Atlas.template.html")


if __name__ == "__main__":
    missing = next((name for name in required_files() if not (ROOT / name).is_file()), None)
    if missing:
        sys.exit(
            f"Missing {missing}. Run this in the extracted complete release with its media folders."
        )
    (ROOT / "index.html").write_text(html(), encoding="utf-8")
    print("Open index.html in a browser.")

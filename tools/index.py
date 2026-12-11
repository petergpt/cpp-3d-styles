#!/usr/bin/env python3
"""Rebuild the compact, read-only search index from the individual recipes."""

import json
from pathlib import Path
import re
import sqlite3
import sys
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[1]
SKILL = ROOT / "skills/code-to-video-cpp"
LIBRARY = SKILL / "library"
sys.path.insert(0, str(SKILL / "scripts"))
from styles import FIELDS, simple, tokens

SCHEMA = """
CREATE TABLE look(n INTEGER PRIMARY KEY,id TEXT UNIQUE,name TEXT,title TEXT,
 normal TEXT UNIQUE,collection TEXT,family TEXT,mood TEXT,scale TEXT,camera TEXT,
 light TEXT,movement TEXT,colour TEXT,signature TEXT,classic TEXT);
CREATE TABLE lookup(phrase TEXT,n INTEGER,PRIMARY KEY(phrase,n)) WITHOUT ROWID;
CREATE TABLE phrase(phrase TEXT,n INTEGER,weight INTEGER,PRIMARY KEY(phrase,n)) WITHOUT ROWID;
CREATE TABLE token(word TEXT,n INTEGER,weight REAL,PRIMARY KEY(word,n)) WITHOUT ROWID;
CREATE TABLE vocab(word TEXT PRIMARY KEY,df INTEGER) WITHOUT ROWID;
CREATE TABLE alias(word TEXT,variant TEXT,PRIMARY KEY(word,variant)) WITHOUT ROWID;
CREATE TABLE focus(n INTEGER PRIMARY KEY,restrained INTEGER NOT NULL,recent INTEGER NOT NULL);
CREATE TABLE adapt(n INTEGER PRIMARY KEY,title TEXT,note TEXT,terms TEXT);
PRAGMA user_version=6;
"""


def vocabulary():
    # Use exactly the same synonym groups for the browser and CLI.
    text = (ROOT / "viewer/matching.js").read_text(encoding="utf-8")
    block = text.split("const synonyms=[", 1)[1].split("];", 1)[0]
    groups = re.findall("'([^']+)'", block)
    return sorted(
        {(word, alt) for g in groups for word in g.split() for alt in g.split() if alt != word}
    )


def add(db, x, meta):
    r, n = x["recipe"], x["number"]
    classic, other = x.get("classic", {}), x.get("other", {})
    choices = [
        x["collection"] if k == "collection" else x["visual"]["colour"] if k == "colour" else r[k]
        for k in FIELDS
    ]
    db.execute(
        "INSERT INTO look VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
        (
            n,
            x["id"],
            x["style"],
            x["title"],
            simple(x["style"]),
            *choices,
            r["signature"],
            classic.get("category"),
        ),
    )
    db.execute("INSERT INTO focus VALUES (?,?,?)", (n, x["simple"], bool(x.get("extension"))))
    if other:
        db.execute(
            "INSERT INTO adapt VALUES (?,?,?,?)",
            (n, other["title"], other["note"], json.dumps(other["terms"])),
        )
    names = x.get("styleAliases", [])
    aliases = classic.get("aliases", [])
    exact = aliases + names + ([x["title"]] if not x.get("extension") else [])
    db.executemany(
        "INSERT OR IGNORE INTO lookup VALUES (?,?)", [(simple(a), n) for a in exact if simple(a)]
    )
    phrases = {}
    if other:
        for term in other["terms"] + [other["title"]]:
            phrases[simple(term)] = 25
    for words, weight in [
        ([x["style"]], 110 if classic else 78),
        (aliases, 82),
        ([x["title"]], 23),
        (r["tags"], 27),
        (meta.get("terms", []), 29),
        (meta.get("language", []), 19),
        (names, 75),
    ]:
        for term in words:
            key = simple(term)
            if not key or (weight < 70 and (" " not in key or len(key) < 4)):
                continue
            phrases[key] = max(phrases.get(key, 0), weight)
    db.executemany(
        "INSERT INTO phrase VALUES (?,?,?)", [(k, n, v) for k, v in sorted(phrases.items())]
    )
    weights = {}
    for weight, text in [
        (11, x["style"]),
        (10, " ".join(aliases)),
        (8, " ".join(r["tags"])),
        (7, "classical classic classics " + classic["category"] if classic else ""),
        (6, x["title"]),
        (6, " ".join(choices)),
        (5, r["signature"]),
        (4, x["action"]),
        (3, x["mechanism"]),
        (1.5, " ".join((r["form"], r["surface"], r["optics"]))),
    ]:
        for term in tokens(text):
            weights.setdefault(term, weight)
    for weight, text in [
        (8.5, " ".join(meta.get("terms", []))),
        (5.7, " ".join(meta.get("language", []))),
        (4.8, x.get("description", "")),
        (6.8, " ".join(other.get("terms", []))),
        (9, " ".join(names)),
    ]:
        for term in tokens(text):
            weights[term] = max(weight, weights.get(term, 0))
    for term in tokens(r["timing"]):
        weights.setdefault(term, 1.3)
    db.executemany(
        "INSERT INTO token VALUES (?,?,?)", [(k, n, v) for k, v in sorted(weights.items())]
    )


def build(path):
    meta = json.loads((ROOT / "viewer/data/metadata.json").read_bytes())
    recipes = sorted((LIBRARY / "recipes").glob("*.json"), key=lambda p: int(p.stem))
    if len(meta) != len(recipes):
        raise ValueError("Viewer and recipe counts differ")
    db = sqlite3.connect(path)
    try:
        db.executescript(SCHEMA)
        db.executemany("INSERT INTO alias VALUES (?,?)", vocabulary())
        for p in recipes:
            data = json.loads(p.read_bytes())
            if p.stem != str(data["number"]):
                raise ValueError(f"Recipe number mismatch in {p}")
            add(db, data, meta[data["id"]])
        db.execute("INSERT INTO vocab SELECT word,count(*) FROM token GROUP BY word")
        db.commit()
        db.execute("VACUUM")
        if db.execute("PRAGMA integrity_check").fetchall() != [("ok",)]:
            raise ValueError("SQLite integrity check failed")
    finally:
        db.close()
    return len(recipes)


if __name__ == "__main__":
    with TemporaryDirectory(dir=LIBRARY) as tmp:
        path = Path(tmp) / "index.sqlite"
        count = build(path)
        path.replace(LIBRARY / "index.sqlite")
        print(f"Indexed {count} styles")

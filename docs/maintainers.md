# Working with the library

## Which files do I need?

- **Browse and copy** — Open `index.html` in the complete [release](https://github.com/petergpt/cpp-3d-styles/releases/tag/v1.0.0). It runs locally, including the video, with no server. Keep the extracted folders together. Bookmarks are browser storage. Back them up with **Download bookmarks** before moving to another location or browser.
- **Choose a look and work in C++** — The source checkout includes every recipe, still and build, with two sample films, 113 and 503. The command line needs Python 3.9 or later. No API key, model or media download is needed for lookup or extraction.
- **Use the skill elsewhere** — Copy the entire [code-to-video-cpp directory](../skills/code-to-video-cpp) to your agent's skills directory. For Codex, that can be `~/.codex/skills/code-to-video-cpp`. For Claude Code, use `~/.claude/skills/code-to-video-cpp`. Preserve any existing installation. Use the release copy for all the films, paired studies and teaching excerpts. The independent finished-film review step needs the reviewer and plugin described in [the skill](../skills/code-to-video-cpp/SKILL.md).

## Render a frame yourself

Run these commands from the repository root. Search and extraction use Python 3.9 or later with no extra packages.

```sh
python3 styles.py find "rain soaked neon reflections"
python3 styles.py show 503
python3 styles.py code 503
python3 styles.py extract 503 ./study-503
```

To render the frame where the tram crosses the stripes, use Bash, a C++20 compiler (`clang++`) and FFmpeg with `ffprobe` and `libx264`.

```sh
cd study-503
bash run.sh --preview 76
```

Open `src/126/scratch/c-076.png`. Run `bash run.sh` for all six seconds. The result is `clips/126c.mp4`.

For a standalone C++20 example, [Wet enamel and brass](../examples/wet-enamel/) shows how scratches and water droplets stay attached to a moving shutter.

[More style commands](../skills/code-to-video-cpp/references/atlas.md)

## What an agent reads

From the repository root, `python3 styles.py find "paper theatre lamp"` queries a 2 MiB SQLite index. Its default is three short suggestions. `show 426` reads one numbered JSON file. `code 426` gives the source locations. A copied recipe already contains the relevant direction. For an exact number, skip the search.

Run `python3 tools/trace_lookup.py` to print the files accessed, elapsed time and text lengths for an example query. The optional `--tokens` flag uses tiktoken with `o200k_base`. This measures instructions and returned text. A chat also has its own system messages, tool calls and history.

## Where to edit

| Path | Purpose |
| --- | --- |
| [library/recipes](../skills/code-to-video-cpp/library/recipes) | One JSON file per public number. For example, [503](../skills/code-to-video-cpp/library/recipes/503.json) maps to the stable ID `126c`. |
| [library/source](../skills/code-to-video-cpp/library/source) | The first 500 films share sets of four takes. Later projects carry a complete build per ID. Use `extract` to select the correct files. |
| [library/second](../skills/code-to-video-cpp/library/second) | Sixteen independent applications of a look to another subject. Try `python3 styles.py extract 113 ./percussion --new-subject`. |
| [Viewer](../viewer) | HTML, CSS, JavaScript and layout data. The offline edition uses the same public numbers and bookmark format as the hosted viewer. |
| [Search builder](../tools/index.py) | Combines recipe language, viewer synonyms and search hints into a local index. Rebuild after changing the vocabulary. |

## Work on a longer film

Start in [films](../films/). The Hong Kong short and Parkour have their own build tools. [Night Shift](../films/night-shift/) keeps one shared printer and one set of tools for 13 films. The edit for each film is in `filmNN/cut.json`. Keep the original programme IDs and shot IDs. A shot ID can contain a letter or a leading zero.

Run the lightweight tests below after a change. For a native check, run `python3 tools/proof.py 08` in `films/night-shift`, substituting the changed film number. This builds its cameras, renders a frame from each edited shot and synthesises the full score. Use `--all` on a Mac to check the entire collection. Keep build products and finished films out of Git.

For [Sora in C++](../films/sora-in-cpp/README.md), use `python3 tools/film.py --proof` inside its directory. The source ranges and the nine-shot edit live in `shots.json`. Use `python3 tools/extend.py --list` to check the longer ranges and `node music/render.cjs` to rebuild the soundtrack and offline editor. The [release](https://github.com/petergpt/cpp-3d-styles/releases/tag/sora-in-cpp-v1.0.0) contains only the finished C++ pictures and original music alongside the code. Package the source as below using `sora-in-cpp` in place of `night-shift`.

The [Night Shift release](https://github.com/petergpt/cpp-3d-styles/releases/tag/night-shift-v1.0.0) has its own source ZIP and individual MP4s. To package the sources, run the following from the repository root at the release commit. Check the extracted copy, including its licence, before publishing.

```sh
TZ=UTC git archive --format=zip --prefix=night-shift/ --mtime="$(git show -s --format=%cI HEAD)" \
  -o ../night-shift-source.zip HEAD:films/night-shift
```

## Verify a change

```sh
python3 tools/index.py
python3 -m unittest discover -s tests -v
```

Run `python3 tools/build_viewer.py` before testing changes to the browser templates in a complete extraction. The tests exercise every lookup, source extraction and source location. With the media present they also read every film envelope and check that the page matches the templates.

The original films were rendered at 1024 × 576 and 24 frames per second. The release includes compact H.264 viewing copies at the same dimensions. A recipe's `sha256` identifies the original print. Use the C++ project to make a fresh print. Compiler and encoder differences can change its bytes.

## Maintain a release

Git tracks the editable library. The larger media live in the release. To work with them beside a checkout, copy `viewer/media`, the skill's `assets`, `references/footage` and `references/render-library/assets` from the same release. These paths are ignored by Git.

The media use small JavaScript envelopes so a browser can open the globe directly from disk. The Python skill decodes one base64 payload without executing JavaScript. Each globe sheet follows catalogue order. Preserve IDs, numbers and order. A changed film also requires its replacement previews, diagnostic frame, downloadable build and regenerated motion sheets. The original media production pipeline and hosted account service are separate from this offline distribution.

Use `python3 tools/package.py /path/to/new.zip` in a clean checkout with the matching media present. It includes tracked files and the named media only. Test an extraction before attaching the ZIP to a release. Keep the hosted viewer's account data, deployment configuration and credentials out of the repository.

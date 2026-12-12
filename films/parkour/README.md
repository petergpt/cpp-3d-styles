# Parkour in C++

A five-shot reconstruction of Craig Federighi’s parkour sequence from the [WWDC24 keynote](https://developer.apple.com/videos/play/wwdc2024/101/). At frame 294, the glass stairwell turns into an architectural drawing. The runner, the reflections and the camera keep moving.

**554 frames · 18.485 seconds · 30000/1001 fps · 3840 × 2160 per view**

The C++ renders the picture on the CPU. You can build both the full-colour cut and the breakdown with **no reference movie, model downloads or network access**. The optional stacked comparison needs your own matching clip for the top picture and the sound.

## See the difference in five frames

Tested on an Apple Silicon Mac with the Xcode Command Line Tools, Python 3, FFmpeg and ffprobe. The stills need no Python packages. For movies use FFmpeg with libx264. The largest stacked export also needs 10-bit libx265 and the titles use macOS CoreText.

From the repository root, run the following. Stay in this directory for the remaining commands.

```sh
cd films/parkour
sh build.sh
sh reveal/build.sh
sh test.sh
python3 tests/smoke.py --stills work/stills
```

Open **`work/stills/294-crossing-colour.png`** and **`294-crossing-breakdown.png`** together. The first shows the lit set. The second uses changes in depth and brightness to draw the edges of the same stairs. The test writes a pair for each shot and checks that the last two pictures agree.

## Find the shot

| Frames, inclusive | Scene | Where to look |
| --- | --- | --- |
| 0–106 | The opening address, glance and first stride | [Atrium](units/atrium/atrium.cpp) · [Head motion](units/finale/address.inc) · [Speech](units/finale/speech.hpp) |
| 107–256 | The glass corridor and stairwell | [Reflections](src/reflection.h) · [Glass](units/descent/light.inc) · [Model stairs](reveal/steps.cpp) |
| 257–334 | The rail crossing | [Rail geometry](units/crossing/chamber.hpp) · [Architectural lines](reveal/architecture.hpp) |
| 335–464 | The vault and bank | [Camera](units/return/camera.hpp) · [Fast head turns](units/actionhead/performance.hpp) · [Material transitions](reveal/direction.hpp) |
| 465–553 | The stage landing and collar adjustment | [Stage](units/stage/stage.cpp) · [Hand rig](units/hands/rig.hpp) · [Collar](src/shirt.h) |

`python3 tools/print.py --list` gives the start and **exclusive** end for each shot. To inspect just the rail crossing, use these commands.

```sh
python3 tools/print.py work/crossing.mp4 --width 1280 --first 257 --end 335
python3 tools/print.py work/drawing.mp4 --width 1280 --first 257 --end 335 --special
```

## How the picture is built

1. **Fit the performance.** The original footage informed the camera, landmarks, light and timing. During authoring we tracked 478 facial landmarks, separated head rotation from expression, then checked the mouth and eyelids against trial renders. The source starts with the resulting [body curves](src/blocking.h) and [mouth controls](units/finale/delivery.inc). Depth and hidden surfaces are estimates from the five views. Raw tracking images, detector weights and fitting tools are outside this release.
2. **Build the frame.** The [body solver](src/anatomy.h) holds wrists and ankles in place as elbows and knees bend. C++ constructs the [face](units/finale/face.hpp), [hair](units/finale/silver.hpp), clothing and hands. Each set combines projected geometry, ray intersections and procedural shading. The [print camera](src/print.cpp) combines the passes and handles occlusion, shutter blur, lens softness and grain.
3. **Reveal the construction.** The [breakdown](reveal/direction.hpp) uses the same camera and performance. A band of light travels across the moving mesh. The [studio pass](reveal/studio.hpp) uses surface normals and shadows to give the figure a clay finish. The stairwell and rail crossing have their own geometry passes. The changes happen inside the scene before the final image is assembled.
4. **Write the movie.** [Python](tools/print.py) schedules frame ranges, splits jobs at the four cuts and checks each block. FFmpeg encodes the RGB stream. The output is silent.

## Render the full cuts

```sh
python3 tools/print.py work/colour.mp4 --width 3840 --jobs 3 --block 25 --crf 13 --preset fast --cache work/blocks
python3 tools/print.py work/breakdown.mp4 --special --width 3840 --jobs 3 --block 25 --crf 13 --preset fast --cache work/blocks
```

The two jobs share unchanged blocks. Repeat a command to resume it. Use `--jobs 1` if memory is tight. After editing C++, rerun the build commands. Use `--rebuild` to ignore cached blocks.

## Stack the original above the breakdown

Supply a local, aligned 16:9 BT.709 clip with 554 frames at 30000/1001 fps, timestamps starting at zero and a matching AAC track. Each input must be at least as wide as the requested panel. The first frame is the opening address and the last includes the collar adjustment. Trim your local copy to this excerpt before running the command.

```sh
python3 reveal/compare.py work/breakdown.mp4 work/comparison.mp4 --reference /path/to/clip.mp4 --width 3840
```

| Width | Finished comparison including two title bands | Codec |
| --- | --- | --- |
| 3840 | 3840 × 4800, two complete UHD views | HEVC Main 10 |
| 3072 | 3072 × 3840 | H.264 |
| 1920 (default) | 1920 × 2400 | H.264 |

[CoreText](reveal/slate.cpp) draws each label at export resolution. The [comparison tool](reveal/compare.py) checks the timing of both tracks, copies the reference audio once and verifies every AAC packet before saving. It cannot tell whether you chose the right opening frame. For a standalone render with that same soundtrack, run `python3 tools/original_audio.py work/colour.mp4 /path/to/clip.mp4 work/with-audio.mp4`.

## Licence and reference

The [MIT licence](LICENSE) covers the original C++ render, the material breakdown, the comparison tools and all source and documentation in this directory. For this grant, “Software” includes the original rendered pictures.

Apple’s keynote footage and audio remain excluded, even in a stacked comparison. This independent study is unaffiliated with Apple. The licence grants no rights to third-party material, trademarks or a person’s likeness. The checkout contains no finished videos, reference footage, audio recordings or system fonts.

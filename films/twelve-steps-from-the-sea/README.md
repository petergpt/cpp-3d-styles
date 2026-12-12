# Twelve Steps from the Sea · 離海十二步

Mei returns to Hong Kong at ninety with a map she drew at seven. She buried a tin twelve steps from the sea. The sea has moved.

**20 shots · 2,946 frames · 24 fps · 2:02.75 · stereo**

This is the source for the [final cut, V3](cut.json). The buildings, people, rain, reflections, camera moves and even the piano are made in code. No film footage, photographs, audio samples or model downloads are required.

## Render the night market

From the repository root, run these commands with Python 3.11+, FFmpeg with libx264 and AAC, ffprobe and a C++20 compiler. On Apple Silicon use the Xcode Command Line Tools. On Linux use g++.

```sh
cd films/twelve-steps-from-the-sea
python3 tools/preview.py
```

Open **`work/previews/09-market.mp4`**. The command builds just the fruit stall, the optical finish and the sound renderer. It renders the 60 frames that begin at 51.5 seconds and takes the same 2.5 seconds from the score.

For a quick still, run `python3 tools/preview.py 09 --frame 30`. The PNG goes in the same folder. Run `python3 tools/preview.py --list` for the shot numbers, timings and source folders.

## Give your agent a first edit

> Open `films/twelve-steps-from-the-sea` in the cpp-3d-styles repo. Render frame 30 of shot 09 and keep a copy. In a working copy, turn Mei’s umbrella deep blue. Keep the market lamps red, preserve the camera and rain, then render the same frame and show me both. Only render shot 09 with sound once the change looks right.

In [market/weather.h](market/weather.h), look for `int fabric=mat({UMBRELLA`. Try replacing the two fabric colours `0xab231b` and `0xc33424` with `0x1052bc` and `0x1c96f2`. Change the seam from `0x6a201c` to `0x13325c`. Run the preview command again. This changes the umbrella in the market shot only.

## Find a moment in the code

| Moment | Start here |
| --- | --- |
| The ferry crosses its own reflection | [Camera](skyline/main.cpp) · [Ferry](skyline/ferry.h) · [Water](skyline/water.h) |
| A red umbrella moves against the crowd | [Pedestrians](rainfall/people.h) · [Puddles](rainfall/water.metal) |
| A watch shop becomes a bank | [The shop](shop/main.cpp) · [Dial reflections](watch/reflection.metal) · [Mei’s reaction](reaction/reaction.h) |
| Rain falls from the market awning | [Drips](market/rain.h) · [Camera and light](market/market.cpp) · [Sound](score/weather.hpp) |
| The shells catch the light | [Lighting](shells/transport.metal) · [Hands and tin](tree/treasure.hx) |
| The shoreline returns | [Camera path](tree/rail.hx) · [Dissolve](tree/render.cpp) · [The embrace](tree/family.hx) |
| The last chord lands | [Instruments](score/instruments.hpp) · [Cue sheet](score/cues.hpp) |

## Rebuild the whole film

The full production runs on an Apple Silicon Mac with Metal ray tracing, Core Text and Core Graphics. Linux can render shots **03, 09, 11, 12b and 15** with `tools/preview.py`. You can also [build the soundtrack](score/README.md) separately. Compiler differences can change details such as the placement of fruit and the pattern of rain.

On the Mac, run the following from this directory to test all 20 shots and render a small MP4 with sound.

```sh
python3 tools/smoke.py --build --stills work/stills
python3 -u tools/print.py --width 512 --crf 15 --tag review --join Preview
```

Open `screening/Preview.mp4`. The [production notes](PRODUCTION.md) cover the two eras, all the camera setups, the 3840 × 1920 master, the 2160 × 1080 screening copy and verification.

## Licence

The [MIT licence](LICENSE) covers the complete original film, its score and sound effects, and the source and documentation in this directory. For this grant, “Software” includes the rendered picture and original soundtrack.

The checkout contains the source. You can render the film locally with the commands above. Third-party tools and system fonts retain their own terms.

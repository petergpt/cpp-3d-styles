# C++ 3D Styles

**630 short films with working C++**. Find a look you love, see how it works and use it in a scene of your own.

[![The globe of animated styles opens into a rainy street. A tram passes and its lights ripple across the road.](docs/viewer.webp)](https://github.com/petergpt/cpp-3d-styles/releases/download/v1.0.0/demo.mp4)

[Download the complete library (about 1 GB)](https://github.com/petergpt/cpp-3d-styles/releases/download/v1.0.0/cpp-3d-styles.zip) · [Watch the 20-second demo](https://github.com/petergpt/cpp-3d-styles/releases/download/v1.0.0/demo.mp4) · [Open the private viewer](https://cpp-3d-styles.petergostev.chatgpt.site/)

## Try it

Unzip the complete library and open **index.html**. Drag the globe, zoom in or search for a look. A heart saves a favourite in this browser.

Try **503 · Wet streets at night**. Watch the tram turn. Its headlamp breaks into streaks in the puddles, then disappears where the road is dry. Click **Copy recipe**. It gives your agent the material, lighting, camera and motion behind the shot. Paste it alongside a new idea.

```text
Move the scene to an empty ferry terminal before sunrise.
Keep the way the light breaks across wet concrete. Let a ferry
swing into view, then reveal one bicycle waiting at the gate.
```

## Give the repository to an agent

Copy this into a chat with an agent that can read the repository. You can also attach the [standalone skill (33 MB)](https://github.com/petergpt/cpp-3d-styles/releases/download/v1.0.0/code-to-video-cpp.zip).

```text
Use the attached Code to Video (C++) skill or open
https://github.com/petergpt/cpp-3d-styles and follow AGENTS.md.
Find three looks for a paper theatre lit by a single lamp.
Tell me how each would move. Recommend one and show me its
recipe before we render anything.
```

Already chose a look? Give your agent the copied recipe and the **C++ source** from the menu beside **Copy recipe**.

The [skill](skills/code-to-video-cpp/SKILL.md) searches locally. It returns up to three matches and opens one recipe at a time. The standalone ZIP includes every C++ project and two example videos.

<details>
<summary>Try the code yourself</summary>

Run these commands from the repository root. Search and extraction use Python 3 with no extra packages.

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

[Style commands](skills/code-to-video-cpp/references/atlas.md) · [Repository guide](docs/maintainers.md)

</details>

The source checkout includes every recipe, reference frame and C++ project. The complete download adds the offline viewer and film references. The hosted viewer has its own access list.

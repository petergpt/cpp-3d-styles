# Production notes · Twelve Steps from the Sea

[Start with one shot](README.md) · [Edit list](cut.json) · [Sound cues](score/README.md)

## The cut

The [edit list](cut.json) records each shot’s clock and trim. In [tools/print.py](tools/print.py), `SPECIAL` routes 02 to `rainfall` and 07 to `watch`. Shot 04 also passes through `passenger`. Run `python3 tools/preview.py --list` to see the effective renderer for each shot. Timecodes there use minutes, seconds and frames at 24 fps. The table below uses decimal seconds.

| Time | Source | Camera and action |
| --- | --- | --- |
| 0:00.00 | skyline, rainfall | A pier clears the lens. The ferry cuts across its own reflection. A red umbrella moves against the flow. |
| 0:13.50 | keepsakes | A child's directions and a drawing of a watch shop. |
| 0:19.50 | tram, passenger | Stay behind Mei. A circular ornament survives above a balcony between glass offices. A passing tram reveals the same balcony against the open sky of her childhood. |
| 0:35.25 | shop, watch, reaction | Her father lifts the shutter. After the watches, a wider view reveals the row of small shops. The light turns green. The little tiled roof survives over a bank, surrounded by towers. Focus returns to Mei. |
| 0:51.50 | market, skyline | Red lamps echo the umbrella. A high view narrows to a sliver of water between apartment blocks. |
| 1:01.50 | keepsakes, street | The map returns. Surf gives way to a brass marker in the wet pavement. |
| 1:12.50 | pace, approach | She corrects her stride. The heel contacts at street level fall on local frames 31, 54, 74, 93 and 111. The wide continues with seven on frames 15, 33, 51, 69, 87, 106 and 127. She slows, lifts the umbrella and reaches into the shadow of the tree. |
| 1:24.50 | tree, touch, shells | Mei brushes aside the leaf litter and pries up the lid. The camera tracks back from the shells to her hands. |
| 1:42.25 | tree | The shot continues beyond the rim of her glasses. The bay returns first, then the embrace. |
| 1:57.25 | finish | Title and fade. |

## The crossing

From 0:46.04 to 0:48.29 the two streets share a moving camera. Glass towers gather above the tiled roof. The old lettering fades into the varnish before the bank sign lights up. The pedestrian signal changes at 0:47.29. The wet road catches the last of the new light. Mei and her umbrella remain in the foreground throughout.

## The ending

At 1:12.50 Mei moves her weight before lifting a shoe. The short check in her stride happens close to the ground. Heel, sole and toe take the load in turn. The wider view continues the same step, then follows her to the tree. Her fingers meet the bark on the last frame of that view.

At 1:24.50 a mat of damp leaves conceals the painted lid. The hand catches the nearest fold first and pushes the rest aside. One corner of the tin stays banked in grit. The subsequent close-up keeps the small slip of her thumb against the metal.

At 1:34.75 the camera looks into the open tin. It eases back until both hands are visible and the tin settles into her lap. Shots 16 and 17 share one moving camera, hand pose and focus track. Her glasses and hair pass in front of the tin on a separate depth layer so that the out-of-focus silhouette admits light through the edge of the lens.

At 1:47 the older banyan and the shoreline tree share the wall joints, root paths and main forks. The younger tree has narrower flutes and buttresses. Light reaches the waterfront before the traffic gives way to the boats. For a beat the older Mei sits by the sea alone. She shifts her weight just enough to align her head with the child’s. From 1:47.47 to 1:49.59, her silver hair gives way to the dark bob and ribbon. Her father comes into view a fraction later. The water, boats, tree and wall continue moving on one clock.

At 1:53 Mei hugs her father around the waist. His chest turns towards her, his arm draws her in and he rests his head against hers. His free hand stays on the stone. The sleeve and shirt share a seam around his shoulder. Mei’s upper arm guides his hand, and the moving cloth of his shirt supports her palm and fingertips as they settle.

## Rain and light

The C++ renderer uses Metal ray tracing for the crossing, watches and light inside the tin. The other shots use their own lighting and shadow calculations. The Objective-C++ code compiles the Metal shaders at runtime. The lighting programs return code 78 if the process cannot reach a compatible GPU.

**02 · The crossing.** The crane looks across Mei’s umbrella at a slight angle, then climbs towards a more vertical view. Puddle reflections use the actual moving canopy and pedestrian geometry. The water also reflects a model of the surrounding windows, signs and sky. A heel and toe send out separate disturbances. Wind carries rain through the camera’s field of view during the shutter interval. The paving, drains and dropped kerb appear as the view widens. Keep all four Metal sources next to `rainfall/render`.

**07 · The watches.** At each frame, the camera sees a different part of the brass and silver. Rays from the metal pick up the nearby case, chain and display, with a wider spread over worn surfaces. The hands and raised rim cast soft shadows on the dial. The display glass sits in front of these reflections. Keep `watch/reflection.metal` alongside `watch/render`.

**16–17 · The shells.** Each shell rests on three points against the creased liner. The light calculation follows the geometry of the shells, paper, tin and ribbon. It traces the direct light and makes three passes for diffuse light reflected between surfaces. As the light through the leaves shifts, each frame combines the stored responses to sun and sky. The shell ridges still catch highlights from the moving camera.

`sh shells/build.sh` regenerates the lighting in `shells/light.bin` as part of the build. Repeat that step after changing the contents of the tin, surface colours or light directions. The cache and executables are generated locally and stay out of Git. Different GPU drivers and compilers can produce small differences in floating-point results.

## Working on a shot

The scene programs take `./render SHOT WIDTH HEIGHT TOTAL FIRST COUNT` and emit top-down RGB24. The source clock is `TOTAL`. Only frames in the interval starting at `FIRST` and lasting `COUNT` frames are written. The passenger pass consumes the tram view. The final pass shapes the highlights, shadows, halation, grain and closing fade. For the 4K picture this pass outputs 16-bit RGB channels to the encoder through `--rgb48`. The title uses its own direct RGB24 pipeline. `tools/smoke.py` handles these passes automatically.

The models, surfaces, lettering placement, weather, water and camera paths are computed in the production code. Some mesh, raster and material routines in the watch shop came from the earlier Sea Star Hotel C++ study. No photographs, footage, remotely served files or recorded sound are needed. The city and characters are fictional, with landmarks composed for the story.

`score/` has the instrument and sound models, the room treatment, and the frame-to-sample cue sheet. A frame spans 2,000 stereo sample pairs at 48 kHz. See [the score notes](score/README.md) for stems and sync checks. Print gain is +1.50 dB before AAC encoding.

## The writing and the two eras

Mei’s map and the two slips keep their English. “Daddy” and “Me” identify the two figures separately. An English education for a Hong Kong girl was a minority experience, but a plausible one. In 1939 about 13% of girls enrolled in school were in English schools, according to [the historical enrolment figures in Urban History](https://www.cambridge.org/core/journals/urban-history/article/modern-woman-and-the-household-hygiene-urban-education-and-the-ywca-in-hong-kong-192141/3F5FE1E8B9152A347C56C98996999BF6). The family’s daily language and the Chinese characters in her name are left open.

The two moments are 83 years apart. For continuity the shop is imagined before the wartime occupation, when the English on the frontage fits. [The Hong Kong Government Records Service](https://www.grs.gov.hk/ws/erp/japanocc/eng/eve03.htm) documents the 1942 order to cover or remove English from public signs. No year is printed on the map. The street scene is a memory seen from the present crossing.

The [Antiquities Advisory Board assessment of 20–22 San Lau Street](https://www.aab.gov.hk/filemanager/aab/common/historicbuilding/en/267_Appraisal_En.pdf) describes a 1930s terrace with pitched Chinese-tile roofs. It informed the roof material and rhythm of adjoining shops. Wing Kee and its smaller waterfront row are fictional. The camera at the crossing keeps the same kerb, signal, roof ridge, number 63 and umbrella throughout the dissolve. Mei waits in the present throughout.

The modern skyline uses 怡和大廈 for Jardine House. See [the M+ architects’ archive](https://www.mplus.org.hk/en/collection/archives/drawings-and-photographic-materials-jardine-house-19711973-connaught-place-central-hong-kong-ca71-6/) for the name change. The title 離海十二步, Wing Kee’s 永記鐘錶, the fruit seller’s 砂糖桔 and the street marker 舊海岸線 remain in traditional characters.

## Rebuild the film

The production used an Apple M4 Pro. Run the commands in the film folder. You need Apple Silicon with Metal ray tracing, Xcode Command Line Tools with C++20, Python 3.11 or later, FFmpeg and ffprobe. For both outputs the encoders are libx264, 10-bit libx265 and AAC. Core Text and Core Graphics draw the titles and street signs using installed fonts. Font availability can affect the lettering.

### Build and test every shot

This compiles the renderers, builds the light cache, renders a graded frame from each shot, checks edit boundaries against the score and synthesises one second of stereo. The optional second command renders the embrace at 1:53 using the built executables.

```sh
unset SHUTTER SKYSAMPLES PACE_SAMPLES SCORE_STEM
python3 tools/smoke.py --build --stills work/stills
python3 tools/smoke.py --select 17 --frame 258 --width 2160 --stills work/stills
```

### Render a complete preview

To test the cut at 512 × 256, use the following command after the build. It checks every shot, regenerates the score and decodes the assembled movie to check for errors. For a native 2160 × 1080 render, set `--width 2160` and choose a new tag and output name.

```sh
python3 -u tools/print.py --width 512 --codec h264 --crf 15 --preset medium --vthreads 2 --jobs 3 --tag review --join "Preview"
python3 tools/check_print.py "screening/Preview.mp4" --out work/review/audit.json
```

### Render the 4K master and screening copy

The original V3 edit reused 13 native shots and replaced seven (08, 12b, 13, 14, 15, 16 and 17). A fresh build renders all 20 from source. It needs no earlier print. Compiler, driver, font and encoder differences can change the result.

```sh
unset SHUTTER SKYSAMPLES PACE_SAMPLES SCORE_STEM
python3 -u tools/print.py --width 3840 --codec hevc --crf 16 --preset medium --vthreads 2 --jobs 3 --tag prints
python3 -u tools/conform.py
```

The print command streams the scene and lens passes into FFmpeg. Each shot goes into `work/prints` with a record of the executables, settings and SHA-256 digest. After an interruption, run the same command. Verified complete shots can be reused. Use `--jobs 1` to limit memory use.

The conform command builds the stereo score, joins all 2,946 pictures without another encode, and checks both films. If an approved movie is available, pass it to `tools/conform.py` with `--sound` to reuse the exact AAC packets. The delivered master and its smaller copy retain the approved stereo mix. A new build of the score or a different encoder can change the audio bytes. The frame clocks, room model, cue sheet and print gain are in the source.

The master is `screening/Twelve Steps from the Sea - V3 - 4K.mp4`, 3840 × 1920, 24 fps, HEVC Main 10 with Rec. 709 primaries, transfer and matrix. The screening copy is `screening/Twelve Steps from the Sea - V3 - 2160x1080.mp4`, downsampled with Lanczos from the master and encoded in H.264. Both retain the full 2:1 composition. The stereo track has 5,892,000 sample pairs at 48 kHz.

For frame-accurate seeking on the Mac, `tools/seek.py` indexes the start of each shot and any other keyframes with no preceding pictures still waiting to be shown. The final checks compare every encoded picture and timestamp with the separate shot files and verify the stereo mix. The seek points are recorded in `work/checks/master.json`.

Use `python3 tools/conform.py check-master check-screen` to repeat the checks after assembly. The reports in `work/checks` include picture timestamps, exposure, per-shot motion, loudness, true peak, stream metadata and file digests. For a new assembly in the same output folder, first save any prior movies you want to keep. `--force` allows replacement after the new streams have been checked.

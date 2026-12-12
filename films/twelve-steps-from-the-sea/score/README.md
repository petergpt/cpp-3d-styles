# Twelve Steps from the Sea

The C++ renderer makes the complete stereo soundtrack from the score and acoustic models in this folder. It reads no recordings, samples, MIDI or instrument libraries. The optional audition script creates a listening copy at print gain.

## Run

Run these commands from `score/`. Use `sh build.sh` with Clang, or `CXX=g++ sh build.sh` on Linux. Pipe `./render 122.75` into the film encoder as interleaved little-endian 32-bit float PCM at 48,000 Hz, two channels, with no header. Each frame at 24 fps uses 2,000 sample pairs.

`./render 122.75 41 3.25` returns the watch insert. Every excerpt preserves the original phase, room tails, gain and random events. Omitting the length returns everything from the offset to the end.

## Current cut

The 20 shots run 2,946 frames or 122.75 seconds. The uncompressed stereo mix contains 5,892,000 sample pairs and 47,136,000 bytes. The final AAC soundtrack, after +1.50 dB of print gain, measures −21.6 LUFS integrated and −3.9 dB true peak. Loudness range is 21.6 LU. The raw mix used no peak limiting.

| Picture action | Film frame | Seconds |
| --- | ---: | ---: |
| Oncoming tram bell | 671 | 27.958 |
| Shutter starts and stops | 858–929 | 35.750–38.708 |
| Three close clock ticks | 990, 1014, 1038 | 41.250, 42.250, 43.250 |
| Green light | 1135 | 47.292 |
| Rain drops off the market canopy | 1288 | 53.667 |
| Surf on asphalt, then traffic returns | 1560, 1622 | 65.000, 67.600 |
| Five footfalls at ground level | 1771–1851 | 73.792–77.125 |
| Seven footfalls in the wide shot | 1869–1981 | 77.875–82.542 |
| Hand reaches the tree roots | 2022 | 84.250 |
| Tin seal gives, then lid catches | 2172, 2262 | 90.500, 94.250 |
| Shells enter the light | 2385 | 99.375 |
| Water returns | 2572–2641 | 107.167–110.042 |
| Child leans into her father | 2739 | 114.125 |
| Title | 2814 | 117.250 |

## Change the cut

`Cut::frame` in `cues.hpp` is the list of absolute frame boundaries from the parent folder's `cut.json`. The final entry is the exclusive endpoint. Update the list for a new edit and pass the new duration to the renderer. For a proportional retime, just give the renderer a different duration. Pitch, resonance times and impact speeds stay natural.

The named events below the edit points handle picture sync. Rebuild with `METER=1 sh build.sh` and run `./check --cues` for seconds, nearest picture frame and audio sample. Both indexes start at zero. For another duration use `./check --cues DURATION`.

## Listen and check

- `sh audition.sh` builds the meter and creates the full stereo AAC mix at 256 kbit/s. The listening file already includes +1.50 dB of print gain.
- Set `SCORE_REPORT=1` for per-shot levels on stderr. With the optional meter built, `./render 122.75 | ./check 122.75` also checks stereo phase, mono balance, DC and exact length.
- Set `SCORE_STEM` to one of `rain`, `sea`, `harbour`, `tram`, `street`, `steps`, `shop`, `paper`, `tin` or `music` to isolate a layer. Leave it unset for the print master.

## Sound

Rain, traffic and surf have independent perspective and level curves. The mix lets them recede when Mei notices a small sound. The clock, paper, tin and shoes retain their original timestamps. The final sea is soft underneath the bowed line.

A-flat rises to D-flat over the child's map. The same pair appears an octave lower between ticks at the watch, then very quietly over the shells. Only the footsteps set the pulse on the way to the tree. The piano drops out for the loose grit, the tin and the first sight of the shells. A single cello joins the piano as the light changes. The final chord lands as the child leans into her father.

`instruments.hpp` holds the notes and instrument models. `objects.hpp` models impacts and friction. `weather.hpp`, `city.hpp` and `keepsakes.hpp` stage the exterior, vehicles and close movements. `stage.hpp` supplies the microphones and two acoustic spaces. `render.cpp` filters subsonic rumble, fades the film edges and guards against peaks.

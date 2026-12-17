# Fetch · After hours

The guard walks out and the light goes. One ear lifts in close-up. The painted hand opens, then the first bounce and a flurry of feet wake the painting.

| Screen time | Picture | Original frame range at 24 fps |
| --- | --- | --- |
| 0–1.542 s | The painting and its neighbours | 129–165 |
| 1.542–2.500 s | The sleeping dog and the ear movement | 193–215 |
| 2.500–9.500 s | The girl lets go. The dog is upright by 4.5 seconds. | 264–431 |
| 9.500 s onward | The five painted worlds and the journey home | 432–2735 |

The cut removes 204 frames. The release and first bounce land at 3.00 and 3.68 seconds. All performances keep their original speed.

The sound program plays the 114-second score and the rebuilt effects on the actors' original clock. The gallery tail bridges the cut to the ear. The hand takes over at the end of a quiet crossfade from 1.970 to 2.300 s. After that, sound and picture both read 8.500 seconds ahead of screen time.

A shared footfall table in `../sea/footfalls.hpp` drives the returning dog's four contacts. The wood of the frame gets two distinct steps. At 75.712 s a white paw touches carpet while the hind legs are still in the reflection. The same score motif and bounce return in the morning. The stop under the white paw ends the chase at 95.000 s.

Run `sh build.sh --print` in this directory for the 48 kHz stereo release with 704 samples of compensated AAC priming. Run `./render --cues` for screen times and sample numbers. A solo can be printed with `SCORE_STEM=paws ./render 105.5 > paws.f32`. All solos and the mix use the same seeds.

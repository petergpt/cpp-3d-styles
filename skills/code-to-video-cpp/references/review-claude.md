# Review with Claude

In Claude Code, Claude Opus 5.5 can be the independent reviewer in the [release workflow](filmmaking.md#independent-review-and-release). Claude reads still images. It cannot play a video or hear sound. The reviewer works from frames and sound measurements taken from the delivered encode with FFmpeg.

**Start a cold reviewer.** Open a fresh subagent running Claude Opus 5.5. Give it only the path to the encode, the playback details and the commands below. Keep the brief, shot studies, earlier reviews and user feedback out of its first reading. Confirm it can open one sheet before the review starts. Label a returning reviewer’s assessment as informed.

**Read the file.** Check the streams, frame rate, frame count and duration.

```sh
ffprobe -v error -show_entries stream=codec_type,codec_name,width,height,r_frame_rate,nb_frames,duration,sample_rate,channels -of compact film.mp4
```

**See the whole film in order.** At 24 fps each sheet holds one second, read left to right and top to bottom. Read every sheet in order before judging any part. For a long cut, add `select='not(mod(n\,4))',` before `scale` for a first reading at a quarter of the cadence. Then return to each sequence at full cadence.

```sh
mkdir -p review/sheets
ffmpeg -v error -i film.mp4 -vf "scale=256:-2,tile=6x4" -fps_mode passthrough review/sheets/%04d.png
```

**Inspect critical actions at source cadence.** Export native frames around each decisive action, contact and suspect join. Compare neighbouring frames for popping, sliding contact, flicker and unstable detail. One image per shot cannot establish motion quality.

```sh
ffmpeg -v error -ss 4.5 -t 1 -i film.mp4 review/join-%03d.png
```

**Measure the sound.** The spectrogram shows when each sound starts and how it decays. Match its onsets to the frames of the action that should cause them. The loudness report gives the integrated level and true peak. Silence detection finds gaps and confirms a silent film.

```sh
ffmpeg -v error -i film.mp4 -lavfi showspectrumpic=s=1600x600:fscale=log:legend=1 review/spectrum.png
ffmpeg -nostats -i film.mp4 -af ebur128=peak=true -f null - 2>&1 | tail -12
ffmpeg -nostats -i film.mp4 -af silencedetect=n=-50dB:d=0.3 -f null - 2>&1 | grep silence_
```

These checks cover sync, gaps, level, clipping, silence and the final decay. They cannot tell whether a sound is believable, synthetic or misplaced. Ask a person to listen to the encoded mix for that judgment. Without a listener, report the sound review as unverified.

**Report.** Give separate decisions for story, photography, performance and sound, each with a time or frame and a reason. Record the exact file, the ranges and frames viewed, the sound checks run and any gaps. The reviewer’s explicit KEEP covers the picture. The sound needs a listener’s KEEP or a note that it is unverified.

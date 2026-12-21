# Motor arm study

A seated figure holds the left arm out for ten seconds. A cut at frame 300 switches to the right arm, which slowly drifts down. This silent, fixed-camera study pairs each rendered frame with the joint positions used to draw it. The motion is scripted and inspired by items 5a and 5b of the NIH Stroke Scale. It uses no patient data and has no clinical validation. The amount of drift is an animation choice, not a scoring rule.

## Render on Windows

Use Windows 10 or 11 with Media Foundation, the Windows SDK, Visual Studio 2022 Build Tools with C++ support, and Python 3.9 or newer. The two command files assume the default Build Tools installation path. Edit the path to `VsDevCmd.bat` if necessary.

Keep the [Paris shot](../sora-in-cpp/shots/paris/) from this checkout. From this directory in PowerShell run:

```powershell
.\face.cmd
.\make.cmd
.\arm.exe still
.\arm.exe
python verify.py
```

- `face.cmd` copies the Paris headers to `build/` and adapts the copies for the wider view, transparent background and pose controls. It renders 17 head poses at five eyelid positions. Reuse this cache when only the arm motion changes.
- `make.cmd` builds the body renderer. The optional `still` pass produces `left.png` and `right.png` with a neutral head pose.
- The full pass writes `NIHSS_Motor_Arm.mp4` (H.264, 1920 × 1080, 30 fps), `NIHSS_Motor_Arm.png` (frame 479) and `NIHSS_Motor_Arm.csv`. Keep generated outputs out of Git.
- `verify.py` checks the video container, dimensions, frame count, duration and 1,800 coordinate rows. It also checks segment lengths, projected positions and wrist motion.

## How it works

`actor.hpp` sets the pose and breathing. `rig.hpp` defines the shoulder spacing, eye-to-shoulder height and bone lengths. These proportions were measured from the [MakeHuman hm08 reference](https://github.com/makehumancommunity/makehuman/tree/master/makehuman/data) using joint centres from the default skeleton, blending the young and old male targets at 57% and 43% and scaling by 1.06. No external mesh or rig is needed at runtime.

`surface.hpp` extracts connected meshes from implicit surfaces. `skin.hpp` deforms each arm from the upper arm through the fingers. `jersey.hpp` moves the sleeve with the reaching shoulder. `portrait_pass.hpp` blends cached views of the head into the depth-buffered scene. The portrait and body are aligned for this particular camera. Clothing folds and shoulder motion are approximations.

## Read the tracks

Each frame has one row per active shoulder, elbow and wrist. `frame` starts at zero and `t_s` resets at the cut. World coordinates are in metres, with positive X towards the figure's left, Y up and Z forward. Pixel positions are measured from the top left and describe the projection even if clothing hides the joint. The resting hand can leave the frame.

#pragma once
// Joint landmarks measured on a blended adult MakeHuman hm08 model.
// See README.md for reference proportions. Lengths in meters.
namespace rig {
 constexpr double eyeGap=0.247350, halfSpan=0.195210;
 constexpr double humerus=0.2612443, forearm=0.2614196;
 constexpr double restY=1.210-eyeGap;
 constexpr double restZ=.01653;
 // Slight scapular advance on the reaching side, receding with drift.
 double lift(double down){return .012-.014*down;}
 double advance(double down){return .029-.032*down;}
}

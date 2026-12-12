#pragma once
#include <array>
#include <cstddef>

// Screen-space framing and the anatomical rotation of the skull are separate
// curves. The knots mark changes of direction, footfalls, reaches and apexes.
// Position is in 1600 x 900 camera units. Rotation is in degrees. Unwrapped
// yaw lets the runner finish his turn in the stairwell without spinning back.
namespace action_head {
struct Triple {
    double x, y, z;
    constexpr Triple operator+(Triple b)const{return {x+b.x,y+b.y,z+b.z};}
    constexpr Triple operator-(Triple b)const{return {x-b.x,y-b.y,z-b.z};}
    constexpr Triple operator*(double k)const{return {x*k,y*k,z*k};}
};
struct Key { double frame; Triple value; };
struct Pose { Triple framing, turn; };

// Solve for continuous acceleration between the controls. The cuts are
// independent, so the lens never interpolates across an edit.
template <std::size_t N> struct Curve {
    std::array<Key,N> keys{};
    std::array<Triple,N> curvature{};
    constexpr Curve(const Key (&src)[N]) {
        std::array<double,N> upper{};
        for(std::size_t i=0;i<N;++i)keys[i]=src[i];
        for(std::size_t i=1;i+1<N;++i){
            const auto a=keys[i-1],b=keys[i],c=keys[i+1];
            const double left=b.frame-a.frame,right=c.frame-b.frame;
            const Triple dv=(c.value-b.value)*(1/right)-(b.value-a.value)*(1/left);
            const double inverse=1/(2*(left+right)-left*upper[i-1]);
            upper[i]=right*inverse;
            curvature[i]=(dv*6-curvature[i-1]*left)*inverse;
        }
        for(int i=int(N)-2;i>0;--i)
            curvature[i]=curvature[i]-curvature[i+1]*upper[i];
    }
    Triple operator()(double frame)const {
        if(frame<=keys.front().frame)return keys.front().value;
        if(frame>=keys.back().frame)return keys.back().value;
        std::size_t i=0;
        while(keys[i+1].frame<frame)++i;
        const double h=keys[i+1].frame-keys[i].frame;
        const double b=(frame-keys[i].frame)/h,a=1-b;
        const Triple chord=keys[i].value*a+keys[i+1].value*b;
        return chord+(curvature[i]*(a*a*a-a)+curvature[i+1]*(b*b*b-b))*(h*h/6);
    }
};

// Descent — horizontal centre, ear-axis height, apparent scale.
inline constexpr Key DescentPath[] = {
    // Head clears the top of the frame behind his shoulder.
    {124,   {   797,     -4,  208.5}},
    {125.5, {   850,     47,  193.5}},
    {128,   {   887,     87,    174}},
    {132,   { 931.5,  186.5,  156.5}},
    // He banks towards the glass.
    {136,   {   939,  264.5,    137}},
    {140,   { 899.5,    294,    115}},
    {145,   { 781.5,  333.5,    100}},
    {149,   {   739,  414.5,     97}},
    // He ducks behind the glass and checks the next landing.
    {153, { 682.5,    457,   94.5}},
    {157, { 586.5,  457.5,     91}},
    {161, {   543,    439,   89.5}},
    {165, { 563.5,    392,   87.5}},
    {168, { 588.5,  376.5,     86}},
    {172, { 662.5,  396.5,     86}},
    // Shoulders twist on the left-hand plant.
    {176, {   688,    393,     81}},
    {182, {   687,  440.5,     68}},
    {189, { 671.5,    342,     63}},
    // Drop into the lower stairwell.
    {195, {   660,    278,   57.5}},
    {200, { 680.5,    309,     54}},
    {204, {   681,  366.5,   50.5}},
    {208, { 680.5,    389,     48}},
    // Push away and wind up the turn.
    {216, {   695,  336.5,   45.5}},
    {222, { 669.5,    254,   46.5}},
    {227, { 670.5,  218.5,   47.6}},
    // The runner reappears in profile.
    {231, { 692.5,    202,   45.6}},
    {236, {   729,  185.5,   47.5}},
    {244, { 768.5,    176,   48.5}},
    {250, {   746,    185,     54}},
    {256, {   718,  237.5,   59.5}},
};
// Yaw, pitch and roll.
inline constexpr Key DescentAngles[] = {
    {124, {  -169,     12,    -20}},
    {131, {  -168,     14,    -14}},
    {137, {  -147,     13,    -18}},
    {145, {  -128,     12,    -27}},
    {151, {  -133,     14,    -30}},
    {157, {  -151,     14,    -25}},
    {163, {  -159,     16,    -15}},
    {169, {  -157,     16,    -18}},
    {176, {  -186,     19,     13}},
    {182, {  -203,     16,     20}},
    {188, {  -198,     18,     14}},
    {196, {  -169,     18,     -7}},
    {203, {  -162,     17,    -15}},
    {210, {  -134,     14,    -19}},
    {216, {  -126,     10,    -21}},
    {222, {  -146,     18,    -25}},
    {230, {  -180,     25,      2}},
    {236, {  -214,     20,     27}},
    {241, {  -248,      1,     50}},
    {248, {  -279,     -3,     53}},
    {253, {  -311,     14,     41}},
    {256, {  -327,     26,     31}},
};
inline constexpr Curve DescentPosition(DescentPath);
inline constexpr Curve DescentRotation(DescentAngles);

// Vault — horizontal centre, ear-axis height, apparent scale.
inline constexpr Key VaultPath[] = {
    // Cut across the atrium to the outstretched arms.
    {257, {   817,    374,   58.5}},
    {264, { 797.5,    337,   63.5}},
    {270, {   779,    272,     64}},
    // At the apex he looks down for the rail.
    {275, {   756,  242.5,   64.5}},
    {280, {   740,    282,     67}},
    {284, {   739,    373,   69.5}},
    {288, { 747.5,  458.5,   67.5}},
    // Compress into the landing.
    {293, {   771,    487,   67.5}},
    {300, {   816,  511.5,     67}},
    // Weight transfers to his hands.
    {305, { 846.5,  478.5,     67}},
    {310, { 934.5,    346,     74}},
    {314, {   969,  247.5,   77.5}},
    {317, { 996.5,    208,     81}},
    // The chin tucks toward the near shoulder.
    {321, {1030.5,  197.5,     82}},
    {324, {1003.5,  223.5,     82}},
    {327, {   960,  274.5,     77}},
    // Lift just before the cut.
    {330, {   879,  288.5,   75.5}},
    {332, { 854.5,  276.5,     80}},
    {334, {   838,  234.5,   84.5}},
};
// Yaw, pitch and roll.
inline constexpr Key VaultAngles[] = {
    {257, {    26,     33,     29}},
    {265, {    13,     46,     11}},
    {275, {     9,     46,     10}},
    {282, {    10,     39,      5}},
    {285, {    25,     34,      6}},
    {289, {    63,     20,     21}},
    {296, {    81,     16,     34}},
    {302, {    91,     15,     36}},
    {308, {    81,      8,     37}},
    {312, {    89,      1,     59}},
    {317, {   101,     -3,     66}},
    {320, {   102,     -3,     71}},
    // The far ear disappears first. Look beyond the hands before the
    // knees pass under the chest, then sight the next rail.
    {323, {   107,     -1,     64}},
    {326, {   129,      4,     42}},
    {328, {   140,      8,     35}},
    {331, {   122,      9,     33}},
    {334, {    94,      8,     42}},
};
inline constexpr Curve VaultPosition(VaultPath);
inline constexpr Curve VaultRotation(VaultAngles);

// Return — horizontal centre, ear-axis height, apparent scale.
inline constexpr Key ReturnPath[] = {
    // Reveal from behind the concrete wall.
    {342, {   758,  301.5,   39.5}},
    {346, {   779,    338,   41.5}},
    {351, {   802,    413,     43}},
    // Short steps across the landing.
    {354, {   811,    430,   43.5}},
    {360, {   820,  402.5,     44}},
    {366, {   822,    387,   46.5}},
    {373, { 807.5,    394,   48.5}},
    // He sights the low wall.
    {379, {   796,  410.5,   50.5}},
    {383, {   790,  410.5,   52.5}},
    {390, { 799.5,    438,     56}},
    // Hands plant and the crown turns towards camera.
    {393, {   814,    425,   59.5}},
    {397, { 845.5,  392.5,   64.5}},
    {401, {   875,    410,     72}},
    {406, { 902.5,  345.5,     77}},
    // The head rises out of the vault.
    {413, { 962.5,  257.5,   88.5}},
    {417, {   992,    278,    103}},
    {422, { 998.5,  290.5,    118}},
    {426, { 989.5,  253.5,  127.5}},
    // Forward gaze gives way to near profile.
    {431, {   924,    244,  130.5}},
    {437, { 742.5,    204,    136}},
    {441, {   657,  254.5,  139.5}},
    // He dips into the last push.
    {444, {   654,    282,  139.5}},
    {446, {   670,  267.5,    139}},
    {449, { 714.5,    269,    137}},
    {451, {   770,    295,  131.5}},
    // Forearm crosses the brow.
    {454, { 833.5,  295.5,  137.5}},
    {458, { 873.5,    274,    129}},
    {461, { 900.5,    299,  120.5}},
    {464, {   950,  366.5,  125.5}},
};
// Yaw, pitch and roll.
inline constexpr Key ReturnAngles[] = {
    {342, {    36,     18,     24}},
    {345, {    32,     19,     21}},
    {350, {    12,     32,     12}},
    {362, {    11,     35,     13}},
    {371, {    10,     29,     10}},
    {380, {    10,     16,      6}},
    {389, {     5,     17,      2}},
    {393, {     1,     32,      3}},
    {398, {    -2,     62,     -1}},
    {402, {     0,     86,     -9}},
    {407, {     0,     76,     -1}},
    {411, {     2,     74,      0}},
    {417, {    -2,     38,      3}},
    {422, {   -25,     14,      1}},
    {426, {   -49,      6,      2}},
    {429, {   -59,      2,      3}},
    {433, {   -63,     -1,      3}},
    {437, {   -64,     -2,      1}},
    {443, {   -65,     -3,      0}},
    {449, {   -72,      0,     -8}},
    {453, {   -74,      2,     -7}},
    {459, {   -73,      9,    -14}},
    {464, {   -59,     22,    -25}},
};
inline constexpr Curve ReturnPosition(ReturnPath);
inline constexpr Curve ReturnRotation(ReturnAngles);

// Exit from the palm plant. The eyes find the next opening first. His
// chest has already banked while the head is still in three-quarter view.
// Keep this passage independent of the stairwell and of the final tuck.
inline constexpr Key ExitOffset[] = {
 {413,{}}, {416,{}}, {420,{0,-1,0}}, {423,{3.4,0,-3}}, {426,{3.3,-2.4,-4}},
 {430,{.7,-1.2,-3}}, {434,{-1.2,-.5,-2.5}}, {437,{-1.6,-1.0,-2.6}}, {440,{-1.2,-1.5,-3.2}},
 {443,{-1,-1.2,-1.5}}, {446,{.1,-1,0}}, {450,{2,-2,0}}, {454,{}},{457,{}}
};
inline constexpr Key ExitTurn[] = {
 {413,{}},{416,{}},{420,{5,.7,.4}}, {423,{17,5.2,-2.7}}, {426,{22,6.1,-6.6}},
 {430,{22.5,5.8,-6.5}}, {434,{20.2,1.1,-7}}, {437,{18,.5,-7.4}},
 {440,{14.7,0,-9.6}},{443,{8.8,.6,-7.0}}, {446,{6.3,.7,-4.8}},
 {450,{7.5,0,.5}},{454,{2,0,.6}},{457,{}}
};
inline constexpr Curve ExitTrack(ExitOffset);
inline constexpr Curve ExitBank(ExitTurn);

// Fall — horizontal centre, ear-axis height, apparent scale.
inline constexpr Key FallPath[] = {
    // Cut to the view through the skylight.
    {465, { 825.5,  302.5,   62.4}},
    {469, { 810.5,  294.5,   66.1}},
    // The fall accelerates past the lens.
    {474, {   785,    351,     78}},
    {478, {   746,  481.5,     89}},
    {481, {   719,  656.5,    106}},
    {483, { 696.5,    842,  126.5}},
};
// Yaw, pitch and roll.
inline constexpr Key FallAngles[] = {
    {465, {    19,      7,     42}},
    {469, {    17,     11,     33}},
    {475, {     4,    -10,     17}},
    {483, {    -2,    -16,      5}},
};
inline constexpr Curve FallPosition(FallPath);
inline constexpr Curve FallRotation(FallAngles);

inline Pose at(double frame){
    if(frame>=124 && frame<=256)return {DescentPosition(frame),DescentRotation(frame)};
    if(frame>=257 && frame<=334)return {VaultPosition(frame),VaultRotation(frame)};
    if(frame>=342 && frame<=464){
        auto p=ReturnPosition(frame),r=ReturnRotation(frame);
        if(frame>413 && frame<457){p=p+ExitTrack(frame);r=r+ExitBank(frame);}
        return {p,r};
    }
    if(frame>=465 && frame<=483)return {FallPosition(frame),FallRotation(frame)};
    return {};
}
} // namespace action_head

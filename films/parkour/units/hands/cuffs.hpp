#pragma once
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iterator>

namespace parkour {

// A cuff in the 1600 x 900 framing, +y down. Width is the full opening.
// Angle points from the end of the sleeve into the hand, in radians.
struct Cuff {
    float x, y, width, angle;
};

struct Pinch {
    float x, y;
};

namespace animation {

// Nonuniform cubic Hermite interpolation. Stop each channel at its extrema
// and use a weighted harmonic mean on the runs between them. The first
// and last tangents also serve the short shutter tails beyond an edit.
template <class K, std::size_t N> inline float curve(float f, const K (&keys)[N], float K::*channel) {
    static_assert(N >= 2);
    auto value = [&](int i) { return keys[i].*channel; };
    auto span = [&](int i) { return keys[i + 1].frame - keys[i].frame; };
    auto slope = [&](int i) { return (value(i + 1) - value(i)) / span(i); };
    auto tangent = [&](int i) {
        if (i == 0) return slope(0);
        if (i == N - 1) return slope(i - 1);
        float a = slope(i - 1), b = slope(i);
        if (a * b <= 0) return 0.f;
        float before = span(i - 1), after = span(i);
        return 3 * (before + after) / ((2 * after + before) / a + (after + 2 * before) / b);
    };
    if (f <= keys[0].frame) return value(0) + (f - keys[0].frame) * slope(0);
    if (f >= keys[N - 1].frame) return value(N - 1) + (f - keys[N - 1].frame) * slope(N - 2);
    int i = 0;
    while (keys[i + 1].frame < f)
        ++i;
    float dt = span(i), t = (f - keys[i].frame) / dt, u = 1 - t;
    return value(i) + (value(i + 1) - value(i)) * t * t * (1 + 2 * u) +
           dt * t * u * (u * tangent(i) - t * tangent(i + 1));
}

// Both sleeves follow the same beats. Keeping the centres on one curve
// makes the brief rebound when the hands meet easy to adjust together.
struct Sleeves {
    float frame, rightX, rightY, leftX, leftY;
};
struct Tailoring {
    float frame, rightWidth, leftWidth, rightAngle, leftAngle;
};

template <std::size_t N, std::size_t M>
inline Cuff opening(float f, bool left, const Sleeves (&path)[N], const Tailoring (&cut)[M]) {
    return {
        curve(f, path, left ? &Sleeves::leftX : &Sleeves::rightX),
        curve(f, path, left ? &Sleeves::leftY : &Sleeves::rightY),
        curve(f, cut, left ? &Tailoring::leftWidth : &Tailoring::rightWidth),
        curve(f, cut, left ? &Tailoring::leftAngle : &Tailoring::rightAngle) * .01745329252f
    };
}
// A short, shared lift draws the folds under the chin before they turn
// apart. Carry the wrist along with the pinch so the loaded fingers keep
// their bend and the watch stays seated at the sleeve opening.
inline Pinch collarLift(float frame, int side) {
    if (frame <= 530) return {};
    struct Lift {
        float frame, rightX, leftX, y;
    };
    static constexpr Lift tug[] = {
        {529, 0,  0,  0},
        {530, 0,  0,  0},
        {533, 5,  0, -3},
        {536, 7, -1, -7},
        {539, 6, -1, -7},
        {543, 4,  0, -4},
        {548, 2,  0, -2},
        {553, 1,  0, -1}
    };
    float f = std::min(frame, 553.5f);
    return {curve(f, tug, side ? &Lift::leftX : &Lift::rightX), curve(f, tug, &Lift::y)};
}
} // namespace animation

// Side 0 is the performer's right, 1 his left. Sample only the two shots
// (0–106 and 521–553). Shutter tails up to half a frame are supported.
inline Cuff cuff(float frame, int side) {
    using namespace animation;
    if (frame >= 520.5f) {
        static constexpr Sleeves raiseToCollar[] = {
            {521, 332, 956, 518, 1036},
            {523, 346, 923, 510, 1000},
            {526, 370, 854, 500,  920},
            {528, 390, 811, 496,  856},
            {531, 414, 756, 501,  768},
            {533, 425, 727, 507,  729},
            {535, 432, 707, 514,  705},
            {540, 447, 677, 531,  672},
            {544, 454, 661, 536,  657},
            {549, 458, 646, 538,  648},
            {553, 457, 633, 538,  639}
        };
        static constexpr Tailoring turnIn[] = {
            {521, 20, 20,   4, 190},
            {524, 20, 20,   4, 196},
            {527, 20, 20,  -9, 201},
            {530, 20, 20, -25, 218},
            {535, 20, 20, -36, 229},
            {542, 20, 20, -36, 231},
            {553, 20, 20, -45, 244}
        };
        Cuff seam = opening(frame, side, raiseToCollar, turnIn);
        Pinch lift = collarLift(frame, side);
        seam.x += lift.x;
        seam.y += lift.y;
        return seam;
    }

    static constexpr Sleeves closeUp[] = {
        // Unlace, open out, lift the leading hand.
        { 0, 741, 716, 828, 721},
        { 1, 735, 705, 833, 716},
        { 4, 706, 645, 855, 701},
        { 7, 676, 588, 879, 698},
        {10, 658, 544, 901, 701},
        {13, 657, 527, 910, 704},
        {16, 653, 538, 914, 705},
        // Catch, then settle together with a very small recoil.
        {19, 661, 550, 912, 699},
        {22, 677, 557, 898, 675},
        {24, 690, 565, 889, 649},
        {27, 707, 580, 877, 615},
        {29, 723, 594, 862, 606},
        {30, 732, 606, 857, 607},
        {32, 732, 628, 851, 616},
        {35, 729, 639, 842, 622},
        {38, 733, 633, 840, 615},
        {40, 733, 632, 839, 612},
        {49, 733, 635, 838, 615},
        {63, 729, 635, 834, 615},
        // Lean into the clasp, drift to camera left, then let go.
        {72, 724, 634, 831, 615},
        {78, 709, 632, 822, 613},
        {82, 690, 629, 805, 612},
        {85, 680, 626, 798, 611},
        {87, 680, 628, 809, 623},
        {89, 692, 637, 837, 647},
        {91, 717, 670, 876, 690},
        {92, 746, 696, 906, 718},
    };
    static constexpr Tailoring turnOut[] = {
        {  0, 46, 42,  46, 132},
        {  5, 44, 41,  35, 127},
        {  8, 42, 41,  12, 126},
        { 12, 38, 40, -76, 117},
        { 16, 38, 40, -80, 108},
        { 19, 38, 40, -80, 109},
        { 22, 37, 40, -70, 118},
        { 25, 37, 42, -43, 133},
        { 29, 39, 42,  -4, 157},
        { 33, 40, 42,  17, 160},
        { 40, 40, 42,  19, 160},
        { 74, 40, 42,  19, 160},
        { 85, 42, 42,  18, 160},
        { 90, 48, 47,  16, 157},
        { 92, 51, 48,  11, 146},
        { 95, 54, 46,  -3,  94},
        { 96, 55, 46,   6,  89},
        { 98, 57, 46,  49,  29},
        {100, 58, 47, 106,  31},
        {102, 55, 50, 139,  13},
        {105, 49, 53, 164, -45},
        {106, 48, 54, 171, -50}
    };
    Cuff seam = opening(frame, side, closeUp, turnOut);
    if (frame <= 91) return seam;

    // The rapid loop past the hip needs an explicit velocity through each
    // turn. A monotone ease would make the wrist stall at the top and bottom.
    struct Point {
        float x, y, dx, dy;
    };
    struct Swing {
        float frame;
        Point right, left;
    };
    static constexpr Swing run[] = {
        { 91,   {717, 670, 18, 22},   {876, 690, 24, 26}},
        { 92,   {746, 696, 55, 11},   {906, 718, 22, 32}},
        { 95,    {924, 681, 65, 8},   {979, 742, 32, -7}},
        { 98, {1005, 785, -26, 45},  {1070, 726, 35, -8}},
        {101, {863, 762, -20, -60},  {1241, 780, 81, 26}},
        {103,  {874, 634, 29, -57}, {1422, 733, 96, -64}},
        {106, {1045, 538, 72, -12}, {1648, 575, 67, -37}}
    };
    int i = 0;
    while (i + 2 < int(std::size(run)) && run[i + 1].frame < frame)
        ++i;
    auto a = side ? run[i].left : run[i].right;
    auto b = side ? run[i + 1].left : run[i + 1].right;
    float dt = run[i + 1].frame - run[i].frame, t = (frame - run[i].frame) / dt, u = 1 - t;
    auto arc = [&](float x, float y, float dx, float dy) {
        return x + (y - x) * t * t * (1 + 2 * u) + dt * t * u * (u * dx - t * dy);
    };
    seam.x = arc(a.x, b.x, a.dx, b.dx);
    seam.y = arc(a.y, b.y, a.dy, b.dy);
    return seam;
}

// The two folded collar edges ride between the opposed finger pads. These
// are contact constraints for both the shirt solver and the hand solver,
// in the same camera framing and handedness as cuff(). The fingers first
// find the cloth on the way up, then the points separate on the pull.
inline Pinch collarGrip(float frame, int side) {
    using namespace animation;
    static constexpr Sleeves pull[] = {
        {531, 451, 711, 482, 731},
        {533, 460, 690, 489, 693},
        {536, 466, 670, 495, 671},
        {539, 473, 657, 500, 659},
        {543, 480, 643, 507, 645},
        {548, 485, 629, 515, 626},
        {553, 485, 616, 517, 615}
    };
    float f = std::clamp(frame, 531.f, 553.5f);
    Pinch lift = collarLift(frame, side);
    return {
        curve(f, pull, side ? &Sleeves::leftX : &Sleeves::rightX) + lift.x,
        curve(f, pull, side ? &Sleeves::leftY : &Sleeves::rightY) + lift.y
    };
}
} // namespace parkour

#pragma once
#include "cuffs.hpp"
#include <array>
#include <cmath>

namespace parkour::animation {

// All angular controls are in degrees. Heading turns clockwise in the
// image, pitch brings the fingertips toward the lens, and roll twists
// around the wrist-to-middle-knuckle axis. Depth is relative to the other
// cuff. The optical scale is the number of framing pixels per rig unit.
struct Palm {
    float frame, heading, pitch, roll, magnification, depth = 0;
};

template <std::size_t N> inline Palm orient(float f, const Palm (&path)[N]) {
    return {
        f,
        curve(f, path, &Palm::heading),
        curve(f, path, &Palm::pitch),
        curve(f, path, &Palm::roll),
        curve(f, path, &Palm::magnification),
        curve(f, path, &Palm::depth)
    };
}

inline Palm palm(float f, bool left) {
    if (f >= 520.5f) {
        static constexpr Palm reachAcross[] = {
            {521,   8, 37,  29,  .44f, 2},
            {523,   8, 35,  27,  .44f, 2},
            {525,   7, 16,   8,  .50f, 2},
            {528, -14,  3, -12,  .55f, 2},
            {531, -29,  4, -26,  .54f, 2},
            {534, -39,  4, -21,  .49f, 2},
            {539, -35,  6, -24, .457f, 2},
            {543, -33,  3, -23, .445f, 2},
            {547, -37,  8, -24, .442f, 2},
            {549, -39,  7, -22, .441f, 2},
            {553, -39,  6, -24, .439f, 2}
        };
        static constexpr Palm liftEdge[] = {
            {521, 189,  6, 16,  .47f},
            {526, 191,  3, 16,  .47f},
            {529, 216,  3, 15,  .47f},
            {531, 230,  1,  8,  .45f},
            {534, 234, 11, 27,  .47f},
            {536, 231,  8, 34,  .46f},
            {539, 230,  4, 39,  .46f},
            {543, 239,  1, 48,  .46f},
            {547, 255, -4, 63, .455f},
            {550, 260, -6, 69, .465f},
            {553, 259, -5, 68,  .46f}
        };
        return left ? orient(f, liftEdge) : orient(f, reachAcross);
    }
    static constexpr Palm lead[] = {
        // Slip the near hand out of the first clasp.
        {  0,     61, 30, -17, 1.05f,  8},
        {  1,     57, 19, -17, 1.06f, 13},
        {  2,     53,  9, -11, 1.10f, 81},
        {  3,     51,  4,   1, 1.09f, 92},
        {  5,     42, 15,  26, 1.01f, 76},
        {  7,      1, 44,  59, 1.02f, 32},
        // Turn edge-on and pause with the fingers extended.
        {  9,    -43, 51,  73, 1.00f, 37},
        { 11,    -89, 38,  96,  .98f, 42},
        { 13,   -114, 34, 101, 1.00f, 46},
        { 17,   -128, 47, 105, 1.03f, 50},
        { 20,   -124, 51, 109, 1.03f, 50},
        { 23,   -109, 49, 120, 1.02f, 50},
        // Sweep back. Roll the knuckles over the supporting fingers.
        { 25,    -80, 60,  93, 1.03f, 43},
        { 27,    -36, 51,  70, 1.03f, 37},
        { 29,     -3, 47,  40, 1.02f, 33},
        { 32,      1, 55,  38,  .99f, 19},
        { 35,     -1, 57,  47,  .99f,  9},
        { 40,  -6.4f, 60,  47, .988f,  8},
        { 61,  -6.4f, 60,  47, .988f,  8},
        { 75,    -10, 60,  48, 1.01f,  9},
        { 85, -13.5f, 59,  49, 1.03f, 13},
        // Break the clasp, pass the waistband and close into a running fist.
        { 87,     -5, 55,  41, 1.03f, 22},
        { 89,     23, 26,  21, 1.09f, 35},
        { 91,     30,  8,  22, 1.19f, 40},
        { 92,     31,  6,  13, 1.20f, 43},
        { 94,     12,  9,  21, 1.10f, 48},
        { 95,      4, 14,  17, 1.13f, 49},
        { 97,     25, 30,  33, 1.16f, 39},
        { 99,     85, 15,  10, 1.23f, 29},
        {100,    119, 28,   5, 1.17f, 26},
        {101,    151, 52,   6, 1.04f, 22},
        {104,    172, 63,  18,  .94f,  9},
        {106,    164, 67,   7,  .95f,  5}
    };
    static constexpr Palm support[] = {
        {  0,    130,    11,    -39,  1.03f},
        {  2,    134,    12,    -48, 1.035f},
        {  3,    137,    14,    -56,  1.07f},
        {  5,    133,    12,    -65,  1.13f},
        {  8,    128,    11,    -74,  1.09f},
        { 12,    118,    16,   -114,  1.05f},
        { 16,    107,    21,   -118, 1.025f},
        { 20,    108,    24,   -116,  1.02f},
        { 23,    115,    24,    -99,  1.04f},
        { 25,    137,    25,    -75,  1.08f},
        { 27,    157,    17,    -31,  1.10f},
        { 29,    169,    15,    -21,  1.12f},
        { 32,    156,    17,    -35,  1.07f},
        { 35, 149.2f, 14.3f, -42.2f, 1.063f},
        { 61, 149.2f, 14.3f, -42.2f, 1.063f},
        { 84, 154.8f,    15,    -36, 1.092f},
        { 88,    160,    24,    -35,  1.07f},
        { 90,    154,     4,    -11,  1.05f},
        { 92,    141,    20,    -49,  1.09f},
        { 94,    101,    18,   -115,  1.08f},
        { 96,     64,    26,   -109,  1.01f},
        { 97,     43,    13,   -136,  1.00f},
        {100,     47,     1,   -175,  1.12f},
        {103,     -3,     2,   -190,  1.15f},
        {104,    -23,    11,   -193,  1.12f},
        {105,    -42,    37,   -183,  1.08f},
        {106,    -48,    44,   -180,  1.07f}
    };
    return left ? orient(f, support) : orient(f, lead);
}

// Finger rotations at the metacarpal head, middle hinge and terminal
// hinge. A positive fan points toward the little finger on either hand.
struct Digit {
    float fan, base, middle, tip;
};
using Fingers = std::array<Digit, 4>; // index, middle, ring, little

inline float ease(float begin, float end, float f) {
    float t = std::clamp((f - begin) / (end - begin), 0.f, 1.f);
    return t * t * (3 - 2 * t);
}

// Crossfade actual joint rotations. The wave staggers the four fingers by
// up to a fraction of a frame, so a grip closes from one edge to the other.
inline Fingers move(Fingers from, const Fingers &to, float f, float start, float end, float wave = 0) {
    for (int i = 0; i < 4; ++i) {
        float t = ease(start, end, f - i * wave);
        auto blend = [&](float a, float b) { return a + t * (b - a); };
        Digit a = from[i], b = to[i];
        from[i] = {
            blend(a.fan, b.fan), blend(a.base, b.base), blend(a.middle, b.middle), blend(a.tip, b.tip)
        };
    }
    return from;
}

inline Fingers collar(float f, bool left) {
    static constexpr Fingers loose = {
        {{-1, 33, 34, 18}, {0, 42, 39, 21}, {0, 47, 42, 23}, {2, 44, 42, 23}}
    };
    static constexpr Fingers reach = {
        {{0, 20, 24, 13}, {1, 29, 28, 15}, {0, 35, 31, 16}, {2, 34, 30, 16}}
    };
    static constexpr Fingers pinch = {
        {{1, 47, 55, 33}, {-.7f, 59, 67, 43}, {-3, 68, 73, 42}, {-6, 79, 77, 45}}
    };
    static constexpr Fingers catchEdge = {
        {{2, 47, 54, 28}, {0, 48, 68, 41}, {-2, 54, 73, 43}, {-3, 59, 76, 46}}
    };
    static constexpr Fingers pull = {
        {{4, 45, 58, 36}, {0, 35, 83, 45}, {-2, 38, 88, 51}, {-4, 45, 86, 52}}
    };
    if (left) {
        auto hand = move(loose, catchEdge, f, 527, 536, -.2f);
        hand = move(hand, pull, f, 539, 550, .15f);
        // Fold the little finger away from the cloth as the wrist lifts.
        hand[3].base += 7 * ease(541, 550, f);
        hand[3].middle += 7 * ease(541, 550, f);
        return hand;
    }
    auto hand = move(loose, reach, f, 522, 527);
    hand = move(hand, pinch, f, 526, 536, .12f);
    float tug=ease(535,550,f);
    for (int i=1;i<4;i++) {
        hand[i].base+=tug*(8.5f-.72f*i);
        hand[i].middle+=tug*(5.3f+1.19f*i);
        hand[i].tip+=tug*4.5f;
    }
    return hand;
}

inline Fingers leadingFingers(float f) {
    static constexpr Fingers clasp = {
        {{-2, 50, 55, 36}, {-.6f, 55, 58, 37}, {.7f, 60, 62, 38}, {3, 62, 62, 43}}
    };
    static constexpr Fingers unlace = {
        {{.4f, 17, 17, 10}, {0, 20, 19, 11}, {0, 20, 20, 11}, {-2, 20, 21, 12}}
    };
    static constexpr Fingers swing = {
        {{1.6f, 35, 24, 12}, {.7f, 39, 25, 13}, {-.6f, 40, 25, 13}, {-2, 39, 24, 12}}
    };
    static constexpr Fingers turn = {
        {{1.6f, 12, 20, 11}, {.7f, 19, 24, 14}, {-.6f, 23, 26, 15}, {-2, 25, 26, 15}}
    };
    static constexpr Fingers present = {
        {{-3, 1, 15, 10}, {1, 10, 22, 12}, {1, 15, 23, 13}, {3, 11, 23, 12}}
    };
    static constexpr Fingers stretch = {
        {{-3, -4, 11, 8}, {0, -4, 13, 9}, {-.6f, 1, 16, 11}, {1, 4, 18, 12}}
    };
    static constexpr Fingers cup = {
        {{1.6f, 28, 39, 21}, {.7f, 35, 41, 22}, {-.6f, 38, 42, 22}, {-2, 39, 41, 22}}
    };
    static constexpr Fingers wrap = {
        {{-2, 35, 40, 21}, {0, 40, 42, 22}, {1, 42, 42, 22}, {2, 42, 41, 22}}
    };
    static constexpr Fingers hold = {
        {{-.4f, 57, 64, 43}, {1.9f, 62, 69, 46}, {2, 65, 78, 45}, {-1.2f, 70, 84, 51}}
    };
    static constexpr Fingers tighten = {
        {{-.3f, 56, 65, 42}, {-.25f, 58, 70, 44}, {-1.2f, 61, 75, 45}, {-4, 70, 83, 49}}
    };
    static constexpr Fingers release = {
        {{-1, 21, 23, 12}, {0, 26, 25, 14}, {0, 25, 27, 14}, {1, 21, 26, 14}}
    };
    static constexpr Fingers flex = {
        {{-1, 42, 34, 18}, {-1, 44, 37, 20}, {0, 43, 40, 22}, {1, 38, 41, 22}}
    };
    static constexpr Fingers flight = {
        {{-2, 43, 45, 24}, {0, 48, 48, 26}, {0, 48, 50, 28}, {2, 43, 49, 27}}
    };
    static constexpr Fingers fist = {
        {{1.7f, 72, 76, 43}, {.4f, 75, 82, 44}, {-.6f, 78, 85, 44}, {-2, 76, 86, 46}}
    };
    auto hand = move(clasp, unlace, f, .5f, 2.85f, .015f);
    hand = move(hand, swing, f, 4, 7, .08f);
    hand = move(hand, turn, f, 7, 9.5f);
    hand = move(hand, present, f, 10, 13);
    hand = move(hand, stretch, f, 13, 17, .03f);
    hand = move(hand, cup, f, 19, 23.4f, -.07f);
    hand = move(hand, wrap, f, 24, 29);
    hand = move(hand, hold, f, 28.7f, 32.8f, .05f);
    // Pressure relaxes slightly after the catch, then returns. The
    // little finger follows the weight of the other three with a lag.
    for (int i = 0; i < 4; ++i) {
        float settle = ease(34, 45, f - i * .31f) * (1 - ease(51, 67, f - i * .31f));
        hand[i].middle -= (1.6f + i * .6f) * settle;
        hand[i].base += (i == 1 ? -.9f : 1.2f) * settle;
    }
    hand = move(hand, tighten, f, 61, 84, .14f);
    hand = move(hand, release, f, 86.5f, 90.8f, -.04f);
    hand = move(hand, flex, f, 92, 94);
    hand = move(hand, release, f, 94, 96);
    hand = move(hand, flight, f, 95.8f, 97.2f);
    return move(hand, fist, f, 99, 102.4f, -.11f);
}

inline Fingers supportingFingers(float f) {
    static constexpr Fingers cradle = {
        {{-2, 27, 43, 36}, {-1, 23, 28, 21}, {1, 27, 34, 28}, {3, 34, 49, 40}}
    };
    static constexpr Fingers uncurl = {
        {{-2, 16, 20, 11}, {-1, 19, 22, 12}, {0, 20, 22, 12}, {3, 19, 22, 12}}
    };
    static constexpr Fingers open = {
        {{-2, 23, 20, 11}, {-1, 26, 23, 12}, {0, 25, 24, 13}, {3, 22, 22, 12}}
    };
    static constexpr Fingers receive = {
        {{-3, 28, 29, 16}, {-1, 35, 32, 17}, {0, 36, 34, 19}, {2, 31, 33, 18}}
    };
    static constexpr Fingers flat = {
        {{-3, 10, 14, 8}, {-1, 6, 12, 7}, {0, 10, 15, 8}, {2, 14, 16, 8}}
    };
    static constexpr Fingers hook = {
        {{14, 16, 63, 33}, {1, 4, 11, 7}, {3, 10, 13, 7}, {5, 15, 14, 7}}
    };
    static constexpr Fingers lock = {
        {{14, 17, 62, 33}, {9.2f, 4, 29, 17}, {11, 9, 33, 20}, {11, 11, 26, 17}}
    };
    static constexpr Fingers lift = {
        {{2, 9, 32, 17}, {2, 8, 24, 14}, {3, 12, 26, 15}, {4, 14, 24, 14}}
    };
    static constexpr Fingers letGo = {
        {{0, 36, 24, 13}, {1, 37, 26, 13}, {0, 34, 26, 14}, {0, 26, 22, 12}}
    };
    static constexpr Fingers pass = {
        {{-2, 20, 31, 17}, {0, 22, 33, 18}, {1, 24, 34, 19}, {2, 24, 32, 17}}
    };
    static constexpr Fingers drive = {
        {{-2, 42, 44, 24}, {-1, 50, 48, 27}, {0, 51, 52, 29}, {2, 46, 53, 30}}
    };
    static constexpr Fingers trail = {
        {{-2, 37, 24, 13}, {-1, 36, 26, 14}, {0, 32, 27, 15}, {2, 24, 25, 14}}
    };
    static constexpr Fingers exit = {
        {{-4, 11, 12, 7}, {-1, 12, 10, 7}, {0, 14, 12, 8}, {2, 15, 14, 9}}
    };
    auto hand = move(cradle, uncurl, f, .5f, 4.6f);
    hand = move(hand, open, f, 4, 7);
    hand = move(hand, receive, f, 9, 15);
    hand = move(hand, flat, f, 23, 28.7f, -.1f);
    hand = move(hand, hook, f, 27.4f, 30);
    hand = move(hand, lock, f, 30, 35, -.06f);
    // The band rotates into the gap between the palms on the final squeeze.
    hand[2].fan += 4.3f * ease(61, 85, f);
    hand = move(hand, lift, f, 84, 88, .04f);
    hand = move(hand, letGo, f, 88, 90);
    hand = move(hand, pass, f, 90, 92.5f);
    hand = move(hand, drive, f, 92, 98, -.08f);
    hand = move(hand, trail, f, 98, 103);
    return move(hand, exit, f, 103, 106);
}

// Thumb opposition is easiest to direct relative to the camera. The first
// ray opens the web, the second aims the pad, the last rolls the nail over
// the grip. Heading angles are unwrapped through 180 degrees. Interpolate
// the angles before forming unit rays, never the joint positions.
struct Thumb {
    float frame, webYaw, webPitch, padYaw, padPitch, nailYaw, nailPitch;
};
template <std::size_t N> inline Thumb oppose(float f, const Thumb (&path)[N]) {
    return {
        f,
        curve(f, path, &Thumb::webYaw),
        curve(f, path, &Thumb::webPitch),
        curve(f, path, &Thumb::padYaw),
        curve(f, path, &Thumb::padPitch),
        curve(f, path, &Thumb::nailYaw),
        curve(f, path, &Thumb::nailPitch)
    };
}
inline Thumb thumb(float f, bool left) {
    if (f >= 520.5f) {
        static constexpr Thumb braceInside[] = {
            {521,  -6, -12,  17,   1,  28,   8},
            {525,  -5,   0,   7,   0,  13,   1},
            {529, -39,  -5, -35,  -8, -37,  -9},
            {531, -50, -27, -53,  -4, -57,  11},
            {534, -59, -46, -30,  -2, -19,  25},
            {538, -69, -50, -20, -24,  -6,  -4},
            {543, -66, -53, -22, -42,  -8, -31},
            {547, -73, -52, -26, -28, -12,  -9},
            {553, -69, -47, -27, -38, -14, -30}
        };
        static constexpr Thumb catchOutside[] = {
            {521, -149,  20, -173, 19, -189, 17},
            {527, -148,  20, -167, 21, -181, 21},
            {531, -115,   8, -124, 17, -129, 23},
            {533, -105, -11, -122, 14, -130, 30},
            {537, -116, -40, -145,  5, -157, 39},
            {541, -127, -44, -157,  2, -168, 42},
            // Draw the pad behind the collar. The wedding band stays outside.
            {549, -140, -54, -156, -4, -166, 44},
            {553, -129, -52, -156, -5, -166, 46}
        };
        return left ? oppose(f, catchOutside) : oppose(f, braceInside);
    }
    static constexpr Thumb lead[] = {
        {  0,  -33, -61,   17, -28,   27,  20},
        {  2,   -7, -45,   17, -11,   22,  13},
        {  4,    5, -13,   18,  -6,   27,  -1},
        {  6,    0,  12,   15,   3,   15,  -1},
        {  8,  -26,  -7,  -30,  13,  -37,  24},
        { 10,  -58,   3,  -70,   4,  -78,   4},
        { 13,  -97,   9, -110,   5, -120,   2},
        { 16, -101,   8, -120,   8, -132,   7},
        { 20,  -99,   4, -111,   5, -121,   4},
        { 22,  -90,   8, -100,   7, -106,   6},
        { 24,  -70,  42,  -77,   7,  -80, -12},
        { 27,  -33,  28,  -30,   6,  -32,  -7},
        // The thumb slips behind the opposite palm as the index folds.
        { 29,  -31,  14,  -15, -39,  -10, -59},
        { 31,  -36, -45,  -21, -42,  -18, -40},
        { 33,  -32, -46,  -19, -24,  -16, -11},
        { 36,  -31, -25,  -29, -14,  -29,  -8},
        { 40,  -31, -18,  -29, -12,  -30,  -9},
        { 61,  -31, -18,  -29, -12,  -30,  -9},
        { 77,  -32, -36,  -27, -12,  -29,   0},
        { 85,  -32, -49,  -25,  -8,  -26,  10},
        { 88,  -24, -45,    4,  -6,   11,  14},
        { 90,   -9, -23,   26,   1,   38,  13},
        { 93,    3,  43,   25,   1,   31, -18},
        { 96,  -48,  28,  -18,   8,  -14,  -5},
        { 97,  -26,   0,   34,   2,   48,   6},
        { 99,   46,  46,   84, -18,   94, -39},
        {101,   27,  35,  137,   0,  139,  10},
        {103,   68,  70,  188,   7,  196, -23},
        {106,   31,  49,  163,  24,  175,  -1}
    };
    static constexpr Thumb support[] = {
        {  0,  143,  77, 132, 42, 134, 24},
        {  2,  154,  76, 147, 26, 145, 17},
        {  3,  161,  59, 168, 13, 172,  5},
        {  6,  193,  53, 160, 22, 151,  8},
        {  9,  184,  69, 161, 51, 158, 38},
        { 12,  126,  77, 115, 72, 127, 68},
        { 16,  133,  71, 111, 56, 119, 57},
        { 21,  135,  72, 118, 61, 123, 59},
        { 24,  235,  69, 198, 44, 194, 26},
        { 27,  216,  46, 214, 21, 217,  8},
        { 29,  225,  40, 209, 17, 203,  3},
        { 32,  201,  56, 184, 36, 184, 29},
        { 35,  199,  64, 175, 32, 177, 22},
        { 61,  201,  64, 174, 33, 177, 22},
        { 84,  204,  56, 191, 36, 183, 32},
        { 87,  203,  50, 194, 35, 186, 30},
        { 90,  200,  39, 190, 34, 185, 29},
        { 92,  202,  50, 167, 28, 157, 12},
        { 94,  118,   5, 127, 45, 129, 49},
        { 96,   53,  54, 109, 42, 119, 24},
        { 98,  -10,  44,  21, 32,  31, 21},
        {100,   -2,  36,   8, 22,  11, 11},
        {103,  -54,  40, -53, 14, -54,  1},
        {106, -123, -20, -82, 16, -72, 27}
    };
    return left ? oppose(f, support) : oppose(f, lead);
}
} // namespace parkour::animation

#pragma once
#include "gestures.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <limits>
#include <vector>
#include <utility>
using namespace std;
constexpr float PI = 3.14159265359f, rad = PI / 180;
struct V {
    float x = 0, y = 0, z = 0;
    V operator+(V a) const { return {x + a.x, y + a.y, z + a.z}; }
    V operator-(V a) const { return {x - a.x, y - a.y, z - a.z}; }
    V operator*(float t) const { return {x * t, y * t, z * t}; }
    V operator/(float t) const { return *this * (1 / t); }
    V operator-() const { return {-x, -y, -z}; }
    V &operator+=(V a) {
        *this = *this + a;
        return *this;
    }
    V &operator-=(V a) {
        *this = *this - a;
        return *this;
    }
    V &operator*=(float t) {
        *this = *this * t;
        return *this;
    }
};
inline V operator*(float t, V a) {
    return a * t;
}
inline float dot(V a, V b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float sq(V a) {
    return dot(a, a);
}
inline float len(V a) {
    return sqrtf(dot(a, a));
}
inline float sat(float x) {
    return clamp(x, 0.f, 1.f);
}
inline float sm(float a, float b, float x) {
    x = sat((x - a) / (b - a));
    return x * x * (3 - 2 * x);
}
inline float gauss(float x) {
    return expf(-x * x);
}
inline V cross(V a, V b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
inline V norm(V a) {
    return a * (1 / sqrtf(1e-17f + sq(a)));
}
inline V tangent(V a, V n) {
    return norm(a - n * dot(a, n));
}
inline V vmin(V a, V b) {
    return {min(a.x, b.x), min(a.y, b.y), min(a.z, b.z)};
}
inline V vmax(V a, V b) {
    return {max(a.x, b.x), max(a.y, b.y), max(a.z, b.z)};
}
template <class T> inline T mix(T a, T b, float t) {
    return a + (b - a) * t;
}
struct Link {
    V a, b, t, n;
    float l, r0, r1;
    int finger, section;
};
struct Hand {
    int side;
    float time, scale, wrad, width, press, ending, angle;
    V origin, axis, across, back, cuff;
    // Local orthonormal frame of the sleeve opening. The forearm comes out
    // of this plane before flexing at the heel of the palm.
    V forearm, span, rise;
    float strap, caseTurn;
    void wristFrame() {
        using parkour::animation::curve;
        struct Bend {
            float frame, leadYaw, leadPitch, supportYaw, supportPitch;
        };
        constexpr Bend show[] = {
            {  0,  52, 46, 124, 42},
            {  6,  30, 62, 121, 45},
            { 10, -25, 73, 112, 45},
            { 16, -74, 74, 104, 46},
            { 20, -46, 76, 107, 47},
            { 25,  -1, 68, 130, 53},
            { 29,  13, 60, 153, 54},
            { 35,  31, 54, 155, 49},
            { 46,  30, 55, 158, 50},
            { 85,  32, 54, 162, 48},
            { 92,  18, 49, 120, 49},
            { 94,  -1, 44, 106, 56},
            { 96,  10, 34,  91, 61},
            {100, 103, 20,  60, 40},
            {103, 150, 11,   6, 17},
            {106, 155, 11, -38, 13}
        };
        constexpr Bend lift[] = {
            {521, 103, 65, 101, 51},
            {525,  54, 73, 125, 57},
            {528, -23, 61, 175, 60},
            {531, -41, 41, 229, 46},
            {535, -46, 27, 244, 30},
            {542, -46, 27, 245, 30},
            {553, -53, 29, 250, 32}
        };
        auto get = [&](auto member) {
            return rad * (ending ? curve(time, lift, member) : curve(time, show, member));
        };
        float a = get(side ? &Bend::supportYaw : &Bend::leadYaw);
        float e = get(side ? &Bend::supportPitch : &Bend::leadPitch);
        V u{cosf(a), sinf(a), 0}, v{0, 0, 1};
        forearm = local(u * cosf(e) + v * sinf(e));
        span = local({-u.y, u.x, 0});
        rise = local(v * cosf(e) - u * sinf(e));
        // As the sleeve rides back, the watch clears the cloth and rolls
        // into the light. The face and strap share the same wrist basis.
        strap = ending ? mix(2.f, 9.3f, sm(526, 534, time)) : 1.85f;
        caseTurn = rad * (ending ? (130.f + 11.f * sm(541, 550, time))
                                 : (18.f - 5.f * sm(22, 31, time) + 9.f * sm(87, 95, time)));
    }
    // The inside of the band compresses the proximal ring-finger pad.
    static constexpr float bandSeat = .60f, bandHalfWidth = 2.18f, bandBore = 7.52f;
    V joint[5][4], dorsal[5][3];
    Link links[15];
    static constexpr V mcp[4] = {
        {61,   -22,    -2},
        {64, -7.1f,     0},
        {61,  7.5f,  -.7f},
        {54,    21, -3.5f}
    };
    static constexpr float length[5][3] = {
        {29.5f, 17.9f, 11.7f},
        {31.7f, 20.4f, 12.4f},
        {29.7f, 19.1f, 11.7f},
        {   23, 14.1f, 10.6f},
        {   40, 24.5f, 18.5f}
    };
    static constexpr float radius[5][4] = {
        {8.75f,  8.02f, 7.18f, 6.16f},
        {8.85f,  8.16f, 7.32f, 6.29f},
        {8.35f,  7.84f, 6.88f,  6.1f},
        {7.32f,  6.96f, 6.12f,  5.4f},
        {13.9f, 10.68f, 8.84f, 7.52f}
    };
    V vec(V a) const { return axis * a.x + across * a.y + back * a.z; }
    V tr(V p) const { return origin + vec(p) * scale; }
    // Pinhole projection in the local camera frame of each wrist. The optical
    // axis here follows the line of sight to the cuff, so its projected centre
    // stays fixed when the fingers come forward. Depth remains in camera units.
    static constexpr float lens = 2350;
    V project(V p) const {
        V q = tr(p) - origin;
        float magnify = lens / (lens - q.z);
        return origin + V{q.x * magnify, q.y * magnify, q.z};
    }
    V unproject(V screen) const {
        V q = screen - origin;
        float shrink = 1 - q.z / lens;
        return origin + V{q.x * shrink, q.y * shrink, q.z};
    }
    V local(V a) const { return {dot(a, axis), dot(a, across), dot(a, back)}; }
    V inv(V p) const { return local(p - origin) / scale; }
    // Reach a nearby contact with a fixed root and three rigid links. Each
    // backward/forward sweep keeps the existing bend plane as its starting
    // guess. This only nudges the authored rotations while the pads bear load.
    void touch(int digit, V goal, float weight) {
        if (weight <= 0) return;
        auto &q = joint[digit];
        V root = q[0], target = mix(q[3], goal, weight);
        for (int pass = 0; pass < (ending ? 64 : 24); pass++) {
            q[3] = target;
            for (int j = 2; j >= 0; --j)
                q[j] = q[j + 1] + norm(q[j] - q[j + 1]) * length[digit][j];
            q[0] = root;
            for (int j = 0; j < 3; ++j)
                q[j + 1] = q[j] + norm(q[j + 1] - q[j]) * length[digit][j];
            if (sq(q[3] - target) < .0001f) break;
        }
        for (int j = 0; j < 3; ++j)
            dorsal[digit][j] = tangent(dorsal[digit][j], norm(q[j + 1] - q[j]));
    }
    // With the tip planted, roll the thumb's interphalangeal joint
    // away from the opposite knuckle. Intersect the two reachable spheres
    // of the first and second bones, keeping the existing bend direction.
    void settleThumb(V normal, float load) {
        if (load <= 0) return;
        auto &q = joint[4];
        V old = norm(q[2] - q[3]);
        V aim = time < 4 ? norm(tangent(old, normal) + normal * .08f) : local(norm(V{1.f, -.155f, -.19f}));
        aim = norm(mix(old, aim, load));
        bendThumb(aim);
    }
    void bendThumb(V aim) {
        auto &q = joint[4];
        float a = length[4][0], b = length[4][1], c = length[4][2];
        V toRoot = q[0] - q[3], pole = norm(toRoot);
        float dist = len(toRoot);
        float limit = clamp((dist * dist + c * c - (a + b) * (a + b)) / (2 * dist * c), -1.f, 1.f);
        if (dot(aim, pole) < limit)
            aim = pole * limit + tangent(aim, pole) * sqrtf(max(0.f, 1 - limit * limit));
        q[2] = q[3] + aim * c;
        V ray = norm(q[2] - q[0]);
        float reach = len(q[2] - q[0]);
        float along = (a * a - b * b + reach * reach) / (2 * reach);
        float rise = sqrtf(max(0.f, a * a - along * along));
        q[1] = q[0] + ray * along + tangent(q[1] - q[0], ray) * rise;
        for (int j = 0; j < 3; j++)
            dorsal[4][j] = tangent(dorsal[4][j], norm(q[j + 1] - q[j]));
    }
    V gripAxis() const { return side ? norm(V{.32f, .49f, -.81f}) : norm(V{.26f, .44f, -.87f}); }
    // The inner thumb passes behind the turned edge of the real shirt.
    // Intersect the folded return plane at the point between the pads,
    // leaving the outside fingers visible in front of it. The shirt pass
    // underneath provides the actual cloth, including its cast shadow.
    float underCollar(V camera) const {
        if (!ending || time < 531) return 0;
        V centre =
            mix(joint[0][3], joint[4][3], (radius[0][3] + .9f) / (radius[0][3] + radius[4][3] + 1.8f));
        V q = (camera - tr(centre)) / scale;
        float depth = dot(q, gripAxis());
        float across = q.x * (side ? 1.f : -1.f);
        float width = 6.5f + .63f * max(0.f, q.y);
        float edge = min(min(q.y + 1.5f, 36.f - q.y), width - fabsf(across - .12f * q.y));
        return sm(531, 535.8f, time) * sm(-1.3f, 1.3f, min(depth, edge));
    }
    void grip() {
        if (ending) {
            if (time < 530) return;
            // A folded edge runs between the two pads. Position the fabric
            // in camera space, then solve *both* digits back to the knuckles.
            auto grip = parkour::collarGrip(time, side);
            float load = sm(530.7f, 535.5f, time);
            V index = project(joint[0][3]);
            V pressure = gripAxis();
            // Depth is unobserved. Slide the pinch along its viewing ray
            // into the overlap of the thumb and index reach spheres. Keep a
            // small reserve so neither chain has to snap into full extension.
            V point = inv(unproject({grip.x, grip.y, index.z + .52f}));
            V opposed = local(pressure);
            V ray = norm(inv(unproject({grip.x, grip.y, index.z + 2.52f})) - point);
            float lo = -95, hi = 95;
            for (int d : {0,4}) {
                V centre = point + opposed * ((d ? 1.f : -1.f) * (radius[d][3] + .9f));
                V delta = centre - joint[d][0];
                float reach = length[d][0] + length[d][1] + length[d][2] - 2.37f;
                float h = -dot(delta,ray);
                float half = sqrtf(max(0.f, reach*reach - sq(delta + ray*h)));
                lo = max(lo, h - half);
                hi = min(hi, h + half);
            }
            if (lo < hi) {
                // A soft limit begins to bend before the hard reach boundary.
                auto bend = [](float a) {
                    if (a <= -2) return 0.f;
                    if (a >= 2) return a;
                    return .125f * (a + 2) * (a + 2);
                };
                point += ray * clamp(bend(lo)-bend(-hi),lo,hi);
            }
            touch(0, point - opposed * (radius[0][3] + .9f), load);
            touch(4, point + opposed * (radius[4][3] + .9f), load);
            // The little finger rolls into the palm, out of the fold of cloth.
            if (side) {
                float draw = sm(533, 545, time);
                // Roll the loose fingers toward the palm as the index
                // lifts the point, leaving the returning fabric visible.
                touch(1, joint[1][3] + local({5.2f, -2.f, -2.2f}), draw);
                touch(2, joint[2][3] + local({11.6f, -4.4f, -2.f}), draw);
                touch(3, V{52, 11, -23} + local({11.5f, -5.f, -2.5f}) * draw, .95f * sm(530, 537, time));
            }
            return;
        }
        // Only the supporting hand needs the other skeleton. The leading hand
        // always establishes the local reference, so there is no feedback loop.
        float first = 1 - sm(.56f, 1.52f, time);
        float clasp = sm(31, 35, time) * (1 - sm(84, 87, time));
        if (!side || (time >= 3 && clasp <= 0)) return;
        Hand lead(0, time);
        V pad = lead.inv(tr(joint[4][3]));
        // The thumb pad settles onto the high ridge over the leading knuckles.
        float slide = sm(62, 82, time);
        pad.z = mix(12.2f, 15.55f - 2.22f * slide, clasp);
        pad.x += clasp * 2.2f;
        pad.y += clasp * (-1.3f + 2.6f * slide);
        V goal = lead.tr(pad);
        goal += V{1.7f, -3.41f, -.34f} * clasp * (1 - .65f * slide);
        touch(4, inv(goal), first + clasp);
        settleThumb(local(lead.back), first + .84f * clasp);
        // Route the hidden index around the fleshy underside of the carpus.
        V hook = lead.inv(tr(joint[0][3]));
        V away = norm({0, hook.y, hook.z - 11});
        float clearance = lead.wrad + radius[0][3] - .9f;
        V nearest = V{hook.x, 0, 0} + away * clearance;
        touch(0, inv(lead.tr(nearest)), clasp);
        // Slide the cupping fingers down the far edge instead of opening a
        // gap between their tips when the clasp releases.
        V tip = tr(joint[0][3]);
        touch(0, inv(tip + V{6, 13, 5}), 1 - sm(.5f, 3.f, time));
        // The middle and ring fingers cradle the heel, one overlapping
        // the other slightly. Ease the middle distal pad into the carpus.
        V cradle = tr(joint[1][3]);
        touch(1, inv(cradle + V{.3f, -6.4f, 5.f}), clasp);
        V fold = tr(joint[2][3]);
        touch(2, inv(fold + V{.3f, -6.8f, 14.f}), clasp);
    }
    // The two wrists have independent focal planes. Once the first field
    // exists, press the second thumb against its actual skin, allowing
    // slight compression while preserving every segment length.
    template <class Field> void pressThumb(const Field &leading) {
        if (!side || ending) return;
        float engage = max(1 - sm(.35f, 1.35f, time), sm(30.3f, 34.7f, time) * (1 - sm(84.5f, 87.f, time)));
        if (engage < .001f) return;
        auto &lead = leading.h;
        auto &q = joint[4];
        V away = local(lead.back);
        auto push = [&](int i) {
            V p = lead.inv(tr(q[i]));
            float r = radius[4][i] * scale / lead.scale;
            float d = leading.sample(p);
            return clamp(r - d - .6f, -1.6f, 1.6f) * engage * lead.scale / scale;
        };
        for (int step = 0; step < 3; step++) {
            float correction = push(3);
            touch(4, q[3] + away * correction, 1);
            V old = q[2] - q[3];
            V adjustment = away * push(2);
            if (sq(adjustment) > .001f) {
                V aim = norm(old + adjustment);
                bendThumb(aim);
            }
        }
        buildLinks();
    }
    Hand(int side0, float f) : side(side0), time(f) {
        const auto seam = parkour::cuff(f, side);
        const auto palm = parkour::animation::palm(f, side);
        const auto thumb = parkour::animation::thumb(f, side);
        ending = f >= 520.5f;
        const auto fingers = ending ? parkour::animation::collar(f, side)
                             : side ? parkour::animation::supportingFingers(f)
                                    : parkour::animation::leadingFingers(f);
        scale = palm.magnification;
        width = seam.width;
        wrad = width * .5f / scale;
        origin = {seam.x, seam.y, palm.depth};
        float a = palm.heading * rad, e = palm.pitch * rad, u = palm.roll * rad;
        float c = cosf(a), s = sinf(a), ce = cosf(e), se = sinf(e), cu = cosf(u), su = sinf(u);
        axis = {c * ce, s * ce, se};
        V b = V{-s, c, 0} * (side ? -1.f : 1.f), n = {-c * se, -s * se, ce};
        across = b * cu + n * su;
        back = n * cu - b * su;
        for (int i = 0; i < 4; i++) {
            const auto &digit = fingers[i];
            float bend[] = {digit.base, digit.middle, digit.tip};
            joint[i][0] = mcp[i];
            float flex = 0, sp = digit.fan * rad;
            V m = {cosf(sp), sinf(sp), 0};
            for (int j = 0; j < 3; j++) {
                flex += rad * bend[j];
                V ray = m * cosf(flex) + V{0, 0, -sinf(flex)};
                joint[i][j + 1] = joint[i][j] + ray * length[i][j];
                dorsal[i][j] = m * sinf(flex) + V{0, 0, cosf(flex)};
            }
        }
        joint[4][0] = {17, -13.5f, -5.5f};
        float heading[] = {thumb.webYaw, thumb.padYaw, thumb.nailYaw};
        float pitch[] = {thumb.webPitch, thumb.padPitch, thumb.nailPitch};
        for (int j = 0; j < 3; j++) {
            float yaw = rad * heading[j], tilt = rad * pitch[j];
            V ray = local({cosf(yaw) * cosf(tilt), sinf(yaw) * cosf(tilt), sinf(tilt)});
            joint[4][j + 1] = joint[4][j] + ray * length[4][j];
            V radial = V{.1f, -.83f, .55f};
            // As the thenar mass pronates, the nail turns across the index pad.
            float see = side ? max(1.f - sm(4, 8, f), sm(21, 27, f) * (1 - sm(92, 96, f))) : .04f;
            if (ending) see = .05f;
            dorsal[4][j] = tangent(mix(radial, local({0, -.09f, 1}), see * .94f), ray);
        }
        grip();
        buildLinks();
        press = max(1 - sm(.5f, 4, f), sm(27, 34, f) * (1 - sm(84, 93, f)));
        if (ending) press = sm(530, 541, f);
        wristFrame();
        angle = seam.angle;
        cuff = local({cosf(angle), sinf(angle), 0});
    }
    void buildLinks() {
        for (int i = 0; i < 5; i++)
            for (int j = 0; j < 3; j++) {
                V a0 = joint[i][j], a1 = joint[i][j + 1];
                links[3 * i + j] = {
                    a0, a1, norm(a1 - a0), dorsal[i][j], length[i][j], radius[i][j], radius[i][j + 1],
                    i,  j
                };
            }
    }
};

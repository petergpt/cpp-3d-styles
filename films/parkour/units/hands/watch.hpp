#pragma once
#include "sculpt.hpp"

// The steel case, leather and crystal all turn with the forearm. Clip the
// watch against the sleeve opening rather than painting over the cuff.
namespace watch {
enum Material { leather = 3, steel, crystal, piping };

struct Mount {
    V normal, tangent, centre;
    explicit Mount(const Hand &h) {
        float c = cosf(h.caseTurn), s = sinf(h.caseTurn);
        normal = norm(-h.span * c + h.rise * (s / .9f));
        tangent = norm(h.span * s + h.rise * (c * .9f));
        V seat = (-h.span * c + h.rise * (s * .9f)) * (h.wrad - .25f);
        centre = seat + h.forearm * (h.strap - 6.0f);
    }
};

template <class Raster> void draw(const Hand &h, Raster raster) {
    auto tri = [&](Vertex a, Vertex b, Vertex c, Material material) {
        Vertex in[]{a, b, c}, poly[4];
        int n = 0;
        for (int i = 0; i < 3; i++) {
            Vertex r = in[i], s = in[(i + 1) % 3];
            float u = dot(r.p, h.forearm) + 1.25f, v = dot(s.p, h.forearm) + 1.25f;
            if (u >= 0) poly[n++] = r;
            if ((u < 0) != (v < 0)) {
                float f = u / (u - v);
                poly[n++] = {mix(r.p, s.p, f), norm(mix(r.n, s.n, f))};
            }
        }
        for (int i = 2; i < n; i++)
            raster(poly[0], poly[i - 1], poly[i], material);
    };
    auto quad = [&](Vertex a, Vertex b, Vertex c, Vertex d, Material mat) {
        tri(a, b, c, mat);
        tri(c, d, a, mat);
    };
    constexpr int edges = 56;
    // Rounded outer edge of the band with a rolled, slightly glossy welt.
    auto band = [&](float a, int j) {
        constexpr float offset[]{-13, -1.2f, -.68f, -.2f, 0};
        constexpr float crown[]{.94f, 1.12f, 1.19f, .89f, -.55f};
        constexpr float turn[]{0, 0, .14f, .55f, .94f};
        V n = -h.span * cosf(a) + h.rise * (sinf(a) / .9f);
        V r = -h.span * cosf(a) + h.rise * (sinf(a) * .9f);
        float t = h.strap + offset[j];
        float radius = h.wrad * (1.066f - .111f * sm(0, 13, t)) + crown[j];
        V p = h.forearm * t + r * radius;
        V normal = norm(n * (1 - turn[j]) + h.forearm * turn[j]);
        return Vertex{p, normal};
    };
    Mount m(h);
    // Cross section of a polished lip rising over a recessed crystal.
    constexpr float profile[][3] = {
        {10.0f,    -1, -.42f},
        {11.2f,   .5f, -.09f},
        {11.1f,  2.7f,   .1f},
        {10.7f, 3.45f,  .62f},
        {10.0f, 3.75f,  .94f},
        {9.23f, 3.68f,   1.f},
        {8.87f, 3.33f,   1.f},
        {    0, 3.69f,   1.f}
    };
    auto rim = [&](float a, int i) {
        auto k = profile[i];
        V ray = m.tangent * cosf(a) + h.forearm * sinf(a);
        V p = m.centre + ray * k[0] + m.normal * k[1];
        return Vertex{p, norm(ray * (1 - fabsf(k[2])) + m.normal * k[2])};
    };
    for (int i = 0; i < edges; i++) {
        float a = 2 * PI * i / edges, b = 2 * PI * (i + 1) / edges;
        for (int j = 0; j < 4; j++)
            quad(band(a, j), band(b, j), band(b, j + 1), band(a, j + 1), j == 1 ? piping : leather);
        for (int j = 0; j < 7; j++)
            quad(rim(a, j), rim(b, j), rim(b, j + 1), rim(a, j + 1), j == 6 ? crystal : steel);
    }
}

inline V shade(int material, const Hand &h, V p, V n) {
    V reflection = n * (2 * n.z) - V{0, 0, 1};
    float sky = sm(-.46f, .48f, -reflection.y);
    float strip = gauss((reflection.x + .46f + .24f * reflection.y) * 7.5f);
    float window = gauss((reflection.y + .5f) * 8.3f);
    float grazing = 1.f - sat(n.z);
    float cover = mix(.49f, 1.f, sm(-1.f, 9.f, dot(p, h.forearm)));
    V c{};
    if (material == leather || material == piping) {
        float seam = material == piping ? .75f : .0f;
        float sheen = powf(sat(dot(n, norm({.28f, -.44f, .86f}))), 8.f);
        c = V{54, 57, 59} + V{22, 25, 28} * (.75f * sky + .17f * strip + 1.3f * sheen + seam);
    } else if (material == steel) {
        c = V{61, 61, 59} + V{106, 110, 117} * sky + V{133, 134, 133} * max(window, strip) +
            V{50, 53, 56} * grazing;
    } else {
        Mount m(h);
        V q = p - m.centre;
        float x = dot(q, m.tangent), y = dot(q, h.forearm);
        float radius = sqrtf(x * x + y * y);
        float angle = atan2f(y, x);
        float tick = sm(6.1f, 7.8f, radius) * sm(.79f, .97f, cosf(12 * angle));
        float hands = gauss((x - .44f * y) * 2.6f) * sm(-1, 1, y) * sm(7, 5, radius);
        hands += gauss((x + .87f * y) * 2.f) * sm(1, -1, x) * sm(6, 3.8f, radius);
        c = V{28, 34, 39} + V{84, 88, 94} * (.25f * sky + .66f * strip + .21f * window + tick + hands);
    }
    return c * cover + V{9, 11, 14} * h.ending;
}
} // namespace watch

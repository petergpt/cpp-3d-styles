#pragma once
#include "rig.hpp"
// Smoothly carve the palm, digital pads and joints in local hand coordinates,
// then extract a single indexed quad surface with surface nets. No guide image
// or image-driven opacity is consumed during rendering.
inline float smin(float a, float b, float k) {
    const float h = max(k - fabsf(a - b), 0.f);
    return min(a, b) - .25f * h * h / k;
}
inline float smax(float a, float b, float k) {
    return -smin(-a, -b, k);
}
struct Vertex {
    V p, n;
};
struct Mesh {
    vector<Vertex> v;
    vector<array<int, 4>> quad;
};
struct Sculpt {
    const Hand &h;
    int nx, ny, nz, plane;
    float step;
    V low;
    vector<float> field;
    vector<int> id;
    Sculpt(const Hand &H, float cell) : h(H), step(cell) {
        V lo = {-33, -43, -34}, hi = {77, 41, 36};
        for (int i = 0; i < 5; i++)
            for (V q : h.joint[i]) {
                lo = vmin(lo, q - V{18, 18, 18});
                hi = vmax(hi, q + V{18, 18, 18});
            }
        auto lim = [&](float f) { return floorf(f / step) * step; };
        low = {lim(lo.x), lim(lo.y), lim(lo.z)};
        nx = ceilf((hi.x - low.x) / step) + 2;
        ny = ceilf((hi.y - low.y) / step) + 2;
        nz = ceilf((hi.z - low.z) / step) + 2;
        plane = nx * ny;
        field.assign(plane * nz, 12.f);
        wrist();
        thumb();
        digits();
    }
    template <class F> void box(V a, V b, F fun) {
        a = (a - low) / step;
        b = (b - low) / step;
        int x0 = max(0, int(a.x)), y0 = max(0, int(a.y)), z0 = max(0, int(a.z));
        int x1 = min(nx, int(b.x + 2)), y1 = min(ny, int(b.y + 2)), z1 = min(nz, int(b.z + 2));
        for (int z = z0; z < z1; z++) {
            float zz = low.z + z * step;
            for (int y = y0; y < y1; y++) {
                float yy = low.y + y * step;
                int row = nx * y + plane * z;
                for (int x = x0; x < x1; x++) {
                    V p = {low.x + x * step, yy, zz};
                    fun(field[row + x], p);
                }
            }
        }
    }
    void wrist() {
        float wr = h.wrad;
        // Elliptic carpal section flares across the metacarpals. Longitudinal
        // tendons run onto four knuckles. The palm hollows between the two pads.
        box({-31, -39, -32}, {70, 39, 33}, [&](float &out, V p) {
            const float x = p.x, y = p.y, z = p.z;
            float a = sat(x / 53.f), b = sm(0, 42, x);
            float heel = sm(0, 21, x);
            float ry = mix(wr * (.74f + .25f * heel), 29.4f, b) + .9f * sm(21, 47, x);
            float rz = mix(wr * (.67f + .19f * heel), 11.7f, sm(0, 51, x));
            float cy = -.9f - .8f * b, cz = -1.0f - 1.15f * a - .0018f * y * y * a;
            float u = (y - cy) / ry, v = (z - cz) / rz;
            float tip = 53.f - .006f * (y + 6.f) * (y + 6.f);
            float end = max(0.f, x - tip) / 12.8f, base = min(0.f, x) / wr;
            float v2 = v * v, u2 = u * u;
            float delta =
                (sqrtf((u2 + v2) - .56f * min(1.f, u2 * v2) * b + end * end + base * base) - 1) * rz;
            if (delta < 6) {
                if (z > 0 && x > 6) {
                    float tendon = 0;
                    for (int i = 0; i < 4; i++) {
                        V k = h.joint[i][0];
                        float t = sat(x / k.x);
                        float ridge = (y - k.y * (.43f + .57f * t)) / (1.55f + 1.16f * t);
                        tendon += 1.f / (1 + ridge * ridge * ridge * ridge);
                    }
                    delta -= tendon * (.51f + .97f * sm(18, 47, x)) * sm(6, 18, x);
                    float vein = (y + 3.f - .10f * x - 2.2f * sinf(.18f * x)) / 1.8f;
                    delta -= .55f / (1.f + vein * vein) * sm(8, 17, x) * (1.f - sm(30, 46, x));
                }
                if (z < 0) delta += 2.55f * gauss((x - 36) / 16) * gauss((y + 1) / 12);
            }
            // Blend the last portion of the forearm into the carpus. The
            // elliptical cut is in the plane of the cuff, even when the
            // palm rolls through a large angle or bends back at the wrist.
            if (x < 36) {
                float along = dot(p, h.forearm);
                float lateral = dot(p, h.span);
                float radius = wr * (1.066f - .111f * sm(0, 13, along));
                float compression = h.side ? (1.f - sm(h.strap - 1, h.strap + 2, along)) : 0;
                radius -= compression * .6f;
                float high = dot(p, h.rise) / .872f;
                float roundEnd = max(0.f, along - 7.8f) * 1.33f;
                float arm = sqrtf(lateral * lateral + high * high + roundEnd * roundEnd) - radius;
                delta = smin(delta, arm, 5.6f);
                delta = smax(delta, -1.7f - along, 3.2f);
            }
            out = min(out, delta);
        });
        for (int i = 0; i < 4; i++) {
            V m = h.joint[i][0];
            float head = i == 3 ? 7.55f : i == 1 ? 9.6f : 8.93f;
            capsule({20, m.y * .62f, -1.35f}, m, 10.9f, head, 5.6f);
            // The extensor passes over the bony crest of the metacarpal
            // and descends toward the first joint as the knuckle flexes.
            V ridge = m + V{-3, .18f * (i - 1), 3.26f + 1.32f * h.press};
            capsule({29, m.y * .72f, 4.2f}, ridge, 4.6f, .65f * head, 4.9f);
        }
        // Opposing thenar and hypothenar eminences.
        capsule({10, 8, -6.2f}, {44, 16, -7.3f}, 9.9f, 7.8f, 6.f);
        capsule({13, -10, -7.9f}, {33, -13, -7.1f}, 11.8f, 12.0f, 7.2f);
        capsule({14, -8, -11}, {26, -12, -10}, 8.4f, 9.8f, 5.f);
        if (!h.side) {
            float open = sm(7, 14, h.time) * (1 - sm(20, 25, h.time));
            if (open > 0) {
                capsule(
                    {13, -5, -9 - 6 * open}, {40 + 8 * open, -9, -8 - 12 * open}, 10.1f * open,
                    11.7f * open, 8.f * open
                );
            }
        }
    }
    void capsule(V a, V b, float ra, float rb, float k) {
        V ray = b - a;
        float i2 = 1 / (sq(ray) + 1e-10f);
        float r = max(ra, rb) + k + 4;
        V add = {r, r, r};
        box(vmin(a, b) - add, vmax(a, b) + add, [&](float &d, V p) {
            V q = p - a;
            float u = sat(dot(q, ray) * i2);
            float r2 = sq(q - ray * u);
            float val = sqrtf(r2) - mix(ra, rb, u);
            d = smin(d, val, k);
        });
    }
    void thumb() {
        const auto &t = h.joint[4];
        const auto &i = h.joint[0];
        V branch = mix(t[0], t[1], .58f);
        // Triangular first web thickens toward the thenar eminence and retracts as
        // the first metacarpal abducts. Ends short of the index PIP.
        capsule({18, -11, -5}, branch, 12.8f, 12.9f, 7.f);
        capsule(branch, mix(i[0], V{22, -18, -3}, .44f), 10.0f, 8.5f, 5.8f);
        capsule(mix(t[0], t[1], .75f), mix(i[0], V{22, -18, -3}, .25f), 7.1f, 6.2f, 4.4f);
        capsule(branch, t[1], 11.9f, 10.5f, 4.4f);
    }
    void digits() {
        for (int i = 0; i < 5; i++)
            for (int j = i == 4 ? 1 : 0; j < 3; j++) {
                const Link &a = h.links[3 * i + j];
                float r = a.r0 + 7;
                V add = {r, r, r};
                V lateral = cross(a.t, a.n);
                box(vmin(a.a, a.b) - add, vmax(a.a, a.b) + add, [&](float &d, V p) {
                    V q = p - a.a;
                    float t = dot(q, a.t) / a.l, u = sat(t);
                    V off = q - a.t * (u * a.l);
                    float f = dot(off, a.n), side = dot(off, lateral);
                    float rad = mix(a.r0, a.r1, u), thick = rad;
                    float blend = 1.48f;
                    if (i < 4) rad += h.press * .16f * (j == 0 ? sm(.19f, .74f, u) : (j == 1 ? 1 - u : 0));
                    if (j == 0) {
                        rad -= .54f * 4 * u * (1 - u);
                        float knuckle = sm(.68f, .95f, u);
                        rad += .27f * knuckle;
                        thick -= .53f * gauss((u - .48f) / .27f);
                        thick += .48f * (1 - u);
                        blend += 3.9f * (1 - sm(.035f, .31f, t));
                    } else if (j == 1) {
                        rad -= .56f * 4 * u * (1 - u);
                        thick -= .39f + .32f * gauss((u - .57f) / .32f);
                    } else {
                        rad += .19f * 4 * u * (1 - u);
                        thick -= .6f * u;
                    }
                    // Knuckles taper to an oval shaft. The palmar half carries a thicker,
                    // softly compressed pulp and a shorter terminal cap than the nail bed.
                    float pad = sm(.2f, .77f, u) * (1 - sm(1.04f, 1.44f, t));
                    if (f < 0) {
                        float shift = j == 2 ? .86f : .4f;
                        f += shift * pad;
                        thick += (j == 2 ? .34f : .15f) * pad;
                        if (j > 0) thick -= h.press * .50f * pad;
                    }
                    float axial = (t - u) * a.l;
                    if (j == 2 && t > 1) axial *= 1.04f;
                    // The lateral keels of the condyles widen near the middle
                    // hinge. Dorsal tissue gathers on either side of the fold.
                    if (i < 4 && j < 2) {
                        float knuckle = j == 0 ? (1 - u) * a.l : u * a.l;
                        float crest = gauss((knuckle - 1.5f) / 3.6f);
                        rad += .21f * crest;
                        thick += (.52f + .12f * side / rad) * crest;
                        if (f > 0 && j == 0)
                            thick -= .24f * gauss((knuckle - 4.f + .04f * side * side) / .92f);
                    }
                    float rf = f * (rad / thick);
                    // A compressed finger has a broad dorsal surface and narrow lateral
                    // grooves. Blend an ellipse toward a soft, squared cross-section at rest.
                    float flat = (i < 4 && j < 2 ? .46f + .18f * h.press : .29f);
                    float s2 = side * side, f2 = rf * rf;
                    float dist = sqrtf(axial * axial + s2 + f2 - flat * (s2 * f2) / (s2 + f2 + .01f)) - rad;
                    if (h.side && i == 2 && j == 0) {
                        // Square the springy pad very slightly against the circular bore.
                        float seat = fabsf(t - Hand::bandSeat) * a.l;
                        float ridge = gauss((seat - Hand::bandHalfWidth - 1.55f) / 1.07f);
                        float inside = sqrtf(side * side + f * f) - Hand::bandBore;
                        dist = mix(dist - .22f * ridge, inside, 1 - sm(1.6f, 3.7f, seat));
                    }
                    if (j == 2 && f > 0) {
                        // Slight planar compression across the firm nail.
                        float top = thick * .92f - .022f * side * side;
                        dist = smax(dist, (f - top) - max(0.f, .15f - t) * 11.f, 1.35f);
                    }
                    d = smin(d, dist, blend);
                });
            }
    }
    float sample(V p) const {
        V q = (p - low) / step;
        if (q.x < 0 || q.x >= nx - 1 || q.y < 0 || q.y >= ny - 1 || q.z < 0 || q.z >= nz - 1) return 12;
        int x = int(q.x), y = int(q.y), z = int(q.z), idx = x + y * nx + z * plane;
        V t = {q.x - x, q.y - y, q.z - z};
        auto row = [&](int i) { return mix(field[i], field[i + 1], t.x); };
        auto slab = [&](int i) { return mix(row(i), row(i + nx), t.y); };
        return mix(slab(idx), slab(idx + plane), t.z);
    }
    Mesh mesh() {
        Mesh m;
        m.v.reserve(17000);
        m.quad.reserve(17000);
        id.assign(plane * nz, -1);
        const int off[] = {0, 1, nx, nx + 1, plane, plane + 1, plane + nx, plane + nx + 1};
        for (int z = 1; z < nz - 2; z++)
            for (int y = 1; y < ny - 2; y++)
                for (int x = 1; x < nx - 2; x++) {
                    int at = x + nx * y + plane * z;
                    const float *p = field.data() + at;
                    const bool sign = (p[0] < 0);
                    if (fabsf(p[0]) > 3.1f * step) continue;
                    int mark = 0;
                    float val[8];
                    for (int j = 0; j < 8; j++) {
                        val[j] = p[off[j]];
                        mark |= (val[j] < 0) << j;
                    }
                    if (mark == 0 || mark == 255) continue;
                    V pt = {};
                    int n = 0;
                    for (int q = 0; q < 8; q++) {
                        V org = {float(q & 1), float((q >> 1) & 1), float(q >> 2)};
                        for (int k = 1; k <= 4; k *= 2) {
                            if ((q & k) || ((mark >> q) & 1) == ((mark >> (q + k)) & 1)) continue;
                            float t = val[q] / (val[q] - val[q + k]);
                            pt += org;
                            if (k == 1)
                                pt.x += t;
                            else if (k == 2)
                                pt.y += t;
                            else
                                pt.z += t;
                            n++;
                        }
                    }
                    pt *= 1.f / n;
                    V dn = {};
                    for (int j = 0; j < 8; j++) {
                        float w = (j & 1 ? pt.x : 1 - pt.x) * (j & 2 ? pt.y : 1 - pt.y) *
                                  (j & 4 ? pt.z : 1 - pt.z);
                        const float *s = p + off[j];
                        dn += V{s[1] - s[-1], s[nx] - s[-nx], s[plane] - s[-plane]} * w;
                    }
                    int ii = int(m.v.size());
                    id[at] = ii;
                    m.v.push_back({low + (V{float(x), float(y), float(z)} + pt) * step, norm(dn)});
                    auto add = [&](int a, int b) {
                        int i1 = id[at - a], i2 = id[at - a - b], i3 = id[at - b];
                        if (min(i1, min(i2, i3)) >= 0) m.quad.push_back({ii, i1, i2, i3});
                    };
                    if (sign != (val[1] < 0)) add(nx, plane);
                    if (sign != (val[2] < 0)) add(plane, 1);
                    if (sign != (val[4] < 0)) add(1, nx);
                }
        return m;
    }
};

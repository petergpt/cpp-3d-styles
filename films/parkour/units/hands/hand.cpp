#include "watch.hpp"
#include <memory>
struct Hit {
    float z = -1e6f;
    V n = {};
    int tag = -1;
};
struct RGBa {
    V c;
    float a = 0;
    RGBa operator+(RGBa p) const { return {c + p.c, a + p.a}; }
    RGBa operator*(float t) const { return {c * t, a * t}; }
    RGBa &operator+=(RGBa p) {
        c += p.c;
        a += p.a;
        return *this;
    }
};
struct Surface {
    int x0, y0, w, h;
    float sx, sy;
    vector<Hit> buf;
    Surface(int x, int y, int width, int height, float sx, float sy)
        : x0(x), y0(y), w(width), h(height), sx(sx), sy(sy), buf(width * height) {}
    void clear() { fill(buf.begin(), buf.end(), Hit{}); }
    V project(V v) { return {v.x * sx - x0 - .5f, v.y * sy - y0 - .5f, v.z}; }
    V world(int x, int y, float z) { return {(x + x0 + .5f) / sx, (y + y0 + .5f) / sy, z}; }
    void tri(Vertex a, Vertex b, Vertex c, int tag) {
        V m = vmin(a.p, vmin(b.p, c.p)), M = vmax(a.p, vmax(b.p, c.p));
        int left = max(0, int(ceilf(m.x))), right = min(w - 1, int(floorf(M.x)));
        int top = max(0, int(ceilf(m.y))), bottom = min(h - 1, int(floorf(M.y)));
        if (left > right || top > bottom) return;
        V e = b.p - a.p, g = c.p - a.p;
        float det = e.x * g.y - e.y * g.x;
        if (fabsf(det) < 1e-8f) return;
        float r = 1 / det;
        for (int y = top; y <= bottom; y++) {
            float dy = y - a.p.y;
            for (int x = left; x <= right; x++) {
                float dx = x - a.p.x, u = (dx * g.y - dy * g.x) * r, v = (dy * e.x - dx * e.y) * r;
                if (u < -.00005f || v < -.00005f || u + v > 1.00005f) continue;
                Hit &p = buf[y * w + x];
                float z = a.p.z + u * e.z + v * g.z;
                if (z > p.z) {
                    p.z = z;
                    p.tag = tag;
                    p.n = a.n * (1 - u - v) + b.n * u + c.n * v;
                }
            }
        }
    }
    void draw(Mesh &m, const Hand &H) {
        for (auto &v : m.v) {
            v.p = project(H.project(v.p));
            v.n = H.vec(v.n);
        }
        for (auto &q : m.quad) {
            const auto &a = m.v[q[0]], &b = m.v[q[1]], &c = m.v[q[2]], &d = m.v[q[3]];
            tri(a, b, c, H.side);
            tri(a, c, d, H.side);
        }
    }
    void timepiece(const Hand &h) {
        auto vertex = [&](Vertex v) { return Vertex{project(h.project(v.p)), h.vec(v.n)}; };
        watch::draw(h, [&](Vertex a, Vertex b, Vertex c, int material) {
            tri(vertex(a), vertex(b), vertex(c), material);
        });
    }
    void ring(const Hand &H) {
        const Link &l = H.links[6];
        float t = Hand::bandSeat;
        V c = mix(l.a, l.b, t);
        V b = cross(l.t, l.n);
        constexpr int N = 48, M = 8;
        Vertex q[N][M];
        for (int i = 0; i < N; i++) {
            float u = 2 * PI * i / N;
            V radial = l.n * cosf(u) + b * sinf(u);
            for (int j = 0; j < M; j++) {
                constexpr float rim[][3] = {
                    { -2.2f,  7.4f, -.93f},
                    {-2.15f, 7.95f, -.63f},
                    {-1.83f, 8.31f, -.34f},
                    { -1.3f, 8.43f, -.09f},
                    {  1.3f, 8.43f,  .09f},
                    { 1.83f, 8.31f,  .34f},
                    { 2.15f, 7.95f,  .63f},
                    {  2.2f,  7.4f,  .93f}
                };
                V p = c + l.t * (rim[j][0] * Hand::bandHalfWidth / 2.2f) +
                      radial * (Hand::bandBore + (rim[j][1] - 7.4f) * 1.36f),
                  n = norm(radial * (1 - fabsf(rim[j][2])) + l.t * rim[j][2]);
                q[i][j] = {project(H.project(p)), H.vec(n)};
            }
        }
        for (int i = 0; i < N; i++)
            for (int j = 0; j < M - 1; j++) {
                int k = (i + 1) % N;
                tri(q[i][j], q[k][j], q[i][j + 1], 2);
                tri(q[k][j], q[k][j + 1], q[i][j + 1], 2);
            }
    }
};
float noise(V a) {
    return sinf(1.8f * a.x + 2.68f * a.y + .78f * a.z + 1.7f * sinf(.83f * a.y - 1.2f * a.z));
}
float horizon(const Surface &s, int x, int y, V n) {
    const Hit &center = s.buf[y * s.w + x];
    float occ = 0;
    constexpr float d[8][2] = {
        {      1,       0},
        { .7071f,  .7071f},
        {      0,       1},
        {-.7071f,  .7071f},
        {     -1,       0},
        {-.7071f, -.7071f},
        {      0,      -1},
        { .7071f, -.7071f}
    };
    for (int k = 0; k < 8; k++) {
        float mx = 0;
        for (float a : {2.1f, 5.6f, 12.5f, 25.f}) {
            int u = x + int(roundf(d[k][0] * a * s.sx)), v = y + int(roundf(d[k][1] * a * s.sy));
            if (u >= 0 && v >= 0 && u < s.w && v < s.h) {
                const Hit &p = s.buf[v * s.w + u];
                if (p.tag < 0) continue;
                V delta = {(u - x) / s.sx, (v - y) / s.sy, p.z - center.z};
                float near = 1 / (1 + sq(delta) * .0017f);
                float ah = (dot(delta, n) - .2f) / sqrtf(sq(delta) + .05f);
                mx = max(mx, near * ah);
            }
        }
        occ += mx;
    }
    return occ * .125f;
}
// Stable dermal mottling and microfolds. Coordinates for the phalanges
// are carried by each link so tiny features travel with the knuckles.
static float hash3(int x, int y, int z) {
    uint32_t h = uint32_t(x) * 0x720f31bdu ^ uint32_t(y) * 0x93fead17u ^ uint32_t(z) * 0xad3aaf8bu;
    h ^= h >> 16;
    h *= 0x7feb352du;
    h ^= h >> 15;
    h *= 0x846ca68bu;
    h ^= h >> 16;
    return float(h & 0xffffu) / 32767.f - 1;
}
static float silk(V q) {
    int x = floorf(q.x), y = floorf(q.y), z = floorf(q.z);
    float fx = sm(0, 1, q.x - x), fy = sm(0, 1, q.y - y), fz = sm(0, 1, q.z - z);
    auto f = [&](int Y, int Z) { return mix(hash3(x, Y, Z), hash3(x + 1, Y, Z), fx); };
    return mix(mix(f(y, z), f(y + 1, z), fy), mix(f(y, z + 1), f(y + 1, z + 1), fy), fz);
}
V shade(Surface &s, int x, int y, const Hand &H, const Sculpt &self, const Sculpt *other) {
    const Hit &hit = s.buf[y * s.w + x];
    V pn = H.unproject(s.world(x, y, hit.z)), p = H.inv(pn), n = norm(hit.n), nl = H.local(n);
    if (hit.tag >= watch::leather) return watch::shade(hit.tag, H, p, n);
    if (hit.tag == 2) {
        V r = n * (2 * n.z) - V{0, 0, 1};
        float glint = gauss((r.y + .47f) * 7) + .85f * gauss((r.x - .52f) * 15);
        float env = sm(-.28f, .1f, -r.y) + .63f * gauss((r.x + .38f) * 6);
        float shade = sm(7.f, 12.f, H.time) * (1 - sm(20.f, 25.f, H.time));
        float bounce = sm(-.6f, .45f, n.y);
        // A warm satin band with a broad diffuse return and narrower polished rims.
        float gain = H.ending ? .93f : .96f;
        return (V{99, 87, 75} + V{71, 77, 83} * env + V{114, 117, 119} * glint + V{44, 35, 29} * bounce) *
               (gain * (1 - .60f * shade));
    }
    float occ = horizon(s, x, y, n);
    float proximity = 0;
    for (float t : {2.5f, 6.f, 11.5f}) {
        float d = self.sample(p + nl * t);
        if (other) d = min(d, other->sample(other->h.inv(pn + n * (t * H.scale))));
        proximity += sat((t - d - .28f) / t);
    }
    proximity *= .333333f;

    float eclipse = 0;
    if (other && sq(other->h.origin - pn) < 130.f * 130.f) {
        // Penumbra of the opposite hand under the high, broad atrium skylight.
        // No image-space sticker is attached to the contact point.
        V light = norm({.46f, -.84f, .73f});
        V q = other->h.inv(pn + n * .8f);
        V v = other->h.local(light);
        for (float t : {2.6f, 5.8f, 11.f, 18.f, 27.f, 39.f, 53.f}) {
            float d = other->sample(q + v * t);
            eclipse = max(eclipse, sm(t * .31f, -1.3f, d) * sm(64.f, 13.f, t));
        }
    }

    float emerge = dot(p, H.forearm);
    float wrist = sm(24, -1, emerge) * (1 - sm(16, 35, p.x));
    float rimDepth = dot(p, H.cuff);
    float lining = sm(9, -15, rimDepth) * sm(35, 10, p.x);
    float u = 0, md = 9e3;
    const Link *best = nullptr;
    for (auto &l : H.links) {
        float t = sat(dot(p - l.a, l.t) / l.l);
        float dist = sq(p - mix(l.a, l.b, t));
        if (dist < md) {
            md = dist;
            u = t;
            best = &l;
        }
    }
    const Link &b = *best;
    V q = p - b.a;
    float lon = dot(q, b.t), side = dot(q, cross(b.t, b.n)), projection = dot(q, b.n);
    float d = lon / b.l, r = mix(b.r0, b.r1, u);
    float bone = sm(4.f, 0.f, fabsf(sqrtf(md) - r));
    float finger = bone * (b.section == 0 ? sm(-1.f, 7.f, lon) : 1.f);
    float dorsal = sm(-.15f, .9f, nl.z);
    float joint = gauss(lon / 6) + gauss((lon - b.l) / 6);
    float creases = 0, nail = 0, cuticle = 0, crescent = 0;
    if (b.section > 0 || b.finger != 4) {
        float f = projection / r;
        float t = lon + .045f * side * side;
        float st = lon - b.l + .045f * side * side;
        if (b.section > 0) creases += .75f * gauss(t / .67f) + .34f * gauss((t - 1.68f) / .47f);
        if (b.section != 2) creases += .7f * gauss(st / .65f) + .28f * gauss((st + 1.38f) / .53f);
        creases *= finger * sm(.05f, .65f, fabsf(f)) * (f > 0 ? .63f : 1);
        if (b.section == 2) {
            float v = (side + .22f * sinf(.2f * lon)) / (r * (b.finger == 4 ? .73f : .70f));
            float w = (lon - b.l * .785f + .16f * side) / (b.l * .46f);
            float dist = .74f * v * v * v * v + .76f * w * w * w * w + .40f * v * v + .38f * w * w;
            float m = sm(.34f, .80f, f);
            nail = (1 - sm(.82f, 1.28f, dist)) * m;
            cuticle = gauss((dist - 1.26f) * 1.92f) * m * sm(.92f, .3f, w);
            crescent = sm(.64f, .83f, w + .15f * v * v) * nail;
        }
    }
    // Fine transverse folds follow the joint bisector over the moving
    // knuckles. Their arc and separation vary with the bend of the finger.
    float folds = 0, ridgeLight = 0;
    if (finger > .05f) {
        for (int j = 1; j <= 2; j++) {
            V offset = p - H.joint[b.finger][j];
            if (sq(offset) > 180) continue;
            const Link &before = H.links[3 * b.finger + j - 1], &after = H.links[3 * b.finger + j];
            V mid = norm(before.t + after.t);
            V front = norm(before.n + after.n);
            float u = dot(offset, mid), v = dot(offset, cross(mid, front));
            float curve = u + .032f * v * v + .15f * sinf(v * .64f + .85f * b.finger);
            float mask = sm(.25f, .88f, dot(nl, front)) * sm(7, 3.6f, fabsf(v));
            float tension = .45f + .55f * sm(.99f, .44f, dot(before.t, after.t));
            float center = gauss(curve / .62f);
            float upper = gauss((curve - 2.f - .08f * v) / .53f);
            float lower = gauss((curve + 1.85f + .12f * v) / .50f);
            float broad = gauss(curve / 4.1f);
            folds += (.8f * center + .56f * upper + .35f * lower + .12f * broad) * mask * tension;
            ridgeLight += gauss((curve + .71f) / .52f) * mask;
        }
    }
    float out = sm(15, 65, p.x);
    float palmar = sm(.5f, -.4f, nl.z);
    float warm = sm(.16f, .88f, finger) * .50f + .32f * joint * bone + .22f * out + .14f * palmar;
    V base = mix(V{157, 125, 108}, V{172, 127, 113}, warm);
    if (H.side) base += V{3, 2, 2};
    base += V{4, 6, 5} * sm(.1f, .9f, 1 - H.press);
    V localtex = {lon + 29 * b.section, side + 21 * b.finger, projection};
    V tx = finger > .60f ? localtex : p;
    float large = silk(tx * .125f), medium = silk(tx * .388f), fine = silk(tx * .91f);
    float cloud = 5.6f * large + 4.95f * medium + 5.6f * fine + 2.6f * noise(tx * .96f);
    float pore = sm(.59f, .87f, -medium) * sm(.15f, .83f, large + .33f);
    float vein = gauss((p.y - 5.2f + 1.6f * sinf(.26f * p.x) + .17f * p.x) / 1.25f);
    vein += .58f * gauss((p.y + 7.4f + 1.38f * sinf(.16f * p.x) - .13f * p.x) / 1.33f);
    vein *= dorsal * sm(3, 15, p.x) * (1 - sm(33, 54, p.x)) * (1 - finger);
    base -= V{10, 4, 1} * vein + V{12, 13, 9} * pore;
    // Subcutaneous colour is broader than the pores. Small pale ridges
    // over the metacarpal heads break up the warm areas between the joints.
    float knuckles = 0, tendon = 0;
    if (dorsal > .02f && p.x > 5 && p.x < 73) {
        for (int i = 0; i < 4; i++) {
            V k = H.joint[i][0];
            float t = sat(p.x / k.x), v = p.y - k.y * (.42f + .58f * t);
            float line = v + .5f * sinf(.13f * p.x + 1.4f * i);
            float along = (p.x - k.x + 2.f);
            knuckles += gauss(along / 7.8f) * gauss(v / 5.8f);
            tendon += gauss(line / 2.5f) - .58f * gauss((line + 3.6f) / 2.2f);
        }
        tendon *= dorsal * sm(5, 18, p.x) * sm(60, 40, p.x);
        knuckles *= dorsal;
    }
    float diffuse = silk(p * .064f);
    base += V{5, 1, -1} * diffuse + V{5, 5, 4} * tendon + V{10, 6, 3} * knuckles;
    float fold = .75f * sinf(2.1f * lon + .14f * side * side + .4f * medium) +
                 .25f * sinf(4.6f * lon + .14f * side * side);
    cloud += 5 * fold * joint * finger;
    if (b.finger == 4) cloud -= 7.f * sm(.1f, .85f, finger);

    base += V{1, .90f, .83f} * cloud;
    base += V{5, 2, 3} * palmar;
    base = mix(base, V{146, 105, 94} + V{5, 3, 3} * noise(p * .1f), nail * .74f);
    float bounce = dot(n, norm({-.60f, .45f, .57f}));
    float sky = dot(n, norm({.76f, -.55f, .62f}));
    float diff = .961f + .169f * sky + .011f * bounce - .039f * n.y;
    float turn = sm(6, 13, H.time) * (1 - sm(20, 26, H.time));
    float shade = 0;
    if (H.side) {
        // The supporting palm turns toward the dark trousers. The thumb and
        // finger edges keep the long reflection of the atrium overhead.
        float radial = (pn.x - H.origin.x) + .18f * (pn.y - H.origin.y);
        float cup = sm(2, -17, radial);
        shade = turn * (.22f * cup + .052f * sm(10.f, -11.f, radial));
        shade *= 1 - .7f * sm(54, 70, pn.y - H.origin.y);
        diff += turn * (.105f * sm(-14, 5, radial) - shade);
    } else {
        diff += turn * (.11f * sm(-25, 6, pn.x - H.origin.x) - .1f * finger);
    }
    float open = 1 - sm(1.f, 5.f, H.time);
    float dash = sm(88, 93, H.time) * (1 - sm(96, 99, H.time));
    float run = sm(95, 100, H.time) * (1 - sm(106, 107, H.time));
    float down = sm(2, 5, H.time) * (1 - sm(7, 13, H.time));
    diff -= open * (H.side ? .05f : .081f) + .070f * dash + .17f * run + .052f * down;
    diff -= sm(19, 25, H.time) * (1 - sm(27, 33, H.time)) * .035f;
    if (H.side == 0) diff -= sm(82, 88, H.time) * (1 - sm(93, 96, H.time)) * .03f;
    float sheen = powf(sat(dot(n, norm({.35f, -.40f, .85f}))), 17.f);
    float rim = powf(1 - sat(n.z), 2.5f);
    V light = base * diff + V{8, 8, 9} * sheen * (1 + .32f * nail) + V{8, 6, 8} * rim;
    // The translucent free edge catches a narrow cool sky reflection.
    float reflectedSky = gauss((n.y - .18f * n.x + .18f) * 7.f);
    light += V{11, 10, 10} * crescent + V{5, 6, 7} * (reflectedSky * nail);
    light -= V{13, 13, 11} * cuticle + V{29, 26, 22} * creases;
    light += V{11, 10, 9} * ridgeLight - V{34, 31, 27} * folds;
    // Palmar creases branch as the metacarpals close. Their coordinates stay
    // on the flesh when the whole wrist turns and the light crosses it.
    float palmMask = palmar * sm(13, 27, p.x) * (1 - sm(48, 64, p.x)) * (1 - finger);
    float lifeLine = gauss((p.y + 4 + .015f * (p.x - 31) * (p.x - 31) - .18f * (p.x - 31)) / .78f);
    float headLine = gauss((p.x - 43 - .23f * p.y + .009f * p.y * p.y) / .75f);
    light -= V{15, 16, 14} * ((lifeLine + .72f * headLine) * palmMask * (.6f + .4f * H.press));
    float seam = 0;
    if (finger > .05f) {
        float next = 50;
        for (auto &l : H.links) {
            if (l.finger == b.finger) continue;
            float t = sat(dot(p - l.a, l.t) / l.l);
            float dst = len(p - mix(l.a, l.b, t)) - mix(l.r0, l.r1, t);
            next = min(next, dst);
        }
        seam = sm(3.7f, -.2f, next) * finger;
    }
    light *= 1 - .42f * occ - .094f * proximity;
    light -= V{35, 29, 26} * eclipse;

    light -= V{36, 34, 29} * seam + V{5, 1, 0};
    light += V{10, 10, 11} * dorsal * (1 - finger) * sm(15.f, 52.f, p.x);
    light -= V{5, 8, 7} * sm(.5f, .84f, proximity);
    if (H.side && b.finger == 4) {
        float dark = gauss((d - .20f) / .32f) * sm(.08f, .70f, finger);
        light -= V{12, 12, 11} * dark;
    }
    // Cloth bounce and the small contact shadow inside the seam travel
    // along the forearm, not along the viewing ray. The two occluders
    // overlap where the wristwatch is sitting against the shirt.
    float watchFoot = H.side ? 1 - sm(H.strap - .8f, H.strap + 3.3f, emerge) : 0;
    watchFoot *= 1 - sm(14, 28, p.x);
    float shadow = .19f * wrist + .115f * lining;
    light *= 1 - max(shadow, .16f * watchFoot);
    light += V{2, 3, 5} * wrist;
    float clasp = sm(28, 36, H.time) * (1 - sm(84, 91, H.time));
    float shaft = b.finger == 4 ? 0 : finger;
    float thumb = b.finger == 4 ? finger : 0;
    float nearCuff = sm(31, 4, emerge) * (1 - sm(20, 40, p.x));
    // Light reflected from the screen-right windows runs over the thumb,
    // leaving a softer terminator on the hand in front of the trousers.
    if (H.side) {
        light += V{8, 5, 4} * clasp * (1 - shaft) * (1 - nearCuff);
        light -= V{12, 10, 9} * clasp * thumb * sm(.5f, .88f, d);
        light += V{12, 9, 8} * open * (1 - shaft);
        light -= turn * (V{5, 8, 9} * (1 - shaft) + V{8, 5, 5} * thumb);
    } else {
        light += V{7, 6, 5} * clasp * shaft;
        light -= V{3, 4, 4} * clasp * (1 - shaft);
        light += V{18, 15, 13} * open * shaft - V{10, 11, 10} * open * (1 - shaft);
        light += turn * (V{11, 8, 8} * shaft - V{4, 3, 2} * (1 - shaft));
    }
    // Colder skylight in the wide shot and soft falloff as the fingertips
    // tuck behind the chin. Leave a warm, narrow pressure flush at each hinge.
    if (H.ending) {
        float neck = sm(527, 538, H.time) * sm(14, 73, p.x);
        light = light * .866f + V{13, 13, 18} - V{10, 10, 8} * neck;
    }
    float bent = joint * finger * H.press * (1 - nail);
    light += V{5, 1.5f, -.4f} * bent;
    light += V{5, 4, 4} * sm(.12f, .52f, occ) * shaft;
    // Light diffuses into the fleshy pads and falls away at the folded
    // thumb web. The shadow varies as the index and thumb open apart.
    if (H.side && clasp > 0) {
        float web = gauss((p.x - 51.f) / 15.f) * gauss((p.y + 23.f) / 8.5f);
        light -= V{15, 13, 11} * web * clasp * (1 - thumb);
        light += V{7, 6, 5} * shaft * clasp;
    }
    return light;
}
void blur(vector<RGBa> &v, int w, int h, float sigma) {
    int k = ceilf(2.8f * sigma);
    vector<float> wt(k + 1);
    float norm = 0;
    for (int i = 0; i <= k; i++) {
        wt[i] = expf(-.5f * i * i / (sigma * sigma));
        norm += (1 + (i > 0)) * wt[i];
    }
    for (auto &f : wt)
        f /= norm;
    vector<RGBa> wip(v.size());
    for (int axis = 0; axis < 2; axis++) {
        int step = axis ? w : 1;
        for (int y = 0; y < h; y++)
            for (int x = 0; x < w; x++) {
                const int i = y * w + x;
                RGBa q = v[i] * wt[0];
                for (int j = 1; j <= k; j++) {
                    int l = axis ? min(y, j) : min(x, j), r = axis ? min(h - y - 1, j) : min(w - x - 1, j);
                    q += (v[i - step * l] + v[i + step * r]) * wt[j];
                }
                wip[i] = q;
            }
        v.swap(wip);
    }
}
struct Film {
    int W, H;
    float sx, sy;
    vector<uint8_t> pix;
    Film(int a, int b) : W(a), H(b), sx(a / 1600.f), sy(b / 900.f), pix(size_t(a) * b * 4) {}
    void frame(int f) {
        fill(pix.begin(), pix.end(), 0);
        if (f < 0 || f > 553 || (f > 106 && f < 521)) return;
        V lo = {2e5, 2e5, 0}, hi = {-2e5, -2e5, 0};
        float speed = 0;
        for (int j = 0; j < 2; j++) {
            Hand a(j, f - .44f), b(j, f + .44f);
            for (auto h : {&a, &b}) {
                auto push = [&](V p, float pad) {
                    lo = vmin(lo, p - V{pad, pad, 0});
                    hi = vmax(hi, p + V{pad, pad, 0});
                };
                push(h->origin, 38 * h->scale + 8);
                for (auto &r : h->joint)
                    for (V p : r)
                        push(h->project(p), 21 * h->scale + 7);
            }
            for (int i = 0; i < 5; i++) {
                V d = a.project(a.joint[i][3]) - b.project(b.joint[i][3]);
                speed = max(speed, sqrtf(d.x * d.x + d.y * d.y));
            }
        }
        int x0 = max(0, int(floorf(lo.x * sx))), y0 = max(0, int(floorf(lo.y * sy)));
        int x1 = min(W, int(ceilf(hi.x * sx))), y1 = min(H, int(ceilf(hi.y * sy)));
        if (x1 <= x0 || y1 <= y0) return;
        Surface s(x0, y0, x1 - x0, y1 - y0, sx, sy);
        vector<RGBa> avg(s.buf.size());
        float swing = max(sm(4, 7, f) * (1 - sm(11, 15, f)), sm(18, 22, f) * (1 - sm(27, 31, f)));
        float shutter = (f >= 93 && f <= 106 ? .51f : f >= 521 ? .44f : .43f + .30f * swing);
        int ns = clamp(int(ceilf(speed * shutter * .36f)), 1, 13);
        if (auto a = getenv("HANDS_SAMPLES")) ns = max(1, atoi(a));
        float cell = ns > 3 ? 1.54f : .98f;
        if (auto a = getenv("HANDS_CELL")) cell = atof(a);
        for (int k = 0; k < ns; k++) {
            float time = float(f) + shutter * ((k + .5f) / ns - .5f);
            s.clear();
            Hand pair[2] = {
                {0, time},
                {1, time}
            };
            unique_ptr<Sculpt> fields[2];
            for (auto &h : pair) {
                if (h.origin.y > 900 + 144 * h.scale || h.origin.x > 1600 + 144 * h.scale) continue;
                if (h.side && fields[0]) h.pressThumb(*fields[0]);
                fields[h.side] = make_unique<Sculpt>(h, cell);
                Mesh m = fields[h.side]->mesh();
                s.draw(m, h);
                if (h.side) {
                    s.ring(h);
                    s.timepiece(h);
                }
            }
            for (int y = 0, i = 0; y < s.h; y++)
                for (int x = 0; x < s.w; x++, i++)
                    if (s.buf[i].tag >= 0) {
                        int o = min(s.buf[i].tag, 1);
                        V c = shade(s, x, y, pair[o], *fields[o], fields[1 - o].get());
                        float visible = 1;
                        if (f >= 531) {
                            auto &h = pair[o];
                            V camera = h.unproject(s.world(x, y, s.buf[i].z));
                            float behind = h.underCollar(camera);
                            visible -= behind;
                            c *= 1.f - .13f * sm(0.f, .55f, behind);
                        }
                        avg[i] += RGBa{c, 1} * (visible / ns);
                    }
        }
        float sigma = (f >= 521 ? .585f : .485f) + min(1.19f, speed * .010f) + .28f * swing;
        if (auto a = getenv("HANDS_BLUR")) sigma = atof(a);
        if (sigma > .01f) blur(avg, s.w, s.h, max(.45f, sigma * sx));
        for (int y = 0, i = 0; y < s.h; y++)
            for (int x = 0; x < s.w; x++, i++)
                if (avg[i].a >= .5f / 255) {
                    auto b = pix.data() + 4 * ((y + y0) * W + x + x0);
                    V c = avg[i].c / avg[i].a;
                    auto cv = [](float f) { return uint8_t(clamp(f + .5f, 0.f, 255.f)); };
                    b[0] = cv(c.x);
                    b[1] = cv(c.y);
                    b[2] = cv(c.z);
                    b[3] = cv(avg[i].a * 255);
                }
    }
};
int main(int argc, char **argv) {
    if (argc != 5) return 2;
    int W = atoi(argv[1]), H = atoi(argv[2]), first = atoi(argv[3]), num = atoi(argv[4]);
    if (W < 1 || H < 1 || num < 0) return 2;
    Film film(W, H);
    for (int i = first; i < first + num; i++) {
        film.frame(i);
        if (fwrite(film.pix.data(), 1, film.pix.size(), stdout) != film.pix.size()) return 3;
    }
    return 0;
}

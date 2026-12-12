// Standalone checks for the two hand performances, including shutter tails.
#include "watch.hpp"

int main() {
    int poses = 0, bones = 0, pinches = 0, rests = 0;
    float lengthError = 0, axisError = 0, lensError = 0, pinchError = 0;
    float edgeError = 0, contactError = 0;
    for (auto shot : {
             pair{  0, 106},
             pair{521, 553}
    }) {
        for (int f = shot.first; f <= shot.second; ++f) {
            for (int j = -5; j <= 5; ++j) {
                float t = f + j * .091f;
                for (int side = 0; side < 2; ++side) {
                    Hand hand(side, t);
                    if (side && j == 0 && (f == 0 || (f >= 35 && f <= 84))) {
                        Hand lead(0, t);
                        Sculpt skin(lead, .98f);
                        hand.pressThumb(skin);
                        V p = lead.inv(hand.tr(hand.joint[4][3]));
                        float r = hand.radius[4][3] * hand.scale / lead.scale;
                        float compression = r - skin.sample(p);
                        contactError = max(contactError, fabsf(compression - .6f));
                        ++rests;
                    }
                    auto seam = parkour::cuff(t, side);
                    if (!(hand.scale > .2f && hand.scale < 1.5f && hand.width > 10 && hand.width < 70))
                        return 1;
                    V centre = hand.project({});
                    if (centre.x != seam.x || centre.y != seam.y || hand.angle != seam.angle) return 2;
                    for (V v : {hand.axis, hand.across, hand.back, hand.forearm, hand.span, hand.rise}) {
                        if (!isfinite(len(v))) return 3;
                        axisError = max(axisError, fabsf(1 - len(v)));
                    }
                    axisError = max(axisError, fabsf(dot(hand.span, hand.forearm)));
                    axisError = max(axisError, fabsf(dot(hand.rise, hand.forearm)));
                    axisError = max(axisError, fabsf(dot(hand.span, hand.rise)));
                    if (side) {
                        watch::Mount m(hand);
                        axisError = max(axisError, fabsf(dot(m.normal, m.tangent)));
                        axisError = max(axisError, fabsf(dot(m.normal, hand.forearm)));
                    }
                    for (auto &link : hand.links) {
                        float length = len(hand.tr(link.a) - hand.tr(link.b)) / hand.scale;
                        if (!isfinite(length) || !isfinite(len(link.n))) return 4;
                        lengthError = max(lengthError, fabsf(length - link.l));
                        axisError = max(axisError, fabsf(dot(link.n, link.t)));
                        axisError = max(axisError, fabsf(1 - len(link.n)));
                        V camera = hand.unproject(hand.project(link.b));
                        lensError = max(lensError, len(camera - hand.tr(link.b)));
                        ++bones;
                    }
                    if (t >= 536) {
                        const auto &thumb = hand.links[14], &index = hand.links[2];
                        float gap = len(thumb.b - index.b) - thumb.r1 - index.r1;
                        pinchError = max(pinchError, fabsf(gap - 1.8f));
                        auto edge = parkour::collarGrip(t, side);
                        float ratio = (index.r1 + .9f) / (thumb.r1 + index.r1 + 1.8f);
                        V meet = hand.project(mix(index.b, thumb.b, ratio));
                        edgeError = max(edgeError, hypotf(meet.x - edge.x, meet.y - edge.y));
                        if (hand.underCollar(hand.tr(index.b)) > .01f ||
                            hand.underCollar(hand.tr(thumb.b)) < .99f)
                            return 6;
                        ++pinches;
                    }
                    ++poses;
                }
            }
        }
    }
    printf("%d hand poses, %d bone measurements, %d collar contacts.\n", poses, bones, pinches);
    printf(
        "Maximum errors in bone length %.6f, axes %.6f, projection %.6f, collar gap %.6f.\n", lengthError,
        axisError, lensError, pinchError
    );
    printf(
        "%d loaded thumb tests. Maximum compression error %.6f, collar alignment error %.6f.\n", rests,
        contactError, edgeError
    );
    return lengthError < .001f && axisError < .0001f && lensError < .001f && pinchError < .06f &&
                   edgeError < .025f && contactError < .26f
               ? 0
               : 5;
}

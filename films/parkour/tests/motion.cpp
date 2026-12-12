// Regression checks for the single-view body solve. These are invariants of
// the model, not claims that the unobserved depth is ground truth.
#include "../src/rig.h"
#include "../units/finale/acting.hpp"
#include <cmath>
#include <cstdio>

int main() {
    pk::Motion film;
    int live = 0, fixed = 0, corners = 0, headChecks = 0;
    float maxShift=0, worstLength=0;
    for (int f=0;f<554;++f) {
        auto start=pk::choreography(f);
        auto& pose=film.M[f];
        if (start.live() != pose.live()) return 1;
        if (!pose.live()) continue;
        ++live;
        if (!(pose.size()>0)) return 2;
        for (auto chain : pk::anatomy::chains) {
            for (int i : {chain.root,chain.tip}) {
                maxShift=std::max(maxShift,pk::dist(pose[i],start[i]));
                ++fixed;
            }
            int k=chain.hinge;
            for (float t : {-.5f,-.25f,0.f,.25f,.5f}) {
                auto at=film.eval(f,t);
                auto v=at[k];
                if (!(std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.z))) return 3;
                int g=f+(t<0?-1:1);
                if (!pk::anatomy::same(film.M,f,g)) {
                    if (pk::dist(v,pose[k])>.0001f) return 4;
                    ++corners;
                }
            }
        }
        if (f<=106 || f>=516) {
            performance::Pose head(f);
            performance::Expression speech(f);
            auto x=head.ex, y=head.ey, z=head.ez;
            float error=std::abs(x.len()-1)+std::abs(y.len()-1)+std::abs(z.len()-1)
                       +std::abs(x.dot(y))+std::abs(y.dot(z))+std::abs(z.dot(x));
            if (!std::isfinite(error) || !(head.scale>0) || !(speech.q>=0)) return 5;
            worstLength=std::max(worstLength,error);
            ++headChecks;
        }
    }
    std::printf("%d poses with the actor in view. %d shoulder, hip, wrist and ankle targets. Maximum shift %.6f.\n",live,fixed,maxShift);
    std::printf("%d shutter samples at shot boundaries. %d head bases. Maximum basis error %.7f.\n",corners,headChecks,worstLength);
    return live==510 && fixed==4080 && corners>0 && headChecks==145 && worstLength<.0001f && maxShift<.0001f ? 0 : 6;
}

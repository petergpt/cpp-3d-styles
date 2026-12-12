#pragma once
// The display drawer, links, clips, hands and cases are included in the actual
// reflection scene. The existing light rig is used where a ray misses the set.
namespace CaseLight {
constexpr unsigned samples=7;
struct Beam {
    V origin; float width;
    V direction; int pixel;
    V fallback; float strength;
    V coefficient; float reserved;
};
struct Hit { unsigned primitive; float u,v,distance; };
static_assert(sizeof(Beam)==64&&sizeof(Hit)==16&&sizeof(V)==12);
void trace(const void*positions,size_t triangles,const void*beams,size_t count,void*hits,unsigned sampleCount);
struct Receiver { V p; int pixel; V n; float pad; };
struct Terms { float sun,fill; };
static_assert(sizeof(Receiver)==32&&sizeof(Terms)==8);
static vector<Terms> availability;
static int current=-1;
static vector<Beam> rays;
inline void collect(int pixel,V p,V n,V r,V tint,V env,float ao,float patina,float scale,float rough){
    if(pixel<0||p.x< -1.102f||p.x>-.388f||p.y<.686f||p.y>1.012f||p.z<-.277f||p.z>.166f)return;
    const float smooth=sat(dot(n,r)*12.f);
    if(smooth<.002f)return;
    const V weight=tint*(scale*(1.f-patina)*(.42f+.57f*ao));
    rays.push_back({p+n*.000012f,rough,r,pixel,env,.84f*smooth,weight,0});
}
}

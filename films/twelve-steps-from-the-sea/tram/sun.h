#pragma once
// Fixed world-space directional atlas. Each baluster, shirt, and bamboo pole
// projects onto the next layer of the set.
#include "sequence.h"
struct SunAtlas {
    static constexpr int w=2736,h=1408;
    static constexpr float k=53;
    V u=unit(cross(Y,sunDir)),v=cross(sunDir,u);
    V O=V(29,5.5,0);
    vector<float> depth;
    V pt(V p)const{
        p-=O;return {w*.5f+dot(p,u)*k,h*.5f-dot(p,v)*k,dot(p,sunDir)};
    }
    void raster(const Set&s) {
        depth.assign(w*h,-2000);
        int nt=tramFirst<0?(int)s.ts.size():tramFirst;
        for(int j=0;j<nt;j++){
            auto&t=s.ts[j];V a=pt(t.p),b=pt(t.q),c=pt(t.r);
            int xl=max(0,int(ceilf(min({a.x,b.x,c.x})))),xr=min(w-1,int(floorf(max({a.x,b.x,c.x}))));
            int yl=max(0,int(ceilf(min({a.y,b.y,c.y})))),yr=min(h-1,int(floorf(max({a.y,b.y,c.y}))));
            if(xl>xr||yl>yr)continue;
            V d=b-a,e=c-a;float det=d.x*e.y-d.y*e.x;
            if(abs(det)<1e-7f)continue;
            float ux=e.y/det,uy=-e.x/det,vx=-d.y/det,vy=d.x/det;
            for(int y=yl;y<=yr;y++){
                int p=y*w+xl;
                float U=(xl-a.x)*ux+(y-a.y)*uy,T=(xl-a.x)*vx+(y-a.y)*vy;
                for(int i=0;i<=xr-xl;i++,p++){
                    float t=U+i*ux,g=T+i*vx;
                    if(t>=-.00002f&&g>=-.00002f&&t+g<=1.00002f)
                        depth[p]=max(depth[p],a.z+t*d.z+g*e.z);
                }
            }
        }
    }
    float occ(V p,V n)const{
        V q=pt(p+n*(dot(n,sunDir)<0?-.019f:.019f));
        if(q.x<3||q.y<3||q.x>w-4||q.y>h-4)return .77f;
        int i=int(q.x),j=int(q.y);
        float a=fract(q.x),b=fract(q.y),sum=0;
        float z=q.z+.029f+.033f*(1.f-abs(dot(sunDir,n)));
        for(int y=-1;y<3;y++){
            float wy=y==-1?1-b:y==2?b:1;
            int e=(j+y)*w+i;
            float t=float(depth[e-1]<z)*(1-a)+float(depth[e]<z)+float(depth[e+1]<z)+float(depth[e+2]<z)*a;
            sum+=wy*t;
        }
        return sum*(1.f/9.f);
    }
};
static SunAtlas shadows;
inline float sunFactor(V p,V n){return shadows.depth.empty()?0:shadows.occ(p,n);}

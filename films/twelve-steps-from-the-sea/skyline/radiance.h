#pragma once
#include "optics.h"
struct Waterfront{
    Pic blur,rough;
    vector<V> sources,halos,cabin;
    Waterfront(const Camera&cam,const Frame&out):blur(out.color),sources(cam.w),halos(cam.w),cabin(cam.w){
        // Pitching facets see an angular extent of the city. Integrate luminous waterfront
        // sources vertically while keeping their actual azimuth and colour.
        int w=cam.w,h=cam.h;
        for(int x=0;x<w;x++){
            float sy=cam.cy+cam.F*(cam.f.y+cam.r.y*(x-cam.cx)/cam.F+cam.p.y/1531.f)/cam.u.y;
            for(int y=max(0,int(sy-.122f*h));y<min(h,int(sy+1));y++){
                V c=out.color(x,y);
                if(out.z(x,y)>0&&out.z(x,y)<850)continue;
                float hi=peak(c);
                float gain=ss(.127f,.74f,hi)*expf((y-sy)/(.027f*h));
                sources[x]+=c*(gain*(.43f+min(2.4f,hi*.24f)));
            }
        }
        // Integrate the actual lit saloons, excluding the city visible through
        // the railings. Keep a narrow asymmetric lobe for reflected windows.
        vector<V> deck(w);
        for(int x=0;x<w;x++)if(out.hull[x]>0){
            int end=out.hull[x];
            for(int y=max(0,int(end-cam.F*.052f));y<end;y++){
                float z=out.z(x,y);
                if(z<=64||z>=230)continue;
                V c=out.color(x,y);float high=peak(c);
                deck[x]+=c*(ss(.058f,.29f,high)*min(1.f,1.8f/(high+.01f)));
            }
        }
        for(int x=0;x<w;x++){
            V c=0;float norm=0;
            int reach=max(4,w/190);
            for(int j=-reach;j<=reach;j++){
                float k=expf(-sq(1.87f*j/reach));norm+=k;
                c+=sources[std::clamp(x+j,0,w-1)]*k;
            }
            halos[x]=c/norm;
            int span=max(3,w/340);norm=0;
            for(int j=-span;j<=span;j++){
                float k=gaussian(1.49f*j/span);
                cabin[x]+=deck[std::clamp(x+j,0,w-1)]*k;norm+=k;
            }
            cabin[x]*=78.f/(cam.F*norm);

        }
        for(V&c:blur.a)c*=.76f+.68f*ss(.071f,.62f,peak(c));
        soften(blur,1);
        // Prefilter unresolved facets before sampling the skyline. In the
        // distance a single pixel covers many metres of different slopes.
        rough=smaller(smaller(blur));
        if(cam.w>2600)rough=smaller(rough);
        soften(rough,1);
    }
    inline V saloon(float x)const{
        float q=clip(x,0.f,blur.w-1.001f);int i=(int)q;
        return mix(cabin[i],cabin[i+1],q-i);
    }
    inline V radiance(float x,float yy,float horizonY,float arc,float f,float glint,float depth)const{
        float q=clip(x,1.f,blur.w-2.f);int i=int(q);
        V sharp=mix(sources[i],sources[i+1],q-i),soft=mix(halos[i],halos[i+1],q-i);
        float k=ss(.07f,.44f,glint);
        // The unresolved facets lose the brightest pinpoints first. Compress
        // high radiance contributions as their projected footprint grows.
        float far=ss(168.f,774.f,depth);
        V e=sharp*(.145f+.584f*k)*(1.f-.51f*far)+soft*(.211f+.708f*k+.17f*far);
        e*=1.f/(1.f+.0081f*far*peak(e));

        float angle=abs(yy-horizonY)/f;
        float fall=.926f/(1+sq(angle*7.18f));
        return e*(fall*(.004f+.07f*q4(sat(.32f+glint*1.78f)))*(2350.f/f));
    }
};

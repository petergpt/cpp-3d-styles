#pragma once
#include "atmosphere.h"
struct Frame{
    int w,h;Pic color;Mask z,coverage;vector<int> hull,channel;vector<V> breakLight;
    Frame(int w,int h):w(w),h(h),color(w,h),z(w,h),coverage(w,h),hull(w,-1),channel(w,-1),breakLight(w){}
};
inline void drawSpots(Frame&out,const Stage&g,const Camera&cam){
    for(auto&lamp:g.spots){
        V p=cam.project(lamp.p);
        if(p.z<.15f)continue;
        float x=p.x-.5f,y=p.y-.5f;
        float r=lamp.size*cam.F/p.z;
        float sigma=sqrtf(.158f+r*r*.51f);
        float power=r*r/(2*sq(sigma));
        float occl=lamp.occl+.012f;
        int xmin=max(0,int(x-sigma*3.3f)),xmax=min(out.w-1,int(x+sigma*3.3f));
        int ymin=max(0,int(y-sigma*3.3f)),ymax=min(out.h-1,int(y+sigma*3.3f));
        if(xmin>xmax||ymin>ymax)continue;
        int ix=std::clamp(int(x+.5f),0,out.w-1),iy=std::clamp(int(y+.5f),0,out.h-1);
        if(out.z(ix,iy)>0&&out.z(ix,iy)<p.z-occl-max(.06f,p.z*.0025f))continue;
        for(int j=ymin;j<=ymax;j++)for(int i=xmin;i<=xmax;i++){
            float q=(sq(i-x)+sq(j-y))/(2*sq(sigma));
            if(q>8)continue;
            float z=out.z(i,j);if(z>0&&z<p.z-occl-max(lamp.size*2,p.z*.0029f))continue;
            out.color(i,j)+=lamp.c*(power*expf(-q));
        }
    }
}
inline Pic smaller(const Pic&p){
    int w=max(2,(p.w+1)/2),h=max(2,(p.h+1)/2);Pic out(w,h);
    for(int y=0;y<h;y++)for(int x=0;x<w;x++)out(x,y)=(p.at(x*2,y*2)+p.at(x*2+1,y*2)+p.at(x*2,y*2+1)+p.at(x*2+1,y*2+1))*.25f;
    return out;
}
inline void soften(Pic& a,int repetitions=1){
    int w=a.w,h=a.h;
    Pic tmp(w,h);
    for(int pass=0;pass<repetitions;++pass){
        for(int y=0;y<h;y++)for(int x=0;x<w;x++)
            tmp(x,y)=a(x,y)*.375f+(a.at(x-1,y)+a.at(x+1,y))*.25f+(a.at(x-2,y)+a.at(x+2,y))*.0625f;
        for(int y=0;y<h;y++)for(int x=0;x<w;x++)
            a(x,y)=tmp(x,y)*.375f+(tmp.at(x,y-1)+tmp.at(x,y+1))*.25f+(tmp.at(x,y-2)+tmp.at(x,y+2))*.0625f;
    }
}
inline void glow(Pic& out,float amount=1){
    Pic light=smaller(out);int n=out.w>=1480?6:5;
    for(V&c:light.a){
        float k=peak(c);float gate=ss(.018f,.39f,k);c*=.026f+.974f*gate;
    }
    for(int i=0;i<n;i++){
        soften(light,i==n-1?2:1);
        float weight=std::array<float,6>{.21f,.174f,.131f,.113f,.09f,.058f}[i]*amount;
        float sx=float(light.w)/out.w,sy=float(light.h)/out.h;
        for(int y=0;y<out.h;y++){
            for(int x=0;x<out.w;x++){
                V c=light.sample((x+.5f)*sx-.5f,(y+.5f)*sy-.5f);
                out(x,y)+=c*V(1.07f,1,.94f)*weight;
            }
        }
        if(i==n-1)break;
        light=smaller(light);
    }
}
// A light field projected through drifting precipitation. Resolve compact
// practicals separately from the wider, downwind scattering in the wet air.
struct RainLight {
    Pic close,fan;
    float kx,ky,fx,fy;
    RainLight(Frame&f,const Camera&cam,float t){
        Pic hot=smaller(f.color);
        for(V&c:hot.a){
            float hi=peak(c);
            c*=ss(.165f,.731f,hi)/(1.f+.123f*hi);
        }
        close=smaller(smaller(hot));
        if(f.w>=2820)close=smaller(close);
        soften(close,1);
        fan=smaller(smaller(close));soften(fan,2);
        kx=float(close.w)/f.w;ky=float(close.h)/f.h;
        fx=float(fan.w)/f.w;fy=float(fan.h)/f.h;
        // Shear the lower-frequency scattered radiance by wind, and attenuate
        // it across a foreground edge. This field also lights individual drops.
        Pic veil(close.w,close.h);
        for(int y=0;y<close.h;y++)for(int x=0;x<close.w;x++){
            float sx=(x+.5f)/kx,sy=(y+.5f)/ky;
            V r=cam.ray(sx,sy);
            float blade=fb(r.x*8.13f-r.y*1.12f+t*.137f,r.y*6.77f+t*.186f,891);
            float filaments=noise(r.x*33.f-r.y*5.21f+.28f*t,r.y*6.31f+t*.26f,413);
            float wet=.29f+.927f*blade+.347f*filaments;
            float drag=.73f+1.93f*blade;
            V broad=fan.sample(sx*fx-.5f+.29f*drag,sy*fy-.5f-drag*.74f);
            V narrow=close.sample(x+.16f*drag,y-drag);
            veil(x,y)=(broad*.257f+narrow*.078f)*(wet*wet);
        }
        for(int y=0;y<f.h;y++)for(int x=0;x<f.w;x++){
            float z=f.z(x,y);
            float path=z<=0?1.f:.27f+.73f*ss(6.f,49.f,z);
            f.color(x,y)+=veil.sample((x+.5f)*kx-.5f,(y+.5f)*ky-.5f)*path;
        }
    }
    inline V at(float x,float y)const{
        V c=close.sample(x*kx-.5f,y*ky-.5f);
        c+=fan.sample(x*fx-.5f,y*fy-.5f)*.76f;
        return c/(1+.267f*peak(c));
    }
};
inline void rain(Frame&frame,const Camera&cam,float secs,float scale=1){
    RainLight light(frame,cam,secs);
    RNG r(0x752944a);
    int w=frame.w,h=frame.h;float k=float(w)/2160;
    for(int j=0;j<10400*scale;j++){
        float z=3.3f+sq(r())*118.f;
        float drop=r(7.3f,11.53f),wind=r(-1.87f,-.93f);
        float L=cam.F/z*drop/51.4f;
        float width=clip(cam.F/z*.00131f,.22f*k,3.17f*k);
        float base=r(.031f,.113f)*min(1.f,.21f+z/47.f);
        float brightness=base*r(.64f,1.22f);
        float f0=r(),f1=r();
        float rate=cam.F/z;
        float gust=.67f*secs+.0851f*z;
        float advect=wind*secs+.52f*(cosf(gust)-cosf(.0851f*z));
        float yo=fr(f0+rate*drop*secs/(h+L*2))*(h+L*2)-L;
        float xo=fr(f1+(rate*(advect-cam.p.x*.28f)-cam.F*cam.f.x)/(w+L))*(w+L)-L*.5f;
        float slope=(wind-.348f*sinf(gust))/drop;
        if(xo< -L||xo>w+L)continue;
        float u0=xo+slope*L*.46f,v0=yo+.46f*L;
        V lamp=light.at(u0,v0);
        float near=ss(21,3.3f,z);
        float cloud=noise((u0-slope*v0)/w*8.6f+.087f*secs,z*.097f,413);
        float fall=(.47f+.89f*cloud)*(.88f+.23f*ss(21.f,97.f,z));
        float scatter=ss(.001f,.123f,peak(lamp));
        V hue=rgb(118,157,171)*(.74f+.35f*cloud)+lamp*(1.73f+1.11f*near);
        brightness*=fall*(.84f+.41f*scatter);
        width*=1+.73f*near;
        int top=max(0,(int)floorf(yo)),bottom=min(h-1,(int)ceilf(yo+L));
        for(int y=top;y<=bottom;y++){
            float u=(y+.5f-yo)/L;
            float alpha=brightness*ss(0,.24f,u)*ss(1,.58f,u);
            float x=xo+slope*(y+.5f-yo);
            for(int i=max(0,(int)floorf(x-width-.5f));i<=min(w-1,int(ceilf(x+width+.5f)));++i){
                float att=sat(width+.55f-abs(i+.5f-x));if(att<=0)continue;
                float depth=frame.z(i,y);if(depth>0&&depth<z)continue;
                V& c=frame.color(i,y);
                float rim=1-.34f*near*sq((i+.5f-x)/(.54f+width));
                c=mix(c,hue+c*.42f,alpha*att*min(1.f,width+.12f)*rim);
            }
        }
    }
}
inline unsigned char film(float x){
    x=max(0.f,x);
    float y=(x*(1.076f*x+.89f))/(x*(1.076f*x+1.13f)+.92f);
    return (unsigned char)min(255.f,255.f*sqrtf(y)+.5f);
}
inline void writeFrame(const Pic&p){
    vector<unsigned char> rgb24(size_t(p.w)*p.h*3);
    for(int y=0;y<p.h;y++)for(int x=0;x<p.w;x++){
        int k=y*p.w+x;V c=p[k];
        for(int j=0;j<3;++j)rgb24[k*3+j]=film(c[j]);
    }
    if(fwrite(rgb24.data(),1,rgb24.size(),stdout)!=rgb24.size())std::exit(1);
}

#pragma once
#include "render.h"
#include "set.h"
using Plane=vector<float>;
using RGB=vector<V>;
struct Layer{
    RGB c;
    Plane a,cut;
    Layer():c(W*H),a(W*H){}
    void over(int k,V premul,float alpha){c[k]=premul+c[k]*(1-alpha);a[k]=alpha+(1-alpha)*a[k];}
};
template<class T,bool softEdge=false>void boxblur(vector<T>&in,int w,int h,int r,float edge=0){
    if(!r&&!softEdge)return;
    float a=1.f/(2*r+1+2*edge);
    vector<T>tmp(w*h);
    // differences rather than two large accumulated integrals
    for(int y=0,k=0;y<h;y++,k+=w){
        T s=in[k]*(r+1.f);
        for(int x=1;x<=r;x++)s+=in[k+x];
        for(int x=0;x<w;x++){
            T b=s;
            if constexpr(softEdge)b+=(in[k+min(w-1,x+r+1)]+in[k+max(0,x-r-1)])*edge;
            tmp[k+x]=b*a;
            s+=in[k+min(w-1,x+r+1)]-in[k+max(0,x-r)];
        }
    }
    for(int j=0;j<w;j+=128){
        T sums[128];
        int last=min(128,w-j);
        for(int x=0;x<last;x++)sums[x]=tmp[j+x]*(r+1.f);
        for(int y=1;y<=r;y++)for(int x=0;x<last;x++)sums[x]+=tmp[y*w+j+x];
        for(int y=0;y<h;y++){
            int k=min(h-1,y+r+1)*w+j,l=max(0,y-r)*w+j;
            for(int x=0;x<last;x++){
                T b=sums[x];
                if constexpr(softEdge)b+=(tmp[k+x]+tmp[max(0,y-r-1)*w+j+x])*edge;
                in[y*w+j+x]=b*a;
                sums[x]+=tmp[k+x]-tmp[l+x];
            }
        }
    }
}
// Continuous support avoids an abrupt focus step as the lens racks between
// the wet pane and the opposite car. RGB and coverage use the same kernel.
template<class T>inline void lensBlur(vector<T>&in,int w,int h,float radius){
    int r=int(radius);
    boxblur<T,true>(in,w,h,r,radius-r);
}
inline RGB halfImage(const RGB&c,int w,int h){
    RGB b(w/2*(h/2));
    for(int y=0;y<h/2;y++)for(int x=0;x<w/2;x++){
        int k=2*y*w+2*x;b[y*(w/2)+x]=(c[k]+c[k+1]+c[k+w]+c[k+w+1])*.25f;
    }
    return b;
}
struct Blur{
    int w,h;
    RGB c;
    Blur(const RGB&in,int W,int H,int levels,int radius){
        w=W;h=H;
        for(int i=0;i<levels&&w>=6&&h>=6;i++){
            c=halfImage(i==0?in:c,w,h);w/=2;h/=2;
        }
        if(c.empty())c=in;radius=min(radius,min(w,h)-1);
        for(int i=0;i<3;i++)boxblur(c,w,h,radius);
    }
    V at(float x,float y)const{return bilerp(c,w,h,(x+.5f)*(float(w)/W)-.5f,(y+.5f)*(float(h)/H)-.5f);}
};
inline float shoulder(float v){
    return sqrtf(sat((v*(2.27f*v+.036f))/(v*(2.27f*v+.57f)+.177f)));
}
inline V curve(V c){
    c=pos(c);
    return {shoulder(c.x),shoulder(c.y),shoulder(c.z)};
}
inline uc to8(float a){return uc(sat(a)*255.f+.5f);}

#pragma once
#include "geometry.h"
struct Frame{
    int w=0,h=0;
    vector<V> col;
    vector<float> z,alpha;
    Frame()=default;
    Frame(int w,int h):w(w),h(h),col(w*h),z(w*h),alpha(w*h){}
};
struct Lens{
    V p,r,u,f;
    float F,cx,cy;
    int w,h;
    Lens(V p,V r,V u,V f,int w,int h,float foc):p(p),r(r),u(u),f(f),F(foc),cx(.5f*w),cy(.5f*h),w(w),h(h){}
    V ray(float x,float y)const{return f+(r*(x-cx)+u*(cy-y))*(1/F);}
    V view(V a)const{a-=p;return {dot(a,r),dot(a,u),dot(a,f)};}
    V proj(V a)const{a=view(a);float k=F/max(a.z,.000001f);return {cx+k*a.x,cy-k*a.y,a.z};}
};
struct Surface{
    int w,h;vector<float> inv;vector<int> id;
    Surface(int w,int h):w(w),h(h),inv(w*h),id(w*h,-1){}
    void raster(const Set&s,const Lens&l,bool mirror=false);
};
inline float noise(float x,float y){
    int i=int(floorf(x)),j=int(floorf(y));
    x=fade(x-i);y=fade(y-j);
    return mix(mix(hsh(i,j),hsh(i+1,j),x),mix(hsh(i,j+1),hsh(i+1,j+1),x),y);
}
inline float fb(float x,float y){
    return .50f*noise(x,y)+.265f*noise(x*2.08f-11,y*2.08f)+.145f*noise(4.37f*x,4.37f*y+7)+.09f*noise(8.9f*x+3,y*8.9f);
}
inline V pos(V v){return {max(0.f,v.x),max(0.f,v.y),max(0.f,v.z)};}
inline V bilerp(const vector<V>&b,int w,int h,float x,float y){
    // At print resolution, subtracting a fractional epsilon can round
    // straight back to the last pixel. Clamp the integer footprint instead.
    x=min(float(w-1),max(x,0.f));y=min(float(h-1),max(y,0.f));
    const int ix=min(w-2,int(x)),iy=min(h-2,int(y)),i=ix+iy*w;
    const float dx=x-ix,dy=y-iy;
    return mix(mix(b[i],b[i+1],dx),mix(b[i+w],b[i+w+1],dx),dy);
}
inline V normAt(const T&t,V p){
    V na=t.nq-t.np,nb=t.nr-t.np;
    if(dot(na,na)+dot(nb,nb)<1e-9f)return t.np;
    V u=t.q-t.p,v=t.r-t.p,a=p-t.p;
    float uu=dot(u,u),uv=dot(u,v),vv=dot(v,v),au=dot(u,a),av=dot(v,a);
    float det=max(1.e-20f,uu*vv-uv*uv);
    float s=(au*vv-av*uv)/det,b=(av*uu-au*uv)/det;
    return unit(t.np+na*s+nb*b);
}

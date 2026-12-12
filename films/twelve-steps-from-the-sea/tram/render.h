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
    Lens(const Pose&c,int w=W,int h=H):p(c.p),r(c.r),u(c.u),f(c.f),F(FOC*w/W),cx(w*.5),cy(h*.5),w(w),h(h){}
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
    x=min(float(w)-1.001f,max(x,0.f));y=min(float(h)-1.001f,max(y,0.f));
    int i=int(x)+int(y)*w;
    return mix(mix(b[i],b[i+1],x-int(x)),mix(b[i+w],b[i+w+1],x-int(x)),y-int(y));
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
Frame render(const Set&s,const Lens&l,int ss=1);
V skies(V d);
void quick(const string&out,const Frame&f);

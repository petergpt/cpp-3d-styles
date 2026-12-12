// Central projection of a surveyed set. Distances are in metres. Survey coordinates
// refer to the half-open 1600 x 900 film gate, with positive Y pointing down.
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <utility>
#include <vector>

namespace park {
using std::clamp, std::max, std::min, std::abs, std::sqrt, std::vector;
constexpr float cx=807.4f, cy=443.2f, lens=1610.0f;
inline float sat(float x){return clamp(x,0.f,1.f);}
inline float sq(float x){return x*x;}
inline float ramp(float a,float b,float x){return sat((x-a)/(b-a));}
inline float curve(float t){t=sat(t);return t*t*(3-2*t);}
inline float smooth(float a,float b,float x){return curve((x-a)/(b-a));}
inline float bell(float t){t=t*t;return 1.f/(1+t*(1+t*.65f));}
struct C{
 float r=0,g=0,b=0;
 constexpr C()=default;
 constexpr C(float r,float g,float b):r(r),g(g),b(b){}
 constexpr C(int rgb):r(rgb>>16),g((rgb>>8)&255),b(rgb&255){}
 C operator+(C q)const{return {r+q.r,g+q.g,b+q.b};}
 C operator+(float x)const{return {r+x,g+x,b+x};}
 C operator-(C q)const{return {r-q.r,g-q.g,b-q.b};}
 C operator*(float x)const{return {r*x,g*x,b*x};}
 C operator*(C x)const{return {r*x.r,g*x.g,b*x.b};}
};
template<class T>inline T mix(T a,T b,float w){return a+(b-a)*w;}
struct P{float x,y;
 P operator+(P a)const{return{x+a.x,y+a.y};}
 P operator-(P a)const{return{x-a.x,y-a.y};}
 P operator*(float k)const{return{x*k,y*k};}
};
struct V{float x,y,z;
 V operator+(V a)const{return{x+a.x,y+a.y,z+a.z};}
 V operator-(V a)const{return{x-a.x,y-a.y,z-a.z};}
 V operator*(float k)const{return{x*k,y*k,z*k};}
};
inline P film(V a){return{cx+lens*a.x/a.z,cy+lens*a.y/a.z};}
inline V survey(P p,float z){return{z*(p.x-cx)/lens,z*(p.y-cy)/lens,z};}
// Plane equations x / X + y / Y + z / Z = 1. Apertures and tangent surfaces
// share a projection. The three gallery levels use distinct floor planes.
struct Plane {
 float x,y,z;
 float inv(P p)const{return max(.001f,x*(p.x-cx)/lens+y*(p.y-cy)/lens+z);}
 V intersect(P p)const{return survey(p,1.f/inv(p));}
};
inline Plane cross(float z){return{0,0,1.f/z};}
inline Plane side(float x){return{1.f/x,0,0};}
inline Plane deck(float y){return{0,1.f/y,0};}
const Plane facade=cross(44.f), north=side(-4.58f),south=side(4.58f);
const Plane garden=cross(70.f),glass=cross(9.0f);
struct Quad{P a,b,c,d;};
inline Quad slab(float l,float t,float r,float b){return{{l,t},{r,t},{r,b},{l,b}};}
inline Quad band(float l,float r,float ya,float yb,float yc,float yd){return{{l,ya},{r,yb},{r,yc},{l,yd}};}
inline Quad pier(float a,float b,float c,float d,float y0,float y1){return{{a,y0},{b,y0},{c,y1},{d,y1}};}
struct Light{
 C a,b,c,d;
 Light(C col):a(col),b(col),c(col),d(col){}
 Light(int col):Light(C(col)){}
 Light(C a,C b,C c,C d):a(a),b(b),c(c),d(d){}
 C eval(float u,float v)const{return mix(mix(a,b,u),mix(d,c,u),v);}
};
inline Light across(C l,C r){return{l,r,r,l};}
inline Light above(C t,C b){return{t,t,b,b};}
inline uint32_t hash(uint32_t x){x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;return x^(x>>16);}
struct Rng{
 uint32_t s;
 uint32_t u(){uint32_t a=s;a^=a<<13;a^=a>>17;a^=a<<5;return s=a;}
 float unit(){return float(u()>>8)*(1.f/16777216.f);}
 float sym(){return unit()*2.f-1.f;}
};
inline float noise(float x,float y) {
 int i=std::floor(x),j=std::floor(y);
 float a=curve(x-i),b=curve(y-j);
 auto n=[](int x,int y){return float(hash(uint32_t(x)*21539u+uint32_t(y)*40009u)>>8)* (2.f/16777216.f)-1.f;};
 return mix(mix(n(i,j),n(i+1,j),a),mix(n(i,j+1),n(i+1,j+1),a),b);
}
struct UV{float x,y,u,v; V point;}; // film, surface coordinates, 3D point
struct Buffer {
 int w,h;float scale,pix;
 vector<C> value;
 Buffer(int W):w(W),h(W*9/16),scale(w/1600.f),pix(1.f/scale),value(w*h){}
 C at(float x,float y)const{
  float a=clamp(x*scale-.5f,0.f,w-1.001f),b=clamp(y*scale-.5f,0.f,h-1.001f);
  int i=int(a),j=int(b);const C* ptr=value.data()+i+w*j;
  return mix(mix(ptr[0],ptr[1],a-i),mix(ptr[w],ptr[w+1],a-i),b-j);
 }
 // Rasterise the front-facing footprint of an architectural plane. We walk
 // each facade scanline by scanline. The coefficients below
 // are the ray-plane intersections used for the procedural shader.
 template<typename Shader> void surface(Plane plane,Quad quad,Shader shader) {
  P corners[4]={quad.a,quad.b,quad.c,quad.d};
  // Form projective surface coordinates from its two diagonal triangles.
  float iz[4];V world[4];
  for(int i=0;i<4;i++){world[i]=plane.intersect(corners[i]);iz[i]=1/world[i].z;corners[i]=film(world[i]);}
  for(int tri=0;tri<2;tri++){
   int i0=tri?2:0,i1=tri?3:1,i2=tri?0:2;
   P a=corners[i0],b=corners[i1],c=corners[i2];
   float det=(b.x-a.x)*(c.y-a.y)-(c.x-a.x)*(b.y-a.y);
   if(abs(det)<1.e-4f)continue;
   float ix=(c.y-a.y)/det,iy=(a.x-c.x)/det,jx=(a.y-b.y)/det,jy=(b.x-a.x)/det;
   // Integrate the exterior edges against a one-pixel footprint. The common
   // diagonal remains a hard ownership boundary, so it contributes exactly once.
   float wa=pix*sqrt(sq(ix+jx)+sq(iy+jy));
   float wc=pix*sqrt(sq(jx)+sq(jy));
   float da=wa*.5f,dc=wc*.5f;
   P ea=a+(a-c)*dc;
   P eb=b+(b-a)*da+(b-c)*dc;
   P ec=c+(c-a)*da;
   int low=max(0,int(std::ceil(min({ea.y,eb.y,ec.y})*scale-.5f)));
   int high=min(h,int(std::ceil(max({ea.y,eb.y,ec.y})*scale-.5f)));
   for(int j=low;j<high;j++){
    float y=(j+.5f)*pix;
    float left=1.e8f,right=-1.e8f;
    auto span=[&](P p,P q){
     if((y>=p.y)==(y>=q.y))return;
     float x=p.x+(q.x-p.x)*((y-p.y)/(q.y-p.y));left=min(left,x);right=max(right,x);
    };span(ea,eb);span(eb,ec);span(ec,ea);
    int l=max(0,int(std::ceil(left*scale-.5f))),r=min(w,int(std::ceil(right*scale-.5f)));
    for(int i=l;i<r;i++){
     float x=(i+.5f)*pix,p=ix*(x-a.x)+iy*(y-a.y),q=jx*(x-a.x)+jy*(y-a.y);
     float coverage=sat(.5f+(1-p-q)/wa)*sat(.5f+q/wc);
     float b0=max(0.f,1-p-q)*iz[i0],b1=max(0.f,p)*iz[i1],b2=max(0.f,q)*iz[i2],z=1.f/(b0+b1+b2);
     float u=(b1+b2)*z,v=b2*z;
     if(tri){u=1-u;v=1-v;}
     C& dst=value[j*w+i];dst=mix(dst,shader(UV{x,y,u,v,survey({x,y},z)},dst),coverage);
    }
   }
  }
 }
 void quad(Plane p,Quad q,Light l,float alpha=1.f){
  surface(p,q,[&](UV a,C under){return mix(under,l.eval(a.u,a.v),alpha);});
 }
 void sheet(Quad q,Light l,float a=1){quad(facade,q,l,a);}
 void rect(float x,float y,float r,float b,Light l,float alpha=1){sheet(slab(x,y,r,b),l,alpha);}
 // Tapered edge, bevel or shadow projected by a pair of endpoints.
 void line(P a,P b,float width,C color,float alpha=1,float endWidth=-1){
  P ab=b-a;float nl=1.f/sqrt(max(.00001f,ab.x*ab.x+ab.y*ab.y));
  P n={-ab.y*nl*.5f,ab.x*nl*.5f}; P e=n*width,f=n*(endWidth<0?width:endWidth);
  sheet({a+e,b+f,b-f,a-e},color,alpha);
 }
 // Attenuation near a seam, hinge or other obstruction. Width is a film
 // measurement of the contact penumbra at each end of the receiving plane.
 void occlusion(P a,P b,float radius,float intensity,float end=-1) {
  P v=b-a;float dist=std::sqrt(v.x*v.x+v.y*v.y);P n={-v.y/dist,v.x/dist};
  if(end<0)end=radius;
  P p=n*(radius*2.3f),q=n*(end*2.3f);
  surface(facade,{a-p,b-q,b+q,a+p},[=](UV s,C c) {
   float r=(s.v-.5f)*4.6f;
   float w=bell(r)*smooth(0.f,.044f,s.u)*smooth(1.f,.956f,s.u);
   return c+(intensity*w);
  });
 }
 // Soft elliptical splat for an oriented branch tip or a leaf in the sun.
 void leaf(P pos,float rx,float ry,float shear,C col,float alpha){
  float u=pos.x*scale-.5f,v=pos.y*scale-.5f;
  rx*=scale;ry*=scale;
  int l=max(0,int(v-ry)),r=min(h-1,int(v+ry));
  float k=1.f/max(ry,.2f),m=1.f/max(rx,.2f);
  for(int y=l;y<=r;y++){
   float x0=u+(y-v)*shear,dy=sq((y-v)*k);
   int a=max(0,int(x0-rx)),b=min(w-1,int(x0+rx));
   for(int x=a;x<=b;x++){
    float val=dy+sq((x-x0)*m);
    C& dst=value[w*y+x];dst=mix(dst,col,sat((1.f-val)*3.4f)*alpha);
   }
  }
 }
 // Three separable box integrations approximate the measured defocus disc.
 void blur(float radius){
  vector<C> tmp(value.size());
  float q=radius*scale;
  float k=(sqrt(1+4*q*q)-1)*.5f;
  int n=int(k);float edge=((q*q-n*(n+1))*(2*n+1))/(6*sq(float(n+1))-2*q*q);
  float f=1.f/(2*n+1+2*edge);
  auto pass=[&](C* src,C* dst,int len,int step){
   C s=src[0]*float(n+1);
   for(int d=1;d<=n;d++)s=s+src[d*step];
   for(int i=0;i<len;i++){
    C a=src[max(0,i-n-1)*step],b=src[min(len-1,i+n+1)*step];
    dst[i*step]=(s+(a+b)*edge)*f;
    s=s+b-src[max(0,i-n)*step];
   }
  };
  for(int r=0;r<3;r++){
   for(int i=0;i<h;i++)pass(value.data()+w*i,tmp.data()+w*i,w,1);
   for(int i=0;i<w;i++)pass(tmp.data()+i,value.data()+i,h,w);
  }
 }
};
}

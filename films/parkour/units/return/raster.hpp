#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <vector>
using std::max;
using std::min;
using std::abs;
constexpr float PI=3.141592653589793f;
struct V {
 float x=0,y=0,z=0;
 constexpr V()=default;
 constexpr V(float x,float y,float z):x(x),y(y),z(z){}
 constexpr V(float g):x(g),y(g),z(g){}
 constexpr V operator+(V p)const{return {x+p.x,y+p.y,z+p.z};}
 constexpr V operator-(V p)const{return {x-p.x,y-p.y,z-p.z};}
 constexpr V operator*(V p)const{return {x*p.x,y*p.y,z*p.z};}
 constexpr V operator*(float s)const{return {x*s,y*s,z*s};}
 constexpr V operator/(float s)const{return {x/s,y/s,z/s};}
 V&operator+=(V p){return *this=*this+p;}
};
using C=V;
inline constexpr float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-b.y*a.z,a.z*b.x-b.z*a.x,a.x*b.y-b.x*a.y};}
inline V norm(V a){return a/std::sqrt(dot(a,a)+1e-20f);}
inline float sat(float a){return min(1.f,max(0.f,a));}
inline float sq(float a){return a*a;}
template<typename T>inline T mix(T a,T b,float u){return a+(b-a)*u;}
inline float gate(float a,float b,float x){float s=sat((x-a)/(b-a));return s*s*(3-2*s);}
inline float bump(float a){return 1.f/(1.f+sq(a));}
inline float bell(float x,float m,float r){return bump((x-m)/r);}
inline float med(float x,float a,float b){return max(a,min(x,b));}
inline float frac(float v){return v-floorf(v);}
inline unsigned hash32(unsigned x){x^=x>>16;x*=0x7feb352d;x^=x>>15;x*=0x846ca68b;x^=x>>16;return x;}
inline float rnd(unsigned x){return float(hash32(x)>>8)*(1.f/16777216);}
inline float noise(float x,float y){
 int i=(int)floorf(x),j=(int)floorf(y);x-=i;y-=j;x*=x*(3-2*x);y*=y*(3-2*y);
 unsigned a=unsigned(i)*123431971u+unsigned(j)*532951u;
 return mix(mix(rnd(a),rnd(a+123431971u),x),mix(rnd(a+532951u),rnd(a+123431971u+532951u),x),y);
}
#include "camera.hpp"
struct Camera {
 V o,r,up,f;
 float scale;
 Camera(float tt,int w){
  float t=med(tt-335,0,129);int i=min(128,(int)t);t-=i;
  auto P=[&](int n){return mix(TRACK[i][n],TRACK[i+1][n],t);};
  float a=P(3),b=P(4),c=P(5);o={P(0),P(1),P(2)};
  V r0={cosf(a),0,-sinf(a)},u0={-sinf(a)*sinf(b),cosf(b),-cosf(a)*sinf(b)};
  f={sinf(a)*cosf(b),sinf(b),cosf(a)*cosf(b)};r=r0*cosf(c)+u0*sinf(c);up=u0*cosf(c)-r0*sinf(c);
  scale=w/1600.f;
 }
 V tc(V p)const{V d=p-o;return {dot(d,r),-dot(d,up),dot(d,f)};}
 V proj(V q)const{
  float z=1.f/max(q.z,.018f);float x=q.x*z,y=q.y*z;
  float s=scale*G[0]*(1+G[1]*min(1.3f,x*x+y*y));
  return V{G[2]*scale+x*s-.5f,G[3]*scale+y*s-.5f,z};
 }
 V pixel(V wp)const{return proj(tc(wp));}
 V ray(float X,float Y)const{
  float x=((X+.5f)/scale-G[2])/G[0], y=((Y+.5f)/scale-G[3])/G[0];
  float v=(x*x+y*y)*G[1],d=1/(1+v);d=1/(1+v*d*d);
  return f+(r*x-up*y)*d;
 }
};
struct Vertex {V p; C c;};
struct Pix { C c; float z,cover;};
struct Draw {
 int w,h; float t,s; Camera cam,prev,next;
 std::vector<Pix> pix;
 float occ=0; bool overlay=false;
 Draw(int W,int H,int f):w(W),h(H),t(f),s(w/1600.f),cam(f,w),prev(f-.5f,w),next(f+.5f,w),pix(W*H,Pix{{169,169,158},0,0}){}
 void rast(V a,V b,V d,C u,C v,C k){
  int y0=max(0,(int)ceilf(min({a.y,b.y,d.y}))),y1=min(h-1,(int)floorf(max({a.y,b.y,d.y})));
  if(y1<y0||max({a.x,b.x,d.x})<0||min({a.x,b.x,d.x})>w-1)return;
  float x1=b.x-a.x,yb=b.y-a.y,x2=d.x-a.x,yd=d.y-a.y;
  float det=x1*yd-x2*yb;if(fabsf(det)<1.e-6f)return;
  float ux=yd/det,uy=-x2/det,vx=-yb/det,vy=x1/det;
  u=u*a.z;v=v*b.z-u;k=k*d.z-u;
  float zb=b.z-a.z,zd=d.z-a.z;
  for(int y=y0;y<=y1;y++){
   float L=w,R=-1;
   auto isect=[&](V p,V q){if((y>=p.y&&y<=q.y)||(y>=q.y&&y<=p.y)){
    if(fabsf(q.y-p.y)<1.e-8f){L=min(L,min(p.x,q.x));R=max(R,max(p.x,q.x));}
    else{float x=p.x+(y-p.y)*(q.x-p.x)/(q.y-p.y);L=min(L,x);R=max(R,x);}
   }};
   isect(a,b);isect(b,d);isect(d,a);
   int l=max(0,(int)ceilf(L-.004f)),r=min(w-1,(int)floorf(R+.004f));
   Pix* ptr=&pix[(size_t)y*w];
   for(int x=l;x<=r;x++){
    float m=(x-a.x)*ux+(y-a.y)*uy,n=(x-a.x)*vx+(y-a.y)*vy, z=a.z+zb*m+zd*n;
    if(overlay||z>ptr[x].z){ptr[x]={ (u+v*m+k*n)/z,z,occ};}
   }
  }
 }
 void tri(Vertex a,Vertex b,Vertex c) {
  a.p=cam.tc(a.p);b.p=cam.tc(b.p);c.p=cam.tc(c.p);
  if(max({a.p.z,b.p.z,c.p.z})<.035f)return;
  if(min({a.p.z,b.p.z,c.p.z})>=.035f){rast(cam.proj(a.p),cam.proj(b.p),cam.proj(c.p),a.c,b.c,c.c);return;}
  Vertex poly[]={a,b,c,a},z[5];int n=0;
  for(int i=0;i<3;i++){auto p=poly[i],q=poly[i+1];if(p.p.z>=.035f)z[n++]=p;
    if((p.p.z>=.035f)!=(q.p.z>=.035f)){
     float f=(.035f-p.p.z)/(q.p.z-p.p.z);z[n++]={mix(p.p,q.p,f),mix(p.c,q.c,f)};
    }}
  for(int i=1;i+1<n;i++)rast(cam.proj(z[0].p),cam.proj(z[i].p),cam.proj(z[i+1].p),z[0].c,z[i].c,z[i+1].c);
 }
 void face(Vertex a,Vertex b,Vertex c,Vertex d){tri(a,b,c);tri(a,c,d);}
 void quad(V a,V b,V c,V d,C color){face({a,color},{b,color},{c,color},{d,color});}
 template <class F>void grid(int m,int n,F fn){
  Vertex row[2][260];
  for(int j=0;j<=n;j++){
   auto r=row[j&1],p=row[1-(j&1)];
   for(int i=0;i<=m;i++){
    r[i]=fn(float(i)/m,float(j)/n);
    if(i&&j)face(p[i-1],p[i],r[i],r[i-1]);
   }
  }
 }
 template <class F>void rect(V o,V dx,V dy,int m,int n,F fn){
  grid(m,n,[&](float a,float b){V p=o+dx*a+dy*b;return Vertex{p,fn(p,a,b)};});
 }
 void patch(V o,V dx,V dy,C c){quad(o,o+dx,o+dx+dy,o+dy,c);}
 // Antialias subpixel joinery before lens diffusion. Splitting at short
 // intervals also lets long joints follow the slight barrel distortion.
 void stroke(V a,V b,V n,C c){
  V d=b-a;
  if(dot(d,d)>.52f){V m=(a+b)*.5f;stroke(a,m,n,c);stroke(m,b,n,c);return;}
  V u=cam.tc(a),v=cam.tc(b);
  if(min(u.z,v.z)<.075f){quad(a-n,a+n,b+n,b-n,c);return;}
  V A=cam.proj(u),B=cam.proj(v),P=cam.pixel(a+n)-A,Q=cam.pixel(b+n)-B;
  V V0=B-A;float l=hypotf(V0.x,V0.y);
  if(l<.0001f)return;
  float e0=abs(V0.x*P.y-V0.y*P.x)/l,e1=abs(V0.x*Q.y-V0.y*Q.x)/l;
  if(max(e0,e1)>2.7f){quad(a-n,a+n,b+n,b-n,c);return;}
  bool vert=abs(V0.y)>abs(V0.x);
  float lo=vert?A.y:A.x,hi=vert?B.y:B.x;
  float k=l/abs(hi-lo);
  int amin=max(0,int(ceilf(min(lo,hi)-.03f))),amax=min((vert?h:w)-1,int(floorf(max(lo,hi)+.03f)));
  for(int i=amin;i<=amax;i++){
   float f=sat((i-lo)/(hi-lo)),z=mix(A.z,B.z,f),width=mix(e0,e1,f)*k;
   float centre=vert?mix(A.x,B.x,f):mix(A.y,B.y,f);
   if(centre+width<-.6f||centre-width>(vert?w:h)-.4f)continue;
   int j0=max(0,int(ceilf(centre-width-.5f))),j1=min((vert?w:h)-1,int(floorf(centre+width+.5f)));
   for(int j=j0;j<=j1;j++){
    Pix&q=pix[vert?i*w+j:j*w+i];
    if(!overlay&&q.z>z*1.0025f)continue;
    float alpha=sat(min(j+.5f,centre+width)-max(j-.5f,centre-width));
    q.c=mix(q.c,c,alpha);
    q.cover=mix(q.cover,occ,alpha);
    if(alpha>.45f)q.z=z;
   }
  }
 }
 void xz(float y,float x,float z,float x2,float z2,C c){patch({x,y,z},{x2-x,0,0},{0,0,z2-z},c);}
 void xy(float z,float x,float y,float x2,float y2,C c){patch({x,y,z},{x2-x,0,0},{0,y2-y,0},c);}
 void zy(float x,float z,float y,float z2,float y2,C c){patch({x,y,z},{0,0,z2-z},{0,y2-y,0},c);}
};

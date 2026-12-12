// Deterministic CPU renderer for the articulated three-dimensional performer.
// World units are 1/1600 of the horizontal image at the subject plane.
// +Y is down, +Z goes away from the lens. Motions use a local weak-perspective camera.
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <string>
#include <cassert>
#include <iostream>

#include <limits>
namespace pk {
using std::min; using std::max; using std::abs; using std::vector;
constexpr float pi=3.14159265359f, tau=2*pi;
inline float sat(float f){return std::clamp(f,0.f,1.f);}
inline float ss(float a,float b,float f){float x=sat((f-a)/(b-a));return x*x*(3.f-2.f*x);}
inline float sq(float f){return f*f;}
inline float bell(float x){return std::exp(-x*x);}
inline float pos(float x){return max(x,0.f);}
inline float sign(float x){return x>=0?1:-1;}
inline float spow(float a,float n){return sign(a)*std::pow(abs(a),n);}
inline float ease(float f){return f*f*(3-2*f);}
template<class A> inline A mix(const A&a,const A&b,float t){return a+(b-a)*t;}
inline uint32_t hash(uint32_t x){x^=x>>16;x*=0x7feb352dU;x^=x>>15;x*=0x846ca68bU;return x^(x>>16);}
inline float rand1(unsigned i){return (hash(i)>>8)*(1.f/16777216.f);}
inline float noise(float x){int k=int(floor(x));return mix(rand1(k),rand1(k+1),ease(x-k));}
inline float fb(float x,float y){int i=floorf(x),j=floorf(y);float u=ease(x-i),v=ease(y-j);unsigned k=i+j*19997u;
return mix(mix(rand1(k),rand1(k+1),u),mix(rand1(k+19997),rand1(k+19998),u),v);}
struct V {
 float x=0,y=0,z=0;
 constexpr V()=default;constexpr V(float a,float b,float c=0):x(a),y(b),z(c){}
 V operator+(const V&v)const{return {x+v.x,y+v.y,z+v.z};}
 V operator-(const V&v)const{return {x-v.x,y-v.y,z-v.z};}
 V operator-()const{return {-x,-y,-z};}
 V operator*(float a)const{return {x*a,y*a,z*a};}
 V operator*(const V&v)const{return {x*v.x,y*v.y,z*v.z};}
 V operator/(float a)const{return (*this)*(1.f/a);}
 V&operator+=(const V&v){return *this=*this+v;}
 V&operator-=(const V&v){return *this=*this-v;}
 V&operator*=(float a){return *this=*this*a;}
 V xy()const{return {x,y,0};}
 float len2()const{return x*x+y*y+z*z;}
 float len()const{return sqrtf(len2());}
};
constexpr V X(1,0,0),Y(0,1,0),Z(0,0,1),F(0,0,-1),grey(1,1,1);
inline V operator*(float a,V b){return b*a;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V unit(V a,V fallback=X){float l=a.len2();return l>1e-10f?a*(1/sqrtf(l)):fallback;}
inline V ortho(V a,V b){return unit(a-b*dot(a,b),unit(cross(Y,b)));}
inline V rotate(V a,V b,float t){return a*cosf(t)+cross(b,a)*sinf(t)+b*(dot(a,b)*(1-cosf(t)));}
inline float dist(V a,V b){return (b-a).len();}
inline V perp(V a){return unit(V(-a.y,a.x));}
inline V softunit(V a){return a/sqrtf(.002f+a.len2());}
inline V clamp3(V a,float lo=0,float hi=255){return {std::clamp(a.x,lo,hi),std::clamp(a.y,lo,hi),std::clamp(a.z,lo,hi)};}
template<class A> inline A cat(const A& a,const A& b,const A& c,const A& d,float t){return b+((c-a)+((a*2-b*5+c*4-d)+((b-c)*3+d-a)*t)*t)*(.5f*t);}
template<class A,int N> inline A curve(const std::array<A,N>&p,float t){float v=sat(t)*(N-1);int i=min(N-2,int(v));return cat(p[max(0,i-1)],p[i],p[i+1],p[min(N-1,i+2)],v-i);}
inline float ramp(float f,std::initializer_list<std::pair<float,float>> a){
 auto p=a.begin(); if(f<=p->first)return p->second; for(auto j=p+1;j<a.end();++j,++p) if(f<=j->first)return mix(p->second,j->second,(f-p->first)/(j->first-p->first));return p->second;}
inline float val(float t,std::initializer_list<float> a){int n=a.size();float f=sat(t)*(n-1);int i=min(n-2,int(f));auto p=a.begin();
 return cat(p[max(0,i-1)],p[i],p[i+1],p[min(n-1,i+2)],f-i);}
template<typename T>inline T bez(T a,T b,T c,float t){return mix(mix(a,b,t),mix(b,c,t),t);}
template<typename T>inline T cubic(T a,T b,T c,T d,float t){return mix(bez(a,b,c,t),bez(b,c,d,t),t);}
struct Basis{
 V o,u,v,w;
 V at(float a,float b,float c)const{return o+u*a+v*b+w*c;}
 V at(V p)const{return at(p.x,p.y,p.z);}
};
struct Vertex {V p,c;};
struct Pixel {float z=1.e8f; V c{};};
struct Raster{
#ifdef PK_MODEL_PASS
 // The material study consumes this same surface before lens projection.
 using SurfaceSink=void(*)(const Vertex*,int,int,int);
 inline static SurfaceSink sink=nullptr;
#endif
 int w,h,x0,y0,x1,y1;
 float scale;
 vector<Pixel> buf;
 unsigned char *ids=nullptr; unsigned char object=0;
 V centre{},planeN{};float turn=0,planeD=0,focalLength=0;
 Raster(int W,int H):w(W),h(H),x0(W),y0(H),x1(-1),y1(-1),scale(W/1600.f),buf(size_t(W)*H){}
 V project(V p)const{
  if(turn!=0){p=centre+rotate(p-centre,Y,turn);}
  if(focalLength>0){
   float z=focalLength+p.z;
   V q={(p.x-800)*z/focalLength,(p.y-450)*z/focalLength,z};
   q-=planeN*(2*(dot(q,planeN)-planeD));
   p={800+focalLength*q.x/q.z,450+focalLength*q.y/q.z,q.z-focalLength};
  }
  return p*scale-V{.5f,.5f,0};
 }
 void draw(Vertex a,Vertex b,Vertex c){
  if(a.p.y>b.p.y)std::swap(a,b);if(b.p.y>c.p.y)std::swap(b,c);if(a.p.y>b.p.y)std::swap(a,b);
  float dy=c.p.y-a.p.y;if(dy<1e-5f||a.p.y>h||c.p.y<0)return;
  int l=max(0,int(ceilf(a.p.y))),m=min(h,max(l,int(ceilf(b.p.y)))),r=min(h,int(ceilf(c.p.y)));
  if(l>=r)return;
  float d=1.f/dy; V dp=(c.p-a.p)*d,dc=(c.c-a.c)*d;
  auto run=[&](int sy,int ey,const Vertex& a2,const Vertex& b2){
   if(ey<=sy)return;
   float f=1.f/(b2.p.y-a2.p.y);V dp2=(b2.p-a2.p)*f,dc2=(b2.c-a2.c)*f;
   for(int j=sy;j<ey;++j){
    float yy=j-a.p.y,y2=j-a2.p.y;
    float xa=a.p.x+dp.x*yy,xb=a2.p.x+dp2.x*y2;
    if((xa<0&&xb<0)||(xa>=w&&xb>=w))continue;
    float za=a.p.z+dp.z*yy,zb=a2.p.z+dp2.z*y2;
    V ca=a.c+dc*yy,cb=a2.c+dc2*y2;
    if(xa>xb){std::swap(xa,xb);std::swap(za,zb);std::swap(ca,cb);}
    int left=max(0,int(ceilf(xa))),right=min(w,int(ceilf(xb)));
    if(right<=left)continue;
    x0=min(x0,left);y0=min(y0,j);x1=max(x1,right-1);y1=max(y1,j);
    float k=1.f/(xb-xa),dz=(zb-za)*k,z=za+dz*(left-xa);V dv=(cb-ca)*k,cc=ca+dv*(left-xa);
    Pixel*row=buf.data()+size_t(j)*w;
    for(int i=left;i<right;i++,z+=dz,cc+=dv)if(z<row[i].z){row[i]={z,cc};if(ids)ids[j*w+i]=object;}
   }
  };run(l,m,a,b);run(m,r,b,c);
 }
 V lab(V c,V n){return c*(.82f-.17f*n.y-.066f*n.z);}
 template<class P,class S> void sheet(int n,int m,P fn,S shader,bool cyl=false){
  int jn=n+1;vector<Vertex> a((n+1)*(m+1));
  for(int j=0;j<=m;j++)for(int i=0;i<=n;i++)a[j*jn+i].p=fn(float(i)/n,float(j)/m);
  for(int j=0;j<=m;j++)for(int i=0;i<=n;i++){
   int k=j*jn+i;
   V du=a[i==n?(cyl?k+1-n:k):k+1].p-a[i==0?(cyl?k+n-1:k):k-1].p;
   V dv=a[j==m?k:k+jn].p-a[j==0?k:k-jn].p;
   V norm=unit(cross(du,dv),F);
#ifdef PK_MODEL_PASS
   if(sink){a[k].c=norm;continue;}
#endif
   if(norm.z>0)norm=-norm;
   a[k].c=shader(float(i)/n,float(j)/m,a[k].p,norm);
  }
#ifdef PK_MODEL_PASS
  if(sink){sink(a.data(),n,m,object);return;}
#endif
  for(auto& v:a)v.p=project(v.p);
  for(int j=0;j<m;j++)for(int i=0;i<n;i++){int k=j*jn+i;
   draw(a[k],a[k+1],a[k+jn]);draw(a[k+1],a[k+jn+1],a[k+jn]);
  }
 }
 void ell(V o,V ax,V ay,V az,V color,float strength=.22f,int steps=32){
  sheet(steps,steps/2,[&](float u,float v){float t=(v-.5f)*pi,q=u*tau;return o+ay*sinf(t)+(ax*cosf(q)+az*sinf(q))*cosf(t);},
    [=](float,float,V,V n){return color*(1+strength*(dot(n,V{.6f,-.55f,-.48f})-.48f));},true);
 }
 void ball(V o,V radii,V color,float power=.23f,int d=28){ell(o,X*radii.x,Y*radii.y,Z*radii.z,color,power,d);}
 template<class P>void strand(int n,P fn,float rad,V col,float strength=.24f,int ring=8){
  sheet(ring,n,[&](float u,float t){V a=fn(t);V d=unit(fn(min(1.f,t+.001f))-fn(max(0.f,t-.001f)));V right=perp(d),front=cross(d,right);
   return a+rad*(right*cosf(u*tau)+front*sinf(u*tau));},[&](float,float,V,V m){return col*(1+strength*(dot(m,V{.5f,-.7f,-.4f})-.42f));},true);
 }
 void line(V a,V b,float rad,V col,float strength=.25f){strand(2,[&](float t){return mix(a,b,t);},rad,col,strength);}
 // Screen-space ambient and directional contact darkening on the actual depth surface.
 void rgba(std::vector<unsigned char>&out,float localScale=1,float strength=1,float fuzz=.8f){
  out.assign(size_t(w)*h*4,0);
  constexpr int S=20;
  int offset[S]; float size[S],delta[S];
  for(int j=0;j<S;j++){
   float a=j*2.399963f;float rad=max(1.5f,(1.1f+40*sq((j+.5f)/S))*scale*localScale);
   int x=lroundf(rad*cosf(a)),y=lroundf(rad*sinf(a));size[j]=rad;offset[j]=y*w+x;delta[j]=.035f*(1-.32f*sinf(a));
  }
  for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
   int i=y*w+x; auto& p=buf[i]; if(p.z>1e6f)continue;float occ=0;
   if(strength!=0)for(int j=0;j<S;j++){
    if(x<size[j]+1||y<size[j]+1||x+size[j]+1>=w||y+size[j]+1>=h)continue;
    float dz=p.z-buf[i+offset[j]].z;
    if(dz>0){float d=dz/size[j];occ+=delta[j]*ss(.28f,1.8f,d)*(1.f-ss(1.7f,11.f,d));}
   }
   float noise=(rand1(hash(x)+y*239u)-.5f)*fuzz;
   V c=clamp3(p.c*(1.f-strength*min(occ,.52f))+grey*(noise+.5f));
   out[4*i]=(unsigned char)c.x;out[4*i+1]=(unsigned char)c.y;out[4*i+2]=(unsigned char)c.z;out[4*i+3]=255;
  }
 }
};
} // namespace pk

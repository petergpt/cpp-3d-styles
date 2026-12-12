// The unit is one transverse alabaster panel. Y increases down the stairwell;
// Z increases from the camera towards the return wall. O is the ledge corner.
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <vector>
using std::min;
using std::max;
using std::abs;
inline float sq(float x){return x*x;}
inline float sat(float x){return std::clamp(x,0.f,1.f);}
inline float mix(float x,float y,float t){return x+(y-x)*t;}
inline float soft(float x){x=sat(x);return x*x*(3-2*x);}
inline float smooth(float a,float b,float x){return soft((x-a)/(b-a));}
inline float edge(float x,float feather){return soft(.5f+x/(2*feather));}
inline float line(float x,float width,float pad){return edge(width-abs(x),pad);}
inline float box(float x,float a,float b,float pad){return edge(min(x-a,b-x),pad);}
inline float fall(float u){return 1.f/(1.f+u*u);}
inline float bump(float u,float v){return 1.f/(1.f+u*u+v*v);}
inline float repeat(float u,float w){return u-std::floor(u/w+.5f)*w;}
inline float fract(float u){return u-std::floor(u);}
struct V {
 float x=0,y=0,z=0;
 constexpr V()=default; constexpr V(float x,float y,float z):x(x),y(y),z(z){}
 constexpr V(float c):x(c),y(c),z(c){}
 constexpr V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
 constexpr V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
 constexpr V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
 constexpr V operator*(float b)const{return {x*b,y*b,z*b};}
 constexpr V operator/(float b)const{return {x/b,y/b,z/b};}
 V& operator+=(V b){return *this=(*this+b);}
 V& operator-=(V b){return *this=(*this-b);}
 V& operator*=(float b){return *this=(*this*b);}
};
inline V operator*(float a,V b){return b*a;}
inline V mix(V a,V b,float t){return a+(b-a)*t;}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline float hash(int x,int y){
 uint32_t s=uint32_t(x)*0x1f1f1f1fu+uint32_t(y)*0xb5297a4du;
 s^=s>>16;s*=0x7feb352du;s^=s>>15;s*=0x846ca68bu;s^=s>>16;
 return float(s>>8)*(1.f/16777216.f);
}
inline float noise(float x,float y){
 int i=std::floor(x),j=std::floor(y);float a=soft(x-i),b=soft(y-j);
 return mix(mix(hash(i,j),hash(i+1,j),a),mix(hash(i,j+1),hash(i+1,j+1),a),b);
}
constexpr float focal=903.063f, radial=-.016f, glass=-.316f, nearJoint=-3.522f, farJoint=-1.754f, reveal=-.610f;
struct Lens {float u,v,yaw,pitch,roll,s;};
struct Soffit {float x,y,right,leftSlope,rightSlope,wing,jointSlope,jointGap,tilt;};
#include "camera.inc"
#include "soffit.inc"
struct Camera {
 V ex,ey,ez,eye;
 Camera(int f){
  auto l=path[std::clamp(f-257,0,77)];
  float a=l.yaw,b=l.pitch,d=l.roll;
  float sa=sin(a),sb=sin(b),sd=sin(d),ca=cos(a),cb=cos(b),cd=cos(d);
  ex={cd*ca-sd*sb*sa,-sd*cb,cd*sa+sd*sb*ca};
  ey={sd*ca+cd*sb*sa,cd*cb,sd*sa-cd*sb*ca};
  ez={-cb*sa,sb,cb*ca};
  eye=(ex*l.u+ey*l.v+ez*focal)*(-l.s);
 }
 V direction(float x,float y)const{
  x-=800;y-=450;
  float e=radial*(x*x+y*y)*.000001f;
  float w=(1-e+3.f*e*e)/focal;
  return ez+(ex*x+ey*y)*w;
 }
 V screen(V world)const {
  V d=world-eye;float z=dot(d,ez),u=focal*dot(d,ex)/z,v=focal*dot(d,ey)/z;
  float w=max(.95f,1.f+radial*(u*u+v*v)*.000001f);
  return {800+u*w,450+v*w,z};
 }
};
struct Ray {
 V o,d;
 V at(float t)const{return o+d*t;}
 V X(float x)const{return at((x-o.x)/d.x);}
 V Y(float y)const{return at((y-o.y)/d.y);}
 V Z(float z)const{return at((z-o.z)/d.z);}
};
struct View {
 int f;Camera lens;Soffit slab;float footprint;
 V through,across,up;
 float pitch=0,pegElevation=0,pegWeight=1;
 View(int n,int w):f(n),lens(n),slab(ceiling[std::clamp(n-257,0,77)]),footprint(1600.f/w){
  int t=std::clamp(f-257,0,77);pitch=path[t].pitch;
  // Residual of the exterior camera through the glazing. Each setting is a
  // principal ray and a pair of tangents fitted to the far window reveals.
  // Keep the near silicone seals, floor and pane in the room camera.
  struct Reading {int n;float x,y,xx,xy,yx,yy;};
  constexpr Reading tests[]={
   {257,3,4,6,-1,2.7f,-2.8f},{266,3.2f,4.2f,7,0,3.4f,-1.8f},
   {272,3.5f,3.8f,6,0,2.9f,-1},{279,4.3f,4.1f,8,0,3.2f,0},
   {285,4.4f,5,8,-1,3.8f,1.1f},{292,4.2f,4.9f,8,-4,3.3f,2},
   {297,3.3f,5.5f,9,-5,2,2},{301,0,9.7f,10,-5,.5f,1.5f},
   {305,-4.5f,13,12.4f,-3,-3.5f,1},{308,-9,17,14,1,-6,-2},
   {311,-14,24,15,4,-9,-6},{313,-18,28,13,6,-11,-8},
   {315,-19,29,13,7,-11,-5},{317,-18,22,12,6,-9,-1},
   {320,-16,8,10,4,-7,0},{323,-17,-11,9,0,-6,1},{334,-20,-25,8,0,-6,1}
  };
  int i=0;while(tests[i+1].n<f)i++;
  Reading a=tests[i],b=tests[i+1];float u=float(f-a.n)/(b.n-a.n);
  auto ray=[&](float x,float y,float dx,float dy){
   return (lens.ex*mix(x,dx,u)+lens.ey*mix(y,dy,u))/focal;
  };
  through=ray(a.x,a.y,b.x,b.y);
  across=ray(a.xx,a.xy,b.xx,b.xy)*(1.f/400);
  up=ray(a.yx,a.yy,b.yx,b.yy)*(1.f/400);
  // The shallow second image of the gallery moves with incidence.
  pegElevation=-.014f+.444f*pitch+1.047f*pitch*pitch;
  pegWeight=(1.f-.66f*smooth(.12f,.34f,pitch))*(1.f-smooth(.46f,.55f,pitch));
 }
 Ray transmitted(Ray r)const {
  float u=focal*dot(r.d,lens.ex)+450,v=focal*dot(r.d,lens.ey)+100;
  return {r.o,r.d-through-across*u-up*v};
 }
};

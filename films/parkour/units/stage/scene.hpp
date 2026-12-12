#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <vector>
#include "lens.hpp"
#include "type.hpp"
using std::min; using std::max;
struct RGB {
 float r,g,b;
 constexpr RGB():r(0),g(0),b(0){}
 constexpr RGB(float a,float b,float c):r(a),g(b),b(c){}
 RGB operator+(RGB o)const{return {r+o.r,g+o.g,b+o.b};}
 RGB operator-(RGB o)const{return {r-o.r,g-o.g,b-o.b};}
 RGB operator+(float x)const{return {r+x,g+x,b+x};}
 RGB operator-(float x)const{return *this+(-x);}
 RGB operator*(float x)const{return {r*x,g*x,b*x};}
 RGB &operator+=(RGB x){return *this=*this+x;}
};
struct V {float x,y;};
static inline float sat(float x){return min(max(x,0.f),1.f);}
static inline float smooth(float x){x=sat(x);return x*x*(3-2*x);}
static inline float ramp(float a,float b,float x){return smooth((x-a)/(b-a));}
static inline float sq(float x){return x*x;}
static inline float soft(float x,float r){return 1-smooth(std::abs(x)/r);}
static inline float stripe(float x,float radius,float blur=.8f){return sat((radius-std::abs(x))/blur+.5f);}
template<typename T> inline T mix(T a,T b,float f){return a+(b-a)*f;}
static inline float noise(int x,int y){
 unsigned h=unsigned(x)*0xb5297a4du+unsigned(y)*0x68e31da4u;
 h^=h>>16;h*=0x7feb352du;h^=h>>15;h*=0x846ca68bu;h^=h>>16;
 return (h>>8)*(1.0f/16777216.f);
}
static inline float haze(float x,float y) {
 int i=int(floorf(x)),j=int(floorf(y));float u=smooth(x-i),v=smooth(y-j);
 return mix(mix(noise(i,j),noise(i+1,j),u),mix(noise(i,j+1),noise(i+1,j+1),u),v);
}
static inline V cross(Line vertical,Line horizontal){
 float x=(vertical.a+vertical.b*horizontal.a)/(1-vertical.b*horizontal.b);
 return {x,horizontal(x)};
}
// Perspective maps on real planes. The four camera rays through the surveyed
// corners give the local 3x3 plane projection, up to an arbitrary depth scale.
// A reflection uses the virtual plane on the other side of the glass.
struct Map {
 float a,b,c,d,e,f,g,h,i;
 V operator()(float x,float y) const {
  float z=1/(g*x+h*y+i);
  return {(a*x+b*y+c)*z,(d*x+e*y+f)*z};
 }
 Map inv() const {
  return {e*i-f*h,c*h-b*i,b*f-c*e,f*g-d*i,a*i-c*g,c*d-a*f,d*h-e*g,b*g-a*h,a*e-b*d};
 }
 Map operator*(Map q) const{
  return {a*q.a+b*q.d+c*q.g, a*q.b+b*q.e+c*q.h, a*q.c+b*q.f+c*q.i,
   d*q.a+e*q.d+f*q.g, d*q.b+e*q.e+f*q.h, d*q.c+e*q.f+f*q.i,
   g*q.a+h*q.d+i*q.g, g*q.b+h*q.e+i*q.h, g*q.c+h*q.f+i*q.i};
 }
 static Map plane(V A,V B,V C,V D){
  float u=B.x-C.x,v=D.x-C.x,z=A.x-B.x+C.x-D.x;
  float p=B.y-C.y,q=D.y-C.y,w=A.y-B.y+C.y-D.y;
  float det=1/(u*q-p*v),g=(z*q-w*v)*det,h=(u*w-p*z)*det;
  return {B.x-A.x+g*B.x,D.x-A.x+h*D.x,A.x,B.y-A.y+g*B.y,D.y-A.y+h*D.y,A.y,g,h,1};
 }
 static Map plane(Line L,Line R,Line T,Line B){
  return plane(cross(L,T),cross(R,T),cross(R,B),cross(L,B));
 }
};
inline Map titlePlane(const Frame &k){
 // Inverse of the typography plate. This is parameterised around the O
 // to keep useful parallax accuracy even when most of the word is offscreen.
 return Map{1,0,1000,0,1,50,0,0,1}*Map{k.xx,k.xy,0,k.yx,k.yy,0,k.hx*1e-5f,k.hy*1e-5f,1}*Map{1,0,-k.tx,0,1,-k.ty,0,0,1};
}
inline RGB ink(float x,float y,float t){
 // Smooth two-dimensional dye ramp on the print, including iris response.
 float u=(x-750)/750.f,v=(y-245)/200.f;
 RGB r=RGB(8.69,101.48,176.40)+(RGB(21.28,106.94,111.62)+(RGB(36.9,-22.70,-124.01)+(RGB(-69.91,-72.59,-58.02)+(RGB(2.60,24.34,63.44)+RGB(65.23,33.03,24.74)*u)*u)*u)*u)*u;
 RGB s=RGB(4.64,23.80,24.63)+(RGB(20.78,-10.56,-58.09)+(RGB(-35.86,-35.85,-17.17)+(RGB(-3.41,19.10,55.28)+RGB(51.53,16.89,.28)*u)*u)*u)*u;
 RGB h=RGB(-1.68,.20,-4.44)+(RGB(4.64,-4.28,-3.26)+RGB(7.98,3.56,13.01)*u)*u;
 RGB c=RGB(6.37,9.05,9.24)+(RGB(4.86,1.35,1.27)+RGB(4.95,-2.92,-2.00)*u)*u+RGB(1.37,-.20,-.09)*v;
 return r+(s+h*v)*v+c*t;
}
struct Word {
 Map forward; float scale;
 int w,h,top,bottom; const static int SS=4;
 std::vector<std::vector<float>> segments;
 std::vector<float> coverage;
 V prev,start,pt;
 Word(const Frame &k,int width,int height):forward(titlePlane(k).inv()),scale(width/1600.f),w(width),h(height),top(height),bottom(-1),segments(height*SS){
  lettering(*this);
  top=max(0,top);bottom=min(h-1,bottom);
  coverage.resize(w*max(0,bottom-top+1),0);
  for(int y=top*SS;y<(bottom+1)*SS;y++){
   auto &row=segments[y];std::sort(row.begin(),row.end());
   for(size_t j=1;j<row.size();j+=2){
    float a=max(0.f,row[j-1]),b=min(float(w),row[j]);
    for(int i=int(a);i<b;i++)
     coverage[(y/SS-top)*w+i]+=max(0.f,min(b,float(i+1))-max(a,float(i)))/SS;
   }
  }
 }
 float at(int x,int y)const{return y>=top&&y<=bottom?coverage[(y-top)*w+x]:0.f;}
 void move(float x,float y){start=pt={x,y};prev=forward(x,y);}
 void line(float x,float y){
  V b=forward(x,y),a=prev;prev=b;pt={x,y};
  if(a.y>b.y)std::swap(a,b);
  int lo=max(0,int(ceilf(a.y*scale*SS-.5f))),hi=min(h*SS,int(ceilf(b.y*scale*SS-.5f)));
  if(lo>=hi)return;
  top=min(top,lo/SS);bottom=max(bottom,(hi-1)/SS);
  for(int j=lo;j<hi;j++){
   float t=((j+.5f)/(scale*SS)-a.y)/(b.y-a.y);
   segments[j].push_back(mix(a.x,b.x,t)*scale);
  }
 }
 void curve(float x1,float y1,float x2,float y2,float x3,float y3){
  V a=pt;int n=std::clamp(int(4+sqrtf(scale*(fabsf(x1-a.x)+fabsf(y1-a.y)+fabsf(x2-x1)+fabsf(y2-y1)+fabsf(x3-x2)+fabsf(y3-y2)))*1.6f),10,64);
  for(int j=1;j<=n;j++){float t=float(j)/n,u=1-t;
   line(u*u*u*a.x+3*u*u*t*x1+3*u*t*t*x2+t*t*t*x3,u*u*u*a.y+3*u*u*t*y1+3*u*t*t*y2+t*t*t*y3);}
 }
 void close(){line(start.x,start.y);}
};

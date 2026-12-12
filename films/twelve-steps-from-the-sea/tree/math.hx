#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <utility>
using std::string;using std::vector;using std::array;using std::min;using std::max;using std::abs;
typedef uint32_t U;
constexpr float PI=3.141592653589793f,TAU=6.283185307179586f;
inline float sat(float a){return std::clamp(a,0.f,1.f);}
inline float sq(float a){return a*a;}
inline float fourth(float a){return sq(sq(a));}
inline float p8(float a){return sq(fourth(a));}
inline float mix(float a,float b,float x){return a+(b-a)*x;}
inline float frac(float x){return x-floorf(x);}
inline float s(float x){x=sat(x);return x*x*(3-2*x);}
inline float ss(float a,float b,float x){return s((x-a)/(b-a));}
inline float rmp(float a,float b,float x){return sat((x-a)/(b-a));}
inline float bell(float x){return 1.f/(1+sq(x));}
inline float pulse(float x){return 1.f/sq(1+sq(x));}
inline float sine(float x){return sinf(x);}
inline float floori(float x){return floorf(x);}
inline U scramble(U x){x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;x^=x>>16;return x;}
inline float h1(U i){return (scramble(i)>>8)*(1.f/(1<<24));}
inline U hash2(int x,int y){return U(x)*0x8da6b343u+U(y)*0xd8163841u;}
inline float h2(int x,int y){return h1(hash2(x,y));}
struct Rnd {
 U seed;
 Rnd(U x=2):seed(x){}
 inline U next(){seed=seed*747796405u+2891336453u;U word=((seed>>((seed>>28u)+4u))^seed)*277803737u;return (word>>22u)^word;}
 inline float f(){return (next()>>8)*(1.f/(1<<24));}
 inline float r(float a,float b){return mix(a,b,f());}
 inline int i(int a,int b){return a+int(f()*(b-a+1));}
 inline float pm(){return f()*2-1;}
 inline bool test(float p){return f()<p;}
};
struct P {
 float x=0,y=0;
 P operator+(P b)const{return {x+b.x,y+b.y};}
 P operator-(P b)const{return {x-b.x,y-b.y};}
 P operator*(float b)const{return {x*b,y*b};}
 P operator/(float b)const{return *this*(1.f/b);}
 float len()const{return sqrtf(x*x+y*y);}
};
struct V {
 float x=0,y=0,z=0;
 V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
 V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
 V operator-()const{return {-x,-y,-z};}
 V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
 V operator/(V b)const{return {x/b.x,y/b.y,z/b.z};}
 V operator*(float a)const{return {x*a,y*a,z*a};}
 V operator/(float a)const{return *this*(1.f/a);}
 V&operator+=(V b){x+=b.x;y+=b.y;z+=b.z;return *this;}
 V&operator*=(float a){x*=a;y*=a;z*=a;return *this;}
 V&operator*=(V a){x*=a.x;y*=a.y;z*=a.z;return *this;}
 float len2()const{return x*x+y*y+z*z;}
 float len()const{return sqrtf(len2());}
 float lum()const{return x*.26f+y*.655f+z*.085f;}
 P xy()const{return {x,y};}
 P xz()const{return {x,z};}
};
constexpr V X{1,0,0},Y{0,1,0},Z{0,0,1},white{1,1,1};
inline V operator*(float t,V a){return a*t;}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline V unit(V v){return v*(1.f/sqrtf(v.len2()+1.e-23f));}
inline V side(V d){return unit(cross(abs(d.z)<.91f?Z:Y,d));}
inline V mix(V a,V b,float x){return a+(b-a)*x;}
inline P mix(P a,P b,float x){return a+(b-a)*x;}
inline V polar(float t){return {cosf(t),0,sinf(t)};}
inline V rgb(U x){return V{float(x>>16),float((x>>8)&255),float(x&255)}*(1.f/255.f);}
inline V clamp(V a){return {sat(a.x),sat(a.y),sat(a.z)};}
inline V pmax(V a,V b){return {max(a.x,b.x),max(a.y,b.y),max(a.z,b.z)};}
inline V powV(V a,float p){return {powf(a.x,p),powf(a.y,p),powf(a.z,p)};}
inline V reflect(V i,V n){return i-2*dot(n,i)*n;}
inline V rotate(V a,V n,float alpha){float c=cosf(alpha),q=sinf(alpha);return a*c+n*dot(n,a)*(1.f-c)+cross(n,a)*q;}
inline V orient(V v,float ang){return {v.x*cosf(ang)-v.z*sinf(ang),v.y,v.x*sinf(ang)+v.z*cosf(ang)};}
inline float fractal(float x){return frac(sinf(x*.45134f)*527.137f);}
constexpr int NS=512;
struct Field {
 float a[NS+1][NS+1];
 Field(){
  Rnd r(7729);for(int y=0;y<NS;y++){for(int x=0;x<NS;x++)a[y][x]=r.pm();a[y][NS]=a[y][0];}
  memcpy(a[NS],a[0],sizeof(a[0]));
 }
 inline float operator()(float x,float y)const {
  float xx=floorf(x),yy=floorf(y);float fx=x-xx,fy=y-yy;fx=fx*fx*(3-2*fx);fy=fy*fy*(3-2*fy);
  const float*p=&a[int(yy)&(NS-1)][int(xx)&(NS-1)];
  return mix(mix(*p,p[1],fx),mix(p[NS+1],p[NS+2],fx),fy);
 }
 inline float operator()(P p)const{return (*this)(p.x,p.y);}
 inline float operator()(V p)const{return (*this)(p.x+.427f*p.z,p.y-.714f*p.z);}
}N;
inline float fb(float x,float y,int k=4){float v=0,f=.63f;while(k--){v+=N(x,y)*f;auto z=1.829f*x+.952f*y+7;y=1.839f*y-.975f*x+11;x=z;f*=.543f;}return v;}
inline float fb(P p,int k=4){return fb(p.x,p.y,k);}
inline float fb(V p,int k=4){return fb(p.x+p.z*.437f,p.y-p.z*.725f,k);}
inline V cubic(V a,V b,V c,V d,float t){const float q=1-t;return a*(q*q*q)+b*(3*q*q*t)+c*(3*t*t*q)+d*(t*t*t);}
struct Camera {
 V e,f,r,u;float fl,w,h;
 float focus,blur;
 Camera(int W,int H,V eye,V at,float fov,float focal=0,float apert=1,float roll=0):e(eye),w(W),h(H),focus(focal>0?focal:(at-eye).len()),blur(apert) {
  f=unit(at-e);r=unit(cross(Y,f));u=unit(cross(f,r));
  if(roll!=0){r=rotate(r,f,roll);u=cross(f,r);}
  fl=w*.5f/tanf(fov*.5f*PI/180);
 }
 V ray(float x,float y)const{return f+r*((x-w*.5f)/fl)+u*((h*.5f-y)/fl);}
 V project(V p)const{
  V a=p-e;float z=dot(a,f);float k=fl/max(1.e-5f,z);
  return {w*.5f+k*dot(a,r),h*.5f-k*dot(a,u),z};
 }
};

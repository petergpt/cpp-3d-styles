#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <iomanip>
#include <random>
#include <stdexcept>
#include <chrono>
#include <utility>
using namespace std;
namespace fs=std::filesystem;
using uc=unsigned char;
using u32=uint32_t;
using Bytes=vector<uc>;
constexpr float PI=3.14159265359f,rad=PI/180;
constexpr int W=1800,H=1080,FPS=24,NF=108;
constexpr double FOC=.705*W; // rectilinear, square pixels
constexpr int WW=1792,WH=1664,WOX=896,WOY=510,WF=940;
constexpr float LEVEL=2.82f,F1=3.82f,JOIN=9.39f;
inline float sq(float a){return a*a;}
inline float sat(float a){return min(1.f,max(0.f,a));}
inline float fade(float a){return a*a*(3-2*a);}
inline float ss(float a,float b,float x){return fade(sat((x-a)/(b-a)));}
inline float fract(float x){return x-floorf(x);}
template<class T> inline T mix(T a,T b,float f){return a+(b-a)*f;}
inline u32 hash32(u32 a){a^=a>>16;a*=0x7feb352dU;a^=a>>15;a*=0x846ca68bU; a^=a>>16;return a;}
inline float hsh(int x,int y=0,int z=0){return (hash32(x*0x213da13bu+y*0x61c88647u+z*0x3e6bf25fu)>>8)*(1/16777216.f);}
struct Rnd{
    u32 state;
    Rnd(u32 a):state(hash32(a)+1){}
    u32 next(){state^=state<<13;state^=state>>17;state^=state<<5;return state;}
    float operator()(){return (next()>>8)*(1/16777216.f);}
    float operator()(float a,float b){return mix(a,b,(*this)());}
    int i(int n){return int(next()%n);}
    float bell(){return ((*this)()+(*this)()+(*this)()+(*this)()-2)*1.73205f;}
};
template<class T>struct Vec{
    T x,y,z;
    constexpr Vec():x(0),y(0),z(0){}
    constexpr Vec(T a):x(a),y(a),z(a){}
    constexpr Vec(T a,T b,T c):x(a),y(b),z(c){}
    template<class U> explicit Vec(const Vec<U>& a):x(a.x),y(a.y),z(a.z){}
    T &operator[](int i){return (&x)[i];}
    T operator[](int i) const{return (&x)[i];}
    Vec operator-() const{return {-x,-y,-z};}
    Vec operator+(Vec v) const{return {x+v.x,y+v.y,z+v.z};}
    Vec operator-(Vec v) const{return {x-v.x,y-v.y,z-v.z};}
    Vec operator*(Vec v) const{return {x*v.x,y*v.y,z*v.z};}
    Vec operator*(T a) const{return {x*a,y*a,z*a};}
    Vec operator/(T a) const{return *this*(1/a);}
    Vec &operator+=(Vec v){return *this=*this+v;}
    Vec &operator-=(Vec v){return *this=*this-v;}
    Vec &operator*=(Vec v){return *this=*this*v;}
    T maxc() const{return max(x,max(y,z));}
};
using V=Vec<float>;
using D=Vec<double>;
constexpr V X{1,0,0},Y{0,1,0},Z{0,0,1};
template<class T> inline Vec<T>operator*(T a,Vec<T>b){return b*a;}
template<class T> inline T dot(Vec<T>a,Vec<T>b){return a.x*b.x+a.y*b.y+a.z*b.z;}
template<class T> inline Vec<T>cross(Vec<T>a,Vec<T>b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
template<class T> inline T len(Vec<T>a){return sqrt(dot(a,a));}
template<class T> inline Vec<T>unit(Vec<T>a){return a/sqrt(max(T(1e-16),dot(a,a)));}
inline float luma(V c){return .24f*c.x+.65f*c.y+.11f*c.z;}

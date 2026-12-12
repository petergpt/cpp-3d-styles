#pragma once
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstdio>
#include <climits>
#include <array>
#include <vector>
#include <algorithm>
#include <cassert>
#include <string>
#include <map>
#include <utility>
#include <chrono>
#include <functional>
#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>
#include <CoreText/CoreText.h>
using std::vector;
using std::array;
using std::min;
using std::max;
using std::swap;
using std::abs;
using std::string;
using std::pair;
using U=uint32_t;
const float PI=M_PI,TAU=2*M_PI;
inline float sq(float x){return x*x;}
inline float q4(float x){x*=x;return x*x;}
inline float q8(float x){return sq(q4(x));}
template <typename T>inline T mix(T a,T b,float t){return a+(b-a)*t;}
inline float clip(float x,float a,float b){return min(b,max(a,x));}
inline float sat(float x){return clip(x,0,1);}
inline float sm(float x){x=sat(x);return x*x*(3-2*x);}
inline float ss(float a,float b,float x){return sm((x-a)/(b-a));}
inline float fr(float x){return x-floorf(x);}
inline float tooth(float x){return abs(fr(x)-.5f);}
inline U mixhash(U x){x^=x>>16;x*=0x7feb352d;x^=x>>15;x*=0x846ca68b;x^=x>>16;return x;}
inline U key(int x,int y=0,int k=0){return U(x)*0x9e3779b1u+U(y)*0x90fdaa21u+U(k)*0xca01f9ddu;}
inline float hash(U x){return float(mixhash(x)>>8)*5.9604644775390625e-8f;}
inline float h(int x,int y=0,int k=0){return hash(key(x,y,k));}
inline float noise(float x,float y,int k=0){
    int i=floorf(x),j=floorf(y);float u=x-i,v=y-j;u=u*u*(3-2*u);v=v*v*(3-2*v);
    U m=key(i,j,k);return mix(mix(hash(m),hash(m+key(1)),u),mix(hash(m+key(0,1)),hash(m+key(1,1)),u),v);
}
inline float fb(float x,float y,int k=0){
   float a=noise(x,y,k),b=noise(x*1.64f+y*1.17f,y*1.64f-x*1.17f,k+7),c=noise(x*1.35f+y*3.87f,y*1.35f-x*3.87f,k+61),d=noise(x*7.69f-y*3.41f,y*7.69f+x*3.41f,k-37);
   return (.522f*a+.265f*b+.139f*c+.074f*d);
}
struct RNG{
   U state;
   RNG(U s):state(s){}
   U word(){state+=0x9e3779b9u;return mixhash(state);}
   float operator()(){return float(word()>>8)*5.9604644775390625e-8f;}
   float operator()(float lo,float hi){return mix(lo,hi,operator()());}
   int i(int n){return word()%n;}
   bool test(float p){return operator()()<p;}
};
struct V{
   float x,y,z;
   constexpr V(float s=0):x(s),y(s),z(s){}
   constexpr V(float x,float y,float z):x(x),y(y),z(z){}
   V operator-()const{return V(-x,-y,-z);}
   V operator+(V b)const{return V(x+b.x,y+b.y,z+b.z);}
   V operator-(V b)const{return V(x-b.x,y-b.y,z-b.z);}
   V operator*(V b)const{return V(x*b.x,y*b.y,z*b.z);}
   V operator*(float s)const{return V(x*s,y*s,z*s);}
   V operator/(float s)const{return operator*(1/s);}
   V&operator+=(V b){return *this=*this+b;}
   V&operator-=(V b){return *this=*this-b;}
   V&operator*=(float s){return *this=*this*s;}
   V&operator*=(V b){return *this=*this*b;}
   float&operator[](int i){return (&x)[i];}
   const float&operator[](int i)const{return (&x)[i];}
};
inline V operator*(float a,V b){return b*a;}
constexpr V X(1,0,0),Y(0,1,0),Z(0,0,1),BLACK(0);
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return V(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x);}
inline float len2(V a){return dot(a,a);}
inline float len(V a){return sqrtf(len2(a));}
inline V un(V a){return a*(1.f/sqrtf(max(1e-15f,dot(a,a))));}
inline V horizon(float a){return {cosf(a),0,sinf(a)};}
inline V ortho(V v){return un(cross(v,abs(v.y)<.8f?Y:X));}
inline float peak(V c){return max(c.x,max(c.y,c.z));}
inline float luma(V c){return dot(c,V(.238f,.659f,.103f));}
inline V exp3(V a){return V(expf(a.x),expf(a.y),expf(a.z));}
inline V sq(V a){return a*a;}
inline V rgb(float r,float g,float b){return sq(V(r,g,b)/255.f);}
inline V pale(float r,float g,float b){return V(r,g,b)/255.f;}
inline float blink(float tm,float rate,float offset,float length=.09f){return ss(length,.0f,abs(fr(tm*rate+offset)-.5f));}
struct Timer{
    using CT=std::chrono::steady_clock;
    CT::time_point start=CT::now();
    void mark(const char* tag){
        auto n=CT::now();if(getenv("SKYTIME"))fprintf(stderr,"%s %.3f  ",tag,std::chrono::duration<double>(n-start).count());
        start=n;
    }
};
template <typename T>struct Image{
    int w=0,h=0;
    vector<T>a;
    Image()=default;
    Image(int w,int h):w(w),h(h),a(size_t(w)*h){}
    void reset(){vector<T>().swap(a);w=h=0;}
    inline T&operator()(int x,int y){return a[x+y*w];}
    inline const T&operator()(int x,int y)const{return a[x+y*w];}
    inline T&operator[](int k){return a[k];}
    inline const T&operator[](int k)const{return a[k];}
    inline T at(int x,int y)const{return a[std::clamp(x,0,w-1)+w*std::clamp(y,0,h-1)];}
    inline T sample(float x,float y)const{
        x=clip(x,0,w-1.001f);y=clip(y,0,h-1.001f);
        int i=x,j=y;float u=x-i,v=y-j;int k=i+j*w;
        return mix(mix(a[k],a[k+1],u),mix(a[k+w],a[k+w+1],u),v);
    }
};
using Pic=Image<V>;
using Mask=Image<float>;
inline V diffuseGray(float x){return rgb(x,x,x);}
inline float gaussian(float q){return expf(-q*q);}
inline V ambientColor(V c,float l){return c*l;}
inline V tableLight(float f){
    if(f<.18f)return V(1,.307,.081);
    if(f<.49f)return V(1,.569,.241);
    if(f<.54f)return V(1,.719,.492);
    if(f<.66f)return V(.461,.937,.893);
    if(f<.79f)return V(.706,.935,.653);
    if(f<.91f)return V(.511,.671,.918);
    return V(.893,.941,1);
}
// Installed fonts supply only the shapes of individual diegetic glyphs.
// The worn enamel, lit tubes, housings and all sign placement are drawn here.
struct Glyph{
    static const int N=144;
    unsigned char ink[N*N]={};
    Glyph(UniChar code){
        auto space=CGColorSpaceCreateDeviceGray();
        auto ctx=CGBitmapContextCreate(ink,N,N,8,N,space,kCGImageAlphaNone);
        CTFontRef font=CTFontCreateWithName(code<256?CFSTR("HelveticaNeue-Bold"):CFSTR("PingFangHK-Semibold"),N*.88,nullptr);
        CGGlyph gid;
        if(!CTFontGetGlyphsForCharacters(font,&code,&gid,1)){
            CFRelease(font);font=CTFontCreateWithName(CFSTR("STHeitiTC-Medium"),N*.88,nullptr);
            CTFontGetGlyphsForCharacters(font,&code,&gid,1);
        }
        auto box=CTFontGetBoundingRectsForGlyphs(font,kCTFontOrientationHorizontal,&gid,nullptr,1);
        CGPoint at={N*.5-CGRectGetMidX(box),N*.5-CGRectGetMidY(box)};
        CGContextSetGrayFillColor(ctx,1,1);CTFontDrawGlyphs(font,&gid,&at,1,ctx);
        CFRelease(font);CGContextRelease(ctx);CGColorSpaceRelease(space);
    }
    float at(float u,float v)const{
       float x=u*N-.5f,y=v*N-.5f;
       int i=floorf(x),j=floorf(y);if((unsigned)i>=N-1||(unsigned)j>=N-1)return 0;
       int k=j*N+i;float a=x-i,b=y-j;
       return mix(mix((float)ink[k],(float)ink[k+1],a),mix((float)ink[k+N],(float)ink[k+N+1],a),b)/255.f;
    }
};
static vector<Glyph> glyphs;
static int glyph(char16_t ch){static std::map<char16_t,int> atlas;auto it=atlas.find(ch);
    if(it!=atlas.end())return it->second;
    int k=glyphs.size();glyphs.emplace_back(ch);atlas[ch]=k;return k;
}

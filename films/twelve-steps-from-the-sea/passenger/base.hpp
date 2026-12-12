#pragma once
#include <cmath>
#include <cstdlib>
#include <cstdint>
#include <algorithm>
#include <array>
#include <vector>
#include <cstdio>
#include <cstring>
#include <chrono>
#include <csignal>
using namespace std;
using U=uint32_t;
using Bytes=vector<unsigned char>;
constexpr float pi=3.1415926536f, two=2*pi;
inline float sq(float x){return x*x;}
inline float sat(float x){return min(1.f,max(0.f,x));}
inline float ease(float t){return t*t*(3-2*t);}
inline float ss(float a,float b,float x){return ease(sat((x-a)/(b-a)));}
inline float ga(float x){return expf(-sq(x));}
inline float bell(float x,float w){return ga(x/w);}
inline float spow(float x,float n){return powf(sat(x),n);}
inline float frac(float x){return x-floorf(x);}
inline float wave(float x){return sinf(x);}
template<class A>inline A mix(A a,A b,float t){return a+(b-a)*t;}
template<class A>inline A cubic(A a,A b,A c,A d,float t){
    return b+(c-a+(a*2.f-b*5.f+c*4.f-d+(b*3.f-a-c*3.f+d)*t)*t)*(.5f*t);
}
template<class A,size_t n>inline A spline(const A(&q)[n],float v){
    float u=sat(v)*(n-1);int i=min((int)u,int(n)-2);
    return cubic(q[max(0,i-1)],q[i],q[i+1],q[min(i+2,int(n)-1)],u-i);
}
struct V{
    float x=0,y=0,z=0;
    V()=default;
    constexpr V(float a):x(a),y(a),z(a){}
    constexpr V(float a,float b,float c):x(a),y(b),z(c){}
    V operator+(V a)const{return{x+a.x,y+a.y,z+a.z};}
    V operator-(V a)const{return{x-a.x,y-a.y,z-a.z};}
    V operator-()const{return{-x,-y,-z};}
    V operator*(V a)const{return{x*a.x,y*a.y,z*a.z};}
    V operator*(float a)const{return{x*a,y*a,z*a};}
    V operator/(float a)const{return *this*(1.f/a);}
    V&operator+=(V a){return *this=*this+a;}
    V&operator-=(V a){return *this=*this-a;}
    V&operator*=(float a){return *this=*this*a;}
};
inline V operator*(float a,V b){return b*a;}
inline V cross(V a,V b){return{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline float length(V a){return sqrtf(dot(a,a));}
inline V uni(V a){return a*(1.f/sqrtf(max(1e-16f,dot(a,a))));}
constexpr V X(1,0,0),Y(0,1,0),Z(0,0,1);
inline V yaw(V p,float a){float c=cosf(a),s=sinf(a);return{p.x*c-p.z*s,p.y,p.z*c+p.x*s};}
inline V pitch(V p,float a){float c=cosf(a),s=sinf(a);return{p.x,p.y*c+p.z*s,p.z*c-p.y*s};}
inline V roll(V p,float a){float c=cosf(a),s=sinf(a);return{p.x*c-p.y*s,p.x*s+p.y*c,p.z};}
inline U hash32(U v){
    v^=v>>16;v*=0x7feb352du;v^=v>>15;v*=0x846ca68bu;return v^(v>>16);
}
inline float hsh(int x,int y){return float(hash32(U(x)*0x1f123bb5u+U(y)*0x5f356495u)>>8)*(1.f/16777216.f);}
inline float noise(float x,float y){
    float a=floorf(x),b=floorf(y),u=ease(x-a),v=ease(y-b);
    int i=(int)a,j=(int)b;
    return mix(mix(hsh(i,j),hsh(i+1,j),u),mix(hsh(i,j+1),hsh(i+1,j+1),u),v);
}
struct Random{
    U state;
    float operator()(){return float(hash32(state+=0x9e3779b9u)>>8)*(1.f/16777216.f);}
    float operator()(float a,float b){return mix(a,b,(*this)());}
    float n(){return ((*this)()+(*this)()+(*this)()-1.5f)*2;}
};
struct Matrix{
    V x=X,y=Y,z=Z,p=V(0);
    V vec(V v)const{return x*v.x+y*v.y+z*v.z;}
    V operator()(V v)const{return vec(v)+p;}
    V inv(V v)const{return {dot(x,v),dot(y,v),dot(z,v)};}
};
struct Shot{
    int w,h,rw;
    float t,sec,scale,cx,cy,tilt,turn,up,breath,rock,drag,neon,amber,wind;
    float brace,release,follow;
    Matrix head,coat;
    V key,sky,edge,keyColor,skyColor,edgeColor;
    Shot(int w,int h,float t):w(w),h(h),rw(min(w,int(w*.643f)+12)),t(t){
        sec=4.2f*t-1.57f;float s=sec;
        float j=.0022f*wave(12.58f*s)+.00083f*wave(36.36f*s);
        float a=.538f-.095f*ss(-1.5f,2.64f,s)+.011f*wave(1.813f*s);
        float b=.045f+.024f*cosf(.94f*s);
        float cr=-.0054f+.0052f*wave(2.86f*s-.81f)+.0027f*wave(5.42f*s)+.4f*j;
        float px=.029f*wave(1.41f*s-.61f)+.011f*wave(3.16f*s)+.259f*ss(1.52,5.11,s);
        float py=.009f*wave(2.76f*s+.363f)+.005f*wave(4.79f*s)+.016f*wave(4.65f*s)+.56f*j;
        float pz=.057f*wave(1.18f*s);
        // The car, camera and passenger share most of their motion.
        scale=h*(.00312f-.000053f*wave(1.18f*s));
        cx=w*(.131f-.387f*(a-.49f)-.16f*px+.043f*pz);
        cy=h*(.471f+.959f*(b-.045f)+.429f*py+.223f*cr);
        up=ss(.135f,.686f,t)+.054f*bell(t-.684f,.119f)-.029f*ss(.78f,1,t);
        float listen=ss(.274f,.795f,t);
        // One breath, an incomplete second intake, then a hold on the sign.
        static constexpr float breathing[]={-.72f,-.54f,.13f,.71f,.98f,.91f,.43f,-.14f,-.47f,-.86f,-.77f,-.48f,-.43f};
        static constexpr V balance[]={{2.31f,1.06f,-.31f},{1.87f,.91f,-.43f},{-.34f,.39f,-.048f},
          {-1.41f,-.11f,.39f},{-1.82f,-.44f,.54f},{-.87f,-.16f,.26f},{1.31f,.57f,-.23f},
          {1.53f,.83f,-.48f},{.37f,.71f,-.34f},{-.21f,.23f,-.13f},{-.07f,.18f,-.22f},
          {.27f,.38f,-.11f},{1.11f,.84f,.016f},{.94f,.62f,.078f}};
        V poise=spline(balance,t);
        breath=spline(breathing,t);
        // She takes a jolt in the shoulder against the seat. Her chin
        // catches up a beat later, then rises in two efforts to see the sign.
        brace=bell(t-.194f,.052f)-.47f*bell(t-.268f,.076f)+.39f*bell(t-.727f,.081f);
        float catchUp=bell(t-.232f,.063f)-.45f*bell(t-.318f,.066f)+.28f*bell(t-.77f,.059f);
        release=ss(.667f,.905f,t)-.21f*ss(.92f,1.f,t);
        follow=ss(.355f,.776f,t)+.097f*bell(t-.75f,.081f);
        up-=.095f*bell(t-.458f,.076f)+.037f*release;
        turn=.337f+.343f*listen+.0057f*poise.x-.019f*ss(.852f,.976f,t)+.016f*catchUp;
        tilt=.302f-.339f*up+.0092f*poise.y+.00072f*wave(12.58f*s)+.018f*catchUp+.009f*release;
        rock=.025f*poise.z-.043f+.045f*up-.011f*breath+cr+.014f*catchUp-.016f*release;
        drag=bell(t-.48f,.14f)-.32f*bell(t-.67f,.11f)+1.1f*(catchUp-brace);
        wind=wave(4.96f*s)+.3f*wave(11.7f*s);
        V shift={-1.8f+poise.x+2.41f*listen+2.6f*catchUp,1.42f*breath+poise.y-1.45f*catchUp-1.74f*release,.2f};
        auto rotateHead=[&](V p){return roll(yaw(pitch(p,tilt),turn),rock);};
        V pivot={0,-69,14};
        head={rotateHead(X),rotateHead(Y),rotateHead(Z),shift+pivot-rotateHead(pivot)+V(2.1f*listen,3.81f*up,4.77f*up)};
        auto rotateCoat=[&](V p){return roll(yaw(p,.125f+follow*.086f+.0071f*poise.x),.008f+.012f*poise.z-.008f*breath-.012f*brace-.014f*release);};
        V shoulders={-5.6f+.67f*poise.x+2.4f*brace+3.3f*follow,-1.12f+2.63f*breath+.56f*poise.y-1.95f*release,18.f-3.5f*follow};
        coat={rotateCoat(X),rotateCoat(Y),rotateCoat(Z),shoulders};
        neon=.11f*bell(t-.211f,.197f)+.39f*bell(t-.513f,.19f)+1.21f*bell(t-.758f,.117f);
        amber=.83f*bell(t-.09f,.139f)+.93f*bell(t-.574f,.172f)+.52f*bell(t-.96f,.177f);
        key=uni({.899f,.27f+.227f*amber,-.77f+.19f*wave(t*8.6f)});
        sky=uni({.322f,.93f,.24f});
        edge=uni({.91f,.03f+.119f*wave(t*5.68f),-.237f});
        keyColor=V(.93f,.723f,.444f)*(.75f+1.22f*amber)+V(.641f,.019f,.003f)*neon;
        skyColor=V(.233f,.286f,.317f)*(.829f+.111f*wave(8.3f*t)+.113f*amber);
        edgeColor=V(.149f,.269f,.302f)*(.71f+.28f*wave(t*9.25f-.98f))+V(.393f,.017f,.004f)*neon;
    }
    V project(V p)const{
        float f=scale/(1.f-p.z*.000861f);return{cx+f*p.x-.5f,cy-f*p.y-.5f,p.z};
    }
};

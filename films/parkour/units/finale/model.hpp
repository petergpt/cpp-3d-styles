#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>
using namespace std;
using F=float;
constexpr F pi=3.14159265358979323846f;
struct V{
 F x=0,y=0,z=0;
 V operator+(V a)const{return {x+a.x,y+a.y,z+a.z};}
 V operator-(V a)const{return {x-a.x,y-a.y,z-a.z};}
 V operator*(F a)const{return {x*a,y*a,z*a};}
 V operator*(V a)const{return {x*a.x,y*a.y,z*a.z};}
 V operator/(F a)const{return *this*(1/a);}
 V&operator+=(V a){return *this=*this+a;}
 F dot(V a)const{return x*a.x+y*a.y+z*a.z;}
 V cross(V a)const{return {y*a.z-z*a.y,z*a.x-x*a.z,x*a.y-y*a.x};}
 F len()const{return sqrtf(dot(*this));}
 V unit()const{return *this/max(.000001f,len());}
};
V operator*(F a,V v){return v*a;}
V gray(F a){return {a,a,a};}
template<class T>T mix(T a,T b,F t){return a+(b-a)*t;}
F sq(F a){return a*a;}
F sat(F t){return max(0.f,min(1.f,t));}
F smooth(F a,F b,F x){F t=sat((x-a)/(b-a));return t*t*(3-2*t);}
F bell(F x,F w){return expf(-sq(x/w));}
F spot(F x,F y,F a,F b){return expf(-sq(x/a)-sq(y/b));}
F hermite(F a,F b,F c,F d,F t){return b+.5f*t*(c-a+t*(2*a-5*b+4*c-d+t*(3*b-a-3*c+d)));}
struct Node{V p,n;V albedo;F spec=0;F flexibility=0;F jaw=0;uint8_t material=0;};
struct Tri{int i,j,k; uint8_t part;};
enum Part : uint8_t {Skin=1,Hair=2,Ear=3,Eye=4};
struct Mesh{
 vector<Node> v;vector<Tri> tri;
#ifdef PK_MODEL_PASS
 struct Rows {int start,U,H;uint8_t part;};
 vector<Rows> rows;
#endif
 template<class FN>void grid(int U,int H,uint8_t part,FN fn,bool flip=false){
#ifdef PK_MODEL_PASS
  rows.push_back({int(v.size()),U,H,part});
#endif
  int s=(int)v.size();v.reserve(s+(U+1)*(H+1));
  for(int j=0;j<=H;j++)for(int i=0;i<=U;i++){
   auto n=fn(F(i)/U,F(j)/H);n.material=part;v.push_back(n);
   if(i&&j){
    int ll=int(v.size())-1,lr=ll-1,ul=ll-U-1,ur=ul-1;
    if(!flip){tri.push_back({ur,ul,ll,part});tri.push_back({ur,ll,lr,part});}
    else{tri.push_back({ur,ll,ul,part});tri.push_back({ur,lr,ll,part});}
   }
  }
  for(int j=0;j<=H;j++)for(int i=0;i<=U;i++){
    int k=s+j*(U+1)+i;
    V dx=v[k+(i<U)].p-v[k-(i>0)].p;
    V dy=v[k+(j<H)*(U+1)].p-v[k-(j>0)*(U+1)].p;
    V N=(flip?dy.cross(dx):dx.cross(dy)).unit();if(N.len()<.5)N={0,-1,0};
    v[k].n=N;
  }
 }
};
// Horizontal sections through the cranial vault, cheeks, mandible, and chin.
// y positive down. +Z points from the ear axis through the tip of the nose.
struct Ring{F y,rx,back,front;};
constexpr Ring skull[]={
 {-109,.5,-9,-8},{-104,29,-45,29},{-95,47,-68,49},{-80,59,-82,67},{-62,66,-88,77},{-44,70,-91,83},{-27,71,-92,85},{-15,70,-91,86},{-5,69,-90,84},{7,69,-88,83},{19,70,-83,86},{31,68,-75,85},{42,65.8f,-59,85},{52,65,-45,87},{61,63,-31,89},{69,59,-17,88},{77,54.4f,-2,86},{86,47.9f,9,87},{94,37.5f,27,85.4f},{100,25.6f,39,81},{103,16,45,75},{104,.15,54,58}};
Ring radiusAt(F y){
 constexpr int N=int(size(skull));
 int j=0;while(j<N-2&&skull[j+1].y<y)j++;
 auto&a=skull[max(j-1,0)];auto&b=skull[j];auto&c=skull[j+1];auto&d=skull[min(N-1,j+2)];F t=sat((y-b.y)/(c.y-b.y));
 return {y,hermite(a.rx,b.rx,c.rx,d.rx,t),hermite(a.back,b.back,c.back,d.back,t),hermite(a.front,b.front,c.front,d.front,t)};
}

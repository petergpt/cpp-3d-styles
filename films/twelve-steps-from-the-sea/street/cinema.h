#pragma once
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <functional>
#include <vector>
#include <array>
#include <cmath>
#include <string>
#include <cassert>
using namespace std;
using u32=uint32_t;
const float pi=3.141592653589793f, tau=2*pi;
float sq(float a){return a*a;}
float sat(float a){return max(0.f,min(a,1.f));}
float ease(float a){a=sat(a);return a*a*(3-2*a);}
float sm(float a,float b,float v){return ease((v-a)/(b-a));}
float fract(float x){return x-floorf(x);}
template<class T> T mix(T a,T b,float t){return a+(b-a)*t;}
float tent(float x){return max(0.f,1-abs(x));}
float glow(float x){return 1/(1+x*x);}
float gauss(float r){return expf(-r*r);}
float inv(float x){return 1.f/x;}
float rnd(u32 a){
 a^=a>>16;a*=0x7feb352d;a^=a>>15;a*=0x846ca68b;a^=a>>16;
 return (a>>8)*0x1p-24f;
}
float chash(int a,int b,int c=0){return rnd(a*395711893u+b*1338793621u+c*3471735113u);}
float signedrnd(u32 i){return rnd(i)*2-1;}
float n2(float x,float y,int seed=0){
 int u=floorf(x),v=floorf(y);
 float a=ease(x-u),b=ease(y-v);
 return mix(mix(chash(u,v,seed),chash(u+1,v,seed),a),mix(chash(u,v+1,seed),chash(u+1,v+1,seed),a),b);
}
float d2(float x,float y,int seed=0){return n2(x,y,seed)-.5f;}
float fb(float x,float y,int s=0){
 return d2(x,y,s)*.55f+d2(y*1.74f+x*1.12f,x*1.74f-y*1.12f,s+2)*.29f+d2(4.51f*x,4.51f*y,s+6)*.16f;
}
struct V {
 float x=0,y=0,z=0;
 constexpr V()=default;constexpr V(float a):x(a),y(a),z(a){} constexpr V(float a,float b,float c):x(a),y(b),z(c){}
 V operator*(float b)const{return {x*b,y*b,z*b};}
 V operator/(float b)const{return *this*(1.f/b);}
 V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
 V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
 V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
 V operator-()const{return {-x,-y,-z};}
 V& operator+=(V b){*this=*this+b;return *this;}
 V& operator-=(V b){*this=*this-b;return *this;}
 V& operator*=(float b){*this=*this*b;return *this;}
 V& operator*=(V b){*this=*this*b;return *this;}
};
V operator*(float a,V v){return v*a;}
V max0(V a){return V(max(0.f,a.x),max(0.f,a.y),max(0.f,a.z));}
float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
V cross(V a,V b){return {a.y*b.z-b.y*a.z,a.z*b.x-a.x*b.z,a.x*b.y-b.x*a.y};}
float dist2(V a){return dot(a,a);}
float len(V a){return sqrtf(dist2(a));}
V unit(V a){return a*(1/sqrtf(max(1e-18f,dist2(a))));}
float lum(V a){return dot(a,V(.238,.692,.07));}
struct RayCam {
 V eye,F,R,U;
 int W,H;
 float fl,ox,oy;
 void setup(int w,int h,V from,V target,float focal,float roll=0.f,float jx=0.f,float jy=0.f){
  W=w;H=h;eye=from;F=unit(target-from);
  V r=unit(cross(F,{0,0,1})),u=cross(r,F);
  R=r*cosf(roll)-u*sinf(roll);U=u*cosf(roll)+r*sinf(roll);
  fl=focal*w;ox=.5f*w+jx;oy=.5f*h+jy;
 }
 V ray(float x,float y)const{return F+R*((x-ox)/fl)+U*((oy-y)/fl);}
 V project(V p)const{V q=p-eye;float z=dot(q,F);return {ox+dot(q,R)*fl/z,oy-dot(q,U)*fl/z,z};}
 V world(float x,float y,float z)const{V d=ray(x,y);return eye+d*((z-eye.z)/d.z);}
};
struct Frame:RayCam {
 vector<V> C;
 vector<float> Z;
 Frame(int w,int h):C(w*h),Z(w*h,1e6f){W=w;H=h;}
 void pix(int x,int y,float d,V c,float a=1.f){
  if((unsigned)x>=(unsigned)W||(unsigned)y>=(unsigned)H)return;
  int i=y*W+x;if(Z[i]<d)return;
  C[i]=mix(C[i],c,a);
  if(a>.5f)Z[i]=d;
 }
 struct Vertex{V p,n,uv;};
 template<typename FN> void tri(Vertex v0,Vertex v1,Vertex v2,FN&& fs){
  V a=v0.p,b=v1.p,c=v2.p;
  if(min(a.z,min(b.z,c.z))<.03f)return;
  int X=max(0,int(floorf(min(a.x,min(b.x,c.x))))),Y=max(0,int(floorf(min(a.y,min(b.y,c.y))))),X1=min(W-1,int(ceilf(max(a.x,max(b.x,c.x))))),Y1=min(H-1,int(ceilf(max(a.y,max(b.y,c.y)))));
  if(X>X1||Y>Y1)return;
  float area=(b.x-a.x)*(c.y-a.y)-(b.y-a.y)*(c.x-a.x);
  if(abs(area)<.00001f)return;
  float pu=(c.y-a.y)/area,qu=(a.x-c.x)/area,pv=(a.y-b.y)/area,qv=(b.x-a.x)/area;
  for(int y=Y;y<=Y1;y++){
   for(int x=X;x<=X1;x++){
    float dx=(x+.5f)-a.x,dy=(y+.5f)-a.y;
    float f=pu*dx+qu*dy,g=pv*dx+qv*dy,h=1-f-g;
    if(min(f,min(g,h))<-.00001f)continue;
    float A=h/a.z,B=f/b.z,D=g/c.z;
    float z=1.f/(A+B+D);int i=x+y*W;
    if(Z[i]<=z)continue;
    V uv=(v0.uv*A+v1.uv*B+v2.uv*D)*z,n=(v0.n*A+v1.n*B+v2.n*D)*z;
    C[i]=fs(uv,n,x,y,z);Z[i]=z;
   }
  }
 }
 void bead(V p,float radius,V col,float intensity=1){
  float z=p.z,r=max(.55f,radius*fl/z);
  int X=max(0,int(p.x-r-1)),Y=max(0,int(p.y-r-1));
  for(int y=Y;y<=min(H-1,int(p.y+r+1));y++)for(int x=X;x<=min(W-1,int(p.x+r+1));x++){
   float u=(x+.5f-p.x)/r,v=(y+.5f-p.y)/r,q=u*u+v*v;if(q>1)continue;
   float w=sqrtf(1-q),k=.33f+.58f*w-.28f*v-.18f*u;
   pix(x,y,z-w*radius,col*(k*intensity)+V(.95,.95,.90)*(.68f*gauss(6*sqrtf(sq(u+.32f)+sq(v+.42f)))),sm(1,.75,q));
  }
 }
 void capsule(V a,V b,float ra,float rb,V c,V shine=.04f){
  V p=project(a),q=project(b),v=q-p;if(min(p.z,q.z)<0)return;
  float r0=ra*fl/p.z,r1=rb*fl/q.z,s=max(r0,r1)+1;
  int x0=max(0,int(min(p.x,q.x)-s)),y0=max(0,int(min(p.y,q.y)-s)),x1=min(W-1,int(max(p.x,q.x)+s)),y1=min(H-1,int(max(p.y,q.y)+s));
  float l=1.f/max(.0001f,sq(v.x)+sq(v.y));
  for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
   float dx=x+.5f-p.x,dy=y+.5f-p.y,t=sat((dx*v.x+dy*v.y)*l),u=dx-t*v.x,w=dy-t*v.y;
   float r=mix(r0,r1,t),h=sqrtf(u*u+w*w);if(h>r+.6f)continue;
   float k=sqrtf(sat(1-sq(h/r)));float f=.18f+.78f*k-.17f*u/r-.25f*w/r;
   float sp=gauss((k-.8f)*8.f)*sat(.2f-.8f*w/r-u/r);
   pix(x,y,mix(p.z,q.z,t)-k*mix(ra,rb,t),c*f+shine*sp,sat(r-h+.5f));
  }
 }
};
float smoothroll(float a){
 a=max(0.f,a);
 if(a<=.79f)return a;
 return .79f+.21f*(1-expf(-4.76f*(a-.79f)));
}
void writeFilm(const vector<V>& src,float scale=1){
 vector<unsigned char> row(3*src.size());
 for(int i=0;i<(int)src.size();i++){
  V c=src[i]*scale;float d=(rnd(i)-.5f)*.7f;
  row[i*3]=clamp(int(255*smoothroll(c.x)+.5f+d),0,255);
  row[i*3+1]=clamp(int(255*smoothroll(c.y)+.5f+d),0,255);
  row[i*3+2]=clamp(int(255*smoothroll(c.z)+.5f+d),0,255);
 }
 if(fwrite(row.data(),1,row.size(),stdout)!=row.size())exit(1);
}

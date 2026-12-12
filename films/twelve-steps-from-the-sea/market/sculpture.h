// All dimensions are metres. Right handed set with +Z down the wet aisle and +Y up.
// The geometry is indexed to make both the bulbs' shadow passes and the lens cheap.
#pragma once
#include <cmath>
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <algorithm>
#include <array>
#include <vector>
#include <string>
#include <cstring>
#include <cassert>
#include <chrono>
using namespace std;
using u32=uint32_t;
constexpr float PI=3.141592654f, TAU=2*PI;
inline float sq(float x){return x*x;}
inline float cl(float a){return min(1.f,max(a,0.f));}
inline float sm(float u){u=cl(u);return u*u*(3.f-2.f*u);}
inline float ss(float a,float b,float x){return sm((x-a)/(b-a));}
inline float fr(float x){return x-floorf(x);}
template<class T> inline T lerp(T a,T b,float t){return a+(b-a)*t;}
inline u32 scramble(u32 a){a^=a>>16;a*=0x7feb352dU;a^=a>>15;a*=0x846ca68bU;a^=a>>16;return a;}
inline float rhash(int a,int b=0,int c=0){return (scramble(a*0xbae2757bu+b*0x25abc989u+c*0xac1db761u)>>8)*(1.f/16777216.f);}
struct Random{
 u32 n;
 Random(u32 seed):n(scramble(seed)|1){}
 float operator()(){n^=n<<13;n^=n>>17;n^=n<<5;return (n>>8)*(1.f/16777216.f);}
 float operator()(float a,float b){return lerp(a,b,(*this)());}
 float bell(){return ((*this)()+(*this)()+(*this)()-1.5f)*2.f;}
};
struct V{
 float x,y,z;
 constexpr V():x(0),y(0),z(0){}
 constexpr V(float a):x(a),y(a),z(a){}
 constexpr V(float x,float y,float z):x(x),y(y),z(z){}
 V operator+(V a)const{return {x+a.x,y+a.y,z+a.z};}
 V operator-(V a)const{return {x-a.x,y-a.y,z-a.z};}
 V operator-()const{return {-x,-y,-z};}
 V operator*(float a)const{return {x*a,y*a,z*a};}
 V operator*(V a)const{return {x*a.x,y*a.y,z*a.z};}
 V operator/(float a)const{return (*this)*(1.f/a);}
 V&operator+=(V a){return *this=*this+a;}
 V&operator-=(V a){return *this=*this-a;}
 V&operator*=(float a){return *this=*this*a;}
 V&operator*=(V a){return *this=*this*a;}
 float peak()const{return max(x,max(y,z));}
};
constexpr V X(1,0,0),Y(0,1,0),Z(0,0,1);
inline V operator*(float k,V a){return a*k;}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float length(V p){return sqrtf(dot(p,p));}
inline V unit(V a){return a*(1.f/sqrtf(max(dot(a,a),1.e-24f)));}
inline V perp(V n){return unit(cross(n,fabsf(n.y)>.8f?X:Y));}
inline V color(u32 c){V a((c>>16)&255,(c>>8)&255,c&255);return a*a*(1.f/65025.f);}
inline float lum(V a){return .233f*a.x+.662f*a.y+.105f*a.z;}
inline V pol(float a){return {cosf(a),0,sinf(a)};}
inline float p4(float u){return sq(sq(u));}
inline float p8(float u){return sq(p4(u));}
inline float p16(float u){return sq(p8(u));}
inline float p64(float u){return p4(p16(u));}
inline float p256(float u){return p4(p64(u));}
// Distribution of oil glands. The cross-section of each shallow pit has a
// slightly raised lip. The peel pores are in local metric coordinates.
struct Lenticel {float d2=.505f;V offset;};
inline Lenticel oilglands(V p){
  int a=int(floorf(p.x)),b=int(floorf(p.y)),c=int(floorf(p.z));
  p-=V(a,b,c);Lenticel result;
  for(int k=0;k<2;k++)for(int j=0;j<2;j++)for(int i=0;i<2;i++){
    unsigned int seed=scramble((a+i)*0x55965a85u+(b+j)*0x9e3779b9u+(c+k)*0xa2f9ca31u);
    V rnd(float(seed&1023)-511.f,float(seed>>10&1023)-511.f,float(seed>>20&1023)-511.f);
    V d=p-V(i,j,k)-rnd*(.590f/1024.f);
    if(dot(d,d)<result.d2){result.d2=dot(d,d);result.offset=d;}
  }
  return result;
}
static float tex[64*64*64];
void initnoise(){for(int i=0;i<64*64*64;i++)tex[i]=rhash(i+13)-.5f;}
inline float noise(V a){
 int i=(int)floorf(a.x),j=(int)floorf(a.y),k=(int)floorf(a.z);
 float x=sm(a.x-i),y=sm(a.y-j),z=sm(a.z-k);
 int p=i&63,q=(i+1)&63,r=(j&63)<<6,s=((j+1)&63)<<6,t=(k&63)<<12,v=((k+1)&63)<<12;
 auto row=[&](int d){return lerp(tex[p+d],tex[q+d],x);};
 return lerp(lerp(row(r+t),row(s+t),y),lerp(row(r+v),row(s+v),y),z);
}
inline float fb(V a){return noise(a)+.56f*noise(a*2.09f)+.27f*noise(a*4.31f)+.16f*noise(a*8.71f);}
inline V nvec(V a){return {noise(a),noise(a+V(17)),noise(a+V(31))};}
enum Kind{MATTE,WOOD,PIPE,METAL,GREEN,ORANGE,PEAR,BERRY,PRUNE,LEAF,STEM,ENAMEL,DOME,LIP,FITTING,BULB,GLOW,AWNING,BAG,CANVAS,BOARD,INK,GLASS,PANE,STREET,DROP,PEEL,RIND,WALL,STICKER,RAINCOAT,SILVER,UMBRELLA,DEW};
struct M{
 Kind kind;V c;float seed;float aux;V skin;
 M(Kind k=MATTE,V c=V(1),float s=.53f,float a=0):kind(k),c(c),seed(s),aux(a){}
};
struct Vert{V p,n;float u,v;};
struct Tri{int a,b,c,m;};
struct Stage{
 vector<Vert> v;vector<Tri> f;vector<M> mats;
 int mat(M m){mats.push_back(m);return int(mats.size())-1;}
 int vert(V p,V n,float u=0,float t=0){v.push_back({p,n,u,t});return (int)v.size()-1;}
 void tri(int a,int b,int c,int m){f.push_back({a,b,c,m});}
 void quad(int a,int b,int c,int d,int m){tri(a,b,c,m);tri(a,c,d,m);}
 void flat(V a,V b,V c,V d,int m,float w=1,float h=1){
  V n=unit(cross(b-a,d-a));int i=vert(a,n,0,0);
  vert(b,n,w,0);vert(c,n,w,h);vert(d,n,0,h);quad(i,i+1,i+2,i+3,m);
 }
 void panel(V o,V a,V b,int m){flat(o-a-b,o+a-b,o+a+b,o-a+b,m);}
 void block(V p,V x,V y,V z,int m){
  for(float s:{-1.f,1.f}){
   panel(p+z*s,x*s,y,m);panel(p+y*s,z*s,x,m);panel(p+x*s,y*s,z,m);
  }
 }
 void box(V p,float w,float h,float d,int m){block(p,X*(.5f*w),Y*(.5f*h),Z*(.5f*d),m);}
 void grid(int start,int nx,int ny,int m){
  int stride=nx+1;
  for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){int a=start+i+stride*j;quad(a,a+1,a+1+stride,a+stride,m);}
 }
 template<class F>void surface(int nx,int ny,int m,F fn){
  int i0=v.size();
  for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++){float a=float(i)/nx,b=float(j)/ny;vert(fn(a,b),V(),a,b);}
  int w=nx+1;
  for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++){
   int q=i0+w*j+i;
   V a=v[q+(i<nx)].p-v[q-(i>0)].p,b=v[q+w*(j<ny)].p-v[q-w*(j>0)].p;
   v[q].n=unit(cross(a,b));
  }
  grid(i0,nx,ny,m);
 }
 void pipe(V a,V b,float ra,float rb,int m,int n=8,bool caps=false){
  V axis=unit(b-a),u=perp(axis),w=cross(axis,u);int st=v.size();
  float g=(ra-rb)/max(.0001f,length(b-a));
  for(int k=0;k<=n;k++){
   float t=float(k)/n;V d=u*cosf(TAU*t)+w*sinf(TAU*t),norm=unit(d+axis*g);
   vert(a+d*ra,norm,t,0);vert(b+d*rb,norm,t,1);
   int ix=st+2*k;
   if(k>0){quad(ix-2,ix,ix+1,ix-1,m);
    if(caps&&k>1){tri(st,ix,ix-2,m);tri(st+1,ix-1,ix+1,m);}}
  }
 }
 void rod(V a,V b,float r,int m,int n=8){pipe(a,b,r,r,m,n);}
 void cable(V a,V b,V bend,float r,int m,int n=16){
  V last=a;for(int j=1;j<=n;j++){float t=float(j)/n;V p=lerp(a,b,t)+bend*(4*t*(1-t));rod(last,p,r,m,5);last=p;}
 }
 void oval(V p,V a,V b,V c,int m,int nx=12,int ny=8){
  int st=v.size();V aa=a/max(1.e-10f,dot(a,a)),bb=b/max(1.e-10f,dot(b,b)),cc=c/max(1.e-10f,dot(c,c));
  for(int j=0;j<=ny;j++){
   float t=float(j)/ny,z=cosf(PI*t),r=sinf(PI*t);
   for(int i=0;i<=nx;i++){
    float u=float(i)/nx,x=r*cosf(TAU*u),y=r*sinf(TAU*u);
    vert(p+a*x+b*y+c*z,unit(aa*x+bb*y+cc*z),u,t);
   }
  }
  grid(st,nx,ny,m);
 }
 void ball(V p,V d,int m,int nx=12,int ny=8){oval(p,X*d.x,Z*d.z,Y*d.y,m,nx,ny);}
};
struct Lens{
 V pos,rt,up,fw;int w,h;float f;
 Lens(V p,V target,int w,int h,float f,V sky=Y,float roll=0):pos(p),w(w),h(h),f(f){
  fw=unit(target-p);V r=unit(cross(sky,fw)),u=cross(fw,r);
  rt=r*cosf(roll)+u*sinf(roll);up=u*cosf(roll)-r*sinf(roll);
 }
 V cam(V p)const{p-=pos;return {dot(p,rt),dot(p,up),dot(p,fw)};}
 V project(V a)const{float q=1.f/a.z;return V(.5f*w-.5f+f*a.x*q,.5f*h-.5f-f*a.y*q,q);}
 V ray(float x,float y)const{return fw+rt*((x+.5f-.5f*w)/f)+up*((.5f*h-.5f-y)/f);}
};
struct Sample {int tri;float u,v;};
struct Plate{
 Lens l;vector<float> iz;vector<Sample> hit;
 Plate(Lens l,bool shadow=false):l(l),iz(l.w*l.h,0),hit(shadow?0:l.w*l.h){}
 template<bool shadow>void raster(V a,V b,V c,int id,V aa=V(1,0,0),V bb=V(0,1,0),V cc=V(0,0,1)){
  int xl=max(0,(int)ceilf(min({a.x,b.x,c.x}))),xr=min(l.w-1,(int)floorf(max({a.x,b.x,c.x})));
  if(xr<xl)return;
  int yl=max(0,(int)ceilf(min({a.y,b.y,c.y}))),yr=min(l.h-1,(int)floorf(max({a.y,b.y,c.y})));
  if(yr<yl)return;
  V d=b-a,e=c-a;float det=d.x*e.y-e.x*d.y;if(fabsf(det)<1e-7f)return;
  float inv=1.f/det,dx=e.y*inv,dy=-e.x*inv,ex=-d.y*inv,ey=d.x*inv;
  for(int y=yl;y<=yr;y++){
   float s0=(xl-a.x)*dx+(y-a.y)*dy,t0=(xl-a.x)*ex+(y-a.y)*ey;
   int q=y*l.w+xl;
   for(int x=0;x<=xr-xl;x++,q++){
    float s=s0+x*dx,t=t0+x*ex;
    if(s<-.00002f||t<-.00002f||s+t>1.00002f)continue;
    float invz=a.z+d.z*s+e.z*t;
    if(invz<=iz[q])continue;
    iz[q]=invz;
    if constexpr(!shadow){
     V uv=(aa*(a.z*(1-s-t))+bb*(b.z*s)+cc*(c.z*t))*(1.f/invz);
     hit[q]={id,uv.y,uv.z};
    }
   }
  }
 }
 template<bool shadow=false>void paint(const Stage&S,bool mirror=false){
  constexpr float close=.066f;
  vector<V> projected;projected.reserve(S.v.size());
  for(auto &v:S.v){V p=l.cam(v.p);projected.push_back(p.z>=close?l.project(p):V(0,0,-1));}
  for(int i=0;i<int(S.f.size());i++){
   const Tri&t=S.f[i];V a=projected[t.a],b=projected[t.b],c=projected[t.c];
   if(mirror&&S.mats[t.m].kind==STREET)continue;
   if constexpr(shadow){Kind k=S.mats[t.m].kind;if(k==BULB||k==DOME||k==LIP||k==GLOW||k==DROP)continue;}
   if(min({a.z,b.z,c.z})>0){raster<shadow>(a,b,c,i);continue;}
   if(max({a.z,b.z,c.z})<0)continue;
   V p[4]={l.cam(S.v[t.a].p),l.cam(S.v[t.b].p),l.cam(S.v[t.c].p),l.cam(S.v[t.a].p)};
   V attr[4]={X,Y,Z,X},buf[6],uv[6];int n=0;
   for(int k=0;k<3;k++){
    if(p[k].z>=close){uv[n]=attr[k];buf[n++]=l.project(p[k]);}
    if((p[k].z>=close)!=(p[k+1].z>=close)){
     float u=(close-p[k].z)/(p[k+1].z-p[k].z);
     uv[n]=lerp(attr[k],attr[k+1],u);buf[n++]=l.project(lerp(p[k],p[k+1],u));
    }
   }
   for(int j=2;j<n;j++)raster<shadow>(buf[0],buf[j-1],buf[j],i,uv[0],uv[j-1],uv[j]);
  }
 }
 float visible(V p,float bias,float pen)const{
  V a=l.cam(p);if(a.z<.07f)return 1;
  V q=l.project(a);int x=int(q.x+.5f),y=int(q.y+.5f);if(x<14||x>=l.w-14||y<14||y>=l.h-14)return 1;
  float z=1.f/max(.04f,a.z-bias);int idx=x+y*l.w;
  float cover=0;int n=0;
  for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){float o=iz[idx+j*l.w*3+i*3];if(o>z){cover+=a.z-1.f/o;n++;}}
  if(n==0)return 1;
  float radius=min(12.f,1.1f+pen*cover/n);
  static const float ox[12]={.16f,-.25f,.71f,-.93f,-.61f,.73f,.97f,.24f,-.68f,-.09f,.48f,-.34f};
  static const float oy[12]={.19f,.43f,.55f,-.21f,.58f,-.45f,.01f,-.88f,-.64f,-.38f,.88f,.94f};
  float f=0;
  for(int j=0;j<12;j++)f+=iz[l.w*int(q.y+.5f+radius*oy[j])+int(q.x+.5f+radius*ox[j])]<=z;
  return f/12.f;
 }
};

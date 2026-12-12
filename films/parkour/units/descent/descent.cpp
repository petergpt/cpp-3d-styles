// Descent — the swing around the travertine pier, glaze and folded stairwell.
// All dimensions are in metres. Right-handed screen axes: +x right, +y down, +z forward.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <vector>
#include "camera.inc"
using std::min; using std::max;
constexpr float pi=3.14159265358979f;
struct V {
 float x=0,y=0,z=0;
 V operator+(V a)const{return {x+a.x,y+a.y,z+a.z};}
 V operator-(V a)const{return {x-a.x,y-a.y,z-a.z};}
 V operator*(float s)const{return {x*s,y*s,z*s};}
 V operator/(float s)const{return *this*(1/s);}
 V operator+(float s)const{return {x+s,y+s,z+s};}
 V operator-(float s)const{return {x-s,y-s,z-s};}
 float dot(V a)const{return x*a.x+y*a.y+z*a.z;}
};
V operator*(float s,V v){return v*s;}
template<class T> inline T mix(T a,T b,float t){return a+(b-a)*t;}
inline float sat(float x){return min(1.f,max(0.f,x));}
inline float sq(float x){return x*x;}
inline float smooth(float a,float b,float x){float u=sat((x-a)/(b-a));return u*u*(3-2*u);}
inline float mod(float a,float b){return a-b*floorf(a/b);}
inline float dist(float a,float b){return fabsf(a-b*roundf(a/b));}
inline float hash2(int x,int y){
 uint32_t h=(uint32_t(x)*0x8da6b343u)^(uint32_t(y)*0xd8163841u);h=(h^(h>>16))*0x7feb352du;h^=h>>15;return float(h&65535)*(1.f/65536.f)-.5f;
}
inline float noise(float x,float y){
 int i=floorf(x),j=floorf(y);float a=x-i,b=y-j;a*=a*(3-2*a);b*=b*(3-2*b);
 return mix(mix(hash2(i,j),hash2(i+1,j),a),mix(hash2(i,j+1),hash2(i+1,j+1),a),b);
}
inline float line(float d,float r,float aa){
 float x=fabsf(d);
 return sat((r+.5f*aa-x)/aa)*min(1.f,2*r/aa);
}
// Pixel integral of a thin stripe on a plane, including subpixel and grazing footprints.
inline float stripFilter(float u,float r,float box){
 float a=box*.5f;
 return max(.0f,min(r,u+a)-max(-r,u-a))/box;
}
inline float fall(float d,float s){float q=d/s;return 1/(1+q*q);}
inline float eased(float z,float r){if(z< -r)return 0;if(z>r)return z;return sq(z+r)/(.0f+4*r);}
constexpr float X=4.3151f, Z=6.4653f, W=-.85f, GL=-1.2461f, L=1.1056f,H=3.0556f;
constexpr float A=1.5773f,D=1.967f,R=3.1758f,Q=5.5695f,S=.389f, TW=A+A+S;
constexpr float TOP=1.1044f,BEL=.8995f,B=.6872f;
constexpr float DO=-2.3706f,DL=-.102f,DR=1.1376f,HD=1.0575f;
constexpr float CX=-1.6041f,EX=-.719f,CZ=-2.5711f,JZ=-.4788f,CH=.6636f;
// The paired tracks carry the inner edges of two moving glass leaves. Their
// displacement is surveyed in the common portal plane, in metres.
inline float leaf(float f,bool left){
 struct Key {float f,x,y;};
 static constexpr Key track[]={
  {107,0,-.035f},{119,.002f,-.035f},{130,.006f,-.024f},{139,.007f,-.005f},
  {145,.017f,-.02f},{149,.021f,-.025f},{152,.015f,-.022f},{155,.008f,-.018f},
  {158,.001f,-.008f},{161,-.007f,-.012f},{164,-.012f,-.005f},{165,-.017f,.001f},
  {166,-.025f,.001f},{167,-.036f,.002f},{168,-.048f,.005f},{169,-.060f,.009f},
  {170,-.075f,.017f},{171,-.090f,.029f},{172,-.105f,.044f},{173,-.124f,.061f},{178,-.20f,.135f}};
 int i=1;while(i<int(sizeof(track)/sizeof(Key))-1&&f>track[i].f)++i;
 auto a=track[i-1],b=track[i];float t=sat((f-a.f)/(b.f-a.f));
 return (left?DL+mix(a.x,b.x,t):DR+mix(a.y,b.y,t));
}
struct Cam {
 V o,rt,dn,fw;
 Cam(float f){
  int a=std::clamp(int(floorf(f))-107,0,148);float t=f-107-a;
  auto at=[&](int j){return float(mix(TRACK[a][j],TRACK[a+1][j],t));};
  o={at(0),at(1),at(2)};float y=at(3)*pi/180,p=at(4)*pi/180,r=at(5)*pi/180;
  V u={cosf(y),0,-sinf(y)},v={-sinf(y)*sinf(p),cosf(p),-cosf(y)*sinf(p)};
  rt=u*cosf(r)+v*sinf(r);dn=v*cosf(r)-u*sinf(r);fw={sinf(y)*cosf(p),sinf(p),cosf(y)*cosf(p)};
 }
 V local(V p)const{V q=p-o;return {q.dot(rt),q.dot(dn),q.dot(fw)};}
 V ray(float x,float y)const{return fw+rt*x+dn*y;}
};
enum Mat:unsigned char {
 Void,Plinth,Floor,Landing,Tread,Tread2,Rise,Rise2,Back,Right,GalleryFace,Ceiling,Column,ColumnBase,Plain,
 Rail,RailLedge,RailTop,RailCove,RailReturn,Reveal,Sill,Beam,SideGallery,LowerGallery,GalleryWall,
 Post,FarHall,Portal,PortalEnd,Header,Track,Handle,Threshold,Glaze
};
struct Pixel {float iz=0,u=0,v=0,w=0;Mat m=Void;};
struct Vertex {V p;V a={};};
struct PV {float x,y,z;V a;};
struct Frame {
 int width,height,iw,ih,stride; float fd,midX,midY,refScale;int frame;Cam cam,prev,next;float doorL,doorR,leafSpeed;
 std::vector<Pixel> gb;
 std::vector<V> raw;

 Frame(int w,int h,int f):width(w),height(h),iw(w+2*(w/64+3)),ih(h+2*(h/64+3)),stride(iw),
 fd(w*float(focal/1600.)),midX(iw*.5f),midY(ih*.5f),refScale(w/1600.f),frame(f),cam(f),prev(f-.5f),next(f+.5f),doorL(leaf(f,true)),doorR(leaf(f,false)),leafSpeed(leaf(f+.5f,true)-leaf(f-.5f,true)),gb(iw*ih),raw(iw*ih){}
 void tri(PV a,PV b,PV c,Mat m){
  if(a.y>b.y)std::swap(a,b);if(b.y>c.y)std::swap(b,c);if(a.y>b.y)std::swap(a,b);
  if(c.y<0 || a.y>=ih || c.y-a.y<1e-5f)return;
  int y0=max(0,int(ceilf(a.y-.5f))),y1=min(ih,int(ceilf(c.y-.5f)));
  float dx1=b.x-a.x,dx2=c.x-a.x,dy1=b.y-a.y,dy2=c.y-a.y;
  float det=dx1*dy2-dx2*dy1;
  if(fabsf(det)<1e-7f)return;
  float db=dy2/det,dc=-dy1/det,eb=-dx2/det,ec=dx1/det;
  float dzdx=(b.z-a.z)*db+(c.z-a.z)*dc;
  V bv=b.a-a.a,cv=c.a-a.a;
  V da=bv*db+cv*dc;
  for(int y=y0;y<y1;y++){
   float fy=y+.5f,dy=fy-a.y,ex=a.x+dx2*(dy/dy2);
   float ox=fy<b.y?a.x+dx1*(dy/dy1):b.x+(c.x-b.x)*((fy-b.y)/(c.y-b.y));
   int x0=max(0,(int)ceilf(min(ex,ox)-.5f)),x1=min(iw,(int)ceilf(max(ex,ox)-.5f));
   float dx=x0+.5f-a.x,wb=dx*db+dy*eb,wc=dx*dc+dy*ec;
   float iz=a.z+(b.z-a.z)*wb+(c.z-a.z)*wc;
   V at=a.a+bv*wb+cv*wc;
   for(int x=x0;x<x1;x++,iz+=dzdx,at=at+da){
    Pixel &pix=gb[y*stride+x];
    if(iz>pix.iz){float s=1/iz;pix={iz,at.x*s,at.y*s,at.z*s,m};}
   }
  }
 }
 void quad(Vertex a,Vertex b,Vertex c,Vertex d,Mat m){
  Vertex tmp[4]={a,b,c,d};for(auto &u:tmp)u.p=cam.local(u.p);
  PV q[8];int n=0;
  auto push=[&](Vertex v){float iz=1/v.p.z;q[n++]={midX+fd*v.p.x*iz,midY+fd*v.p.y*iz,iz,v.a*iz};};
  const float clip=.055f;
  for(int k=0;k<4;k++){
   Vertex p=tmp[k],r=tmp[(k+1)%4];
   if(p.p.z>=clip)push(p);
   if((p.p.z<clip)!=(r.p.z<clip)){
    float t=(clip-p.p.z)/(r.p.z-p.p.z);
    push({mix(p.p,r.p,t),mix(p.a,r.a,t)});
   }
  }
  for(int k=2;k<n;k++)tri(q[0],q[k-1],q[k],m);
 }
 void flat(V a,V b,V c,V d,Mat m,V attr={}){quad({a,attr},{b,attr},{c,attr},{d,attr},m);}
 void xy(float x0,float x1,float y0,float y1,float z,Mat m,V attr={}){
  flat({x0,y0,z},{x1,y0,z},{x1,y1,z},{x0,y1,z},m,attr);
 }
 void zy(float z0,float z1,float y0,float y1,float x,Mat m,V attr={}){
  flat({x,y0,z0},{x,y0,z1},{x,y1,z1},{x,y1,z0},m,attr);
 }
 void xz(float x0,float x1,float z0,float z1,float y,Mat m,V attr={}){
  flat({x0,y,z0},{x1,y,z0},{x1,y,z1},{x0,y,z1},m,attr);
 }
 void arch();void column();void rails();void stair();
 V shade(V p,V dir,Pixel px,float filter,float sx);
 V doorway(V c,V dir,float depth,float pixsz,float &alpha);
 V exterior(V dir,float aa);
 void render(bool cover);
};
#include "building.inc"
#include "light.inc"
#include "print.inc"
int main(int argc,char **argv){
 if(argc!=5&&argc!=6)return 2;
 int w=atoi(argv[1]),h=atoi(argv[2]),f=atoi(argv[3]),count=atoi(argv[4]);
 bool cover=argc==6&&strcmp(argv[5],"cover")==0;
 if(w<1||h<1||f<107||f>256||count<1||count>257-f||(argc==6&&!cover))return 2;
 for(int i=0;i<count;i++){Frame pass(w,h,f+i);pass.render(cover);}
 return ferror(stdout)?1:0;
}

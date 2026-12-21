#pragma once
#include "video.hpp"
#include <cmath>
#include <algorithm>
#include <array>
using namespace std;
constexpr int W=1920,H=1080,AA=1,X=W*AA,Y=H*AA;
constexpr double pi=3.141592653589793,deg=pi/180;
double sat(double x){return clamp(x,0.,1.);}
double ramp(double x){x=sat(x);return x*x*(3-2*x);}
double bell(double x){return exp(-x*x);}
struct V{
 double x=0,y=0,z=0;
 V operator+(V a)const{return {x+a.x,y+a.y,z+a.z};}
 V operator-(V a)const{return {x-a.x,y-a.y,z-a.z};}
 V operator*(double a)const{return {x*a,y*a,z*a};}
};
V mix(V a,V b,double k){return a+(b-a)*k;}
double dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
V unit(V a){return a*(1/sqrt(1e-24+dot(a,a)));}
V ex{1,0,0},ey{0,1,0},ez{0,0,1};
V color(unsigned c){return {double(c>>16&255),double(c>>8&255),double(c&255)};}
Pixel rgb(V v){return (int(clamp(v.x,0.,255.))<<16)|(int(clamp(v.y,0.,255.))<<8)|int(clamp(v.z,0.,255.));}
struct Vertex{V p,c;};
struct Camera{
 V right,up,view,focus;
 double f;
 Camera(int side,bool front){
  double a=-48*deg,b=4*deg;
  right={cos(a),0,-sin(a)};view={sin(a)*cos(b),sin(b),cos(a)*cos(b)};
  up=cross(view,right);focus=right*.201+ey*.990;f=H*2.69;
 }
 V project(V p)const{
  V r=p-focus;
  double depth=2.45-dot(r,view);
  return {W*.5+f*dot(r,right)/depth,H*.5-f*dot(r,up)/depth,depth};
 }
};
// Project smooth parametric patches to a multisampled software depth buffer.
struct Scene{
 Camera cam;
 vector<float> z;
 Pixels buf,bg,out,temp=Pixels(W*H);
 vector<unsigned char> cloth=vector<unsigned char>(W*H);
 int material=0;
 V castingA,castingB;

 V light,halfway;
 Scene(int s,bool front):cam(s,front),z(X*Y),buf(X*Y),bg(W*H),out(W*H){
  light=unit(cam.right*.88+ey*.85+cam.view*.14);
  halfway=unit(light+cam.view);
 }
 void clear(){fill(z.begin(),z.end(),10.f);}
 void tri(Vertex a,Vertex b,Vertex c){
  double dx=b.p.x-a.p.x,dy=b.p.y-a.p.y, jx=c.p.x-a.p.x,jy=c.p.y-a.p.y;
  double det=dx*jy-dy*jx;if(abs(det)<1e-7)return;
  int l=max(0,int(min({a.p.x,b.p.x,c.p.x}))),r=min(X-1,int(max({a.p.x,b.p.x,c.p.x})));
  int t=max(0,int(min({a.p.y,b.p.y,c.p.y}))),d=min(Y-1,int(max({a.p.y,b.p.y,c.p.y})));
  for(int y=t;y<=d;y++)for(int x=l;x<=r;x++){
   double u=x+.5-a.p.x,v=y+.5-a.p.y;
   double p=(u*jy-v*jx)/det,q=(v*dx-u*dy)/det;
   if(p<0||q<0||p+q>1)continue;
   float depth=float(a.p.z+(b.p.z-a.p.z)*p+(c.p.z-a.p.z)*q);
   int i=y*X+x;
   if(depth<z[i]){
    z[i]=depth;cloth[i]=material;buf[i]=rgb(a.c+(b.c-a.c)*p+(c.c-a.c)*q);
   }
  }
 }
 template<class F>void patch(int n,int m,int paint,F pos,double shine=0.05){
  vector<Vertex> grid((n+1)*(m+1));
  for(int j=0;j<=m;j++)for(int i=0;i<=n;i++){
   double u=double(i)/n,v=double(j)/m;
   V p=pos(u,v),du=pos(u+.0002,v)-pos(u-.0002,v),dv=pos(u,v+.0002)-pos(u,v-.0002);
   V normal=unit(cross(du,dv));
   if(dot(normal,cam.view)<0)normal=normal*(-1);
   double nl=dot(normal,light),rim=pow(1-sat(dot(normal,cam.view)),3);
   double facing=sat(dot(normal,cam.view));
   double sky=sat(dot(normal,cam.right*(-.91)+ey*.42-cam.view*.19));
   double key=sat(.18+nl*.88);
   double shineT=shine*pow(sat(dot(normal,halfway)),18);
   double ao=1-.54*bell((p.y-1.118)/.104)*bell(p.x/.107)*bell((p.z-.012)/.129);
   V albedo=color(paint);
   V c=albedo*(.36+.53*key+.057*normal.y)+V{7,15,25}*(1-key)+V{59,32,12}*key*key;
   c=c+V{68,100,124}*(sky*sky*.67)+V{23,29,31}*rim+V{244,217,192}*shineT;
   if(material==1){
    V dir=castingB-castingA;
    V to=p-castingA;
    V diff=to-dir*sat(dot(to,dir)/max(.001,dot(dir,dir)));
    ao*=1-.31*bell(dot(diff,diff)/.027);
    c=c+V{10,12,10}*(.27*sin(45*p.y+21*p.z)+.15*cos(167*p.x-68*p.y));
   }
   if(material==2){
    c=c+V{10,1,-2}*(1-key)+V{11,5,4}*(.4*normal.y+rim);
   }
   c=c*ao;
   V q=cam.project(p);q.x*=AA;q.y*=AA;
   int k=j*(n+1)+i;grid[k]={q,c};
   if(i&&j){tri(grid[k-n-2],grid[k-n-1],grid[k]);tri(grid[k-n-2],grid[k],grid[k-1]);}
  }
 }
 void oval(V p,V a,V b,V c,int col,int n=26,double shine=.045){
  patch(n,n/2,col,[=](double u,double v){
   double t=2*pi*u,k=(v-.5)*pi;
   return p+(a*cos(t)+c*sin(t))*cos(k)+b*sin(k);
  },shine);
 }
 void egg(V p,double x,double y,double z,int col,int n=26,double shine=.045){
  oval(p,ex*x,ey*y,ez*z,col,n,shine);
 }
 void rod(V a,V b,double r,double R,int col,int n=14){
  V k=unit(b-a),x=unit(cross(k,abs(k.y)<.9?ey:ex)),y=cross(k,x);
  patch(n,2,col,[=](double u,double v){return mix(a,b,v)+(x*cos(2*pi*u)+y*sin(2*pi*u))*(r+(R-r)*v);});
 }
 void cord(V a,V b,double r,int col){
  rod(a,b,r,r,col);egg(b,r,r,r,col,12);
 }
 // Multi-radius screen-space occlusion and optical rolloff.
 void finish(int frame){
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   int i=y*W+x;
   if(z[i]>=10){temp[i]=bg[i];continue;}
   double occ=0;
   if(x>42&&x<W-42){
    for(int d:{5,12,26,40})for(int step:{d,-d,d*W,-d*W}){
     if(i+step<0||i+step>=W*H)continue;
     float gap=z[i]-z[i+step];
     if(gap>.002f&&gap<.22f)occ+=max(0.f,1-gap/.22f);
    }
   }
   V c=color(buf[i])*(1-.026*occ);
   temp[i]=rgb(c);
  }
  uint32_t seed=9911971;
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   int i=y*W+x;
   if(z[i]==10){out[i]=bg[i];continue;}
   V c=color(temp[i]);
   if(x>1&&x<W-2&&y>1&&y<H-2){
    V s=color(temp[i+1])+color(temp[i-1])+color(temp[i-W])+color(temp[i+W]);
    V d=color(temp[i-W-1])+color(temp[i+W-1])+color(temp[i-W+1])+color(temp[i+W+1]);
    double f=(cloth[i]==3?.49:.72);
    c=mix(c,s*.185+d*.065,f);
   }
   seed=seed*1664525u+1013904223u;
   double grain=((seed>>16)/65536.-.5);
   if(cloth[i]==1) grain=grain*14+((x+2*y)%5-2)*1.05;
   else grain*=cloth[i]==2?9:3.5;
   out[i]=rgb(c+V{1,.98,.95}*grain);
  }
 }
};

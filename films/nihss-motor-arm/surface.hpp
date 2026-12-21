#pragma once
#include "scene.hpp"
#include <random>
// Rest-space surface nets. Distances in millimetres. One vertex per
// crossing cell; shared edges create continuous joints and finger webs.
inline double sq(double x){return x*x;}
inline double len(V p){return sqrt(dot(p,p));}
inline double blend(double a,double b,double k){
 double t=max(0.,k-abs(a-b));return min(a,b)-.25*t*t/k;
}
inline double roundMax(double a,double b,double k){return -blend(-a,-b,k);}
inline double smooth(double a,double b,double x){return ramp((x-a)/(b-a));}
inline double line(double a,double b,double u){return a+(b-a)*u;}
inline double eggD(V v,double x,double y,double z){
 return (sqrt(sq(v.x/x)+sq(v.y/y)+sq(v.z/z))-1)*min({x,y,z});
}
inline double hash3(int x,int y,int z){
 uint32_t m=uint32_t(x)*984139u+uint32_t(y)*270103u+uint32_t(z)*9907u;
 m^=m>>16;m*=0x7feb352du;m^=m>>15;m*=0x846ca68bu;m^=m>>16;
 return double(m&65535)/32768.-1;
}
inline double noise(V v){
 int x=int(floor(v.x)),y=int(floor(v.y)),z=int(floor(v.z));
 double a=ramp(v.x-x),b=ramp(v.y-y),c=ramp(v.z-z);
 auto row=[&](int j,int k){return line(hash3(x,j,k),hash3(x+1,j,k),a);};
 return line(line(row(y,z),row(y+1,z),b),line(row(y,z+1),row(y+1,z+1),b),c);
}
struct Point{V p,n,albedo; double shade=1,glint=0;};
struct Quad{int a,b,c,d;};
struct Mesh{
 vector<Point> vs;vector<Quad> qs;
 template<class Field,class Material>
 void build(V lo,V hi,double h,Field field,Material mat){
  int nx=int((hi.x-lo.x)/h)+1,ny=int((hi.y-lo.y)/h)+1,nz=int((hi.z-lo.z)/h)+1;
  int n=nx*ny;vector<float> f(n*2);vector<int> ids(n*2,-1);
  int step[3]={1,nx,n};
  auto normal=[&](V p){
   double d=h*.72;
   return unit({field(p+ex*d)-field(p-ex*d),field(p+ey*d)-field(p-ey*d),field(p+ez*d)-field(p-ez*d)});
  };
  for(int z=0;z<nz;z++){
   int k=(z&1)*n;
   for(int y=0;y<ny;y++)for(int x=0;x<nx;x++){
    int i=k+y*nx+x;ids[i]=-1;
    V p=lo+V{x*h,y*h,z*h};
    f[i]=float(field(p));
    if(!z||!y||!x)continue;
    int dz=k?n:-n;
    int idx[8]={i,i-1,i-nx,i-nx-1,i-dz,i-dz-1,i-dz-nx,i-dz-nx-1};
    int mask=0;for(int j=0;j<8;j++)if(f[idx[j]]<0)mask|=1<<j;
    if(!mask||mask==255)continue;
    V avg{};int count=0;
    for(int j=0;j<8;j++){
     V q{double(j&1),double(j>>1&1),double(j>>2)};
     for(int axis=0;axis<3;axis++){
      int bit=1<<axis;if(j&bit)continue;
      double a=f[idx[j]],b=f[idx[j+bit]];
      if((a<0)==(b<0))continue;
      avg=avg+q+(axis==0?ex:axis==1?ey:ez)*(a/(a-b));count++;
     }
    }
    V pos=p-avg*(h/count);V nm=normal(pos);
    pos=pos-nm*clamp(.82*field(pos),-.35*h,.35*h);
    ids[i]=int(vs.size());vs.push_back(mat(pos,nm,field));
    step[2]=dz;
    int base=idx[7];
    for(int a=0;a<3;a++)if((f[base]<0)!=(f[base+step[a]]<0)){
     int b=step[(a+1)%3],c=step[(a+2)%3];
     if(min({ids[i-b],ids[i-c],ids[i-b-c]})>=0)qs.push_back({ids[i],ids[i-b],ids[i-b-c],ids[i-c]});
    }
   }
  }
  fprintf(stderr,"surface %zu pts, %zu quads\n",vs.size(),qs.size());
 }
 template<class Pose>void draw(Scene& g,Pose pose)const{
  vector<Vertex> buf(vs.size());
  for(size_t i=0;i<vs.size();++i)buf[i]=pose(vs[i]);
  for(auto q:qs){
   auto&a=buf[q.a];auto&b=buf[q.b];auto&c=buf[q.c];auto&d=buf[q.d];
   if(a.p.y>H+12&&b.p.y>H&&c.p.y>H&&d.p.y>H)continue;
   g.tri(a,b,c);g.tri(a,c,d);
  }
 }
};
inline V mul(V a,V b){return {a.x*b.x,a.y*b.y,a.z*b.z};}
// Warm key through the window, broad cool skylight and chest bounce.
inline Vertex lightPoint(Scene& g,V p,V n,V alb,double shade,double gloss,bool skin){
 V q=g.cam.project(p);
 V view=g.cam.view;
 double nv=sat(dot(n,view));
 double nl=dot(n,g.light),top=n.y;
 double key=smooth(-.36,.98,nl);
 double cool=sat(dot(n,g.cam.right*(-.89)+ey*.36-view*.18));
 double edge=sq(1-nv),c2=cool*cool;
 double refl=sat(dot(n,g.halfway));refl*=refl;refl*=refl;refl*=refl;
 double shine=refl*refl*(.42+.58*refl*refl);
 V c;
 if(skin){
  V irradiance=V{.358,.354,.416}+V{.72,.655,.506}*key+V{.122,.24,.385}*c2+V{.06,.08,.105}*top;
  c=mul(alb,irradiance)+V{8,7,9}+V{9,2,1}*bell((nl-.01)*3);
  c=c+V{52,78,117}*(c2*(.34+edge))+V{49,31,16}*(key*edge)+V{55,52,49}*(shine*gloss);
 }else{
  V irradiance=V{.31,.37,.46}+V{.82,.65,.45}*key+V{.23,.44,.68}*c2+V{.12,.16,.17}*top;
  c=mul(alb,irradiance)+V{4,7,11}+V{46,58,74}*(c2*edge)+V{32,28,19}*(key*edge)+V{21,22,22}*(shine*gloss);
 }
 return {q,c*shade};
}

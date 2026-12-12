#pragma once
#include <initializer_list>
#include <chrono>
#include "holding.hx"
// The archive's traced paper, shells, weathering and ribbon stay on their
// original surfaces as the lens passes beyond the curled edges of the tin.
namespace Relic {
#define TRACE_KEEPSAKES
#define main keepsakes_program
#include "../keepsakes/keepsakes.cpp"
#undef main
#undef TRACE_KEEPSAKES
}
struct Treasure {
 Relic::World w;
 vector<unsigned short> mesh;
 vector<int> start;
 vector<V> screen;
 static V vec(Relic::V v){return {v.x,v.y,v.z};}
 static Relic::V mm(V v){return {v.x,v.y,v.z};}
 Treasure(){
  w.build("shells");w.attach("../shells/light.bin");
  w.hinged=true;w.makeLid();w.hinged=false;
  w.angle=100.2f*Relic::deg;w.ct=cosf(w.angle);w.st=sinf(w.angle);w.rainAt(1);
  int j=0;
  mesh.reserve(4900000);
  for(auto&m:w.meshes){
   start.push_back(mesh.size());
   if(m.mat!=Relic::SLATE)mesh.insert(mesh.end(),m.nx*m.ny,j);
   if(m.lid){
    for(auto&x:m.v){x.rt={};x.p=w.lift(x.p);x.n=w.tilt(x.n);}
    m.lid=false;
   }
   j++;
  }
 }
 // Store just the winning triangle id and perspective weights. A fragment
 // is reconstructed only if not hidden by a palm, temple or strand of hair.
 void draw(Visible&v,const Held&a){
  const auto& c=v.c;w.cam.eye=mm(a.local(c.e));
  V e=a.local(c.e);
  auto local=[&](V q){return V{dot(q,a.tx),dot(q,a.ty),dot(q,a.tz)};};
  V r=local(c.r),u=local(c.u),f=local(c.f);
  for(int j=0;j<int(w.meshes.size());j++){
   auto&m=w.meshes[j];if(m.mat==Relic::SLATE)continue;
   int nx=m.nx,ny=m.ny,offset=start[j];
   screen.resize(m.v.size());
   float lowX=1.e7f,lowY=1.e7f,highX=-1.e7f,highY=-1.e7f;
   for(int i=0;i<int(m.v.size());i++){
    V d=vec(m.v[i].p)-e;
    float z=dot(f,d),k=c.fl/z;
    V p{(c.w-1)*.5f+dot(r,d)*k,(c.h-1)*.5f-dot(u,d)*k,1000.f/z};
    lowX=min(lowX,p.x);highX=max(highX,p.x);
    lowY=min(lowY,p.y);highY=max(highY,p.y);
    screen[i]=p;
   }
   if(lowX>=v.W||lowY>=v.H||highX<0||highY<0)continue;
   auto tri=[&](int i0,int i1,int i2,int id){
    V a=screen[i0],b=screen[i1],d=screen[i2];
    paint(a,b,d,v.W,v.H,[&](int i,float x,float y){
     float iz=a.z+(b.z-a.z)*x+(d.z-a.z)*y;
     if(iz>v.hits[i].inv)v.hits[i]={iz,x*b.z,y*d.z,id};
    });
   };
   for(int y=0;y<ny;y++)for(int x=0;x<nx;x++){
    int A=y*(nx+1)+x,B=A+nx+1,id=-2-2*(offset+y*nx+x);
    tri(A,A+1,B,id);tri(B,A+1,B+1,id-1);
   }
  }
 }
 V shade(FaceRef ref,float sec,const Held&pose,const Shadows*cast){
  int id=-2-ref.k,cell=id>>1,j=mesh[cell];
  const auto&m=w.meshes[j];
  int k=cell-start[j],i0=k+k/m.nx,i2=i0+m.nx+1;
  const auto&A=m.v[id&1?i2:i0];const auto&B=m.v[i0+1];const auto&C=m.v[i2+(id&1)];
  float v=ref.u/ref.inv,t=ref.v/ref.inv,u=1-v-t;
  Relic::Fragment q;
  q.p=A.p*u+B.p*v+C.p*t;q.n=A.n*u+B.n*v+C.n*t;
  q.col=A.color*u+B.color*v+C.color*t;
  q.ao=A.ao*u+B.ao*v+C.ao*t;
  q.spec=A.luster*u+B.luster*v+C.luster*t;
  q.sky=A.rt.sky*u+B.rt.sky*v+C.rt.sky*t;
  q.sun=A.rt.sun*u+B.rt.sun*v+C.rt.sun*t;
  q.vis=A.rt.visible*u+B.rt.visible*v+C.rt.visible*t;
  q.clean=A.rt.open*u+B.rt.open*v+C.rt.open*t;
  q.mat=m.mat;q.dep=1000/ref.inv;
  float clock=sat((sec+7.5f)*24/179);
  float ev=1.33f-.22f*ss(-.1f,1.15f,clock);
  float shade=1;
  // Close contact shadows cover the lip and the two thumb pads. Interior
  // bounce lighting already includes the occlusion of every slip of paper.
  if(cast&&abs(q.p.x)>44.f&&q.p.z>22.5f){
   V pt=pose.at(vec(q.p));
   V n=unit(pose.vec(q.n.x,q.n.y,q.n.z));
   if(dot(n,pose.tz)<0)n=-n;
   float cover=.26f*(1-cast->light(pt,n))+.45f*(1-cast->ao(pt,n,.012f));
   shade=1-cover*ss(44,60,abs(q.p.x))*ss(22.5f,29.f,q.p.z);
  }
  V radiance=vec(w.shade(q,clock,0,0))*(ev*shade);
  V film{Relic::film(radiance.x),Relic::film(radiance.y),Relic::film(radiance.z)};
  return film*mix(white,V{.645f,.793f,.911f},ss(.43f,3.14f,sec));
 }
};

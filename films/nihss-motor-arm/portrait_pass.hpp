#pragma once
#include "scene.hpp"
// The separate portrait pass is rendered from the Paris meshes in the
// same fixed view. Cache a lattice of real 3D poses and eyelid positions.
// Sample neighboring exposures in premultiplied color, without 2D warps.
struct Portrait {
 vector<Pixels> poses;
 Portrait(bool still):poses(85){
  for(int i=0;i<85;i++){
   if(still&&i!=8)continue;
   char path[64];sprintf_s(path,"build/face%d.raw",i);
   FILE* f=nullptr;fopen_s(&f,path,"rb");poses[i].resize(768*768);
   if(!f||fread(poses[i].data(),4,768*768,f)!=768*768){fprintf(stderr,"Missing %s\n",path);exit(4);}fclose(f);
  }
 }
 void draw(Scene& g,double t,V origin,bool still){
  V o=g.cam.project(origin);
  double a=8+4.5*sin(t*1.14)+2.7*cos(t*2.06+.41);
  double b=0;
  for(double tc:{2.78,7.59,12.12,16.39,19.28}){
   double dt=t-tc;
   b+=4*bell(dt/(dt<0?.058:.093));
  }
  if(still){a=8;b=0;}
  int ia=int(a),ib=min(int(b),3);
  double wa=a-ia,wb=b-ib;
  double scale=g.cam.f/o.z*.000489;
  auto& v=g.buf;
  for(int y=max(0,int(o.y-scale*485));y<min(H,int(o.y+scale*164));y++)
   for(int x=max(0,int(o.x-scale*240));x<min(W,int(o.x+scale*342));x++){
    double u=(x-o.x)/scale+339,vv=(y-o.y)/scale+528;
    int k=int(vv)*768+int(u);
    if(u<1||u>765||vv<1||vv>765)continue;
    int i=y*W+x;
    V c{};double alpha=0;double fu=u-int(u),fv=vv-int(vv);
    for(int j:{0,1})for(int d:{0,1}){
     double w=(j?wb:1-wb)*(d?wa:1-wa);
     if(w<.0001)continue;
     auto& q=poses[(ib+j)*17+ia+d];
     for(int r:{0,1,768,769}){
      double k0=w*(r%2?fu:1-fu)*(r>1?fv:1-fv);
      Pixel m=q[k+r];alpha+=(m>>24)*(k0/255.);
      c=c+color(m)*k0;
     }
    }
    if(alpha<.003)continue;
    if(g.z[i]<o.z-.136)continue;
    V under=color(g.z[i]==10?g.bg[i]:v[i]);
    v[i]=rgb(c*1.13+under*(1-alpha)+V{2,4,5}*alpha);
    g.z[i]=float(o.z-.04);g.cloth[i]=3;
   }
 }
};

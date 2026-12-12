#define main stamp
#include "../keepsakes/keepsakes.cpp"
#undef main
#include "pose.h"

int main(){
 World world;world.buildTin();Depth bed;
 bed.setup({0,0,1},4608,2880,151.f,{0,0,0});
 vector<Surface*> shell;
 for(auto&m:world.meshes){
   if((m.mat==LINER&&m.nx>200)||m.mat==THREAD||(m.mat==LABEL&&m.ny>100))world.raster<true>(m,bed);
   if(m.mat==SHELL&&m.v.size()>1000)shell.push_back(&m);
 }
 if(shell.size()!=12)return 1;
 for(int o=0;o<2;o++){
  vector<V> rim,all;double total=0,cx=0,cy=0,cz=0;
  for(int g=0;g<6;g++){
   const auto &m=*shell[6*o+g];
   for(auto&v:m.v){if(v.p.z<8)rim.push_back(v.p);all.push_back(v.p);}
   for(int y=0;y<m.ny;y++)for(int x=0;x<m.nx;x++){
     int a=y*(m.nx+1)+x,b=a+m.nx+1;
     auto add=[&](V p,V q,V r){double area=(q-p).cross(r-p).len();V c=(p+q+r)/3.f;
      total+=area;cx+=c.x*area;cy+=c.y*area;cz+=c.z*area;};
     add(m.v[a].p,m.v[a+1].p,m.v[b].p);add(m.v[b].p,m.v[a+1].p,m.v[b+1].p);
   }
  }
  V center(cx/total,cy/total,cz/total);
  auto distance=[&](V p){
   V b=bed.project(p);int i=int(b.x),j=int(b.y);
   float u=b.x-i,v=b.y-j;
   const float *q=bed.d.data()+i+bed.w*j;
   float top=mix(mix(q[0],q[1],u),mix(q[bed.w],q[bed.w+1],u),v);
   return p.z-top;
  };
  auto height=[&](float a,float b,const auto& contact){
   Tilt t(center,a,b,0);
   float h=-10.f;
   for(auto p:contact)h=max(h,-distance(t.transform(p)));
   return h;
  };
  float a=0,b=0,h=height(a,b,rim);
  for(float step=.044f;step>.00001f;step*=.5f){
    for(int round=0;round<6;round++){
     float bestA=a,bestB=b;
     for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++)if(i||j){
      float da=a+i*step,db=b+j*step;
      float d=height(da,db,rim);
      if(d<h-1e-6f){h=d;bestA=da;bestB=db;}
     }
     if(bestA==a&&bestB==b)break;
     a=bestA;b=bestB;
    }
  }
  h=height(a,b,all);
  printf("Tilt(V(%.9ff,%.9ff,%.9ff), %.9ff, %.9ff, %.9ff),\n",center.x,center.y,center.z,a,b,h+.004f);
  Tilt t(center,a,b,h+.004f);vector<V> pads;float minimum=1e6;
  vector<float> gaps;
  for(auto p:all){
    V u=t.transform(p);float d=distance(u);gaps.push_back(d);minimum=min(minimum,d);
    if(d<.05f){
     bool used=false;for(auto q:pads)if((u-q).len()<2.5f)used=true;
     if(!used)pads.push_back(u);
    }
  }
  sort(gaps.begin(),gaps.end());
  printf("Contact at %.4f mm, %zu supports within 0.05 mm, one percent %.3f mm\n",minimum,pads.size(),gaps[gaps.size()/100]);
  for(auto u:pads)printf("    (%.3f, %.3f, %.3f)\n",u.x,u.y,u.z);
 }
}

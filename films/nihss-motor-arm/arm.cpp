#include "room.hpp"
#include "portrait_pass.hpp"
#include "actor.hpp"
#include <thread>
#include <array>
#include <memory>
void shot(const Jersey& jacket,const Skin& skinMesh,Scene& g,Portrait& face,int s,int n,bool still){
 int pattern=s<0;
 double t=n/30.;
 g.clear();
 body(g,jacket,s,t,pattern);
 face.draw(g,t+10*pattern,{0,1.151+breathing(t),.007},still);
 limb(g,skinMesh,-s,false,t,0);
 limb(g,skinMesh,s,true,t,pattern);
 g.finish(n);
}
int main(int argc,char**argv){
 Init init; Skin skinMesh;
 bool still=argc>1;
 Pixels back=room();
 Portrait face(still);
 if(still){
  for(int s:{1,-1}){
  Jersey jacket(s);
   Scene g(s,false);g.bg=back;
   shot(jacket,skinMesh,g,face,s,s==1?0:299,true);
   savePNG(s==1?L"left.png":L"right.png",g.out,W,H);
  }
  return 0;
 }
 Video video(L"NIHSS_Motor_Arm.mp4",W,H);
 FILE* csv;fopen_s(&csv,"NIHSS_Motor_Arm.csv","w");
 fprintf(csv,"frame,item,t_s,joint,x_m,y_m,z_m,x_px,y_px\n");
 for(int s:{1,-1}){
  Jersey jacket(s);
  constexpr int N=3;
  array<unique_ptr<Scene>,N> views;
  for(auto& v:views){v=make_unique<Scene>(s,false);v->bg=back;}
  for(int i=0;i<300;i+=N){
   array<thread,N> workers;
   for(int j=0;j<N;j++)workers[j]=thread([&,j](){shot(jacket,skinMesh,*views[j],face,s,i+j,false);});
   for(int j=0;j<N;j++){
    workers[j].join();
    auto& scene=*views[j];
    video.push(scene.out);
    int f=i+j;
    if(s<0&&f==179)savePNG(L"NIHSS_Motor_Arm.png",scene.out,W,H);
    Pose p=armAt(s,true,f/30.,s<0);int k=0;
    for(V v:{p.S,p.E,p.R}){
     V q=scene.cam.project(v);
     const char* names[]={"shoulder","elbow","wrist"};
     fprintf(csv,"%d,5%c,%.6f,%s,%.8f,%.8f,%.8f,%.3f,%.3f\n",f+(s<0?300:0),s<0?'b':'a',f/30.,names[k++],v.x,v.y,v.z,q.x,q.y);
    }
   }
   if(i%30==0){fprintf(stderr,"%d %d\n",s,i);fflush(stderr);}
  }
 }
 fclose(csv);
}

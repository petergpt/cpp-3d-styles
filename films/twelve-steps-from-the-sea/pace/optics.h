#pragma once
// The lens follows the walk, leaving room for the delayed heel to peel off.
// It is evaluated at both ends of each individual exposure interval.
float tracking(RayCam&camera,int w,int h,float f,float jx=0,float jy=0){
 // Coast into the walk after the weight shift. The view keeps moving
 // through the landings, independently of each passing shoe.
 constexpr Key track[]={{-8,-.070f,0},{0,-.072f,-.0003f},{10,-.075f,0},
   {15,-.071f,.0018f},{20,-.053f,.0054f},{26,-.009f,.0082f},
   {32,.033f,.0068f},{39,.095f,.0104f},{54,.254f,.0112f},
   {74,.491f,.0126f},{93,.737f,.01318f},{111,.990f,.0142f},{129,1.231f,.0135f}};
 float targetX=curve(f,track);
 float cam=targetX-.052f+.024f*sm(27,74,f);
 float arc=sm(-8.f,128.f,f);
 V target{targetX,0,.075f+.035f*arc};
 float yaw=-.347f+.556f*arc;
 float length=.994f+.123f*arc;
 V from=target+V(-sinf(yaw)*length,-cosf(yaw)*length,.243f-.167f*arc);
 camera.setup(w,h,from,target,1.32f+.083f*arc,-.014f+.023f*arc,jx,jy);
 return cam;
}
struct ShutterPath {
 V origin,axis,start,change;
 void span(V a,V b,V p,V q){
  origin=(a+p)*.5f;axis=(b+q)*.5f-origin;axis.z=0;
  axis=axis/max(.01f,dist2(axis));
  start=p-a;change=q-b-start;
  start.z=0;change.z=0;
 }
 V travel(float x,float y)const{
  return start+change*clamp((x-origin.x)*axis.x+(y-origin.y)*axis.y,-.19f,1.19f);
 }
};
struct Shutter{
 ShutterPath group[7];
 RayCam before,after;
 float city=0;
 Shutter(int w,int h,float frame,float interval){
  float t0=frame-interval*.5f,t1=frame+interval*.5f;
  float a=tracking(before,w,h,t0),b=tracking(after,w,h,t1);
  city=(a-b)*w*.61f;
  Balance early(t0),late(t1);
  for(int near=0;near<2;near++){
   Foot a(t0,near),b(t1,near);
   V h0=a.p(-89,-18,45),h1=b.p(-89,-18,45);
   V t0=a.p(101,-13,31),t1=b.p(101,-13,31);
   group[near+1].span(before.project(h0),before.project(t0),after.project(h1),after.project(t1));
   group[near+3].span(before.project(a.ankle()),before.project(early.joint(a)),
                      after.project(b.ankle()),after.project(late.joint(b)));
   h0.z*=-1;h1.z*=-1;t0.z*=-1;t1.z*=-1;
   group[near+5].span(before.project(h0),before.project(t0),after.project(h1),after.project(t1));
  }
 }
 V floorPath(V p)const{
  V v=after.project(p)-before.project(p);v.z=0;
  return mix(v,V(city,0,0),sm(.74f,2.3f,p.y));
 }
 // Sweep a narrow band past the nearer silhouette. This lets the
 // background receive the same continuous exposure as the crossing shoe.
 void extend(int W,int H,const vector<float>&z,const vector<uint8_t>&tags,vector<uint8_t>&swept)const{
  for(int y=1;y<H-1;y++)for(int x=1,k=y*W+1;x<W-1;x++,k++){
   int m=tags[k];
   if(!m||m>=5)continue;
   if(tags[k-1]==m&&tags[k+1]==m&&tags[k-W]==m&&tags[k+W]==m)continue;
   V v=group[m].travel(x,y);
   int count=int(ceilf(.50f*max(abs(v.x),abs(v.y))));
   if(count<1)continue;
   V step=v*(.5f/count);
   for(int t:{-1,1})for(int l=1;l<=count;l++){
    int u=x+int(roundf(step.x*t*l)),r=y+int(roundf(step.y*t*l));
    if(unsigned(u)>=W||unsigned(r)>=H)break;
    int idx=r*W+u;
    if(z[idx]>z[k]+.008f)swept[idx]=m;
   }
  }
 }
};

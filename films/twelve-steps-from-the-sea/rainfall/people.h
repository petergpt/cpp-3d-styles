#pragma once
#include "geometry.h"
// The walkers share their gait and fabric patterns with the street scene.
void Passage::shoe(const Walker&a,V heel,V toe,int foot){
  float model=rnd(7011+a.id),scale=.85f+.26f*rnd(502+a.id);
  V mid=project(heel);
  if(mid.x<-.36f*fl/mid.z||mid.x>W+.36f*fl/mid.z||mid.y<-.36f*fl/mid.z||mid.y>H+.36f*fl/mid.z)return;
  V axis=unit(toe-heel),side=unit(cross({0,0,1},axis)),up=cross(axis,side);
  V upper=model<.24f?V(.174,.102,.067):model<.36f?V(.18,.192,.181):V(.062,.078,.089);
  upper*=.68f+.63f*rnd(3167+a.id);
  V welt=model<.24f?V(.109,.073,.045):model<.36f?V(.324,.312,.275):V(.036,.041,.048);
  static constexpr float v[10]={-.26f,-.22f,-.11f,.14f,.43f,.72f,.93f,1.095f,1.18f,1.224f};
  static constexpr float width[10]={0,.028f,.044f,.046f,.043f,.054f,.056f,.048f,.032f,0};
  static constexpr float rise[10]={.012f,.031f,.048f,.05f,.039f,.025f,.019f,.012f,.004f,-.002f};
  auto fs=[&](V uv,V N,int x,int y,float z){
   float u=uv.x,v=uv.y;
   float l=.54f+.45f*N.z+.28f*N.y-.19f*N.x;
   float piping=sm(.88f,.997f,abs(u));
   float band=sm(.48f,.66f,v)*sm(.81f,.692f,v);
   float lace=gauss((v-.66f)*126.f)+gauss((v-.564f)*109.f)+gauss((v-.468f)*114.f);
   float toeCap=sm(.78f,.84f,v);
   float sheen=glow((u-.57f)*6.f)*(.31f+.35f*toeCap);
   V color=upper*(l*(1.f-.41f*band-.23f*gauss((v-.82f)*67.f)));
   color+=V(.069,.081,.087)*(lace*sm(.72f,.31f,abs(u)));
   color+=V(.207,.23,.243)*(sheen+.24f*toeCap*glow((u+.36f)*5.3f));
   return mix(color,welt*(.94f+.26f*abs(u)),piping);
  };
  unsigned rowIndex[2][9];
  for(int j=0;j<10;j++){
   float t=v[j],r=width[j]*scale;
   if(model>.64f)r*=1.f-.17f*sm(.78f,1.2f,t);
   V c=heel+(toe-heel)*t+side*(.009f*float(foot)*a.dir*sm(.77f,1.22f,t));
   auto row=rowIndex[j&1],old=rowIndex[1-(j&1)];
   for(int k=0;k<=8;k++){
    float across=k*.25f-1.f,w=sqrtf(max(0.f,1.f-sq(across)));
    V p=c+side*(across*r)+up*((rise[j]+.042f)*w-.045f);
    V n=side*across+up*w;row[k]=vertex(p,n,fs(V(across,t,0),n,0,0,0),.134f);
    if(j&&k)quad(old[k-1],old[k],row[k-1],row[k]);
   }
  }
 }
void Passage::body(const Walker&a){
  V b=a.base;float phase=a.phase;
  V torso=a.head-V(a.dir*.022f,0,.176f),hips=b+V(0,.019f*sinf(phase),.885f+a.bob);
  float f=.73f+.48f*rnd(a.id+57);
  V coat=(a.lead?V(.089,.16,.16):V(.091,.111,.121)*f);
  V leg=V(.062,.080,.086)*f;
  float cut=.78f+.31f*rnd(a.id+994);
  if(a.id%15==4)leg=V(.197,.163,.135);
  for(int h:{-1,1}){
   // The planted shoe travels backwards relative to the pelvis at ground
   // speed, then flexes at the toe, clears the wet road and lands heel first.
   float fp=fract(phase/tau+(h>0?0.f:.5f));
   float swing=sm(0.f,.19f,fp)*sm(.5f,.19f,fp);
   float reach=fp<.5f?2*ease(fp*2)-1.f:3.f-4.f*fp;
   float pitch=sm(.30f,.47f,fp)*sm(.64f,.50f,fp);
   V heel=b+V(a.dir*(reach*a.stride-.056f),(.104f-.018f*swing)*h,.057f+.119f*swing);
   V hip=hips+V(0.f,h*.095f,0),knee=mix(heel,hip,.53f)+V((.047f+.124f*swing)*a.dir,0,.018f);
   float stepLen=.162f+.033f*rnd(a.id+812);
   V toe=heel+V(a.dir*(stepLen-.016f*swing),(.012f+.026f*rnd(a.id+486))*h,-.002f-.082f*swing+.028f*pitch);
   V cuff=heel+V(-.003f*a.dir,0,.09f+.028f*rnd(a.id+584));
   capsule(hip,knee,.105f*cut,.075f*cut,leg,.018f);
   capsule(knee,cuff,.077f*cut,.058f*cut,leg,.012f);
   capsule(heel,cuff,.038f,.042f,leg*.64f,.012f);
   capsule(cuff,cuff+V(0,0,.019f),.061f*cut,.063f*cut,leg*.83f,.019f);
   shoe(a,heel,toe,h);
   V elbow=mix(hip,torso,.54f)+V(.03f*a.dir,.178f*h,0),shoulder=torso+V(0,h*.165f,0);
   capsule(shoulder,elbow,.104f,.075f,coat);
   if(h==1) capsule(elbow,a.tip-a.n*.74f,.077f,.044f,coat);
   else capsule(elbow,hip+V(-.139f*reach*a.dir,.143f*h,-.045f),.073f,.043f,coat);
  }
  capsule(hips,torso,.198f,.216f,coat);
  capsule(torso,a.head,.116f,.118f,a.lead?V(.36,.39,.39):V(.065,.071,.072));
  capsule(a.tip-a.n*.827f,a.tip,.007f,.005f,V(.22,.25,.265));
 }
void Passage::canopy(const Walker&a){
 V at=project(a.tip);
 float rad=a.rb*fl/at.z;
 float model=rnd(a.id*431+12);
 int segs=a.lead?8:(model<.15f?6:model<.74f?8:model<.93f?10:12);
 float du=tau/segs;
 int S=std::clamp(int(rad/13.f),8,27),T=std::clamp(int(rad/12.f),11,35);
 float height=a.lead?.556f:.346f+.227f*rnd(a.id*77);
 float tension=(a.lead?.81f:.64f+.69f*rnd(a.id*711))*(8.f/segs);
 float roughness=(a.lead?.81f:.53f+.63f*rnd(a.id+17))*(1.f-.19f*a.age);
 float fp=a.rb/rad,detail=sm(52.f,205.f,rad),finer=sm(189.f,602.f,rad);
 struct Rib{float length,tilt,bend,flex;};
 Rib rib[13];
 for(int i=0;i<segs;i++){
  int r=i*139+a.id*529;
  float gust=a.gust*sinf(a.yaw+i*du-.24f);
  rib[i]={.013f*signedrnd(r)+.004f*gust,.021f*signedrnd(r+7),
          (.019f+.018f*a.age)*signedrnd(r+29)-.013f*gust,
          .006f*signedrnd(r+99)+.003f*gust};
 }
 rib[segs]=rib[0];
 for(int seg=0;seg<segs;seg++){
  unsigned key=a.id*911u+seg*431u;
  float seed=rnd(key+3),skew=signedrnd(key+13),pack=rnd(key+53);
  float bias=1+.042f*signedrnd(key+33);
  float phi=a.yaw+du*(seg+.5f);
  V side=a.v*cosf(phi)+a.w*sinf(phi);
  V across=cross(a.n,side);
  float breath=(.38f+.62f*seed)*a.gust*(side.y-.35f*side.x);
  float flutter=.006f*sinf(s*5.7f+phi+a.id)+.009f*breath;
  float sag=(.028f+.013f*seed+.007f*breath)*tension;
  float pull=(.077f+.015f*skew+.012f*a.age)*(8.f/segs)*(8.f/segs);
  bool dipped=a.lead?seg==2:(a.id%segs==seg&&a.age>.51f);
  bool crushed=a.lead?(seg==2||seg==5||seg==0):seed>.66f;
  if(dipped)pull+=.019f;
  float ribPhase=seed*tau;
  auto shape=[&](float u,float v){
   float bulge=4.f*u*(1-u),v2=v*v;
   auto &l=rib[seg],&r=rib[seg+1];
   float th=a.yaw+du*(seg+u)+mix(l.tilt,r.tilt,u)*v;
   float curtain=sm(.64f,1.f,v);
   float pleat=sinf((3.9f+pack*1.8f)*pi*u+ribPhase+v*2.49f);
   float loose=bulge*curtain*(flutter+.0091f*pleat+.0036f*sinf(u*26.f-v*3.f+phi));
   if(dipped)loose+=.071f*curtain*bulge*gauss((u-.64f)*4.3f);
   if(crushed){
    float q=u-.52f+.115f*v-.033f*skew;
    loose+=(.014f*gauss(13.f*q)-.0076f*gauss(10.f*(q+.094f)))*v*bulge*sm(.12f,.68f,v);
   }
   float bend=mix(l.bend,r.bend,u),flex=mix(l.flex,r.flex,u);
   float basin=sag*v2*bulge*(1.f+.32f*skew*(u-.5f)-.38f*curtain);
   float hgt=-a.rb*(v*.026f+v2*(height+bend+.064f*v2)+basin+loose+flex*sinf(v*pi));
   float radius=a.rb*v*(1.f+mix(l.length,r.length,u)*v-pull*bulge*v2-.43f*loose);
   return a.tip+(a.v*cosf(th)+a.w*sinf(th))*radius+a.n*hgt;
  };

  unsigned mat=cloth.size();
  cloth.push_back({P4(a.color,a.rb),P4(side,du),P4(across,fp),
                   P4(seed,skew,pack,bias),P4(a.age,roughness,detail,finer),
                   P4(dipped,crushed,a.lead,a.pattern),P4(a.id,seg,segs,rad)});
  // Short ballistic jets scatter in the local surface normal at a strike.
  // Each impact has a position on these panels even as the wrist turns.
  if(rad>25.f)for(int j=0;j<2;j++){
   unsigned q=key*1439+j*3923;
   float rate=4.7f+1.2f*rnd(q+7),clock=s*rate+rnd(q+59);
   float delta=fract(clock)/rate;
   unsigned serial=q+int(floorf(clock))*39193u;
   if(delta>.128f||rnd(serial+94)>.72f)continue;
   float u=.05f+.9f*rnd(serial),v=.14f+.84f*sqrtf(rnd(serial+53));
   V surf=shape(u,v);
   V n=unit(cross(shape(u,v+.002f)-surf,shape(u+.002f,v)-surf));
   spray(surf+n*.0012f,n,delta,serial,.51f+.57f*rnd(serial+68));
  }
  unsigned rows[2][30];
  for(int j=0;j<=T;j++){
   float v=max(.00006f,j/float(T));
   unsigned* row=rows[j&1],*old=rows[1-(j&1)];
   for(int i=0;i<=S;i++){
    float u=i/float(S);
    V p=shape(u,v);
    V tu=shape(min(1.f,u+.002f),v)-shape(max(0.f,u-.002f),v);
    V tv=shape(u,v+.002f)-shape(u,max(0.f,v-.002f));
    V normal=unit(cross(tv,tu));
    row[i]=vertex(p,normal,V(u,v,0));
    if(j&&i){
     quad(old[i-1],old[i],row[i-1],row[i],mat);
    }
   }
  }
  V tip=shape(0,1),direction=unit(tip-shape(0,.977f)),pin=tip+direction*.012f;
  V brass=V(.47,.356,.21)*(.67f+.49f*pack);
  capsule(tip-direction*.009f,pin,.0044f,.003f,brass,V(.34,.32,.22));
  beadAt(pin,.0035f,brass,.82f);
  float drop=fract(s*(.67f+.64f*seed)+pack);
  if(rad>100.f&&drop>.43f){
   float fall=max(0.f,drop-.83f);
   V bottom=pin+V(-fall*.097f,fall*.061f,-.003f-4.57f*fall*fall);
   beadAt(bottom,.0029f*sm(.43f,.84f,drop),V(.31,.38,.39),.78f);
  }
 }
 // A blackened wood cap over an oxidised brass washer, with a narrow pin.
 V t=a.tip;
 beadAt(t+a.n*.002f,.0182f,V(.284,.198,.117),.93f);
 beadAt(t+a.n*.011f,.0141f,V(.153,.137,.119),.92f);
 capsule(t+a.n*.012f,t+a.n*.035f,.0083f,.0046f,V(.101,.093,.087),V(.16,.16,.14));
 capsule(t+a.n*.035f,t+a.n*.040f,.0052f,.0047f,V(.43,.33,.215),V(.28,.21,.15));
 beadAt(t+a.n*.040f,.0046f,V(.253,.21,.165),.83f);
}

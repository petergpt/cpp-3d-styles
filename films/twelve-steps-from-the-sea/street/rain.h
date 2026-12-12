#pragma once
#include "cinema.h"
struct Walker {
 int id,pattern;
 float x,y,z,phase,rb,lean,roll,yaw,dir,bob,stride,gust,age;
 V color,base,head,tip,n,v,w;
 bool lead;
};
struct Crossing: Frame {
 vector<Walker> gang;
 int quality;
 float time,s,py,XH,YH,wetwidth;
 Crossing(int w,int h,float t,int q,float jx,float jy):Frame(w,h) {
  quality=q;time=t;s=t*7.25f;
  XH=-2.50f+s*.695f+.011f*sinf(s*8.3f);
  YH=-.20f+.049f*sinf(s*1.2f)+.018f*sinf(s*5.f);
  // A crane tracks a single passenger, then lets the other currents fill the shot.
  float hgt=(1.81f+9.18f*(.3f*t+.7f*ease(t*.96f)))*3.06f;
  float yaw=.35f+.27f*t;
  float atX=XH+.124f+.12f*sinf(t*pi*1.33f),atY=YH-.022f+.33f*ease(t);
  V target(atX,atY,1.94f-.4f*t);
  V arm(-sinf(yaw)*hgt*(.097f+.025f*ease(t)),-cosf(yaw)*hgt*(.097f+.025f*ease(t)),hgt);
  setup(w,h,target+arm,target,2.625f,-.065f+.085f*ease(t),jx,jy);
  py=widthWorld(0);wetwidth=py;
  walkers();
 }
 float widthWorld(float z)const{return (eye.z-z)/(fl*-F.z);}
 void addwalker(int id,int pattern,float x,float y,float dir,float gait,float rad,float stride,bool hero=false){
  Walker a{};
  a.id=id;a.pattern=pattern;a.lead=hero;a.x=x;a.y=y;a.dir=dir;
  a.phase=gait;
  float zvar=hero?.0f:(rnd(id+8)-.5f)*.36f;
  // Shoulders turn before the pole follows. The same gust reaches each traveller at
  // a different time. Phase offsets belong to the walker, not the frame.
  a.stride=stride;
  a.age=hero?.64f:rnd(328961+id*13);
  float linger=.27f+.38f*rnd(id+796),sway=sinf(gait-linger);
  float gustTime=s-.24f*x+.14f*y;
  a.gust=.58f*sinf(2.05f*gustTime-.67f)+.33f*sinf(.79f*gustTime+1.68f)+.17f*sinf(4.3f*gustTime);
  float wrist=.56f*sinf(1.52f*s+id*.72f)+.34f*sinf(.78f*s-id)+.10f*sinf(3.3f*s+id*.69f);
  float carry=hero?.048f:signedrnd(996+id)*.135f;
  float take=hero?.67f:.47f+.68f*rnd(id+419);
  a.rb=rad;a.bob=(.018f+.016f*rnd(id+414))*sq(sinf(gait-.35f));
  a.z=1.971f+zvar+a.bob+(hero?-.062f:.020f)+.013f*wrist;
  a.lean=.078f*dir+.021f*sway+.103f*signedrnd(id+99)-.064f*a.gust*take;
  a.roll=.046f*sinf(gait+.3f)+.058f*wrist+.177f*signedrnd(id+29)+.071f*a.gust*take;
  a.yaw=(hero?-.29f:tau*rnd(id+7))+.117f*wrist+.041f*sway+.041f*a.gust*take;
  a.base={x,y,0};
  a.tip={x+.087f*dir+.041f*wrist-.028f*a.gust*take,
         y+carry+sway*.038f+.014f*a.gust,a.z};
  a.n=unit({a.lean,a.roll,1});
  a.v=unit(cross({0,1,0},a.n));a.w=cross(a.n,a.v);
  a.head=a.tip-a.n*.36f-V(dir*.06f,0,0);
  static const V colours[]={{.108,.142,.173},{.157,.201,.241},{.135,.15,.164},{.067,.11,.139},{.095,.109,.127},{.091,.13,.148},{.178,.207,.245},{.237,.245,.251},{.08,.13,.163},{.23,.205,.181},{.229,.289,.296},{.24,.29,.36},{.143,.194,.23},{.362,.419,.459},{.437,.435,.372},{.136,.229,.253},{.186,.143,.16},{.254,.28,.262},{.116,.141,.148},{.07,.10,.13}};
  a.color=hero?V(.742,.051,.025):colours[min(19,int(rnd(id*133+2)*20))];
  if(!hero&&id%17==0)a.color={.66,.625,.523};
  if(!hero&&id%21==0)a.color={.285,.39,.4};
  if(!hero&&id%23==0)a.color={.315,.208,.165f};
  if(!hero)a.color*=.83f+.29f*rnd(id+713);
  gang.push_back(a);
 }
 void walkers(){
  addwalker(905,0,XH,YH,1,s*4.38f+.039f*sinf(s*2.6f),.526f,.249f,true);
  // Irregular groups travelling in loose files. Keep air around her.
  const float lanes[]={-4.79f,-3.63f,-2.50f,-1.34f,-.19f,.98f,2.13f,3.31f,4.46f};
  const int d[]={1,1,-1,-1,1,-1,-1,1,1};
  for(int l=0;l<9;l++){
   float v=(.98f+.31f*rnd(l*61+200))*d[l];
   float start=(l==4?6.5f:(rnd(l+111)*2.1f-1.1f));
   for(int j=-12;j<=12;j++){
    int id=500+l*67+j;
    float linger=.112f*sinf(.83f*s+id*.72f)+.051f*sinf(.47f*s+id*.89f);
    // A short hesitation in a few files closes the space behind one
    // person. Integrate the lost distance into both gait and travel.
    float hesitate=1.43f+3.86f*rnd(id*761);
    float lag=.065f*signedrnd(701+id)*(s-3.68f);
    if(rnd(1183+id)>.69f)
     lag-=.33f*sm(hesitate-.43f,hesitate+.48f,s)-.18f*sm(hesitate+.59f,hesitate+1.87f,s);
    linger+=lag*d[l];
    float x=start+j*(1.54f+.16f*rnd(841+l))+.48f*signedrnd(id+40)+v*(s-3.68f)+linger;
    if(l==4){
     x=XH+.065f*float(j)+(j>0?1.f:-1.f)*(.38f+abs(j)*1.57f)+.24f*signedrnd(id)+.075f*s+linger;
     if(!j)continue;
    } else if(rnd(id+1131)<.235f&&abs(j)>0)continue;
    float y=lanes[l]+.146f*sinf(id*.8f+.78f*s)+.17f*signedrnd(id);
    y+=.18f*sinf(.92f*l+.52f*x)+.11f*sinf(.77f*x-.43f*s+id);
    if(abs(x-XH)>10.5f)continue;
    float radius=.441f+.18f*rnd(id+999);
    if(rnd(id+911)>.935f)radius+=.053f;
    float speed=l==4?.77f:abs(v),cadence=4.79f+.92f*rnd(id)+.71f*(speed-.8f);
    float gait=s*cadence+id*.66f+linger*cadence*d[l]/speed;
    x+=.013f*sinf(2*gait);
    float style=rnd(id+9719);
    int pat=style<.057f?2:(style<.11f?1:(style<.204f?3:0));
    addwalker(id,pat,x,y,float(d[l]),gait,radius,.5f*pi*speed/cadence);
   }
  }
  // A passing pair gives a few centimetres of room to each other. Resolve a
  // broad buffer before the rims meet; the tracked passenger keeps her path.
  for(int it=0;it<5;it++)for(size_t i=0;i<gang.size();i++)for(size_t j=i+1;j<gang.size();j++){
   Walker &a=gang[i],&b=gang[j];
   V d=a.tip-b.tip;d.z=0;
   float reach=(a.rb+b.rb)*1.058f+.052f;
   if(abs(d.x)>reach*1.97f||abs(d.y)>reach)continue;
   float r=len(d);
   float give=(reach-r)*sm(0.f,.21f,reach-r);
   V delta=d*(give/max(.05f,r));
   if(a.dir!=b.dir){
    // Step to one side before an oncoming umbrella reaches arm's length.
    // Resolve the cross-flow laterally so a walker never fires forward
    // when a neighbouring rim releases pressure behind the shoulders.
    float buffer=sm(1.92f,.12f,abs(d.x)/reach);
    float away=max(0.f,reach-abs(d.y));
    float side=away*sm(0.f,.18f,away)*buffer;
    delta.y=copysignf(max(abs(delta.y),side),d.y);
    delta.x*=.09f;
   }
   auto move=[](Walker&w,V delta){
    w.x+=delta.x; w.y+=delta.y; w.base+=delta*.84f; w.tip+=delta; w.head+=delta*.84f;
   };
   if(!a.lead)move(a,delta*.42f);
   move(b,delta*(a.lead?-.89f:-.42f));
  }
 }
 // Angular sky port, hotel light boxes and brake lights seen in the wet surface.
 V reflected(float x,float y,float spread){
  float a=x*.75f-.23f*y,b=y+.24f*x;
  float violet=glow((a-.22f)*.84f)*(.62f+.38f*sinf(b*2.5f));
  V col=V(.118,.202,.244)*(.51f+1.f*sm(-3.4f,1.f,a)+.28f*violet);
  float f=glow((a+1.4f)/(.85f+spread))*(.63f+.27f*cosf(1.25f*b-.6f));
  col+=V(.221,.399,.445)*f;
  float w=.32f+spread*.31f;
  float hot=glow((a+2.98f)/w)*(.73f+.22f*cosf(2.7f*b-.6f));
  float bar=glow((a-2.94f)/(.26f+spread*.57f))*(.68f+.23f*cosf(2.5f*b));
  float neon=glow((a+1.92f)/(.22f+spread*.4f))*(.67f+.28f*cosf(3.5f*b));
  col+=V(1.72,.56,.116)*hot+V(.61,.91,.98)*bar+V(.863,.171,.03)*neon;
  // A passing vehicle sends a blade of warm light through the rain.
  float k=1.2f+.88f*sinf(.46f*s+.25f);
  float light=glow((a-4.59f+.19f*b)/.27f)*(glow((b+3.75f-s*.89f)*.91f)+.46f*glow((b-.25f-s*.89f)*.91f));
  col+=V(1.38f,.94f,.46f)*light*k;
  col*=1.f-.51f*sm(-.28f,.04f,cosf(.27f*b+.3f)*.98f+a*.17f-.82f);
  return col;
 }
 float splash(float x,float y,float freq,float rate,int seed){
  int u=floorf(x*freq),v=floorf(y*freq);
  float id=chash(u,v,seed),clock=id*31.3f+s*rate*(.73f+.57f*id),t=fract(clock);
  if(t>.82f)return 0;
  int drop=seed+int(floorf(clock))*23;
  float dx=fract(x*freq)-(.26f+.48f*chash(u,v,drop)),dy=fract(y*freq)-(.26f+.48f*chash(u,v,drop+47));
  float r=sqrtf(dx*dx+dy*dy),q=r-.31f*t;
  float ring=sm(.037f,.002f,abs(q))-.48f*sm(.054f,.004f,abs(q+.037f));
  return (1-t)*(ring*.85f+.11f*sm(.17f,0,r));
 }
 V road(V p,V d,float& smooth,float& mday){
  float x=p.x,y=p.y;
  float broad=fb(x*.86f,y*.86f,1231),moss=fb(x*6.9f,y*6.9f,182);
  float grain=d2(108*x,108*y,99)*(.52f+.48f*sm(.012f,.0024f,py));
  float salt=d2(x*354.f,y*354.f,71)*sm(.0069f,.0011f,py);
  float stones=fb(x*41,y*41,550);
  float pool=sm(-.19f,.099f,broad+.033f*sinf(1.2f*y+x)+moss*.258f);
  float sc=splash(x,y,3.1f,1.22f,27)+.74f*splash(x+.12f,y+.16f,5.f,1.5f,47);
  float film=pool*.83f+.13f;float a=sat(.70f-.55f*film+.25f*moss);
  // Asymmetric rain-induced wavelets pick up fractured city lights.
  float field=fb(x*5.2f+s*.06f,y*16.f-s*.18f,99),wav=d2(x*14.f+s*.22f,y*36.2f-s*.31f);
  float vx=field*.59f+wav*.23f+sc*.3f;
  float vy=fb(x*11.f,y*4.1f-s*.16f,8)*.68f;
  float grit=.94f*grain+.76f*stones+.27f*salt;
  float refr=mix(.21f,1.4f,a);
  V refl=reflected(x+vx+grit*refr,y+vy+grit*.85f,a);
  float broken=sat(.675f+.21f*film+.37f*grain+.22f*stones+.06f*salt);
  smooth=film;mday=lum(refl);
  float ash=.96f+.40f*broad+grit*.35f;
  V basalt=V(.028,.036,.043)*ash+refl*(broken*(.31f+.39f*film+.17f*field));
  basalt+=V(.77,.82,.89)*(max(0.f,grit-.385f)*(.46f-.23f*film))+V(.15,.19,.21)*(sc*(.68f+.52f*pool));
  // Worn Chinese-yellow road marking. Chips come in clusters around the paint boundary.
  float bend=x+.006f*broad+.008f*moss+.002f*grain+.0028f*sinf(y*7.f);
  float stripe=abs(fract(bend/.995f+.21f)-.5f)*.995f;
  float edge=.240f-stripe;
  float bound=3.38f-abs(y+.005f*grain+.011f*moss);
  float fade=sm(.58f,.22f,stones*.7f+grain*.46f+moss*.65f+.3f*salt);
  float erosion=sm(.15f,-.32f,stones*1.5f+moss+grain+.45f*salt)*.015f;
  float coat=sm(-py*.8f,py*.7f,min(edge,bound)-erosion*.97f);
  float roll=gauss((abs(x)-3.2f)*5.f);
  float tyre=fb(x*22.f+y*.83f,y*2.3f,212);
  float scuff=sm(.10f,.41f,tyre+.42f*stones+.21f*salt+.22f*moss)*(.54f+.42f*roll);
  float wear=sat(.70f-.21f*roll+.3f*moss+.16f*stones+.22f*grain-.14f*max(broad,0.f)-.66f*scuff);
  float crack=sm(.009f,0.f,abs(fb(x*.41f+3,y*.94f+3)*1.1f+.036f*stones+.006f*grain))*sm(-.05f,.23f,moss);
  V amber=V(.674,.50,.174)*(.79f+.21f*broad+.27f*moss+.095f*grit)+refl*.36f+V(.09,.12,.15)*sc;
  basalt=mix(basalt,amber,coat*fade*wear*(.88f-.55f*crack));
  basalt*=1-.38f*crack;
  float sweep=glow((x-.26f*y-2.1f+1.2f*s+vx*.47f+grit*refr*.59f)/.34f)*(.24f+.72f*film)*(.73f+.34f*grit);
  float reflection=glow((x-1.5f+.37f*y+grit*.39f)/.17f);
  basalt+=V(.43,.28,.14)*(sweep*sm(.1f,1.0f,s));
  basalt+=V(.07,.18,.18)*(reflection*pool);
  basalt*=.81f+.24f*sm(-.6f,.9f,x-.22f*y);
  return basalt;
 }
 void ground(){
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   if(Z[y*W+x]<1e5f)continue;
   V d=ray(x+.5f,y+.5f);float z=-eye.z/d.z;
   V p=eye+d*z;
   float smooth,light;
   C[y*W+x]=road(p,d,smooth,light);
  }
 }
 void shade(const Walker&a){
  // Occlusion underneath each canopy, then a shallow directional shadow.
  V ps=project(a.base);float u=fl/ps.z;
  int r=ceilf(u*1.55f),ax=max(0,int(ps.x-r)),bx=min(W-1,int(ps.x+r)),ay=max(0,int(ps.y-r)),by=min(H-1,int(ps.y+r));
  for(int y=ay;y<=by;y++)for(int x=ax;x<=bx;x++){
   if(Z[y*W+x]<1e5f)continue;
   V p=world(x+.5f,y+.5f,0)-a.base;
   float q=sq(p.x-a.dir*.055f)+sq(p.y+.055f);
   if(q>2.f)continue;
   float shade=.58f*expf(-q*.66f/sq(a.rb))+.31f*expf(-q*18.f);
   C[x+W*y]*=1.f-shade;
   float L=sq(p.x+.25f)+sq((p.y+.15f)*.63f);
   if(a.lead)C[x+y*W]+=V(.122,.008,.003)*expf(-3.f*L)*(.78f+.36f*d2(p.x*54,p.y*212));
  }
 }
 // A tapered shoe built on the walking axis. The top line, broad ball and
 // low, asymmetrical toe move with pitch. A wet welt outlines the sole.
 void shoe(const Walker&a,V heel,V toe,int foot){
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
  Vertex grid[2][9];
  for(int j=0;j<10;j++){
   float t=v[j],r=width[j]*scale;
   if(model>.64f)r*=1.f-.17f*sm(.78f,1.2f,t);
   V c=heel+(toe-heel)*t+side*(.009f*float(foot)*a.dir*sm(.77f,1.22f,t));
   auto row=grid[j&1],old=grid[1-(j&1)];
   for(int k=0;k<=8;k++){
    float across=k*.25f-1.f,w=sqrtf(max(0.f,1.f-sq(across)));
    V p=c+side*(across*r)+up*((rise[j]+.042f)*w-.045f);
    row[k]={project(p),side*across+up*w,V(across,t,0)};
    if(j&&k){tri(old[k-1],old[k],row[k-1],fs);tri(row[k-1],old[k],row[k],fs);}
   }
  }
 }
 void body(const Walker&a){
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
 void rack(){
  // The focus is on the red crown. Circle of confusion shrinks as the camera climbs.
  float strength=powf(1.f-sm(-.02f,.78f,time),2.2f);
  float radius=1.f+W*.0058f*strength;
  if(strength<.018f)return;
  int r=max(1,(int)floorf(radius));
  vector<V> in=C,tmp(W*H);
  for(int step=0;step<4;step++){
   int stride=(step&1)?W:1,outer=step&1?W:H,inner=step&1?H:W;
   float fac=1.f/(r*2+1);
   for(int q=0;q<outer;q++){
    int base=(step&1)?q:q*W; V sum;
    auto pt=[&](int i){return in[base+clamp(i,0,inner-1)*stride];};
    for(int x=-r;x<=r;x++)sum+=pt(x);
    for(int x=0;x<inner;x++){
      tmp[base+x*stride]=sum*fac;sum+=pt(x+r+1)-pt(x-r);
    }
   }
   in.swap(tmp);
  }
  float centreZ=project(gang.front().tip).z;
  for(int i=0;i<W*H;i++){
   float level=sm(.31f,1.12f,Z[i]-centreZ);
   C[i]=mix(C[i],in[i],level*min(1.f,strength*3.2f));
  }
 }
 void canopy(const Walker&a);
 void atmosphere();
 void paint(){
  // Shade only visible asphalt. The far depth sentinel is already fully
  // defocused at the beginning of this crane move.
  for(auto&a:gang)if(abs(a.x-XH)<9.f)body(a);
  for(auto&a:gang)canopy(a);
  ground();
  for(auto&a:gang)shade(a);
  rack();
  atmosphere();
 }
};

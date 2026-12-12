#pragma once
// Positions are in metres along the walk, with the brass strip at x=0.
// Footwear patterns use millimetres. All times are local picture frames.
constexpr int tap[]={31,54,74,93,111,129,147};
constexpr float stride=.2445f;
struct Key {float t,pos,speed;};
template<size_t N> float curve(float t,const Key (&k)[N]){
 if(t<=k[0].t)return k[0].pos;
 if(t>=k[N-1].t)return k[N-1].pos;
 size_t i=0;while(t>k[i+1].t)i++;
 float dt=k[i+1].t-k[i].t,u=(t-k[i].t)/dt;
 return mix(k[i].pos,k[i+1].pos,ease(u))+dt*u*(1-u)*((1-u)*k[i].speed-u*k[i+1].speed);
}
struct Step {
 float x,y,yaw,unload,off,drop,heel,peel,amplitude;
};
// First two rows are the two starting footprints. Each later stride has
// its own point of release, roll, clearance and load-acceptance time.
constexpr Step steps[]={
 {-.1550f,-.067f,-.115f,0,0,0,0,0,0},
 {-.1260f, .066f, .088f,0,0,0,0,0,0},
 { .1201f,-.060f,-.068f,  5.61f, 14.97f,2.58f,.064f,.098f,.0058f},
 { .3510f, .056f, .079f, 31.53f, 37.49f,3.09f,.084f,.157f,.0088f},
 { .6053f,-.062f,-.082f, 52.76f, 59.34f,2.87f,.097f,.171f,.0072f},
 { .8458f, .058f, .069f, 72.96f, 78.82f,2.66f,.077f,.155f,.0069f},
 {1.1003f,-.058f,-.071f, 91.67f, 98.09f,3.14f,.093f,.177f,.0084f},
 {1.3448f, .058f, .079f,108.04f,116.29f,2.94f,.089f,.248f,.0080f},
 {1.5893f,-.058f,-.069f,127.25f,134.12f,2.93f,.087f,.173f,.0082f}
};
const Step& anchor(int n){return steps[n+1];}
float xpos(int n){return anchor(n).x;}
float ypos(int n){return anchor(n).y;}
float azimuth(int n){return anchor(n).yaw;}
float loadTime(int n){return anchor(n).drop;}
float footOff(int n){return anchor(n).off;}
float heelAngle(int n){return anchor(n).heel;}
float roundLower(float a,float b,float width){
 if(width<.000001f)return min(a,b);
 return min(a,b)-.25f*width*sq(sat(1-abs(a-b)/width));
}

// A foot rolls on two separate patches. During stance the back of the
// heel and the metatarsals are measured against the plane of the paving.
// The path between contacts is carried by the ankle, with the toe trailing.
struct Foot {
 V c,X,Y,Z,flat,across;
 float lift,pitch,yaw,roll,bend,u,side,turn,pressure,settle,ankleLean;
 float heelHeight,ballHeight,toeHeight,squash;
 float bendCos,bendSin;
 int index;
 V p(float x,float y,float z)const{
  // Let the soft rubber forepart close its half millimetre of unloaded
  // clearance so it can share the ground with the raised heel block.
  z-=.505f*sm(-15.f,18.f,x)*sm(5.9f,.52f,z);
  z-=squash*sm(.52f,15.6f,z)*(.68f+.32f*sm(30.f,-65.f,x));
  float d=x-48.f;
  float a=sat((d+17.f)/34.f);
  float q=d>17.f?d:17.f*a*a;
  return c+(X*(x+(bendCos-1)*q-bendSin*a*z)+Y*y
             +Z*(z+bendSin*q+(bendCos-1)*a*z))*.001f;
 }
 Foot(float frame,bool left){
  side=left?-1.f:1.f;
  int n=left?1:2;
  while(n<=5&&frame>tap[n-1])n+=2;
  index=n;
  int prev=n-2;
  const Step &from=anchor(prev),&to=anchor(n);
  float land=tap[n-1],last=n>2?tap[n-3]:-56.f;
  u=sat((frame-to.off)/(land-to.off));
  float depart=sat((frame-to.unload)/(to.off-to.unload));
  float release=depart*depart*(1.54f-.54f*depart);
  // This rear rocker continues across the cut into the wider angle.
  if(n==6)release=sm(to.unload,to.off+1.39f,frame);
  float loading=sat((frame-last)/max(.1f,from.drop));
  float plant=sq(1-loading)*(1+1.64f*loading);
  float check=n==1?1.f:0.f;
  // The heel cushion takes the first impulse. Weight keeps the sole
  // compressed until the foot is unloaded again.
  float age=max(0.f,frame-last);
  pressure=sm(last+.07f,last+4.08f,frame)*(1-sm(to.unload-1.63f,to.off,frame));
  settle=sm(0.f,2.95f,age)*sm(9.1f,2.99f,age);
  squash=.94f*pressure+1.58f*(1-expf(-age*.878f))*expf(-age*.562f);
  // Near the strip, most of the doubt is a delay over the other leg.
  // Only the last few millimetres are taken back, close to the ground.
  constexpr Key reach[]={{0,0,0},{.135f,.041f,.659f},{.379f,.346f,1.78f},
    {.554f,.675f,1.77f},{.707f,.921f,1.22f},{.853f,1.0234f,0},{1,1,0}};
  constexpr Key pass[]={{0,0,0},{.134f,.061f,.894f},{.312f,.272f,1.381f},
    {.522f,.578f,1.432f},{.697f,.809f,1.126f},{.864f,.958f,.614f},{1,1,0}};
  float ph=u+(n==2?-.018f:n==3?.007f:n==4?-.0085f:.009f)*sq(sinf(pi*u));
  float carry=n==1?curve(u,reach):curve(ph,pass);
  float x=mix(from.x,to.x,carry);
  float transfer=sm(.024f,.954f,carry);
  turn=check*sm(.455f,.83f,u)*sm(1,.844f,u);
  // Rotation leads translation on release. The toe unfolds after leaving
  // the ground and passes the other shoe with only a little clearance.
  const Key push[]={{0,1,1.46f*(land-to.off)/(to.off-to.unload)},{.121f,1.227f,0},{.32f,.812f,-2.5f},
                        {.503f,.221f,-2.48f},{.653f,0,0},{1,0,0}};
  constexpr Key accept[]={{0,0,0},{.435f,0,0},{.645f,.364f,2.38f},
                         {.895f,1.071f,0},{1,1,-1.15f}};
  float raise=curve(ph,push);
  float drop=curve(ph,accept);
  if(n==1)drop+=.17f*sm(.34f,.663f,u)*sm(.999f,.717f,u);
  pitch=from.heel*plant-to.peel*release*raise+to.heel*drop;
  bend=max(0.f,-pitch)*(1-sm(.025f,.469f,ph));
  bendCos=cosf(bend);bendSin=sinf(bend);
  float rollOut=.0185f-.007f*check;
  float arc=sq(sinf(pi*u));
  yaw=mix(from.yaw,to.yaw,transfer)+side*((.021f+.013f*check)*arc-.025f*turn);
  roll=side*(.0107f*release*(1-sm(.06f,.51f,u))-.017f*plant
                -rollOut*sm(.48f,.927f,u)+.015f*arc+.0038f*turn);
  // End the first lateral tilt at the same angle used on heel contact.
  roll+=side*(rollOut-.017f)*sm(.82f,1.f,u);
  float lateral=mix(from.y,to.y,transfer)+side*(.0049f*arc+.0017f*turn);
  flat={cosf(yaw),sinf(yaw),0};across={-flat.y,flat.x,0};
  X=flat*cosf(pitch)+V(0,0,sinf(pitch));
  V normal=cross(X,across);Y=across*cosf(roll)+normal*sinf(roll);
  Z=cross(X,Y);
  float pivot=pitch<0?.048f:-.11733f;
  c=V(x,lateral,0)+flat*(pivot*(1-cosf(pitch)));
  float back=1.f,front=1.f,tip=1.f;
  // Measure the actual elastically bent outsole, including both edges.
  for(int i=0;i<32;i++){
   float a=tau*i/32.f,ca=cosf(a);
   float xx=-82.51f+34.82f*ca+3.6f*sm(.44f,.961f,ca);
   float yy=radius(xx)*.911f*clamp(sinf(a)*1.72f,-1.f,1.f)+side*symmetry(xx);
   back=min(back,p(xx,yy,.02f).z);
  }
  for(int i=0;i<=72;i++){
   float xx=-45.f+2.30f*i;
   float yy=radius(xx)*1.106f,m=side*symmetry(xx);
   float h=.53f+max(0.f,sole(xx)-10.7f);
   float z=min(p(xx,m+yy,h).z,p(xx,m-yy,h).z);
   if(xx>72.f)tip=min(tip,z);
   else front=min(front,z);
  }
  // The ground is a constraint during support. In flight blend the heel
  // and toe envelopes so the ankle does not snap as their heights cross.
  constexpr Key arch[]={{0,0,0},{.13f,.328f,3.46f},{.259f,.766f,2.04f},
   {.418f,.887f,-.63f},{.583f,.864f,-.31f},{.73f,.666f,-1.67f},
   {.862f,.371f,-3.11f},{.958f,.086f,-2.47f},{1,0,-1.61f}};
  float air=curve(u,arch)*to.amplitude;
  air*=1-.41f*turn;
  float blend=arc*(n==1?.0088f:.0173f);
  float support=roundLower(back,roundLower(front,tip,blend*.34f),blend);
  c.z=air-support+.000023f;
  heelHeight=back+c.z;ballHeight=front+c.z;toeHeight=tip+c.z;
  lift=min({heelHeight,ballHeight,toeHeight});
  ankleLean=sm(.021f,.196f,-pitch);
 }
 V ankle()const{return p(-64,0,76.2f);}
};

// Body travel continues through heel contact. The weight is still over the
// trailing leg as the heel arrives. The accepting knee then moves forward
// under the weight before the opposite shoe is free to move.
struct Balance {
 V hip[2];float phase;
 // Follow the pressure across the two contact patches, then onto the
 // opposite shoe. The quiet initial shift takes place with both feet down.
 static V pressureAt(float t){
  V pad={-.1558f-.0085f*sm(1,6,t)+.013f*sm(5,15,t)+.062f*sm(13,35,t),
         -.011f+.0671f*sm(4.51f,14.37f,t),0};
  for(int n=1;n<=7&&t>=tap[n-1];n++){
   const Step &s=anchor(n);
   float arrives=tap[n-1],age=t-arrives;
   float supportEnd=n<6?footOff(n+2):n==6?152.12f:169.77f;
   float exchange=n<7?footOff(n+1):152.12f;
   float u=sat(age/(supportEnd-arrives));
   float along=-.092f+.048f*sm(0,.283f,u)+.047f*sm(.19f,.823f,u)+.055f*sm(.585f,.998f,u);
   float cross=s.y+along*sinf(s.yaw)+(n&1?-1.f:1.f)*(.0072f-.0124f*sm(2,17,age));
   pad=mix(pad,V(s.x+along,cross,0),sm(arrives,exchange,t));
  }
  return pad;
 }
 // Smooth the centre of pressure over the response time of a pendulum
 // at hip height. Anticipation comes from the upcoming support, with no
 // camera position in the joint solve. This is shared timing with shot 13.
 static V balanceAt(float f){
  double x=0,y=0,wx=0,wy=0;
  for(int i=-43;i<=43;i++){
   V p=pressureAt(f+i);
   float a=expf(-abs(i)/7.11f),b=expf(-abs(i)/6.38f);
   x+=a*p.x;y+=b*p.y;wx+=a;wy+=b;
  }
  return V(x/wx,y/wy,0);
 }
 Balance(float f){
  int n=1;while(n<6&&f>=tap[n])n++;
  float t=(f-tap[n-1])/float(tap[n]-tap[n-1]);
  phase=pi*(n-1+max(0.f,t));
  V mass=balanceAt(f);
  float lead=sm(10,26,f)*cosf(phase-.184f);
  float x=mass.x-.055f-.0022f*lead;
  float sway=1.072f*mass.y-.0016f;
  float twist=.0102f*lead;
  float tilt=-.00223f*sway/.031f+.00105f*lead;
  // Stand tall enough to let the shin reach past the knee. The dip is
  // delayed until the incoming leg is already carrying the body.
  float z=.8371f-.0069f*sm(3,13,f)+.0088f*sm(13,23,f)-.0077f*sm(24,34,f);
  float compression=0;
  for(int heel:tap)compression+=gauss((f-heel-3.66f)*.293f);
  float mid=sq(sinf(phase-.31f));
  z=mix(z,.83365f+.0074f*mid-.00549f*compression,sm(29,37,f));
  Foot stance(f,false),near(f,true);
  for(int j=0;j<2;j++){
   float side=j?-1.f:1.f;
   hip[j]={x-side*twist,sway+side*.073f,side*tilt};
   V a=(j?near:stance).ankle();
   float d2=sq(a.x-hip[j].x)+sq(a.y-hip[j].y);
   float reach=a.z+sqrtf(max(.01f,sq(.7674f)-d2))-hip[j].z;
   z=roundLower(z,reach,.0048f);
  }
  hip[0].z+=z;hip[1].z+=z;
 }
 V joint(const Foot&foot)const{
  V h=hip[foot.side<0],to=foot.ankle()-h;
  float d=len(to);V line=to/d;
  V front=unit(V(1,.035f*foot.side,0)+foot.flat*.37f);
  V pole=unit(front-line*dot(front,line));
  constexpr float upper=.390f,lower=.380f;
  float along=(upper*upper-lower*lower+d*d)/(2*d);
  return h+line*along+pole*sqrtf(max(.00001f,upper*upper-along*along));
 }
};

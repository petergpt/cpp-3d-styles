#pragma once
#include "mesh.h"
#include "../units/hands/cuffs.hpp"
#include "../units/actionhead/performance.hpp"
namespace pk {
enum Joint {nose,head,neck,ls,rs,le,re,lw,rw,lh,rh,lhip,rhip,lk,rk,la,ra,lt,rt,lear,rear,leye,reye};
struct Pose{
 V p[48];
 V &operator[](int i){return p[i];} V &info(int i){return p[i+23];}
 float size(){return info(0).x;}
 bool live(){return info(0).y>.5f;}
};
#include "blocking.h"
#include "anatomy.h"
// Palette stops are exposure cues. A steep change at a camera cut must
// never pull a neighbouring long shot past its two authored colours.
template<size_t N> inline V pigment(float f,const Step(&k)[N]){
 if(f<=k[0].frame)return k[0].position;
 int i=1;while(i<N&&k[i].frame<f)++i;
 if(i==N)return k[N-1].position;
 return mix(k[i-1].position,k[i].position,ss(k[i-1].frame,k[i].frame,f));
}
struct Motion {
 std::array<Pose,554> M{};
 Motion(){for(int i=0;i<554;i++)M[i]=choreography(i);anatomy::conform(M);}
 Pose eval(int i,float shutter){
  if(shutter==0||!M[i].live())return M[i];int j=i+(shutter>0?1:-1);
  if(j<0||j>553||max(i,j)==107||max(i,j)==257||max(i,j)==335||max(i,j)==465||!M[j].live())return M[i];
  Pose out=M[i];for(int n=0;n<48;++n)out.p[n]=mix(M[i].p[n],M[j].p[n],abs(shutter));return out;
 }
};
struct Body {
 Raster& R;Pose pose;
 float f,scale;V sh,hp,ac,down,front,pa,pn,pd,key,blue,navy,skin;
 float portrait,exposure,near,base,distortion,shadow;
 int nAround,nAlong; bool big,manual,drawHands;
 Body(Raster& r,Pose pp,int frame,float dt=0):R(r),pose(pp){
  auto& p=pose;f=frame+dt;scale=max(.04f,p.size());
  sh=(p[ls]+p[rs])*.5f; hp=(p[lhip]+p[rhip])*.5f;
  down=unit(hp-sh,Y);ac=unit(p[ls]-p[rs],X);front=unit(cross(down,ac),F);ac=unit(cross(front,down),X);
  pa=unit(p[lhip]-p[rhip],ac);pn=unit(cross(down,pa),front);pd=unit(cross(pa,pn),down);
  float dyn=ss(90,98,f);
  portrait=1-dyn;
  if(f<90){
   float y=(p.info(8).y-p.info(7).y)/320;
   ac=unit({1,y,-.027f});down=unit({-y,1,.018f});front=unit(cross(down,ac));
   pa=unit({1,-.088f,-.035f});pd=unit({.02f,1,.02f});pn=unit(cross(pd,pa),F);
  }
  R.centre=sh;
  exposure=1; // Window light shifts on entering the stairwell and the cool stage.
  blue=pigment(f,{
   {0,{129,144,165}},{68,{130,145,165}},{83,{127,143,163}},{91,{124,140,161}},{102,{141,155,174}},{106,{134,148,167}},
   {117,{111,127,149}},{127,{118,132,152}},{147,{116,129,149}},{156,{110,124,142}},{165,{124,139,163}},{173,{129,142,167}},
   {185,{118,130,153}},{201,{107,120,142}},{230,{106,119,141}},{256,{111,125,146}},{257,{115,131,153}},{279,{115,129,151}},
   {298,{106,120,141}},{316,{108,123,143}},{334,{98,111,133}},{337,{88,99,117}},{350,{97,109,127}},{372,{97,109,126}},
   {391,{110,124,141}},{408,{124,139,154}},{426,{114,128,146}},{453,{108,123,147}},{464,{98,115,137}},{465,{93,111,131}},
   {476,{107,128,152}},{483,{100,119,145}},{516,{127,143,168}},{529,{123,138,163}},{553,{127,143,170}}
  });
  navy=pigment(f,{
   {0,{18,26,40}},{75,{18,26,39}},{92,{15,20,32}},{104,{19,26,37}},{117,{24,35,43}},{125,{10,24,32}},{141,{10,25,34}},
   {155,{14,31,40}},{171,{22,37,48}},{201,{24,32,39}},{241,{25,33,42}},{256,{27,36,45}},{257,{32,39,48}},
   {302,{30,38,47}},{334,{26,31,40}},{375,{29,33,37}},{412,{28,35,41}},{457,{29,40,53}},{465,{35,40,47}},
   {479,{29,38,50}},{483,{40,54,68}},{516,{46,54,66}},{553,{41,49,63}}
  });
  blue+=V{-3.f,-3.f,-2.f}*portrait;
  blue+=V{2.f,1.5f,2.f}*(f>=107&&f<=188);
  navy=clamp3(navy,11,71);skin=mix(V{165,115,95},V{153,116,103},ss(100,121,f));
  if(f>110&&f<464){skin=skin*.90f+grey*2;}
  if(f>=465)skin=skin+V{2,-3,0};
  if(f>=517)skin=V{143,103,95};
  if(f>=125&&f<=258){navy=navy*V{.91f,.96f,.995f};}
  key=unit(V{.86f,-.65f,-.49f});
  if(f>=170&&f<395)key=unit({-.9f,-.84f,-.8f});
  if(f>461)key=unit({.72f,-1,-.54f});
  big=(scale>.635);manual=(f<107||f>=521);drawHands=!manual;
  nAround=big?88:54;nAlong=big?110:76;
  if(f<92){nAround=144;nAlong=150;}
  shadow=1.f;
 }
 V detail(int j){return pose.info(j);}
 V joint(int j){return pose[j];}
 V at(float x,float y,float z=0){return sh+(ac*x+down*y+front*z)*scale;}
 V belt(float x,float y,float z){return hp+(pa*x+pd*y+pn*z)*scale;}
 V broad(float amount,float v=1.f){return V{1.05f,1.f,.955f}*(amount*v);}
 V cotton(V P,V N,float tension,float local=1.f){
  float k=dot(N,key),side=dot(N,ac);
  float bright=14.5f*k+8.f*pos(k)+3.4f*pos(-N.y)-6.f;
  bright+=portrait*(7.5f*std::clamp((P.x-sh.x)/(scale*115),-1.f,1.f)+5.f);
  float rim=ss(.35f,0.f,-N.z)*(6.f+9.f*pos(N.x))*ss(-.25f,.47f,k);
  float v=bright+rim+tension;
  v+=2.6f*(fb((P.x-sh.x)*.31f/scale,(P.y-sh.y)*.38f/scale)-.5f);
  // The sky source falls off under the arms and across the bowed front.
  if(f>=515)v+=6.1f*sat(-N.x)-3.f;
  return (blue+V{1.03f,1,.97f}*v)*local;
 }
 V denim(V P,V N,float lift=0.f,float fade=1.f){
  float k=dot(N,key);float l=k*4.8f+2.5f*pos(k)+lift+3.2f*ss(.40f,0.f,abs(N.z))-3.1f;
  return clamp3((navy+V{.74f,.87f,1.f}*l)*fade,5,110);
 }
 // Fold fields live in the pattern, so the yarn and crease shadows turn
 // with the cloth. Each ridge has a compressed toe and a softer light side.
 float relief(int kind,float u,float v,V /*p*/,float w=1){
  auto ridge=[](float d,float width){
   float r=d/width;return .75f*bell(r+.98f)-bell(r-.05f)+.22f*bell((r-1.55f)*.7f);
  };
  float side=kind&1?1.f:-1.f;
  float foam=(fb(115*u+kind*87,152*v)-.5f)*1.25f+.9f*(fb(42*u+kind*21,63*v)-.5f);
  if(kind<2){
   int j=kind?0:1;
   float pull=ss(.91f,-.23f,dot(unit(joint(le+j)-joint(ls+j),Y),down));
   float lift=ss(.71f,.12f,dot(unit(joint(lw+j)-joint(le+j)),down));
   float d=min(u,1-u),b=bell((d-.36f)/.29f);
   float str=side*(.019f+.031f*pull);
   float h=v-.027f*sinf(10.3f*u+side)-str*sinf(5*u+.91f);
   float t=0;
   // Radiating compression lines at sleeve head and armhole.
   for(int n=0;n<5;n++){
    float e=2.36f*n+.52f*side,warp=.05f*sinf(13*u+e)*d;
    float z=h-.30f-.11f*n+(.49f-d)*(.43f*n-.61f)+warp-.12f*pull-.035f*lift;
    t+=(5.4f+1.9f*cosf(e)+4*pull)*ridge(z,.014f+.006f*cosf(3*e))*b*bell((d-.39f)/(.22f-.022f*n));
   }
   // Vertical dropped folds and diagonal drag lines at the tuck.
   for(int n=0;n<6;n++){
    float e=2.11f*n+side*.47f;
    float a=u-.041f-n*.081f+.018f*sinf(v*9+e)-(.077f+.027f*sinf(e))*(1-v);
    t+=ridge(a,.015f+.006f*sinf(e))*(3.1f+1.9f*cosf(e))*ss(.23f,.88f,v);
   }
   t+=4.6f*ridge(h+.25f*d-.90f,.023f)*bell((d-.22f)/.21f);
   t+=5.4f*ridge(v-.954f+.016f*sinf(31*u+side),.012f);
   t+=2.6f*ridge(h+.08f*sinf(6*u)-.244f,.018f)*bell((d-.18f)/.185f);
   t+=3.f*ridge(d-.01f-.006f*cosf(15*v),.006f);
   return (foam+t)*w;
  }
  if(kind<4){
   int j=kind-2;
   float flex=ss(.91f,-.4f,dot(unit(pose[le+j]-pose[ls+j]),unit(pose[lw+j]-pose[le+j])));
   float a=tau*u, gather=bell((v-.51f)/.19f),t=0;
   for(int n=0;n<10;n++){
    float e=n*1.77f+side,dir=a+e;
    float d=v-(.18f+n*.081f)+(.068f+.022f*sinf(e))*cosf(a+e*.39f)+.019f*sinf(2*a+e);
    float amp=(.35f+.65f*ss(-1,1,sinf(dir)))*(4.5f+3*cosf(n*2.31f)+gather*flex*5);
    t+=amp*ridge(d,.012f+.005f*cosf(e));
   }
   t+=3.8f*ridge(v-.874f+.022f*sinf(a+.45f*side),.014f);
   return (foam+t*ss(1,.86f,v))*w;
  }
  float neck=sin(tau*(u-.5f));
  float t=-3.1f*bell((v-.64f-.054f*sinf(5*neck))/.019f)+1.8f*bell((v-.66f-.054f*sinf(5*neck))/.014f);
  t+=3.7f*ridge(v-.41f-.19f*neck*neck,.038f);
  return (foam+t)*w;
 }
 V hide(V N,float scale=1.f){
  float L=dot(N,key), H=pos(dot(N,unit(key+F)));
  return (skin+V{27,31,29}*(L-.34f)+V{23,21,20}*std::pow(H,11.f))*scale;
 }
 V skinshine(V N,float scale=1.f){return hide(N,scale);}
 void torso(); void neckAndCollar();void leg(int); void arm(int);
 void trousers();void shoes(int);void hand(int);void trim();
 void render(){
  if(!pose.live())return;
  R.object=1;trousers();for(int k=0;k<2;k++){leg(k);shoes(k);}
  R.object=2;torso();R.object=3;neckAndCollar();trim();
  for(int k=0;k<2;k++){
   R.object=4+k;arm(k);
#ifdef PK_MODEL_PASS
   // Distinguish the fingers from the sleeve on the geometry pass.
   if(Raster::sink)R.object=10;
#endif
   if(drawHands)hand(k);
  }
 }
};
}

#pragma once
#include "rig.h"
#include <initializer_list>
#include <utility>
// Share the portrait performer's skull transform and live jaw controls.
// Its stand-alone mesh vocabulary stays private to the portrait rig.
namespace neckAct {
#include "../units/finale/speech.hpp"
}
namespace pk {
// Closed elliptical, darted shirt surface, cut open across the throat to the button line.
// Both front panels wrap to a stitched seam at the back. Closures and yoke live on it.
struct Shirt{
 Body& h;float size;V ax,dy,fr;
 float abend,bend,twist,slide;
 float vault,planted,roll,stage,running,shoulder,breath,faceTurn,jump;
 V shoulderLine;
 // The back of the shirt tents over the shoulder blades when the arms reach.
 // A shorter, wider arc forms as the weight transfers through the palms.
 float raise[2]{},reach[2]{};
 Shirt(Body& body):h(body),size(h.scale),ax(h.ac),dy(h.down),fr(h.front){
  abend=ss(535,680,h.pose[rw].y);bend=ss(555,718,h.pose[lw].y);
  if(h.f>105){abend=.91f;bend=.83f;}
  vault=ss(392,400,h.f)*ss(414,407,h.f);
  jump=ss(464,465,h.f)*ss(481,470,h.f);
  planted=ss(147,155,h.f)*ss(190,178,h.f);
  roll=ss(158,167,h.f)*ss(184,174,h.f);
  stage=ss(513,519,h.f);running=ss(90,102,h.f)*(1-stage);
  shoulder=ss(119,130,h.f)*ss(194,176,h.f);
  shoulderLine=unit(h.pose[ls]-h.pose[rs],ax);
  breath=sin(h.f*.077f+.83f)*h.portrait;
  faceTurn=ss(411,424,h.f)*ss(463,449,h.f);
  for(int i=0;i<2;i++){
   V upper=unit(h.pose[le+i]-h.pose[ls+i],dy);
   raise[i]=ss(.89f,-.31f,dot(upper,dy));
   reach[i]=ss(-.43f,.62f,dot(upper,fr));
  }
  twist=1.f-dot(h.pa,h.ac);slide=h.portrait*std::clamp((h.pose.info(10).x-h.sh.x)/size,-12.f,12.f);
 }
 V centre(float y){
  float t=ss(-8.f,283.f,y);
  V c=h.sh+dy*(y*size)+((h.hp-h.sh)-dy*(359*size))*(.86f*t);
  float arch=(9.f+12.f*shoulder+17.f*planted+38.f*vault)*running;
  float bow=(7.2f+1.35f*breath)*bell((y-97.f)/132.f)-arch*bell((y-73.f)/120.f);
  return c+fr*(bow*size);
 }
 float radius(float y){
  float across=val((y+91.f)/355.f,{41,61,97,128,143,145,140,134,129,124,121,119,117,117,118,122,128,130,111});
  float cap=bell((y+4.f)/69.f),rib=bell((y-96.f)/112.f);
  float fit=h.portrait*(-2.6f*cap-1.4f*rib);
  fit+=ss(412,419,h.f)*ss(459,445,h.f)*(5.3f*cap+2.6f*rib);
  fit+=running*(4.5f*cap+5.f*rib)+stage*(5.f*cap+3.5f*rib);
  fit+=shoulder*(5.4f*cap+7.5f*rib)+roll*(6.6f*cap+14.4f*rib);
  fit+=vault*(12.4f*cap+14.1f*rib);
  fit+=planted*6.57f*bell((y-148.f)/112.f)+
      ss(305,313,h.f)*ss(335,334,h.f)*6.3f*bell((y-129.f)/124.f);
  // The two shoulder blades spread and the waist foreshortens
  // when the stunt folds into the half turn, back toward the lens.
  float hunch=ss(212,225,h.f)*ss(251,234,h.f);
  fit+=hunch*(15.6f*bell((y-16.f)/92.f)+12.5f*bell((y-165.f)/113.f));
  return across+fit*ss(266,210,y)*ss(-85,-30,y);
 }
 float depth(float y){
  float chest=val((y+91.f)/355.f,{46,53,69,86,94,100,104,105,103,100,97,95,93,92,93,95,98,98,89});
  float sideOn=ss(292,309,h.f)*ss(335,334,h.f);
  float gather=bell((y-125.f)/118.f);
  float bent=ss(319,325,h.f)*ss(335,334,h.f);
  return chest+bell((y-45.f)/111.f)*(2.6f*running+1.3f*breath)
       +(12.1f*sideOn+4.81f*bent+5.2f*planted)*gather;
 }
 float opened(float y,int si){
  float width=val((y+95.f)/134.f,{46,45,44,43,41.5f,40,38,39,35,26,19,11,5.6f,2.8f,.3f,0});
  float grip=stage*ss(532,542,h.f);
  width*=1.f+si*.044f-.075f*stage+.123f*faceTurn+.07f*grip;
  width+=h.portrait*(2.61f*bell((y+29.f)/18.f) + si*1.25f*bell((y+7.f)/21.f));
  float turn=ss(4.6f,17.f,h.sh.x-h.pose[head].x);
  float right=si>0?1:0;
  width+=h.portrait*(
    (si<0?1.f:-1.f)*(4.31f+2.19f*turn)*bell((y+44.f)/18.82f)
    +(si<0?3.41f*turn:-.33f)*bell((y+37.f)/30.f)
    -right*4.72f*bell((y+11.f)/12.1f));
  width-=3.75f*stage*bell((y+9.f)/30.f);
  return max(0.f,width);
 }
 struct Slice{V c,U,D,N;float rx,rz,placket,lo,hi,tilt;};
 Slice ring(float y) {
  float q=ss(80.f,275.f,y);V U=unit(mix(ax,h.pa,q*.65f)),N=unit(mix(fr,h.pn,q*.66f));
  U=unit(mix(U,shoulderLine,ss(132.f,-17.f,y)*running*.87f),U);
  float plack=h.portrait*(2.7f+3.2f*bell((y-22.f)/40.f)+1.1f*sinf(y*.032f))+slide*.63f;
  plack+=3.6f*ss(182.f,227.f,y)-1.1f*ss(44.f,75.f,y);
  if(h.f>=100)plack=0;
  plack+=stage*(6.f*ss(-13,55,y)-2.f)+faceTurn*(1.7f*ss(115,-41,y));
  plack+=stage*(19.72f*ss(226,-5,y)-8.66f*ss(110,266,y));
  plack+=h.portrait*(-3.3f*bell((y-93.f)/48.f)+5.34f*bell((y-28.f)/29.f));
  plack-=h.portrait*(4.1f*bell((y-7.f)/16.8f)+2.6f*bell((y+39.f)/23.f));
  return {centre(y),U,dy,N,radius(y),depth(y),plack,opened(y,-1),opened(y,1),q};
 }
 // A folded strip has a soft rolling edge, a narrow crease and a tail which
 // flattens under tension. These are lengths in the pattern, before posing.
 static float pleat(float d,float w){
  float t=d/w;
  return bell((t+.91f)*.75f)-.85f*bell((t-.07f)*1.36f)+.31f*bell((t-1.1f)*1.05f);
 }
 float fold(float x,float y,int si,float a){
  int j=si<0?1:0;
  float w=abs(x),up=raise[j],pull=reach[j];
  float tight=1.f-(si<0?abend:bend);
  float back=ss(.3f,-.43f,cosf(a)),front=1-back;
  float z=y+5.f*si+cosf(.035f*w+si)*4.5f;
  float phase=si*.57f+1.2f*up-.53f*pull;
  float q=0;
  // Fan of relatively straight creases entering the front armhole.
  float under=ss(-57,-23,y)*ss(152,30,y);
  float point=ss(-33,14,y)*ss(114,55,y);
  float pinch=ss(4.f,26.f,w)*ss(108.f,45.f,w)*(.41f+.48f*tight+.27f*(si<0));
  float diagonalPull=y-47.f+.47f*w+.004f*w*w-4.f*si+9.f*up;
  q+=front*pinch*(2.82f*pleat(diagonalPull,6.3f)+1.04f*pleat(diagonalPull+13.4f-w*.46f,6.9f));
  q+=front*point*ss(34.f,9.f,w)*(si<0?-1.f:.43f)*bell((w-8.f)/8.4f);
  under*=(si<0?.48f:1.14f)*(1.f-.61f*faceTurn*up);
  float across=w+4.f*sinf(y*.023f+phase)+.055f*y-3.5f*tight;
  float drag=(.115f+.094f*up-.11f*faceTurn*up)*y;
  q+=front*under*(1.68f*pleat(across-70.f-drag,5.4f)+2.06f*pleat(across-84.f-drag,5.5f)
        +2.35f*pleat(across-97.f-.43f*drag,4.4f)+2.05f*pleat(across-111.f+.51f*drag,4.8f));
  q+=front*ss(-50,-18,y)*ss(172,73,y)*(1.06f*pleat(w-54.f+.14f*y+6.f*si,7.f)
     +1.42f*pleat(w-84.f+.106f*y-6.f*sinf(y*.041f+phase),10.5f));
  // The gathered fabric beneath the arm unrolls into the lower front panel.
  float side=ss(29,99,w)*ss(-14,51,y)*ss(256,165,y);
  float foldside=w-.41f*y+5.6f*sinf(.033f*y+phase)+up*12.f;
  q+=front*side*(2.76f*pleat(foldside-58.f,7.f)+3.21f*pleat(foldside-40.f,7.5f)+2.f*pleat(foldside-19.f,12.f));
  float rib=w-.27f*y+3.3f*sinf(.046f*y+phase);
  q+=front*side*2.15f*pleat(rib-58-7*si,10.5f);
  q+=front*ss(31,79,w)*bell((y-144.f)/79.f)*(si>0?1.74f:1.11f)*
     (pleat(w-67.f-.19f*y+7.f*sinf(.057f*y),5.7f)+1.52f*pleat(w-35.f-.33f*y+12.f*sinf(.039f*y),9.4f));
  float pulling=ss(-83.f,-16.f,y)*ss(177,54,y)*ss(52.f,117.f,w);
  q+=front*pulling*(si>0?1.67f:1.08f)*pleat(w-111.f+.13f*y+4.6f*sinf(y*.056f+si),4.8f);
  float action=.42f*stage+.52f*faceTurn;
  q+=front*action*ss(13,54,w)*ss(266,133,y)*(2.28f*pleat(y-100.f+.47f*w,9.4f)+
          2.16f*pleat(y-123.f+.22f*w,7.6f)+3.18f*pleat(w-87.f-.094f*y+6.f*sinf(y*.047f+phase),8.2f));
  float hem=ss(74,222,y)*(1.f-stage*(si>0?.79f:.53f));
  float gather=y-200.f+stage*(16.6f*si+.111f*x+17.f*pull)-.24f*w+10.f*sinf(w*.021f+phase)+2.3f*si+6.f*tight;
  q+=front*hem*(3.12f*pleat(gather-12,9.5f)+1.93f*pleat(gather+6,10.f))*bell((w-68.f)/62.f);
  q+=front*ss(36,84,w)*bell((y-143)/76.f)*(2.63f*pleat(z-143+.52f*w+up*22.f,8.5f)
     +1.95f*pleat(z-162+.33f*w+up*9.f,9.7f))*(.47f+up+.48f*tight);
  // Pull diagonally from the two raised cuffs down toward the belt.
  // The right side takes the load first and releases at the lower rib.
  if(stage>0){
   float caught=ss(525,536,h.f)+.51f*ss(540,553,h.f);
   float stress=x-.34f*(111.f-y)+.065f*y*si+11.6f*sinf(.023f*y+.81f*si);
   q+=front*stage*ss(8,41,y)*ss(257,137,y)*(.3f+caught)*(
       4.9f*pleat(stress+62,11.4f)+3.4f*pleat(stress+48.f,8.1f)
      +2.6f*pleat(w+.19f*y-82.f+.082f*x,8.5f));
   q+=front*stage*ss(9,62,w)*ss(247,144,y)*(si<0?1.f:.56f)*(
      2.7f*pleat(y+1.1f*w-156.f,11.7f)+1.6f*pleat(y+.41f*w-150.f,7.2f));
  }
  // A yoke spanning both scapulae and curved radial lines at the reach.
  float fan=y+3.f+36.f*up-12.f*pull;
  float spread=137.f-w;
  float fanMask=ss(34,106,w)*ss(176,62,y)*ss(-53,-10,y);
  float scap=1.36f*pleat(fan-.52f*spread,5.4f)+1.62f*pleat(fan-17.f-.86f*spread,6.6f)
               +1.81f*pleat(fan-29.f-1.22f*spread,6.9f);
  q+=back*fanMask*scap*(.65f+.86f*up+.58f*pull);
  float diagonal=w-.26f*(139-y)+8.f*sinf(.022f*y+phase);
  float vent=ss(-60,11,y)*ss(225,80,y);
  q+=back*vent*(.91f+roll)*(.99f*pleat(diagonal-71.f,6.6f)+1.18f*pleat(diagonal-86.f,5.2f)
        +.94f*pleat(diagonal-93.f,3.8f));
  q+=back*bell((y-166.f)/82.f)*ss(20,83,w)*2.28f*pleat(y-165.f+.25f*w+7.f*sinf(.051f*w+phase),11);
  q+=back*ss(173,231,y)*(.97f*pleat(w-49.f-.18f*y,4.4f)+1.08f*pleat(w-27.f-.17f*y,4.8f));
  // Tuck and uneven residual puckering. The back seam is shared by both halves.
  q+=1.34f*pleat(y-248.f-4.7f*sinf(x*.049f+1.2f),7.f);
  q+=ss(-70,-24,y)*(.74f*(fb(x*.044f,y*.012f+4)-.5f)+.42f*(fb(x*.084f+9,y*.027f)-.5f));
  return q*(.88f+.26f*ss(12,80,w))*(1.f-.51f*jump)*mix(1.f,ss(0.f,27.f,w),back);
 }
 V point(const Slice&r,float y,int si,float ratio){
  float seam=(si<0?-r.lo:r.hi)+r.placket;
  float offset=asinf(std::clamp(seam/r.rx,-.95f,.95f));
  float a=mix(offset,si*pi,ratio);
  float x=r.rx*sinf(a);float z=r.rz*cosf(a);
  float lower=ss(155.f,260.f,y);
  float wk=fold(x,y,si,a);
  float lobe=ss(.1f,1.f,cosf(a));float d=abs(x-seam);
  z+=wk*cosf(a);x+=wk*sinf(a);
  float f=ss(-32,39,y);
  z+=lobe*(2.05f*bell((d-.8f)/4.5f)-.62f*bell((d-7.5f)/3.f))*(si>0?1.f:.47f)*(.5f+.5f*f);
  float lift=lower*(4.4f*cosf(a)-2.7f*cosf(2*a)-2.8f*sinf(a));
  float ptp=h.portrait;
  lift+=ptp*ss(-50,165,y)*(-.065f*x-5.f);
  // Button band flares at its top while the lower panel pulls left into the waistband.
  float band=1-ss(0,52,abs(x));
  if(si<0)z+=2.1f*ss(72,-32,y)*band*lobe;
  x+=ptp*(2.f-9.7f*band*ss(4,67,y)+4.f*band*ss(175,243,y));
  x+=2.3f*bell((y-217)/57)*sinf(y*.114f+si)*ss(.83f,.35f,ratio);
  float ruff=ss(-67,-44,y)*ss(15,-21,y)*bell((d-7)/12.f)*ss(.25f,.02f,ratio);
  z+=3.5f*ruff;
  x+=si*2.2f*ruff;
  float opening=ss(-8,-33,y)*ss(-80,-54,y)*ss(.13f,0.f,ratio);
  x-=si*opening*1.4f;
  if(si>0)x-=lobe*(1.6f*ss(-19.f,12.f,y)*ss(89,44,y)*ss(27,2,d));
  if(si<0)x+=lobe*1.9f*ss(1,21,y)*ss(105,51,y)*ss(29,4,d);
  z+=lobe*stage*ss(531,541,h.f)*ss(109,15,y)*ss(87,20,d)
      *(2.3f*pleat(d-17.f+.17f*y,5.4f)+1.7f*pleat(d-30.f+.26f*y,6.7f));
  float rear=ss(.12f,-.97f,cosf(a));
  float blade=bell((abs(x)-71.f)/51.f)*bell((y-21.f)/78.f);
  float lumbar=ss(103,226,y);
  // Rounded thorax, with independently moving scapulae and a flatter lower back.
  float pull=mix((reach[0]+reach[1])*.5f,reach[si<0?1:0],ss(0,29,abs(x)));
  z-=rear*(blade*(8.f+10.f*pull+5.3f*vault)
         +(7.f*shoulder+12.f*vault)*bell((y-71)/126.f));
  z-=rear*lumbar*(17.f*roll+29.f*vault)*ss(265.f,234.f,y);
  // The heavy forward bend pulls the centre back taut between the blades.
  z-=rear*vault*(17.7f*bell(x/64.f)*bell((y-41.f)/105.f)
                 +5.1f*bell((y-114.f)/83.f));
  // A pocket of slack below the back yoke carries through the recovery.
  // The hem has little freedom, so it stays on the waistband.
  float bank=ss(300,312,h.f)*ss(335,334,h.f);
  float foldBack=ss(142,151,h.f)*ss(168,161,h.f);
  z-=rear*bank*(10.2f+5.f*pull)*bell((y-99.f)/103.f);
  z+=rear*foldBack*18.f*bell((y-73.f)/91.f);
  lift+=rear*foldBack*25.f*ss(29,183,y);
  // Keep the tail inside the belt on the two hard hip flexions.
  float hipFlex=ss(306,315,h.f)*ss(335,333,h.f)+ss(448,458,h.f)*ss(465,464,h.f);
  float tail=rear*hipFlex*ss(103,233,y);
  lift+=tail*18.2f; z-=tail*4.9f*bell((y-196.f)/51.f);
  z+=lobe*(4.2f*bank+11.f*foldBack)*bell((y-136.f)/115.f);
  // Close the common back seam, including the last fraction of a turn.
  x*=1.f-ss(.992f,1.f,ratio);
  lift+=rear*lumbar*(roll*66.f+vault*22.f)*(.42f+.58f*rear);
  float head=ss(85.f,-13.f,y)*ss(-88.f,-32.f,y);
  lift-=head*ss(71.f,147.f,abs(x))*(raise[si<0?1:0]*7.f+4.4f*running);
  float nearShoulder=ss(411,418,h.f)*ss(459,445,h.f);
  lift-=head*ss(37,109,abs(x))*nearShoulder*(si>0?10.4f:7.6f);
  z+=nearShoulder*ss(65.f,123.f,abs(x))*ss(114.f,5.f,y)*11.f*cosf(a);
  float runup=ss(417,424,h.f)*ss(439,432,h.f);
  float spread=ss(42,110,abs(x))*ss(91,-9,y);
  if(si<0)lift-=spread*13.f*runup;
  return r.c+(r.U*x+r.N*z+r.D*lift)*size;
 }
 V P(float u,float y,int si){return point(ring(y),y,si,u);}
 V shade(float u,float y,int si,V world,V n){
  float aa=u*pi,w=sin(aa)*radius(y),face=ss(.46f,.17f,u),rear=ss(.47f,.75f,u);
  int j=si<0?1:0;
  float pit=bell((w-121.f)/18.f)*bell((y-87.f)/74.f);
  float local=1.f-.146f*pit*(1.12f-.54f*raise[j])-.046f*bell((y-262.f)/9.f);
  float open=opened(y,si),d=abs(w+open)-open;
  float seam=face*ss(-28,29,y);
  float pull=(.45f+.55f*raise[j])*faceTurn;
  // The narrow roll of the placket catches light. Its underside shadows the left panel.
  local-=face*bell((y+33.f)/28.f)*bell((d-10.f)/26.f)*.118f;
  local-=face*(si<0?.079f:.014f)*bell((d-6.f)/14.f)*ss(-64,37,y);
  float bands=seam*((si>0?5.7f:-6.8f)*bell((d-1.8f)/3.f)-1.1f*bell((d-11)/1.9f));
  float spread=ss(-45,17,y)*ss(151,57,y)*(si<0?.50f:1.f);
  float rollEdge=w+.036f*y+4.1f*sinf(y*.023f+.57f*si);
  auto valley=[](float t){return 4.25f*bell((t+.92f)*.81f)-6.82f*bell(t*1.14f);};
  bands+=face*spread*(valley((rollEdge-76-.097f*y)/5.2f)+valley((rollEdge-94.f)/5.3f));
  bands+=face*(1.f-raise[j])*(si<0?-6.1f:5.4f)*bell((w-78.f)/63.f)*ss(-32,22,y);
  float underLeaf=bell((y+34.f-.17f*d)/16.f)*bell((d-16.f)/16.f);
  float xpos=abs(dot(world-h.sh,ax)/size);
  float collarShadow=bell((xpos-53.f)/19.f)*bell((y+27.f-.36f*(xpos-53.f))/17.f);
  float rollShadow=bell((d-7.f)/7.3f)*bell((y+14.f)/27.f);
  bands-=face*(collarShadow*17.f+rollShadow*6.9f);
  float crossgrain=y-48.f+.47f*xpos+.004f*xpos*xpos-4.f*si+9.f*raise[j];
  bands+=face*bell((xpos-42.f)/34.f)*(6.1f*bell((crossgrain+5.f)/7.f)-8.f*bell(crossgrain/4.1f))*(si<0?1.f:.63f);
  float seamY=y+68.f-.386f*(xpos-55.f);
  bands+=face*ss(50,80,xpos)*ss(148,125,xpos)*(-9.5f*bell(seamY/1.9f)+4.1f*bell((seamY-2.5f)/3.f));
  float leafU=sat((xpos-38.f)/(32.f+3.f*si));
  float leafLine=-47.9f+11.9f*leafU-6.6f*sinf(pi*leafU)+1.f*si;
  float leafDepth=y-leafLine;
  float cast=ss(34,44,xpos)*ss(83,66,xpos)*ss(-5.f,.75f,leafDepth)*bell((leafDepth-2.5f)/10.6f);
  float pocket=ss(31,43,xpos)*ss(83,60,xpos)*bell((y+36.f-.19f*(xpos-49.f))/9.f);
  local-=h.portrait*face*pocket*.149f;
  bands-=face*(underLeaf*15.2f+cast*41.f);
  float drag=ss(-32.f,10.f,y)*ss(181,79,y)*ss(31.f,108.f,w);
  float gathers=w+.17f*y+5.8f*sinf(y*.024f+.46f*si);
  bands+=rear*drag*(.27f+.76f*roll+.31f*raise[j])*(valley((gathers-91)/4.8f)+valley((gathers-104)/3.9f));
  // Shade the two sides of the armhole from the actual sleeve centre line.
  V upper=h.pose[le+j]-h.pose[ls+j];
  float along=sat(dot(world-h.pose[ls+j],upper)/max(1.e-5f,upper.len2()));
  float gap=dist(world,h.pose[ls+j]+upper*along)/size;
  float contact=ss(92,43,gap)*ss(-17,45,y)*ss(229,148,y);
  float shadow=ss(65,41,gap)*ss(-21,46,y)*ss(196,103,y);
  local-=contact*(.112f+.083f*face)+shadow*.092f;
  float sx=ss(73,111,xpos)*ss(197,119,y)*ss(-35,35,y);
  bands-=sx*(.42f+.53f*face)*(.84f-.27f*raise[j])*(9.2f+4.7f*sinf(.151f*xpos-.045f*y));
  if(si>0){
   float dart=xpos-65.f-.24f*y+7.f*sinf(.038f*y+.26f);
   float tail=.51f+.45f*ss(19,117,y);
   bands+=face*ss(44,94,xpos)*ss(263,157,y)*ss(-38,13,y)*tail*(
    2.17f*valley(dart/6.5f)+1.52f*valley((dart-15.f)/4.4f)+1.9f*valley((dart+21.f)/8.8f));
  }
  float yoke=y+37.f-.18f*w;
  bands+=rear*(2.9f*bell((yoke-1)/2.35f)-4.16f*bell((yoke+1)/1.7f));
  bands+=rear*(3.1f*bell((w-49.f)/58.f)-1.6f*bell(w/15.f))*ss(-50.f,19.f,y);
  bands-=6.5f*bell((y-254.f-2.f*sinf(w*.053f))/7.5f);
  bands+=.91f*sinf(.83f*w+sin(.093f*y))+.78f*(fb(177*u+32,y*.41f)-.5f);
  float crease=h.relief(si<0?0:1,u,(y+91.f)/355.f,world,.69f);
  if(faceTurn>0){
   // As the humerus straightens, the short gathered folds radiate out
   // along the upper arm and the breast panel flattens with the load.
   float open=ss(31,76,xpos)*ss(169,39,y);
   float arc=y+13.f-.12f*xpos+3.8f*sinf(xpos*.029f);
   bands*=1.f-.55f*open*pull;
   bands+=open*pull*(1.05f*valley((arc-16.f)/6.1f)+.71f*valley((arc-27.f)/5.2f));
   crease*=1.f-.45f*pull;
  }
  float sky=3.2f+6.1f*running+7.4f*faceTurn-1.5f*stage-5.4f*shoulder;
  if(roll+.1f*shoulder>.001f){
   float fan=xpos-.094f*y+4.8f*sinf(y*.032f+si)+7.3f*si;
   float narrow=ss(-74,-20,y)*ss(177,80,y);
   bands+=rear*narrow*(.35f*shoulder+1.41f*roll)*(
      1.67f*valley((fan-18.f-.19f*y)/4.4f)+1.44f*valley((fan-33.f-.12f*y)/5.7f)+
      1.12f*valley((fan-53.f-.17f*y)/3.8f)+1.66f*valley((fan-95.f-.061f*y)/3.9f));
  }
  if(h.portrait>.0f){
   float slope=.105f*xpos+7.f*sinf(.025f*xpos+si);
   // Fine vertical tension from the yoke, mostly on the side under the window.
   float opening=ss(-62,-34,y)*ss(146,56,y)*ss(51,89,xpos);
   float run=xpos+.105f*y+4.1f*sinf(.041f*y+1.3f*si);
   float gather=(1.47f*valley((run-93.f)/4.2f)+2.27f*valley((run-102.f-.039f*y)/3.1f)
                  +1.84f*valley((run-112.f-.12f*y)/4.6f));
   bands+=h.portrait*face*opening*(si>0?1.f:.52f)*gather;
   float breast=ss(-55,-9,y)*ss(173,54,y)*bell((xpos-116.f)/14.f);
   bands-=h.portrait*face*breast*(si>0?16.f:10.f);
   float turn=xpos-95.f-.25f*(y-64.f)+5.f*sinf(.054f*y+.18f*si);
   bands+=h.portrait*face*ss(41,87,xpos)*ss(141,177,y)*ss(259,225,y)*(
     1.3f*valley((turn-3.f)/7.4f)+1.83f*valley((y-181.f-.53f*xpos)/8.7f));
   // The guard behind the shirt opening receives very little window light.
   float edge=bell((d-1.1f)/8.8f)*ss(-22,11,y)*ss(144,73,y);
   bands+=h.portrait*face*((si<0?-21.f:5.f)*edge-6.5f*bell((xpos-9.f)/12.6f)*ss(12,44,y));
   bands-=h.portrait*face*ss(143,230,y)*ss(258,243,y)*bell((y-234.f+.032f*xpos)/8.2f)*9.7f;
   float stress=ss(8,60,xpos)*ss(146,99,xpos)*ss(143,200,y)*ss(267,235,y);
   bands+=stress*(si>0?1.68f:1.02f)*(valley((y-198.f-slope)/9.1f)+1.3f*valley((y-212.f-.21f*xpos)/8.9f));
   bands+=1.16f*face*ss(.9f,.15f,u)*ss(216,-51,y)*(.89f*sinf(xpos*.78f+.024f*y)+.68f*sinf(.29f*y+.063f*xpos));
  }
  float key=dot(n,h.key),rim=ss(.56f,.018f,-n.z);
  float light=4.7f*key+7.3f*pos(key)+3.1f*pos(-n.y)-4.1f;
  if(faceTurn>0 && si>0){
   float slack=faceTurn*ss(8,51,xpos)*ss(147,54,y)*ss(-71.f,-11.f,y);
   V broad=unit(fr*cosf(aa)+ax*(si*sinf(aa)),n);
   if(broad.z>0)broad=-broad;
   n=unit(mix(n,broad,slack*.39f),n);
   light*=1-.51f*slack;
   bands*=1-.31f*slack;
  }
  float rearFold=xpos+(.23f+.16f*raise[j])*y-4.f*sinf(y*.025f+si);
  float stretch=ss(-51.f,-4.f,y)*ss(198.f,75.f,y)*ss(35,83,xpos);
  bands+=rear*stretch*(.57f+roll+1.2f*vault)*(
          1.77f*valley((rearFold-111.f)/6.6f)+1.64f*valley((rearFold-123.f)/5.8f)+1.37f*valley((rearFold-138.f)/5.3f));
  float fan=y-46.f+.5f*xpos+3.7f*sinf(.04f*xpos);
  bands+=rear*stretch*(.26f+raise[j]+.5f*vault)*(1.81f*valley((fan-42.f)/7.8f)+1.32f*valley((fan-59.f)/8.1f));
  light+=rim*(1.2f+2.4f*pos(key))+(1.5f+4.5f*running)*pos(-n.y);
  light-=rear*(3.f+8.4f*pos(key)+4.6f*pos(-n.y))*(.52f+.48f*running);
  bands*=1.f-.44f*jump;
  crease*=1.f-.63f*jump;
  return h.cotton(world,n,sky+bands+light,local)+V{1,1,.99f}*crease;
 }
 void body(){
  auto &R=h.R;
  const int m=h.big?227:111,n=h.big?162:62;
  std::vector<Slice> rings(m+1);for(int j=0;j<=m;j++)rings[j]=ring(mix(-91.f,264.f,j/(float)m));
  for(int si:{-1,1}){
   R.sheet(n,m,[&](float u,float v){float y=mix(-91.f,264.f,v);return point(rings[lroundf(v*m)],y,si,u);},
    [&](float u,float v,V pos,V n){return shade(u,mix(-91.f,264.f,v),si,pos,n);});
   if(h.big){
    // Rolled placket and topstitching. Fine stitched outline picked up at grazing angles.
    for(float d:{.5f,9.f}){
     R.strand(112,[&](float t){float y=mix(-30.f,255.f,t);return P(d/(pi*radius(y)),y,si)+fr*.43f*size;},
      size*(d<2?.31f:.16f),h.blue*(d<2?(si>0?1.08f:.92f):1.01f),.1f,5);
    }
    auto seam=[&](float t){
     float y=mix(-55.f,-21.f,t)+2.1f*sinf(pi*t)+.57f*sinf(4.f*pi*t+si);
     const Slice r=ring(y);
     float start=asinf(std::clamp(((si<0?-r.lo:r.hi)+r.placket)/r.rx,-.95f,.95f));
     float x=min(r.rx*.947f,mix(56.5f,136.f,t));
     float a=si*asinf(x/r.rx);
     V pt=point(r,y,si,(a-start)/(si*pi-start));
     return pt+fr*(size*(.76f-2.4f*ss(.65f,.99f,t)));
    };
    R.strand(50,seam,.38f*size,h.blue*(si<0?.89f:1.025f),.10f,5);
    R.strand(50,[&](float v){return seam(v)-dy*(size*.98f);},.33f*size,h.blue*(si<0?1.044f:1.20f),.06f,4);
   }
  }
  // Turned under the placket, continuous even when the front panels shear.
  R.sheet(9,92,[&](float u,float v){
   float y=mix(26.f,264.f,v);
   return mix(P(.021f,y,-1),P(.021f,y,1),u)-fr*(size*1.85f);
  },[&](float u,float v,V p,V n){return h.blue*(.81f+.117f*ss(.03f,.94f,u));});
  for(float y:{55.f,114.f,175.f,235.f}){
   y+=stage*(45.5f-16.9f*ss(56,165,y));
   if(y>245) continue;
   V a=P(.015f,y,1);V facing=unit(mix(fr,h.pn,ss(60,250,y)));
   a+=facing*(3.9f*size);
   R.ell(a+dy*(1.3f*size)-facing*(1.85f*size),ax*(4.7f*size),dy*(4.6f*size),facing*(1.3f*size),h.blue*.78f,.23f,20);
   R.ell(a,ax*(3.81f*size),dy*(3.84f*size),facing*(1.28f*size),mix(V{185,184,186},V{163,172,181},stage),.195f,26);
   R.ell(a+facing*(1.15f*size),ax*(2.38f*size),dy*(2.48f*size),facing*(.3f*size),mix(V{179,176,177},V{157,167,181},stage),.13f,18);
   if(h.big)for(int k:{-1,1})R.ball(a+facing*(1.46f*size)+ax*(k*.99f*size),grey*(.65f*size),V{137,143,147},0.f,10);
  }
 }
 // During the whip past the camera the clavicle is much closer than the
 // hip. Loft the visible shoulder into the torso at this extra magnification.
 void pass(){
  float f=h.f,k=size;
  float chinX=ramp(f,{{116,26},{117,164},{118,311},{119,430},{120,513},{121,576}});
  float chinY=ramp(f,{{116,-73},{117,-54},{118,-49},{119,-98},{120,-168},{121,-213}});
  float clear=ss(121.f,119.f,f),lead=ss(119.8f,117.f,f);
  V chin={chinX,chinY,-304};
  V seat=h.sh+dy*(k*167)+fr*(k*19);
  V origin={chinX-128*k,-k*62.f,-101};
  V sweep={chinX-89*k,22.f*k,-120};
  auto clavicle=[&](float u,float t){
   float a=tau*u,r=sinf(a),z=cosf(a);
   V mid=cubic(origin,sweep,mix(sweep,seat,.62f),seat,t);
   float width=k*(128.f+13.f*sinf(pi*t)-21.f*ss(.42f,.92f,t));
   float depth=k*(75.f+23.f*ss(0,.37f,t));
   float fold=(mid.y-87.f+.162f*(mid.x+r*width-chinX))/k;
   float groove=pleat(fold,8.f)*ss(.07f,.81f,z);
   mid.x+=r*(width+k*groove*2.5f);
   mid.z-=z*(depth+k*groove*4.1f);
   return mix(h.sh+dy*(k*142*t),mid,clear);
  };
  auto& R=h.R;
  R.sheet(96,89,clavicle,[&](float u,float v,V p,V n){
   float d=(p.y-85.f+.165f*(p.x-chinX))/k;
   float g=9.4f*bell((d+12)/8.f)-27.f*bell(d/5.1f)-9.7f*bell((d-10)/11.f);
   float outer=ss(.37f,.95f,n.x);
   float near=ss(-144.f,3.f,p.x-chinX);
   return h.blue+V{1,1.04f,1.12f}*(g+3.2f+6.f*lead-3.f*outer-16.f*near
       +7.f*dot(n,h.key)+3.8f*sinf(24*u+v*7)+7.f*bell((v-.54f)/.084f));
  },true);
  // The turn of the collar and the short strip of cheek disappear upwards.
  if(f<=119){
   R.sheet(46,15,[&](float u,float v){
    V a=chin+V{(-42.f-85.f*(1-u))*k,(57.f-13.f*(1-u))*k,8.f};
    a+=V{19.f*k,10.f*k,-38.f}*v;
    a.y-=k*ss(.55f,0,u)*14.f;
    a.z+=k*21.f*sq(2*u-1);
    return a;
   },[&](float u,float v,V p,V n){
    return h.blue*(.84f+.27f*v+.11f*bell((v-.83f)/.13f)-.17f*ss(.47f,1.f,u));});
   R.ell(chin,X*(35.f*k),Y*(59.f*k),F*(42.f*k),V{150,114,96},.30f,38);
   R.ell(chin+V{k*30,k*19,-12},X*(13.f*k),Y*(8.f*k),F*(19.f*k),V{160,121,106},.27f,24);
  }
 }
 void collar(){
  auto& R=h.R;
  if(h.f>=116&&h.f<=122){if(h.f<=120)pass();return;}
  float f=h.f;
  // The head camera uses millimetres, looking along positive Z. Bring its
  // basis and its jaw articulation into the body's camera convention.
  V ear=h.pose[head],skullX=ax,skullY=dy,skullZ=fr;
  float skullScale=.78f*size,gape=0,effort=0;
  if(f<107||f>=516){
   neckAct::performance::Pose actor(f);
   neckAct::performance::Expression voice(f);
   neckAct::modelling::Speech line(voice,f,f<94);
   auto flip=[](neckAct::V p){return V{p.x,p.y,-p.z};};
   skullX=flip(actor.ex);skullY=flip(actor.ey);skullZ=flip(actor.ez);
   ear.x=actor.x;ear.y=actor.y;
   skullScale=actor.scale;gape=voice.q;effort=voice.breath;
   if(line.on)gape=mix(gape,.54f*gape+1.43f*line.jaw,line.weight);
  }else{
   auto action=action_head::at(f);
   if(action.framing.z>0){
    float yaw=action.turn.x*pi/180.f,pitch=action.turn.y*pi/180.f,roll=action.turn.z*pi/180.f;
    float sr=sinf(roll),cr=cosf(roll),sp=sinf(pitch),cp=cosf(pitch),sy=sinf(yaw),cy=cosf(yaw);
    skullX={cr*cy+sr*sp*sy,sr*cy-cr*sp*sy,cp*sy};
    skullY={-sr*cp,cr*cp,sp};
    skullZ={cr*sy-sr*sp*cy,sr*sy+cr*sp*cy,-cp*cy};
    skullScale=action.framing.z/232.f;
    ear.x=action.framing.x;ear.y=action.framing.y;
   }
   effort=.39f+.31f*vault+.18f*faceTurn;
  }
  auto skull=[&](float x,float y,float z){return ear+(skullX*x+skullY*y+skullZ*z)*skullScale;};
  // Approximate the occipital condyles between the mastoids. The short
  // upper cervical arc follows the skull, with the longer lower arc rooted
  // just in front of C7. The thoracic end never rotates with the chin.
  float corner=ss(415,427,f)*ss(457,446,f);
  V occiput=skull(0,37.f,-14.f),c7=h.at(0,-48.f,-9.f);
  V lower=c7+fr*(28.5f*size)+dy*(10.f*size);
  float compression=ss(85.f,23.f,dist(occiput,lower)/size);
  V top=mix(occiput,h.at(0,-109,16),compression*.43f);
  float span=std::clamp(dist(top,lower)/size,47.f,151.f);
  V lengthAxis=unit(lower-top,dy);
  V tangentTop=unit(mix(skullY,lengthAxis,.57f),dy);
  V tangentLow=unit(mix(dy,lengthAxis,.22f),dy);
  V c2=top+tangentTop*(span*.31f*size);
  V c5=lower-tangentLow*(span*.35f*size);
  c2+=V{-3,1,0}*corner;
  c5+=V{2.7f,0,0}*corner;
  c2+=fr*(size*(2.2f+.042f*gape+.83f*effort));
  c5-=fr*(size*(3.1f+1.16f*effort));
  float swivel=std::clamp(atan2f(dot(skullZ,ax),dot(skullZ,fr)),-1.24f,1.24f);
  float pitch=std::clamp(dot(skullZ,dy),-.89f,.89f);
  float bendLateral=std::clamp(dot(skullY,ax),-.64f,.64f);
  V chin=skull(0,107.2f+.52f*gape+h.portrait*(4.1f-.094f*gape),68.f-.18f*gape);
  float load[2];
  for(int j=0;j<2;j++){
   float si=j?-1.f:1.f;
   V mastoid=skull(si*51,39,-10),sternum=h.at(si*9,-27,65);
   float extension=dist(mastoid,sternum)/size;
   load[j]=sat(.22f+.37f*ss(91,152,extension)+.38f*pos(-si*swivel)+.22f*pos(si*bendLateral)+.11f*effort);
  }
  // The two heads of each sternocleidomastoid run from behind the ear
  // to the medial clavicle and the manubrium. Their separation narrows
  // upward. Rotation tensions the far strap and compresses the near one.
  auto strap=[&](float a,float v){
   float si=a<0?-1.f:1.f;
   float t=ss(.04f,.677f,v);
   float phase=1.48f-1.327f*t+.11f*si*swivel*(1-t)-.12f*si*bendLateral;
   float d=abs(a)-phase;
   float band=bell((v-.415f)/.219f),pull=load[si<0];
   float width=.136f+.041f*(1.f-pull);
   return band*(.57f+.63f*pull)*(2.36f*bell(d/width)
      +1.09f*bell((d-.32f*t)/.146f)-1.15f*bell((d-.153f)/.116f));
  };
  // Transport a ring down the spine, unwinding the cranial basis into the
  // clavicular basis. Compression shortens the arc and broadens its base.
  struct Course{V centre,side,normal;float rx,rz;};
  auto course=[&](float v){
   float y=mix(-144.f,39.f,v),t=sat((y+144.f)/106.f),w=ss(-65.f,-29.f,y);
   float shift=val(v,{23,22,19,17,18,19.4f,24,31,40,45,47});
   V mid=cubic(top,c2,c5,lower,t);
   mid=mix(mid,h.at(0,y,shift),w);
   V tangent=unit(bez(c2-top,c5-c2,lower-c5,t),dy);
   tangent=unit(mix(dy,tangent,ss(.76f,.12f,v)*(.71f-.31f*compression)),dy);
   float uptake=ss(.78f,.04f,v)*(.76f-.31f*compression);
   V U=unit(mix(ax,skullX,uptake),ax);
   U=unit(U-tangent*dot(U,tangent),ax);
   V N=unit(cross(tangent,U),fr);
   float rx=val(v,{48.7f,46.7f,44.7f,43.6f,44.5f,47.6f,51.7f,58.f,66.f,67.f,61.f});
   float rz=val(v,{45,47.5f,47.5f,46.3f,45.4f,45,45,46,47,47,45});
   float bulk=bell((v-.245f)/.33f);
   rx+=bulk*(running*(3.4f+2.6f*faceTurn)+compression*3.8f+1.77f*effort)-stage*1.8f;
   rz+=bulk*(2.6f*running+2.6f*compression-2.2f*pitch);
   if(f<94){
    float address=ss(94,88,f);
    float reach=bell((y+80)/45);
    float swivel=ss(2,19,abs(ear.x-h.sh.x));
    mid+=ax*(size*address*reach*(-1.9f-1.8f*swivel));
    rx-=address*reach*(.53f+1.17f*swivel);
   }
   rx+=corner*(1.2f+2.0f*bulk);
   rz+=corner*(3.25f+1.7f*bulk);
   mid+=V{-1.7f*bulk+8.f*ss(.08f,.62f,v),0,0}*corner;
   rx-=corner*2.6f*bell((v-.37f)/.2f);
   rz-=corner*2.4f*bell((v-.33f)/.18f);
   float turn=ss(5.f,18.f,h.sh.x-ear.x);
   rx-=h.portrait*bell((y+104.f)/24.f)*(2.12f+1.86f*turn);
   rx+=stage*2.49f*bell((y+95.f)/36.f);
   float bunch=bell((y+82.f)/30.f)*ss(90,94,f)*ss(102,97,f);
   rx+=3.46f*bunch; rz+=2.9f*bunch;
   mid+=fr*(size*1.71f*bunch);
   mid+=ax*size*(h.portrait*(.83f*bell((y+107.f)/19.f)-1.3f*turn*bell((y+83.f)/21.f)));
   return Course{mid,U,N,rx,rz};
  };
  auto throat=[&](float u,float v){
   float a=(u-.5f)*tau,x=sinf(a),z=cosf(a),y=mix(-144.f,39.f,v);
   Course cr=course(v);
   float swell=strap(a,v);
   float voice=bell((x+.04f)/.239f)*ss(.15f,.65f,z);
   float adam=-61.f+.23f*gape+3.8f*pitch-1.35f*effort;
   float larynx=voice*(3.94f*bell((y-adam)/8.7f)-2.08f*bell((y-adam-14)/8.1f));
   float hollow=voice*2.1f*bell((y+30.f)/11.f);
   float nape=ss(.27f,-.72f,z)*bell((v-.45f)/.216f);
   float base=ss(-75.f,-28.f,y)*ss(16.f,-18.f,y);
   float traps=base*(4.9f+5.3f*compression+2.2f*reach[x<0])*sq(x);
   float roll=ss(.19f,.59f,z)*bell((y+82.f-.074f*gape)/29.f);
   float under=roll*(1.8f+4.2f*pos(pitch)+.053f*gape);
   // The tissue below the chin opens with the jaw. The forward part of
   // the hyoid chain swings toward the lower lip when the face turns.
   float submental=ss(.24f,.89f,z)*bell((v-.259f-.00114f*gape)/.183f);
   under+=submental*(2.4f+.051f*gape+2.7f*faceTurn);
   float asym=1.3f*sinf(6*v+.71f)+.32f*sinf(6*a+5*v);
   float side=x*(cr.rx+swell+traps)+asym;
   side+=x*h.portrait*bell((y+85.f)/32.f)*1.63f;
   float forward=z*(cr.rz+swell+nape*5.4f)+larynx-hollow+under-3.5f*ss(-62,12,y)*x*x;
   return cr.centre+size*(cr.side*side+cr.normal*forward+
      skullZ*(submental*(2.1f+4.1f*faceTurn)));
  };
  auto skin=[&](float u,float v,V p,V n){
   float a=(u-.5f)*tau,x=sinf(a),z=cosf(a),y=mix(-144.f,39.f,v);
   float chest=ss(-84.f,-19.f,y),face=ss(.14f,.80f,z);
   V below=(p-chin)/size;
   float dx=dot(below.xy(),unit(skullX.xy(),X));
   float dz=below.y+.0104f*sq(dx);
   float jaw=bell((dz-6.f)/16.f)*bell((dx+5.f)/38.f);
   float base=bell((v-.455f)/.169f);
   float line=strap(a,v);
   float sinew=1.84f*line-2.8f*strap(a+(a<0?.113f:-.113f),v);
   float swallow=.23f*gape+3.8f*pitch-1.35f*effort;
   sinew+=5.1f*bell((y+61.f-swallow)/8.f)*bell((x+.078f)/.189f);
   sinew-=8.6f*bell((y+31.f)/14.f)*bell((x+.052f)/.195f);
   sinew+=4.3f*base*bell((a-.28f+.32f*swivel)/.133f);
   float light=dot(n,h.key);
   float key=9.5f*light+6.f*x*(1-2.f*stage);
   key-=9.2f*ss(.5f,.94f,abs(x))*(1-.72f*faceTurn);
   key-=(8.7f+6.2f*stage)*jaw;
   key+=h.portrait*12.5f*bell((dz-19.f)/14.f)*bell((dx-12.f)/17.f);
   float tendon=bell((y+62.f)/43.f);
   float track=x+.079f+swivel*.17f;
   key+=face*bell((y+54.f)/23.f)*(7.2f*bell((track-.06f)/.103f)-6.8f*bell((track+.088f)/.117f));
   key+=face*ss(-119,-58,y)*ss(24,-6,y)*3.2f*fb(11.f*x, .54f*y);
   key+=stage*(6.5f*ss(-56,-91,y)-11.7f*bell((track+.031f)/.32f)*tendon);
   key+=h.portrait*(-7.9f*bell((x-.525f)/.127f)*tendon+2.3f*bell((y+61.f+7*x)/3.2f));
   key+=face*(1.74f*sinew+3.25f*line);
   key-=running*base*7.2f*ss(.36f,.88f,abs(x));
   float px=dot(p-h.sh,ax)/size;
   float sideLight=ss(-9.f,13.f,px-5.f*sinf(y*.053f)-16.f*swivel);
   float arc=ss(-24.f,-77.f,y);
   float deep=ss(5.f,-29.f,px);
   float daylight=14.56f*sideLight*arc-8.2f*deep*ss(-119,-85,y);
   daylight-=12.1f*bell((px+14.f+.12f*y)/11.f)*bell((y+68.f)/37.f);
   float scarf=bell((px-36.f-.37f*(y+41.f))/15.5f)*bell((y+42.f)/36.f);
   daylight-=35.f*scarf+20.f*bell((px-18.f)/17.f)*bell((y+17.f)/29.f);
   daylight-=11.f*bell((px+26.f)/15.f)*bell((y+44.f)/27.f);
   float groove=abs(x)-.95f+.92f*ss(-135.f,9.f,y);
   daylight+=bell((y+53.f)/38.f)*(5.9f*bell((groove+.13f)/.086f)-9.6f*bell((groove-.05f)/.101f));
   daylight+=3.3f*bell((y+63.f-6.f*sq(x))/.95f)-3.4f*bell((y+65.f-6.f*sq(x))/1.1f);
   key+=daylight*h.portrait;
   if(f<94){
    float lift=ss(94,88,f),move=ss(63,73,f)*ss(91,85,f);
    float band=bell((y+76.f)/38.f);
    key+=lift*band*(-4.2f-9.6f*bell((px-6.1f+.31f*y)/11.1f)
        +9.6f*bell((px-13.4f+.31f*y)/12.3f));
    key+=lift*move*face*band*(9.5f*bell((x+.24f)/.137f)-11.1f*bell((x+.054f)/.19f));
    key-=lift*(5.4f+3.81f*move)*jaw;
   }
   key+=h.portrait*4.92f*bell((y+84.f)/12.f)*bell((px+7.f)/24.f);
   key-=h.portrait*6.f*bell((y+73.f)/6.f)*bell((px+18.f)/21.f);
   key-=h.portrait*7.9f*bell((px-22.f-.134f*y)/17.f)*bell((y+58.f)/31.f);
   key+=h.portrait*face*(5.8f-2.02f*chest);
   // A taut tendon rolls into the clavicle as the face turns.
   float sternum=x+.065f+.33f*swivel-.77f*ss(-32,-107,y);
   key+=h.portrait*(6.1f*bell((sternum+.11f)/.12f)-9.8f*bell(sternum/.1f))*
        bell((y+64)/32.f)*ss(.03f,.41f,-swivel);
   key-=stage*ss(-71,-45,y)*bell((x-.21f)/.26f)*13.2f;
   key+=h.portrait*(2.51f*bell((px+20.f+.68f*y)/5.5f)-3.1f*bell((px+28.1f+.68f*y)/7.6f));
   key+=h.portrait*(4.3f*sideLight*arc-8.6f*bell((y+47.f)/43.f)*bell((px+6.f)/28.f));
   key-=stage*bell((y+32.f)/37.f)*6.7f;
   key-=faceTurn*(3.7f+10.1f*bell((y+45.f)/35.f));
   key+=face*4.4f*bell((x-.29f)/.19f)*bell((y+79.f)/48.f);
   float underside=ss(-51.f,-24.f,y)*ss(-6,38,y);
   key-=13.f*underside+7.f*ss(-5.f,38.f,y);
   float wisp=fb(x*45.f+37.f,y*.62f+7);
   key+=4.9f*(fb(x*11.2f+12.f,y*.14f+12)-.5f)+(4.3f+6.8f*chest)*(wisp-.53f);
   key-=chest*face*(5.1f*bell((x+.21f)/.29f)+7.5f*ss(.62f,.92f,wisp));
   V tone=mix(V{152,119,105},V{151,110,105},chest);
   tone=mix(tone,mix(V{158,120,105},V{146,104,95},chest),running);
   tone=mix(tone,mix(V{171,137,119},V{158,115,101},chest),faceTurn);
   tone=mix(tone,mix(V{151,115,104},V{142,101,95},chest),stage);
   float freckle=fb(52.f*x+9.f,.91f*y)-.5f;
   float mottled=fb(14.6f*x-3.f,.244f*y)-.5f;
   V warmth=V{1.15f,.31f,.04f}*(6.5f*mottled+3.1f*freckle);
   warmth+=V{4.4f,2.4f,.76f}*(h.portrait*(.52f+.48f*arc));
   warmth+=V{3.8f,1.65f,1.1f}*(h.portrait*sideLight*ss(-26.f,-92.f,y));
   warmth+=V{3.5f,3.8f,.9f}*(faceTurn*arc);
   // Local falloff inside the open V and where the hair eclipses the nape.
   float notch=ss(-15.f,18.f,y)*bell((px-4.f)/12.f);
   key-=49.f*notch*h.portrait+23.f*notch*stage;
   key-=ss(.15f,-.63f,z)*ss(.51f,.19f,v)*running*(11.5f+17.f*roll);
   tone=mix(tone,V{152,116,102},corner*.72f);
   key-=corner*(6*bell((y+89.f)/25.f)+4*bell((y+32.f)/32.f));
   key-=corner*9.f*bell((y+52.f)/18.f)*bell((px+24)/17.f);
   return tone+V{1.02f,1.f,.963f}*key+warmth;

  };
  // At the rear the occiput eclipses the skin down to the nape. End the
  // visible surface underneath the hair so the two depth passes can overlap.
  float hairline=ss(122,132,f)*ss(191,182,f)*ss(.43f,.89f,fr.z);
  auto visible=[&](float u,float v){
   float t=hairline*(.32f+.083f*roll-.039f*sq(sinf(tau*u)));
   return mix(t,1.f,v);
  };
  R.sheet(h.big?142:70,h.big?113:52,
    [&](float u,float v){return throat(u,visible(u,v));},
    [&](float u,float v,V p,V n){return skin(u,visible(u,v),p,n);},true);
  // Lining behind the open V, visible only when the head is turned well away.
  R.sheet(19,34,[&](float u,float v){
   float y=mix(-71.f+26.f*corner,36.f,v);
   return mix(P(0,y,-1),P(0,y,1),u)-fr*(size*(46.f+34.f*sq(1-v))*(1.f-.57f*corner));
  },[&](float u,float v,V p,V n){
   return V{124,92,86}*(.82f+.15f*bell((u-.5f)/.56f)-.27f*sq(v));});
  if(h.big&&f<97){
   // Fine, irregular hairs in the hollow above the open top button.
   for(unsigned i=0;i<389;i++){
    float a=.5f+(rand1(61*i+11)-.5f)*.17f;
    float v=.587f+.255f*rand1(27*i+8)+.129f*rand1(i+243);
    float x=(rand1(49*i+3)-.5f)*.018f;
    float dy=.008f+.038f*rand1(38*i+12);
    R.strand(4,[&](float t){
     return throat(a+x*t+.0025f*sinf(t*pi),v+t*dy)+fr*(size*(.4f+.71f*sinf(pi*t)));
    },(.115f+.097f*rand1(i))*size,V{131,100,92}*(.79f+.56f*rand1(i+21)),.097f,3);
   }
  }
  float collarTuck=vault*ss(.64f,.96f,fr.y);
  float profile=faceTurn*ss(-.31f,-.72f,fr.x);
  for(int si:{-1,1}){
   float adjust=stage*ss(531.f,535.f,h.f);
   auto pinch=parkour::collarGrip(h.f,si>0?1:0);
   float high=ss(123,137,f)*ss(210,180,f);
   auto band=[&](float u,float v){
    float a=si*mix(1.19f,pi,u),z=cosf(a);
    float drop=z*15.5f;
    float rise=high*ss(.09f,.65f,u)*(.28f+.72f*roll);
    float bridge=roll*ss(.045f,.56f,u);
    V a0=h.at(sinf(a)*(48.5f+v*11.f),-93+drop+37*v-12.f*rise,
                z*(51.f+v*13.f+bridge*8.f)+13.f-5.f*ss(.51f,0,u));
    a0+=dy*(size*bridge*5.6f);
    a0+=(shoulderLine-ax)*(size*high*sinf(a)*(46.f+v*9.f));
    a0+=ax*(dot(top-h.sh,ax)*.41f*bridge);
    a0+=V{6.5f,1.5f,0}*(corner*(1-.47f*v));
    return a0;
   };
   R.sheet(62,17,band,[&](float u,float v,V p,V n){
    return h.cotton(p,n,8.f+5.f*ss(.2f,.83f,u),.91f-.13f*v);});
   // The fall starts on a continuous fold and turns in a shallow S. Its lower
   // corner floats over the chest and its inner strip rolls into the placket.
   auto freeLeaf=[&](float u,float v){
    float skew=si>0?1.f:-1.f;
    V root=h.at(si*(44.f+10.f*u),-97.f+12.f*u,50.f-38.f*u);
    V turn=h.at(si*(45.f+15.f*u),-85.f+13.f*u,64.f-19.f*u);
    V outer=h.at(si*(43.f+26.f*u),-66.f+12.f*u,80.f+4.f*u);
    V tip=h.at(si*(38.8f+(32.f+3.1f*skew)*u),-47.9f+11.9f*u-6.6f*sinf(pi*u)+1.f*skew,99.f+2.3f*u);
    V q=cubic(root,turn,outer,tip,v);
    q+=h.portrait*size*ax*(si*v*(1.36f+2.45f*u)-1.9f+1.58f*breath);
    q+=h.portrait*size*dy*(si*v*(1.55f+2.7f*u)-2.3f*bell((v-.6f)/.23f));
    q+=fr*(size*(5.3f*sinf(pi*u)*v+4.7f*ss(.07f,.77f,v)*ss(.84f,.01f,u)));
    q+=ax*size*(si*(1.6f*sinf(pi*v)+adjust*(8.5f*u-3.1f)*v));
    q+=ax*(dot(top-h.sh,ax)*.21f*h.portrait*ss(.94f,.11f,v)*ss(.98f,.05f,u));
    if(si>0){
     q-=dy*(size*profile*(3.5f+13.4f*v+3.4f*u*v));
     q+=ax*(size*profile*(8.f*u+4.6f*v));
    }
    q+=V{-.5f,.31f,-1.f}*(size*jump*(10.f+17.f*v));
    q-=fr*(size*(jump*(11.f+18.f*v)+collarTuck*(9.f+30.f*v)));
    q+=dy*(size*jump*(17.f+17.f*v));
    q-=ax*(si*size*jump*(8.6f+8.f*u));
    q-=dy*size*(adjust*(7.f+5.f*u)*v);
    q+=dy*size*(stage*(13.1f-2.21f*si)*(1-.76f*v));
    float lap=h.portrait*ss(.03f,1.f,v);
    q+=ax*size*(lap*si*(1.69f+2.81f*u));
    q+=ax*size*(si<0?-4.52f:-3.1f)*h.portrait*ss(.1f,.91f,v)*(1.18f-.95f*u);
    q+=dy*size*(lap*(si>0?1.31f:-1.7f)+lap*(si<0?2.94f:-2.72f)*sinf(u*pi));
    q+=fr*size*(lap*4.28f*si*bell((u-.19f)/.28f));
    q+=ax*size*(stage*(si<0?-2.3f:1.4f)*ss(.21f,.87f,v));
    // The near collar leaf rolls off the clavicle as the arm crosses
    // the body. Keep its upper seam sewn onto the back collar stand.
    float onRise=ss(417,424,f)*ss(438,431,f);
    float across=ss(426,435,f)*ss(453,447,f);
    q+=V{5.f+3.5f*si*v,4.0f-2.f*u,0}*(corner*(1-.67f*v));
    if(si>0){
       q+=V{2.f+7.f*u-6.f*v,-7.f-5.f*u,-10.f}*(across*ss(0,.83f,v));
       q+=V{6.f*u,-3.f*u,-3}*(v*onRise);
    }else{
       q+=V{-13.f*u+2.f,-14.f-7.f*u,-14.f}*(onRise*(.21f+.79f*v));
       q+=V{5.8f,-2.2f,-3.f}*across;
    }
    return q;
   };
   V catchAt=freeLeaf(.19f,.94f);
   V tug=V{pinch.x-catchAt.x,pinch.y-catchAt.y,-7.f*size}*adjust;
   auto leaf=[&](float u,float v){
    float local=ss(.14f,.94f,v)*(.48f+.52f*bell((u-.19f)/.52f));
    return freeLeaf(u,v)+tug*local;
   };
   R.sheet(44,36,leaf,[&](float u,float v,V p,V n){
    float form=7.1f*bell((u-.32f)/.23f)-10.6f*bell((u-.018f)/.11f)+3.5f*ss(.85f,1.f,v);
    form+=h.portrait*(4.6f+4.3f*u+2.f*si)+corner*4.f;
    float margin=3.3f*bell((u-.95f)/.035f)-2.8f*bell((u-.90f)/.025f);
    return h.cotton(p,n,12.5f+form+margin-3.7f*ss(.39f,.07f,v),1.033f);});
   R.strand(36,[&](float t){return leaf(t,1);},size*.83f,h.blue*1.14f,.12f);
   R.strand(36,[&](float t){return leaf(1,t);},size*.58f,h.blue*1.13f,.14f);
   // The inner collar stand is sewn to the neckline along its whole length.
   // It is visible behind the cheek at grazing angles, particularly in profile.
   R.sheet(23,35,[&](float u,float v){
    float y=mix(-86.f,-35.f,v);
    V a=leaf(.033f,v),b=P(.010f+.037f*(1.f-v),y,si);
    V mid=h.at(si*(45.f+1.5f*v),y+4.f,23.f+v*43.f);
    V q=bez(a,mid,b,u);
    return q-fr*(size*(3.2f+9.5f*h.portrait)*sinf(pi*u));
   },[&](float u,float v,V p,V n){
    float side=ss(.07f,.38f,u)*ss(.96f,.51f,u);
    return h.cotton(p,n,-1.1f,.69f-.249f*side+.082f*v);});
   // The doubled-under lip rolls back beneath the crease. The shadow
   // falls on the cloth below the leaf, rather than on a flat dark insert.
   R.sheet(38,16,[&](float u,float v){
    V a=leaf(u,1),b=leaf(u,.78f)-fr*size*29.f+dy*size*(16.7f-6.2f*u);
    return bez(a,a-fr*(size*8.f)+dy*(size*(9.1f-4.2f*u)),b,v);
   },[&](float u,float v,V p,V n){
    return h.blue*(.51f-.19f*ss(.0f,.43f,v)+.19f*ss(.38f,.98f,v)+.064f*u+.029f*si);});
   auto facing=[&](float u,float v){
    float y=mix(-46.f,94.f,v),flare=ss(57.f,-15.f,y);
    V q=P(u*(.028f+.015f*flare),y,si);
    float turn=ss(-11.f,-46.f,y);
    V topEdge=leaf(.21f*u,1)+fr*(size*.29f);
    V roll=h.at(si*(34.f+11.f*u),-29.f+1.6f*u,93.f-11.f*u-34.f*collarTuck)+tug*.65f;
    q=mix(q,bez(q,roll,topEdge,turn),turn);
    q+=fr*size*(ss(91.f,24.f,y)*(.57f+flare*1.55f*sinf(pi*u))-.44f*u);
    q-=fr*(size*ss(49.f,94.f,y)*1.9f);
    q+=ax*size*(si*1.1f*flare*sinf(pi*u));
    q+=tug*(.39f*ss(61,-12,y)*(1-turn));
    if(si>0)q-=ax*size*(.86f*bell((y-17.f)/21.f)*ss(.81f,.02f,u));
    float tense=h.portrait*bell((y+14.f)/17.f);
    q+=ax*size*si*tense*(2.2f*sinf(pi*u)+3.1f*(si>0)-3.3f*(si<0));
    q+=fr*size*tense*(2.6f*sinf(pi*u)+.89f);
    q+=dy*size*tense*(si<0?-4.1f:3.4f)*u;
    return q;
   };
   R.sheet(23,72,facing,[&](float u,float v,V p,V n){
    float turn=ss(.57f,.14f,v),roll=bell((v-.157f)/.112f);
    float edge=13.3f*bell(u/.087f)-7.1f*bell((u-.23f)/.18f);
    float inner=bell((v-.11f)/.115f);
    edge+=inner*(14.7f*bell((u-.21f)/.26f)-25.9f*ss(.24f,.8f,u));
    edge+=si>0?4.1f*bell((u-.91f)/.061f):-5.6f*bell((u-.89f)/.14f);
    float local=1.f-.18f*roll-.061f*(si<0)*ss(.28f,.73f,v)-.18f*inner*ss(.43f,.75f,u);
    float light=2.7f+edge+roll*(13.f*(1-u)-9.7f*u)+2.4f*turn;
    light+=h.portrait*(9.f*inner*bell((u-.33f)/.34f)-8.f*bell((v-.29f)/.105f)*u);
    return h.cotton(p,n,light,local);});
   R.strand(51,[&](float t){return facing(.01f,.81f*t);},.62f*size,h.blue*(si<0?1.11f:1.18f),.13f);
   // The inside facing unrolls to a wider wedge on the open button side.
   R.sheet(19,34,[&](float u,float v){
    V a=leaf(.07f+u*.33f,1),b=facing(u*.79f,.45f);
    V fold=h.at(si*(32.5f+17.f*u),-17.f+8.2f*u,104.f+1.8f*u-29.f*collarTuck)+tug*.62f;
    V lip=bez(a,fold,b,v);
    lip+=fr*(size*(2.3f*sinf(u*pi)+.63f)*sinf(pi*v));
    return lip;
   },[&](float u,float v,V p,V n){
    float top=ss(.47f,.04f,v);
    float dark=bell((u-.84f)/.276f)*ss(.69f,.21f,v);
    float bright=4.f+8.8f*bell((u-.08f)/.095f)-4.5f*bell((u-.39f)/.13f);
    return h.cotton(p,n,bright,(1.f-.22f*top-.14f*dark)*(si<0?.98f:1.f));});

  }
  // A diagonal rib of doubled fabric lifts away from the breast under
  // each pinch. The return face stays in shade between the leaf and chest.
  if(f>531.f){
   for(int si:{-1,1}){
    auto hand=parkour::collarGrip(f,si>0);
    float grip=ss(531.f,535.f,f);
    float low=si>0?44.f:51.f;
    V end=P(.003f,low,si)-fr*(size*1.86f);
    V catch0=P(.024f,-33.f,si)+fr*(size*4.f);
    V to=V{hand.x,hand.y,catch0.z-size*16.f};
    V anchor=mix(catch0,to,grip);
    auto strip=[&](float u,float t){
     V mid=h.at(si*(23.8f+4.1f*grip+2.7f*si-(si<0?4.2f:0.f)*grip),-9.f+3.6f*si,116.f+13.f*grip);
     V q=bez(end,mid,anchor,t);
     float width=ss(.032f,.48f,t)*ss(1.f,.77f,t);
     q+=ax*(size*si*(18.f*u+2.5f)*width);
     q+=dy*(size*u*10.f*width);
     q+=fr*(size*width*(4.1f*bell((u-.13f)/.18f)-3.5f*bell((u-.59f)/.21f)));
     V panel=P(.017f*u,mix(low,-31.f,t),si);
     return mix(panel-fr*size*1.77f,q,grip*ss(.015f,.30f,t));
    };
    R.sheet(29,43,strip,[&](float u,float v,V p,V n){
     float crease=bell((u-.54f)/.22f)*ss(.07f,.39f,v)*ss(1,.85f,v);
     float form=ss(.065f,.39f,v);
     return h.cotton(p,n,form*(4.f+11.f*bell((u-.096f)/.115f)),1.f-.24f*crease*grip-.057f*form*grip);});
    R.sheet(13,39,[&](float u,float v){
     return mix(strip(1.f,v),P(.079f,mix(low,-37.f,v),si)-fr*size*(1.1f*ss(.38f,.01f,v)),u);
    },[&](float u,float v,V p,V n){
     float tension=ss(.074f,.47f,v)*grip;
     return h.cotton(p,n,2.5f,1.f-tension*(.35f-.36f*ss(.07f,.93f,u)));});
   }
  }
  if(jump>0.f){
   // With his arms thrown up the collar is compressed almost flat against
   // the back of his jaw. Reference the moving head and upper spine, then
   // land the lower edge back on the shirt as the shoulders subside.
   V across=unit(mix(skullX.xy(),unit(ax.xy(),X),.19f),X);
   V falling={-across.y,across.x,0};
   float turn=ss(468,477,f);
   V centre=ear+size*(falling*(83.f+23.f*turn)+across*(6.f+12.f*turn)-Z*(146.f+22.f*turn));
   auto swept=[&](float x,float y,float z){
    return centre+size*(across*x+falling*y-Z*z);
   };
   auto acrossFold=[&](float u,float t,float si){
    float side=(3.6f+33.f*u)*(1.f-.75f*t);
    V root=swept(si*(4.f+29.f*u),-22.1f+9.3f*u,-12.f+3.f*u);
    V under=swept(si*(8.1f+33.f*u),17.f-22.f*u,5.1f+6.f*bell((u-.26f)/.42f));
    V end=swept(si*side+9.f,30.f+7.f*u+2.5f*si,11.f-30.f*u);
    V a1=bez(root,under,end,t);
    return mix(P(.018f*u,mix(-61.f,-3.f,t),si)-fr*size*19.f,a1,jump);
   };
   R.sheet(24,14,[&](float u,float v){
    return mix(acrossFold(0,v,-1),acrossFold(0,v,1),u)+Z*(size*2.7f*sinf(pi*u));
   },[&](float u,float t,V p,V n){return h.blue*(.29f+.62f*t);});
   for(float si:{-1.f,1.f}){
    auto tucked=[&](float u,float v){return acrossFold(u,v,si);};
    R.sheet(32,26,tucked,[&](float u,float v,V p,V n){
     float c=.65f+.46f*bell((u-.3f-v*.29f)/.29f)-.32f*bell((u-.079f)/.086f)+.22f*ss(.61f,.98f,v);
     float fold=.177f*bell((v-.79f+.78f*u)/.094f);
     return h.blue*(c+fold-.184f*bell((v-.66f+.78f*u)/.098f));});
    R.strand(18,[&](float u){return tucked(.15f,u);},size*1.51f,h.blue*1.26f,.11f);
    R.strand(17,[&](float u){return tucked(1,u);},size*1.17f,h.blue*.61f,.13f);
   }
  }
  V pin=P(.011f,-3.f,-1)+fr*(size*(5.2f-12.f*jump));
  R.ell(pin,ax*(3.1f*size),dy*(3.44f*size),fr*(1.34f*size),V{186,181,178},.26f,18);
 }
};
inline void Body::torso(){Shirt(*this).body();}
inline void Body::neckAndCollar(){Shirt(*this).collar();}
inline void Body::trim(){}
}

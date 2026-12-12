#pragma once
#include "rig.h"
// Calibrated double-support, ledge catches and two-hand vault. World +Z is
// away from camera. The hand frame follows the metacarpals, independently of
// forearm direction. All lengths below are in wrist-local anatomical units.
namespace pk {
namespace action_palm {
constexpr float rad=pi/180.f;
struct Palm {
 Body& b;Raster& r;int side;
 V P,arm,root,D,U,N,skin; float f,k,pressure,edge,rail,nearPass,tanSign,veil,pose[18];
 static constexpr V knuckle[]={{51,-18.6f,-.4f},{54,-6,.7f},{51.2f,6.35f,.1f},{44,17.9f,-1.5f}};
 static constexpr float length[5][3]={{24.8f,15.7f,10.1f},{27,17.9f,11.4f},{25.1f,16.4f,10.6f},{20,12.1f,9},{32,19.5f,14.5f}};
 struct Digit{V p[4],up[3];};
 Digit finger[5];
 V point(float x,float y,float z){return root+(D*x+U*y+N*z)*k;}
 V point(V local){return point(local.x,local.y,local.z);}
 float window(float a,float c,float d,float e){return ss(a,c,f)*(1-ss(d,e,f));}
 // Poses for one gesture. Rotation is yaw, elevation and wrist twist in
 // degrees. Fan controls the span between fingers. The last two controls
 // bend the metacarpophalangeal and proximal joints. The distal joint follows.
 struct Key {
  float frame; V angle; float scale,fan,mcp,pip,thumb; V hinge={};
 };
 void gesture(float amount,std::initializer_list<Key> list,float local=1.f){
  if(amount<=0)return;
  auto a=list.begin(),z=a+1;
  while(z+1<list.end() && z->frame<f){++a;++z;}
  float t=sat((f-a->frame)/(z->frame-a->frame));t=mix(t,ease(t),.40f);
  V turn=mix(a->angle,z->angle,t),seat=mix(a->hinge,z->hinge,t);
  float fan=mix(a->fan,z->fan,t),bend=mix(a->mcp,z->mcp,t),curl=mix(a->pip,z->pip,t);
  float thumb=mix(a->thumb,z->thumb,t);
  float load=ss(0,42,curl);
  float aim[]={turn.x,turn.y,turn.z,seat.x,seat.y,mix(a->scale,z->scale,t)*local,
               -10*fan,-2*fan,6*fan,15*fan,bend,curl,.51f*curl,
               .18f+2.4f*load,thumb,6.f+10.f*load,-12,6.f+11.f*load};
  for(int i=0;i<18;i++){
   float delta=aim[i]-pose[i];
   if(i==0||i==2)delta=remainderf(delta,360.f);
   pose[i]+=amount*delta;
  }
 }
 void animate(){
  // Between the deliberate gestures the wrist trails the forearm and the
  // fingers close slightly as the elbow draws back. No hand capture is used.
  float back=ss(-.68f,.62f,b.front.z),swing=ss(-.5f,.7f,dot(arm,b.front));
  V dir=unit(arm+Y*(.23f-.13f*swing),arm);
  float yaw=atan2f(dir.y,dir.x)/rad,elevation=asinf(std::clamp(dir.z,-1.f,1.f))/rad;
  float twist=tanSign*(46+76*back-12*swing);
  float curl=42-16*swing;
  float base[]={yaw,elevation,twist,0,0,b.scale*.935f,-3.3f,-.7f,1.7f,4.4f,
                28-9*swing,curl,.51f*curl,3.f,39,18,-14,16};
  std::copy(base,base+18,pose);
  // The hands swing past the camera. The right turns in, thumb first.
  if(side)gesture(window(121,124,141,147),{
   {123,{49,26,45},.94f,.4f,19,38,38},
   {126,{176,87,110},.85f,.35f,13,21,59,{-4,-3}},
   {128,{192,84,115},.85f,.32f,10,14,53,{-4,-6}},
   {133,{64,72,182},.97f,.45f,48,82,65,{6,-3}},
   {137,{85,58,166},1.01f,.41f,48,79,64,{-2,-6}},
   {140,{82,51,153},1.f,.45f,43,75,57,{1,-6}},
   {144,{74,39,154},1.f,.51f,36,62,55,{5,3}}},b.scale);
  else gesture(window(121,124,143,147),{
   {123,{90,9,-74},.98f,.39f,17,27,43},
   {126,{143,-8,-143},1.15f,.85f,4,8,55,{-2,6}},
   {130,{86,0,-123},1.01f,.48f,18,23,46,{7,8}},
   {134,{67,72,-147},.91f,.72f,5,12,50,{6,-1}},
   {137,{73,65,-139},.94f,.79f,7,13,49,{6,0}},
   {139,{81,-12,-137},1.065f,.68f,11,17,50,{5,3}},
   {143,{93,-14,-116},1.15f,1.25f,23,39,44,{4,9}},
   {146,{101,6,-96},1.02f,.74f,19,27,44,{3,7}}},b.scale);
  // Two successive floor plants. The planted palm stays low as the elbow
  // travels over it. Its mate swings through, then takes the weight.
  if(side)gesture(window(144,148,179,184),{
   {146,{104,22,79},.51f,.45f,17,22,44},
   {151,{181,41,68},.47f,.90f,0,1,56,{0,4}},
   {153,{185,44,64},.45f,.99f,0,1,58,{-6,3}},
   {157,{181,47,66},.45f,1.05f,0,1,62,{3,14}},
   {160,{182,51,63},.45f,1.04f,1,2,64,{7,11}},
   {163,{83,58,52},.445f,.48f,22,25,34,{3,3}},
   {166,{29,65,52},.426f,.43f,17,20,35,{0,0}},
   {168,{31,20,-51},.46f,.67f,5,9,51,{1,9}},
   {169,{13,-12,-57},.48f,.93f,0,1,62,{2,13}},
   {171,{12,-8,-60},.50f,.96f,0,1,62,{1,9}},
   {175,{14,-14,-58},.50f,.91f,0,1,59,{4,7}},
   {177,{24,-22,-52},.47f,.75f,14,18,53,{2,6}},
   {181,{85,-36,-28},.41f,.42f,21,27,44}});
  else gesture(window(144,148,180,184),{
   {146,{110,22,-40},.51f,.62f,14,22,45,{3,7}},
   {152,{212,31,-32},.46f,.74f,9,16,52,{-2,3}},
   {158,{174,49,-64},.45f,.82f,0,1,70,{1,7}},
   {161,{182,37,-62},.45f,.84f,0,1,77,{3,7}},
   {166,{183,41,-64},.46f,.82f,0,1,79,{4,8}},
   {172,{182,35,-64},.445f,.90f,0,1,74,{4,9}},
   {173,{163,25,-100},.445f,1.05f,2,5,76,{4,9}},
   {175,{91,12,-132},.44f,.94f,9,16,56,{0,6}},
   {178,{166,57,-78},.405f,.46f,11,19,45,{-3,2}},
   {181,{232,43,-103},.39f,.34f,18,26,42}});
  // First grab from behind, two sequential releases, and the next catch.
  if(f<256.5f){
   if(side)gesture(ss(197,201,f),{
    {201,{129,-8,124},.242f,.24f,56,76,38},
    {206,{146,-18,149},.22f,.22f,61,73,35,{1,2}},
    {210,{219,26,96},.235f,1.05f,7,12,56,{-2,-2}},
    {212,{205,8,79},.236f,.82f,4,9,53,{-3,-1}},
    {215,{191,1,66},.231f,.41f,29,31,45,{-3,-1}},
    {218,{192,-6,63},.23f,.41f,35,37,43,{-2,0}},
    {223,{93,-34,154},.229f,.52f,14,20,49,{0,2}},
    {228,{81,-21,209},.234f,.55f,8,14,49,{0,2}},
    {233,{39,-24,303},.24f,.48f,37,23,42,{0,2}},
    {240,{15,-19,300},.248f,.42f,55,29,40,{0,1}},
    {250,{4,-10,296},.259f,.36f,60,34,32,{1,1}},
    {256,{-7,-6,298},.265f,.35f,63,32,30,{2,0}}});
   else gesture(ss(197,201,f),{
    {201,{232,-14,-92},.221f,.26f,51,69,41},
    {206,{218,-26,-96},.221f,.31f,43,62,44},
    {210,{242,-15,-39},.224f,1.09f,4,8,56,{0,-2}},
    {212,{195,-14,-47},.218f,.9f,4,10,55,{-2,-1}},
    {215,{199,-9,-49},.207f,.45f,38,37,48,{1,1}},
    {220,{191,-14,-52},.21f,.44f,41,39,44,{1,2}},
    {225,{177,-22,-62},.206f,.45f,43,38,44,{2,2}},
    {229,{72,-29,-159},.228f,.52f,26,38,49,{1,4}},
    {235,{30,-25,-295},.24f,.56f,38,31,51,{0,2}},
    {242,{12,-14,-290},.25f,.48f,59,28,46,{0,1}},
    {250,{8,-9,-288},.255f,.46f,63,30,42,{0,1}},
    {256,{6,-5,-289},.26f,.44f,66,29,39,{1,0}}});
  }else{
   // Release at the glass. The far hand hangs on until the near hand fans
   // out, passes underneath, then both sets of fingertips swing up.
   if(side)gesture(1-ss(284,288,f),{
    {257,{-30,-20,-62},.277f,.22f,39,52,34,{4,2}},
    {261,{-25,-10,-39},.298f,.50f,4,7,38,{-2,1}},
    {263,{-7,-8,-45},.292f,.54f,6,9,36,{0,1}},
    {264,{8,-16,-132},.285f,.71f,6,9,43,{0,1}},
    {267,{115,-18,-153},.302f,1.35f,3,6,57,{0,4}},
    {272,{108,3,-136},.304f,1.38f,6,9,68,{-1,5}},
    {275,{117,-12,-169},.313f,1.26f,5,7,73,{0,3}},
    {278,{165,-29,-218},.29f,.72f,19,32,44,{1,5}},
    {281,{230,-12,-166},.32f,.83f,8,13,49,{-2,-7}},
    {285,{272,-4,-117},.31f,.57f,8,16,44,{1,-6}}});
   else gesture(1-ss(284,288,f),{
    {257,{-42,-19,45},.267f,.22f,36,58,35},
    {275,{-41,-22,39},.282f,.25f,28,45,37,{1,0}},
    {280,{-75,-6,89},.31f,.46f,2,7,42,{4,-4}},
    {285,{-144,-24,74},.30f,.5f,14,24,42,{-2,-1}}});
  }
  // Thumb rides below the sloping rail. Its four neighbours slide together.
  if(!side)gesture(window(340,344,366,369),{
   {343,{4,-9,91},.22f,.27f,13,19,55,{-3,-5}},
   {347,{2,-15,74},.215f,.29f,6,12,68,{2,2}},
   {351,{17,-16,48},.222f,.29f,6,11,82,{2,3}},
   {358,{21,-12,53},.19f,.25f,8,12,78,{0,3}},
   {366,{23,-9,67},.18f,.27f,8,16,68,{-2,3}}});
  // Pushing to air. Palms open during the reach so the knuckles
  // arc across the top of the wall before the wrists begin to flatten.
  if(side)gesture(window(384,389,393,395),{
    {387,{65,-24,-2},.26f,.54f,31,32,43},
    {389,{18,-48,-41},.28f,.51f,26,25,49},
    {390,{-57,-54,-75},.303f,.51f,26,27,44},
    {392,{-71,-41,-71},.321f,.67f,13,14,57},
    {393,{-24,-47,-85},.338f,.7f,10,12,62},
    {395,{-8,-65,-168},.335f,.84f,8,11,58}});
  else gesture(window(385,389,393,395),{
    {389,{86,-22,45},.27f,.60f,31,24,55},
    {390,{77,-41,53},.284f,.57f,28,24,61},
    {392,{-46,-76,102},.338f,.62f,21,27,56},
    {393,{-63,-71,121},.349f,.73f,15,16,59},
    {395,{-38,-56,155},.34f,.61f,8,14,63}});
  // Front vault. The two hands hinge independently over the top edge.
  float hit=side?399.f:400.f;
  gesture(window(393,395,409,412),{
   {394,{side?-22.f:-66.f,-62,side?-141.f:135.f},.323f,.77f,8,12,60},
   {397,{side?94.f:24.f,side?-49.f:-69.f,side?4.f:73.f},.31f,.84f,5,10,71},
   {hit-1,{side?103.f:41.f,-61,side?11.f:45.f},.324f,.83f,9,13,74,side?V{1,3}:V{2,-1}},
   {hit,{side?84.f:65.f,-67,side?-8.f:26.f},.341f,.63f,43,34,78,{0,0}},
   {402,{side?83.f:70.f,-67,side?-7.f:20.f},.344f,.56f,49,36,80,{0,0}},
   {405,{side?86.f:76.f,-68,side?-6.f:16.f},.347f,.55f,51,35,78,{0,0}},
   {406,{side?89.f:83.f,-61,side?-4.f:13.f},.344f,.64f,32,29,70,{0,0}},
   {407,{97,-27,8},.35f,.78f,10,14,64,{0,2}},
   {410,{111,-17,19},.345f,.58f,12,18,55}});
  // Running out of the vault, the inside arm crosses a bent knee. The
  // little finger leads the return swing, the opposite hand closes briefly.
  if(side)gesture(window(409,413,438,442),{
   {413,{149,13,42},1.02f,.66f,17,28,50},
   {418,{89,39,35},1.01f,.46f,31,30,41},
   {421,{80,28,23},.99f,.32f,37,48,48},
   {425,{4,-7,-38},1.16f,.31f,63,81,33,{3,2}},
   {428,{-10,5,-29},1.13f,.29f,68,86,28,{3,2}},
   {431,{102,24,54},.97f,.34f,32,47,38},
   {435,{102,26,75},.95f,.33f,18,29,34},
   {439,{116,27,86},.97f,.34f,30,43,40}},b.scale);
  else if(f<464.5f)gesture(ss(409,412,f),{
   {412,{84,-26,20},1.03f,.55f,19,32,46},
   {416,{70,-11,48},1.09f,.75f,21,34,49,{2,4}},
   {419,{69,-8,54},1.09f,.71f,25,38,52,{2,2}},
   {424,{54,-12,65},1.06f,.55f,20,30,40,{1,4}},
   {428,{42,-13,69},1.075f,.47f,13,22,33,{3,5}},
   {430,{31,-16,53},1.10f,.48f,17,25,45},
   {433,{185,-28,-24},1.04f,.34f,21,31,35},
   {436,{161,-21,-67},1.11f,.42f,24,37,42},
   {439,{86,-31,-122},1.07f,.42f,21,41,37},
   {443,{7,-15,-31},1.01f,.30f,54,74,29,{0,4}},
   {445,{63,29,-54},.99f,.34f,56,72,34},
   {448,{98,43,-88},1.f,.31f,39,51,36,{0,3}},
   {450,{119,44,-56},.96f,.49f,23,39,38},
   {452,{189,47,-131},1.04f,.35f,29,37,36},
   {455,{186,89,-14},.95f,.26f,52,67,30,{6,-4}},
   // The upper hand rolls out from behind the cuff. The edge of the
   // index leads, then the thumb opens below it alongside the rising shoe.
   {457,{203,85,-4},.952f,.24f,19,24,22,{5,-6}},
   {458,{205,74,38},.97f,.19f,8,11,25,{-2,-8}},
   {459,{219,62,77},.975f,.16f,6,10,27,{-2,-3}},
   {461,{210,39,122},1.025f,.17f,13,23,34,{0,5}},
   {463,{211,24,175},1.125f,.34f,43,52,38,{0,4}},
   {464,{206,21,180},1.125f,.39f,43,49,38,{0,3}}},b.scale);
  if(side&&f<464.5f)gesture(ss(440,442,f),{
   {442,{129,-13,144},1.14f,.42f,17,26,41,{-4,12}},
   {444,{182,-24,145},1.21f,.48f,14,21,48,{-4,4}},
   {447,{234,-11,151},1.41f,.56f,4,6,49,{-8,-1}},
   {449,{235,-13,144},1.34f,.46f,9,12,45,{-13,-8}},
   {452,{198,-10,129},1.17f,.56f,12,22,57,{-10,1}},
   {455,{157,-34,74},1.f,.34f,42,53,38,{-6,2}},
   // The low palm recedes into depth as the elbow straightens. Keep a
   // loose arc at the knuckles as the individual fingertips trail outward.
   {457,{150,-47,58},.891f,.41f,34,42,25,{-3,-2}},
   {460,{119,-51,47},.874f,.62f,27,38,23,{-2,-3}},
   {462,{91,-51,60},.871f,.78f,24,35,28,{2,-1}},
   {464,{85,-57,54},.872f,.83f,21,33,29,{0,0}}},b.scale);
  if(f>=464.5f&&f<484){
   // Camera cut. The closer arm sweeps overhead, the other passes behind
   // the hip. Unwind the closing fingers as air catches the falling arms.
   if(side)gesture(1,{
    {465,{-50,-21,-16},.838f,.21f,62,78,29},
    {468,{-79,-26,-9},.817f,.22f,60,76,29},
    {471,{-129,-27,21},.82f,.23f,57,73,29,{1,0}},
    {474,{-164,-37,26},.82f,.31f,44,59,29,{1,-1}},
    {477,{-199,-44,47},.838f,.36f,32,43,25,{1,-1}},
    {481,{-231,-39,58},.898f,.45f,23,38,29}},b.scale);
   else gesture(1,{
    {465,{-65,-21,21},.849f,.34f,55,71,26},
    {467,{-50,4,27},.85f,.32f,55,70,27},
    {469,{-9,58,7},.84f,.36f,48,56,31},
    {471,{96,77,-33},.84f,.28f,42,55,30},
    {475,{108,50,-61},.90f,.40f,31,43,34},
    {480,{95,20,-81},.95f,.48f,23,35,38}},b.scale);
  }
 }
 Palm(Body& body,int j):b(body),r(body.R),side(j),P(body.pose[lw+j]),arm(unit(P-body.pose[le+j],Y)),f(body.f),tanSign(j?1.f:-1.f){
  animate();
  k=std::clamp(pose[5],.65f*b.scale,1.55f*b.scale);
  // On the entrance the right hand passes much closer to the lens than
  // the chest. The wrist and palm use the same perspective ramp as the cuff.
  nearPass=side?window(118,120,121,125):0;
  k*=1+.60f*nearPass;
  if(nearPass>0){
   // At the whip-pan the flexed thumb lies close to the palm and the long
   // fingers trail off the lower edge of the frame.
   float w=window(118,119.5f,122,124.5f);
   pose[0]=mix(pose[0],ramp(f,{{119,83},{120,78},{121,70},{122,61},{123,54}}),w);
   pose[1]=mix(pose[1],-17.f,w);pose[2]=mix(pose[2],13.f,w);
   pose[10]=mix(pose[10],11.f,w);pose[11]=mix(pose[11],16.f,w);
   pose[12]=mix(pose[12],9.f,w);pose[14]=mix(pose[14],21.f,w);
   pose[15]=mix(pose[15],18.f,w);pose[16]=mix(pose[16],-20.f,w);
   pose[17]=mix(pose[17],18.f,w);
  }
  if(side){
   float pull=window(124,125,127,129);
   pose[4]-=10.f*pull;pose[10]-=9.f*pull;
   pose[15]-=11.f*pull;
   // The index stays open a fraction longer as the last three fingers curl.
   float chase=window(445,448,452,454);
   pose[6]-=7.2f*chase;pose[14]-=10.f*chase;pose[15]+=9.f*chase;
   pose[7]+=2.f*chase;pose[9]-=4.f*chase;
   k*=1-.031f*window(444,446,450,453);
  }
  pressure=side?max(window(148,151,160,162),window(167,169,175,179)):window(155,159,172,174);
  rail=window(side?397:398,side?399:400,405,407);
  edge=max(window(232,238,257,side?259:278),rail);
  edge=max(edge,window(211,213,side?218:226,side?220:229));
  if(!side)edge=max(edge,window(345,349,364,368));
  float hang=window(238,243,256,257);
  if(side)k*=1-.037f*window(167,170,176,179);
  k*=1+.052f*window(231,239,256,257);
  if(side)k*=1+.047f*window(235,243,256,257);
  else pose[14]-=13.5f*hang;
  float spread=side?.19f*window(167,170,176,180)+.12f*window(265,267,275,277):0;
  for(int i=6;i<=9;i++)pose[i]*=1+spread;
  // Adduction pulls the thumb across the proximal fingers in a fist.
  float fist=ss(38.f,68.f,pose[10])*ss(46.f,78.f,pose[11]);
  pose[14]=mix(pose[14],24.f,fist);pose[15]=mix(pose[15],31.f,fist);
  pose[16]=mix(pose[16],-31.f,fist);pose[17]=mix(pose[17],23.f,fist);
  if(side){
   float load=window(168,171,176,179);
   for(int n=6;n<10;n++)pose[n]*=1-.14f*load;
   float open=window(131,134,139,144);
   // The web sweeps across the carpal arch as the palm turns in.
   pose[14]=mix(pose[14],100.f,open);pose[15]=mix(pose[15],19.f,open);
   pose[16]=mix(pose[16],-21.f,open);pose[17]=mix(pose[17],16.f,open);
   pose[14]-=12*load;k*=1-.047f*load;
   pose[6]-=7.f*window(449,451,452,454);
  }
  if(!side){
   float curl=window(411,415,419,423);
   pose[14]=mix(pose[14],70.f,curl);pose[15]=mix(pose[15],6.f,curl);
   pose[16]=mix(pose[16],-14.f,curl);pose[17]=mix(pose[17],-28.f,curl);
   float close=window(419,423,428,431);
   pose[14]=mix(pose[14],52.f,close);pose[15]=mix(pose[15],2.f,close);
   pose[16]=mix(pose[16],-10.f,close);pose[17]=mix(pose[17],-16.f,close);
   float catchShoe=window(457,459,461,463);
   pose[15]=mix(pose[15],6.f,catchShoe);
   pose[16]=mix(pose[16],-13.f,catchShoe);
   pose[17]=mix(pose[17],-3.f,catchShoe);
   float withdraw=window(461,463,464,464.5f);
   pose[16]-=withdraw*11;pose[17]+=withdraw*6;
  }else{
   float relax=window(456,459,464,464.5f);
   pose[13]=mix(pose[13],.45f,relax);
   pose[14]=mix(pose[14],22.f,relax);
   pose[15]=mix(pose[15],17.f,relax);
   pose[16]=mix(pose[16],-23.f,relax);
   pose[17]=mix(pose[17],11.f,relax);
  }
  if(f>=464.5f&&f<=483){
   float tuck=1.f-ss(472,479,f);
   pose[14]=mix(pose[14],22.f,tuck);
   pose[15]=mix(pose[15],31.f,tuck);
   pose[16]=mix(pose[16],-30.f,tuck);
   pose[17]=mix(pose[17],22.f,tuck);
  }
  float a=pose[0]*rad,e=pose[1]*rad,t=pose[2]*rad;
  float ca=cosf(a),sa=sinf(a),ce=cosf(e),se=sinf(e),ct=cosf(t),st=sinf(t);
  D={ca*ce,sa*ce,se};
  V sideAxis=V{-sa,ca,0}*tanSign,backAxis={-ca*se,-sa*se,ce};
  U=sideAxis*ct+backAxis*st;N=sideAxis*st-backAxis*ct;
  root=P+V{pose[3],pose[4],arm.z*k*6.f};
  skin=b.skin;
  veil=side?0.f:.83f*window(148,153,162,167);
  // Light cools behind the frosted balustrade. The glass itself belongs to
  // the architecture cover pass and is applied only once by the print camera.
  skin=mix(skin,side?V{138,91,87}:V{151,105,103},window(124,130,142,147));
  if(!side)skin=mix(skin,V{127,87,85},window(128,132,136,139));
  if(side)skin=mix(skin,V{151,104,97},nearPass);
  if(side)skin=mix(skin,V{169,119,111},window(440,445,454,462));
  skin=mix(skin,V{125,88,77},window(207,212,224,231));
  skin=mix(skin,V{112,76,66},window(338,344,366,374));
  skin=mix(skin,V{134,98,94},window(142,151,177,184));
  if(side)skin=mix(skin,V{149,110,106},window(164,168,175,180));
  V warm=mix(V{126,90,77},side?V{144,105,92}:V{136,97,84},ss(245,254,f));
  skin=mix(skin,warm,window(229,235,256,257));
  skin=mix(skin,V{134,104,98},window(256,260,282,289));
  if(side)skin=mix(skin,V{154,122,114},window(258,260,264,267));
  skin=mix(skin,side?V{137,94,88}:V{145,105,97},window(390,398,407,413));
  skin=mix(skin,side?V{151,108,104}:V{151,110,105},window(410,414,438,444));
  if(!side)skin=mix(skin,V{153,106,102},window(435,442,464,465));
  if(side)skin=mix(skin,V{145,103,97},window(452,455,464,465));
  if(!side)skin=mix(skin,V{179,131,123},window(453,456,464,465));
  if(side)skin=mix(skin,V{144,111,103},window(455,458,464,464.5f));
  skin=mix(skin,V{101,73,71},window(464,465,472,479));
  if(side)skin=mix(skin,V{134,109,102},window(470,474,480,483));
  skin=mix(skin,V{147,143,141},veil);
  for(int i=0;i<5;i++){
   auto& g=finger[i];g.p[0]=i<4?point(knuckle[i]):point(12,-12,-3);
   if(i<4)g.p[0]+=N*(rail*k*(i==1?3.9f:i==0?3.f:i==2?2.6f:.45f));
   float bend=0;
   for(int j=0;j<3;j++){
    float s;
    if(i==4){
     s=-rad*(pose[14]+pose[16]*(j==0?0:j==1?1:1.5f));
     bend=rad*(pose[15]+pose[17]*(j==0?0:j==1?.5f:1.5f));
    }else{
     s=rad*pose[6+i];bend+=rad*(pose[10+j]+pose[13]*(i-1.5f)*(j==0?1.f:j==1?.4f:.1f));
    }
    if(side&&i==0){
     float point=window(422,425,428,431);
     bend-=rad*point*(j==0?41.f:j==1?48.f:22.f);
     s-=rad*point*4.f;
    }
    if(side&&i==0)bend-=rad*(j==0?16.f:j==1?26.f:9.f)*window(129,132,139,144);
    if(side&&i>0&&i<4)bend+=rad*(j==0?3.f:j==1?5.f:2.f)*window(129,132,139,144);
    if(i<4){
     // During the tuck the ring and little fingers are already folding
     // while the index still trails the arm. The shoe hand opens sooner.
     if(f>456&&f<465){
      float trail=side?window(456,460,464,464.5f):window(457,460,462,464.5f);
      // The four fingertips briefly converge over the toe.
      if(!side)s+=rad*window(458,460,461,463)*(i==0?2.f:i==1?.7f:i==2?-1.f:-4.f);
      if(side){
       bend-=trail*rad*(j==0?3.6f:j==1?6.7f:2.f);
       s+=trail*rad*(i==0?-2.f:i==1?-.5f:i==2?1.f:3.2f);
      }
      float extra=side?(i==0?-8.f:i==1?-4.f:i==2?4.f:8.f)
                      :(i==0?-1.f:i==1?0.f:i==2?.5f:1.f);
      bend+=trail*rad*extra*(j==0?1.f:j==1?.47f:.18f);
      s+=trail*rad*(side?(i==0?-1.f:i==1?-2.f:i==2?1.f:2.f):0.f);
     }
     float chase=side?window(448,451,452,454):window(140,142,145,147);
     bend+=rad*chase*(i==0?-8.f:i==1?2.f:i==2?5.f:7.f);
     float swing=side?0:window(412,415,426,430);
     bend+=rad*swing*(i==0?-3.f:i==1?3.f:i==2?4.f:6.f)*(j==0?1.f:.5f);
     float cling=window(234,240,256,257);
     bend+=rad*cling*(i==0?-5.f:i==3?5.f:0.f)*(j==0?1.f:.4f);
     s+=rad*window(264,267,275,278)*(side?(i==0?-5.f:i==3?6.f:1.f):0);
    }
    if(i==4)bend+=rail*rad*(j==0?-13.f:j==1?-3.f:20.f);
    V along=D*cosf(s)+U*sinf(s);
    V tangent=along*cosf(bend)-N*sinf(bend);
    // A loaded grip turns the distal phalanges slightly toward the thumb.
    if(i<4&&rail>0){
     float hook=(j==0?.175f:j==1?-.33f:-.76f)-.072f*(i-1.3f);
     tangent=unit(tangent+U*(rail*hook),tangent);
    }
    g.up[j]=along*sinf(bend)+N*cosf(bend);
    g.p[j+1]=g.p[j]+tangent*(length[i][j]*k);
    if(i==4&&rail>0){
     // The thumb pad bears against the cap. Clamp its vertical reach, then
     // let it slide sideways along the metal without shortening the bone.
     float span=length[i][j]*k;
     float dy=mix(tangent.y*span,root.y+(j==0?8.f:j==1?13.f:15.f)*k-g.p[j].y,rail);
     dy=std::clamp(dy,-span,span);
     V across=unit(V{tangent.x,0,tangent.z},X*tanSign);
     g.p[j+1]=g.p[j]+across*sqrtf(pos(span*span-dy*dy))+Y*dy;
    }
    if(pressure>0){
     // A low arch of bone above the surface, with the pads brought level.
     float clearance=(i==4?1.2f:.7f)-2.3f*j;
     float span=length[i][j]*k;
     float height=mix(dot(tangent,N)*span,k*clearance-dot(g.p[j]-root,N),pressure);
     height=std::clamp(height,-span,span);
     V travel=unit(tangent-N*dot(tangent,N),along);
     g.p[j+1]=g.p[j]+travel*sqrtf(pos(span*span-height*height))+N*height;
    }
   }
  }
 }
 V tone(V p,V n,float exposure,float flecks=0,float blush=0){
  float key=dot(n,b.key);
  // Cool sky fill, directional warmth and a soft oil highlight. Pores move
  // with the palm frame. The darker flank rolls beneath the thenar mound.
  float diffuse=.936f+.205f*key-.075f*n.y;
  diffuse-=.042f*window(128,131,136,141)*ss(.21f,-.81f,dot(n,N));
  diffuse-=.12f*(1-ss(.05f,.76f,-n.z));
  float sheen=powf(pos(dot(n,unit(b.key+F))),17);
  V local=(p-root)/k;
  float salt=5.5f*(fb(dot(local,D)*.53f,dot(local,U)*.52f+dot(local,N)*.32f)-.5f);
  V col=skin+V{5,-2,-1}*blush;
  V lit=col*diffuse+V{17,18,20}*sheen+grey*(flecks+salt);
  lit+=V{-1,1.5f,3.5f}*ss(-.27f,.82f,-n.x);
  return mix(lit*exposure,skin,veil*.83f);

 }
 void wrist(){
  // The carpal arch rolls away from the forearm on impact. Carry a rounded
  // short wrist inside the hollow cuff rather than extending fingers from it.
  V start=P-arm*(11*b.scale);
  V dest=root+D*(8*k);
  V span=unit(dest-start,arm);
  V side1=ortho(U,span),side2=unit(cross(span,side1),F);
  float radius=18.2f*min(b.scale*(1+.60f*nearPass),k)*(1+.43f*nearPass);
  if(side)radius*=1+.13f*window(456,459,464,464.5f);
  r.sheet(20,10,[&](float u,float v){
   float a=u*tau;
   V center=bez(start,P+arm*(2*b.scale),dest,v);
   V radial=side1*cosf(a)+side2*(sinf(a)*(.89f-.13f*v));
   return center+radial*(radius*(1+.09f*bell((v-.75f)/.18f)));
  },[&](float u,float v,V p,V n){
   float shade=.54f+.38f*ss(.04f,.75f,v);
   return tone(p,n,shade,1.5f*cosf(5*tau*u));
  },true);
  if(!side&&((f>=239&&f<=256)||(f>=398&&f<=408))){
   V h=perp(arm),v=unit(cross(h,arm),F);
   r.sheet(22,5,[&](float u,float t){
    float a=u*tau;float d=(19.7f+.57f*bell((t-.85f)/.17f))*b.scale;
    return P+arm*((t*6.2f-1.4f)*b.scale)+(h*cosf(a)+v*sinf(a))*d;
   },[&](float u,float v,V p,V n){return V{39,39,42}+grey*(18.f*pos(dot(n,b.key))+45.f*bell((v-.82f)/.13f));},true);
  }
 }
 void palm(){
  // The cross-section broadens across the metacarpals, narrows toward the
  // little finger, and rolls into a shallow transverse hollow on the palm.
  r.sheet(32,20,[&](float u,float v){
   float a=u*tau,c=spow(cosf(a),.84f),s=spow(sinf(a),.83f);
   float width=val(v,{.1f,15.8f,19.7f,22.4f,25.0f,26.5f,26.7f,26.3f,25.1f,20.f,.1f});
   float thick=val(v,{.1f,12.5f,15.f,14.7f,13.5f,12.2f,11.4f,10.7f,9.65f,7.f,.1f});
   float x=-10+70*v-5.4f*ss(.42f,.91f,v)*max(0.f,c);
   float y=c*width*(.974f+.055f*edge+.235f*nearPass)-.8f;
   float z=s*thick*(1+.11f*edge+.34f*nearPass);
   if(s>0){
    for(auto& m:knuckle){
     float dy=y-m.y*(.61f+.39f*v);
     z+=1.10f*bell(dy/2.25f)*ss(.21f,.61f,v);
     z+=1.83f*bell(dy/5.3f)*bell((x-m.x)/5.9f)*(1+.35f*rail);
    }
    z-=.0016f*y*y;
   }else{
    z+=2.4f*bell((x-32)/14)*bell(y/11);
    z-=2.1f*bell((y+12)/8)*bell((x-24)/14);
    z-=1.8f*bell((y-14)/8)*bell((x-24)/20);
   }
   z=mix(z,max(-10.8f,z*.84f),pressure);
   return point(x,y,z);
  },[&](float u,float v,V p,V n){
   float dorsum=ss(-.08f,.6f,dot(n,N));
   V h=(p-root)/k;
   float x=dot(h,D),y=dot(h,U);
   float tremor=2.9f*sinf(7*tau*u+6*v)+1.6f*sinf(19*tau*u+8*v);
   float crease=bell((v-.28f-.017f*cosf(tau*u))/.026f);
   float heel=ss(.02f,.35f,v);
   float tuck=rail*(.034f+.075f*ss(.55f,.95f,v))+.054f*edge*(1-heel);
   float ridge=bell((v-.67f)/.21f)*pos(sinf(u*tau))*max(edge,pressure);
   float rope=0;
   for(auto& m:knuckle){
    float d=y-m.y*(.61f+.39f*v);
    rope+=bell((d+.9f)/1.9f)-.92f*bell((d-2.6f)/2.2f);
   }
   float band=ss(.24f,.46f,v)*(1-ss(.72f,.91f,v));
   float life=bell((y+1+.015f*sq(x-32)) /1.44f)*bell((x-27)/17);
   float heart=bell((x-40+.22f*y+.007f*y*y)/1.57f)*bell((y-4)/19);
   float head=bell((x-34-.16f*y+.009f*y*y)/1.56f)*bell((y+1)/15);
   float arc=(13*life+17*heart+13*head)*(1-dorsum);
   float glint=dorsum*(2+10*rope*band)+6*ridge;
   float web=.15f*bell((y+12)/6.f)*bell((x-35)/13.f)*(1-dorsum);
   return tone(p,n,.768f+.226f*heel-tuck-web,tremor*dorsum-17*crease+glint-arc,(1-dorsum)*.62f);
  },true);
  // The fleshy thenar pad follows thumb opposition. Link the first web to
  // the index base, with the gap beginning proximal to the distal knuckle.
  auto& t=finger[4];V met=t.p[1]-t.p[0];V axis=unit(met,D);
  V padNormal=ortho(N,axis);
  V broad=unit(cross(axis,padNormal),U);
  V c=t.p[0]+met*.32f-N*(2.8f*k);
  r.sheet(22,12,[&](float u,float v){
   float a=u*tau,t=(v-.5f)*pi,h=cosf(t);
   return c+axis*(20.4f*k*sinf(t))+broad*(h*cosf(a)*(11.4f+edge)*k)
     +padNormal*(h*sinf(a)*(10.15f+1.2f*edge)*k*(1-.16f*pressure));
  },[&](float u,float v,V p,V n){
   float fold=bell((v-.59f-.034f*sinf(u*tau))/.059f);
   return tone(p,n,.93f-.086f*rail-.15f*abs(2*v-1),-9.f*fold,.3f);
  },true);
  V web=mix(t.p[0],t.p[1],.64f),other=point(42,-17,-1);
  V dir=unit(other-web,D),q=ortho(N,dir);
  r.ell((other+web)*.5f,dir*(.55f*dist(web,other)),unit(cross(dir,q),U)*((8.5f+1.5f*edge)*k),q*((6.75f+1.75f*edge)*k),skin*(.90f-.12f*rail),.14f,16);
 }
 void digit(int i){
  const bool thumb=i==4;auto& g=finger[i];
  float size=(thumb?1.18f:i==3?.85f:i==2?.965f:1.f);
  size*=1+.048f*rail+.056f*edge-(side?.095f*window(264,266,284,287):0);
  if(side)size*=1-.066f*window(443,446,450,454)+.077f*nearPass;
  V T[3],L[3];
  for(int j=0;j<3;j++){T[j]=unit(g.p[j+1]-g.p[j],D);L[j]=ortho(g.up[j],T[j]);}
  // A single swept surface passes through the three bones, with a short
  // rounded pulp beyond the fingertip. Tangents are averaged at the joints.
  auto frame=[&](float v,V& center,V& up,V& side,float& width,float& thick){
   float t=v*3.43f-.16f;int q=std::clamp(int(floorf(t)),0,2);
   float w=sat(t-q);V tangent=T[q];up=L[q];
   center=mix(g.p[q],g.p[q+1],w);
   if(q>0&&w<.23f){
    float a=.5f+.5f*w/.23f;float d=min(length[i][q],length[i][q-1])*.21f*k;
    tangent=unit(mix(T[q-1],T[q],a),T[q]);up=unit(mix(L[q-1],L[q],a),L[q]);
    center+=d*(T[q]-T[q-1])*sq(1-a);
   }
   if(q<2&&w>.77f){
    float a=.5f*(w-.77f)/.23f;float d=min(length[i][q],length[i][q+1])*.21f*k;
    tangent=unit(mix(T[q],T[q+1],a),T[q]);up=unit(mix(L[q],L[q+1],a),L[q]);
    center+=d*(T[q+1]-T[q])*sq(a);
   }
   up=ortho(up,tangent);side=unit(cross(tangent,up),U);
   float cap=1;
   if(t<0){float x=-t/.16f;center-=tangent*(x*5.45f*k*size);cap=sqrtf(pos(1-x*x));}
   if(t>3){float x=(t-3)/.27f;center+=tangent*(x*5.2f*k*size);cap=sqrtf(pos(1-x*x));}
   float girth=val(sat(t/3),{7.45f,6.83f,6.62f,6.99f,6.06f,5.77f,6.01f,5.43f,5.29f,4.84f});
   float tip=ss(2,2.7f,t);
   width=k*size*girth*cap*(1+.052f*pressure);
   thick=width*(.968f+.032f*tip-.147f*pressure);
   if(thumb&&t<1){width*=1.24f-.24f*sat(t);thick*=1.18f-.18f*sat(t);}
  };
  r.sheet(14,24,[&](float u,float v){
   float a=tau*u,c=spow(cosf(a),.89f),s=spow(sinf(a),.88f);
   V center,up,side;float width,thick;frame(v,center,up,side,width,thick);
   if(v>.665f&&s>.71f)s=mix(s,min(s,.9f+.055f*c*c),ss(.67f,.76f,v));
   V p=center+side*(c*width)+up*(s*thick);
   if(pressure>0) p+=N*(pressure*pos(-10.5f*k-dot(p-root,N)));
   return p;
  },[&](float u,float v,V p,V n){
   float t=v*3.43f-.16f,a=tau*u,c=cosf(a),s=sinf(a);
   float line=bell((t-.991f-.039f*c*c)/.058f)+bell((t-1.98f-.037f*c*c)/.060f);
   float furrow=bell((t-1.08f)/.050f)+bell((t-2.09f)/.053f);
   float load=max(edge,pressure);
   float lateral=ss(.44f,.97f,abs(c))*(1-.36f*ss(1.5f,2.5f,t));
   // Shade the opposing sides of neighbouring shafts. Finger rotation,
   // foreshortening and changing grip width all move that shadow.
   float gap=0;
   int link=std::clamp(int(floorf(t)),0,2);
   float along=sat(t-link);
   V axis=mix(g.p[link],g.p[link+1],along);
   auto shade=[&](int neighbor){
    auto& near=finger[neighbor];
    V q=mix(near.p[link],near.p[link+1],along)-axis;
    q-=T[link]*dot(q,T[link]);
    float d=std::sqrt(dot(q,q))+.0001f;
    float facing=ss(.04f,.9f,dot(n,q)/d);
    gap=max(gap,facing*ss(23.f,10.f,d/k));
   };
   if(i>0&&i<4)shade(i-1);
   if(i<3)shade(i+1);
   float visibility=ss(.36f,1.02f,k);
   float cleft=min(.59f,lateral*(.083f+.09f*load)+gap*(.33f+.17f*load-.20f*visibility));
   cleft+=(.081f-.036f*visibility)*ss(.66f,.06f,-n.z);
   float detail=side?window(456,460,464,464.5f):window(458,460,463,464.5f);
   cleft+=detail*(.095f*lateral+.082f*gap);
   float reflected=ss(.46f,.99f,s)*load*(1-.52f*ss(2.8f,3.22f,t));
   float shadow=thumb?rail*(.042f+.095f*ss(.43f,-.58f,s)):.0f;
   shadow+=.049f*window(129,132,139,144)*(1-ss(1.6f,2.9f,t));
   float joint=bell((t-1)/.28f)+bell((t-2)/.23f);
   float freckle=1.6f*cosf(7*a+i+8*t);
   V color=tone(p,n,1.005f-cleft-shadow,freckle-28*line-10*furrow+9*joint,ss(.15f,.66f,v)+.24f*joint);
   color+=V{16,18,19}*reflected*(1-gap);
   color+=V{6,7,8}*(ss(.72f,.98f,-n.z)*load);
   float cut=std::pow(abs(c)/.72f,4)+std::pow(abs(t-2.72f)/.44f,4);
   float nail=ss(1.32f,.74f,cut)*ss(.18f,.80f,s);
   V gloss=V{14,15,19}+grey*(15.f*ss(2.84f,3.1f,t));
   gloss+=grey*(9.f*bell((t-2.45f)/.095f)*bell(c/.35f));
   return color+gloss*nail-grey*(5.f*bell((cut-1.48f)/.48f)*pos(s));
  },true);
  if(i==2&&!side&&k>.29f){
   V up=L[0],across=unit(cross(T[0],up),U);
   r.sheet(18,5,[&](float u,float v){
    float a=u*tau;V m=up*cosf(a)+across*sinf(a);
    return mix(g.p[0],g.p[1],.47f)+m*((7.21f+.42f*sinf(v*pi))*k)+T[0]*((v-.5f)*3.95f*k);
   },[&](float u,float v,V p,V n){
    float shine=pos(dot(n,unit(b.key+F)));
    return V{105,89,73}+V{130,132,137}*powf(shine,9)+grey*(22*pos(-n.y));
   },true);
  }
 }
 void draw(){wrist();palm();for(int i=0;i<5;i++)digit(i);}
};
} // namespace action_palm
inline void Body::hand(int j){action_palm::Palm(*this,j).draw();}
} // namespace pk

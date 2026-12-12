#pragma once
// Include from blocking.h inside pk, after Pose and route(). The wrist
// centres and the shadow under the load-bearing heel travel together.
inline void reaches(Pose& p,float f){
 if(f<124||f>464)return;
 auto hold=[&](float a,float c,float d,float e){return ss(a,c,f)*(1-ss(d,e,f));};
 for(int j=0;j<2;j++){
  V& w=p[lw+j]; V& elbow=p[le+j]; V& heel=p[lh+j];
  V offset{},bias{};float take=.32f;
  if(f<=148){
   float draw=hold(127,133,139,145);
   offset=j?V{12,21,0}*draw:V{-2,13,0}*draw;
   if(j)bias=V{8,-1,0}*draw;
   else offset+=V{0,1,-85}*hold(139,142,144,147);
  }else if(f<183){
   if(j)offset=route(f,{
    {149,{}},{153,{0,-1,0}},{158,{1,-5,0}},{160,{0,-4,2}},
    {164,{-3,-15,28}},{167,{1,0,6}},{169,{1,14,0}},
    {172,{1,4,0}},{176,{0,3,0}},{180,{}}});
   else offset=V{-1,4,0}*hold(153,158,172,175);
  }else if(f>=211&&f<=256){
   // Near and far hand alternately take the weight at the corner. Feed
   // part of the correction back to the elbow, keeping a soft bend.
   if(!j)offset=V{-4.2f,-2.6f,0}*hold(214,221,225,229);
   float grip=ss(j?228:231,j?234:238,f);
   offset+=route(f,{{231,{-7,-4,0}},{239,{-7,-4.2f,0}},
           {246,{-3,-1.7f,0}},{251,{0,0,0}},{256,{3.4f,2,0}}})*grip;
   take=.4f;
  }else if(j&&f>=258&&f<=266){
   // The elbow recoils first, so the crossing hand clears the rising knee.
   offset=V{-12,-1,1}*hold(258,261,262,265);
   take=.57f;
  }else if(f>=290&&f<=307){
   // The far wrist passes behind the thigh on the way into the squat.
   // The near palm trails a fraction before sweeping up from the shoe.
   if(!j){
    offset=route(f,{{290,{}},{294,{-2,-1,12}},{297,{-1,3,24}},
        {299,{0,6,31}},{301,{-6,-1,29}},{303,{-5,-4,17}},{305,{0,-3,6}},{307,{}}});
    bias=V{1,-2,7}*hold(292,295,301,305);
   }else{
    offset=route(f,{{290,{}},{294,{-1,-6,-2}},{298,{-1,-7,-3}},{300,{4,-5,-3}},
        {302,{10,1,-7}},{304,{10,1,-8}},{306,{4,2,-4}},{307,{}}});
   }
   take=.49f;
  }else if(f>=385&&f<396){
   // The hands accelerate toward the lens before they flatten against
   // the coping. Foreshortening puts both wrists ahead of the sternum.
   if(!j){
    offset=route(f,{{385,{}},{388,{-1,2,-3}},{390,{-1,-6,-6}},
             {391,{-2,-9,-14}},{392,{-3,-10,-31}},{393,{-4,-9,-31}},
             {394,{-4,-2,-27}},{395,{-3,2,-13}},{396,{}}});
    bias=V{-3.4f,-2,-4}*hold(389,391,393,396);
   }else{
    offset=route(f,{{385,{}},{387,{-4,-3,-3}},{389,{-4,-8,-9}},{391,{-4,-6,-19}},
             {392,{-1,-5,-31}},{393,{.5,-4,-32}},{394,{4,-1,-23}},
             {395,{2,1,-10}},{396,{}}});
    bias=V{-2.5f,-6,-8}*hold(387,390,393,396);
   }
   take=.44f;
  }else if(f>=396&&f<=408){
   // The cap sweeps up through frame during this pan. The palm settles
   // on the crown before the fingertips finish going round its lip.
   float t=f-402,cap=506.35f-8.38f*t+.10f*t*t;
   float load=hold(j?398:399,j?399:400,405,406.6f);
   offset=V{j?-1.7f:1.3f,cap-(j?6.7f:6.4f)-w.y,0}*load;
   take=.23f;
  }else if(f>=435){
   if(!j){
    offset=route(f,{{435,{}},{440,{0,0,-9}},{443,{9,0,-9}},
            {447,{-6,13,-4}},{451,{0,0,0}},{455,{-39,0,6}},
            {457,{-38,1,11}},{460,{-19,12,8}},{463,{-6,10,0}},{464,{-2,5,0}}});
    take=.4f;
   }else offset=V{0,-6,0}*hold(453,457,462,465);
  }
  // Match the counter-swing across the landing, while both feet are
  // governed by the boot contacts. The hand carries through after the
  // elbow reverses. The right and left arcs peak on different frames.
  if(f>=308&&f<=334){
   if(j==0)offset=route(f,{{308,{}},{311,{4,2,0}},{314,{8,-7,1}},{317,{1,-4,0}},
      {320,{-3,1,-1}},{322,{-6,-6,3}},{324,{-10,-9,2}},{327,{-4,1,0}},
      {329,{0,4,0}},{331,{11,2,2}},{332,{8,3,0}},{334,{}}});
   else offset=route(f,{{308,{}},{311,{0,6,-1}},{314,{4,5,-3}},{317,{}},
      {320,{-3,-3,0}},{322,{-5,-4,-1}},{324,{-4,3,0}},{327,{-5,1,0}},
      {329,{1,-2,0}},{331,{4,11,-2}},{333,{0,3,0}},{334,{}}});
   take=.56f; bias=V{-3.f,j?2.f:-5.f,1.f}*hold(319,322,324,326);
  }else if(f>=337 && f<=342 && !j){
   offset=route(f,{{337,{-7,-9,0}},{338,{-6,-4,0}},{339,{-3,0,0}},{342,{0,1,0}}});
   take=.41f;
  }else if(f>=413 && f<=429){
   float open=hold(413,418,420,425);
   offset=(j?V{-6,13,0}:V{3,9,1})*open;
   bias=(j?V{-3,1,1}:V{3,0,0})*open;
  }else if(f>148&&f<166){
   // The chest moves toward the floor while the base of the palm is fixed.
   float fold=hold(148,154,160,166);
   p[ls+j]+=V{j?2.f:1.f,j?9.1f:2.3f,0.f}*fold;
   bias+=V{j?-1.4f:2.1f,j?3.2f:1.4f,0.f}*fold;
  }
  // Lead out of the crouch with the forward reach. The opposite
  // wrist is still travelling behind the axis of the upper leg.
  if(f>321 && f<334){
   float sweep=hold(323,327.8f,329.4f,333);
   offset+=(j?V{14.4f,-7.8f,-3}:V{6.1f,-5.1f,-1})*sweep;
   bias+=V{2,-3.1f,0}*sweep;
  }
  if(f>422 && f<441){
   // The arm on screen right crosses the sternum on the inner step.
   float step=hold(426,431.8f,434,440);
   if(!j){
    offset+=V{-18.5f,-19.8f,-4}*step;
    bias+=V{-1.8f,-3.6f,0}*step;
    take=.47f;
   }else{
    float turn=hold(422,426,429.9f,433);
    offset+=V{6.7f,-13.2f,-1}*turn;
    bias+=V{-.8f,-2.7f,0}*turn;
   }
  }
  w+=offset;elbow+=offset*take+bias;heel+=offset;
  auto rest=[&](float weight,V a){heel=mix(heel,w+a,weight);};
  if(f>=148&&f<=183){
   rest(j?hold(148,151,160,162):hold(154,158,172,175),V{-15,10,0});
   if(j)rest(hold(166,169,176,179),V{26,16,0});
  }
  if(f>=210&&f<=256){
   rest(hold(210,214,j?218:225,j?222:229),V{-8,1,0});
   rest(ss(j?229:232,j?234:237,f),V{10,2,0});
  }
  if(!j)rest(hold(343,347,364,368),V{9,5,0});
  rest(hold(j?397:398,j?399:400,405,408),V{j?-1.5f:1.5f,5,0});
 }
}

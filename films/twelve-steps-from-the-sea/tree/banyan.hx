#pragma once
#include "geometry.hx"

// The banyan and these particular ashlar joints are the common registration
// points in both periods. Distances are metres, y is up, the wall faces -z.
// Fuse the root collar, pressure flutes and buttresses into one continuous
// surface before shading. No random path chooses where a structural root ends.
struct BanyanStock {
 Geometry &g;
 bool young;
 float girth,foot;
 static constexpr float X0=-3.81f,Y0=-.114f,Z0=-.528f;
 static constexpr int NX=205,NY=138,NZ=120,S=NX*NY;
 static constexpr float pitch=.017f;
 vector<float> field,branch;
 vector<int> touched;
 struct Node{float x,y,z,r;V point()const{return {x,y,z};}};
 BanyanStock(Geometry&mesh,bool historic):g(mesh),young(historic),
  girth(young?.806f:1.f),foot(young?.762f:1.f),
  field(S*NZ,.39f),branch(S*NZ,.39f){}
 static V point(int i,int j,int k){return {X0+i*pitch,Y0+j*pitch,Z0+k*pitch};}
 static V axis(float y){
  float u=sat((y-.338f)/4.235f);
  return cubic({-1.78f,.338f,.61f},{-1.57f,1.735f,.706f},{-2.44f,2.504f,.82f},{-2.351f,4.573f,.61f},u)
         +polar(4*u+3)*.055f;
 }
 float radius(float y,float a)const{
  float u=sat((y-.338f)/4.235f);
  float size=.583f-.308f*u+.054f*ss(1.51f,.561f,y)+.031f*N(4.9f*u,533);
  float phase=a+.073f*sin(2.63f*y+.73f*sin(3*a))+.032f*cosf(5.1f*y-a);
  float flute=.064f*sinf(7*phase+.76f*y)+.038f*sinf(11*phase+.6f-.37f*y)
             +.024f*cosf(17*phase-1.4f)+.011f*sinf(24*phase+1.72f*y);
  float warp=.017f*N(9.7f*sinf(a)+.82f*y,8.9f*cosf(a)+1.63f*y);
  return girth*size*(1+flute+warp)*ss(.211f,.673f,y);
 }
 V shaft(float y,float a)const{
  V q=axis(y);float r=radius(y,a);
  return V{q.x,y,q.z}+V{sinf(a),0,-.963f*cosf(a)}*r;
 }
 void crown(){
  // Continue the same fluted cross-section above the implicit collar.
  constexpr int sides=122;
  array<Vert,sides+1> prev;
  for(int j=0;j<=64;j++){
   float y=2.002f+j*(2.601f/64.f);
   Vert a,b;
   for(int i=0;i<=sides;i++){
    float theta=TAU*(i/float(sides)-.5f);
    V pt=shaft(y,theta),tangent=shaft(y,theta+.0021f)-shaft(y,theta-.0021f);
    V n=unit(cross(shaft(y+.002f,theta)-shaft(y-.002f,theta),tangent));
    pt+=n*(.006f-.051f*ss(2.215f,2.002f,y));
    Vert v{pt,n,{i/float(sides),y}};
    if(i&&j)g.quad(a,prev[i],v,b,{WOOD,0x625447,37.641f});
    a=prev[i];prev[i]=v;b=v;
   }
  }
 }
 void stem(){
  for(int j=0;j<NY;j++){
   float y=Y0+j*pitch;if(y<.23f)continue;
   V c=axis(y);
   for(int k=0;k<NZ;k++){
    float z=(Z0+k*pitch-c.z)/.963f;
    if(abs(z)>.946f)continue;
    for(int i=0;i<NX;i++){
     float x=X0+i*pitch-c.x;
     if(abs(x)>.956f)continue;
     float a=atan2f(x,-z);
     field[i+j*NX+k*S]=sqrtf(x*x+z*z)-radius(y,a);
    }
   }
  }
 }
 static float spline(float a,float b,float c,float d,float t){
  return b+.5f*t*((c-a)+t*((2*a-5*b+4*c-d)+t*(3*(b-c)+d-a)));
 }
 // The ellipsoidal profile transitions from round living wood to a flattened,
 // pressure-loaded pad wherever it bears on the stone.
 void run(std::initializer_list<Node> controls,V shape,float joint=.063f,float historic=1){
  vector<Node> knots(controls);int n=knots.size();
  float grow=young?foot*historic:1.f;
  V inv=V{1,1,1}/shape;
  auto at=[&](int j,float t){
   auto &a=knots[max(0,j-1)],&b=knots[j],&c=knots[j+1],&d=knots[min(n-1,j+2)];
   V p{spline(a.x,b.x,c.x,d.x,t),spline(a.y,b.y,c.y,d.y,t),spline(a.z,b.z,c.z,d.z,t)};
   float r=max(.008f,spline(a.r,b.r,c.r,d.r,t));
   // The first buried tap and the crown remain fixed. Younger wood only
   // approaches the wall a little more closely on the exposed shoulders.
   if(young)p.z+=ss(.085f,-.24f,p.z)*ss(.22f,.663f,p.y)*.041f;
   float contact=ss(.311f,.161f,(p-V{-.982f,.686f,-.243f}).len());
   float radial=1.f-.116f*ss(.339f,.661f,p.y)*(1-contact);
   return Node{p.x,p.y,p.z,r*grow*radial};
  };
  const float margin=max(.094f,joint+.021f);
  auto segment=[&](Node a,Node b){
   V va=a.point(),vb=b.point(),d=(vb-va)*inv;
   float invLen=1/max(1.e-13f,dot(d,d));
   V pad=shape*(max(a.r,b.r)+margin);
   V lo=-pmax(-va,-vb)-pad,hi=pmax(va,vb)+pad;
   int i0=max(0,int((lo.x-X0)/pitch)),i1=min(NX-1,int((hi.x-X0)/pitch)+1);
   int j0=max(0,int((lo.y-Y0)/pitch)),j1=min(NY-1,int((hi.y-Y0)/pitch)+1);
   int k0=max(0,int((lo.z-Z0)/pitch)),k1=min(NZ-1,int((hi.z-Z0)/pitch)+1);
   for(int k=k0;k<=k1;k++)for(int j=j0;j<=j1;j++){
    V p=(point(i0,j,k)-va)*inv;int ix=i0+j*NX+k*S;
    for(int i=i0;i<=i1;i++,ix++,p.x+=pitch*inv.x){
     float q=sat(dot(p,d)*invLen);
     V offset=p-d*q;
     float phi=sqrtf(dot(offset,offset))-mix(a.r,b.r,q);
     if(phi>margin||phi>=branch[ix])continue;
     if(branch[ix]>=.389f)touched.push_back(ix);
     branch[ix]=phi;
    }
   }
  };
  for(int j=0;j<n-1;j++){
   int sub=std::clamp(int((knots[j].point()-knots[j+1].point()).len()/.089f)+1,2,6);
   Node a=at(j,0);
   for(int i=1;i<=sub;i++){Node b=at(j,i/float(sub));segment(a,b);a=b;}
  }
  // Blend separate growths only. Repeated sampling along the same axis
  // cannot inflate a root or leave a string of nodules.
  for(int ix:touched){
   float a=field[ix],b=branch[ix],k=joint*grow;
   float h=max(0.f,k-abs(a-b));
   field[ix]=min(a,b)-.25f*h*h/k;
   branch[ix]=.39f;
  }
  touched.clear();
 }
 // A family of pressure flutes connects the high fork to each separate
 // buttress, cleaving into narrower furrows as the living bark divides.
 // The height is applied to the implicit surface itself. No additional
 // shell can intersect the trunk or slide away during the dissolve.
 struct Furrow{float x,y,w,h;};
 void crease(vector<float>&heights,std::initializer_list<Furrow> points,float seed){
  vector<Furrow> path(points);int n=int(path.size());
  vector<float> maxRaised(NX*NY,0),maxCut(NX*NY,0);
  auto at=[&](int j,float t){
   const auto &a=path[max(0,j-1)],&b=path[j],&c=path[j+1],&d=path[min(n-1,j+2)];
   float x=spline(a.x,b.x,c.x,d.x,t),y=spline(a.y,b.y,c.y,d.y,t);
   float w=mix(b.w,c.w,t)*(.98f+.157f*N(2.341f*(j+t),seed));
   float h=mix(b.h,c.h,t)*(.94f+.176f*N((j+t)*1.843f,seed+27));
   float side=.17f*w*N(y*5.41f+x*3.17f,seed);
   return Furrow{x+side,y+.18f*side,w,h};
  };
  for(int j=0;j<n-1;j++){
   int m=max(3,int(hypotf(path[j+1].x-path[j].x,path[j+1].y-path[j].y)/.019f));
   for(int k=0;k<=m;k++){
    auto it=at(j,k/float(m));float r=2.31f*it.w;
    int i0=max(0,int((it.x-r-X0)/pitch)),i1=min(NX-1,int((it.x+r-X0)/pitch)+1);
    int j0=max(0,int((it.y-r-Y0)/pitch)),j1=min(NY-1,int((it.y+r-Y0)/pitch)+1);
    for(int y=j0;y<=j1;y++)for(int x=i0;x<=i1;x++){
     int ix=x+y*NX;
     float d=hypotf(X0+x*pitch-it.x,Y0+y*pitch-it.y)/it.w;
     float broad=ss(1.82f,.0f,d),sharp=ss(.623f,.0f,d);
     float raised=it.h*(.78f*broad+.22f*sharp);
     maxRaised[ix]=max(maxRaised[ix],raised);
     float cut=it.h*.461f*ss(2.14f,1.03f,d);
     maxCut[ix]=max(maxCut[ix],cut);
    }
   }
  }
  for(int k=0;k<NX*NY;k++)heights[k]+=maxRaised[k]*1.414f-maxCut[k];
 }
 vector<float> flutes(){
  vector<float> h(NX*NY);
  crease(h,{{-1.944f,2.26f,.048f,0},{-2.013f,1.86f,.061f,.043f},{-2.021f,1.52f,.079f,.051f},
            {-2.086f,1.093f,.083f,.068f},{-2.124f,.809f,.079f,.069f},{-2.105f,.601f,.064f,.052f},
            {-2.108f,.432f,.032f,.036f},{-2.281f,.358f,.023f,.015f},{-2.369f,.354f,.023f,0}},5.19f);
  crease(h,{{-2.083f,1.742f,.04f,0},{-2.169f,1.317f,.043f,.042f},{-2.209f,1.058f,.065f,.056f},
            {-2.347f,.829f,.061f,.052f},{-2.499f,.707f,.053f,.032f},{-2.564f,.656f,.027f,0}},19.7f);
  crease(h,{{-2.185f,1.543f,.031f,0},{-2.291f,1.192f,.066f,.046f},{-2.442f,.918f,.057f,.064f},
            {-2.675f,.781f,.054f,.054f},{-2.928f,.68f,.041f,.042f},{-2.988f,.537f,.034f,.037f},
            {-2.942f,.384f,.029f,.034f},{-2.846f,.318f,.026f,0}},21.73f);
  crease(h,{{-2.472f,.964f,.037f,0},{-2.629f,.845f,.036f,.034f},{-2.887f,.738f,.033f,.028f},
            {-3.126f,.696f,.031f,.017f},{-3.39f,.659f,.028f,0}},52.8f);
  crease(h,{{-1.852f,2.17f,.038f,0},{-1.824f,1.744f,.054f,.052f},{-1.88f,1.321f,.072f,.061f},
            {-1.922f,1.034f,.061f,.053f},{-1.981f,.758f,.086f,.072f},{-1.997f,.527f,.082f,.059f},
            {-1.875f,.302f,.049f,.043f},{-1.857f,.163f,.043f,.024f},{-1.827f,.05f,.026f,0}},42.9f);
  crease(h,{{-1.84f,1.395f,.031f,0},{-1.851f,1.07f,.046f,.034f},{-1.828f,.856f,.045f,.032f},
            {-1.967f,.536f,.047f,.024f},{-1.969f,.418f,.043f,0}},46.4f);
  crease(h,{{-1.696f,2.11f,.04f,0},{-1.719f,1.767f,.072f,.056f},{-1.706f,1.409f,.057f,.041f},
            {-1.77f,1.091f,.048f,.053f},{-1.741f,.864f,.06f,.046f},{-1.571f,.621f,.044f,.038f},
            {-1.523f,.466f,.039f,.031f},{-1.677f,.367f,.017f,0}},63.4f);
  crease(h,{{-1.65f,1.885f,.041f,0},{-1.604f,1.564f,.054f,.052f},{-1.63f,1.232f,.066f,.06f},
            {-1.624f,.953f,.069f,.067f},{-1.551f,.783f,.051f,.046f},{-1.479f,.677f,.038f,.026f},
            {-1.383f,.642f,.036f,0}},16.5f);
  crease(h,{{-1.525f,2.05f,.043f,0},{-1.489f,1.756f,.052f,.045f},{-1.507f,1.492f,.056f,.046f},
            {-1.435f,1.224f,.073f,.064f},{-1.367f,1.02f,.083f,.067f},{-1.223f,.811f,.071f,.07f},
            {-1.09f,.712f,.053f,.036f},{-1.027f,.567f,.036f,0}},27.13f);
  crease(h,{{-1.451f,1.35f,.028f,0},{-1.501f,1.081f,.044f,.037f},{-1.476f,.921f,.055f,.044f},
            {-1.339f,.741f,.044f,.047f},{-1.186f,.674f,.035f,.028f},{-1.11f,.628f,.031f,0}},77.9f);
  crease(h,{{-1.35f,1.493f,.051f,0},{-1.304f,1.284f,.042f,.044f},{-1.24f,1.033f,.044f,.042f},
            {-1.139f,.874f,.036f,.041f},{-.996f,.761f,.044f,.039f},{-.864f,.703f,.057f,0}},51.54f);
  crease(h,{{-1.144f,.695f,.035f,0},{-1.057f,.529f,.051f,.038f},{-.994f,.416f,.039f,.032f},
            {-.961f,.262f,.036f,.031f},{-1.015f,.161f,.028f,.024f},{-1.119f,.079f,.026f,0}},81.3f);
  return h;
 }
 void assemble(){
  stem();
  // Main rib under the right fork. It overhangs the hollow, bends toward
  // Mei's hand at (-.984, .686, -.383), then hooks back into the lower joint.
  run({{-1.804f,2.076f,.494f,.098f},{-1.602f,1.741f,.275f,.186f},
       {-1.476f,1.328f,.171f,.231f},{-1.302f,.976f,-.013f,.218f},
       {-1.218f,.814f,-.131f,.181f},{-1.073f,.715f,-.238f,.151f},
       {-.999f,.628f,-.213f,.141f},{-.966f,.493f,-.129f,.098f},
       {-.955f,.365f,-.078f,.082f},{-.967f,.213f,-.049f,.067f},
       {-.926f,.089f,-.051f,.059f},{-.953f,-.067f,.001f,.047f}},
       {1.13f,1.048f,1.073f},.109f);
  // A broad, buttressed front face. It follows the offset between the
  // courses, disappearing into the bed before reappearing at the paving.
  run({{-1.912f,2.001f,.468f,.129f},{-1.874f,1.612f,.251f,.197f},
       {-1.927f,1.188f,.12f,.253f},{-2.013f,.888f,.055f,.246f},
       {-2.066f,.709f,-.016f,.193f},{-2.085f,.556f,-.052f,.147f},
       {-2.012f,.401f,-.059f,.119f},{-1.873f,.292f,-.053f,.103f},
       {-1.825f,.149f,-.036f,.094f},{-1.839f,-.091f,.031f,.063f}},
       {1.242f,1.034f,.873f},.103f);
  // Long western spur pries apart the two capstones. The end is in the
  // vertical joint below, with one side flattened by its neighbour.
  run({{-2.041f,1.85f,.509f,.141f},{-2.212f,1.442f,.391f,.193f},
       {-2.327f,1.055f,.243f,.249f},{-2.572f,.819f,.116f,.192f},
       {-2.841f,.71f,.027f,.138f},{-2.931f,.611f,-.002f,.119f},
       {-2.962f,.497f,.034f,.086f},{-2.964f,.389f,.069f,.047f},
       {-2.94f,.321f,.116f,.024f}},{1.194f,.971f,.881f},.086f);
  // Two internal counterforts form the protected, tin-sized pocket.
  run({{-1.751f,1.86f,.394f,.123f},{-1.721f,1.51f,.195f,.148f},
       {-1.704f,1.143f,.061f,.186f},{-1.611f,.867f,-.022f,.154f},
       {-1.512f,.681f,-.079f,.135f},{-1.462f,.533f,-.082f,.096f},
       {-1.504f,.426f,-.057f,.073f},{-1.632f,.355f,-.044f,.054f},
       {-1.856f,.351f,.019f,.032f}},{1.013f,1.091f,.879f},.076f);
  run({{-1.601f,.85f,.044f,.127f},{-1.457f,.712f,-.051f,.107f},
       {-1.304f,.675f,-.127f,.085f},{-1.168f,.644f,-.161f,.087f},
       {-1.055f,.663f,-.177f,.081f}},{1.108f,.796f,1.01f},.064f);
  // A buried sheet beneath the trunk and a sister buttress along the parapet.
  run({{-1.944f,1.414f,.748f,.219f},{-2.266f,.972f,.759f,.267f},
       {-2.604f,.778f,.793f,.178f},{-3.025f,.693f,.723f,.131f},
       {-3.435f,.672f,.558f,.069f},{-3.64f,.597f,.467f,.031f}},
       {1.186f,.843f,1.187f},.103f);
  run({{-1.619f,1.37f,.711f,.239f},{-1.292f,1.01f,.567f,.237f},
       {-1.105f,.801f,.452f,.186f},{-.859f,.717f,.345f,.121f},
       {-.662f,.668f,.192f,.067f},{-.536f,.627f,.149f,.027f}},
       {1.126f,.938f,1.08f},.113f);
  run({{-2.117f,1.614f,.122f,.127f},{-2.156f,1.138f,.058f,.146f},
       {-2.255f,.892f,.075f,.147f},{-2.37f,.728f,.061f,.137f},
       {-2.461f,.642f,.031f,.108f},{-2.608f,.582f,.091f,.061f}},
       {1.11f,.948f,.974f},.066f);
  // The smaller divisions narrow sharply and are swallowed by missing
  // mortar or old fractures. There are no flat-cut, visible root tips.
  run({{-2.065f,.695f,-.067f,.094f},{-2.168f,.554f,-.078f,.064f},
       {-2.192f,.408f,-.043f,.044f},{-2.281f,.358f,-.034f,.037f},
       {-2.443f,.338f,-.021f,.021f},{-2.517f,.358f,.02f,.016f}},
       {1.21f,.937f,.91f},.042f,.94f);
  run({{-1.938f,.358f,-.063f,.078f},{-1.953f,.245f,-.068f,.059f},
       {-2.014f,.157f,-.069f,.051f},{-2.113f,.071f,-.099f,.038f},
       {-2.164f,.034f,-.171f,.03f},{-2.212f,-.038f,-.219f,.019f}},
       {1.267f,1.059f,.891f},.045f,.931f);
  run({{-1.807f,.244f,-.031f,.072f},{-1.752f,.146f,-.049f,.058f},
       {-1.613f,.056f,-.088f,.049f},{-1.522f,.019f,-.136f,.036f},
       {-1.398f,-.063f,-.16f,.021f}},{1.261f,.902f,.963f},.033f);
  run({{-1.036f,.617f,-.187f,.092f},{-1.081f,.474f,-.114f,.061f},
       {-1.114f,.368f,-.086f,.044f},{-1.189f,.338f,-.049f,.031f},
       {-1.352f,.36f,.019f,.022f}},{1.23f,.888f,.986f},.035f);
  run({{-.976f,.289f,-.057f,.061f},{-1.047f,.177f,-.039f,.054f},
       {-1.16f,.084f,-.068f,.051f},{-1.208f,.031f,-.122f,.037f},
       {-1.236f,-.054f,-.214f,.019f}},{1.18f,1,.937f},.049f);
  run({{-.947f,.226f,-.04f,.06f},{-.896f,.117f,-.052f,.049f},
       {-.86f,.044f,-.082f,.04f},{-.779f,.004f,-.123f,.031f},
       {-.713f,-.056f,-.143f,.025f}},{1.31f,.92f,.99f},.034f);
  run({{-2.814f,.743f,.103f,.103f},{-3.031f,.697f,.059f,.077f},
       {-3.265f,.679f,.113f,.049f},{-3.496f,.645f,.125f,.028f},
       {-3.58f,.587f,.157f,.01f}},{1.24f,.971f,1.2f},.059f);
  // A split in the western cap receives the whole pad. Just two slender
  // feeders are exposed where the broken pointing changes direction.
  run({{-2.948f,.573f,.033f,.067f},{-2.972f,.441f,.007f,.046f},
       {-2.997f,.371f,.003f,.031f},{-3.117f,.36f,.067f,.022f}},
       {1.022f,1.159f,.949f},.037f);
  run({{-2.057f,.566f,-.068f,.077f},{-2.075f,.429f,-.064f,.076f},
       {-2.122f,.344f,-.044f,.058f},{-2.157f,.256f,-.037f,.042f},
       {-2.219f,.151f,-.044f,.038f},{-2.247f,.067f,-.071f,.039f},
       {-2.338f,.034f,-.095f,.033f},{-2.422f,-.031f,-.108f,.022f}},
       {1.192f,1.f,.826f},.044f,.876f);
  run({{-1.927f,.308f,-.053f,.06f},{-1.844f,.199f,-.046f,.082f},
       {-1.871f,.109f,-.074f,.074f},{-1.963f,.055f,-.137f,.056f},
       {-2.077f,.021f,-.168f,.038f},{-2.152f,-.034f,-.184f,.021f}},
       {1.302f,.86f,1.056f},.044f);
  run({{-1.931f,.122f,-.051f,.065f},{-1.921f,.059f,-.129f,.054f},
       {-1.862f,.036f,-.169f,.046f},{-1.757f,-.021f,-.303f,.019f}},
       {1.29f,.91f,.95f},.041f);
  run({{-1.691f,.103f,-.081f,.051f},{-1.637f,.077f,-.121f,.042f},
       {-1.564f,.051f,-.171f,.039f},{-1.503f,.028f,-.244f,.031f},
       {-1.398f,-.047f,-.273f,.02f}},{1.2f,.81f,1.06f},.027f);
  // Scars and elongated pressure ribs travel with the woody mass.
  run({{-1.988f,2.008f,.334f,.051f},{-2.063f,1.724f,.172f,.083f},
       {-2.087f,1.378f,.089f,.094f},{-2.08f,1.172f,.021f,.078f},
       {-2.121f,.898f,-.016f,.081f},{-2.095f,.686f,-.079f,.077f}},
       {1.139f,1.01f,.91f},.048f);
  run({{-1.51f,1.851f,.373f,.074f},{-1.394f,1.469f,.192f,.107f},
       {-1.379f,1.214f,.052f,.131f},{-1.311f,.991f,-.091f,.124f},
       {-1.231f,.844f,-.201f,.098f},{-1.146f,.771f,-.237f,.071f}},
       {1.025f,1.f,.986f},.061f);
  auto lines=flutes();
  for(int k=0;k<NZ;k++)for(int j=0;j<NY;j++)for(int i=0;i<NX;i++){
   int ix=i+j*NX+k*S;float q=field[ix];if(abs(q)>.087f)continue;
   V p=point(i,j,k);float low=ss(2.09f,1.48f,p.y);
   float flow=N(10.37f*p.x+1.42f*p.y+3.163f*p.z,3.24f*p.y+7.52f*p.z);
   float knot=N(31.27f*p.x+11.6f*p.z-1.82f*flow,22.06f*p.y-.211f*flow);
   float relief=low*(.0127f*flow+.0044f*knot+.0031f*N(p*21.73f));
   float guard=ss(.054f,.188f,(p-V{-.98f,.686f,-.38f}).len());
   float wind=ss(.53f,.039f,p.z)*ss(2.19f,1.96f,p.y)*guard;
   float scarp=std::clamp(lines[i+j*NX],-.038f,.061f);
   float cut=ss(.087f,.048f,abs(q));
   field[ix]=q+relief-wind*foot*cut*scarp;
  }
 }
 float distance(V p)const{
  V a=(p-V{X0,Y0,Z0})/pitch;
  int x=int(floorf(a.x)),y=int(floorf(a.y)),z=int(floorf(a.z));
  if(x<0||x>=NX-1||y<0||y>=NY-1||z<0||z>=NZ-1)return .39f;
  const float *f=field.data()+x+y*NX+z*S;
  auto plane=[&](int k){return mix(mix(f[k],f[k+1],a.x-x),mix(f[k+NX],f[k+NX+1],a.x-x),a.y-y);};
  return mix(plane(0),plane(S),a.z-z);
 }
 P grain(V p)const{
  V centre=axis(p.y);
  float theta=atan2f(p.x-centre.x,(centre.z-p.z)/.963f);
  float u=.5f+theta/TAU;
  // Carry the fibres around a bend, then turn them back down the wall.
  float wrap=ss(1.81f,.772f,p.y)*ss(.448f,.733f,p.y);
  float dir=p.x<centre.x?-1:1;
  float out=abs(p.x-centre.x);
  float fold=wrap*ss(.396f,1.43f,out);
  float v=p.y-.446f*fold*out;
  u+=dir*.103f*fold*(p.y-.42f)+.017f*wrap*N(p*4.47f);
  return {u,v};
 }
 void surface(){
  // Surface nets place one vertex in each intersected cell, averaging
  // crossings of the twelve edges. Neighbouring roots share normals and
  // continuous texture coordinates along the joined saddle.
  vector<int> index(S*NZ,-1);
  vector<Vert> vertices;vertices.reserve(119000);
  const int cs[8]={0,1,NX,NX+1,S,S+1,S+NX,S+NX+1};
  const int step[3]={1,NX,S};
  for(int k=0;k<NZ-1;k++)for(int j=0;j<NY-1;j++)for(int i=0;i<NX-1;i++){
   int ix=i+j*NX+k*S;const float *f=field.data()+ix;
   if(abs(f[0])>.17f)continue;
   unsigned mask=0;
   for(int m=0;m<8;m++)if(f[cs[m]]<0)mask|=1u<<m;
   if(!mask||mask==255u)continue;
   V total{},grad{};int count=0;
   for(int l=0;l<3;l++){
    int bit=1<<l;V dir=l==0?X:l==1?Y:Z;
    for(int m=0;m<8;m++)if(!(m&bit)){
     float a=f[cs[m]],b=f[cs[m|bit]];
     grad+=dir*(b-a);
     if((a<0)==(b<0))continue;
     V origin{float(m&1),float((m>>1)&1),float((m>>2)&1)};
     total+=origin+dir*(a/(a-b));count++;
    }
   }
   V q=point(i,j,k)+total*(pitch/count);
   // At this small, convex boss the average of cell crossings sits 1.17 mm
   // inside the cut surface. Retain the bark lip touched by her fingertip.
   if(!young)q.z-=.001208f*ss(.083f,.023f,(q-V{-.98037f,.68554f,-.37991f}).len());
   int id=int(vertices.size());index[ix]=id;
   vertices.emplace_back(q,unit(grad),grain(q));
   if(!i||!j||!k)continue;
   for(int l=0;l<3;l++){
    if((f[0]<0)==(f[step[l]]<0))continue;
    int u=step[(l+1)%3],v=step[(l+2)%3];
    int a=index[ix-u],b=index[ix-u-v],c=index[ix-v];
    if(a<0||b<0||c<0)continue;
    V avg=(q+vertices[a].p+vertices[b].p+vertices[c].p)*.25f;
    if(avg.y<-.027f||(avg.z>.15f&&avg.y<.589f))continue;
    float damp=ss(.271f,-.014f,avg.y);
    float wall=ss(.177f,.017f,abs(avg.z+.023f))*ss(.826f,.597f,avg.y);
    float flake=.046f*N(avg*9.2f)+.081f*N(avg*3.11f);
    float fall=1.075f+flake-.157f*damp-.126f*wall;
    float streak=N((avg.x+.034f*avg.y+.032f*sinf(4*avg.y))*16.1f+avg.z*4,avg.y*1.1f);
    fall+=.091f*streak;
    V base=mix(rgb(0x625447),rgb(0x665144),ss(1.542f,.813f,avg.y))*fall;
    // One unbroken UV seam on the far, unseen side of the bole.
    Mat m(ROOT,base,37.641f);
    g.quad(vertices[id],vertices[a],vertices[b],vertices[c],m);
   }
  }
 }
 // Fine bark ridges grow in the grooves of the same relief. Snap each
 // crest to the existing surface and sink each end before it disappears.
 void ridges(){
  Rnd r(41479);
  auto outer=[&](float x,float y,float guess){
   for(float z=guess-.094f;z<.463f;z+=.012f)if(distance({x,y,z})<0){
    float l=z-.012f,h=z;
    for(int j=0;j<4;j++){float q=(l+h)*.5f;if(distance({x,y,q})<0)h=q;else l=q;}
    return h;
   }
   return 1.f;
  };
  for(int j=0;j<27;j++){
   float y0=r.r(1.31f,2.114f),y1=r.r(.606f,1.183f);
   float a=r.r(-1.23f,1.31f),drift=r.r(-.41f,.42f);
   float wide=r.r(.0064f,.017f)*girth;
   vector<Geometry::Stem> spine;float old=.03f;
   for(int k=0;k<=27;k++){
    float f=k/27.f,y=mix(y0,y1,f);
    float angle=a+drift*f+.041f*N(f*3.78f,24.5f*j);
    V p=shaft(y,angle);
    float z=outer(p.x,y,k?old:p.z-.25f);
    if(z>.442f||(!spine.empty()&&abs(z-old)>.061f))break;
    old=z;
    float mass=wide*(.27f+.73f*sinf(PI*f))*(.89f+.23f*N(f*7.81f,j*2.3f));
    p.z=z+mass*(.67f+.72f*sq(cosf(PI*f)));
    spine.push_back({p,mass});
   }
   if(spine.size()<6)continue;
   spine.back().p.z+=wide*1.91f;
   g.tube(spine,Mat(ROOT,mix(rgb(0x625043),rgb(0x77614a),r.f()),37.641f+1.2f*j),7,.122f);
  }
 }
 // Subordinate forks run against capillary seams and end inside the stone.
 // Each set of knots starts buried in the parent root.
 void fineRoots(){
  auto trace=[&](std::initializer_list<Node> path,float seed){
   vector<Node> knots(path);vector<Geometry::Stem> core;
   Mat mat(ROOT,mix(rgb(0x574b3d),rgb(0x6e593e),h1(U(seed*37))),seed);
   for(int j=0;j<int(knots.size())-1;j++){
    auto &a=knots[max(j-1,0)],&b=knots[j],&c=knots[j+1],&d=knots[min(j+2,int(knots.size())-1)];
    for(int q=0;q<(j+2==knots.size()?6:5);q++){
     float t=q/5.f,u=j+t;
     V p{spline(a.x,b.x,c.x,d.x,t),spline(a.y,b.y,c.y,d.y,t),spline(a.z,b.z,c.z,d.z,t)};
     float w=mix(b.r,c.r,t)*foot;
     p+=V{N(2.163f*u,seed),N(2.11f*u,seed+4.1f),N(1.718f*u,seed+77)}*(.207f*w);
     core.push_back({p,w*(1+.16f*N(u*3.11f,seed))});
    }
   }
   // Pull exposed endpoints inside their parent before tapering.
   for(int i=0;i<3&&i<core.size();i++){
    auto &q=core[i];float d=distance(q.p);
    if(d>0&&q.p.z<-.054f)q.p.z+=min(.069f,d+q.r*.38f)*(1.f-i*.29f);
   }
   // Preserve the thin feeder exits where the wall is recessed.
   if(core.front().p.z<-.04f&&distance(core.front().p)>-.002f){
    core.front().p.z+=.065f;
    core.front().r*=.56f;
   }
   g.tube(core,mat,8,.161f);
  };
  // Fine feeders threaded through a weathered joint in the face of the
  // parapet. They close the damaged pocket to the west of the old tin.
  trace({{-1.853f,.741f,-.018f,.031f},{-1.817f,.642f,-.128f,.026f},
         {-1.799f,.546f,-.148f,.021f},{-1.758f,.439f,-.148f,.017f},
         {-1.68f,.381f,-.142f,.012f},{-1.56f,.351f,-.068f,.006f},
         {-1.49f,.353f,.025f,.001f}},46.18f);
  trace({{-1.791f,.682f,-.038f,.021f},{-1.769f,.609f,-.137f,.016f},
         {-1.746f,.534f,-.181f,.012f},{-1.706f,.452f,-.161f,.008f},
         {-1.646f,.412f,-.13f,.005f},{-1.573f,.39f,-.072f,.001f}},129.75f);
  trace({{-1.69f,.645f,-.066f,.029f},{-1.701f,.576f,-.16f,.021f},
         {-1.663f,.512f,-.158f,.019f},{-1.619f,.491f,-.144f,.013f},
         {-1.574f,.439f,-.115f,.007f},{-1.589f,.392f,-.021f,.002f}},47.6f);
  trace({{-2.069f,.612f,-.067f,.041f},{-2.117f,.529f,-.157f,.032f},
         {-2.144f,.412f,-.117f,.025f},{-2.233f,.369f,-.074f,.019f},
         {-2.311f,.351f,-.061f,.013f},{-2.469f,.355f,-.031f,.008f},
         {-2.611f,.361f,.038f,.002f}},7.71f);
  trace({{-1.979f,.344f,-.069f,.047f},{-1.872f,.309f,-.142f,.035f},
         {-1.814f,.246f,-.109f,.028f},{-1.789f,.122f,-.116f,.025f},
         {-1.81f,.039f,-.162f,.02f},{-1.779f,-.024f,-.233f,.007f}},18.6f);
  trace({{-1.831f,.271f,-.053f,.028f},{-1.741f,.336f,-.059f,.022f},
         {-1.661f,.352f,-.077f,.013f},{-1.582f,.364f,-.018f,.008f},
         {-1.481f,.358f,.026f,.002f}},14.24f);
  trace({{-2.917f,.631f,.042f,.039f},{-2.958f,.567f,-.056f,.027f},
         {-2.974f,.461f,-.037f,.023f},{-3.008f,.373f,-.034f,.018f},
         {-3.126f,.37f,-.036f,.012f},{-3.207f,.352f,-.029f,.007f},
         {-3.286f,.359f,.029f,.002f}},8.571f);
  trace({{-2.942f,.506f,.053f,.023f},{-2.933f,.468f,-.029f,.018f},
         {-2.903f,.389f,-.043f,.015f},{-2.829f,.368f,-.046f,.011f},
         {-2.791f,.331f,-.041f,.014f},{-2.8f,.26f,-.037f,.012f},
         {-2.79f,.179f,-.029f,.008f},{-2.785f,.093f,.049f,.003f}},26.23f);
  trace({{-2.899f,.379f,.014f,.016f},{-2.848f,.355f,-.031f,.013f},
         {-2.757f,.366f,-.044f,.011f},{-2.662f,.358f,-.031f,.009f},
         {-2.575f,.368f,.017f,.003f}},32.61f);
  trace({{-2.348f,.36f,.032f,.021f},{-2.262f,.356f,-.041f,.016f},
         {-2.194f,.319f,-.057f,.018f},{-2.175f,.256f,-.076f,.022f},
         {-2.094f,.165f,-.086f,.015f},{-2.113f,.109f,-.073f,.012f},
         {-2.213f,.034f,-.106f,.009f},{-2.306f,-.029f,-.121f,.003f}},15.281f);
  trace({{-1.977f,.284f,-.036f,.023f},{-2.042f,.221f,-.085f,.021f},
         {-2.091f,.171f,-.078f,.017f},{-2.144f,.119f,-.075f,.014f},
         {-2.187f,.056f,-.098f,.012f},{-2.257f,.018f,-.167f,.008f},
         {-2.396f,-.028f,-.229f,.003f}},27.851f);
  trace({{-1.834f,.159f,-.071f,.022f},{-1.751f,.121f,-.104f,.024f},
         {-1.712f,.069f,-.137f,.018f},{-1.667f,.033f,-.176f,.015f},
         {-1.58f,.015f,-.273f,.01f},{-1.553f,-.033f,-.334f,.003f}},42.835f);
  trace({{-1.724f,.091f,-.055f,.025f},{-1.59f,.066f,-.073f,.018f},
         {-1.509f,.077f,-.04f,.016f},{-1.378f,.032f,-.086f,.012f},
         {-1.217f,-.019f,-.117f,.004f}},62.54f);
  trace({{-1.52f,.689f,-.109f,.039f},{-1.434f,.596f,-.169f,.024f},
         {-1.404f,.493f,-.139f,.018f},{-1.457f,.416f,-.126f,.012f},
         {-1.523f,.385f,-.05f,.009f},{-1.567f,.362f,.01f,.004f}},17.98f);
  trace({{-1.067f,.626f,-.209f,.028f},{-1.02f,.554f,-.251f,.023f},
         {-.988f,.465f,-.214f,.019f},{-.969f,.375f,-.155f,.016f},
         {-.946f,.257f,-.115f,.013f},{-.953f,.152f,-.032f,.007f},
         {-.966f,.097f,.016f,.003f}},18.01f);
  trace({{-1.011f,.508f,-.11f,.033f},{-.932f,.422f,-.127f,.025f},
         {-.876f,.369f,-.057f,.018f},{-.804f,.352f,-.036f,.012f},
         {-.741f,.363f,-.021f,.008f},{-.684f,.359f,.034f,.003f}},53.17f);
  trace({{-.922f,.424f,-.021f,.023f},{-.876f,.369f,-.035f,.018f},
         {-.855f,.408f,-.042f,.014f},{-.856f,.517f,-.032f,.012f},
         {-.863f,.603f,.018f,.004f}},34.17f);
  trace({{-1.063f,.475f,-.053f,.027f},{-1.117f,.382f,-.078f,.023f},
         {-1.193f,.354f,-.059f,.014f},{-1.267f,.347f,-.039f,.011f},
         {-1.387f,.358f,.011f,.002f}},85.041f);
  trace({{-.978f,.206f,-.039f,.023f},{-.972f,.16f,-.115f,.021f},
         {-1.058f,.079f,-.108f,.017f},{-1.074f,.022f,-.167f,.012f},
         {-1.135f,-.034f,-.231f,.004f}},37.37f);
 }
 struct Block { V lo,hi;Mat m;int row; };
 void stone(V lo,V hi,Mat clay,float seed,float strain){
  // Tessellated, fractured faces. Deformation is in world space so the
  // bevels close at every corner. Only the loaded ends are forced apart.
  V scale=hi-lo;
  float radius=min(.021f,min(scale.x,min(scale.y,scale.z))*.153f);
  auto at=[&](V st){
   V q=lo+st*scale;
   V inner=-pmax(-pmax(q,lo+white*radius),-(hi-white*radius));
   q=inner+unit(q-inner)*radius;
   float front=ss(.331f,0,st.z),up=ss(.43f,1,st.y);
   float end=ss(.39f,.033f,min(st.x,1-st.x)),side=st.x>.5f?1:-1;
   float pit=N(q.x*18.9f+seed+q.z*7.11f,q.y*21.13f+q.z*16.4f);
   float rock=N(q.x*4.17f+seed,q.y*6.27f-q.z*5.4f);
   float notch=ss(.22f,.76f,.72f*pit+.62f*rock);
   float local=ss(-.16f,-.777f,q.x);
   float pressure=strain*local*(young?.685f:1.f);
   float contact=pressure*(.65f+.35f*front);
   float rough=(.48f+.51f*front)*local;
   q.x-=side*end*rough*(.0033f*pit+.0094f*notch+.0077f*rock+.003f);
   q.y+=rough*(.0031f*pit+.004f*rock-.012f*notch*up*(.22f+.79f*end));
   q.z+=front*rough*(.0028f*pit+.0062f*rock+.0161f*notch*end);
   q.y+=contact*(.73f*up+.27f)*(.029f*rock+.021f*(.5f-st.x));
   q.z-=contact*(.021f*up*front+.014f*end);
   float wedge=ss(.192f,.019f,abs(q.x+2.952f))*ss(.334f,.587f,q.y);
   q.x+=(q.x< -2.952f?-.0224f:.0261f)*wedge*front;
   q.y+=.024f*wedge*(.5f+.5f*rock);
   q.z+=.031f*wedge*front;
   return q;
  };
  for(int side=0;side<6;side++){
   int axis=side%3;
   if((side==5&&scale.z>.9f)||side==1)continue;
   V out=axis==0?X:axis==1?Y:Z;
   V a=axis==0?Z:X,b=axis==1?Z:Y;
   int ni=std::clamp(int(dot(scale,a)*39)+3,7,51);
   int nj=std::clamp(int(dot(scale,b)*39)+3,7,51);
   if(axis!=2&&dot(scale,a)>.651f)ni=min(ni,29);
   if(axis!=2&&dot(scale,b)>.651f)nj=min(nj,29);
   V start=side>=3?out:V{};
   auto step=[](int k,int n){float f=k/float(n);return mix(f,.5f-.5f*cosf(PI*f),.843f);};
   vector<Vert> last(ni+1);
   for(int j=0;j<=nj;j++){
    Vert old,left;
    for(int i=0;i<=ni;i++){
     V st=start+a*step(i,ni)+b*step(j,nj),q=at(st);
     V n=unit(cross(at(st+a*.003f)-at(st-a*.003f),at(st+b*.003f)-at(st-b*.003f)));
     if((side>=3?1.f:-1.f)*dot(n,out)<0)n=-n;
     Vert v{q,n,{st.x,st.y}};
     if(i&&j){
      V p=(q+old.p+left.p+last[i].p)*.25f;
      float d=distance(p);
      float form=ss(.151f,-.018f,d);
      float water=ss(.124f,-.013f,p.y)*ss(-.5f,-1.2f,p.x);
      float stain=sat(form*(.617f+.24f*N(9.61f*p.x,4.13f*p.y))+.41f*water);
      V tint=mix(clay.a,rgb(0x41432d),stain*.564f);
      tint*=1-.234f*form-.148f*water;
      g.quad(old,last[i],v,left,Mat(GRANITE,tint,clay.id));
     }
     old=last[i];last[i]=v;left=v;
    }
   }
  }
 }
 void bank(V centre,V half,float seed,int amount){
  // Lobes of compacted leaf mould taper into the pavement and stone.
  // Exposed clods and pieces of spalled coping follow the same height field.
  auto ground=[&](float x,float z){
   float q=N(x*2.71f+seed,z*3.231f);
   float f=N(x*6.1f+seed,z*4.3f);
   float h=max(0.f,1-sq(x)-sq(z)+.177f*q+.104f*f);
   if(seed==51.37f||seed==33.19f){
    // Wet soil runs down between the teeth of the broken stones.
    // Return the outermost row into the mortar, burying the meshed edge.
    float slip=ss(.586f,1.14f,sq(x)+sq(z)+.076f*q);
    float y=half.y*(powf(h,.963f)*(.722f+.197f*q+.193f*f)-.076f);
    return centre+V{x*half.x,y-slip*.047f,z*half.z+slip*.077f};
   }
   return centre+V{x*half.x,half.y*(powf(h,.943f)*(.763f+.168f*q+.113f*f)-.105f),z*half.z};
  };
  int nx=std::clamp(int(half.x*103),12,67),nz=std::clamp(int(half.z*99),9,44);
  for(int j=0;j<nz;j++)for(int i=0;i<nx;i++){
   float l=2*i/float(nx)-1,r=l+2.f/nx,a=2*j/float(nz)-1,b=a+2.f/nz;
   if(l*l+a*a>1.35f)continue;
   V hue=mix(rgb(0x2e271e),rgb(0x554834),h2(i+int(seed),j));
   auto soil=[&](float x,float z){
    V normal=unit(cross(ground(x,z+.05f)-ground(x,z-.05f),ground(x+.045f,z)-ground(x-.045f,z)));
    return Vert{ground(x,z),normal,{x,z}};
   };
   g.quad(soil(l,a),soil(r,a),soil(r,b),soil(l,b),Mat(GRANITE,hue,seed));
  }
  Rnd rr(U(seed*1321));
  for(int i=0;i<amount;i++){
   float a=rr.r(-1,1),b=rr.r(-1,1);if(sq(a)+sq(b)>.97f)continue;
   V q=ground(a,b);
   float sz=.0028f+.024f*fourth(rr.f());
   if(distance(q)<-.002f)continue;
   V tint=mix(rgb(0x302920),rgb(0x746654),rr.f());
   if(rr.test(.213f))tint=mix(rgb(0x364126),rgb(0x646336),rr.f());
   V x=polar(rr.f()*TAU),z=cross(x,Y);
   g.ell(q,V{1.21f,.536f,.82f}*sz,Mat(GRANITE,tint,seed),5,x,Y,z);
  }
 }
 void masonry(const vector<Block>& blocks){
  // The front courses are staggered. The socket interrupts the coping
  // altogether between the split stones. The exposed heel has displaced
  // the upper and lower courses in opposite directions.
  for(auto block:blocks){
   V a=block.lo,b=block.hi;
   float uplift=young?.76f:1;
   if(block.row==0){
    a.x+=.009f*uplift;b.x-=.011f*uplift;
    if(a.x> -1.2f){a.x+=.016f*uplift;}
    if(a.x< -2.25f&&a.x> -3.1f)a.z-=.012f*uplift;
    stone(a,b,block.m,block.m.id,.62f);
   }else if(a.x< -3.5f){
    b.x-=.034f*uplift;stone(a,b,block.m,block.m.id,.61f);
   }else if(a.x< -2.3f){
    a.x+=.015f*uplift;b.x=-2.406f+.047f*(1-uplift);b.y+=.034f*uplift;
    stone(a,b,block.m,block.m.id,1.71f);
    stone({b.x+.006f,.364f,-.031f},{-2.188f,.535f,.343f},
          Mat(GRANITE,0x675d50,25.6f),25.6f,1.26f);
    stone({-2.398f,.359f,.243f},{-2.127f,.634f,1.265f},
          Mat(GRANITE,0x72675a,55.1f),55.1f,.99f);
   }else if(a.x< -1.3f){
    a.x=-1.113f;b.x-=.022f*uplift;b.y+=.02f*uplift;
    stone(a,b,block.m,block.m.id,1.26f);
    stone({-1.469f,.352f,.264f},{-1.117f,.635f,1.267f},
          Mat(GRANITE,0x5b5245,4.17f),4.17f,.91f);
    stone({-1.786f,.349f,-.042f},{-1.428f,.576f,.174f},
          Mat(GRANITE,0x574c40,27.51f),27.51f,1.18f);
    stone({-1.431f,.351f,-.057f},{-1.132f,.401f,.137f},
          Mat(GRANITE,0x685d4d,18.38f),18.38f,.63f);
   }else {
    a.x+=.021f*uplift;stone(a,b,block.m,block.m.id,.521f);
   }
  }
  // Soil fills the core behind the fractured lip. A narrow recess remains
  // under the arch formed by the two right-hand roots (the cut to shot 14).
  g.box({-1.816f,.411f,.719f},{1.407f,.334f,1.268f},Mat(GRANITE,0x322b20));
  g.box({-1.893f,.416f,.109f},{1.076f,.214f,.18f},Mat(GRANITE,0x32291e));
  // Spalled triangular wedges, wedged tightly beneath the remaining coping.
  // The recess on the east is deliberately the only open pocket.
  auto chip=[&](V p,V size,float tilt,float seed){
   V right=orient(X,tilt),back=orient(Z,tilt),up=unit(Y+X*(tilt*.55f));
   Mat clay(GRANITE,mix(rgb(0x413b2d),rgb(0x6e6051),h1(int(seed*191))),seed);
   g.ell(p,size,clay,9,right,up,back);
  };
  chip({-2.32f,.468f,-.008f},{.188f,.094f,.081f},-.16f,18.13f);
  chip({-2.243f,.558f,.017f},{.118f,.071f,.076f},.24f,48.17f);
  chip({-1.751f,.463f,-.018f},{.126f,.103f,.087f},-.14f,35.12f);
  chip({-1.686f,.383f,-.031f},{.133f,.042f,.065f},.24f,41.71f);
  chip({-1.571f,.544f,-.018f},{.173f,.098f,.078f},.31f,27.56f);
  chip({-1.399f,.462f,-.016f},{.041f,.084f,.054f},-.12f,11.82f);
  g.box({-1.286f,.49f,.116f},{.432f,.232f,.113f},Mat(GRANITE,0x211c18));
  g.box({-1.269f,.422f,.042f},{.149f,.042f,.077f},Mat(GRANITE,0x27342e),-.137f);
  bank({-1.737f,.511f,.604f},{.679f,.247f,.63f},23.48f,177);
  bank({-2.475f,.655f,.291f},{.518f,.109f,.322f},11.31f,126);
  bank({-3.043f,.65f,.231f},{.321f,.077f,.231f},31.66f,110);
  bank({-.917f,.651f,.295f},{.397f,.088f,.308f},84.822f,89);
  chip({-1.767f,.327f,-.039f},{.172f,.051f,.122f},-.159f,78.94f);
  chip({-1.683f,.354f,-.069f},{.092f,.042f,.093f},.132f,10.57f);
  chip({-2.35f,.352f,-.025f},{.261f,.044f,.061f},.116f,19.54f);
  bank({-1.751f,.352f,-.093f},{.222f,.104f,.123f},51.37f,119);
  bank({-2.382f,.359f,-.041f},{.281f,.061f,.136f},33.19f,83);
  bank({-1.284f,.395f,-.015f},{.18f,.034f,.094f},56.37f,71);
  bank({-1.91f,-.006f,-.079f},{.679f,.089f,.234f},16.46f,177);
  bank({-2.818f,-.007f,-.048f},{.224f,.031f,.102f},21.18f,103);
  bank({-1.046f,-.006f,-.063f},{.384f,.053f,.147f},46.33f,131);
 }
};

// A wall-tree. The older roots wrap around individual stones and the younger
// pendulous aerials are carried right out to the drip line.
struct Garden {
 Geometry&g;bool past,wide;Rnd r;
 float girth;
 vector<BanyanStock::Block> masonry;
 Garden(Geometry&g,bool oldCoast,bool wide):g(g),past(oldCoast),wide(wide),r(927),girth(past?.806f:1.f){}
 Mat bark(){return Mat(WOOD,mix(rgb(0x766456),rgb(0x524842),r.f()),r.r(0,1000));}
 Mat root(){return Mat(ROOT,mix(rgb(0x856755),rgb(0x554339),r.f()),r.r(0,1000));}
 void leaf(V p,V d,V w,float shade,float sway,bool full=false,float tilt=1,int special=0){
  V n=unit(cross(d,w));float fold=w.len()*.32f; V m=p+d*.48f+Y*(.012f*tilt);V e=p+d;
  Mat mat(special?GRASS:LEAF,special?mix(rgb(0x8e561e),rgb(0xad7e34),r.f()):mix(rgb(0x284827),rgb(0x788a37),r.f())*shade,r.r(0,100));
  float age=h1(U(mat.id*7351));float notch=age>.857f?.68f:1;
  float slip=(age-.5f)*.141f;
  Vert a(p,n,{0,.5},sway),b(e-Y*(.018f*tilt*sq(age)),unit(n-Y*.15f),{1,.5},sway*1.07f);
  Vert l(m+w*notch+d*slip,unit(n+unit(w)*.55f),{.5f+slip,1},sway*1.04f),o(m-w-d*slip,unit(n-unit(w)*.55f),{.5f-slip,0},sway*1.04f);
  if(!full){g.quad(a,l,b,o,mat);return;}
  Vert h(m+n*fold,n,{.5f,.5f},sway*1.04f);
  for(int sign:{-1,1}){
   auto &mid=sign>0?l:o;
   Vert nr(p+d*.24f+w*(sign*.74f)+Y*(.007f*tilt),unit(n+unit(w)*(sign*.37f)),{.24f,.5f+sign*.37f},sway*1.02f);
   Vert fr(p+d*.78f+w*(sign*.6f)+Y*(.009f*tilt),unit(n+unit(w)*(sign*.44f)),{.78f,.5f+sign*.3f},sway*1.055f);
   g.tri(a,nr,h,mat);g.tri(nr,mid,h,mat);g.tri(fr,mid,h,mat);g.tri(fr,b,h,mat);
  }
 }
 void shoot(V a,V dir,float size,float shade,int leaves,bool detail=true,float blow=.7f){
  V w=unit(cross(dir,Y));V b=a+dir*size;
  g.stick(a,b,size*.008f,bark(),3,.0007f,blow*.62f,blow);
  for(int i=0;i<leaves;i++){
   float f=r.r(.08f,.98f);V q=mix(a,b,f),v=w*(i%2==0?1.f:-1.f);
   V d=unit(v*r.r(.4f,1)+dir*r.r(.31f,1)+Y*r.r(-.65f,.4f)+V{r.pm(),r.pm(),r.pm()}*.25f);
   float len=r.r(.075f,.169f)*(detail?1:1.19f); V width=unit(cross(d,Y+v*r.pm()+Z*r.pm()));
   leaf(q,d*len,width*(len*r.r(.155f,.242f)),shade,blow*(.62f+f*.38f),detail);
  }
 }
 void tussock(V p,float scale,int n,float light=1){
  for(int i=0;i<n;i++){
   V dir=polar(r.f()*TAU),w=cross(dir,Y);float h=r.r(.03f,.15f)*scale;V a=p+dir*(r.f()*.041f*scale);
   V b=a+Y*h+dir*(h*.42f),c=a+dir*(h*1.31f)+Y*h*r.r(.23f,1.07f);
   float length=(c-a).len();V n=unit(cross(c-a,w));
   Mat m(FERN,mix(rgb(0x2e3e22),rgb(0x687738),r.f())*light,r.r(1,100));
   float sz=r.r(.004f,.014f)*scale; V w0=w*sz;
   auto knot=[&](float t,float side){
    V u=mix(mix(a,b,t),mix(b,c,t),t)+w0*(.46f*sin(4.32f*t+i));
    float width=(.19f+.63f*sin(PI*t))*(1-ss(.74f,1,t));
    V norm=unit(cross(mix(b-a,c-b,t),w)+dir*(side*.22f));
    return Vert{u+w0*(side*width),norm,{.5f+.5f*side,t},.051f*t};
   };
   for(int j=0;j<6;j++){
    float f=j/6.f,k=(j+1)/6.f;
    g.quad(knot(f,-1),knot(f,1),knot(k,1),knot(k,-1),m);
   }
  }
 }
 void tuft(V q,float sz,Rnd &rr,bool close){
  int k=close?rr.i(10,14):rr.i(8,13);
  const float bright=rr.r(.6f,1.24f);
  V nodes[3];
  for(int i=0;i<k;i++){
   float a=2.39996f*i+rr.r(-.22f,.22f);V v=unit(polar(a)+Y*rr.r(-1,.49f));
   V e=q+v*rr.r(.21f,.54f)*sz;
   // Shoots fork from staggered nodes on three leaders. A slight crook in
   // the secondary stems breaks up the appearance of radial spokes.
   V from=i<3?q:mix(q,nodes[i%3],.33f+.193f*(i%4));
   if(i<3)nodes[i]=e;
   else e=mix(e,nodes[i%3],.244f);
   V knee=mix(from,e,.522f)+V{.034f*sinf(4.36f*i),.023f,.054f*cosf(3.81f*i)};
   Mat twig=(close||i%3==0)?bark():Mat(WOOD,0x4d422c,4.17f*i);
   float rad=i<3?.0061f:.0034f;
   g.stick(from,knee,rad,twig,3,.71f*rad,i<3?.17f:.246f,.327f);
   g.stick(knee,e,.71f*rad,twig,3,.0013f,.327f,.449f);
   shoot(e,v,rr.r(.16f,.39f)*sz,bright*rr.r(.85f,1.21f),rr.i(7,11),close,.74f);
  }
 }
 void branchlets(V p,V dir,float l,float f,int depth,bool close,Rnd& rr){
  V a=unit(dir+Y*rr.r(-.34f,.31f)+Z*rr.r(-.36f,.36f));
  V b=p+(dir*.53f+a*.47f)*l;
  if(b.y<2.68f && b.z<.1f && b.x> -1.32f && b.x<1.31f){b.y=2.69f+.14f*a.y;b.x+=b.x<0?-.077f:.115f;}
  if(depth<1){
   g.stick(p,b,f,bark(),4,f*.37f,.11f,.195f);tuft(b,close?.86f:1.28f,rr,close);return;
  }
  g.curve(p,p+dir*l*.49f,b-a*l*.42f,b,f,f*.64f,bark(),4,5,.12f,.07f);
  V v=unit(cross(a,polar(rr.r(-2,2))));
  int count=depth==2?3:rr.i(2,3);
  for(int j=0;j<count;j++){
   V h=(v*cosf(j*TAU/count)+cross(a,v)*sinf(j*TAU/count))*rr.r(.41f,1.13f);
   branchlets(mix(p,b,rr.r(.74f,1)),unit(a+h+Y*.022f),l*rr.r(.54f,.79f),f*.63f,depth-1,close,rr);
  }
 }
 void beard(V p,float l,float size,int num,bool ground=false){
  float a=r.f()*100;V drift{r.pm()*.083f,0,r.pm()*.084f};
  for(int j=0;j<num;j++){
   float h=max(.03f,l*(j==0?1:r.r(.17f,1.08f)));
   float th=size*(j==0?.33f:r.r(.015f,.12f));
   V origin=p+V{r.pm()*.9f,0,r.pm()*.9f}*size;
   float d=r.f()*100;float phase=r.r(0,7);
   vector<Geometry::Stem> stalk;
   int numpts=std::clamp(int(h*8)+2,6,32);
   for(int k=0;k<=numpts;k++){
    float u=k/float(numpts),z=h*u;
    V shake=V{N(z*1.71f,d),0,N(z*1.32f,d+102)}*min(.046f,th*.77f+.006f);
    V dotty=polar(phase+z*3.f)*size*.14f;
    V e=origin-Y*z+shake+dotty+drift*sin(u*2.31f);
    if(ground&&e.y<.61f)e.y=.594f;
    stalk.push_back({e,th*mix(1,.139f,u)*(.84f+.25f*N(z*2.35f,d)),ground?0.f:u*.37f});
    if(ground&&e.y<=.6f)break;
   }
   if(stalk.size()>1)g.tube(stalk,root(),j==0?6:3,.053f);
  }
 }
 void sidewalk(){
  Rnd rr(115);float upper=.655f;
  for(int row=0;row<2;row++){
   float x=-15+rr.f()*.5f;float y=row==0?.181f:.508f;
   while(x<15){
    float w=rr.r(.59f,1.31f);float h=(row==0?.361f:.294f)+rr.pm()*.006f;
    float z=.63f+rr.pm()*.009f;float d=1.31f;
    V center{x+w*.5f,y,z};Mat m(GRANITE,mix(rgb(0x827971),rgb(0x554f49),rr.f()),rr.r(0,100));
    // chipped slab, irregular chamfer at top and bottom
    vector<V> section;
    for(int k=0;k<8;k++){
     float sign1=(k<2||k>=6)?-1:1,sign2=k<4?-1:1;
     float ox=(k==0||k==3||k==4||k==7)?0:.024f,oz=ox>.005f?0:.024f;
     section.push_back({(w*.5f-.006f-ox)*sign1,0,(d*.5f-oz)*sign2});
    }
    vector<V>a(8),b(8),c(8),e(8);
    for(int k=0;k<8;k++){
     float cut=rr.r(.003f,.017f);
     a[k]=center+section[k]*(1-cut*1.93f)-Y*(h*.5f);
     b[k]=center+section[k]-Y*(h*.5f-cut);c[k]=center+section[k]+Y*(h*.5f-cut);
     e[k]=center+section[k]*(1-cut*1.61f)+Y*(h*.5f);
    }
    if(x<-.73f&&x+w> -3.21f){
     masonry.push_back({{x+.006f,y-h*.5f,z-d*.5f},{x+w-.006f,y+h*.5f,z+d*.5f},m,row});
    }else for(int k=0;k<8;k++){
     int j=(k+1)%8;
     g.quad(a[k],a[j],b[j],b[k],m);g.quad(b[k],b[j],c[j],c[k],m);
     g.quad(c[k],c[j],e[j],e[k],m);g.tri(center+Y*h*.5f,e[k],e[j],m);
    }
    if(row==1&&rr.test(.64f))tussock({x,.652f,rr.r(.05f,.86f)},rr.r(.27f,.97f),rr.i(5,14));
    x+=w;
   }
  }
  // Stop the continuous backing course either side of the socket.
  auto grout=[&](float x0,float x1,float top,float front){
   g.box({(x0+x1)*.5f,(top-.051f)*.5f,(1.205f+front)*.5f},
         {x1-x0,top+.051f,1.205f-front},Mat(MORTAR,0x251e1b));
  };
  grout(-15,-3.799f,.605f,.015f);grout(-3.799f,-.427f,.336f,.112f);
  grout(-.427f,15,.605f,.015f);
  for(int i=0;i<283;i++){
   V p{rr.r(-5.81f,6.13f),.6605f+rr.r(.001f,.009f),rr.r(-.002f,1.23f)};
   V dir=polar(rr.r(0,TAU));float len=rr.r(.043f,.124f);
   if(rr.test(.49f)){
    p.z=rr.r(-5.f,-.06f);p.y=.008f;
   }
   leaf(p,dir*len,cross(Y,dir)*(len*.17f),.68f,0,true,.49f,1);
  }
  for(int i=0;i<124;i++)tussock({-1.61f+rr.pm()*1.43f,.648f,rr.f()*1.23f},rr.r(.19f,1.28f),rr.i(4,12));
  for(int i=0;i<61;i++)tussock({rr.pm()*5.8f,.001f,-.012f},rr.r(.12f,.81f),rr.i(4,15));
  if(past){
   for(int i=0;i<88;i++)tussock({-1.741f+rr.pm()*1.52f,.011f,-.094f-rr.f()*.523f},rr.r(.23f,1.54f),rr.i(4,18));
  }
 }
 void banyan(){
  float x=-1.78f;V o{x,.55f,.61f};
  auto t=[&](float a,float y,float z){return V{x+a,y,.61f+z};};
  {
   BanyanStock stock(g,past);
   stock.assemble();stock.surface();stock.crown();stock.masonry(masonry);
   stock.ridges();stock.fineRoots();
   auto saved=r;r=Rnd(3852);
   tussock({-1.762f,.407f,-.118f},.426f,12,.793f);
   tussock({-1.658f,.377f,-.124f},.348f,6,.719f);
   tussock({-2.318f,.375f,-.066f},.364f,9,.813f);
   tussock({-2.461f,.378f,-.079f},.293f,7,.709f);
   for(int j=0;j<9;j++){
    float f=r.r(-.059f,.056f);
    V q={-1.275f+f,.417f+f*.16f,-.047f+r.pm()*.023f};
    V dir=polar(r.r(-2.1f,.67f));
    float l=r.r(.052f,.099f);
    leaf(q,dir*l+Y*r.r(-.025f,.036f),cross(Y,dir)*(.18f*l),.661f,0,true,.372f,1);
   }
   r=saved;
  }
  // A fixed seed per arm makes the fork, grafts and primary hanging roots
  // line up from both cameras and across the dissolve. Only thickness and
  // the reach of the young aerials vary with the age of the banyan.
  struct Arm {V a,b,c,d;float w;};
  Arm limbs[]={
   {t(-.137f,1.894f,0),t(.35f,2.996f,-.089f),t(1.26f,2.839f,-.19f),t(2.153f,3.35f,-.157f),.382f},
   {t(1.79f,3.14f,-.14f),t(3.22f,3.571f,-.12f),t(3.97f,3.22f,-.32f),t(5.18f,4.49f,-.33f),.199f},
   {t(-.43f,2.99f,0),t(.79f,4.05f,.12f),t(1.44f,4.16f,1.02f),t(1.99f,6.152f,2.14f),.318f},
   {t(-.317f,2.326f,0),t(-.21f,3.121f,-1.165f),t(.046f,3.55f,-1.86f),t(-.67f,4.12f,-3.21f),.307f},
   {t(-.31f,2.781f,-.09f),t(-1.18f,3.74f,-.45f),t(-2.444f,3.03f,-1.2f),t(-4.43f,4.131f,-1.15f),.313f},
   {t(-.54f,3.931f,0),t(-.48f,5.39f,-.59f),t(-1.08f,5.64f,-1.13f),t(-1.72f,6.78f,-1.042f),.321f},
   {t(-.54f,3.89f,0),t(-1.09f,4.82f,1.13f),t(-2.07f,4.08f,2.67f),t(-3.268f,5.45f,3.44f),.229f},
   {t(.611f,2.827f,-.08f),t(1.272f,3.52f,-1.44f),t(1.181f,3.38f,-1.812f),t(2.23f,3.911f,-2.017f),.184f},
   {t(3.93f,3.632f,-.26f),t(4.74f,3.71f,-1.24f),t(5.17f,3.88f,-2.07f),t(6.67f,4.019f,-2.32f),.142f},
   {t(.823f,4.052f,.682f),t(1.842f,4.389f,.134f),t(3.22f,4.52f,-.86f),t(4.681f,6.252f,-1.17f),.199f},
   {t(-.71f,4.66f,-.476f),t(.62f,5.64f,-.122f),t(.95f,6.74f,-.054f),t(2.24f,7.62f,-.6f),.229f}
  };
  int seq=0;
  for(auto&l:limbs){
   r=Rnd(9273+seq*311);Rnd ro(444+seq*881);

   Rnd rr(2156+77*seq);float gir=girth*l.w;
   vector<Geometry::Stem> limb;
   for(int j=0;j<=26;j++){
    float f=j/26.f;V p=cubic(l.a,l.b,l.c,l.d,f);
    p+=V{N(f*6,seq),N(f*4,seq+2),N(f*7,seq+4)}*(l.w*.217f);
    float moor=(seq==0||seq==2||seq==3||seq==4||seq==5||seq==6)?.78f*ss(.236f,.0f,f):0;
    V tie=BanyanStock::axis(p.y);
    p.x=mix(p.x,tie.x,moor);p.z=mix(p.z,tie.z,moor);
    limb.push_back({p,gir*(1-.664f*f+.092f*N(f*5.4f,4.73f*seq))*(1-.621f*moor)});
   }
   g.tube(limb,bark(),21,.119f);
   for(int j=0;j<4;j++){
    V az=polar(rr.r(0,6.28f));az.y=rr.pm();az=unit(az);
    vector<Geometry::Stem> f;
    for(int k=0;k<27;k++){
     auto q=limb[k];q.p+=az*(q.r*.982f);q.r*=.185f;f.push_back(q);
    }
    g.tube(f,root(),5,.129f);
   }
   if(wide||l.d.y<4.75f){
    int arms=4;
    for(int k=0;k<arms;k++){
     float u=(k+.25f)/arms;V p=mix(limb[int(u*25)].p,l.d,.23f);
     V origin=limb[int(u*25)].p;
     V v=unit(p-origin+polar(rr.f()*TAU)*.96f+Y*rr.r(-.34f,.85f));
     bool low=origin.y<3.99f;
     branchlets(origin,v,rr.r(.47f,1.07f),l.w*.275f,low?1:2,low,rr);
    }
    branchlets(l.d,unit(l.d-l.c),rr.r(.64f,1.04f),l.w*.256f,2,false,rr);
   }
   // The wide view also sees the leaf masses above and behind the fork.
   if(wide&&l.d.y<4.75f){
    Rnd fill(5223+seq*177);
    for(int i=0;i<3;i++){
     int k=fill.i(6,24);
     V origin=limb[k].p;
     V v=unit(polar(fill.r(.21f,2.94f))+Y*fill.r(-.39f,.36f));
     branchlets(origin,v,fill.r(.57f,1.04f),l.w*.189f,2,false,fill);
    }
   }
   if(l.d.y<4.8f)for(int j=0;j<5;j++){
    auto q=limb[ro.i(3,26)];
    V p=q.p+Z*ro.pm()*l.w*.57f;
    float len=ro.r(.31f,1.42f);
    bool outside=(p.x< -2.57f||p.x>2.81f);
    bool grounded=outside&&ro.test(.219f);
    if(grounded)len=max(.3f,p.y-.61f);
    if(p.z<-.9f&&abs(p.x)<1.46f)len*=.52f;
    float width=ro.r(.029f,.095f);
    int hairs=ro.i(4,10);
    if(past)len*=grounded?.486f:.73f;
    beard(p,len,width*girth,hairs,!past&&grounded);
   }
   seq++;
  }
 }
};

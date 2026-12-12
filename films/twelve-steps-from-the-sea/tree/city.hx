#pragma once
#include "geometry.hx"
#include "signs.hx"

struct City {
 Geometry&g;bool wide;
 Mat concrete{CEMENT,0x7d786e},iron{METAL,0x3b4643},chrome{METAL,0x9a9689},deep{BLACK,0x152328};
 void light(V p,V sz,U c,float intensity=1.f){
  g.box(p,sz,{GLOW,rgb(c)*intensity});
 }
 void flats(V o,float angle,int w,int h,int seed,float colour=1){
  Rnd rr(seed*931);V x=orient(X,angle),f=orient(Z,angle);
  auto at=[&](float a,float b,float c){return o+x*a+Y*b+f*c;};
  float wf=w*2.96f;float height=h*2.77f,depth=10.52f;
  V coat=mix(rgb(0x9d9182),rgb(0x646c68),rr.f())*colour;
  g.brick(at(0,height*.5f,depth*.5f),x*(wf*.5f),Y*(height*.5f),f*(depth*.5f),{HOUSE,coat,float(seed)});
  for(int j=0;j<w;j++){
   float a=(j-w*.5f)*2.96f;
   if(rr.test(.62f)){
    g.brick(at(a+.016f,height*.5f,-.176f),x*.126f,Y*(height*.5f+.15f),f*.33f,{CEMENT,coat*.81f});
    g.stick(at(a+.225f,.05f,-.22f),at(a+.225f,height,-.22f),.053f,iron,5);
   }
   if(j%3==0||j==w-1){
    g.brick(at(a+1.45f,height*.5f,-.39f),x*.843f,Y*(height*.49f),f*.396f,{HOUSE,coat*1.06f,float(seed+j*101)});
    for(int k=1;k<h;k++){
     g.brick(at(a+1.45f,2.77f*k-.03f,-.71f),x*.928f,Y*.104f,f*.217f,{CEMENT,coat*.97f});
     if(rr.test(.49f))g.brick(at(a+2.11f,2.77f*k-.46f,-.89f),x*.361f,Y*.239f,f*.18f,{STORE,rgb(0x7f8277),rr.f()});
    }
   }
  }
  for(int j=0;j<h;j++){
   if(j%4==0){
    g.brick(at(0,j*2.77f+.22f,-.021f),x*(wf*.5f+.17f),Y*.088f,f*.21f,{CEMENT,coat*.84f});
   }
   if(j%11==0){
    g.brick(at(wf*.5f-.83f,(j+1)*2.77f,.7f),x*.71f,Y*1.38f,f*1.41f,concrete);
   }
  }
  for(int j=0;j<5;j++)g.brick(at(rr.pm()*wf*.38f,height+rr.r(0,1.1f),rr.r(.48f,8)),x*rr.r(.9f,2.51f),Y*rr.r(.27f,1.7f),f*rr.r(.28f,1.8f),concrete);
 }
 void parkade(V o,float angle,int bays,int floors){
  V x=orient(X,angle),f=orient(Z,angle);Rnd rr(295);
  auto at=[&](float a,float b,float c){return o+x*a+Y*b+f*c;};
  auto draw=[&](float a,float b,float c,float w,float h,float d,Mat m){g.brick(at(a,b,c),x*(w*.5f),Y*(h*.5f),f*(d*.5f),m);};
  const float d=12.32f,b=4.99f,h=3.049f;
  Mat side{CEMENT,0x73746b},edge{CEMENT,0x85897e},gap{BLACK,0x202929};
  for(int i=0;i<floors;i++){
   float y=h*i;
   draw(0,y+.008f,6,bays*b+.08f,.339f,d,side);
   draw(0,y-.231f,.366f,bays*b+.14f,.54f,1.1f,edge);
   draw(0,y-.398f,.179f,bays*b+.203f,.045f,.813f,iron);
   draw(0,y+.14f,11.91f,bays*b,2*h,.42f,gap);
   if(i){
    draw(0,y+.654f,-.044f,bays*b+.087f,.966f,.235f,edge);
    draw(0,y+1.139f,-.051f,bays*b+.137f,.074f,.321f,side);
    draw(0,y+.737f,-.17f,bays*b+.124f,.063f,.04f,{PAINT,0x916742});
    if(i%2){
     for(int n=1;n<=3;n++)draw(0,y+1.159f+.134f*n,-.048f,bays*b,.027f,.044f,chrome);
    }
   }
   for(int j=0;j<=bays;j++){
    float a=(j-bays*.5f)*b;
    draw(a,y+h*.5f,.674f,.493f,h,.593f,side);
    draw(a,y+h*.5f,6.27f,.53f,h,.68f,side);
    if(j==bays)continue;
    float sign=rr.pm();V lamp=sign<-.34f?rgb(0xffab55):rgb(0x97e5cd);
    if(rr.test(.78f)){
     draw(a+b*.5f,y+h-.437f,2.21f,1.914f,.128f,.214f,iron);
     draw(a+b*.5f,y+h-.523f,2.21f,1.731f,.051f,.169f,{GLOW,lamp*rr.r(.72f,1.52f)});
    }
    if(rr.test(.7f))draw(a+b*.5f,y+h-.484f,7.3f,1.61f,.092f,.173f,{GLOW,lamp*.78f});
    if(i&&rr.test(.65f)){
     draw(a+1.551f,y+.942f,2.048f,1.561f,.519f,3.468f,{METAL,rr.test(.5f)?0x385051u:0x725750u});
     draw(a+1.551f,y+1.337f,2.929f,1.369f,.561f,1.926f,deep);
    }
    if(!i){
     draw(a,y+.879f,.344f,.51f,1.614f,.085f,{PAINT,0x9e782e});
     draw(a,y+1.214f,.279f,.514f,.343f,.062f,deep);
     draw(a,y+.733f,.274f,.513f,.309f,.064f,deep);
     if(rr.test(.59f))draw(a+b*.49f,y+1.25f,1.042f,b-.69f,2.421f,.28f,{STORE,rgb(0x47504c),53});
    }
   }
  }
  draw(0,h*floors-.176f,5.93f,b*bays+.29f,.521f,d,edge);
  draw(0,h*floors+.404f,-.067f,b*bays+.84f,.79f,.29f,side);
  for(int a:{-1,1}){
   draw(a*b*bays*.5f,h*floors*.5f,5.991f,.31f,h*floors,12.26f,side);
   for(int i=0;i<floors;i++)draw(a*b*bays*.5f,h*i+.51f,5.991f,.458f,1.21f,d,edge);
   g.stick(at(a*(b*bays*.5f-.153f),0,-.349f),at(a*(b*bays*.5f-.153f),h*floors,-.349f),.071f,iron,7);
  }
  // pool of sodium above the descending ramp
  draw(0,2.663f,-.431f,4.78f,.109f,.336f,iron);
  draw(0,2.582f,-.441f,4.08f,.053f,.303f,{GLOW,rgb(0xff9945)*1.13f});
 }
 void post(V p,float h,float dir,U tint){
  V top=p+Y*h;
  g.stick(p,top,.063f,iron,8,.041f);
  g.stick(p,p+Y*.699f,.09f,iron,8,.074f);
  V end=top+X*(1.36f*dir)+Y*.23f;
  g.curve(top-Y*.631f,top+Y*.15f,end-X*.98f*dir,end,.042f,.026f,iron,7,7,.008f);
  g.ell(end,{.35f,.081f,.139f},iron,14);
  g.ell(end-Y*.034f,{.316f,.066f,.129f},{GLOW,rgb(tint)*1.65f},14);
 }
 void make(){
  Rnd rr(642);
  // Granular concrete paving in the lee of the wall, disappearing into a street
  for(int q=0;q<15;q++)for(int i=-4;i<=4;i++)g.rect({8.f*i,-.005f,1.25f+q*3.f},X*4.01f,Z*1.502f,{ROAD,0x465251});
  for(int j=0;j<7;j++)for(int k=-5;k<=5;k++)g.rect({5.f*k,-.006f,-.653f-1.6f*j},X*2.506f,Z*.803f,{ROAD,0x4e5250});
  parkade({-10.952f,0,12.86f},-.204f,5,7);
  parkade({19.803f,0,23.73f},-.145f,4,4);
  for(int j=0;j<6;j++)flats({(j-3)*14.21f+2.92f,0,rr.r(31,63)},rr.r(-.35f,.37f),rr.i(4,7),rr.i(13,38),j+7);
  for(int j=0;j<6;j++)flats({(j-3)*23.62f+14.56f,0,rr.r(68,114)},rr.r(-.31f,.28f),rr.i(5,8),rr.i(22,56),j+27,.79f);
  for(int i=0;i<4;i++)flats({16.9f+7*i,0,15.5f-3.8f*i},-.435f,4,19+i*4,i*13+19);
  if(wide){
   flats({-19,0,14.629f},.41f,5,28,123);
   // Lateral reveal, past a service pier and the rain pipe
   V p{-4.761f,3.481f,-6.613f};
   g.box(p,{1.613f,7.012f,.76f},{CEMENT,0x373b39},-.093f);
   for(float f:{.516f,.698f}){
    g.stick(p+V{f,-3.481f,-.487f},p+V{f,3.481f,-.487f},.077f,{METAL,0x333634},9);
    for(int j=0;j<5;j++)g.stick(p+V{f,-3.011f+j*1.024f,-.487f},p+V{f,-2.952f+j*1.024f,-.487f},.091f,iron,9);
   }
  }
  post({5.43f,.03f,5.567f},4.021f,-1,0xffbb61);post({-6.24f,0,3.426f},4.68f,1,0xffb65c);
  post({2.89f,0,20.241f},5.62f,1,0xffb462);
  post({12.33f,.03f,5.961f},5.04f,-1,0xf1be6d);
  // curb, double yellow kerb lines and miniature bollards
  for(float side:{-1.f,1.f}){
   float z=8.38f+3.09f*side;
   // Segment at the paving joints. A single, nearly edge-on 44 m
   // triangle crossing the near plane loses depth precision on the move.
   for(int k=-11;k<11;k++){
    float x=1+2*k;
    g.box({x,.025f,z},{2.0001f,.128f,.213f},concrete);
    for(int j=1;j<=2;j++)g.box({x,.006f,z-side*(.133f+.161f*j)},
          {2.0001f,.004f,.096f},{PAINT,0xba8624});
   }
   for(int i=-8;i<=9;i++)if(i<-2||i>0){
    V p{i*1.61f,0,z+side*.173f};
    g.stick(p,p+Y*.892f,.024f,iron,6);
    g.stick(p+Y*.813f,p+Y*.871f,.028f,{PAINT,0x79623a},6);
    for(float h:{.493f,.873f})g.stick(p+Y*h,p+X*1.619f+Y*h,.022f,iron,6);
   }
  }
  for(int i=-6;i<8;i++)g.box({4.13f*i,.004f,8.371f},{2.29f,.007f,.107f},{PAINT,0x99947a});
  for(int j=0;j<23;j++){
   float x=rr.r(-32,35),z=rr.r(26,28),h=rr.r(1.82f,3.44f);
   g.box({x,1.631f,z},{3.62f,3.29f,7},{STORE,0x625d53,float(j%3+2)});
   light({x,h,z-3.642f},{3.54f,.176f,.148f},j%3==0?0xff7152:j%3==1?0xcdcfa9:0xffb84a,rr.r(.94f,1.66f));
   for(int k=0;k<5;k++)if(rr.test(.52f))light({x+rr.pm()*1.63f,h*.833f,z-3.661f},{.222f,.484f,.078f},rr.test(.5f)?0xffbe6f:0xd6ffe5,rr.r(.59f,1.07f));
  }
  // A few warm old shops behind the car park.
  const V amber{1.73f,.811f,.243f},cyan{.659f,1.39f,1.326f},red{1.88f,.221f,.058f};
  auto kiosk=[&](V o,float a,float w,float h,std::u16string name,V fascia,V letters){
   V x=orient(X,a),f=orient(Z,a);auto at=[&](float u,float v,float s){return o+x*u+Y*v+f*s;};
   auto bar=[&](float u,float v,float z,float a,float b,float c,Mat m){g.brick(at(u,v,z),x*(a*.5f),Y*(b*.5f),f*(c*.5f),m);};
   bar(0,h*.5f,.146f,w,h,.371f,deep);
   for(int l=-1;l<2;l++){
    float c=l*w*.295f;
    bar(c,h*.421f,-.051f,w*.274f,h*.613f,.044f,{GLOW,letters*rr.r(.184f,.411f)});
    for(int m=0;m<5;m++)bar(c,h*(.13f+.123f*m),-.102f,w*.278f,.039f,.129f,iron);
    for(int m=0;m<37;m++)bar(c+rr.pm()*w*.121f,h*(.186f+.123f*rr.i(0,3)),-.139f,rr.r(.024f,.121f),rr.r(.068f,.282f),.038f,{GLOW,mix(rgb(0x101919),letters,rr.r(.064f,.512f))});
    bar(c,h*.781f,-.161f,w*.255f,.073f,.169f,{GLOW,letters*1.21f});
   }
   bar(0,h*.914f,-.231f,w*.994f,h*.209f,.281f,iron);
   signs.hang(g,at(0,h*.914f,-.38f),x*(w*.967f),Y*(h*.182f),name,fascia,letters);
   bar(0,.207f,-.159f,w,.414f,.319f,iron);
   bar(0,h*.82f,-.476f,w*1.025f,.084f,.489f,iron);
  };
  kiosk({5.241f,0,14.371f},-.231f,4.761f,3.583f,u"大安藥房",rgb(0x114132),cyan);
  kiosk({9.592f,0,13.357f},-.23f,3.82f,3.388f,u"海旁冰室",V{1.12f,.713f,.298f},V{.411f,.131f,.01f});
  kiosk({-6.263f,0,10.775f},-.19f,4.711f,3.251f,u"成記茶餐廳",rgb(0x1c2925),amber);
  V beam={7.52f,4.985f,12.965f};
  g.box(beam,{.814f,3.96f,.314f},iron,.232f);
  signs.hang(g,beam-Z*.253f,orient(X,.232f)*.746f,Y*3.852f,u"大安藥房",rgb(0x153831),V{1.35f,.423f,.158f},true);
  signs.hang(g,{-1.52f,2.623f,10.151f},orient(X,-.204f)*3.367f,Y*.514f,u"停車場入口",V{.073f,.184f,.226f},V{.877f,1.091f,1.081f});
  for(int i=0;i<6;i++){
   V a{-10.581f,3.454f+.219f*i,6.057f},d{15.183f,3.766f+.063f*i,20.009f};
   g.curve(a,mix(a,d,.332f)-Y*rr.r(.311f,1.574f),mix(a,d,.721f)-Y*.715f,d,.016f,.019f,{METAL,0x172120},14,3,0);
  }
  // The traffic signals guard a small pedestrian gap in the railings
  for(auto a:{V{4.366f,0,11.596f}}){
   g.stick(a,a+Y*2.619f,.039f,chrome,7);
   g.box(a+Y*2.136f,{.313f,.906f,.287f},deep);
   for(int i=-1;i<=1;i++)g.ell(a+Y*(2.161f+.262f*i)-Z*.151f,{.095f,.095f,.029f},i==1?Mat(GLOW,V{1.73f,.201f,.067f}):deep,9);
  }
 }
 #include "taxi.hx"
};

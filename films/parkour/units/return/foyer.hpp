#pragma once
#include "garden.hpp"
struct Foyer:Stair {
 using Stair::Stair;
 void outsideWindow(){
  // The stabilized wide lens draws this peripheral reveal slightly outwards.
  const float X=G[15]+curve(t,{{335,.045f},{348,.028f},{360,-.022f},{370,-.085f},{377,-.155f},{383,-.243f},{389,-.29f}}),Y=G[43]+.034f,Z=G[16]-G[44];
  // Return wall is canted in plan. Here the wall reveal opens on to the daylit bridge.
  V dz={G[52],0,-2.35f},dx={.361f,0,0},up={0,1,0},p={X,0,Z};
  auto stone=[](V p,float a,float b){return C{123,123,117}+3*b-12*bell(p.y,2.97f,.29f)-11*gate(0,.8f,a);};
  rect(p+dx+up*Y,dz*3,up*5.42f,18,25,stone);
  rect(p+dx+up*Y,dz*3,dx*(-1.f),20,5,[](V,float a,float b){return C{110,112,110}+8*b;});
  rect(p+dx-up*.01f,dz*3,up*(-3.f),18,12,stone);
  rect(p+dx,dz*3,dx*(-1.f),18,4,[](V,float a,float b){return C{122,125,119}+8*b;});
  rect(p-up*.01f,dx,up*8.35f,6,58,[](V p,float a,float b){return C{130,133,132}-18*bell(a,0,.15f)-12*bell(p.y,G[43],.21f)+6*bell(p.y,1.03f,.8f)-6*bell(frac(p.y*2.13f),.62f,.1f);});
  rect(p+dx,{0,0,G[44]+.12f},up*8.35f,5,58,[](V p,float a,float b){return C{139,140,137}-15*bell(p.y,2.72f,.3f);});
  rect(p,dz*2.35f,up*Y,95,96,[](V p,float a,float b){
   float v=p.y;C c=C{140,156,162};
   if(v<2.3f&&v>1.88f)c={124,139,140};
   if(v<1.95f&&v>1.71f)c={124,147,165};
   if(v<1.72f&&v>.58f){
    c=mix(C{104,127,132},trees()(.25f+p.z*.048f,1.7f-v),.26f);
    c+=C{3,7,5}*gate(5.53f,6.07f,p.z);
    if(v>1.44f&&v<1.65f&&p.z>5.16f)c=C{164,186,209};
    if(v>1.36f&&v<1.44f)c=C{102,123,136};
   }
   if(v<.85f)c=C{139,165,173}-25*bell(p.z,5.33f,.065f);
   if(v<.51f)c=C{145,167,169}-28*bell(v,.18f,.09f);
   if(v<.1f)c={114,128,130};
   return c-15*bell(a,0,.037f)-4;
  });
  for(float z:{.009f,.319f,1.13f}){
   V a=p+dz*z+dx*.04f;
   stroke(a,a+up*Y,dz*(z>.03f? .0026f:.0095f),z>.03f?C{89,106,109}:C{41,43,38});
  }
  for(float y:{.008f,Y-.003f})for(float u=0;u<2.1f;u+=.13f)
    stroke(p+up*y+dz*u+dx*.08f,p+up*y+dz*(u+.13f)+dx*.08f,up*.014f,{52,55,52});
  for(float y:{.32f,.40f,1.35f,3.56f})stroke(p+up*y+dx*.12f,p+up*y+dz*2.1f+dx*.12f,up*.0042f,{77,99,98});
  // The upper return is open to a second, much deeper light well.
  // Its canted sill is the 3D intersection of sight planes fitted through
  // thirteen measured positions of the diagonal edge.
  if(t<394){
   float right=curve(t,{{335,183},{345,191},{355,188},{365,183},{373,190},{378,184},{383,146},{385,136},{390,104},{394,55}});
   float tilt=curve(t,{{335,.098f},{355,.06f},{365,.02f},{373,-.047f},{383,-.135f},{392,-.144f}});
   for(int j=0;j<min(h,int(371*s));j++){
    float y=(j+.5f)/s,rx=right+tilt*y;
    for(int i=0;i<min(w,int(rx*s+.5f));i++){
     V d=cam.ray(i,j);
     float hit=(5.00358f-.0494043f*(5-cam.o.z)-cam.o.y)/(d.y-.0494043f*d.z);
     if(hit<.1f)continue;
     V w0=cam.o+d*hit;
     float inset=w0.x-(-2.37368f+.0718068f*(w0.z-5));
     if(inset<-.009f||w0.z>11.24f)continue;
     float qx=cam.o.x+d.x*(14.53f-cam.o.z)/d.z;
     float qy=cam.o.y+d.y*(14.53f-cam.o.z)/d.z;
     float fade=gate(363,380,t);
     C c=mix(C{152,171,176},C{147,158,161},fade)+V{10,8,7}*gate(6.2f,11.f,w0.z);
     c=c-(17+46*gate(360,374,t))*bell(qx,-2.49f,.043f)-5*bell(frac(qy*.94f),.68f,.041f);
     c+=C{7,7,5}*bell(inset,.028f,.036f)-6*bell(inset,.11f,.031f);
     float blend=gate(-.011f,.013f,inset)*gate(11.26f,10.63f,w0.z)*gate(393,386,t);
     Pix&q=pix[j*w+i];
     q.c=mix(q.c,c,blend);
     if(blend>.53f)q.z=1/hit;
    }
   }
  }
 }
 float entranceShade()const{
  return curve(t,{{397,0},{404,0},{412,.39f},{418,.62f},{426,.86f},{432,.95f},{438,1.0f},{442,.76f},{446,.18f},{451,0.f}});
 }
 float jamb()const {
  // Residual lens distortion measured along the black vertical frame.
  return curve(t,{{405,2.10f},{412,2.14f},{418,2.11f},{426,2.13f},{428,2.13f},{431,2.23f},{433,2.30f},{435,2.28f},{438,2.16f},{440,2.20f},{442,2.35f},{444,2.41f},{447,2.21f},{450,1.975f},{452,2.10f},{454,2.40f},{457,2.5f}});
 }
 void corridor(){
  if(t<378)return;
  float L=G[31],X=G[32],Z=G[33],Z1=G[34],Z2=G[35],D=G[29],D1=D+G[47],D2=D+G[53],R=jamb(),H=G[49],Xw=X+G[48];
  float close=gate(427,447,t),oblique=entranceShade();
  auto faceTint=[&](V p,float a,float v){
   float q=gate(1.9f,.1f,p.y);
   C top={193,196,193},low={167,177,181};
   C c=mix(top,low,q);
   c=mix(c,mix(C{151,157,157},C{176,174,166},gate(0,2.4f,p.y)),close);
   c+=3*bell(a,.68f,.4f)-7*bell(a,.999f,.07f)-6*bell(p.y,0,.08f);
   float bounce=gate(409,421,t)*gate(428,417,t);
   c+=6*bounce*gate(.2f,1.8f,p.y)-5*oblique*gate(.22f,.8f,a)+4*bell(a,0,.21f);
   for(float y:{.735f,1.45f,2.165f,2.88f}){
    c=c-4*bell(p.y,y,.008f)+4*bell(p.y,y+.008f,.006f);
   }
   return c;
  };
  auto sideTint=[&](V p,float a,float v){
   C c=mix(C{144,153,156},C{158,157,152},gate(.1f,2.f,p.y))-17*close;
   c+=14*oblique*gate(-.2f,-1.32f,p.z)*gate(.1f,1.43f,p.y);
   c+=gate(435,446,t)*(7*bell(p.y,1.76f,1.02f)-12*bell(p.y,3.32f,.27f)-5*bell(p.z,-1.88f,.41f));
   for(float y:{.735f,1.45f,2.165f,2.88f})c=c-6*bell(p.y,y,.029f);
   c=c-29*bell(p.y,3.31f,.135f)-5*bell(p.y,.01f,.05f)+5*bell(p.z,Z,.32f);
   return c;
  };
  // Vertical roundover at the leading corner.
  float rad=.09f;
  rect({X+rad,.028f,Z},{L-rad-X,0,0},{0,3.37f,0},25,64,faceTint);
  rect({X,.028f,Z+rad},{0,0,Z1-Z-rad},{0,3.4f,0},22,38,sideTint);
  grid(16,50,[&](float a,float v){
   float th=a*PI*.5f;
   V p={X+rad*(1-cosf(th)),.028f+3.37f*v,Z+rad*(1-sinf(th))};
   return Vertex{p,mix(sideTint(p,0,v),faceTint(p,0,v),gate(.16f,1,a))};
  });
  for(float y:{.735f,1.45f,2.165f,2.88f}){
   for(int i=0;i<2;i++){
    float b=y+.006f*i;
    xy(Z-.0015f,X+rad,b,L-.028f,b+.003f,faceTint({X,b,Z},.45f,0)+(i?8:-10));
    zy(X-.0018f,Z+rad,b,Z1,b+.003f,sideTint({X,b,Z},.4f,0)+(i?6:-8));
   }
  }
  zy(L,Z,0,D1,3.37f,{177,183,182});
  xy(Z+.002f,X+.055f,0,L,.033f,{151,157,161});
  zy(X+.003f,Z+.024f,0,Z1,.035f,{97,105,104});
  rect({X,.018f,Z1},{Xw-X,0,0},{0,2.98f,0},5,20,[](V,float a,float v){return C{144,146,137}-25*a-8*gate(.84f,1,v);});
  rect({X,2.96f,Z1},{0,0,Z2-Z1},{0,.41f,0},26,9,sideTint);
  rect({X,2.96f,Z1},{Xw-X,0,0},{0,0,Z2-Z1},9,16,[](V,float a,float v){return C{99,99,93}-19*a;});
  rect({X,0,Z2},{Xw-X,0,0},{0,3.23f,0},5,20,[](V,float a,float v){return C{134,137,131}-18*a;});
  rect({X,0,Z2},{0,0,11.5f},{0,3.34f,0},28,30,[&](V p,float a,float v){
   float z=p.z;C c=sideTint(p,a,v);
   if(z>8.6f&&z<12.2f&&p.y<2.92f)c=mix(C{123,138,137},C{98,111,104},v);
   if(z>12.2f)c+=25;
   return c+12*a;
  });
  // Opposite floor, trees and the footbridge reflected in the side window.
  rect({Xw,.0f,Z1},{0,0,Z2-Z1},{0,2.963f,0},132,130,[&](V p,float u,float v){
   float z=p.z,y=p.y;
   C c=C{125,125,111}+18*v+6*gate(.2f,.65f,u);
   if(y>1.95f)c=C{130,135,127}+15*gate(.42f,.95f,u);
   if(y>2.46f)c+=8;
   float fy=y+.03f*z;
   float turn=gate(438,451,t);
   c=c-12*turn*gate(1.9f,1.5f,fy);
   c+=turn*(6*noise(1.5f*z,fy*2.f)+7*bell(z,3.06f,1.35f));
   if(fy>1.54f&&fy<1.86f){
     c=C{108,102,78}+12*gate(.14f,.84f,u);
     if(fy>1.72f&&u>.28f)c+=C{25,40,52};
   }
   if(y<1.45f){
    float glassZ=frac(.72f*z+.045f*y);
    float column=gate(.14f,.025f,abs(glassZ-.5f));
    float support=gate(.10f,.05f,abs(glassZ-.34f*abs(y-.75f)-.31f));
    c=C{124,132,117}+gate(.15f,.8f,u)*5-24*column-11*support;
    c+=C{8,17,22}*gate(.32f,1.35f,y)*gate(.35f,.85f,u);
    c+=13*bell(y,.6f,.072f)-9*bell(y,.84f,.05f)-11*bell(y,1.14f,.12f);
    c+=13*bell(y,.48f,.1f)-16*gate(.35f,.02f,y);
   }
   float green=gate(432,454,t)*(.03f+.12f*bell(y,.78f,.63f))+.018f;
   c=mix(c,trees()(.15f+z*.041f,.38f+(1.21f-y)*.52f),green);
   float sun=gate(449,425,t);
   if(y<1.33f)c=mix(c,C{148,166,160}+17*bell(z,1.6f,.31f),.43f*sun);
   if(y>1.72f&&y<1.91f&&z>1.41f)c+=C{27,39,49}*sun;
   return c-18*bell(u,.95f,.026f)-12*bell(y,2.955f,.018f);
  });
  rect({X,-.001f,Z1},{Xw-X+.03f,0,0},{0,0,Z2-Z1},6,24,[](V p,float a,float b){
   return C{131,142,141}-16*a-4*bell(b,0,.14f);
  });
  for(float z:{Z1,Z2})zy(Xw-.009f,z-.025f,0,z+.025f,G[50],{62,65,58});
  for(float y:{.006f,G[50]-.024f})zy(Xw-.005f,Z1,y,Z2,y+.018f,{53,58,55});
  for(float z:{1.69f,3.f,4.31f})zy(Xw-.012f,z-.003f,0,z+.003f,2.96f,{78,91,87});
  // Long concourse.
  rect({-12,-.007f,-9},{29,0,0},{0,0,7.32f},92,66,[&](V p,float a,float v){
   float x=p.x,z=p.z;
   C c=mix(C{147,155,156},C{169,174,170},gate(X-1,X+1,x));
   c+=5*gate(-2.15f,-4.2f,z)-24*bell(z,Z,.067f)*gate(L+.05f,L-.1f,x)-8*bell(z,-1.76f,.22f);
   return c+C{5,6,5}*bell(x,2.68f,.73f)-oblique*(5+6*bell(x,-2.2f,1.8f))-4*gate(410,418,t)*gate(424,416,t);
  });
  rect({X-3.05f,-.005f,Z},{3.07f,0,0},{0,0,15.4f},24,55,[&](V p,float a,float v){
   float angle=gate(433,450,t);
   float reflected=bell(p.z,1.29f,1.67f);
   C c=C{147,153,152}-18*bell(p.x,X,.13f)+12*gate(3.f,8.f,p.z)-9*bell(p.z,Z1,.17f);
   c=c-C{29,28,30}*angle*(.64f+.34f*reflected)*gate(X-3.22f,X-.17f,p.x);
   return c-6*bell(p.x,X-1,.75f);
  });
  for(float x:{X,X+1.22f,1.941f,4.37f})
   stroke({x,-.003f,-8},{x,-.003f,Z},{.0038f,0,0},{126,132,129});
  for(float z:{Z,-4.39f,-6.88f})stroke({-9,-.003f,z},{7,-.003f,z},{0,0,.003f},{119,126,127});
  // The limestone pilaster turns a corner at the head of the long glazed walkway.
  rect({R,0,D},{0,0,-.207f},{0,3.04f,0},8,23,[](V p,float a,float b){
   return C{162,160,145}+7*b-14*bell(a,0,.2f)-5*bell(a,1,.09f);
  });
  rect({R,0,D-.207f},{.637f,0,0},{0,3.04f,0},14,20,[](V p,float a,float b){
   return C{180,186,181}+4*a+4*b-6*bell(a,.99f,.08f)-5*bell(p.y,.03f,.031f);
  });
  rect({R+.637f,0,D-.207f},{0,0,.207f},{0,3.04f,0},12,19,[](V p,float a,float b){
   return C{178,183,178}-5*a-12*bell(a,1,.21f)+4*b;
  });
  xy(D-.211f,R,.0f,R+.64f,.086f,{157,165,163});
  zy(R-.003f,D,.0f,D-.21f,.087f,{136,140,136});
  rect({R+.615f,0,D},{9.48f-R-.61f,0,0},{0,3.35f,0},110,71,[&](V p,float u,float v){
   float x=p.x,y=p.y;
   C c=C{181,188,183}+4*v+3*bell(x,3.44f,.81f);
   if(x<4.7f)return c-7*bell(y,.021f,.047f);
   if(y<2.85f){
    float fy=y-.06f*(x-4.7f);
    c=C{174,184,183}+6*v+8*bell(y,.7f,.42f)-12*bell(x,8.47f,.13f);
    float band=gate(.78f,1.08f,fy)*gate(1.71f,1.58f,fy);
    c=c-(9+13*noise(x*5.5f,fy*4.6f))*band;
    c=c-14*bell(fy,1.73f,.027f)-8*bell(fy,2.31f,.066f);
    if(x>8.47f)c=c-C{19,20,24}*gate(8.82f,8.46f,x);
   }
   if(x>8.47f&&x<9.31f&&y<.73f)c=mix(C{113,123,126},C{94,108,116},u)+12*bell(y,.68f,.046f);
   return c-12*bell(y,2.82f,.024f)-8*bell(y,3.27f,.023f);
  });
  for(float x:{4.71f,5.97f,7.17f,8.45f,9.39f})
   xy(D-.024f,x-.021f,.012f,x+.021f,3.06f,x<5?C{149,160,154}:C{128,137,131});
  for(float y:{.017f,2.81f,2.89f,3.f}){
   for(float x=4.71f;x<9.4f;x+=.24f)stroke({x,y,D-.032f},{x+.24f,y,D-.032f},{0,.01f,0},{101,111,104});
  }
  for(float x:{5.87f,6.08f,7.05f,7.26f}){
   zy(x-.015f,D-.125f,.93f,D-.115f,1.78f,{83,87,79});
   for(float y:{.94f,1.76f})zy(x-.02f,D-.115f,y-.01f,D-.003f,y+.01f,{90,95,89});
  }
  for(float x=4.8f;x<8.33f;x+=.159f)xy(D-.035f,x-.011f,.983f,x+.011f,1.031f,{85,92,89});
  // White header. Door runs on a recessed satin aluminium track.
  rect({L,3.005f,Z},{R-L+.56f,0,0},{0,.35f,0},44,6,[&](V p,float a,float b){
   return C{172,173,166}-12*bell(p.y,3.01f,.04f)-8*bell(p.y,3.31f,.03f);
  });
  rect({L,3.003f,Z},{R-L,0,0},{0,0,D2-Z+.17f},38,6,[](V,float a,float v){
   return C{179,180,174}-19*bell(v,.17f,.09f)-28*bell(v,.55f,.12f);
  });
  for(float y:{3.031f,3.225f,3.321f})xy(Z-.005f,L,y,R+.5f,y+.008f,{108,108,101});
  rect({-13.f,3.34f,-9.7f},{34,0,0},{0,0,7.805f},44,31,[](V p,float a,float v){
   return C{178,178,173}-9*gate(-6,2,p.x)+C{-6,3,3}*gate(-1,5,p.x)-8*bell(p.z,-1.92f,.04f);
  });
  for(float x:{X-.92f,X+3.9f,4.f,9.2f})xz(3.336f,x-.007f,-9,x+.007f,Z,{146,145,139});
  for(float z:{-6.45f,-3.25f,Z})xz(3.333f,-11,z-.006f,15,z+.006f,{131,135,128});
  // Threshold tracks
  xz(.002f,L,D-.042f,R,D+.048f,{118,117,111});
  xz(.003f,L,D-.036f,R,D+.033f,{108,107,100});
  for(float z:{D-.032f,D+.024f})xz(.004f,L,z-.005f,R,z+.005f,{73,73,68});
  xz(.005f,L,D1-.019f,G[26],D1+.01f,{46,46,43});
  zy(R-.015f,D-.022f,0,D+.021f,H,{27,27,23});
  xy(D-.022f,R-.018f,0,R+.028f,H,{39,38,33});
  xy(D-.023f,R+.022f,0,R+.032f,H,{85,81,75});
 }
 void glass(){
  if(t<375)return;
  float D=G[29],LD=D+G[47],R=jamb(),L=G[31],oblique=entranceShade();
  int gi=std::clamp(int(t)-378,0,67);float xL=PANES[gi][0],xR=PANES[gi][1];
  float lineY=curve(t,{{375,517},{385,454},{390,430},{393,402},{400,352},{407,309},{412,273},{417,258},{420,255},{427,273},{433,297},{441,364},{448,488},{452,548},{456,636},{464,828}});
  float dy=curve(t,{{378,.09f},{393,.112f},{407,.123f},{420,.13f},{433,.119f},{444,.119f},{452,.153f},{464,.221f}});
  float lowY=curve(t,{{375,980},{385,842},{390,778},{393,719},{400,648},{407,594},{412,556},{417,521},{420,515},{427,495},{433,483},{441,544},{448,659},{452,714},{464,934}});
  float thick=curve(t,{{375,160},{393,97},{400,78},{407,61},{417,56},{427,47},{442,43},{464,38}});
  float mark=curve(t,{{378,.98f},{393,1.f},{400,1.011f},{407,.997f},{412,.983f},{417,.981f},{420,.991f},{427,1.102f},{433,1.093f},{441,.995f},{455,.955f},{464,.99f}});
  float fader=gate(430,455,t);
  // The pull bars are reflected in the entrance glass. Their virtual
  // images stand 1.17 m beyond the pane, so they slide past its decals.
  struct Pull {
   V a,b;
   float width;
   int section;
  }bar[20];int total=0;
  if(t>385&&t<411){
   float fitY=curve(t,{{386,-.032f},{393,-.019f},{399,.009f},{405,.017f},{411,.021f}});
   for(int i=0;i<2;i++){
    float x=-2.405f-.151f*i,z=-.574f-.045f*i,h=.999f+fitY-.012f*i;
    auto project=[&](V p){V q=cam.pixel(p);return V{(q.x+.5f)/s,(q.y+.5f)/s,q.z};};
    auto segment=[&](V a,V b,int section){bar[total++]={project(a),project(b),i?10.2f:9.1f,section};};
    V st={x,h+.055f,z};
    segment({x,h+1.2f,z},st,0);
    for(int j=1;j<=5;j++){
     float a=PI*.1f*j;
     V end={x+.035f*(1-cosf(a)),h+.055f*(1-sinf(a)),z-.04f*(1-cosf(a))};
     segment(st,end,1);st=end;
    }
    segment(st,{-2.157f-.019f*i,1.014f+fitY-.011f*i,-1.63f},2);
   }
  }
  float rimW=curve(t,{{375,.046f},{385,.041f},{393,.036f},{398,.032f},{409,.028f},{420,.028f},{440,.026f},{450,.02f}});
  float rimOffset=curve(t,{{379,-.009f},{391,-.005f},{397,-.003f},{404,.005f},{414,.003f},{420,.008f},{432,.006f},{442,.01f}});
  float late=gate(399,421,t);
  auto const& forest=trees();
  for(int yi=0;yi<h;yi++)for(int xi=0;xi<w;xi++){
   V dir=cam.ray(xi,yi);if(dir.z<.01f)continue;
   float a=(LD-cam.o.z)/dir.z;float lx=cam.o.x+dir.x*a;
   bool left=lx<=xL+.004f&&lx>=L-.08f&&a>.025f;
   if(!left)a=(D-cam.o.z)/dir.z;
   if(a<.025f)continue;
   float X=cam.o.x+a*dir.x,Y=cam.o.y+a*dir.y;
   if(Y<.004f||Y>3.038f)continue;
   Pix& q=pix[yi*w+xi];if(q.z*a>1.006f)continue;
   // When seen obliquely from the gallery, the entrance loses daylight
   // before the corner catches the white reflection from the courtyard.
   if(X>L-.077f&&X<R-.009f)
    q.c=q.c-C{16.8f,16.2f,16.f}*(oblique*(1.f-.21f*gate(.51f,1.83f,X)));
   if(!left&&(X<xR+rimOffset-.5f*rimW||X>R-.015f))continue;
   float x=(xi+.5f)/s,y=(yi+.5f)/s;
   float v=lineY+dy*(x-800),bottom=lowY-.153f*(x-800);
   float fraction=(y-v)/max(49.f,bottom-v);
   float u=atan2f(dir.x,dir.z)*.70f+.018f*cam.o.x+.021f;
   float wobble=noise(u*92,6.1f+fraction*4)*.048f+noise(u*231,3.7f+fraction*7)*.031f;
   u=left?u*.61f+.166f:u*.78f+.118f;
   float skyH=.041f+wobble+fraction*.738f+.083f*noise(u*27.f,5.121f);
   C wild=forest(u+.0028f*noise(fraction*9,u*161),skyH);
   bool sky=wild.z>wild.x+43;
   C tint=left?C{176,181,182}:C{169,181,178};
   C skyC=left?C{160,188,221}:C{166,188,214};
   C reflection=tint;
   if(y<v){
    reflection+=C{7,5,3}+10*gate(v,v-230,y);
    float height=(v-y)/thick;
    if(height>1&&height<1.26f)reflection=reflection-(height>1.18f?29:17);
    if(height>1.04f&&height<1.075f)reflection+=11;
   }
   else if(y<bottom){
    C green=left?C{141,148,141}:C{148,159,139};
    C shade=(wild-C{72,81,48})*(left?.45f:.41f);
    if(!sky){
     C extra=forest(u*1.968f+.23f,skyH*1.33f+.12f);
     if(extra.z<extra.x+41)shade+=C(extra.x-73.f)*.16f;
    }
    reflection=sky?skyC:green+shade+C{5,5,2}*gate(.2f,1,fraction);
    if(!left)reflection+=C{7,6,7};
   }else{
    reflection=left?C{151,159,164}:C{159,173,175};
    reflection=reflection-8*gate(bottom,bottom+90,y);
   }
   float strength=(left?.61f:.63f)-.16f*fader;
   C c=mix(q.c+C{-2,0,1},reflection,strength);
   if(left){
    c+=C{2,5,7}*gate(-2.1f,-2.8f,X);
    c=c+8*gate(.12f,.47f,xL-X)*gate(372,399,t)*(1-gate(399,410,t));
   }
   if(!left)c=c-4.5f*gate(405,429,t)-11.f*gate(429,447,t)
      +6*gate(400,384,t)+7*gate(427,441,t)*gate(451,446,t)+5*gate(410,403,t)*gate(1.f,.1f,Y);
   if(left&&q.c.y>164&&Y<1.04f)c=mix(c,q.c,.72f);
   if(!left)c+=C{-1,2,2};
   if(left&&xL-X>.055f&&X< -2.51f&&Y<1.08f){
    float bevel=gate(-2.51f,-2.6f,X)*gate(1.08f,1.015f,Y);
    c=mix(c,C{165,175,183}+(q.c-C(150))*.5f,.34f*bevel);
   }
   float edge=left?xL-X:X-xR;
   if(left){
    if(edge>0&&edge<.036f)c=mix(c,C{136,137,124},.43f);
    float width=.021f+.023f*gate(410,438,t);
    c=mix(c,C{116,116,102},gate(width*1.24f,.85f*width,edge)*gate(395,409,t)*.83f);
    c=c-6*oblique;
    if(edge<.006f)c=mix(c,C{50,105,115},gate(420,386,t)*.53f+.32f);
    else if(edge<.010f)c+=6;
    c=c-7*bell(edge,.041f,.005f)-4*bell(edge,.038f,.002f);
    if(total){
     float weight=0; C result;
     for(int j=0;j<total;j++){
      auto&seg=bar[j];V a=seg.a,b=seg.b;
      if(x<min(a.x,b.x)-24||x>max(a.x,b.x)+24||y<min(a.y,b.y)-28||y>max(a.y,b.y)+28)continue;
      float dx=b.x-a.x,dy=b.y-a.y;
      float tx=sat(((x-a.x)*dx+(y-a.y)*dy)/(dx*dx+dy*dy+.0001f));
      float rx=x-(a.x+tx*dx),ry=y-(a.y+tx*dy);
      float r=seg.width*mix(a.z,b.z,tx);
      float side=(rx*dy-ry*dx)/(sqrtf(dx*dx+dy*dy+.0001f)*r);
      float rr=hypotf(rx,ry);
      float a0=gate(r+6.5f,r-3.4f,rr)*gate(411,405,t)*gate(382,389,t);
      if(a0>weight){
       C chrome;
       if(!seg.section)chrome=C{177,181,176}+43*bell(side,-.47f,.38f)-39*bell(side,.63f,.51f);
       else if(seg.section==1)chrome=C{76,78,70}+45*bell(side,-.37f,.43f);
       else chrome=C{68,69,65}+27*bell(side,.62f,.24f)+13*tx+89*gate(.52f,.98f,tx);
       result=chrome;weight=a0;
      }
     }
     if(weight>.001f)c=mix(c,result,weight*.56f);
    }
   }else{
    if(edge<.5f*rimW+rimOffset){
     float pos=gate(-rimW*.5f,rimW*.5f,edge-rimOffset);
     C a=mix(C{23,76,91},C{9,34,42},late);
     C b=mix(C{36,95,111},C{26,60,68},late);
     c=mix(a,b,pos)+C(2)*fader;
    }else if(edge<.5f*rimW+rimOffset+.002f)c=c-8;
    if(abs(X+.139f)<.003f)c=c-19;
    // Raised stair pictogram and compact white access plate.
    float px=X+.631f,py=Y-(mark+.408f);
    if(abs(px)<.11f&&abs(py)<.052f){
      c=C{179,183,184}-12*bell(px,-.105f,.007f)-8*bell(py,-.05f,.003f);
      for(int j=0;j<2;j++)if(abs(py-(j?.015f:-.012f))<.007f&&abs(px)<(j?.041f:.081f)&&frac(px*77)>.21f)
        c=c-64;
    }
    if(py>.084f&&py<.272f){
     float v0=py-.084f;float d=px-.064f+floorf(v0/.061f)*.047f;
     if(abs(d)<.008f||(d<0&&d>-.046f&&frac(v0/.061f)>.85f))c+=16;
     if(abs(d+.012f)<.006f)c=c-12;
    }
   }
   float spacing=left?.137f:.134f;
   float d=fabsf(frac((edge-(left?.164f:.12f))/spacing+.5f)-.5f)*spacing;
   if(edge>.06f&&d<(left?.00655f:.0058f)&&abs(Y-mark)<.029f)c=mix(c,C{28,28,25},left?.59f:.37f);
   q.c=c;
   // Reflected foliage occupies the virtual image plane, far behind the moving pane.
   bool closeDetail=edge<.032f||abs(Y-mark)<.042f||(left&&abs(X-xL+.51f)<.046f);
   if(closeDetail)q.z=1/a;else q.z=mix(q.z,1/a,.08f);
   q.cover=max(q.cover,left?(edge<.006f?150.f:88.f):(edge<.5f*rimW+rimOffset?220.f:70.f));
  }
 }
};

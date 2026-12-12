#include "scene.hpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>

struct Atrium {
 Frame k; float time,travel,iris,fall; Map roof,ceiling,print,sideReflection,shops;
 RGB wall;
 Atrium(Frame view):k(view),print(titlePlane(k)),wall(k.r,k.g,k.b){
  time=(461.4f-k.rail(990))/309.7f;
  travel=sat((1663-k.right.a)/316.f);
  iris=sat((k.r-200.f)/18.f);fall=sat((k.fascia.a-355)/245);
  roof=Map::plane(k.crystal,k.crystalR,k.eave,k.rail).inv();
  ceiling=Map::plane(k.blue,k.right,k.rail,k.back).inv();
  // The ceiling seen in the balcony glass is a virtual plane. Its rear
  // transom moves at a different rate from the glass panel itself.
  float x0=k.spine.a,s0=k.spine.b;
  Line spine{x0-s0*k.glint(x0),s0};
  Line surround{x0+118-(s0-.047f)*k.glint(x0+118),s0-.047f};
  sideReflection=Map::plane(spine,surround,k.glint,k.soffitRef).inv();
  auto shop=[](const Frame &v){
   float t=(v.fascia.a-355)/245.f;
   float h=315+19*t;
   return Map::plane(v.jamb,v.glasspost,v.door,Line{v.door.a+h,v.door.b-.037f});
  };
  shops=shop(track[88])*shop(k).inv();
 }
 // The central roof well is glazed in front of a broad light box. The edge
 // gaskets and the rail below it are separate from the translucent diffuser.
 RGB skylight(float x,float y) const {
  V p=roof(x,y);
  float u=p.x;
  float curve=.43f+.45f*travel-(7.f+5.8f*travel)*sq(u-.5f);
  float E=y-k.eave(x)-(.12f+.53f*travel-8.3f*sq(u-.5f)), R=y-k.rail(x)-curve;
  float l=x-k.crystal(y),r=k.crystalR(y)-x;
  float left=x-k.blue(y),right=k.right(y)-x;
  float side=min(l,r),sider=min(left,right);
  float width=71.5f+4.2f*travel+3.2f*u;
  RGB c;
  if(R<-1){
   if(side<0){
    bool west=l<0;
    float lo=west?left:right;
    float w=lo/(lo-side);
    float threshold=west?.553f:.532f;
    // Warm enamel at the inside returns, with bounced sky on the left.
    float red=west?183+42*ramp(-538,-265,R)+5.8f*ramp(-270,-134,R):
                   175+55*ramp(-386,-16,R);
    red+=iris*2.7f;
    c=west?RGB(red,red+1,red-5.8f):RGB(red,red+1.8f,red-8.1f);
    c=c-3.5f*(1-w)-37*soft(R-2,29)-15*soft(side,8);
    if(w<threshold){
     // A clear fin backed by the returned image of the next louvres.
     RGB cc;
     if(west){
      float header=R+234+16*travel;
      if(header<0){
       cc=mix(RGB(191,212,224),RGB(210,227,236),ramp(-533,-351,R));
       if(w<.235f)cc=mix(RGB(178,204,216),RGB(194,215,227),ramp(-537,-219,R));
       float fin=R+347+10*travel+11*w;
       float fin2=R+494+9*travel+16*w;
       float f=max(stripe(fin,10.5f,2.4f),stripe(fin2,10.4f,2.4f));
       cc=mix(cc,RGB(161,161,150),f*.48f);
       cc=cc-9*max(stripe(fin+8,1.6f,2.7f),stripe(fin2+8,1.4f,2.9f));
      } else if(header<74){
       cc=mix(RGB(204,214,208),RGB(220,225,216),smooth(header/73));
       if(w<.237f)cc=mix(RGB(176,196,195),RGB(185,201,195),smooth(header/72));
       cc=cc-8*stripe(header-51,1.4f,1.8f)-21*soft(header,5);
      } else {
       cc=mix(RGB(228,232,222),RGB(230,239,241),ramp(-140,-23,R));
       if(w<.228f)cc=cc-(3+8*soft(header-81,42));
      }
      float jointY=k.rib(600)-37+8*travel;
      float q=x-(k.blue(jointY)+6-.254f*(y-jointY));
      cc=cc-73*stripe(q,.84,1.25f)*ramp(jointY+3,jointY-10,y);
      cc=cc-102*stripe(y-jointY,1.03f,1.65f)*soft(lo-4,8);
      if(R>-29){
       cc=mix(cc,RGB(184,193,193),.62f);
       cc=cc-18*soft(R,17)-18*soft(w-.31f,.06f);
      }
      cc=cc-22*stripe(lo-5,.78,1.2);
      float insert=7.12f-2.71f*travel;
      if(lo<insert)cc=mix(cc,RGB(114,119,116)+58*ramp(-485,-6,R),.74f);
      cc=cc-11*soft(lo-2.8f,3.1f)*travel;
     } else {
      float header=R+289-6*travel;
      if(header<0)cc=RGB(175,194,203);
      else if(header<94){
       cc=mix(RGB(174,192,192),RGB(186,194,186),ramp(.16,.46,w));
       cc=cc-11*stripe(header-63,1.6,2.5)-23*soft(header,6);
       if(w<.20f)cc=cc-7;
      } else {
       cc=mix(RGB(205,211,196),RGB(227,232,220),ramp(-189,-107,R));
       cc=cc+RGB(-6,0,7)*ramp(.39f,.08f,w);
       cc=cc+RGB(0,3,12)*ramp(-142,-39,R);
      }
      float band=.294f+(R+178)*.00055f;
      cc=cc-15*stripe(w-band,.035f,.014f)*ramp(-118,-236,R);
      cc=cc-18*stripe(w-band+.032f,.004f,.008f)*ramp(-90,-226,R);
      float q=x-(k.right(y-R)+(-.055f+.037f*travel)+(.52f-.29f*travel)*(R-14));
      cc=cc-48*stripe(q,.62,1.13)*ramp(-150,-56,R);
      float mitre=R+40+14*(w-.2f);
      if(mitre>0){
       cc=mix(cc,RGB(172,184,182),.86f);
       cc=cc-35*soft(w-.316f,.108f)+5*soft(w-.45f,.1f);
       cc=cc-32*stripe(w-.31f,.006f,.011f);
      }
      if(lo<6.f)cc=mix(cc,RGB(154,156,152)+31*ramp(-299,-6,R),.64);
     }
     c=cc+iris*3.3f;
     c=c+10*stripe(w-threshold+.003f,.004f,.009f);
    } else {
     if(!west){
      float trace=E+22;
      c=c-7*ramp(-1.7f,1.7f,-trace)*ramp(-165,-37,trace);
      c=c-14*stripe(trace,.74,1.22f);
     }
    }
    c=c-75*stripe(side+.6f,.70f,1.2f)-8*soft(side+4,3);
    return c;
   }
   if(E<0){
    float e=sat(.31f+u*.76f);
    float air=haze(u*5.f,p.y*4.f)*6+haze(u*13.f,p.y*10.f)*3;
    c=mix(RGB(172,207,230),RGB(205,232,249),smooth(e));
    c=c+(air-3)*(.85f-.35f*u);
    float upper=y-k.rib(x)-.22f+1.6f*sq(u-.5f);
    if(upper>-6&&upper<21){
     // The square-section strut has a rounded, reflective upper edge,
     // a blue brushed face, and a pale return catching the sky.
     float face=ramp(-4.9f,-2.3f,upper)*ramp(20.3f,17.4f,upper);
     float lip=ramp(-4.1f,-2.1f,upper)*ramp(5.25f,.12f,upper);
     c=mix(c,RGB(118,145,158),.66f*face);
     c=mix(c,RGB(65,81,91),.94f*lip);
     c=mix(c,RGB(212,212,205),.91f*ramp(12.5f,15.f,upper)*ramp(20.1f,17.9f,upper));
    }
    float next=upper+155+17*u;
    if(next>-3&&next<18){
     c=mix(c,RGB(102,124,134),.75f*stripe(next-1,3.5,2));
     c=mix(c,RGB(126,152,165),.66f*stripe(next-8,4.7f,1.5f));
     c=mix(c,RGB(220,220,209),.84f*stripe(next-14,2.1f,1.1f));
    }
    c=c-1.8f*soft(upper+4,18);
    c=c-11*stripe(side-12,12,3);
    c=c+12*stripe(side-19,.65,1.6);
    c=c-149*stripe(E+.2f,1.57f,1.25f)*ramp(.0f,.2f,min(u,1-u)+.055f);
   } else if(E<width){
    float q=E/width;
    c=mix(RGB(199,221,217),RGB(171,192,195),sat(u*.88f+q*.18f));
    c=c-48*stripe(q-.731f,.0105f,.015f);
    c=c-34*stripe(x-k.glazingL(y),.49f,1.12f);
    c=c-32*stripe(x-k.glazingR(y),.49f,1.12f);
    if(side<22)c=mix(c,RGB(199,212,211),.52f);
    c=c+16*stripe(side-22,.72,1.4);
    c=c-130*stripe(E,1.60f,1.41f)*ramp(.0f,.2f,min(u,1-u)+.055f);
   } else if(R<-25-2*u){
    float h=sat((E-width)/(E-width-R-25));
    c=mix(RGB(230,234,219),RGB(232,240,250),smooth(h*1.17f));
    c=c+iris*3.5f;
    c=c+3*soft(side-16,24);
    if(side<17)c=c-3;
   } else {
    c=mix(RGB(157,190,199),RGB(147,175,183),smooth(u+.02f));
    c=c+5*soft(R+24,8)-19*soft(side,15)-15*soft(R,4)+iris*9;
    c=c+4*soft(side-27,16);
   }
   // The two edges of the low-iron glass are slightly displaced. The
   // white caustic is strongest against the end of the blue front rail.
   float inset=(l<r?33.f:47.f)+.043f*E;
   if(side<inset){
    RGB overlay=mix(RGB(187,213,222),RGB(224,230,212),ramp(16,103,E));
    c=mix(c,overlay,.28f*ramp(-11,-80,R));
    c=c+11*stripe(side-inset+2.9f,.73f,1.3f);
   }
   if(r<65&&E<-20){
    float ghost=r+.61f*(E+19);
    c=c-32*stripe(ghost,.59f,1.2f)*soft(E+49,64);
   }
   c=c-39*stripe(side,.6,1.2);
   return c;
  }
  V a=ceiling(x,y);u=a.x;float aout=min(u,1-u);
  float back=y-k.back(x)-1.85f+15*sq(u-.5f);
  if(R<27){
   float h=sat(R/27);
   c=mix(RGB(170,188,185),RGB(183,197,193),h*.74f);
   c=c+iris*5;
   c=mix(c,RGB(199,193,180),.84f*ramp(.19f,.018f,aout));
   if(aout<.069)c=mix(c,RGB(185,193,189),.68);
   c=c-27*stripe(x-k.glazingL(y),.47f,1.12f);
   c=c-34*stripe(x-k.glazingR(y),.51f,1.07f);
   float f=std::abs(R);
   c=mix(c,RGB(40,45,42),(.87f-.094f*travel)*stripe(f,1.05f,1.06f));
   c=c-19*soft(f,4);
   if(aout<.093f){
    float travelShade=ramp(.09f,.035f,aout);
    RGB bounce=RGB(184,194,191)-19*soft(R,6)+13*iris;
    c=mix(c,bounce,.80f*travelShade);
    c=c+12*stripe((aout-.079f)*769,.68f,1.3f);
   }
   return c;
  }
  if(back<-28.5f){
   float v=(R-27)/(R-27-back-28);
   c=mix(RGB(231,235,220),RGB(232,240,250),smooth(v*1.53f));
   c=c+iris*3.2f;
   float seam=y-k.wire(x)+2.8f*sq(u-.5f);
   c=mix(c,RGB(230,235,222),.83f*stripe(seam,7,3.0f));
   c=c+1.7f*stripe(seam,1.5,1.3f);
   if(seam>-5)c=c-39*stripe(.496f*785-u*785,.56f,1.18f);
   c=mix(c,RGB(227,233,226),.52f*ramp(.038f,0,aout));
   if(aout<.044f)c=c+4*soft(sider-9,7);
  } else {
   c=mix(RGB(163,173,176),RGB(145,181,193),soft(u-.5f,.28f));
   c=c+4*iris;
   c=c-23*soft(sider,16)+10*soft(sider-22,14);
   if(back>0)c=RGB(198,194,184)-33*soft(sider,16);
   c=c-129*stripe(back,1.3,1.4)-25*soft(back,6);
  }
  return c;
 }
 RGB joist(float x,float y,bool west)const{
  float l=west?k.blue(y)-x:x-k.right(y);
  float r=west?x-k.wing(y):k.rwing(y)-x;
  float u=l/(l+r);
  float along=y-k.rail(x);
  float sep=along-(west?8+19*travel:6+38*travel);
  float et=y-k.back(x);
  RGB c;
  if(west){
   float s=along;
   float red=149+.081f*(s+560)+.094f*max(0.f,s+240)+3.8f*iris;
   float g=5.8f*(1-ramp(-552,-267,s))-.9f;
   float b=4.4f-12.7f*ramp(-560,-205,s);
   if(sep>0){
    red=210.5f+21.7f*ramp(-16,117,sep)+3*iris;
    g=-3.8f+4.5f*ramp(88,168,sep); b=-11.3f+5.6f*ramp(78,164,sep);
   }
   c=RGB(red,red+g,red+b)+2.7f*(.5f-u);
  } else {
   float red=168+.059f*(along+249)+.046f*max(0.f,along+103)+9.7f*iris;
   float g=.9f-2.4f*ramp(-140,6,along);
   float b=-7-4.4f*ramp(-223,12,along);
   if(sep>0) {
    red=176+57*ramp(-5,193,sep)+12.2f*iris-19*(1-travel)*ramp(0,123,sep);
    g=-.7f-2.4f*ramp(0,100,sep);b=-12.f-2.8f*ramp(0,110,sep);
   }
   c=RGB(red,red+g,red+b)-3*(u-.5f);
  }
  c=c-2.1f*soft(sep,4);
  c=c-26*soft(et+1,22)-142*stripe(et-1.7f,1.8,1.6f);
  if(et>3.4f)c=RGB(175,172,162);
  c=c-(west?144.f-18*travel:119.f)*stripe(l,1.06,1.18);
  c=c-76*stripe(r,.72,1.3);
  c=c-6*soft(r,6);
  return c;
 }
 RGB westGlass(float x,float y)const{
  float L=k.wing(y)-x,z=y-k.pane(x),edge=x-k.post(y);
  V uv=sideReflection(x,y);
  float v=uv.y*211.f, p=uv.x*118.f; // virtual clearances from the black aluminium spline
  float q=x-k.spine.a;
  if(v<0)v=y-k.glint(x);
  float upper=v+119+23*travel;
  float aperture=q+132-(.295f+.39f*travel)*v;
  float div=q+66+36*travel-v*(.86f+.12f*travel);
  float daylight=ramp(-430,28,v);
  RGB c=mix(RGB(155,166,163),RGB(191,195,182),daylight);
  if(v<-188-28*travel){
   // Reflected blue strip in the opposite well and its two laminated fins.
   float axis=94.5f+30*sq(1-travel)*(1-travel)+10*sq(travel);
   float dx=x-(axis+(.495f-.01f*soft(travel-.22f,.3f)+.037f*sq(travel))*y);
   c=c+RGB(8.5f,7.6f,4.7f)*soft(v+347,176);
   if(dx>0){
    c=mix(RGB(164,187,203),RGB(201,219,225),ramp(-506,-187,v));
    float gap=v+300+49*travel+.036f*(x-253);
    float strut=max(stripe(gap,10.3f,2),stripe(gap+147.1f+4*travel,10.3f,2));
    c=c-4.3f*ramp(-402,-213,v);
    c=mix(c,RGB(144,148,139)+6*soft(gap,12),strut*.68f);
    c=c-9*max(stripe(gap+7,1.5f,2),stripe(gap+155,1.5f,2));
    c=c-9*soft(v+188+28*travel,6);
   }
  }
  float cold=1-ramp(-2.6f,3.3f,div);
  RGB second=mix(RGB(138,159,165),RGB(181,195,191),smooth((v+396)/480));
  second=second-RGB(11.8f,10.8f,9.7f)*soft(v+167,197)*(1-.68f*iris);
  second=second+RGB(7,2,-1)*iris;
  c=mix(c,second,cold*.91f);
  // Fine reveal joints in the panel glimpsed through the next pane.
  c=c-5.6f*soft(q+.67f*v+142,2.2f)*soft(v+288,198);
  c=c-3.8f*soft(q+.67f*v+35,2.1f)*soft(v+209,104);
  c=c-3.3f*soft(v+137+4*travel,1.83f)*soft(q+98,150);
  if(upper>0&&v<0){
   float side=ramp(-16,4,aperture);
   RGB lit=mix(RGB(203,208,196),RGB(228,230,216),ramp(-156,57,q));
   lit=lit+5*ramp(18,92,upper)+iris*2;
   lit=lit-12*cold;
   float glow=ramp(-49,-168,q);
   lit=lit+(RGB(11,7,6)*iris+RGB(2,2,2))*glow;
   lit=lit-(1-glow)*(10-3.5f*iris);
   lit=lit+RGB(0,3,5)*cold;
   lit=lit+3*soft(v+54,67)*soft(q+114,95);
   c=mix(c,lit,side);
   c=c+5*stripe(aperture+8,5,4)*soft(v+69,55);
  }
  if(v>=0&&v<48+6*travel){
   c=mix(RGB(157,172,169),RGB(201,205,193),ramp(-123,76,p));
   float backWall=ramp(-12,-101,p);
   c=c+RGB(12,10,7)*backWall+RGB(7,6,6)*iris;
   c=c-10*ramp(-58,18,p)-6*soft(p-32,32);
   c=c+RGB(11,5,-7)*stripe(p+48,14,1.4f);
   c=c-6*soft(p-54,7);
   c=c-5*stripe(v-25,1.4,3);
   c=c+3*stripe(p+50,22,4);
   c=c-9*soft(p+74-.48f*v,2.1f)*iris;
   c=c+4*stripe(p+55-.48f*v,15,2.1f)*iris;
  }
  if(v>=48+6*travel){
   c=mix(RGB(194,200,193),RGB(230,229,214),ramp(-205,30,p));
   float sky=ramp(-32,-124,p);
   c=c-8*cold+2*iris+4*ramp(38,173,v);
   c=c+sky*(3+5*iris+13*ramp(78,163,v));
   c=c+RGB(2,4,5)*sky;
   c=c-8*ramp(-52,3,p);
   c=c-6*soft(p-6,45)*soft(v-75,49);
   c=c+11*stripe(p+42,13,1.1)*stripe(v-65,16,3)*(.1f+.9f*travel);
   c=c+10*stripe(p+36,15,1.1)*stripe(v-53,5,2)*(1-travel);
   float seam=v-158;
   c=c-7*stripe(seam,7.6f,3.3f)+2.8f*soft(seam,2.f);
   c=c+5*ramp(162,193,v);
   if(v>166)c=mix(c,RGB(220,230,221)+6*iris,.78f);
   c=c+3.6f*soft(p+3,37)*soft(v-196,35);
  }
  // The reflected glass support continues below the last diffuser and
  // changes direction where it meets the head of the lower storey.
  float b=y-k.soffitRef(x);
  float spine=k.spine.a+.87f*(k.soffitRef(x)-k.glint(k.spine.a));
  float edgeX=x-spine;
  if(b>=0&&b<59){
   c=mix(RGB(161,171,169),RGB(173,183,181),ramp(-124,34,edgeX))+3*iris;
   c=c+4*soft(b-6,8)-9*soft(b-29,3);
   if(edgeX>-84+b*.99f)c=mix(c,RGB(217,211,184),.54f);
   c=c+(3+7*iris)*soft(edgeX+113,31);
   c=c+15*soft(b-4,16)*soft(edgeX+36,49)*iris;
   c=c-10*soft(b-34,17)*soft(edgeX+37,56);
   c=c+11*soft(mix(b-8,b-12,travel),4.4f)*soft(edgeX+33,46);
   if(edgeX>36-.18f*b)c=RGB(233,230,212);
   float mitre=edgeX-min(b,13.f)*.86f+.13f*max(0.f,b-13);
   c=c-68*stripe(mitre,1.48f,1.6f)-23*soft(mitre,23);
   c=c-10*stripe(mitre-5.3f,1.4f,1.5f)*ramp(30,4,b);
   c=c-8*soft(mitre+5,13)*soft(b-11,8);
   c=c-8*stripe(mitre+9,5.f,3.f);
   c=c-13*stripe(edgeX+59+.19f*b,.54f,1.15f);
   if(b>12)c=c-13*soft(b-13,14)*soft(mitre-12,24);
  }
  if(b>=59)c=RGB(220,219,202)+7*iris;
  // Refracted and first-surface images of the same black gasket.
  float streak=ramp(-112,-44,v)*(1-ramp(52,123,v));
  c=c-(10+70*stripe(v-25,25,8))*stripe(p,1.8,1.72)*streak;
  c=c+7.4f*soft(p-4,2.1f)*streak;
  c=c-9*stripe(p+42,24,2)*soft(v-28,26);
  c=c+4*soft(p+28,3.3f)*soft(v-22,29);
  c=c-15*stripe(p-10,.8f,1.76)*streak-8*stripe(p-5,9,5)*streak;
  c=c-6*soft(p+18,1.9f)*soft(v+19,103);
  c=c-8*stripe(p+13,.62,2.1f)*stripe(v-158,9,2.5f);
  c=c+5*stripe(p-53,22,16)*ramp(-134,7,v);
  // Overlapping tints and a weak, displaced ghost on the inside surface.
  c=c-3.1f*soft(div+63,4.2f)*soft(v+216,248);
  c=c-2.3f*soft(q+.43f*v+118,4.6f)-2.7f*soft(q+.43f*v+210,4.1f);
  c=c+3.6f*(haze(x*.021f,(y-k.glint(200))*.014f)-.5f);
  float bevel=15.1f+5.8f*travel;
  if(L<bevel){
   c=mix(RGB(125,131,128),RGB(224,216,201),ramp(-490,82,y-k.rail(x)));
   c=c-11*soft(L-8,13)-21*stripe(L-bevel+1.7f,.68,1.2f);
  }
  c=c-9*soft(L-bevel,12);
  float clipped=ramp(1,12,L-bevel);
  c=c-((92-9*travel)*stripe(edge,.78f-.081f*travel,.93f)+(5.2f-1.3f*travel)*soft(edge,4.7f))*clipped;
  c=c+7*stripe(edge-3.4f,.85f,1.55f)*clipped;
  c=c-10*soft(z+7,13);
  float toe=14.21f-6.12f*travel;
  if(z>-toe)c=mix(c,RGB(93,102,102)+13*iris+5*travel+4*sat(x*.004f),.965f);
  c=c-15*stripe(z+toe,.74,1.15f);
  c=mix(c,RGB(30,35,35)+14*travel,stripe(z,2.35f-.65f*travel,1.15f)*.99f);
  return c;
 }
 RGB eastGlass(float x,float y)const{
  float bevel=x-k.rwing(y),z=y-k.rPane(x);
  float v=y-k.eastRef(x);
  float H=k.eastRef(1600);
  // The outer joint, reflected joist and lobby door are at distinct
  // depths. Resolve their pivots against the camera translation and yaw.
  float yaw=1-travel;
  float head=1507.37f-.307f*(H-297)+yaw*(416.84f+323.3f*yaw);
  float seam=x-head-(.2492f-.000052f*(H-297)+.5769f*yaw)*(y-H+202);
  float support=1375.63f-.5304f*(H-297)+432.73f*yaw;
  float a=x-support+min(0.f,v)*.75f;
  RGB c=mix(RGB(213,212,193),RGB(226,225,211),ramp(-192,-66,v));
  c=c+4*(haze(x*.018f,v*.024f)-.5f);
  c=c+RGB(0,2.1f,2.9f);
  if(v<-241)c=c+RGB(11,13,17);
  if(v>-238&&v<-181){
   float t=ramp(1491,1596,x);
   c=mix(RGB(181,190,184),RGB(173,178,167),ramp(-238,-181,v));
   c=c-RGB(25,21,18)*t-8*soft(v+212,24);
   c=c-23*stripe(v+211,1.27f,2.3f);
   c=c-15*stripe(a+45,1.6,3);
  }
  if(v>-183&&v<-57){
   float dark=ramp(-73,-186,v);
   c=c-6*soft(a+45,7)*ramp(-74,-174,v);
   c=c-(7+9*ramp(1432,1583,x)+12*(1-iris))*dark;
   c=c-15*(1-iris)*ramp(1440,1606,x);
   c=c-4.4f*ramp(1515,1600,x);
  }
  float fin=x-1545-(1-travel)*182+.83f*(v+183);
  float glaze=ramp(-278,-229,v)*ramp(-116,-178,v);
  c=c-15*stripe(fin-3,2.4f,2.5f)*glaze-10*stripe(fin+11,10,3)*glaze;
  c=c-10*stripe(fin-32,.5f,1.7f)*glaze;
  c=c-3.4f*soft(fin+14,1.6f)*ramp(-18,-151,v);
  if(v>-64&&v<-47)c=c-RGB(17,15,16)-7*stripe(v+55,1.3,1.8)-8*(1-iris);
  if(v>-47)c=mix(RGB(226,236,226),RGB(217,225,216),ramp(1421,1610,x));
  if(v>0&&v<67){
   float m=x-support-13.6f+min(v,14.f)*.72f-.1f*max(v-14.f,0.f);
   c=RGB(172,179,170)-21*soft(m,31);
   c=c-32*stripe(m,1.1,1.9f);
   c=c-17*soft(m-11,28)*soft(v-21,27);
   c=c-12*soft(m,24)*soft(v-28,9);
   c=c-13*soft(m-47,36)*soft(v-29,22);
   c=c-16*soft(m+6,28)*soft(v-28,4);
   c=c+9*soft(m+18,19)*soft(v-49,17);
   c=c-4*soft(m+2,4)*soft(v-16,15);
   c=c-15*stripe(v-31,1.7f,3.2f);
   c=c-12*soft(v-19,20)*soft(m,27);
   c=mix(c,RGB(205,196,167),.42f*soft(m-38,48));
   if(x>support+78-v*.78f)c=c+RGB(2,5,6);
   c=c-10*soft(m-48,31)*soft(v-50,16);
   if(v<14)c=c+7*soft(m-37,37);
   c=c-9*soft(m-73,1.7f)*soft(v-11,16);
  }
  if(v>=67)c=RGB(201,204,189)+5*travel;
  c=c-23*stripe(x-support-.22f*v,.54f,1.6f);
  c=c-9*stripe(x-support-133-.27f*v,1.f,2.1f);
  c=c-99*stripe(seam,.90f,1.18f)*ramp(-212,-209,v)-8*soft(seam,3)*ramp(-216,-201,v);
  c=c+7*stripe(seam+3.1f,.69f,1.2f)*ramp(-216,-201,v);
  if(bevel<42){
   float vsh=ramp(-296,18,v);
   RGB core=mix(RGB(130,129,121),RGB(211,204,185),vsh);
   if(bevel>19)core=core+15;
   c=mix(core,c,ramp(37,43,bevel))-15*stripe(bevel-19,.75f,1.8f);
  }
  c=c-13*soft(bevel-26,14)-33*stripe(z+6,3.5f,1.9f)-82*stripe(z,1.45f,1.4f);
  return c;
 }
 RGB soffit(float x,float y,bool west)const {
  float t=y-(west?k.pane(x):k.rPane(x));
  float v=y-(west?k.fascia(x):k.rFascia(x));
  float distance=t/(t-v);
  float depth=west?x:1600-x;
  RGB c;
  if(west){
   float h=depth/(394.f+72.f*fall);
   float lamp=sq(h)*h*ramp(-162,30,v);
   float bounce=80*lamp;
   float red=118.8f+15.3f*(1-fall)+3.8f*iris+6.8f*h-5.8f*ramp(-56,3,v)+bounce;
   float g=9.f-7.2f*ramp(.25f,1.f,distance)-.015f*depth-4*lamp;
   float b=10-12*ramp(.18f,1.f,distance)-.03f*depth-10*lamp;
   c=RGB(red,red+g,red+b);
  } else {
   c=mix(RGB(152,151,144),RGB(189,184,172),ramp(0,242,t))+4*iris;
   c=c+7*ramp(30,212,depth);
  }
  float drop=west?4.19f-2.21f*travel:2.2f;
  c=mix(c,RGB(41,46,46)+11*travel,(.93f-.033f*travel)*stripe(t,drop,1.51f));
  c=c-12*soft(t,6);
  return c;
 }
 RGB limestone(float x,float y,bool west)const{
  float h=west?x:1600-x;
  float a=y-(west?k.fascia(x):k.rFascia(x));
  float b=y-(west?k.door(x):k.rDoor(x));
  float j=x-k.jamb(y);
  float tint=1-fall;
  RGB c;
  if(west){
   float q=h/(356+96*fall);
   float under=ramp(-3,190,a);
   float exposure=sq(q)*(1+.23f*(q-.5f));
   float bounce=(103+15*tint)*exposure+14*soft(q-1.03f,.18f);
   float rim=1-ramp(12,19,a-.01f*h);
   float base=80+21.6f*tint+52*powf(sat((a-13)/201),.69f);
   float red=base+bounce*(1-.24f*rim)-rim*(5+4.5f*tint);
   float g=1.2f-2*tint-5*ramp(.15f,.88f,q);
   float blue=-5-3.1f*under-14*ramp(.08f,.88f,q);
   red-=.72f*max(0.f,red-227);
   c=RGB(red,red+g,red+blue);
   c=c-4*soft(a-18,13);
   c=c-5*stripe(a-2,.82f,1.67f);
   if(b>0&&j<0){
    float bounceLeft=4.4f*soft(h-94,76)+4.2f*soft(b-139,130);
    c=mix(c,RGB(126,127,119)+16*tint+bounceLeft,.91f*ramp(-14,52,b));
   }
   if(b>-18&&j<0)c=c-4*soft(j+3,4)+6*soft(j+1,2);
   c=c-3.6f*soft(j-119,4)-2.5f*soft(j-195,5);
   c=c-3*soft(b+32,5)-2.4f*soft(b-66,7)-3*soft(b-175,8);
   c=c+2.8f*(haze(x*.026f,y*.031f)-.5f);
  } else {
   c=mix(RGB(149,145,132),RGB(184,178,164),ramp(2,103,a));
   c=c-33*stripe(a-5.5f,5.4f,2);
   c=c+23*ramp(68,214,h);
   c=c-49*soft(x-1595,5)*soft(a-6,4)*ramp(546,482,k.rFascia(1600));
   c=c-4*soft(h+(.19f*a)-98,4);
  }
  if(b>-17&&(j>0||!west))c=c-9*stripe(b+9,7.8,2)-17*soft(b,9);
  return c;
 }
 RGB garden(float x,float y)const {
  // Four staggered layers of foliage. The nearer sunlit sprays shift against
  // the broad, shadowed crown as the eye moves. Positions stay in garden space.
  float a=haze(.031f*x,.022f*y);
  float t=ramp(166,254,x);
  float sun=soft(x-218,42)*soft(y-720,66)+.30f*soft(x-244,76)*soft(y-743,83);
  float dapple=haze(.067f*x,.078f*y);
  float crown=soft(x-287,46)*soft(y-744,34);
  float cavity=soft(x-191,52)*soft(y-780,32);
  float shade=soft(x-179,64)*soft(y-781,53);
  float height=ramp(786,714,y);
  float red=88+50*t+15*height-23*shade+35*(a-.55f)+16*(dapple-.46f)+10*crown-11*cavity;
  RGB colour=RGB(red,red+16-5*sun,red-26-14*t-12*height);
  for(int layer=0;layer<4;++layer){
   float sz=6.6f-layer*1.55f;
   float tx=(x+31*layer+(1-travel)*(43+layer*15)+3.4f*dapple)/sz;
   float ty=(y+53*layer+9*layer*(1-travel)+2.3f*a)/sz;
   int i=int(floorf(tx)),j=int(floorf(ty));
   float r=noise(i+113,j),g=noise(i,j-7),b=noise(i-3,j+53);
   float u=tx-i-.5f+.24f*(r-.5f),v=ty-j-.5f+.22f*(g-.5f);
   float l=u+(b-.5f)*1.44f*v;
   float edge=1-smooth((sq(l*2.65f)+sq(v*2.f)-.50f)*1.55f);
   float back=.57f*(g-.51f)+.43f*(haze(tx*.29f,ty*.35f)-.5f);
   float light=(34+68*sun)*back;
   float fog=ramp(237,287,x);
   light*=1-.47f*fog;
   float sparkle=(19+76*sun)*ramp(.31f,.59f,b*.47f+back-.17f)*(1-.57f*fog);
   float shadow=layer==0?-8:0;
   colour=colour+(light+sparkle+shadow)*edge;
  }
  colour=colour+RGB(38,31,3)*sun;
  colour=colour+10*(haze(.17f*x,.18f*y)-.5f);
  // Darker fork in the deep crown. Small side shoots run out of focus.
  float twig=x-181-.22f*(y-763);
  float branch=twig+.54f*(y-775);
  float oblique=twig-.68f*(y-759);
  float bark=13*soft(twig,2.2f)+17*soft(branch,1.75f)*ramp(781,764,y)
             +10*soft(oblique,1.6f)*ramp(766,746,y);
  colour=colour-bark*soft(y-778,53);
  float far=ramp(209,275,x);
  colour=colour+RGB(8,7,19)*far+RGB(3,5,5);
  colour=colour+RGB(12,12,4)*soft(x-206,44)*ramp(801,720,y);
  colour=colour+(haze(x*.046f,y*.048f)-.56f)*23*far;
  colour=colour+RGB(10,8,13)*soft(y-764,43)*soft(x-347,23);
  colour=colour+RGB(15,16,19)*soft(x-158,80)*soft(y-765,58);
  return colour;
 }
 RGB lobby(float x,float y,bool west)const {
  float dh=y-(west?k.door(x):k.rDoor(x));
  float px=x-k.glasspost(y);
  if(!west){
   float z=1-travel,dh=k.eastRef(1600)-297;
   float shaft=1519.72f-.16536f*dh+z*(424.8f+176.93f*z);
   px=x-shaft-(.208f+.0008f*dh)*(y-k.rDoor(1600)-32);
  }
  V a=shops(x,y);
  RGB c;
  if(west) {
   float d=k.door.a-485.9f;
   float depth=1+.00065f*d;
   float rear=717.25f+d*(1.00436f+.001323f*d)+(x-290)*(.000083f*d);
   float X=a.x+.012f*d, Y=717+(y-rear)/depth;
   float t=Y-717, u=a.x+.159f*(a.y-585);
   float ridge=X+1.31f*(Y-665)-273;
   // Through the display glass are an off-white soffit, the remote door and
   // a second, brighter ceiling reflected across the rising stair.
   float red=191+.196f*(X-141)+4*ramp(618,657,Y)-4*soft(Y-624,12);
   c=RGB(red,red+2-.023f*(X-155),red-17-.023f*(X-156));
   c=c+4.5f*soft(Y-612,28)+3.2f*soft(X-226,105);
   c=c-5*soft(X+.35f*(Y-620)-227,57);
   if(Y>625&&Y<665&&ridge>0){
    c=RGB(180,174,143)+16*sat((X-267)/100.f);
    c=c-8*soft(Y-630,13)-5*soft(ridge,9);
   }
   if(Y>=665){
    c=c+8+2*soft(Y-666,3);
    c=mix(c,RGB(245,243,227)-4*soft(Y-668,11),ramp(-4,8,ridge));
   }
   if(Y>=701){
    c=mix(RGB(196,199,178),RGB(231,231,213),ramp(145,300,X));
    c=c-7*soft(Y-701,3);
    if(X>326&&Y<707)c=c-46*stripe(Y-704,2.1f,1.4f)-18*soft(Y-702,6);
    // The distant glowing escape indicator is seen through two panes.
    if(X>290&&X<307&&Y<714){
     c=mix(c,RGB(207,222,174),.68f*soft(Y-706,11));
     c=c+9*stripe(X-297,1.8f,2.7f)+9*stripe(X-301,1.f,2.f);
    }
   }
   if(t>0) {
    float cut=t<34?202-1.31f*t:122+.73f*min(50.f,t-33.f);
    if(X>=cut){
     c=garden(X,Y);
     float diag=X-123-.73f*(Y-750);
     if(Y>750&&diag<0)c=RGB(173,170,133);
     if(Y>800.5f&&X<252){
      float line=X+(Y-800);
      float p=ramp(158,251,X);
      c=RGB(173,170,133)+RGB(48,47,63)*p;
      c=c-23*soft(line-160,6)-21*soft(line-181,7);
      if(Y<807.5f){
       float g=(X-105+.18f*(Y-801))/9.4f;
       c=c-(74+19*soft(X-164,59))*stripe((g-roundf(g))*9.4f,.55f,1.0f);
      }
     }
     if(Y>811&&X>=250){
      c=mix(RGB(151,145,124),RGB(145,154,101),ramp(820,861,Y));
      c=c+11*soft(X-312,83);
     }
     if(Y>815&&X>146&&X<258)c=RGB(172,168,131)+RGB(34,36,48)*ramp(151,245,X);
     // Luminous rail, inset concrete surround and a reflected tread.
     float d0=Y-864-.001f*(X-240);
     if(X>201){
      c=mix(c,RGB(228,225,210),.91f*ramp(-8,4,d0));
      if(d0>8)c=mix(c,RGB(156,151,127),ramp(9,17,d0));
      c=c-18*soft(d0-11,2.3f);
     }
     float diag2=X+.94f*(Y-805)-301;
     c=c+24*stripe(diag2,10,4)*ramp(783,813,Y);
     c=c+13*soft(diag2+11,4)*ramp(783,813,Y);
     c=c-10*soft(diag2-14,8)*ramp(783,813,Y);
     c=c+24*soft(X-264,7)*ramp(789,846,Y);
     if(Y>864)c=c-19*soft(Y-891+.07f*(X-193),3.4f)*ramp(270,160,X);
    } else {
     c=RGB(181,185,154)+5*soft(X-160,39)-5*ramp(718,753,Y);
     if(Y>750)c=RGB(171,168,132);
     if(Y>800){
      float line=X+.97f*(Y-800);
      c=c-19*soft(line-161,5)-20*soft(line-184,6);
      float g=(X-105+.19f*(Y-801))/9.4f;
      c=c-72*stripe((g-roundf(g))*9.4f,.55f,1.08f)*stripe(Y-804,3.4f,1.3f);
     }
    }
   }
   // Leaf-shaped openings in the first-surface reflection of a farther tree.
   float reflectY=a.y-563-.337f*(a.x-135);
   if(a.y>548&&a.y<606&&a.x<261&&a.x>126&&reflectY>0){
    float l=haze(a.x*.31f,a.y*.32f)*.35f+haze(a.x*.116f,a.y*.127f)*.45f+
            haze((a.x+a.y)*.53f,(a.x-a.y)*.493f)*.20f;
    float rim=ramp(250,177,a.x)*ramp(607,600,a.y);
    float leaf=ramp(.39f,.61f,l)*rim;
    c=mix(c,RGB(239,247,250),(.11f*rim+.73f*leaf)*ramp(0,4,reflectY));
   }
   c=c-18*stripe(u-151,.54f,1.38f)-36*stripe(u-351,.58f,1.26f);
   c=c+9*soft(u-350,12);
   if(Y>718){
    float mullion=X+.105f*(Y-718);
    c=c-43*soft(mullion-299,3.8f)-23*soft(mullion-170,1.7f);
    c=c+RGB(19,13,24)*soft(mullion-301,3.8f)*soft(Y-722,13);
    c=c-9*soft(mullion-292,9)*soft(Y-789,39);
    c=c+18*soft(mullion-300.7f,1.36f)+12*soft(mullion-169,1.74f);
    c=c+9*soft(mullion-317,17)*soft(Y-787,65)-8*soft(mullion-283,24)*soft(Y-754,38);
    c=c-6*soft(mullion-261,6)*soft(Y-773,66);
    c=c+19*soft(mullion-332,2.4f)+13*soft(mullion-347,2.5f);
    c=c-11*soft(mullion-334,8)*soft(Y-758,43);
    float jambGlint=1-ramp(811,815,Y);
    c=c+32*soft(Y-812,2.2f)*ramp(251,300,X);
    c=c+13*soft(Y-812,1.6f)*ramp(309,330,X);
    c=c-13*soft(Y-815,2.f)*ramp(251,300,X);
    c=c+76*soft(mullion-334,1.9f)*soft(Y-804,29)*jambGlint;
    c=c+19*soft(mullion-329,2.9f)*soft(Y-799,16);
    c=c-18*soft(mullion-353,2.8f)*soft(Y-797,13);
    c=c+42*soft(mullion-348,2.2f)*soft(Y-804,29)*jambGlint;
    c=c+70*soft(Y-812,2.4f)*max(soft(mullion-334,5),soft(mullion-349,4));
    c=c-20*soft(mullion-338,2.6f)*soft(Y-791,49);
    c=c+14*soft(X+.098f*(Y-745)-333,6.8f);
   }
   c=mix(c,RGB(225,225,199),.035f+.044f*ramp(195,335,X));
   c=c-12*soft(x-k.jamb(y),4);
   if(dh<24){
    float sheen=ramp(144,349,X);
    RGB cap=RGB(148,144,125)+43*sheen+8*smooth((dh-5)/11);
    c=mix(c,cap,.88f*ramp(24,10,dh));
   }
  } else {
   float d=k.rDoor(1600)-566;
   float v=y-d;
   float lintel=v+.092f*d-5.3f*ramp(95,106,d);
   float light=ramp(0,56,dh);
   c=mix(RGB(155,148,124),RGB(173,167,145),light);
   c=c+13*soft(dh-20,12)-3*soft(v-605,7);
   c=c-4*soft(px+1,10)*soft(dh-14,25);
   c=c+4.4f*ramp(14,52,dh);
   if(lintel>650)c=mix(RGB(190,184,159),RGB(197,190,166),ramp(650,681,lintel));
   if(lintel>682)c=mix(RGB(167,160,134),RGB(182,176,150),ramp(683,695,lintel));
   c=c-7*soft(lintel-684,3.4f)+3*soft(lintel-693,2);
   // Faint foliage through the opposite lobby. A second reflected ceiling
   // washes it out, preserving the narrow yellow-green strip overhead.
   if(lintel>699){
    float leafy=haze(x*.087f,lintel*.086f)-.54f;
    c=mix(RGB(172,172,126),RGB(170,163,133),ramp(703,767,lintel));
    c=c+leafy*(6+11*soft(lintel-707,25))+3*soft(px+26,13);
   }
   if(v>805)c=RGB(169,163,133)-4*soft(px-6,21);
   if(v>860){
    c=c+RGB(46,45,68)*stripe(v-867,5.6f,3.7f);
    c=c+RGB(36,35,52)*stripe(v-877,3.7f,2.2f);
    c=c-18*soft(v-873,2.1f);
   }
   float clip=ramp(677,695,lintel)*ramp(808,803,v);
   float bar=max(soft(px+16,2.6f),soft(px+26,2.5f));
   float handle=clip*(17+45*soft(v-788,37)+25*soft(v-800,12));
   c=c+bar*handle+17*soft(px+23,7)*clip;
   c=c-7*soft(px+31,5.8f)*soft(v-779,78);
   c=c+36*soft(v-806,2.7f)*soft(px+18,7)+20*soft(v-805,1.6f);
   c=c+54*soft(v-800,18)*soft(px,2.3f);
   c=c-13*stripe(px+3,.52f,1.36f);
  }
  c=c-(west?78.f:49.f)*stripe(px,.712f,1.09)-5*soft(px,3.4f);
  float seal=west?80-9*iris:36.f;
  c=c-seal*stripe(dh,1.19f,1.21f)-8*soft(dh,4);
  if(dh<19)c=c-6*soft(dh-11,10);
  return c;
 }
 RGB architecture(float x,float y) const{
  bool west=x<800;
  float outer=west?x-k.wing(y):k.rwing(y)-x;
  if(outer>0){
   float inner=west?x-k.blue(y):k.right(y)-x;
   if(inner<0)return joist(x,y,west);
   RGB c=skylight(x,y);
   return c-(west?104.f-13*travel:80.f)*stripe(inner,.98,1.04)-7*soft(inner,6);
  }
  float glass=y-(west?k.pane(x):k.rPane(x));
  if(glass<=1.6f)return west?westGlass(x,y):eastGlass(x,y);
  if(y<(west?k.fascia(x):k.rFascia(x)))return soffit(x,y,west);
  if(y<(west?k.door(x):k.rDoor(x))-1.29f || (west&&x<k.jamb(y)))return limestone(x,y,west);
  return lobby(x,y,west);
 }
 RGB colour(float x,float y,float glyph,float pixel)const{
  float wd=min(y-(k.wc+x*(k.wb+x*k.wa)),min(x-k.west(y),k.east(y)-x));
  float a=sat(.5f+wd/(.6f+.68f*pixel));
  if(a<=0)return architecture(x,y);
  RGB c=wall;
  if(glyph>.0001f){V uv=print(x,y);c=mix(wall,ink(uv.x,uv.y,(k.r-206)/15),sat(glyph));}
  if(a<1)c=mix(architecture(x,y),c,a);
  return c;
 }
};
static inline Frame shutter(int i,float t){
 // The cut holds a single exposure over the two frames here.
 if(i==57 || i==58)return track[i];
 Frame a=track[i],b=track[std::clamp(i+(t<0?-1:1),0,88)];
 static_assert(sizeof(Frame)==70*sizeof(float));
 using Vec=std::array<float,sizeof(Frame)/sizeof(float)>;
 Vec u,v;memcpy(u.data(),&a,sizeof(a));memcpy(v.data(),&b,sizeof(b));
 for(size_t k=0;k<u.size();k++)u[k]+=std::abs(t)*(v[k]-u[k]);
 memcpy(&a,u.data(),sizeof(a));return a;
}
// The measurement gate is 1600 pixels wide. Focus is held on the printed
// wall. Transmission through the glazing contributes a wider point-spread
// function than the enamel directly above the camera.
struct GlassFocus {
 struct Kernel {
  int radius;
  std::array<float,13> w{};
  explicit Kernel(float sigma) {
   radius=std::clamp(int(ceilf(sigma*2.25f)),1,12);
   float sum=0;
   for(int i=0;i<=radius;i++){
    w[i]=expf(-.5f*sq(i/sigma));
    sum+=w[i]*(i?2:1);
   }
   for(auto &v:w)v/=sum;
  }
 };
 int width,height,ring;
 float dx,dy;
 const Frame &k;
 std::array<Kernel,4> blur;
 std::vector<RGB> horizontal,camera;
 std::vector<uint8_t> codes,output;
 GlassFocus(int w,int h,const Frame& frame):width(w),height(h),
  dx(1600.f/w),dy(900.f/h),k(frame),
  blur{Kernel(.26f/dx),Kernel(.58f/dx),Kernel(.86f/dx),Kernel(.90f/dx)},
  camera(w),output(size_t(w)*3){
  ring=2*blur.back().radius+1;
  horizontal.resize(size_t(ring)*width);
  codes.resize(size_t(ring)*width);
 }
 int zone(float x,float y)const{
  float wall=y-k.wc-x*(k.wb+x*k.wa);
  if(wall>-.7f && k.west(y)-.7f<x && x<k.east(y)+.7f)return 0;
  if(x<k.wing(y)+3){
   if(y<k.pane(x)+8){
    if(std::abs(x-k.post(y))<3.9f && y<k.pane(x)-6)return 1;
    return 2;
   }
   if(std::abs(y-k.door(x))<4 && x>k.jamb(y))return 1;
   if(std::abs(x-k.glasspost(y))<3.9f && y>k.door(x)+2)return 1;
   if(y>k.door(x)+5&&x>k.jamb(y)-1)return 3;
   return 2;
  }
  if(x>k.rwing(y)-3){
   if(y>k.rDoor(x)+4)return 3;
   return 2;
  }
  return 1;
 }
 void expose(int j) {
  size_t base=size_t(j%ring)*width;
  float y=(j+.5f)*dy;
  for(int x=0;x<width;x++){
   int z=zone((x+.5f)*dx,y);codes[base+x]=z;
   const auto &q=blur[z];
   RGB c=camera[x]*q.w[0];
   for(int l=1;l<=q.radius;l++)
    c+=(camera[max(0,x-l)]+camera[min(width-1,x+l)])*q.w[l];
   horizontal[base+x]=c;
  }
  if(j>=blur.back().radius)emit(j-blur.back().radius);
 }
 void emit(int j){
  size_t base=size_t(j%ring)*width;
  std::array<size_t,13> row0,row1;
  for(int l=1;l<=blur.back().radius;l++){
   row0[l]=size_t(max(0,j-l)%ring)*width;
   row1[l]=size_t(min(height-1,j+l)%ring)*width;
  }
  for(int x=0;x<width;x++){
   const auto &q=blur[codes[base+x]];
   RGB c=horizontal[base+x]*q.w[0];
   for(int l=1;l<=q.radius;l++)
    c+=(horizontal[row0[l]+x]+horizontal[row1[l]+x])*q.w[l];
   output[x*3]=std::clamp(c.r+.5f,0.f,255.f);
   output[x*3+1]=std::clamp(c.g+.5f,0.f,255.f);
   output[x*3+2]=std::clamp(c.b+.5f,0.f,255.f);
  }
  if(fwrite(output.data(),1,output.size(),stdout)!=output.size())std::exit(3);
 }
 void finish(){
  for(int j=max(0,height-blur.back().radius);j<height;j++)emit(j);
 }
};
static void render(int w,int h,int n){
 int i=n-465;float dx=1600.f/w,dy=900.f/h;
 const Frame& a=track[i];float speed=fabsf(a.rail(960)-track[max(0,i-1)].rail(960));
 float d=speed>5?.049f:.046f;
 Atrium t0(shutter(i,-d)),t1(shutter(i,d));
 Word w0(t0.k,w,h),w1(t1.k,w,h);
 GlassFocus lens(w,h,a);
 for(int j=0;j<h;j++){
  for(int u=0;u<w;u++){
   float x=(u+.5f)*dx,y=(j+.5f)*dy;
   RGB c=(t0.colour(x-.2f*dx,y-.23f*dy,w0.at(u,j),dx)+t1.colour(x+.2f*dx,y+.23f*dy,w1.at(u,j),dx))*.5f;
   lens.camera[u]=c;
  }
  lens.expose(j);
 }
 lens.finish();
}
int main(int argc,char **argv){
 if(argc!=5)return 2;
 int w=atoi(argv[1]),h=atoi(argv[2]),first=atoi(argv[3]),count=atoi(argv[4]);
 if(w<=0||h<=0||count<0||first<465||first>554||count>554-first)return 2;
 for(int n=first;n<first+count;n++)render(w,h,n);
 return 0;
}

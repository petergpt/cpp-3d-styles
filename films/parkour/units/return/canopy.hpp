#pragma once
#include "foyer.hpp"
struct Atrium:Foyer {
 using Foyer::Foyer;
 // The high glazed roof is a second horizontal plane, indexed by the two
 // vanishing directions of the final camera. Each strip has a sun face, a
 // bevel and a faint reflection in the two adjacent sheets of fritted glass.
 C roof(float x,float y)const{
  // Separate vanishing lines for the side bays and the lower central beam.
  float parallax=curve(t,{{443,121},{449,98},{452,74},{455,42},{459,16},{462,5},{464,0}});
  float shift=curve(t,{{443,163},{449,129},{452,103},{455,67},{459,29},{462,10},{464,0}});
  float rise=curve(t,{{443,129},{449,88},{452,61},{455,31},{459,12},{462,5},{464,0}});
  const float xl=101+.452f*y+24*bell(y,312,155)+shift*.8f;
  const float xr=1050-.684f*y+parallax*(.52f+.00074f*y),bar=818-.437f*y+shift;
  float v=(900*(78-x)+y*(3600-78))/(3600-x-.407f*(900-y));
  v+=(x-423)*(.049f-.000048f*v)+rise*(1-v/918.f);
  float width=max(32.f,xr-xl),u=(x-xl)/width;
  float shade=gate(0,750,v);
  C blue=mix(C{122,157,180},C{160,184,198},shade);
  blue+=C{18,20,21}*bell(u,.73f,.21f)+7*noise(x*.012f,y*.018f);
  // Reflections from a second set of ribs offset within the insulating glass.
  float barwidth=width*.062f;
  float sun=gate(607,114,v);
  blue+=C{5,8,9}*noise(x*.003f,y*.023f)-C{16,10,9}*bell(u,.024f,.056f)
        +C{8,11,19}*bell(u,.504f,.055f)*sun;
  for(float k:{.19f,.32f,.457f,.593f,.8f,.93f}){
   float fx=bell(u,k,.0105f);
   blue=blue-C{8,11,11}*fx*sun+C(9)*bell(u,k+.033f,.018f)*sun;
  }
  C glass=blue;
  auto skylight=[&](float a,float b,float intensity){
   if(v>a-12&&v<b+12){
    float dx=gate(a-2.7f,a+.6f,v)*gate(b+2.6f,b-.5f,v);
    glass=mix(glass,C{211,216,213}+(2-3*u)+6*sun,intensity*dx);
    glass=glass-17*bell(v,b+4.6f,3.1f)-12*bell(v,a-3,2.4f)
       -12*bell(x,bar-barwidth*.91f,13)+10*bell(v,a-10,3.6f)*sun;
   }
  };
  for(float y0:{-182.f,-69.f,47.f,134.f,204.f})
   skylight(y0,y0+17.f,.96f);
  for(float y0:{-23.f,89.f,173.f,255.f}){
   if(v>y0&&v<y0+32)glass+=C{20,16,11}*bell(u,.552f,.062f)+C{14,13,7}*bell(u,.81f,.081f);
  }
  glass=glass-17*bell(v,170,11)*bell(u,.33f,.22f)-9*bell(v,250,6);
  if(v>223&&v<357){
   glass=mix(glass,C{139,159,175},.38f);
   if(v>284)glass=C{216,218,217};
   float slats=abs(frac((u+.017f)*9.81f-.0042f*(v-300.f))-.5f);
   glass=glass-38*gate(.047f,.012f,slats)-34*bell(u,.068f,.026f)-24*bell(v,229,4);
   if(v>351)glass=glass-16;
  }
  if(v>357&&v<400){
   glass=C{99,148,181}+C{33,31,23}*bell(u,.58f,.12f)+C{12,16,20}*bell(v,370,22);
  }
  glass=glass-49*bell(v,400,5.f);
  for(float a:{438.f,479.f,514.f,545.f,573.f,598.f})skylight(a,a+12.f,.94f);
  skylight(604,651,.95f);
  if(v>651)glass=C{150,159,151}+11*gate(651,770,v)-19*bell(v,658,8);
  skylight(684,732,.94f);skylight(752,816,.94f);
  C leftbar=C{149,168,170}+4*noise(x*.009f,y*.011f)-19*bell(v,300,33);
  if(x<xl+6)glass=mix(leftbar,glass,gate(xl-8,xl+6,x));
  float fwhm=max(5.f,barwidth*(.75f+.075f*shade));
  glass=mix(glass,C{164,174,170}+13*shade-14*bell(x,bar-fwhm,6)+4*bell(x,bar+fwhm,6),gate(fwhm+4,fwhm-3,abs(x-bar)));
  glass=glass-14*bell(x,xr-2,6);
  if(x<xl){
   float d=xl-x,yy=y;
   C wall=C{154,171,171}+8*noise(x*.023f,y*.012f)-9*bell(d,49,28);
   float light=gate(413,378,yy)*gate(112,220,yy)*gate(164,86,d);
   wall=mix(wall,C{107,150,164},light*.71f);
   if(d<93&&y>351)wall+=21*bell(frac(v*.033f),.31f,.20f);
   if(y>182&&y<580)wall=wall-11*bell(d,111,9)-8*bell(d,19,4);
   // Two floors of the opposite gallery, with a glazed balustrade, deep
   // window reveals, vertical mullions and a dark underside below the fascia.
   float ofs=18*gate(444,463,t);
   float e0=251+1.09f*x+ofs,e1=380+.844f*x+ofs;
   float e2=593+.393f*x+ofs,e3=650+.294f*x+ofs;
   if(y>e0){
    wall=mix(wall,C{110,133,135}+7*bell(y,e1,12)+9*bell(y,e0,6),gate(e0,e0+7,y));
    wall=wall-5*bell(y,e0+7,2);
   }
   if(y>e1){
    float yy=(y-e1)/max(20.f,e2-e1);
    float uu=x-.115f*(y-472.f);
    uu=(uu+.00087f*uu*uu)/117.f;
    float ph=frac(uu+.03f);
    C recess=mix(C{52,70,69},C{130,144,134},gate(-.03f,.54f,yy));
    recess+=C{24,28,20}*gate(.20f,.27f,ph)*gate(1,.61f,ph)-27*bell(ph,.28f,.07f);
    recess+=C{8,11,10}*bell(yy,.7f,.16f);
    recess=mix(recess,C{143,161,155}+10*bell(yy,.49f,.24f),.19f);
    wall=recess-25*bell(y,e1,5);
    float lip=536+.493f*x;
    if(y>lip)wall=mix(wall,C{144,166,166},.23f)-10*bell(y,lip,2);
   }
   if(y>e2)wall=C{108,132,136}-10*bell(y,e2,4)+7*gate(3,270,x);
   if(y>e3)wall=C{79,101,99}-23*bell(y,e3,5)+13*noise(x*.032f,y*.02f);
   if(y>711&&x>229&&x<xl+32){
    float flash=gate(724+.063f*x,761+.063f*x,y)*gate(848,798,y)*gate(248,340,x);
    wall=mix(wall,C{179,199,215}+5*noise(.1f*x,.1f*y),flash);
   }
   glass=mix(wall,glass,gate(-7,2,x-xl));
  }
  if(x>xr){
   C warm=mix(C{161,158,157},C{146,161,158},gate(200,636,y));
   warm=warm-21*bell(x,xr,11)+4*noise(x*.003f,y*.007f);
   float q=x+.964f*y-1401-shift*.15f;
   warm=warm-31*bell(q,0,25);
   glass=mix(glass,warm,gate(-3,7,x-xr));
  }
  return glass;
 }
 void voids(){
  // The route outside the door has view corridors at both sides of the pillar.
  float zfront=G[33],xcol=G[32],camZ=cam.o.z;
  if(t<407)return;
  const Camera ref(464,1600);
  const auto&green=trees();
  float phase=curve(t,{{440,-332},{444,-266},{448,-185},{452,-142},{455,-93},{459,-47},{464,-15}});
  float trY=curve(t,{{440,515},{445,539},{449,568},{452,600},{455,642},{459,701},{464,757}});
  float corner=curve(t,{{442,514},{448,458},{452,525},{455,577},{459,652},{464,722}});
  float sill=curve(t,{{444,719},{448,777},{452,831},{455,872},{459,962},{464,1110}});
  float slip=curve(t,{{444,33},{448,64},{452,104},{456,138},{461,155},{464,155}});
  float farEdge=curve(t,{{440,-320},{445,-113},{448,9},{452,124},{455,234},{459,367},{464,523}});
  float board=curve(t,{{440,-250},{445,-28},{448,127},{452,421},{455,621},{459,849},{464,1150}});
  for(int i=0;i<h;i++)for(int j=0;j<w;j++){
   Pix& q=pix[i*w+j];V d=cam.ray(j,i);
   float x=(j+.5f)/s,y=(i+.5f)/s;
   // The far end of the corridor is open to the garden. Its continuous
   // curtain wall, suspended light and steel curb turn away from the camera.
   if(d.x>.01f){
    float a=(9.48f-cam.o.x)/d.x;
    float z=camZ+a*d.z,wd=G[29]-z,Y=cam.o.y+a*d.y;
    if(wd>-.009f&&wd<6.5f&&Y>-.016f&&Y<3.56f&&q.z*a<1.007f){
     float u=wd*.42f,top=1.16f+.59f*u,bottom=.45f+.11f*u;
     C far=C{183,192,188}-7*bell(Y,1.22f,.66f)+4*u;
     float fd=top-Y;
     if(fd>0&&Y>bottom){
      float k=fd/(top-bottom);
      C leaf=green(.236f+.214f*u,.082f+k*.73f+.034f*noise(76*u,15*k));
      if(leaf.z>leaf.x+49)far=C{173,187,199}-8*bell(k,.35f,.073f);
      else far=mix(C{169,180,166},leaf,.245f);
      far+=C{7,9,12}-C(17)*bell(k,.821f,.064f);
     }
     if(Y<bottom){
      float edge=bell(frac(wd*1.72f+.15f),.48f,.05f);
      far=C{175,186,182}+3*u-13*bell(Y,.08f,.045f)*edge;
     }
     far=far-42*bell(fd,.005f,.018f)-20*bell(fd,.04f,.008f)+7*bell(fd,-.02f,.009f);
     float light=2.03f+.025f*u;
     if(wd>.74f&&wd<2.38f){
      far=far-21*bell(Y,light,.024f)-9*bell(Y,light+.052f,.018f);
      if(Y<light&&Y>top)far=far-11*bell(wd,1.48f,.015f)-10*bell(wd,1.62f,.01f);
     }
     if(wd>0&&wd<2.6f)far=far-38*bell(Y,light,.04f)*(bell(wd,.78f,.036f)+bell(wd,2.33f,.047f));
     if(Y>2.18f)far=mix(far,C{172,180,174},gate(2.18f,3.21f,Y));
     far=far-5*bell(wd,0,.2f);
     q={far,1/a,0};
    }
   }
   if(d.z<.01f){
    if(q.z==0)q.c=C{166,174,169};
    continue;
   }
   float nearz=(zfront-camZ)/d.z;
   float atX=cam.o.x+d.x*nearz,atY=cam.o.y+d.y*nearz;
   if(t<420||atX>xcol+.18f||atY>3.341f)continue;
   if(q.z>0&&q.z>1.f/nearz+.015f)continue;
   float dz=(xcol-cam.o.x)/d.x,wallZ=camZ+dz*d.z,wallY=cam.o.y+dz*d.y;
   bool visible=dz<0||wallZ>14.68f||wallY>3.33f;
   // Below the roof there are two open balconies and the grove in the central void.
   if(visible){
    if(d.y>.014f){
     V wp=cam.o+d*((7.04f-cam.o.y)/d.y);
     V p=ref.pixel(wp);p.x-=phase;
     C c=roof(p.x,p.y);
     if(p.y>793.f&&p.x<633.f)c=mix(c,C{132,154,160},gate(794,844,p.y));
     q={c,d.y/(7.04f-cam.o.y),0};
    }else{
     q={C{142,159,157},.06f,0};
    }
   }
   // Tall crown at the balcony. Four overlapping layers give fine leaves
   // a different depth and motion from the broad reflection on the glass.
   if(x<farEdge+171){
    float tx=(x-farEdge)/520.f;
    float yy=y-trY;
    float line=26+16*tx+31*bell(tx,-.30f,.145f)-33*bell(tx,-.54f,.20f);
    float tipX=farEdge-106-.429f*(yy+27);
    float twig=gate(36,1,abs(x-tipX))*gate(-54,-18,yy)*gate(96,49,yy);
    float fy=(yy-line+83*twig)/358.f;
    if(fy>-.47f){
     float vx=.515f+tx*.539f;
     float small=noise(112*tx,fy*38);
     C c=green(vx+.012f*noise(43*tx,fy*14),.196f+fy+.129f*noise(34*tx,15*fy)+.083f*small);
     float aa=0;
     if(c.z<c.x+45){
      C n=green(vx*2.117f+.2f,fy+.31f+.15f*noise(71*tx,38*fy));
      if(n.z<n.x+45)c=mix(c,n,.35f);
      aa=gate(-.145f,-.029f,fy);
      c=c*.641f+C{13,11,12}+C{11,6,8}*(.57f+tx)+18*(small-.5f);
     }
     float body=gate(.059f,-.042f,tx);
     float hole=bell(tx,-.058f,.058f)*bell(yy,102,63);
     if(hole>.15f&&c.z<c.x+45)aa*=1-.92f*hole;
     aa*=body;
     if(visible||wallZ>6.5f){
       if(yy>8&&tx>-.38f){
        float sky=gate(-.36f,-.18f,tx)*gate(.06f,-.042f,tx)*gate(17,48,yy)*gate(182,113,yy);
        q.c=mix(q.c,C{184,198,207}+9*bell(yy,90,11),sky*.86f);
       }
       q.c=mix(q.c,c,aa);
     }
    }
   }
   float v=y-(corner+x*.027f);
   if(t>443&&x<board+42&&v>-11){
    float edge=board-x,lower=sill-.067f*x;
    float strength=gate(443,450,t)*gate(-22,46,edge)*gate(-7,12,v);
    float dx=x-farEdge;
    float shade=gate(-67,49,dx)*gate(lower+2,lower-20,y);
    float m=gate(23,104,v);
    float u=.45f+dx*.00076f+.00007f*v;
    C leaves=green(u+.002f*noise(95*u,v*.035f),.03f+.0028f*v+.09f*noise(40*u,.025f*v));
    if(leaves.z>leaves.x+44)leaves=C{124,156,162};
    float branch=gate(63,105,v)*gate(-34,77,dx);
    C refl=mix(C{105,122,118}+8*noise(u*76,v*.027f),leaves+C{8,19,23},.72f*branch);
    float window=dx+.211f*v-3;
    float cuts=gate(.17f,.04f,abs(frac((window-52)*.0154f)-.56f));
    float day=gate(41,77,window)*gate(81+slip,61+slip,window)
      *gate(115+.075f*window,126+.075f*window,v)*gate(272,211,v);
    refl=mix(refl,C{166,198,188}-42*cuts-21*bell(v,182+.081f*dx,2.1f),day*.78f);
    float a=shade*(.17f+.30f*m+.17f*day)+.065f;
    q.c=mix(q.c,refl,strength*a);
    float rim=gate(-6,17,edge)*gate(lower+35,lower-19,y);
    q.c=q.c-rim*(16*bell(v,0,2.4f)+5*bell(v,4.6f,3.9f))
             -strength*shade*(19*bell(edge,5,9)+17*bell(dx,12,14));
    q.c+=C{9,12,15}*bell(edge,2,3)*gate(13,31,v);
    float skirting=gate(lower-2,lower+7,y)*strength;
    q.c=mix(q.c,C{104,117,126}+12*bell(edge,87,124),skirting*.78f*gate(-81,0,dx));
   }
  }
 }
};

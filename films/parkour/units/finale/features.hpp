#pragma once
#include "face.hpp"
namespace modelling {
#include "enamel.hpp"
inline void Face::eyes(Mesh&m,F side)const{
 // The eyelids roll over the cornea. The ends of both lids converge on the
 // canthi. A narrow wet edge catches the small high rectangular source.
 F centre=side*29.64f, pupil=centre+E.look-side*.46f-.56f*E.alert;
 F vocal=voice.weight;
 pupil+=.29f*voice.focus-.37f*side*voice.vergence;
 pupil+=vocal*(side<0?.62f+1.16f*E.alert:.37f-.31f*E.smile+.54f*E.alert);
 // Lens contact is maintained during the chin lift. Rotation of the
 // globe precedes the lid that follows it.
 F follow=smooth(63,73,voice.f)*smooth(89,85,voice.f);
 // On the chin lift the iris is partially hidden by the lower lid.
 // Re-centre the globe under the curved eyelid, independent of the
 // white specular reflection from the windows.
 F lookDown=vocal*(.07f+.26f*E.alert-.23f*voice.reach+.06f*E.clench-.62f*follow);
 pupil-=follow*(side>0?.12f:.51f);
 pupil-=vocal*(side<0?.32f+.79f*voice.cheek:.29f+.41f*voice.cheek);
 pupil+=vocal*(side>0?.38f*E.alert-.58f*voice.cheek:.42f*voice.cheek-.71f*voice.phrase);
 F r=13.62f-vocal*1.05f,ap=E.eye*(side<0?1.011f:1.085f)+E.clench*.81f;
 F tall=side>0?.45f*E.clench:-.14f;
 ap+=vocal*(tall+.52f*E.clench-.16f*E.alert+.08f*voice.reach+.54f*follow)*(1-E.blink);
 auto shape=[&](F x){F d=(x-centre)/r;return pow2(1-d*d,.78f)*(1-.11f*side*d);};
 auto mid=[&](F x){
  F d=(x-centre)*side;
  return eyeCentre(x)+.09f*sq((x-centre)/8)
         +vocal*(.031f*sq(d/7)+.024f*d+.11f*(side>0)-.11f*E.alert+.64f+.13f*(side>0))
         +vocal*((2.81f+1.28f*E.alert-1.21f*E.smile-.86f*E.clench)*smooth(-.4f,-12.5f,d)
               -1.08f*smooth(2,12,d)+.21f*E.smile);
 };
 auto upper=[&](F x){return mid(x)-ap*shape(x)*.587f;};
 auto lower=[&](F x){return mid(x)+ap*shape(x)*.446f;};
 auto limbus=[&](F x,F y){return 1.29f+1.41f*spot(x-centre,y-mid(x),10.9f,9.6f);};
 m.grid(105,31,Eye,[&](F u,F v){
  F x=centre+(u*2-1)*r,y=mix(upper(x),lower(x),v);
  F ix=x-pupil,iy=y-mid(pupil)-E.up-voice.raise-
                      (side>0?.23f:-.18f)*vocal-lookDown;
  ix*=1.f-.21f*vocal;
  iy*=1.f-.078f*vocal;
  F d=sqrtf(ix*ix+iy*iy),a=atan2f(iy,ix);
  F rim=smooth(.12f,.4f,v)*smooth(1.f,.69f,v);
  V sclera=V{148,134,119}*((.50f+.091f*E.alert)+.19f*rim+.076f*shape(x));
  // The superior lid eclipses part of the cornea. The reflected
  // windows survive inside this shadow, with a warm inner canthus.
  sclera=sclera*(.93f+.07f*smooth(.23f,.78f,v))+V{7,1,-1}*smooth(.63f,.99f,abs(x-centre)/r);
  if(voice.on){
   F d=(x-centre)*side;
   F tear=bell(d+8.91f,6.67f);
   F glimmer=bell(d-side*5,4.89f);
   F wash=.87f-.15f*tear-.103f+.041f*glimmer+.12f*E.alert;
   if(side>0)wash+=.016f*bell(d-6,5.5f);
   wash+=.14f*E.alert*bell(d+8,3.41f);
   if(side<0)wash+=.29f*E.alert*bell(d-7.7f,5.1f);
   sclera=sclera*(1+(wash-1)*vocal)+V{11.1f,2.3f,1.4f}*(vocal*tear)+V{9,1,2}*vocal;
  }
  F fibres=.8f*texture(a*27,d*.36f)+.2f*cosf(59*a+2.4f*d);
  V iris=V{86,72,59}+gray(fibres*11+8*sinf(a)-8*smooth(3,4.81f,d));
  iris=lerp3(iris,{39,31,28},smooth(4.92f,5.52f,d));
  iris=lerp3(iris,{36,30,33},smooth(3.4f,2.35f,d));
  V c=lerp3(sclera,iris,smooth(5.56f,4.93f,d));
  c=c*(.71f+.29f*smooth(.04f,.52f,v));
  V socket=c;
  c+=V{215,208,205}*spot(ix-2.12f,iy+.92f,1.23f,.72f);
  c+=V{66,67,68}*spot(ix-1.13f,iy+1.12f,.45f,1.08f);
  c+=V{54,61,67}*spot(ix+3.62f,iy-1.09f,.91f,.68f);
  c+=V{130,138,150}*spot(ix+.21f,iy+1.58f,.43f,.61f);
  c+=V{43,42,39}*spot(ix-3.86f,iy-1.75f,.63f,.48f);
  if(voice.on){
    // The cornea reflects the window. The frame of the window is
    // fixed to the room, so the catchlight moves across the iris.
    F key=side>0?.77f+.11f*follow:1.18f-.66f*E.alert;
    F screen=ix-(side>0?1.74f:2.09f)+.02f*E.look-.27f*voice.reach;
    F height=iy+.82f+.47f*E.up-.21f*follow;
    V irisLight=socket+V{17,8,7}*bell(d,5);
    F dist=(x-centre)*side;
    irisLight=lerp3(irisLight,V{89,45,39},.76f*smooth(-7,-12.2f,dist));
    irisLight=lerp3(irisLight,V{114,69,60},.37f*smooth(7,13,dist));
    irisLight+=V{12,5,5};
    irisLight+=V{4,1,2}*spot(dist-7,iy,6,12);
    irisLight+=V{5,4,2}*spot(ix+.1f,iy-1.3f,4.6f,4.4f);
    irisLight=lerp3(irisLight,V{27,20,19},.58f*bell(d,2.62f));
    irisLight+=V{183,186,183}*(key*spot(screen,height,1.38f,.81f));
    irisLight+=V{61,63,64}*(key*spot(screen-2.27f,height+.11f,.68f,1.44f));
    irisLight+=V{78,79,80}*(key*spot(screen+1.87f,height+.45f,.73f,.67f));
    irisLight+=V{27,26,25}*spot(ix+3.1f,iy-1.81f,1.76f,.48f);
    irisLight+=V{15,13,11}*bell(v-.79f,.165f)*shape(x);
    irisLight+=V{19,18,20}*(spot(ix-1.5f,iy+.7f,5.33f,1)*smooth(.68f,0,E.alert));
    c=mix(c,irisLight,vocal);
  }
  F z=depth(x,y)+limbus(x,y);
  return Node{{x,y,z},{},c,0.f};
 });
 for(int sign:{-1,1}){
  m.grid(99,23,Skin,[&](F u,F v){
   F x=centre+(u*2-1)*(r+v*3.2f);
   F first=sign<0?upper(x):lower(x);
   F y=first+sign*(v*(sign<0?6.7f:4.1f)*(.64f+.36f*shape(x))-.23f);
   F z=depth(x,y)+(1-sq(v))*limbus(x,y)+.5f*sinf(2*pi*v)-.6f*v;
   V base=eyeSkin(x,y);
   F dark=sign<0?.76f+vocal*.057f:.15f+vocal*.097f;
   F tone=1-dark*bell(v,.19f)+.089f*bell(v-.32f,.17f)-.141f*bell(v-.69f,.127f);
   V c=base*tone;
   c+=V{7,4,5}*bell(v-.44f,.41f);
   if(sign==1)c+=V{13,12,10}*bell(v-.142f,.09f)*shape(x);
   if(voice.on){
     F eyelid=shape(x);
     F fold=.67f+.097f*side*(x-centre)/r+.043f*E.alert;
     F skin=sign<0?(1.f+.014f*bell(v-.25f,.23f)-.23f*bell(v-fold,.132f)):
                    (1.f-.108f*bell(v-.82f,.2f));
     c=c*(1+vocal*(skin-1));
     c+=V{4.2f,3.3f,3.f}*(vocal*eyelid*bell(v-.39f,.215f));
     c+=V{4.4f,2.4f,1.1f}*(vocal*bell(v-.52f,.4f));
     if(sign>0)c+=V{12,8,6}*(vocal*bell(v-.217f,.081f)*bell(abs(x)-34,8));
     z+=vocal*eyelid*(.48f*bell(v-.37f,.22f)-.68f*bell(v-fold,.12f));
   }
   return Node{{x,y,z},{},c,4.f};
  },sign<0);
 }
 // Small real hair filaments on the brow break the smooth diffuse ridge.
 for(int i=0;i<147;i++){
  const F X=side*(10.f+vocal*(side<0?4.86f:.51f)+(40.f+vocal*3.16f)*(i+pr(i,16)*.75f)/147);
  const F Y=brow(X)+pr(i,14)*(3.97f-.61f*vocal);
  F fade=smooth(9,18,abs(X))*smooth(53,31,abs(X));
  F len=3.2f+1.6f*pr(i,7)+fade*4;
  m.grid(1,5,Hair,[&](F u,F v){
   F x=X+side*(v*len+pr(i,43)*.26f);
   F y=Y+v*(.18f*(abs(X)-27)-.26f)+pr(i,20)*v-.93f*sinf(v*pi)+(u-.5f)*.347f*(1-v*.72f);
   F z=depth(x,y)+.72f+.48f*sinf(v*pi);
   V c=lerp3({112,94,92},{51,40,40},fade)+gray(pr(i,8)*36+.5f*max(0.f,pr(i,6))*51);
   c=c*(1.f-vocal*(.08f+.045f*(side>0)))+gray(vocal*9.f*pr(i,18));
   return Node{{x,y,z},{},c,3,1};
  });
 }
}
inline void Face::mouth(Mesh&m)const{
 // The cavity is a continuous arch behind the moving vermilion borders.
 const F w=E.wide;
 auto back=[&](F x){return depth(x,lip(x))-.92f+4.3f*E.round*bell(x,18);};
 if(E.q<.11f)return;
 m.grid(124,44,Skin,[&](F u,F v){
  F x=w*(2*u-1),y=top(x)+gap(x)*v;
  F z=back(x)-1.7f*bell(x,21)*sinf(v*pi);
  V c=lerp3({46,25,28},{128,70,67},smooth(.36f,.97f,v)*bell(x,19)*smooth(4,14,E.q));
  c+=V{36,22,20}*spot(x+2.9f,v-.71f,16,.22f)*smooth(9,18,E.q);
  c+=V{48,29,23}*spot(abs(x)-13.9f,v-.62f,4,.22f)*smooth(12,20,E.q);
  c+=V{16,9,9}*spot(x,v-.6f,15,.21f)*texture(x*.91f,v*8);
  c+=V{22,15,13}*spot(x+2,v-.85f,13,.1f);
  F gum=spot(x+1.4f,v-.28f,23,.19f);
  c+=V{16,8,7}*gum;
  c+=V{44,29,27}*spot(x+17,v-.58f,4.6f,.133f)*E.smile;
  c+=V{25,22,20}*spot(x+3.1f,v-.74f,14,.06f)*E.smile;
  c+=V{42,25,18}*spot(x-18.1f,v-.83f,4,.07f);
  c+=V{15,20,20}*spot(x-3.1f,v-.835f,16,.09f)*smooth(8,17,E.q);
  // The tongue sinks in the open vowel. Only a narrow curved edge of
  // the lower incisors receives reflected light in this part of the word.
  F open=smooth(8,15,E.q)*smooth(1.2f,.12f,E.smile);
  F teethLine=.79f+.0011f*x*x-.014f*sinf(x*1.3f);
  c+=V{27,27,22}*open*spot(x,v-teethLine,10.21f,.07f);
  c+=V{13,14,13}*open*spot(x,v-teethLine+.06f,11.f,.033f);
  c=c*(1-.21f*open*bell(v-.44f,.41f));
  // Asymmetric occlusion in the throat, with a small catch of reflected
  // light on the lower teeth as the tongue draws back for the last vowel.
  c=c*(1-.13f*bell(x-2,18)*smooth(.30f,.77f,v));
  c+=V{44,39,32}*open*spot(x+7,v-teethLine-.013f,6,.052f);
  F wet=smooth(.83f,1.f,v)*smooth(7,20,E.q)*bell(x+1.2f,23);
  c=lerp3(c,V{162,98,93},wet*.72f);
  return Node{{x,y,z},{},c,0};
 });
 // A curved row of individually shouldered, warm incisors. Clip against
 // both moving lips, and leave the rear molars in occlusion.
 static constexpr F edges[]={0,4.73f,9.53f,14.24f,18.38f,22.1f,26.2f,31.7f};
 for(int sign:{-1,1})for(int j=0;j<7;j++){
  F left=edges[j],right=edges[j+1];
  if(left>=w||E.teeth<=.02f)continue;
  m.grid(10,13,Skin,[&](F u,F v){
   F x=sign*mix(left,min(right,w),u),d=abs(u-.5f)*2;
   F front=1-smooth(w*.22f,w*1.12f,abs(x));
   F height=min(gap(x)*.856f,E.teeth*(6.3f+1.2f*front)-.63f*sq(sq(d))-.37f*(j%3)+.28f*pr(sign,j));
   height=one(height)*(1-.52f*smooth(.59f*w,w,abs(x)));
   F y=top(x)+v*height;
   F z=back(x)+.31f+.71f*(1-d*d)+.28f*sinf(v*pi);
   F occl=(.363f+.637f*front)*(.54f+.45f*smooth(0,.37f,v))*(1-.199f*powf(d,6))*(.785f+.212f*E.smile+.12f*smooth(4,16,E.q));
   V c=(V{178,158,137}+gray((j%3)*3+pr(sign,j)*6))*occl;
   c+=V{26,22,19}*(E.showLower*front*(.65f+.35f*v));
   return Node{{x,y,z},{},c,2.2f};
  },sign<0);
 }
 // A short, independent bottom arc moves with the hinged jaw. The
 // tongue is visible behind it, with the reflected edge of the lower
 // incisors exposed only during the consonants. No extra glint when shut.
 if(E.showLower>.005f)for(int side:{-1,1})for(int j=0;j<5;j++){
  m.grid(10,9,Skin,[&](F u,F v){
   F x=side*((j+u)*3.79f-.2f),d=abs(2*u-1),f=1-smooth(7,19,abs(x));
   F height=min(gap(x)*.345f,E.showLower*(2.47f+.44f*f-.31f*sq(sq(d))+.38f*pr(side,j))*f);
   F y=bottom(x)-height*(1-v)-.053f;
   F z=back(x)+.079f+.39f*(1-sq(d))+.18f*sinf(pi*v);
   F value=(.56f+.38f*f)*(.81f+.21f*bell(v-.25f,.28f)-.21f*powf(d,6));
   V c=lerp3(V{85,50,47},V{176,148,126}*value,smooth(.03f,.52f,height));
   return Node{{x,y,z},{},c,2.f};
  },side<0);
 }
 // Irregular moist highlights and a darker line inside the corners.
 for(int sign:{-1,1})m.grid(127,9,Skin,[&](F u,F v){
  F x=(u*2-1)*w,edge=sign<0?top(x):bottom(x);
  F y=edge+sign*(3.11f*v-.16f);
  F z=back(x)+1.51f+2.04f*sinf(v*pi*.63f)+.12f*texture(x,sign*v);
  V c=sign<0?V{145,91,84}:V{164,112,102};
  c=c*(.738f+.253f*smooth(.04f,.83f,v)+.066f*texture(x*.68f,y*.37f));
  c+=gray((sign>0?24:2)*spot(x+1,v-.47f,16,.18f));
  c+=gray(8*texture(x*.73f,v*2.48f));
  c=lerp3(c,dermis(x,lip(x)+3*sign,1),.83f*v);
  return Node{{x,y,z},{},c,5.5f};
 },sign<0);
}
inline void Face::ear(Mesh&m,F side)const{
 // A noncircular auricle. Each contour is raised over a tilted conchal
 // plate. In particular the two crura reach different heights, separated
 // by a small triangular fossa and a curved antihelix.
 const F asym=side>0?1:0;
 auto cartilage=[&](F r,F t,F h){
   F a=r-.025f*t+.112f*t*t;
   F d=sqrtf(sq(a)+sq(t));
   F helix=bell(d-.889f,.103f)*(.95f-.28f*smooth(.3f,.87f,t));
   F scapha=bell(d-.71f,.119f);
   F lower=spot(a-.18f+.11f*sinf(t*5.f),t-.13f,.18f,.46f);
   F upper=spot(a-.03f+.32f*(t+.14f),t+.35f,.129f,.29f);
   F inside=spot(a+.23f-.81f*(t+.36f),t+.39f,.23f,.18f);
   F bar=spot(a+.37f-.95f*(t+.035f),t+.18f,.24f,.132f);
   F cave=spot(a+.255f,t-.17f,.32f,.29f);
   F tragus=spot(a+.55f,t-.22f,.168f,.212f);
   F anti=spot(a-.03f,t-.46f,.23f,.133f);
   F cleft=spot(a+.32f,t-.514f+.45f*(a+.29f),.245f,.082f);
   F fossa=spot(a-.02f,t+.45f,.25f,.19f);
   F lobe=spot(a+.08f,t-.76f,.53f,.23f);
   F light=1.41f*helix+.92f*lower+1.18f*upper+inside+bar+.99f*tragus+.93f*anti;
   F height=h*(6.25f+1.93f*light+2.3f*lobe-3.2f*cave-.94f*cleft-.84f*scapha-.85f*fossa);
   F span=r*(15.76f-2.8f*t-2.36f*t*t)+2.17f*(1-sq(t));
   F soft=(.64f-.102f*voice.weight)*cave+.111f*cleft+(.184f+.071f*voice.weight)*scapha+.146f*fossa;
   F x=side*(65.71f+.571f*span+.858f*height-2.29f*t);
   F y=15.61f+24.85f*t-1.15f*r+.69f*asym;
   F z=18.68f-.778f*span+.614f*height+4.78f*t;
   V c=V{166,117,102}*(.923f+.094f*light+.061f*lobe-soft);
   c+=V{2,-1,-2}*(1+texture(4*r,3*t)*.35f);
   c+=V{3,6,8}*smooth(.72f,.94f,d);
   if(voice.on){
     F w=voice.weight;
     x+=w*(side<0?4.2f:1.16f);
     y+=w*(7.92f+1.07f*t+.005f*span+.88f*(1-t*t));
     z+=w*(1.53f+1.03f*t);
     c+=w*(V{1.1f,1.9f,2.4f}*light+V{15,4,3}*cave-V{38,31,28}*spot(a-.27f,t+.39f,.23f,.26f));
     x+=side*w*(2.75f*tragus+1.6f*inside+1.36f*bar);
     z+=w*(1.4f*lower+.83f*anti+1.6f*tragus);
     c+=w*(V{31,13,12}*cave+V{11.2f,11.9f,14.8f}*bar+V{16,12,10}*helix
            +V{13,15,18}*anti+V{2,8,9}-V{31,28,25}*fossa);
     c+=V{1.f,1.5f,2.2f}*w+V{15.6f,12.5f,11.f}*(w*lobe);
   }
   return Node{{x,y,z},{},c,3.7f};
 };
 m.grid(116,87,Ear,[&](F u,F v){
  F a=(u-.5f)*2*pi,b=(v-.5f)*pi;
  return cartilage(sinf(a)*cosf(b),sinf(b),cosf(a)*cosf(b));
 },side<0);
}
} // namespace

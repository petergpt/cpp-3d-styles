#pragma once
#include "speech.hpp"
// Everything below is model-space geometry and pigment. No image sampling.
// X goes right, Y down and Z from the line of the ears towards the camera.
namespace modelling {
using performance::Expression;
inline unsigned scramble(unsigned x){x^=x>>16;x*=0x7feb352d;x^=x>>15;x*=0x846ca68b;return x^(x>>16);}
inline F pr(int x,int y){return (scramble(unsigned(x)+1597334677U*unsigned(y))>>9)*2.38418579e-7f-1;}
inline F texture(F x,F y){
 int i=floorf(x),j=floorf(y);F a=x-i,b=y-j;
 a=a*a*(3-2*a);b=b*b*(3-2*b);
 return mix(mix(pr(i,j),pr(i+1,j),a),mix(pr(i,j+1),pr(i+1,j+1),a),b);
}
inline F one(F v){return max(0.f,v);}
inline F pow2(F a,F b){return powf(max(a,0.f),b);}
inline V lerp3(V a,V b,F s){return a+(b-a)*sat(s);}
struct Face {
 Expression E;
 Speech voice;
 explicit Face(F f,bool dialogue=false):E(f),voice(E,f,dialogue){}
 F lip(F x)const{
  F t=fabsf(x)/E.wide,fall=smooth(.53f,1.f,t);
  return 61.87f+.26f*sinf(x*.57f)*bell(x,14)
     -.48f*bell(fabsf(x)-6,4)+fall*(2.83f-8.88f*E.smile+.74f*E.clench-2.59f*E.showLower)+1.15f*E.showLower*bell(x,19)+.38f*x/25-.52f*E.smile*sinf(.078f*x)+.37f*E.alert*x/29-1.42f*E.clench+1.43f*E.alert;
 }
 F gap(F x)const{
  F t=x/E.wide;
  if(abs(t)>=1)return 0;
  if(voice.on&&voice.weight>.9999f)return voice.aperture(t,E.q);
  F lipshape=1+.029f*sinf(3*t)-.008f*cosf(9*t)+.009f*sinf(11*t);
  F base=(.08f+E.q)*powf(1-powf(abs(t),3.05f+.45f*E.round),.599f+.279f*E.round)*lipshape;
  return voice.on?mix(base,voice.aperture(t,E.q),voice.weight):base;
 }
 F top(F x)const{
  if(voice.on&&voice.weight>.9999f)return voice.height(x,E.wide);
  F z=lip(x)-E.teeth*3.4f*bell(x,26)-.117f*gap(x)+E.smile*2.34f*bell(x+6,20)-.8f*E.clench;
  return voice.on?mix(z,voice.height(x,E.wide),voice.weight):z;
 }
 F bottom(F x)const{return top(x)+gap(x);}
 F eyeCentre(F x)const{
  F d=fabsf(x)-29.6f;
  return -3.73f+.0054f*sq(d)+.004f*d+.52f*(x>0)-E.smile*1.1f+E.blink*.94f;
 }
 F brow(F x)const{
  F u=fabsf(x),d=u-19;
  F raise=0;
  if(voice.on)raise=(x<0?voice.leftBrow:voice.rightBrow)
        +voice.weight*(x<0?(1.05f-.103f*(u-17)-.4f*bell(u-12,5)):
                        (-1.1f+.091f*(u-11)-.6f*bell(u-12,4)))
        +voice.reach*(x>0?1.03f*smooth(20,38,u):-.31f);
  if(voice.on)raise=raise*.69f+voice.weight*(x<0?-.07f-.27f*E.clench:.9f-1.05f*E.clench);
  return raise-17.07f+.0083f*sq(d)-1.84f*(x>0)+.52f*sinf(u*.174f)-E.brow*(9.1f+2.7f*(x>0))
    +E.clench*(1.96f*bell(u-12,16)-.76f)+.3f*bell(u-36,8)+1.0f*texture(x*.12f,14)*.38f;
 }
 F crease(F x,F y)const{
  return fabsf(x)-(19.7f+.39f*(y-33)-.0068f*sq(y-56)+5.98f*E.smile+2.16f*(x>0)+.94f*bell(y-45,6));
 }
 F furrow(F x,F y,int i)const{
  return y+30.6f+5.93f*i+E.brow*3.4f-2.24f*cosf(x*.113f+.3f*i)
     -.74f*cosf(x*.247f+1.7f*i)-1.13f*texture(x*.146f,.83f*i)-.0051f*sq(x);
 }
 // The depth field rides on a rounded section of the skull. Each landmark
 // is a muscle, a fat pad, cartilage or the depression between two forms.
 F relief(F x,F y)const{
  F u=abs(x),e=y-eyeCentre(x),b=y-brow(x),w=E.smile;
  F d=0;
  d+=2.3f*spot(x,y+38,52,25)+4.91f*spot(u-24,b+1,19,7.4f)-2.6f*spot(u-58,y+3,13,26);
  d-=7.35f*spot(u-29,e,19,11.7f);
  d+=2.3f*spot(u-31,e+1,14,5.2f)+2.3f*spot(u-32,e-7.3f+.011f*sq(u-32),14,3);
  d-=1.72f*spot(u-25,e+7.f-.023f*sq(u-24),15,1.8f);
  d+=1.61f*spot(u-28,e+4.f,15,2.1f);
  d+=.77f*spot(u-13,e-2,5.1f,9.4f);
  d+=1.2f*spot(u-36,e-11.f,16,5.f);
  d-=.8f*spot(u-31,e-10.8f,14,2.6f);
  d+=2.55f*spot(u-4.7f,y+14.7f,3.5f,12.4f)*E.clench;
  d-=.71f*spot(x-2.4f+.081f*y,y+16,2,10);
  d+=.54f*spot(x+2.8f,y+22,3.6f,18.2f);
  d-=1.3f*spot(x+.16f*y,y+17,1.55f,9)*E.clench;
  d+=(4.61f+3.6f*w)*spot(u-41,y-21+5*w,22.1f,18.6f)-4.74f*spot(u-52,y-43,14,19);
  d+=3.48f*spot(u-20,y-32+6*w,11,12);
  d-=1.8f*spot(u-38,y-54,8,11);
  // Dorsum, bony ridge, soft bulb, paired alae and the plane below the septum.
  F spine=x+.65f*sinf(y*.103f)-.64f;
  d+=5.8f*spot(spine,y+10,12.2f,18)+12.13f*spot(spine,y-10,9.2f,25.6f)+12.15f*spot(spine,y-24,11.72f,17.8f);
  d+=11.97f*spot(spine,y-33.57f,11.82f,10.5f);
  // The nasal ridge is narrow above the bridge and widens toward the
  // paired lower cartilages. Its asymmetric highlight follows the turn.
  d+=1.24f*spot(spine-.69f,y-17.6f,6.7f,23.2f);
  d+=1.23f*spot(spine-2.4f,y-28,6.23f,11.4f);
  d+=8.25f*spot(spine,y-38.75f,7.14f,6.92f);
  d+=(11.34f+E.breath)*spot(u-13.03f,y-32.08f,6.61f,6.95f);
  d-=4.14f*spot(u-12.69f,y-35.03f+.17f*(u-12),3.52f,1.82f);
  d-=2.13f*spot(u-17.78f,y-31.5f,1.94f,5.3f);
  d+=.91f*spot(u-8.1f,y-26.2f,2.91f,8.3f);
  d-=1.1f*spot(u-9.7f,y-31.6f,1.6f,3.8f);
  d-=1.44f*spot(u-6.5f,y-42.1f,5.14f,2.8f);
  // Philtrum flattens as the corners of the mouth pull apart.
  d+=1.59f*spot(u-4.5f,y-45,3.21f,8.69f)-.62f*spot(x,y-48,2.74f,8.3f);
  F k=crease(x,y);
  d-=1.26f*spot(k,y-50,3.05f,18.4f)*(1+1.4f*w);
  d+=2.91f*spot(k-6.24f,y-46,8.41f,16.5f)*(1+w);
  d+=2.7f*spot(x,y-59,28,17);
  F v=y-lip(x),lipX=bell(x,E.wide*.83f);
  d+=lipX*(3.42f*bell(v+2.6f,2.9f)+4.5f*bell(v-3.6f,3.87f)-2.3f*bell(v,.96f));
  d-=(1.45f+1.24f*E.smile)*spot(u-E.wide+.2f,v,3.82f,3.88f);
  d-=1.92f*spot(x,y-74.1f,22.4f,5.41f);
  d+=4.3f*spot(u-1.8f,y-87.1f,24.7f,13.5f)-.9f*spot(x,y-80,3.2f,4.4f);
  if(y<-20&&y>-65){
   for(int i=0;i<4;++i)d-=.52f*(.17f+.83f*E.brow)*spot(furrow(x,y,i),x,.96f,31);
  }
  if(voice.on){
   F a=voice.weight;
   d+=a*(2.53f*spot(spine,y-32,12.88f,9.4f)-.55f*spot(spine,y-39,6.1f,3.45f));
   d+=a*1.45f*spot(u-8,y-34,4.91f,7);
   d+=a*1.45f*spot(u-14,y-35,3.9f,2.21f);
   d+=a*(1.46f*spot(u-10,y-34.5f,7.4f,6.4f)-1.58f*spot(u-13.4f,y-36.73f,4.47f,2.09f));
   d+=a*(.37f*spot(u-31,e-5.93f,12.4f,1.83f)-.47f*spot(u-31,e-9.23f,15,2.1f));
   d+=a*(1.62f*spot(u-25,e+5.15f,11.77f,5.f)-1.52f*spot(u-24,e+8,14.12f,1.52f));
   d+=a*(.94f*spot(x+2,y+15.f,5,12)-1.61f*spot(x+.03f*y,y+17,1.8f,10));
   d+=a*(-.75f*spot(u-41,y-21,20,16)+.55f*spot(u-12,y-23,11,17));
  }
  return d;
 }
 F width(F y)const{
  return radiusAt(y).rx*(1-.078f*smooth(21,65,y)+.014f*E.smile*bell(y-27,19)+.027f*bell(y-91,10.7f)-.019f*bell(y-74,14));
 }
 F sphere(F x,F y,F ct)const{
  auto k=radiusAt(y);
  return (k.front+k.back)*.5f+(k.front-k.back)*.5f*(ct<0?ct:(ct+.31f*ct*(1-ct)))+
     (ct<=0?0:relief(x,y)*smooth(.07f,.64f,ct));
 }
 F depth(F x,F y)const{
  F t=x/max(1.f,width(y));
  return sphere(x,y,sqrtf(one(1-sq(t))));
 }
 V dermis(F x,F y,F facing)const{
  F u=abs(x), w=E.smile;
  F pore=texture((x+.13f*y)*1.43f,y*1.8f),flesh=texture(.283f*x,.365f*y),blotch=texture(.098f*x,.128f*y);
  F beard=smooth(45,71,y)*(1-.58f*bell(x,26)*bell(y-60,14));
  V color=E.end?V{159,122,109}:V{162,121,103};
  color+=V{2.39f,2.13f,1.97f}*(1.95f*pore+1.94f*flesh+1.36f*blotch);
  color+=V{2.3f,-.9f,-1.03f}*(texture(.29f*x+4,.31f*y)+texture(.057f*x,.058f*y));
  color+=V{-2.1f,-1.51f,-1.14f}*beard;
  color+=V{5.7f,-.1f,1.33f}*spot(x+36,y-23,24,29)+V{4.97f,.31f,1.7f}*spot(x-42,y-34,23,26);
  color+=V{7.5f,-2.9f,-1.4f}*spot(x,y-34,19,12);
  color+=V{-4.f,1.6f,4.f}*spot(x,y-51,24,14);
  color+=V{-2,-.3f,3.9f}*spot(x-12,y-82,38,17);
  color+=V{-3.12f,-3.47f,-2.69f}*(.29f+texture(x*.23f,y*.24f))*smooth(.18f,.65f,texture(.107f*x,1+.11f*y));
  color+=V{6,4,3}*spot(x-1.46f,y-22,4.2f,16.62f);
  // Follicles and subtle five o'clock shadow cling to the facial surface.
  color+=V{-14,-13,-11}*(smooth(.47f,.78f,texture(2.12f*x+.19f*y,1.02f*y))*beard);
  color+=V{4.4f,3.4f,2.4f}*spot(x+4.1f,y-81,31,18);
  // Uneven sun exposure, small capillary beds, temples and age spots.
  color+=V{2.49f,.89f,.56f}*(2*texture(x*.059f+17,y*.071f)-.82f);
  color+=V{1.62f,1.2f,1.1f}*texture(x*.29f+4.f,y*.19f-.7f);
  color+=V{4.13f,2.87f,2.1f}*spot(x+26,y+44,19,13);
  color=color-V{8,9,6}*spot(x-37,y-44.7f,2.02f,2.21f);
  color=color-V{11,9,8}*spot(x-46,y-49.1f,1.1f,1.4f);
  color+=V{4,3,1}*spot(u-13,y-27,9,18);
  color+=V{7,-1.7f,1.5f}*spot(x+27,y-28,19,17);
  color+=V{2.6f,-2.1f,.5f}*spot(x+2,y-4,29,36);
  color+=V{8.5f,8.2f,7.1f}*spot(x-56,y-48,14,32);
  color+=V{5.4f,3.7f,1.1f}*spot(x,y-85,38,22);
  color+=V{3.f,1.2f,-.92f}*spot(x+11,y-91,50,23);
  // A warmer pad at the corner of the lower eyelid, fading into the
  // yellow/ochre of the orbital rim. The red in the cheek comes through
  // the thinner skin under tension at the corners of a smile.
  color+=V{8.f,2.f,-5.f}*spot(u-37,y-2,18,13);
  color+=V{4.f,-.5f,-2.f}*spot(u-49,y-26,11,23);
  color+=V{3.f,5.f,3.f}*spot(u-44,y-34,13,18);
  color+=V{2.f,4.f,1.f}*spot(u-14,y-39,14,12);
  color+=V{4.f,2.f,.5f}*spot(x,y-22,10,18);
  color+=V{3.f,1.2f,.5f}*spot(x,y-5,12,25);
  color+=V{3.5f,2.6f,2.4f}*spot(x+19,y-27,26,28);
  color+=V{3.8f,-.26f,2.5f}*spot(x-38,y-30,19,22);
  color+=V{3.54f,1.34f,2.f}*spot(x+5,y-28,12,8);
  color+=V{5.2f,.2f,1.6f}*spot(x+15,y-55,26,19);
  color+=V{3.4f,-.1f,-.4f}*spot(x-51,y-14,12,13);
  color+=V{-1.f,.1f,3.1f}*spot(x+13,y-55,13,8);
  color+=V{-6.8f,-6.1f,-3.5f}*spot(u-7,y-49,13,8);

  color+=V{4.2f,-.64f,.18f}*(spot(u-39,y-22+4*w,22,17)+spot(u-10,y-32,17,12));
  color+=V{4,1.76f,1.03f}*spot(x,y+37,27,26);
  color+=V{-8,-5,-3}*(spot(u-56,y-42,15,16)+.7f*spot(u-61,y+8,7,25));
  if(facing<.01f)return color;
  F e=y-eyeCentre(x),a=u-29.6f,b=y-brow(x);
  F s=.0f;
  s+=.157f*spot(a,e+1,24.1f,11.9f)+.09f*spot(u-14,e+2,9,10.8f);
  s+=.033f*spot(a,e-3.4f,12.2f,12.3f);
  s-=.071f*spot(u-39,y-16,12,8);
  s+=.046f*spot(u-45,y-48,13,17);
  s-=.09f*spot(x-50,y-2.5f,9,21);
  s-=.063f*spot(x+49,y-3.7f,9,21);
  s+=.036f*spot(u-46,y-29,3.42f,7.84f);
  s+=.094f*spot(x-39,e+.47f-.22f*a,7.3f,1.02f)*w;
  s+=.036f*spot(u-41,e-9.61f+.33f*a,10.83f,3.25f);
  s+=.037f*spot(x-25,y-50,2.f,15.f);
  s+=.093f*spot(x-19.84f+.046f*y,y-42,1.23f,3.82f);
  s-=.025f*spot(x-44,y-50,7.1f,27.8f);
  s-=.052f*spot(x+41,y-64,11.7f,18.6f);
  s+=(E.end?.018f:.065f)*spot(u-27.1f,y-74.1f,4.94f,12.45f);
  s-=.047f*spot(u-16,y-82,6.f,11.f);
  s+=.06f*spot(u-26,b+1.56f,23,6.43f)*E.clench;
  s+=.073f*spot(x-8.02f+.182f*y,y+17,1.6f,8.53f)*E.clench;
  s+=.053f*spot(x+18,y-51,11,10);
  s+=.094f*spot(u-45,e-.25f,6,5.8f);
  s+=.188f*spot(a,e+6.63f-.011f*a*a+.23f*sinf(.33f*a),15.6f,1.31f);
  s+=.086f*spot(a,e-4.41f+.011f*a*a,13.1f,1.36f);
  s+=.097f*spot(a,e-10.1f+.013f*a*a-.33f*sinf(a*.39f),15.1f,1.07f);
  s-=.08f*spot(a,e-7.6f+.012f*a*a,16,1.24f);
  s+=.083f*spot(a+9,e-10.6f-.32f*a,9,1.03f);
  // Fine crow's feet split just beyond the outer corner.
  for(int i=0;i<4;++i)s+=(.09f+.108f*w)*spot(u-47,e-2.31f-i*2.77f-(u-45)*(.187f*i-.11f)+.63f*sinf(u*.4f+i*3),9.1f,1.06f);
  F aa=E.brow;
  if(y<-15&&y>-66)for(int i=0;i<4;i++){
   F r=furrow(x,y,i);
   s+=(.018f+.128f*one(aa))*(bell(r,1.03f)-.42f*bell(r-1.62f,.97f))*bell(x,31);
  }
  s+=(.33f+E.clench)*(.197f*spot(x-.24f+.083f*y+.49f*sinf(y*.33f),y+18.77f,1.25f,9.6f)+.068f*spot(x+6.3f+.072f*y,y+14,1.34f,9.74f));
  s+=.105f*spot(u-5.76f+.36f*sinf(y*.42f),y+22.5f,1.01f,7.3f)*one(aa);
  s-=.068f*spot(x-4.18f,y+21.1f,2.7f,12.1f);
  s+=.094f*spot(u-8.4f,y-16,4.23f,16)+.057f*spot(u-14.7f,y-21,4.23f,13);
  s-=.074f*spot(x-1.2f+.056f*y,y-15,4.8f,23);
  s+=.066f*spot(x+11.7f+.09f*y,y-7,8.6f,20.1f);
  s+=.065f*spot(u-13.8f,y+3.f,7.7f,13.3f);
  s+=.041f*spot(u-38.7f,y+14.f,11.1f,8.3f);
  s+=.038f*spot(x+10.05f+.094f*y,y-8,4.04f,17.8f);
  s-=.122f*spot(x+10.33f-.073f*y,y-18,2.14f,16);
  s-=.026f*spot(x+18.41f,y-25,5.1f,11.9f);
  s+=.056f*spot(x-19.f,y-32,2.68f,5.1f);
  s+=.044f*spot(u-3.1f,y-40.16f-.18f*x,4.65f,1.53f);
  s-=.081f*spot(x+3.76f,y-38.33f+.73f*x,3.12f,2.91f);
  s+=.029f*spot(u-27.5f,y+5.f,12.5f,5.9f);
  s+=.047f*spot(u-5.f,y+12.9f,4.33f,8.1f)*one(E.brow);
  s+=.069f*spot(x-4.3f,y-37.63f+.016f*sq(x),8.27f,2.3f);
  s+=.022f*spot(x+10.5f,y-16,7.03f,20)+.045f*spot(x+22.1f,y-45,7.81f,15);
  s-=.063f*spot(x+2,y-36,7.3f,6.5f);
  s+=.055f*spot(u-13.5f,y-41.6f+.32f*(u-13.5f),8.f,1.5f);
  s+=.08f*spot(u-10,y-36.94f+.6f*(u-10),6.6f,1.17f);
  s-=.069f*spot(x-2.35f,y-34.3f,6.18f,5.99f);
  s-=.106f*spot(x+16.9f,y-30.22f,3.82f,5.1f);
  s-=.081f*spot(x+8.63f,y-20.74f,1.84f,13.8f);
  s-=.037f*spot(x-9.51f,y-19.87f,3.3f,19.41f);
  s+=.31f*spot(x,y-41.3f+.055f*sq(x),9.1f,1.75f);
  s+=.13f*spot(u-12,y-34.1f,4.6f,2.6f);
  s+=.359f*spot(u-12.23f,y-34.27f-.072f*sq(u-12.68f)-.21f*sinf(x*.34f),3.41f,1.25f);
  s+=.133f*spot(u-12.65f,y-34.42f-.125f*sq(u-12.71f),2.86f,1.2f);
  s-=.061f*spot(u-14.07f,y-31.f,4.29f,2.42f);
  s+=.16f*spot(u-16.3f,y-32,1.7f,4.1f);
  s-=.055f*spot(u-13,y-31.4f,3.92f,2.1f);
  s+=.152f*spot(x+.52f,y-49,5.17f,8.02f)+.034f*spot(u-8.4f,y-44,2.6f,6.9f);
  s+=(.042f+.104f*w)*spot(crease(x,y),y-47.2f,3.1f,16.82f);
  s+=.032f*spot(crease(x,y)+.6f,y-54,8.5f,14);
  // Fine tension on the near side, lip depressors under strain and
  // reflected light from the angle of the mandible.
  s+=.048f*(.38f+E.clench)*spot(crease(x,y)+.21f,y-48,1.4f,18.f);
  s+=(.027f+.071f*E.clench)*spot(u-27.9f+.11f*(y-66),y-64,2.18f,5.87f);
  s+=.024f*spot(u-41,y-65,13,21);
  s+=.039f*spot(x+14,y-69,18,7);
  s-=.042f*spot(x-26,y-79,21,14);
  s+=.053f*spot(x+21,y-43,19,11);
  s-=.051f*spot(x-7.6f,y-42.08f+.11f*x,3.4f,1.6f);
  s+=.049f*spot(x+21,y-53,7,6.7f);
  s+=.059f*spot(u-11,e+2.5f,5,6.1f);
  s+=.069f*spot(x+2.3f+.16f*y,y+15.7f,1.38f,9.02f)*E.clench;
  s+=.072f*E.smile*spot(crease(x,y)-.9f,y-59,2.01f,12.5f);
  s+=.116f*spot(u-31+.33f*(y-61),y-60,4.31f,7.92f)*E.clench;
  s+=.055f*spot(u-14.5f,y+2,5,7)*E.clench;
  s+=.079f*spot(x+46,y-24,13,12);
  s-=.081f*spot(x-50,y-33,9,18);
  s+=(.028f+.044f*w)*spot(u-E.wide+.95f,y-lip(x)-.62f,2.14f,3.02f);
  s+=.046f*spot(u-E.wide-1.6f,y-69,2.52f,6.2f);
  s+=.051f*spot(x,y-73.35f,20,3.82f);
  s+=.043f*smooth(88,105,y)+.058f*spot(u-46,y-74,10,15);
  s+=.052f*spot(x,y-44,17,8);
  // Eyebrow follicles, denser on the inner third and greying at the tail.
  // Fine irregular pigment under the moving light, with broader
  // colour breakup across the temples and cheeks. Stable on skin.
  F pores=texture(1.68f*x+.65f*y,1.94f*y-.27f*x);
  F vein=texture(.18f*x+.057f*y,.27f*y+.073f*x);
  color+=V{4.87f,3.7f,3.3f}*(pores+.63f*vein);
  color+=V{4.8f,2.65f,1.83f}*texture(.059f*x-1.07f,.11f*y+3.12f);
  color+=V{-14,-10,-12}*smooth(.46f,.8f,vein)*smooth(18,47,u)*smooth(68,20,y);
  color+=V{-7.9f,-4.4f,-1.8f}*spot(x+18,y-48,22,15);
  color+=V{3.f,2.26f,3.7f}*spot(u-13,y-81,10,18);
  color+=V{-4.8f,-5.7f,-4.5f}*bell(y-59,22)*smooth(19,51,u);
  color+=V{5.3f,2.f,1.3f}*spot(x+32,y-2,7,11);
  color+=V{7.f,5.3f,1.4f}*spot(u-12.1f,y-31,5.9f,4.f);
  F shaft=texture(1.3f*x-b*.56f,.13f*b),q=smooth(7.9f,18.f,u)*smooth(57,30,u);
  F z=b-.68f*shaft-1.17f*texture(.218f*x,.074f*y);
  F browline=bell(z,3.21f-1.13f*smooth(28,50,u))*q;
  s+=.106f*spot(u-29,b-2,21,6.7f);
  F upper=y-lip(x),hot=E.wide,tip=smooth(hot+1,hot*.53f,u);
  F soft=bell(upper-1.3f,5.4f)*tip;
  color+=V{4,-3,-1}*soft;
  F mouth=smooth(6.9f,1.15f,abs(upper-.5f))*tip;
  color=lerp3(color,upper<0?V{137,75,73}:V{162,100,92},mouth*.49f*facing);
  s+=(.29f-.088f*smooth(5,19,E.q)+.039f*E.smile)*spot(x,upper,hot*1.46f,.83f)*smooth(hot+1.9f,hot-.8f,u);
  // The brow pinches over the bridge, leaving a warm edge on the
  // orbital rim. Small oblique folds open at the *outer* canthus.
  F pinch=(E.clench+.24f*one(E.brow))*(1-.5f*voice.weight);
  s+=pinch*(.122f*spot(x-2.f+.073f*y,y+17,1.41f,7.8f)-
         .071f*spot(x-4.f+.08f*y,y+17,1.54f,8.f));
  s+=.074f*spot(u-29,e+.77f,20.5f,7.1f);
  s+=.062f*spot(u-39,e-3,19.f,8.1f);
  s-=.042f*spot(u-35,e+6.4f,12.5f,3.4f);
  for(int j=0;j<3;++j) {
   F d=e-(1.36f+j*3.43f)-(.1f+j*.102f)*(u-44)+.44f*sinf(.33f*u+j);
   s+=(1-.47f*voice.weight)*(.108f+.066f*w+.037f*E.clench)*bell(u-45.5f,6.8f)*
       (bell(d,.86f)-.63f*bell(d+1.46f,1.02f));
  }
  color+=V{1.7f,1.37f,-3.3f}*spot(u-37,e+1,16,14);
  color+=V{4.3f,.68f,.16f}*spot(x+16,y-7,32,41);
  // Tension at the side of the mouth recedes below the lower lip.
  s-=.086f*spot(u-25,y-78,6.2f,12.f)*w;
  s+=.061f*spot(x+14,y-86,22,8);
  if(voice.on){
   F edge=u-E.wide,below=y-lip(x),a=voice.weight;
   // The modiolus sits outside the opening. The skin folds diagonally
   // down and out from the corner even when the centre of the lips lifts.
   s+=a*((.103f+.017f*voice.press)*spot(edge-.56f,below-.05f,3.45f,2.9f)
       +.12f*spot(edge-1.33f-.474f*below,below-2.53f,1.46f,5.34f)
       +.023f*spot(edge-3.12f-.293f*below,below-4.17f,4.98f,9.3f));
   // Orbital floor, rolled lids and fine horizontal folds on the
   // forehead are driven by the two separate brow elevators.
   F orbit=u-30;
   F lid=e+6.17f+E.alert*2.9f-.024f*sq(orbit)+.03f*orbit;
   F fold=e-8.1f+.026f*sq(orbit)+.077f*orbit;
   s+=a*(.185f*spot(lid,orbit,.92f,14)-.077f*spot(lid+1.45f,orbit,1.48f,13.21f));
   s+=a*(.041f*spot(fold,orbit,1.09f,13.08f)-.03f*spot(fold+.99f,orbit,1.61f,11.73f));
   s+=a*(.043f*spot(u-17,e,8,9.1f)+.075f*spot(u-26,b-2.63f,17.62f,2.18f));
   s+=a*(.085f*spot(x-.36f+.07f*y,y+22,1.77f,10.4f)+.033f*spot(x-4.f,y+16,2.83f,8));
   s-=a*.039f*spot(u-32,e-3,28,10);
   s-=a*.074f*spot(u-19,b+4.3f,16,6.9f);
   s+=a*.064f*spot(x+16,y+3,21,18);
   s+=a*.046f*spot(x-17,y+2.36f,9,10);
   color+=V{6.8f,3.1f,.1f}*(a*spot(u-31,e-1,20,14));
   color+=V{11.9f,8.1f,4.3f}*(a*spot(u-23,b-8,15,5));
   color+=V{10.3f,0.f,-.92f}*(a*spot(u-15,e+1,11,8.7f));
   color+=V{-6.4f,1.7f,.2f}*(a*spot(u-45,y-13,15.4f,17.5f));
   color+=V{-6.7f,-3.f,-1.8f}*(a*spot(x-39,y-8.27f,12.4f,16.8f));
   color+=V{6.8f,4.2f,1.9f}*(a*spot(x-9,y+23,15.9f,21.3f));
   // Nasal wing and undercut, darker only as the chin lifts.
   F h=y-35.1f+.076f*(u-12.3f)-.092f*sq(u-12.3f);
   s+=voice.flare*(.29f*spot(h-.21f,u-12.9f,1.63f,3.51f)+.063f*spot(u-13.84f,y-35.42f,4.f,3.51f));
   s-=a*.012f*spot(x+.2f,y-33,9.84f,7.91f);
   s+=a*.117f*spot(x+.1f,y-42.4f+.055f*sq(x),10.1f,1.94f);
   s+=a*.133f*spot(x+5.1f,y-41.f,3.9f,2.88f);
   s+=a*.065f*spot(x-26.4f,y-50,11.2f,19.46f);
   color+=V{4.5f,.63f,1.3f}*(a*spot(x-8,y-32,15,9.1f));
   color+=V{8.7f,-1.8f,1.34f}*(a*spot(x-31,y-27,23,16.71f));
   color+=V{-4.4f,1.1f,.66f}*(a*spot(x,y-3,21,53));
   color+=V{1.7f,-1.8f,.3f}*(a*spot(x+15,y-5,11,13));
   browline*=1.f+a*(.21f+.23f*bell(u-38,13)-.62f*(x<0)*bell(u-11,5));
   s+=a*(.043f*spot(x+19,below-1,12,11)-.048f*spot(x-16,below-1,9,16));
   s-=a*((.041f+.101f*w)*spot(crease(x,y),y-49,3.8f,19.73f));
   s+=a*(.042f*spot(x,y-45,14,6)-.094f*spot(x-10,y-91,25,15));
   color+=V{-7.8f,-4.8f,-3.75f}*(a*spot(x+7,y-50,18,8));
   color+=V{-10,-1.1f,-1.7f}*(a*spot(x,y-60,24,7));
   color+=V{8,4,5}*(a*spot(x-5,y-33,11,9));
   color+=V{4,3,3}*(a*texture(.19f*x,.16f*y)*bell(x,50));
  }
  if(voice.on){
    // The medial lid is warm where it meets the nose, the outer half
    // turns to the window. No dark eyeliner at the temporal corner.
    F g=voice.weight;
    s+=g*(.064f*spot(u-24,e+7.64f-.011f*sq(u-26),12.6f,1.29f)
      -.083f*spot(u-24,e+5.28f-.011f*sq(u-26),11.8f,1.87f));
    s+=g*(.109f*spot(x-22,e+3.43f,8.f,8.f)-.058f*spot(x+41,e+5.f,6,18));
    s-=g*.066f*spot(x-33,y-33,14.5f,24);
    s-=g*.075f*spot(u-40,e-5.68f,10.9f,5.82f);
    s+=g*.041f*spot(u-45,e-8.31f+.24f*(u-46),12.81f,1.36f);
    s+=g*.037f*spot(u-35,e-10.21f,10.9f,1.08f);
    s+=g*.1f*spot(u-37,e+9.36f-.23f*(u-35),8.1f,1.28f);
    s-=g*.061f*spot(x-.34f,y+15,11.8f,22.47f);
    s+=g*.021f*spot(x+.09f*y,y+21,1.58f,8.57f);
    s+=g*.016f*spot(x-7,y+18,2,8);
    s-=g*.089f*spot(x+5,y+21,4.1f,14);
    s+=g*.073f*spot(x-3.1f,y+17,2.89f,12);
    s-=g*.112f*spot(x+11,y-32,5.23f,6.37f);
    s-=g*.094f*spot(x-11,y-34,4.16f,4.7f);
    s+=g*.046f*spot(x-16.1f,y-32,2.7f,4.2f);
    s-=g*.139f*spot(x-1,y-41,6.8f,1.68f);
    s+=g*.018f*spot(x-.21f,y-45,2.95f,7.1f);
    s+=g*.037f*spot(x-1,y-49,2.39f,6.94f);
    s+=g*.103f*spot(x+5.7f,y-87,2.81f,6.91f);
    s+=g*.07f*spot(u-18,y-75.2f,10.8f,3.9f);
    s+=g*.042f*spot(x+3.74f,y-92,7.2f,5.96f);
    color+=V{3.8f,-2.87f,-.17f}*(g*spot(x,y-62,18,19));
    color+=V{7.7f,-.78f,1.2f}*(g*spot(x-13,y-35.78f,5,3.4f));
    color+=V{8.4f,5.4f,3.7f}*(g*spot(x-9.5f,y-34,4,5.1f));
    for(int k=0;k<4;k++){
     F r=furrow(x,y,k);
     s+=g*(.019f+.074f*max(0.f,E.brow))*bell(x,27.f)*(bell(r,.94f)-.67f*bell(r+1.87f,1.4f));
    }
    s-=g*.021f*spot(u-42,y-45,13.f,26.f);
    s-=g*.05f*spot(x+20,y-70,9,11);
    s+=g*.104f*spot(u-28.7f-.23f*(y-58),y-56,2.86f,11.7f);
    s+=g*.056f*voice.phrase*spot(crease(x,y)-.26f,y-48,2.54f,13.9f);
    s+=g*.088f*spot(x-15.f,y-34.61f+.1f*sq(x-12.7f),4.88f,1.06f);
    F medial=abs(x)-11.82f;
    F nostril=y-34.77f-.105f*sq(medial)-.117f*medial;
    // Shadow inside the nostril deepens at the tip of the nod. Keep
    // a rounded, illuminated rim of cartilage above it.
    s+=g*(.172f+.29f*voice.flare)*spot(medial,nostril,3.68f,1.06f+.54f*voice.flare);
    s-=g*.036f*spot(medial,nostril+2.17f,3.81f,1.94f);
    s+=g*.143f*spot(x+.2f,y-40.5f+.075f*sq(x),7.1f,1.7f);
    s+=g*.077f*spot(x,y-46.8f,2.19f,7.3f);
    s-=g*.062f*spot(x+6.6f,y-39,3.22f,4.5f);
    s+=g*.041f*spot(u-32.f,y-6.4f+.022f*sq(u-29),15.1f,1.13f);
    color+=V{4.1f,-.3f,1.7f}*(g*spot(x-25,y-51,17.3f,14));
  }
  color=color*max(.15f,1.f-facing*s);
  color=lerp3(color,V{46,39,36}+gray(21*shaft+16*pore),sat(browline*(.92f+.33f*shaft))*facing);
  color+=V{7.f,6.f,6.f}*spot(x+15,y+30,12,9);
  return color;
 }
 // Two continuous skin patches follow the two lip edges. The lower jaw moves
 // in an arc, preserving the opening between the two rows of vertices.
 Node surface(F u0,F v,bool lower)const{
  F a=(u0-.5f)*2*pi;a-=.61f*sinf(a);
  F sn=sinf(a),cs=cosf(a);
  F lx=sn*width(61),part=lip(lx);
  for(int j=0;j<2;j++){lx=sn*width(part);part=lip(lx);}
  F y=lower?mix(part,104.f,v):mix(-109.f,part,v);
  F x=sn*width(y),z=sphere(x,y,cs);
  F front=smooth(.25f,.83f,cs),jaw=smooth(56,76,y);
  F nl=gap(x),baseLip=lip(x);
  F open=(top(x)-baseLip)*smooth(E.wide+13,E.wide-.5f,abs(x))+(lower?nl:0);
  F t=lower?1-v:smooth(39,baseLip,y);
  F shift=(open*t+E.q*.53f*jaw*(lower?v:0))*front;
  // A rounded jaw turns down and back. Broaden the skin on the stretching
  // cheek while the corners rise independently of the central lower lip.
  shift+=smooth(60,105,y)*3.6f*smooth(-.4f,.73f,cs);
  shift+=smooth(33,65,y)*smooth(77,61,y)*E.smile*.96f;
  shift-=smooth(24,54,y)*smooth(79,51,y)*E.smile*3.1f*bell(abs(x)-43,16);
  x+=.33f*sinf(.12f*y)*front+(.77f*E.smile+.47f*E.round)*spot(x+32,y-61,19,18);
  shift+=E.q*.12f*jaw*(1-front);
  z+=front*(E.round*4.3f*bell(y-59,14)*bell(x,18)-E.q*.18f*jaw);
  F live=(t>.975f&&abs(x)<E.wide+1.2f)?1:0;
  V skin=dermis(x,y,smooth(.19f,.61f,cs));
  if(live&&nl>.45f)skin=skin*(1-.08f*smooth(.974f,1,t));
  return {{x,y+shift,z},{},skin,4.53f+7.32f*spot(x,y-32,19,17)+2.1f*spot(abs(x)-44,y-19,13,21)};
 }
 V eyeSkin(F x,F y)const{return dermis(x,y,1);}
 void eyes(Mesh&m,F side)const;
 void mouth(Mesh&m)const;
 void talk(Mesh&m)const;
 void ear(Mesh&m,F side)const;
 void draw(Mesh&m)const{
  int skinStart=int(m.v.size());
  m.grid(372,226,Skin,[&](F u,F v){return surface(u,v,false);});
  m.grid(372,73,Skin,[&](F u,F v){return surface(u,v,true);});
  // Weld the two cheek surfaces beyond the commissures. Only the
  // vermilion edges should separate when the lower jaw opens.
  for(int i=0;i<=372;i++){
    auto&a=m.v[skinStart+226*373+i];auto&b=m.v[skinStart+227*373+i];
    F fade=smooth(E.wide-.1f,E.wide+2.65f,abs(a.p.x));
    if(fade>0&&a.p.z>0){
     V n=(a.n+b.n).unit(),c=(a.albedo+b.albedo)*.5f;
     a.n=mix(a.n,n,fade).unit();b.n=mix(b.n,n,fade).unit();
     a.albedo=mix(a.albedo,c,fade);b.albedo=mix(b.albedo,c,fade);
    }
  }
  for(F side:{-1.f,1.f}){eyes(m,side);ear(m,side);}
  if(voice.on&&voice.weight>.38f)talk(m);else mouth(m);
  // Identity shared by every expression. These adjustments are in 3D
  // millimetres on the head before the lens projection. They displace the
  // lips, chin and oral cavity together, leaving the teeth seated.
  for(auto& node:m.v){
    auto& p=node.p;F y=p.y,x=p.x;
    F j=smooth(48,101,y),d=smooth(-7,73,p.z);
    F mandible=j*(.84f+.16f*d);
    p.y+=.021f*one(y)*d+1.75f*mandible;
    // Resting height of the mental eminence is independent of the
    // lip opening. As the lower teeth part, the tip rotates back.
    F shut=1.f-smooth(4,24,E.q);
    F pad=smooth(65,105,y)*(.39f+.61f*d);
    p.y+=pad*(E.end?.89f:1.75f+2.41f*shut);
    p.z+=pad*(1.89f+1.93f*shut);
    F zygoma=smooth(21,63,abs(x))*spot(abs(x)-63,y-14,23,42);
    p.x+=(x<0?-1:1)*zygoma*(1.74f+.93f*E.smile);
    p.y+=1.17f*E.smile*bell(x,46)*bell(y-9,45);
    p.x+=E.smile*d*spot(x,y-29,17,26)*1.53f;
    p.x*=1.f+.019f*smooth(3,46,y)-.021f*smooth(66,96,y);
    p.x-=d*.79f*spot(x+4,y-25,19,29);
    p.z+=d*1.94f*spot(x-.81f,y-34.3f,7.63f,11.61f);
    p.x-=1.2f*mandible*d;
    p.y-=d*1.28f*(.28f+.72f*E.smile)*spot(x-12,y-62,39.f,8.13f);
    p.x+=mandible*(1.62f+x*.0106f)-.0028f*x;
    p.z-=2.01f*mandible;
    p.y+=.97f*spot(x,y-29,18,15)*d;
    p.y+=1.04f*spot(x+3,y-34,9,6.2f)*d;
    p.x*=1.f-.019f*smooth(22,47,y)*smooth(85,66,y)+.017f*spot(abs(x)-29,y-91,24,16);
    p.z-=.75f*spot(x-2,y-26,13,21)*d;
    p.y+=.28f*spot(x,y-4,54,14)*d;
    p.y+=E.smile*.3f*(x/27.f)*spot(x,y-62,33,9)*d;
    if(voice.on){
      // The two lip edges draw neighbouring tissue with them, while
      // articulation of the jaw continues underneath a lip seal.
      F w=voice.weight,oral=spot(x,y-65.f,39.f,19.8f)*d;
      F chin=smooth(62,100,y)*(.46f+.54f*d);
      F side=x<0?-1.f:1.f;
      F relax=bell(abs(x)-38,17)*bell(y-45,28)*d;
      p.x+=w*(voice.sway*oral+voice.offset*chin);
      p.y+=w*(voice.jaw+voice.chin-2.8f)*chin;
      p.x+=w*(.94f+.39f*voice.phrase)*chin;
      p.z-=w*.64f*voice.chin*chin;
      p.y+=w*(.83f*voice.cheek+.78f*voice.phrase+.45f*E.alert)*spot(x,y-26,21,21)*d;
      p.x+=w*(1.4f+1.21f*voice.phrase-.84f*E.alert)*spot(x,y-31,22,22)*d;
      p.x+=w*side*(1.61f*voice.phrase+.49f)*bell(abs(x)-54,16)*bell(y-44,31);
      p.y-=w*.93f*voice.phrase*spot(abs(x)-34,y-35,11,18)*d;
      p.z+=w*1.08f*voice.phrase*spot(abs(x)-37,y-34,18,17)*d;
      p.y-=w*1.44f*voice.awe*spot(x,y-69,11,9)*d;
      p.y+=w*.84f*voice.awe*spot(x,y-69,25,12)*d;
      p.z+=w*2.35f*voice.awe*spot(x,y-65,15,13)*d;
      p.x-=w*.82f*oral;
      // Reconcile the nasal tip with the supporting bridge. The lateral
      // alar cartilage rises slightly as the smile opens.
      p.x-=w*(1.45f*spot(x+2,y-6,16,32)+.55f*spot(x+15,y-12,28,29))*d;
      p.y+=w*(.48f*spot(x,y-35,11,7)-.84f*spot(abs(x)-14,y-33,5,9)*E.smile)*d;
      p.x-=w*.77f*spot(x+30,y+8,26,27)*d;
      p.y-=w*.33f*spot(x,y+12,42,26)*d;
      p.y+=w*1.03f*spot(x+25,y+9,25,27)*d*voice.reach;
      p.x-=w*.91f*spot(x+43,y+24,18,25)*d;
      p.x-=w*side*(1.28f+.78f*voice.reach)*spot(abs(x)-53,y-24,18,28)*d;
      p.z-=w*1.12f*spot(abs(x)-17,y-39,15,21)*d;
      p.z+=w*1.36f*spot(x,y-20,13,20)*d;
      p.x+=w*(1.11f*d*spot(x-41,y-68,19,34)-2.05f*spot(x+18,y-7,24,27)*d);
      p.y-=w*1.45f*spot(x-1,y-3,34,34)*d;
      p.x+=w*side*spot(abs(x)-53,y-75,11,24)*1.43f;
      p.y+=w*(.97f*spot(x-3,y-35,5,6)-.69f*spot(x-14,y-32,8,12))*d;
      p.z-=w*.38f*spot(x-.4f,y-36.6f,6,6)*d;
      p.x+=w*side*1.02f*spot(abs(x)-15,y-31.6f,6,8)*d;
      p.y+=w*.85f*spot(x+4,y-35,5,9)*d;
      p.y-=w*(1.14f*spot(x+26,y-1,19,18)+.3f*spot(x+8,y+20,25,17))*d*E.alert;
      p.y+=w*.19f*spot(x-7,y-66,19,7)*d;
      p.x+=w*.6f*spot(x+31,y+1,14,16)*d;
      p.x-=w*.63f*oral;
      p.y+=w*(.68f*voice.press-.78f*voice.tongue)*spot(x+2,y-67,23,4.91f)*d;
      p.x+=w*.83f*spot(x-45,y+17,17,29)*d;
      p.x-=w*1.61f*voice.reach*spot(x+42,y+26,21,14)*d;
      p.y+=w*.98f*spot(x-11,y-35,5,4)*d;
      p.y+=w*(.54f*spot(x+.1f,y-37,6,7)-1.3f*spot(x+13,y-31,5,6))*d;
      p.z+=w*2.98f*spot(x+11.6f,y-29,8.7f,8)*d;
      p.y-=w*1.13f*spot(x-41,y-67,17,27)*d;
      // Even on a held consonant, the outer brow is settling, and
      // the mass under the lower lid follows the cheek, not the iris.
      p.y+=w*1.19f*spot(abs(x)-39,y-4,12,13)*d;
      p.x-=w*1.26f*spot(x+50,y+15,17,19)*d;
      p.y+=w*.39f*spot(x+25,y-56,12,11)*d;
      F corner=spot(abs(x)-24,y-62,8.5f,6.5f);
      p.x-=w*side*(1.37f*voice.cheek+.57f*voice.press)*corner*d;
      p.y+=w*(.91f*voice.cheek+.38f*voice.press)*corner*d;
      p.y-=w*(1.82f*voice.purse+.65f*voice.awe)*corner*d;
      p.z+=w*3.33f*voice.purse*spot(x,y-67,15.8f,11.2f)*d;
      p.y-=w*.71f*spot(x+1,y-73,21,16)*d*voice.purse;
      p.x+=w*1.52f*spot(x-49,y-69,14,36);
      p.y-=w*.44f*spot(x,y-75,41,14)*d*voice.tongue;
      p.z-=w*1.97f*spot(x-3,y+18,5.7f,11.5f)*d;
      p.y-=w*.87f*spot(x-6,y+8,28,34)*d;
      p.x+=w*1.4f*spot(x-1,y+6,33,31)*d*E.alert;
      p.y+=w*voice.cheek*1.46f*spot(x+8,y-66,28,9)*d;
      p.y+=w*(1.5f*voice.press+1.42f*voice.cheek)*spot(x+14,y-67,10,7)*d;
      // The body of the lower lip is full, its middle never a cusp.
      p.y-=w*(.092f*E.q+.56f*voice.purse)*spot(x,y-voice.up-E.q,5,4)*d;
      p.y+=w*(.49f+.43f*voice.cheek)*spot(abs(x)-E.wide,y-63,6,12)*d;
      p.z-=w*(1.14f+.64f*voice.press)*spot(abs(x)-E.wide,y-61,5,7)*d;
      p.z+=w*(2.75f*voice.purse*oral-voice.jaw*.36f*chin);
      p.y+=w*relax*((voice.drop-4.16f)*.38f+.075f*E.q-.83f*voice.cheek);
      p.x-=w*relax*(voice.purse*1.39f+.57f*voice.press)*side;
      p.x-=w*side*(1.7f+.87f*E.smile)*spot(abs(x)-68,y-23,14,30);
      // Local corrections in the rest frame, fitted against multiple
      // turns. The tip, alar wing and mass of the cheek have separate
      // guides. Nothing here works in screen space.
      F openEye=E.alert;
      F laugh=voice.cheek;
      F sentence=voice.phrase;
      F nose=spot(x+2,y-32,15.9f,15.3f);
      F malarL=spot(x+43,y-39,18,19),malarR=spot(x-43,y-46,17,19);
      F ridge=spot(x-.44f,y-17,9,16);
      F angle=spot(x-49,y-64,17,27);
      F under=spot(abs(x)-34,y-8,17,8);
      F eye=spot(abs(x)-30,y+1,16,7.6f);
      F base=spot(x,y-91,24,15);
      p.y+=w*(.86f+.51f*sentence-.42f*openEye)*base*d;
      p.x+=w*(.29f-1.43f*laugh)*base*d;
      p.x+=w*(2.47f+1.02f*sentence)*angle;
      p.x-=w*(1.22f+.93f*sentence)*spot(x+51,y-59,15,21);
      p.x+=w*(1.13f*malarR-1.05f*malarL+.84f*side*under)*d;
      p.y-=w*((1.4f+.75f*laugh)*malarL+.6f*malarR)*d;
      p.x+=w*(.84f-.78f*laugh)*ridge*d;
      p.y-=w*(1.38f*ridge+nose*(1.22f+.5f*laugh))*d;
      p.x-=w*(.15f+1.59f*laugh)*nose*d;
      p.x-=w*(2.12f+.44f*laugh)*spot(x-14.25f,y-34.41f,6.55f,6.38f)*d;
      p.z+=w*1.36f*spot(x-5.3f,y-30.5f,13.5f,12.5f)*d;
      p.y-=w*.92f*spot(x+15,y-31,8,8)*d;
      p.y+=w*.86f*spot(x+1,y-37,8.7f,7.12f)*d;
      p.x+=w*((1.07f+.26f*sentence-.65f*openEye)*spot(x-30,y+1,19,12)
                    -.53f*laugh*spot(x+28,y,16,7))*d;
      p.y+=w*(.58f-1.12f*openEye-1.27f*laugh)*eye*d;
      p.x-=w*.9f*spot(x+47,y+28,16,29)*d;
      p.y+=w*(.58f-.77f*openEye-.77f*laugh)*spot(x+38,y+20,23,15)*d;
      p.z+=w*.91f*spot(x-5,y+5,15,17)*d;
      p.y+=w*(.56f*voice.phrase+.37f*voice.cheek)*spot(x,y-83,37,17)*d;
      p.x-=w*1.29f*spot(x+60,y-49,18,27);
      // Slightly narrower angle of the jaw at the hinge.
      p.x*=1-w*(.022f*bell(y-77,22)*smooth(26,48,abs(x)));
    }
  }
 }
};
} // namespace

#pragma once
#include "head.hpp"
struct Camera{
 F x,y,h,yaw,pitch,roll;
 F sy,cy,sp,cp,sr,cr;
 void init(){F deg=pi/180; sy=sinf(yaw*deg);cy=cosf(yaw*deg);sp=sinf(pitch*deg);cp=cosf(pitch*deg);sr=sinf(roll*deg);cr=cosf(roll*deg);}
 V project(V a)const{
  V q=rotate(a);F k=h/(232-q.z*h/1460.f);return {x+q.x*k,y+q.y*k,q.z};
 }
 V rotate(V v)const{
  F a=cy*v.x+sy*v.z,b=cy*v.z-sy*v.x,c=cp*v.y+sp*b;
  return {cr*a-sr*c,sr*a+cr*c,cp*b-sp*v.y};
 }
};

inline F mouthDrop(int f){return (4.7f+1.1f*bell(f-432,3)+1.84f*bell(f-443,3.7f))*smooth(425,430,f)*smooth(456,447,f)
    +1.4f*bell(f-287,3.5f)+1.3f*bell(f-383,4.3f)+1.f*bell(f-467,2.8f);}
inline F breath(int f){return smooth(259,268,f)*smooth(292,279,f)+smooth(388,393,f)*smooth(399,394,f);}
inline V shiftJaw(int f,V a,F weight){
 F jaw=mouthDrop(f);
 return a+V{0,(jaw+1.7f*breath(f))*weight,-jaw*weight*.23f};
}

#include "performance.hpp"
inline Camera actionCamera(double frame) {
 const auto pose=action_head::at(frame);
 const auto p=pose.framing,r=pose.turn;
 Camera camera{};
 camera.x=F(p.x);camera.y=F(p.y);camera.h=F(p.z);
 camera.yaw=F(r.x);camera.pitch=F(r.y);camera.roll=F(r.z);
 camera.init();
 return camera;
}

// Correct the side-view profile where the wide lens catches the near cheek.
// Work in the moving skull basis, before projection and shutter integration.
inline F inBank(F f){return smooth(412,424,f)*smooth(459,449,f);}
inline V runningProfile(F f,V p,bool hair){
  F w=inBank(f);
  if(w<=0)return p;
  if(hair){
    F rear=smooth(0,-75,p.z)*smooth(-61,33,p.y);
    p.y+=w*rear*(22.2f+4.7f*sinf(p.x*.175f)+2.1f*sinf(p.x*.484f));
    // The fringe lifts off the temple, then curls back over the forehead.
    F floater=spot(p.x-8,p.y+50,53,23)*smooth(44,90,p.z);
    p.z+=12.2f*w*floater;
    p.y-=4.5f*w*floater;
    p.y-=8.f*w*spot(p.x-52,p.y+19,33,26)*smooth(16,58,p.z);
    p.z+=w*4.5f*smooth(19,-39,p.y);
    p.z-=w*rear*12.8f;
    p.z-=5.f*w*smooth(30,83,p.z)*smooth(-34,-69,p.y);
    p.y-=w*4.6f*spot(p.x-22,p.y+54,55,29)*smooth(28,82,p.z);
    p.y+=w*3.6f*spot(p.x-52,p.y+15,20,43)*smooth(15,65,p.z);
    p.x*=1-.041f*w*smooth(-17,-70,p.y);
    F frontWave=spot(p.x-7,p.y+46,56,31)*smooth(24,89,p.z);
    p.x-=6.7f*frontWave*w;
    p.z-=2.2f*frontWave*w;
    p.y-=3.5f*w*smooth(-18,-102,p.y);
    p.y+=w*2.8f*spot(p.x-20,p.y+45,54,36)*smooth(26,60,p.z);
    p.z-=w*5.f*spot(p.x-16,p.y+91,64,24);
    p.x*=1-.016f*w;
    return p;
  }
  F lower=smooth(32,93,p.y)*smooth(16,65,p.z);
  F tip=spot(p.x,p.y-30,12,14)*smooth(75,101,p.z);
  F ridge=spot(p.x,p.y-8,11,22)*smooth(63,94,p.z);
  p.z-=w*(4.6f*tip+.8f*ridge+5.1f*lower);
  F cheek=spot(p.x-37,p.y-33,24,28)*smooth(9,54,p.z);
  p.z+=3.f*w*cheek;
  p.x+=2.8f*w*cheek;
  p.y-=w*(7.6f*lower+.6f*tip);
  p.y-=3.0f*w*smooth(21,68,p.z)*spot(p.x,p.y-5,62,40);
  p.y-=w*spot(p.x-57,p.y-18,27,38)*4.f;
  p.z-=w*4.3f*spot(p.x-60,p.y-22,19,29);
  p.y+=w*11.55f*spot(p.x-34,p.y-74,28,23)*smooth(72,25,p.z);
  p.y+=w*5.7f*spot(p.x-44,p.y-69,30,26)*smooth(67,28,p.z);
  p.z+=w*.7f*spot(p.x,p.y-94,36,23)*smooth(28,78,p.z);
  p.x*=1+.028f*w*lower;
  float facing=smooth(417,423,f)*smooth(439,429,f);
  p.x*=1-.133f*facing*smooth(2,75,p.y);
  p.z-=2.8f*lower*w;
  p.y+=2.1f*w*spot(p.x-30,p.y-90,23,15);
  p.y+=4.7f*w*spot(p.x-34,p.y-75,34,30)*smooth(72,29,p.z);
  p.y-=1.2f*w*spot(p.x-24,p.y-29,50,27);
  p.z+=w*1.45f*spot(p.x+1,p.y-29,12,17);
  p.z-=w*1.f*spot(p.x-18,p.y-65,17,14);
  p.y+=2.6f*facing*spot(p.x-5,p.y+5,65,26);
  return p;
}

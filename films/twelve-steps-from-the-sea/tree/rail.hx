#pragma once
#include "holding.hx"
// Resolve the shell insert, both supporting hands and the far side of Mei's
// shoulder in a single lens. The same horizon, wall and motion carry the cut.
inline Camera closingCamera(int w,int h,float q){
 Held a(q);
 constexpr float rad=PI/180;
 auto rear=[&](){
  float t=sat(q/14.95833333f);
  float u=1-powf(1-sat(t/.691f),1.71f);
  V eye=mix(V{1.381f,1.412f,-3.564f},V{.382f,1.413f,-7.197f},u);
  V at=mix(V{.041f,1.165f,.834f},V{.245f,1.307f,.739f},u);
  return Camera(w,h,eye,at,55.1f,0,mix(8.535f,1.753f,ss(.25f,.543f,t)));
 };
 if(q>=5.65f)return rear();
 float f=sat((q+7.5f)/(179.f/24));
 float u=ss(-.1f,1.15f,f);
 V at=a.p(-4+5*u,3.7f-2.55f*u,10.6f);
 float yaw=(9.5f-16.9f*u)*rad,tilt=(13.5f-6.5f*u)*rad;
 float distance=(243-25*u)*.001f;
 V back=a.vec(-sinf(tilt)*sinf(yaw),sinf(tilt)*cosf(yaw),cosf(tilt));
 V right=a.vec(cosf(yaw),sinf(yaw),0);
 V eye=at+back*distance;
 V focusPt=mix(a.p(-23,-1,17.7f),a.p(2,12,12),ss(0,.62f,f));
 float hAngle=2*atanf((181-25*u)*.0005f/distance)/rad;
 float roll=(-1.8f+2.5f*u)*rad;
 V fixed=rotate(right,back,roll);
 // Articulated grip insert. Hold until the light has touched both shells.
 float m=ss(-4.24f,.68f,q),move=ss(-3.99f,.58f,q);
 float open=ss(-3.79f,.711f,q);
 V reveal=a.p(-5.8f,10.1f,18);
 V off=V{-.341f,.48f,-.234f};
 V target=mix(at,reveal,move);
 V camera=mix(eye,at+off,m);
 camera=camera-X*(.039f*sin(PI*m));
 float lens=mix(hAngle,37.4f,open);
 float blur=mix(1000*distance*(.84f-.4f*u)*.34f,15.6f,m);
 // The shoulder enters as foreground, then the lens picks up her nape.
 if(q>-.57f){
  constexpr float tm[]={-.57f,.43f,1.44f,2.32f,3.69f,5.65f,6.65f};
  const V eyes[]={V{-.305f,.446f,-.205f},V{-.389f,.539f,-.318f},V{-.634f,.775f,-.753f},V{-.736f,.88f,-1.618f},V{-.268f,.754f,-3.54f},rear().e-a.origin,rear().e-a.origin+V{-.061f,0,-.231f}};
  const V aims[]={V{-.019f,.022f,-.019f},V{-.033f,.043f,-.051f},V{-.062f,.131f,-.149f},V{-.078f,.241f,-.246f},V{-.047f,.292f,-.318f},rear().e+rear().f*rear().focus-a.origin,rear().e+rear().f*rear().focus-a.origin};
  float begin=ss(-.57f,.24f,q);
  auto rearPoint=rear().e+rear().f*rear().focus;
  camera=mix(camera,a.origin+rail(q,tm,eyes),begin);
  target=mix(target,a.origin+rail(q,tm,aims),begin);
  lens=mix(lens,55.1f,ss(.37f,4.301f,q));
  blur=mix(blur,rear().blur,ss(.31f,3.58f,q));
  float gate=ss(3.42f,5.65f,q);
  camera=mix(camera,rear().e,gate);target=mix(target,rearPoint,gate);
 }
 Camera c(w,h,camera,target,lens,0,blur);
 // Parallel-transport the horizontal through the high-angle part of the move.
 V lateral=mix(fixed,c.r,ss(-3.531f,2.229f,q));
 c.r=unit(lateral-c.f*dot(c.f,lateral));c.u=unit(cross(c.f,c.r));
 V follow=mix(focusPt,a.head.h,ss(.69f,2.49f,q));
 c.focus=mix(dot(follow-camera,c.f),c.focus,ss(2.03f,4.21f,q));
 return c;
}

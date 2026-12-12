#pragma once
#include "geometry.hx"

// The last insert and the first view of the wall share one clock and one pose.
// Seconds are relative to the old cut. World units are metres. The confectionery
// tin retains its own millimetre coordinates throughout the change of lens.
struct Held {
 float sec,breath,settle,look,pitch,yaw,lean,turn,heat;
 V pelvis,across,forward,up,neck;
 struct Head {V neck,x,y,z,h;};
 Head head;
 V origin,tx,ty,tz;
 Held(float seconds):sec(seconds) {
  float q=seconds;
  settle=ss(-1.06f,1.86f,q);
  look=ss(.87f,3.44f,q);
  heat=ss(-5.67f,-.64f,q)*(1-ss(.51f,3.47f,q));
  breath=.00232f*sinf(1.45f*q+.793f)+.00091f*sinf(2.13f*q)+.0047f*pulse((q-1.33f)*2.1f)-.0027f*pulse((q-2.69f)*1.63f);
  turn=ss(-.12f,2.79f,q);
  pitch=.081f+.037f*(1-look)-breath;
  yaw=-.073f-.097f*(1-turn)+.008f*sinf(.761f*q);
  lean=.016f+.043f*turn+.0032f*sinf(1.62f*q);
  // A final breath brings her head over the child's eyeline. The pelvis
  // stays fixed to the stone. The shift at her neck is just under a centimetre.
  lean-=.0223f*ss(4.22f,5.95f,q);
  pelvis={.175f,.664f,1.031f};
  across=orient(X,yaw);forward=orient(Z,yaw);
  up=unit(Y+forward*pitch+across*lean);
  neck=torso(0,.475f-.0124f*look,.008f);
  V right=orient(X,yaw-.055f+.029f*sinf(.68f*q)),front=orient(Z,yaw-.055f+.029f*sinf(.68f*q));
  float nod=.157f+.635f*(1-look)+.013f*sinf(1.72f*q)+.03f*pulse((q-.787f)/.447f);
  V axis=unit(Y*cosf(nod)+front*sinf(nod)+right*(.023f-.061f*(1-look)));
  right=unit(cross(axis,front));front=unit(cross(right,axis));
  head={neck,right,axis,front,neck+axis*.15f+front*.016f};
  // Her palms cradle the tin under the base. She exhales and lets its weight
  // settle onto her coat. A small turn of the wrists precedes the head lift.
  float a=yaw-.046f+.031f*settle+.007f*sinf(1.976f*q+.71f);
  float incline=.177f-.108f*settle+.011f*sinf(1.431f*q)+.023f*pulse((q+.535f)/.662f);
  float roll=-.027f+.018f*settle+.007f*sinf(2.053f*q+.8f);
  V f=orient(Z,a),x=orient(X,a);
  ty=-f*cosf(incline)-Y*sinf(incline);
  tx=rotate(x,ty,roll);tz=unit(cross(tx,ty));
  origin=pelvis+forward*(.441f-.083f*settle+.00123f*sinf(1.9f*q))
         +across*(.014f-.022f*settle+.002f*sinf(1.69f*q))
         +Y*(.29f-.081f*settle+breath*.692f+.00077f*sinf(q*5.27f));
 }
 V torso(float x,float y,float z)const{
  float r=ss(.125f,.46f,y);
  return pelvis+across*x+up*y+forward*(z+.017f*sq(y/.5f))
       +(Y-forward*.52f)*(breath*r);
 }
 V p(float x,float y,float z)const{return origin+vec(x,y,z)*.001f;}
 V vec(float x,float y,float z)const{return tx*x+ty*y+tz*z;}
 V at(V a)const{return p(a.x,a.y,a.z);}
 V local(V a)const{V q=(a-origin)*1000;return {dot(q,tx),dot(q,ty),dot(q,tz)};}
 V wrist(float side)const{return p(side*104.3f,74.3f,-4.6f);}
};

// A C1 cubic for rails with unequal timing. Slopes account for brake points
// where a grip settles, and avoid overshoot when two adjacent keys are flat.
template<class T,size_t N> T rail(float q,const float (&tm)[N],const T (&v)[N]){
 if(q<=tm[0])return v[0];if(q>=tm[N-1])return v[N-1];
 int j=1;while(q>tm[j])j++;
 int i=j-1;float d=tm[j]-tm[i],u=(q-tm[i])/d;
 auto slope=[&](int k){
  if(k==0||k==N-1)return T{};
  auto a=(v[k]-v[k-1])/(tm[k]-tm[k-1]);
  auto b=(v[k+1]-v[k])/(tm[k+1]-tm[k]);
  return (a*(tm[k+1]-tm[k])+b*(tm[k]-tm[k-1]))/(tm[k+1]-tm[k-1]);
 };
 return v[i]*(1-s(u))+v[j]*s(u)+
       (slope(i)*sq(1-u)*u-slope(j)*(1-u)*u*u)*d;
}

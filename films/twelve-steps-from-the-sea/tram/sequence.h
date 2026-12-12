#pragma once
#include "render.h"
#include "set.h"
#include "letters.h"
inline constexpr float run=11.0f,speed=4.43f;
inline bool past,closeup,seatedView;
inline float timeS,transition,cameraX;
inline int tramFirst=-1;
inline V sunDir=unit(V(.81f,.42f,.535f));
inline const M wood{V(.202,.093,.026),WOOD}, plaster{V(.71,.633,.464),PLASTER}, cream{V(.783,.722,.55),PAINT};
inline float sunFactor(V p,V n);
struct Signature {V o,u,v,bg,ink;bool powered;float rim;int style;vector<int> gs;};
extern vector<Signature> panels;
void sign(Set&,V center,V U,V D,const char* han,V base,V ink,int style=0,bool powered=false,float rim=0);
V readSign(int index,V p,float& glow);
void streetScene(Set&);
void era(Set&);
void catenary(Set&);
void otherTram(Set&);
void scooter(Set&,V,float,int);
void crate(Set&,V,int);
Pose camera(float sec);
void shoot(Set&,const Lens&,const Lens&,vector<unsigned char>&);
void optics(Frame&,const Lens&,const Lens&,vector<unsigned char>&,const vector<Luminaire>&);
void balconies(Set&,float,float,float,int,int);
void towers(Set&);
void trade(Set&,float l,float r,float z,int seed,int kind);
void shopScreen(Set&,V p,float w,float h,int id,bool bright);
void doubleSign(Set&,V centre,float w,float h,int seed,const char* str,const char* english,V col,int type);
void planeTree(Set&,V p,float radius,int seed);
void bird(Set&,V p,float scale,float phase);
inline float ramp(float t,float a,float b){return ss(a,b,t);}
// The portrait camera was rehearsed against its own carriage clock. Hold
// that sway and light timing, but move over the preceding stretch of track.
inline float routeTime(float cameraTime){return seatedView?cameraTime-2.63f:cameraTime;}
inline float headX(float t){return -24.5f+routeTime(t)*speed;}
inline float windowX(float t){return .029f*sinf(1.41f*t-.61f)+.011f*sinf(3.16f*t)+.259f*ss(1.52,5.11,t)+.044f*ss(7.46,10.96,t);}
inline float windowY(float t){return .009f*sinf(2.76f*t+.363f)+.005f*sinf(4.79f*t);}
void sameWindow(Set&);
void survivingCornice(Set&);
void washingLine(Set&,V,float,int,int);
inline int vehicleStart=-1,vehicleEnd=-1;
void taxi(Set&);
void furnish(Set&,V,float,int);
void cinema(Set&,V,float);

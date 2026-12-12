#pragma once
#include "geometry.hx"
struct People {
 Geometry&g;float sec;
 Mat dark{CLOTH,0x242126},skin{SKIN,0x9c7059},coat{COAT,0x284b4b},mail{SHIRT,0xddd7c4},gold{CLOTH,0xebe1bd},hair{HAIR,0x171616},silver{HAIR,0xa4a29d},bow{CLOTH,0xe32617},thread{CLOTH,0x373134};
 struct Ring{V p;float w,d;}; // custom rolled fabric camera-rear
 void loft(const vector<Ring>& body,Mat m,float folds,float seed,int k=30,V x=X,V z=Z,int steps=3,bool axial=false) {
  vector<Ring> rings;
  for(int j=0;j<body.size()-1;j++){
   auto &a=body[j],&b=body[j+1];
   for(int i=0;i<steps;i++){
    float f=i/float(steps);
    rings.push_back({mix(a.p,b.p,f),mix(a.w,b.w,f),mix(a.d,b.d,f)});
   }
  }
  rings.push_back(body.back());
  vector<Vert> last(k+1);int n=rings.size();
  for(int i=0;i<n;i++){
   auto &c=rings[i],&b=rings[max(0,i-1)],&d=rings[min(n-1,i+1)];
   float u=i/float(n-1),q=max(.0001f,(d.p-b.p).len());
   V dz=unit(d.p-b.p);
   V cx=x,cz=z;
   if(axial){
    cx=unit(x-dz*dot(x,dz));cz=unit(cross(cx,dz));
    if(dot(cz,z)<0)cz=-cz;
   }
   Vert old,prev;
   for(int j=0;j<=k;j++){
    float a=j*TAU/k;float v=cosf(a),w=sinf(a),area=1.07f-.27f*ss(.67f,1,u);
    float fl=folds*area*(.6f*sinf(a*10+seed+u*5)+.32f*sinf(a*19+seed+u*8)+.37f*sinf(a*3+seed+u*22)+.27f*N(u*7,5*v+seed));
    V p=c.p+cx*(v*c.w*(1+fl))+cz*(w*c.d*(1+fl*1.56f));
    V normal=unit(cx*(v*c.d)+cz*(w*c.w))-dz*((v*v*(d.w-b.w)+w*w*(d.d-b.d))/q);
    normal+=(cx*(-w)+cz*v)*(folds*(3.9f*cosf(a*10+seed+u*5)+4.5f*cosf(a*19+seed+u*8)))+dz*(folds*1.25f*sinf(a*3+seed+22*u));
    Vert vtx{p,unit(normal),{j/float(k),u}};
    if(i&&j)g.quad(old,last[j],vtx,prev,m);old=last[j];last[j]=vtx;prev=vtx;
   }
  }
 }
 #include "face.hx"
 struct HeadFrame {
  V neck,x,y,z,h;
  HeadFrame(V at,float yaw,float lean,float pitch):neck(at){
   x=orient(X,yaw);z=orient(Z,yaw);
   y=unit(Y+x*lean+z*pitch);x=unit(cross(y,z));z=unit(cross(x,y));
   h=neck+y*.15f+z*.016f;
  }
 };
 void humanHead(const HeadFrame&head){
  V neck=head.neck,x=head.x,y=head.y,z=head.z;
  auto p=[&](float a,float b,float c){return neck+x*a+y*b+z*c;};
  g.ell(p(0,.039f,0),{.053f,.099f,.053f},skin,16,x,y,z);
  profile(neck,x,y,z);
  // A dark underlayer inside the fibres seals the scalp and contributes
  // to the shadow on the collar. Its contour stays within the comb paths.
  g.ell(head.h+y*.005f-z*.012f,{.069f,.091f,.076f},{HAIR,0x423c36,17},34,x,y,z);
  for(float dir:{-1.f,1.f}){
   g.ell(p(dir*.075f,.118f,.017f),{.0095f,.028f,.016f},skin,15,x,y,z);
   g.ell(p(dir*.075f,.134f,.011f),{.0105f,.02f,.016f},skin,11,x,y,z);
   g.ell(p(dir*.084f,.101f,.014f),{.0026f,.0029f,.0028f},{METAL,0xb78046},9,x,y,z);
  }
  for(float side:{-1.f,1.f}){
   V a=p(side*.081f,.135f,-.008f),b=p(side*.073f,.139f,.111f);
   g.stick(a,b,.0019f,Mat(METAL,0x69513a),6);
   V prev=b;
   for(int k=0;k<=18;k++){
    float theta=k*TAU/18;
    V q=p(side*(.042f+.031f*cosf(theta)),.132f+.021f*sinf(theta),.111f);
    if(k)g.stick(prev,q,.00142f,Mat(METAL,0x5d3928),5);prev=q;
   }
  }
  g.curve(p(-.012f,.135f,.111f),p(-.008f,.145f,.118f),p(.008f,.145f,.118f),p(.012f,.135f,.111f),.0012f,.0012f,{METAL,0x75553c},9,4,0);
 }
 #include "umbrella.hx"
 #include "gait.hx"
};

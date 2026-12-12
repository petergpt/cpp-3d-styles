#pragma once
// Virtual second view of the runner in the lamination. It shares the
// geometry and camera of the ledge unit and reads no image or video.
#include "jeans.h"
namespace lobby {
#include "../units/descent/camera.inc"
}
namespace architecture {
#include "../units/crossing/space.hpp"
}
namespace camera {
using namespace pk;
struct Reflection {
 using Four=float __attribute__((ext_vector_type(4)));
 static void bounce(int f,Pose&p,int w,int h,unsigned char* bg){
  bool door=(f>=133&&f<=149);
  if(!door&&(f<257||f>321))return;
  architecture::Camera lens(door?257:f);
  const int W=std::min(w,1280),H=W*9/16;
  Raster g(W,H);
  // Projection of the plane at the figure's depth. The lens in the set
  // describes its normal, so the foot and hand on the far side stay in view.
  float x=ramp(f,{{257,693},{263,686},{269,677},{274,674},{281,669},{288,661},{295,653},{301,641},{305,622},{309,580},{313,524},{317,451},{321,372}});
  V n=unit({lens.ex.x,lens.ey.x,lens.ez.x});
  g.planeN=n;g.planeD=dot(V{x-800,0,architecture::focal},n);
  g.focalLength=architecture::focal;
  float left=0,right=0;
  if(door){
   // Reflect in the actual plane of the entrance, before masking the first
   // leaf behind its jamb. The moving body is in shot-local coordinates.
   auto D=lobby::TRACK[f-107];
   float yaw=D[3]*pi/180,pitch=D[4]*pi/180,roll=D[5]*pi/180;
   V N={-sinf(yaw)*cosf(roll)-cosf(yaw)*sinf(pitch)*sinf(roll),
        -cosf(yaw)*sinf(pitch)*cosf(roll)+sinf(yaw)*sinf(roll),cosf(yaw)*cosf(pitch)};
   g.focalLength=lobby::focal;g.planeN=N;
   float centre=ramp(f,{{133,484},{136,590},{138,655},{140,708},{142,750},{144,797},{147,825},{149,842}});
   float ratio=(centre-800)/g.focalLength;
   V h=p[head];float z=g.focalLength+h.z;
   V Q={(h.x-800)*z/g.focalLength,(h.y-450)*z/g.focalLength,z};
   g.planeD=dot(Q,N)+.5f*(z*ratio-Q.x)/(N.x-N.z*ratio);
   left=ramp(f,{{133,703},{136,668},{138,641},{140,612},{142,577},{144,544},{146,505},{149,448}});
   right=ramp(f,{{133,814},{136,801},{138,786},{140,767},{142,748},{144,725},{146,705},{149,676}});
  }
  Body mirror(g,p,f);mirror.render();
  auto a=action_head::at(f);
  V q=p[head];float k=a.framing.z/232.f;
  g.ell(q+Y*(13*k),X*(68*k),Y*(95*k),Z*(86*k),{137,98,90},.18f);
  g.ell(q-Y*(48*k),X*(79*k),Y*(76*k),Z*(96*k),{156,150,142},.21f);
  float factor=float(w)/W,s=1600.f/w;
  int pad=15,L=max(0,g.x0-pad),R=min(W,g.x1+pad),T=max(0,g.y0-pad),B=min(H,g.y1+pad);
  int ww=R-L,hh=B-T;if(ww<3||hh<3)return;
  vector<Four>raw(ww*hh),temp(ww*hh);
  for(int j=T;j<B;j++)for(int i=L;i<R;i++){
   auto c=g.buf[i+j*W];
   if(c.z>1.e6f)continue;
   raw[(j-T)*ww+i-L]={c.c.x,c.c.y,c.c.z,1.f};
  }
  float sigma=(2.38f+1.84f*ss(299,314,f))*(W/1600.f);
  if(door)sigma=3.8f*g.scale;
  int r=std::clamp(int(ceilf(sigma*2.83f)),2,14);
  float kernel[15],den=0;
  for(int a=0;a<=r;a++){kernel[a]=expf(-.5f*sq(a/sigma));den+=(a?2:1)*kernel[a];}
  for(int a=0;a<=r;a++)kernel[a]/=den;
  auto blur=[&](vector<Four>&u,vector<Four>&v,int stride,int jump,int count,int runs){
   for(int y=0;y<runs;y++)for(int x=0;x<count;x++){
    int i=y*jump+x*stride;auto b=u[i]*kernel[0];
    for(int a=1;a<=r;a++)b+=(u[i-min(x,a)*stride]+u[i+min(count-1-x,a)*stride])*kernel[a];
    v[i]=b;
   }
  };
  blur(raw,temp,1,ww,ww,hh);blur(temp,raw,ww,1,hh,ww);
  auto read=[&](float x,float y){x=std::clamp(x,0.f,ww-1.0001f);y=std::clamp(y,0.f,hh-1.0001f);
    int i=int(x),j=int(y);auto v=&raw[i+j*ww];x-=i;y-=j;
    return (v[0]*(1-x)+v[1]*x)*(1-y)+(v[ww]*(1-x)+v[ww+1]*x)*y;};
  float fade=ramp(f,{{257,.144f},{267,.172f},{282,.143f},{298,.084f},{308,.045f},{321,0}});
  for(int j=int(T*factor);j<min(h,int(B*factor));j++)for(int i=int(L*factor);i<min(w,int(R*factor));i++){
    float u=(i+.5f)/factor-L-.5f,v=(j+.5f)/factor-T-.5f;
    auto b=read(u,v)*.79f+read(u+4.4f*g.scale,v-1.8f*g.scale)*.21f;
    if(b.w<.009f)continue;
    if(door){
     float x=(i+.5f)*s, y=(j+.5f)*s;
     float t=(y-450)*.024f;
     float edge=ss(left-2,left+4,x-t)*ss(right-2,right-10,x-t);
     float base=ramp(f,{{133,754},{138,786},{143,805},{149,844}});
     float panel=edge*ss(base,base-6,y+.49f*(x-left))*ss(133,137,f)*ss(149,145,f);
     if(panel<.002f)continue;
     auto a=bg+(j*w+i)*3;
     for(int c=0;c<3;c++){
      // The dark reflection replaces a portion of the garden light.
      float loss=(b.w*(a[c]*.83f+10.f)-b[c]*.205f);
      float q=(.227f*ss(115,163,a[c])+.024f)*(1.f-.65f*ss(423,591,y));
      a[c]=std::clamp(a[c]+.5f-loss*q*panel,0.f,255.f);
     }
     continue;
    }
    architecture::Ray ray{lens.eye,lens.direction((i+.5f)*s,(j+.5f)*s)};
    if(ray.d.x>=-.001f)continue;
    auto pane=ray.X(architecture::glass);
    float edge=ss(0,-.03f,pane.z)*ss(0,-.013f,pane.y)*ss(-2.35f,-2.30f,pane.y);
    edge*=ss(.005f,.04f,min(abs(pane.z-architecture::nearJoint),abs(pane.z-architecture::farJoint)));
    if(edge<.005f)continue;
    auto a=bg+(j*w+i)*3;
    const float hue[]={.895f,.99f,1.058f};
    for(int c=0;c<3;c++){
     float dc=(b[c]*hue[c]+b.w*(28-a[c]));
     a[c]=std::clamp(a[c]+.5f+dc*fade*edge,0.f,255.f);
    }
  }
 }
};
}

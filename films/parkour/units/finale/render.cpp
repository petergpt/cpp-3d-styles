#include "features.hpp"
#include "silver.hpp"
#include <cstring>
namespace film {
using performance::Pose;
struct Vertex { V p,c; };
using Quad=F __attribute__((ext_vector_type(4)));
struct Pixel {V c{};F depth=-9999;};
struct Camera {
 int w,h,f,ox,oy,width,height,ss,W,H;F pixel;
 Pose pose,prev,next;
 vector<Pixel> zbuf;
 vector<Vertex> projected;
 Camera(int w,int h,int f):w(w),h(h),f(f),pixel(w/1600.f),pose(f),prev(f==0||f==516?f:f-1),next(f==106||f==553?f:f+1){
  if(auto a=getenv("PK_HEAD_TURN")){pose.yaw+=atof(a);pose.basis();prev=next=pose;}
  int radius=ceilf((pose.scale*161+13+(f>=89&&f<=106?52:5))*pixel);
  ox=clamp(int(pose.x*pixel)-radius,0,w);oy=clamp(int(pose.y*pixel)-radius,0,h);
  width=clamp(int(pose.x*pixel)+radius,ox,w)-ox;height=clamp(int(pose.y*pixel)+radius,oy,h)-oy;
  ss=(pose.scale*pixel>1.6f?2:pose.scale*pixel>.74f?2:3);
  W=width*ss;H=height*ss;zbuf.resize(W*H);
 }
 V light(const Node&a, V p, V n)const{
  bool last=f>515;
  V k=last ? V{-.84f,-.51f,.27f}:V{.818f,-.40f,.412f};
  V c=a.albedo;
  F lit=n.dot(k),glance=powf(sat(1-n.z),3.5f);
  F spec=powf(sat(n.dot((k+V{0,0,1}).unit())),a.flexibility>.5f?8:15);
  if(a.flexibility>.5f){
   if(last)c=c*V{.86f,.926f,.97f};
   F warm=.924f+.127f*lit-.056f*n.y;
   return c*warm+gray(a.spec*spec);
  }
  V global=pose.rotate(V{a.p.x*1.21f,a.p.y*.6f,a.p.z-22}.unit());
  F diffuse=.631f*lit+.369f*global.dot(k);
  F key=(diffuse-.24f)*(last?.29f:.312f);
  F soft=(1+(last?.625f:.89f)*key-.036f*global.y);
  F contour=(.082f*smooth(58,88,p.x)*smooth(-1,25,p.y)+.032f)*glance;
  F neck=smooth(82,115,a.p.y);
  F skylight=smooth(0.f,65.f,p.x)*smooth(-49.f,8.f,a.p.y);
  F finish=(soft+contour)*(1-.052f*neck)*silverShadow(a.p);
  if(last){
   c=c*V{1.013f,1.012f,1.014f};
   finish*=1.018f+.037f*smooth(20,-61,p.y);
  }else{
   c+=V{1.f,2.f,2.f}*skylight;
   c+=V{-1,2.2f,3.8f}*smooth(0,-58,p.x);
  }
  // Soft return from the courtyard at the left of the lens.
  finish*=1-.057f*spot(p.x+29,p.y,33,63)+.02f*spot(p.x-44,p.y+6,38,40);
  if(a.p.z>29.f){
   c+=V{11.f,9.f,11.f}*glance;
   c+=V{1,1.1f,1.1f}*(spec*.57f+3.f)*smooth(-6,39,p.x);
  }
  finish+=.014f*smooth(29,57,a.p.y);
  // Broad window at camera left breaks up the heavy side shadow.
  if(!last){
   finish+=.056f*smooth(-31,-61,p.x)+.017f*spot(p.x+13,p.y-26,37,33);
   finish-=.061f*spot(a.p.x-37,a.p.y-31,24,38);
   finish+=.047f*spot(a.p.x+32,a.p.y-7,33,25);
   finish-=.036f*spot(a.p.x+9,a.p.y-32,24,27);
   finish-=.025f*spot(p.x-18,p.y+50,29,41);
  }else {
   finish+=.089f*spot(p.x,p.y-14,60,48);
   finish+=.039f*spot(a.p.x,a.p.y-81,48,27);
   finish-=.038f*spot(p.x-12,p.y-42,23,22);
   finish+=.042f*spot(a.p.x-41,a.p.y-9,15,27);
   finish+=.04f*spot(a.p.x-6,a.p.y+28,43,20);
   finish-=.031f*spot(p.x+18,p.y+51,39,16);
  }
  if(a.p.z>37.f){
   finish+=.036f*spot(a.p.x+19,a.p.y-51,14,23);
   finish-=.047f*spot(a.p.x-37,a.p.y-13,19,38);
   finish+=.017f*spot(a.p.x-15,a.p.y-11,11,17);
   finish-=.024f*spot(a.p.x+2,a.p.y-67,27,19);
  }
  // Skin attenuates blue more than red as the light travels under it.
  // Use a wider diffuse lobe in red, leaving a cool, fine specular lobe.
  F subsurface=smooth(23,52,a.p.z);
  F bounce=global.dot(k)-lit;
  c+=V{6.4f,2.9f,.71f}*(subsurface*bounce);
  F front=smooth(31,67,a.p.z);
  F turn=smooth(-4,-21,pose.yaw);
  F eyeY=a.p.y;
  c+=V{1.1f,1.5f,1.94f}*front;
  if(!last){
    finish+=front*(.16f*turn*spot(a.p.x+11,eyeY-12,4.3f,23.1f)
           +.051f*spot(a.p.x+9,eyeY-29,5.36f,10.2f) - .034f*spot(a.p.x-11.4f,eyeY-30.4f,5.2f,4.1f));
    finish-=front*.046f*spot(abs(a.p.x)-51,eyeY+2,6.51f,31);
    finish-=.096f*front*spot(a.p.x-27.6f,eyeY+63,22,13);
    finish-=.029f*front*spot(a.p.x+17.4f,eyeY+31,17,18);
    finish+=.021f*front*spot(a.p.x+13,eyeY-62,34,28);
    finish+=.068f*front*spot(a.p.x-44,eyeY-5,16,26);
    finish-=.043f*spot(a.p.x-55,eyeY-20,11,21);
    finish+=.063f*spot(a.p.x-72,eyeY-27,17,16);
  } else {
    finish-=.043f*spot(a.p.x-12,eyeY-23,45,63);
    finish-=.066f*front*spot(a.p.x+4,eyeY-76,45,14);
    finish+=.081f*front*spot(a.p.x+39,eyeY-5,21,32);
    finish-=.046f*spot(a.p.x+25,eyeY-61,64,31);
  }
  if(!last){
   // Large overhead glazing. At a grazing angle the narrow highlight
   // travels from bridge to cheek as he rotates toward the right.
   F side=abs(a.p.x),bridge=spot(a.p.x+.4f,a.p.y-22,10.7f,24);
   finish+=.015f*front*bridge-.046f*front*spot(a.p.x-41,eyeY-19,21,18);
   finish-=.074f*front*spot(a.p.x+2,eyeY-34,14,12);
   finish+=.049f*front*spot(a.p.x-9,eyeY-54,17,15);
   finish+=.033f*front*spot(abs(a.p.x)-24,eyeY-3,14,12);
   c+=V{2.31f,2.65f,2.71f}*front*spot(a.p.x-5,a.p.y-37,43,24);
   finish-=.029f*front*spot(side-30,eyeY+6,18,11);
   finish-=.043f*spot(a.p.x-14,eyeY-71,27,13);
   finish+=.066f*front*spot(a.p.x-29,eyeY-47,19,20);
   finish+=.031f*spot(a.p.x+36,eyeY-62,23,32);
   finish+=turn*(.071f*spot(a.p.x+50,eyeY-18,28,48)-.021f*spot(a.p.x-20,eyeY-6,21,62));
   c+=V{.8f,.6f,1.1f}*smooth(8,43,a.p.y);
  }else{
   // Skylight on the return to the stage is broad enough to light
   // both cheeks. The key catches the tip of the chin from the side.
   finish+=.058f*spot(a.p.x-39,a.p.y-31,29,42);
   finish-=.073f*spot(a.p.x+31,a.p.y-29,18,21);
   finish+=.045f*spot(a.p.x-4,a.p.y-44,39,21);
   finish-=.031f*front*spot(a.p.x,a.p.y-82,21,11);
   finish+=front*(.092f*spot(a.p.x+1,a.p.y-66,42,26)+.073f*spot(abs(a.p.x)-28,a.p.y,19,17));
   c+=V{1.18f,3.81f,4.38f};
  }
  V output=c*finish+gray(spec*a.spec*.79f);
  if(f<94 && a.material!=Hair && a.material!=Ear){
    // Cool return from glazing at left. The warm floor bounce differs
    // from the ceiling, notably on the underside of the nose and jaw.
    F x=a.p.x,y=a.p.y;
    F live=smooth(94,88,f)*smooth(15,52,a.p.z);
    F diffuse=smooth(36,118,c.y);
    F fill=spot(x-30,y-72,22,19);
    V room=V{5.8f,7.9f,8.4f}+V{8.1f,9.3f,9.3f}*n.x
          +V{9.5f,7.8f,6.6f}*n.y-V{10,14.9f,15.6f}*n.z
          +V{3.2f,11.9f,9.8f}*sq(n.x)-V{18.3f,17.1f,14.5f}*sq(n.y)
          -V{4.8f,6.5f,8.6f}*(x/55)-V{6.9f,5.2f,3.6f}*(y/85);
    room+=V{1.8f,2.1f,2.3f}*(-pose.yaw-12.f)/12.f;
    // Soft occlusion of the brow directly under the overhanging lock.
    room=room-V{12,10,8}*spot(x-32-.45f*(y+60),y+59,11.2f,16.2f)
             -V{8,8,7}*spot(x-24-.39f*(y+58),y+61,11.4f,13.8f);
    room+=V{9,6,7}*spot(x+24,y+52,19,14);
    room+=V{2,0,-1}*spot(x,y+37,26,19)+V{18.4f,15.6f,11.8f}*fill;
    room=room-(V{23,19,18}*spot(x+36,y-16,22,24)+V{6.7f,-2.1f,-3}*spot(x-38,y-21,18,18));
    room+=V{17,8,6}*spot(x,y-10,12,15);
    room=room-(V{32,15,14}*spot(x+4.6f,y-34,14,10.78f)+V{13,6,5}*spot(x-.5f,y-39,9,4));
    room+=V{8,7,7}*spot(x+37,y-75,21,15)-V{6,8,6}*spot(x,y-85,20,13);
    room+=V{5,9,12}*spot(x-32,y-1,20,13);
    room+=V{16,9,9}*spot(x+4,y-61,30,13);
    room+=V{7,5,6}*spot(x+9,y-45,16,14);
    // A broad flag shades the projecting zygoma. The white floor
    // continues onto the angle of the lower jaw.
    room=room-V{22.1f,12.3f,10.1f}*spot(x-37,y-33,19,27)
             -V{6.2f,6.8f,7.8f}*spot(x+36,y-29,20,32)
             -V{6,5,2}*spot(x,y-12,11,17);
    room+=V{9,7,6}*spot(x-42,y-76,18,15);
    room+=V{6.2f,7.8f,6.7f}*spot(x+50,y+10,14,27);
    room+=V{10.6f,7.4f,5}*spot(x-55,y+5,12,24);
    room+=V{4.6f,5.3f,5.1f}*spot(x+12,y-35,7.9f,9.6f);
    room+=V{11.2f,6.4f,5.4f}*spot(x-19,y+5,10.5f,14.9f);
    room+=V{12,10,10}*spot(x-8,y-4,6.3f,13.1f);
    room=room-V{24,21,17}*spot(x-4.f,y+19,3.83f,12.f);
    room+=V{14,7,4}*spot(x+.28f,y+17,2.75f,9.7f);
    room+=V{6,5,4}*spot(x-30,y+5,19,19);
    room+=V{12,10,8}*spot(x+34,y+8,22,15);
    room+=V{6,3,5}*spot(x-4,y-24,12,16);
    room=room-V{7,5,5}*spot(x+15,y-43,23,33);
    output+=room*(live*diffuse*.92f);
    F nose=spot(x+1.15f,y-31,11.8f,11.2f);
    output+=V{2.3f,1.5f,1.1f}*(nose*live);
    output+=V{9.8f,7.1f,6.4f}*(spot(x-5,y-40,9,4.1f)*live);
    // Soft wrap at the distal nostril and the high edge of the bridge.
    F wing=spot(x+16.2f,y-30.2f,5.38f,8.32f);
    output+=V{40.9f,37.2f,34.9f}*(wing*live);
    output+=V{3,2,1}*spot(x-46,y-44,23,34)*live;
    output+=V{7.9f,9.1f,8.8f}*spot(x+49,y-42,15,37)*live;
    output+=V{5.4f,4.9f,3.4f}*spot(x+3,y-89,22,9)*live;
    output+=V{6,4,5}*spot(x-16,y-33,7.1f,5.4f)*live;
    output=output-V{3.8f,1.2f,.6f}*spot(x+3,y-33.9f,10,6)*live;
    output=output-V{5,6,5}*spot(x+6,y-72,19,9)*live;
    output+=V{6,4,6}*spot(x-17,y-46,9,12)*live;
    output+=V{8,6,5}*spot(x-7,y-75,23,12)*live;
    output=output-V{6,3,3}*spot(x-15,y-34,6,3)*live;
    output=output-V{4.5f,5.7f,4.3f}*(spot(x,y-82,21,14)*live);
    output+=V{7.1f,6.1f,6.9f}*live*spot(x-56,y-43,17,25);
    output=output-V{14.1f,11.7f,12.3f}*live*spot(x-11,y-29,6.4f,5.8f);
    output+=V{6.1f,5.5f,3.7f}*(live*spot(x-13,y-37,12,6.4f));
    // Scatter in the thin skin over the upper lip softens the cast
    // shadow. Likewise under the brow, but not on the cornea itself.
    if(a.material==Skin){
      F eye=spot(abs(x)-29,y+1,21,16);
      F labial=spot(x+.52f,y-44.2f,6.36f,6.11f);
      F bridge=spot(x-.4f,y+18,6.31f,14.9f);
      F roll=spot(abs(x)-15,y-29.6f,6.33f,5.4f);
      V neutral=mix(V{111,76,63},V{163,114,89},smooth(-22,29,x));
      output=mix(output,neutral,live*(.094f*eye+.46f*labial+.53f*bridge+.27f*roll));
      output+=V{8,7,8}*(live*spot(x-16,y-33.8f,5.76f,5.22f));
      output+=V{4,1,1}*(live*spot(x-1.6f,y-31.1f,9,9.1f));
      output=output-V{3,6,4}*(live*spot(x-1.4f,y-37.1f,11,5.2f));
      output=output-V{2.2f,3.2f,3.2f}*(live*spot(x-21,y-8,27,20));
      output+=V{5.8f,2.6f,2.9f}*(live*spot(x+1,y-28,5.3f,7.1f));
      output+=V{9.3f,6.7f,5.4f}*(live*spot(x+4,y-41,8.4f,5.7f));
    }
    // The lit side of the face has a second, broad return. Unlike a
    // point highlight its width is measured in centimetres on the skin.
    output+=V{3,3,4}*(live*(spot(x-51,y-9,18,26)+spot(x+50,y-47,17,40)));
  }
  return output;
 }
 void raster(const Vertex &p,const Vertex &q,const Vertex &r){
  V A=q.p-p.p,B=r.p-p.p;F det=A.x*B.y-A.y*B.x;
  if(abs(det)<1e-6f)return;
  F s=1/det;
  int l=max(0,int(ceilf(min(p.p.x,min(q.p.x,r.p.x))))),u=min(W-1,int(floorf(max(p.p.x,max(q.p.x,r.p.x)))));
  int t=max(0,int(ceilf(min(p.p.y,min(q.p.y,r.p.y))))),b=min(H-1,int(floorf(max(p.p.y,max(q.p.y,r.p.y)))));
  if(l>u||t>b)return;
  F du=B.y*s,dv=-A.y*s;
  for(int j=t;j<=b;j++){
   F a=((l-p.p.x)*B.y-(j-p.p.y)*B.x)*s;
   F v=(A.x*(j-p.p.y)-A.y*(l-p.p.x))*s;
   Pixel* row=zbuf.data()+j*W;
   for(int i=l;i<=u;++i,a+=du,v+=dv){
    if(a<-.00025f||v<-.00025f||a+v>1.00025f)continue;
    F depth=p.p.z+A.z*a+B.z*v;
    if(depth<=row[i].depth)continue;
    row[i].depth=depth;
    row[i].c=p.c+(q.c-p.c)*a+(r.c-p.c)*v;
   }
  }
 }
 void draw(const Mesh&mesh){
  projected.resize(mesh.v.size());
  int j=0;
  for(auto&v:mesh.v){
   V a=pose.rotate(v.p),n=pose.rotate(v.n);
   V q=pose.screen(v.p);q.x=(q.x*pixel-ox)*ss-.5f;q.y=(q.y*pixel-oy)*ss-.5f;
   projected[j++]={q,light(v,a,n)};
  }
  for(const Tri&t:mesh.tri)raster(projected[t.i],projected[t.j],projected[t.k]);
 }
 void resolve(vector<unsigned char>&frame){
  if(width<2||height<2)return;
  // A short-range, paired horizon integral gives the upper lids, nasal
  // wings, lip and tangled sideburns soft occlusion. Opposite samples
  // cancel on a plane, including the steeply sloping side of the cheek.
  struct Tap{int off;F radius;}; vector<Tap> taps; int pad=0;
  const F mm=ss*pixel*pose.scale;
  for(int i=0;i<18;i++){
   F r=1.95f+15.9f*sq((i+.55f)/18),a=i*2.3999632f;
   int x=lroundf(mm*r*cosf(a)),y=lroundf(mm*r*sinf(a));
   pad=max(pad,max(abs(x),abs(y)));taps.push_back({y*W+x,r});
  }
  auto contact=[&](int x,int y,F z){
   if(x<pad||x>=W-pad||y<pad||y>=H-pad)return 0.f;
   const Pixel*c=&zbuf[y*W+x];F dose=0;
   for(auto t:taps){
    F a=c[t.off].depth-z,b=c[-t.off].depth-z;
    F j=t.radius*.29f;
    if(min(a,b)<-34||a+b<=j)continue;
    F u=a/(t.radius+abs(a)),v=b/(t.radius+abs(b));
    dose+=max(0.f,u+v-.13f)*smooth(38,23,max(a,b));
   }
   return min(.23f,dose*(.414f/taps.size()));
  };
  vector<Quad> a(width*height),b(width*height);
  for(int y=0;y<height;y++)for(int x=0;x<width;x++){
   Quad sum={};
   for(int dy=0;dy<ss;dy++)for(int dx=0;dx<ss;dx++){
    auto&p=zbuf[(y*ss+dy)*W+x*ss+dx];if(p.depth<=-9998)continue;
    F t=contact(x*ss+dx,y*ss+dy,p.depth); V c=p.c*V{1-t*.94f,1-t,1-t*1.015f};sum+=Quad{c.x,c.y,c.z,1.f};
   }
   a[y*width+x]=sum/(ss*ss);
  }
  auto sample=[&](F x,F y)->Quad{
   x=clamp(x,0.f,width-1.001f); y=clamp(y,0.f,height-1.001f);
   int i=x,j=y;F u=x-i,v=y-j;
   const Quad*c=a.data()+j*width+i;
   return (1-v)*(c[0]+u*(c[1]-c[0]))+v*(c[width]+u*(c[width+1]-c[width]));
  };
  // Integrate the motion of the face across the aperture. At the exit the
  // front surface crosses more of the gate than the back of the haircut.
  F span=(f==0||f==516||f==106||f==553)?1.f:.5f;
  F shutter=f<87?.43f:f<107?.56f:.45f;
  // Integrate jaw and lips relative to the skull. Upper incisors
  // remain fixed on the maxilla even through a fast lower-lip release.
  modelling::Face before(max(0,f-1),f<94),after(f+1,f<94),now(f,f<94);
  F deltaWidth=after.E.wide-before.E.wide;
  F deltaSlide=after.voice.sway-before.voice.sway;
  F deltaJaw=after.voice.jaw-before.voice.jaw;
  for(int j=0;j<height;j++)for(int i=0;i<width;i++){
   F u=((i+ox+.5f)/pixel-pose.x)/pose.scale,v=((j+oy+.5f)/pixel-pose.y)/pose.scale;
   F z=78*sqrtf(sat(1-sq(u/86.f)-sq(v/133.f)));
   V pos=V{pose.ex.dot({u,v,z}),pose.ey.dot({u,v,z}),pose.ez.dot({u,v,z})};
   V speed=(next.screen(pos)-prev.screen(pos))*(pixel*span*shutter);
   if(f>0&&f<89&&v>20&&abs(u)<94){
    // Estimate the point in the oral plane, including its parallax.
    F z0=89.f-.010f*sq(pos.x);
    F x=(u-pose.ez.x*z0-pose.ey.x*pos.y)/max(.68f,pose.ex.x);
    F y=(v-pose.ez.y*z0-pose.ex.y*x)/max(.67f,pose.ey.y);
    if(abs(x)<51.f&&y>31.f&&y<119.f){
     F a=now.top(x)+.87f,b=a+now.gap(x);
     F low=smooth(a-1.1f,b+1.1f,y);
     F left=bell(x,now.E.wide*1.22f);
     F shade=left*bell((y-(a+b)*.5f),13.f+(b-a)*.5f);
     F du=after.top(x)-before.top(x),dl=after.bottom(x)-before.bottom(x);
     F dy=shade*mix(du,dl,low)+deltaJaw*bell(y-95.f,17.3f)*bell(x,37);
     F dx=shade*(deltaSlide+x/now.E.wide*deltaWidth);
     F inlay=1.f-.82f*bell(y-a-2.f,3.21f)*smooth(1.f,5.f,now.voice.incisor);
     speed+=pose.rotate({dx,dy,0})*(pose.scale*pixel*.5f*shutter*inlay);
    }
   }
   int n=clamp(int(ceilf(speed.len()*.83f)),1,55);
   Quad q={};
   for(int k=0;k<n;k++){
    float t=(k+.5f)/n-.5f;q+=sample(i+t*speed.x,j+t*speed.y);
   }
   b[j*width+i]=q/n;
  }
  // Optical area, then straight alpha for the print camera.
  F sigma=max(.378f,pixel*(f<87?.582f:f<107?.881f:.554f));
  int r=ceilf(sigma*2.55f);vector<F> kernel(r+1);
  F sum=0;for(int i=0;i<=r;i++){kernel[i]=expf(-.5f*sq(i/sigma));sum+=kernel[i]*(i?2:1);}
  for(auto&v:kernel)v/=sum;
  for(int j=0;j<height;j++)for(int i=0;i<width;i++){
   int at=j*width+i;Quad q=b[at]*kernel[0];
   for(int k=1;k<=r;k++)q+=(b[at-min(k,i)]+b[at+min(k,width-1-i)])*kernel[k];
   a[at]=q;
  }
  for(int j=0;j<height;j++)for(int i=0;i<width;i++){
   int at=j*width+i;Quad q=a[at]*kernel[0];
   for(int k=1;k<=r;k++)q+=(a[at-min(k,j)*width]+a[at+min(k,height-1-j)*width])*kernel[k];
   if(q.w<.002f)continue;
   auto p=&frame[((oy+j)*w+ox+i)*4];for(int k=0;k<3;k++)p[k]=clamp(int(q[k]/q.w+.5f),0,255);
   p[3]=clamp(int(255*q.w+.5f),0,255);
  }
 }
};
}
int main(int argc,char**argv){
 if(argc!=5)return 2;
 int w=atoi(argv[1]),h=atoi(argv[2]),first=atoi(argv[3]),count=atoi(argv[4]);
 if(w<32||w*9!=h*16||first<0||count<1||first+count>554)return 2;
 vector<unsigned char> frame(size_t(w)*h*4);Mesh groom;silver(groom);if(first<107)addressGroom(groom);
 for(int f=first;f<first+count;f++){
  fill(frame.begin(),frame.end(),0);
  if(f<107||f>=516){
   film::Camera cam(w,h,f);
   Mesh anatomy;modelling::Face sculpt(f,f<107);sculpt.draw(anatomy);
   cam.draw(anatomy);cam.draw(groom);cam.resolve(frame);
  }
  if(fwrite(frame.data(),1,frame.size(),stdout)!=frame.size())return 3;
 }
 return 0;
}

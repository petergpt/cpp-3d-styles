#pragma once
#include "arcade.hpp"
// Interpolate along the two surveyed inclined soffits. The roof and the return
// are on different slopes; their crease is also the hand silhouette matte.
inline float roofDist(const Soffit &s,float x,float y){
 float v=y-s.y;
 float side=x-s.x-v*s.leftSlope;
 float bottom=-(v-s.tilt*(x-s.x)/(s.right-s.x));
 return min(side,bottom);
}
inline V plaster(const View &v,float x,float y,const Soffit &s,bool upper){
 float dy=y-s.y,crease=x-s.right-s.wing*(s.tilt-dy);
 float ch=x-s.x-s.jointGap-s.jointSlope*dy;
 float t=sq((x-935.f)/810.f)+sq((y-328.f)/740.f);
 float cold=smooth(300,960,x);
 if(upper&&crease<26.f) {
  // Broad daylight from the skylight and falloff toward the concrete core.
  float width=s.right-s.x;
  float u=(x-s.x-dy*s.leftSlope)/width,w=-dy/width;
  V c=V(129.4f,124,120.8f)+V(28.4f,30.6f,19.7f)*u+V(4.25f,4.86f,4.96f)*w
      -V(10.5f,14,12.7f)*sq(u)-V(5.88f,7.4f,8.2f)*sq(w)+V(10.7f,13.5f,15.6f)*u*w
      +V(20.6f,23.8f,19.6f)*fall((u-.11f)/.36f)+V(2.2f,3.f,3.6f)*fall((w-.26f)/.32f)
      -V(9.8f,9.2f,9.4f)*smooth(486,61,y)-V(14.2f,10.3f,9.2f)*smooth(1100,1600,x);
  c+=V(2.f)*fall((ch+13)/30);
  c-=V(22,22,20)*line(ch,1.1f+.005f*abs(dy),.85f);
  c-=V(6.f)*line(crease,1.25f,.95f);
  c+=V(5.f)*line(crease-23,2,1.5f);
  return c;
 }
 V c=V(149,149,140)-V(8.f*t)+V(2,1,-2)*(1-cold);
 if(upper)c-=V(38.f)*fall((crease-27)/16.f)*smooth(5,63,-dy);
 return c;
}
inline V returnWall(const View &v,const Ray &r,const V &p,float sx,float sy) {
 float x=p.x,y=p.y;
 bool side=x>3.91f||r.d.z<=.001f;
 float z=0;
 if(side){ V a=r.X(3.91f); y=a.y;z=a.z;x=3.91f-.35f*z; }
 // Analytic irradiance lobes measured on the limestone. A broad window
 // source is occluded by the overhead slab and the raised handrail below.
 float X=min(3.88f,x),Y=std::clamp(y,-1.2f,.97f),u=X-1.9f;
 float rail=smooth(.2f,1.2f,X);
 V c=V(135,129,112.3f)-V(11.94f,13.69f,17.02f)*u+V(1.52f,1.53f,4.11f)*Y
       +V(6.06f,6.66f,8.09f)*sq(u)-V(1.39f,1.92f,4.49f)*fall((X-.04f)/.72f)
       +V(6.78f,5.11f,7.f)*fall((Y+.43f)/.89f)+V(4.52f,2.87f,2.78f)*(rail*fall((Y+1.03f)/.30f))
       +V(4.07f,1.56f,-1.74f)*(rail*fall((Y-1.01f)/.35f))
       -V(28.64f,28.54f,31.82f)*(rail*fall((Y-.92f)/.19f))
       -V(3.87f,6.08f,8.7f)*(rail*fall((Y-.91f)/.14f)*(X-1.8f))
       -V(31.8f,36.71f,43.03f)*bump((X-.04f)/.44f,(Y-.37f)/.37f)
       -V(13.84f,17.49f,21.55f)*bump((X-.45f)/.28f,(Y-.88f)/.23f)
       +V(17.34f,17.48f,18.78f)*bump((X-2.3f)/.85f,Y/.75f)
       +V(9.17f,10.79f,8.68f)*bump((X-3.28f)/.59f,(Y-1.03f)/.6f)
       -V(10.72f,11.53f,14.47f)*smooth(-.83f,-1.41f,Y)
       -V(4.1f)*smooth(588,888,sy)-V(4.46f,4.93f,7.35f)*smooth(1000,1600,sx)
       -V(26.17f,24.19f,26.45f)*smooth(379,4,sx);
 if(side)c+=V(5,5,4)*smooth(0,-1.8f,z)-V(2.3f)*fall(z/.073f);
 if(side)c+=V(10,11,14)*smooth(-.4f,-2.1f,z)*smooth(.28f,.93f,y);
 if(side)c-=V(10,9,8)*bump((y-.57f)/.56f,(z+1.3f)/1.8f);
 if(side)c+=V(4.f)*smooth(314,334,v.f)*smooth(-.1f,-.92f,z);
 c-=V(6.3f,5.9f,5.2f)*smooth(302,317,v.f)*smooth(225,0,sy);
 c+=V(5.1f,5.7f,5.4f)*smooth(309,321,v.f)*bump((X-2.97f)/.57f,(y-.41f)/.48f);
 c-=V(3.8f,4.1f,3.2f)*smooth(.70f,1.02f,y)*fall((X-2.87f)/1.2f);
 c-=V(21,16,11)*smooth(.83f,1.74f,y)*smooth(.47f,.1f,X);
 float seam=side?repeat(z,1.05f):repeat(x-.971f,1.f);
 c-=V(11,11,10)*line(seam,.0035f,.0047f);
 c+=V(2.5f)*line(seam+.006f,.002f,.004f);
 c-=V(5.4f,5.2f,5.f)*line(y,.003f,.006f);
 c-=V(2.5f)*fall(y/.017f);
 c-=V(3.f)*line(y-.969f,.003f,.005f);
 c+=V(1,2,2)*smooth(.68f,1.f,y);
 c+=V(1.4f,1.3f,1.f)*(noise(4.1f*x+1.2f*z,4.5f*y)-.5f);
 c+=V(1.8f,1.6f,1.4f)*(noise(1.6f*x+.75f*y,1.3f*y+z)-.5f);
 c-=V(1.25f,1.f,.75f)*line(repeat(x-.97f,1.f),.001f,.005f);
 if(x<.6f&&y<-1.94f){
  float light=-3.072f+2.27f*x-y;
  c=mix(c,V(205,201,204),edge(light,.03f));
  c=mix(c,V(179,184,173),edge(-3.923f+2.09f*max(.0f,x-.061f)-y,.02f));
  c-=V(9.f)*line(x,.006f,.006f);
 }
 return c;
}
inline V room(const View &v,const Ray &r,float x,float y,float &depth){
 const Soffit &s=v.slab;
 float b=y-s.y-s.tilt;
 bool upper=roofDist(s,x,y)>=0;
 bool wing=b>=0&&x>s.right+b*s.rightSlope;
 if(upper||wing){depth=3.05f;return plaster(v,x,y,s,upper);}
 V back=r.Z(0.f);
 if((back.x<0||r.d.z<=.001f)&&r.d.x<0){
  V side=r.X(0);
  depth=side.y<0?4.91f:side.y>.827f?7.8f:3.15f;
  if(side.y<0&&side.y>-2.35f){
   V g=r.X(glass);
   if(g.y<0&&g.y>-2.35f&&g.z<0)depth=8.9f;
  }
  V c=window(r,side,v);
  float fly=smooth(303,318,v.f);
  float glint=side.y>.74f?.28f:1.f;
  float shade=(6.7f+5.3f*smooth(400,810,y))*smooth(685,245,x);
  c-=V(1,.89f,.92f)*(shade*fly*glint);
  return c;
 }
 depth=(back.x>3.91f||r.d.z<.001f)?(3.91f-r.o.x)/r.d.x:-r.o.z/r.d.z;
 return returnWall(v,r,back,x,y);
}

struct Vertex {V p,col;};
struct Film {
 int w,h; float scale; std::vector<V> image; std::vector<float> z;
 Film(int W,int H):w(W),h(H),scale(W/1600.f),image(W*H),z(W*H,1e5f){}
 Vertex project(const Camera&c,V p,V col)const{
  V a=c.screen(p);a.x=a.x*scale-.5f;a.y=a.y*scale-.5f;
  return {a,col};
 }
 void triangle(Vertex A,Vertex B,Vertex C){
  V a=A.p,b=B.p,c=C.p;
  if(min({a.z,b.z,c.z})<.02f)return;
  int x0=max(0,(int)ceil(min({a.x,b.x,c.x}))),x1=min(w-1,(int)floor(max({a.x,b.x,c.x})));
  int y0=max(0,(int)ceil(min({a.y,b.y,c.y}))),y1=min(h-1,(int)floor(max({a.y,b.y,c.y})));
  if(x1<x0||y1<y0)return;
  V u=b-a,d=c-a;float det=u.x*d.y-u.y*d.x;
  if(abs(det)<1e-6f)return;
  float inv=1.f/det;u=u*inv;d=d*inv;
  for(int y=y0;y<=y1;y++){
   for(int x=x0;x<=x1;x++){
    float i=(x-a.x)*d.y-(y-a.y)*d.x;
    float j=(y-a.y)*u.x-(x-a.x)*u.y;
    float k=1-i-j;
    if(i<-.00002f||j<-.00002f||k<-.00002f)continue;
    float wa=k/a.z,wb=i/b.z,wc=j/c.z,zz=1.f/(wa+wb+wc);
    int n=y*w+x;
    if(zz<z[n]){z[n]=zz;image[n]=(A.col*wa+B.col*wb+C.col*wc)*zz;}
   }
  }
 }
 void quad(Vertex a,Vertex b,Vertex c,Vertex d){triangle(a,b,c);triangle(a,c,d);}
};

inline void stairs(Film &film,const View &v){
 if(v.f<269)return;
 auto P=[&](V p,V c){return film.project(v.lens,p,c);};
 // Landing and the nosings of the flight descending into the bottom of view.
 auto floor=[&](float x,float z,float bias){
  float light=131+5*fall((x-2)/1.6f)-11*fall((x-.5f)/.22f)-9*fall((x-3.63f)/.4f)-7*fall((z+.2f)/.21f);
  light+=5.9f*fall((z+.77f)/1.02f)-7.2f*smooth(-1.25f,-2.31f,z);
  light-=7.4f*bump((x-1.99f)/.17f,(z+1.96f)/.62f);
  light+=1.2f*bump((x-1.775f)/.59f,(z+1.18f)/.92f);
  light+=1.55f*(noise(x*3.2f,z*2.5f)-.5f);
  return P({x,1.812f,z},V(light+bias)-V(0,5.4f,20.2f));
 };
 for(int j=0;j<22;j++)for(int i=0;i<19;i++){
  float x=.457f+i*.173f,z=-.135f-j*.101f;
  film.quad(floor(x,z,0),floor(x+.173f,z,0),floor(x+.173f,z-.101f,0),floor(x,z-.101f,0));
 }
 for(int k=0;k<8;k++){
  float z=-2.212f-k*.224f,y=1.81f-k*.132f;
  auto T=[&](float x,float yt,float zt,float l){return P({x,yt,zt},V(137,132,119)+V(l-7.f*fall((x-.5f)/.23f)-8.f*fall((x-2.2f)/.32f)));};
  film.quad(T(.5,y,z,-3),T(2.26,y,z,-3),T(2.26,y,z-.224f,3),T(.5,y,z-.224f,3));
  for(int n=0;n<(k==0?3:0);n++){
   float a=z-.012f-n*.017f;
   film.quad(T(.5,y-.002f,a,-32),T(2.26,y-.002f,a,-32),T(2.26,y-.002f,a-.008f,-31),T(.5,y-.002f,a-.008f,-31));
  }
 }
 // Section through the two-level ribbon guard. The narrow returns catch a
 // bright edge above the soft recess, then a second shade at the floor.
 struct Section{float inset,y,l;};
 constexpr Section section[]={{-.013f,.87f,-9},{0,.835f,4},{.019f,.832f,7.4f},{.068f,.832f,5},{.082f,.844f,1.2f},{.084f,.964f,-1.5f},{.086f,.982f,-4},{.087f,.995f,-13.5f},{.105f,.999f,-11},{.13f,1.001f,1.4f},{.137f,1.02f,.2f},{.137f,1.38f,-3},{.137f,1.7f,-6},{.137f,1.762f,-7},{.137f,1.8f,-23},{.155f,1.81f,-26},{.177f,1.811f,-13},{.224f,1.8113f,-8}};
 constexpr int N=sizeof(section)/sizeof(*section);
 std::array<Vertex,N> prev,cur;
 bool has=false;
 auto strip=[&](float x,float z,float xn,float zn,float sy){
  float side=abs(xn);
  for(int i=0;i<N;i++){
   auto a=section[i];float xx=x+a.inset*xn,zz=z+a.inset*zn;
   float seam=7.f*line(repeat(x-.998f,2.025f),.009f,.013f);
   float exposure=mix(-11.1f,-3.8f,smooth(305,318,v.f));
   float d=exposure+side*(xn>0?-4.f:2.8f)-3.f*fall((x-.5f)/.39f)+2.f*fall((x-2.2f)/1.f);
   d-=10.f*smooth(-.3f,-1.9f,z)*smooth(.92f,.4f,x);
   d-=6.f*smooth(318,334,v.f)*smooth(1.85f,.47f,x);
   V c=V(149,144,130)+V(a.l+d-seam);
   if(xn>.01f)c+=V(0,1,2)*xn;
   if(i>=14&&i<=15)c-=V(15)*smooth(.1f,.96f,-xn);
   if(i<=2)c+=V(3.2f);
   if(xn>.7f&&i<4)c+=V(14.f)*smooth(-.5f,-1.65f,z);
   if(xn>.7f&&i==8)c-=V(9.f);
   if(i==9)c+=V(4.6f);
   // The stair turns out of the shaft of window light round the far bend.
   float rake=smooth(304,318,v.f);
   c+=V(9,9,8)*bump((x-3.07f)/.35f,(z+.24f)/.68f)*rake;
   c-=V(8.2f,8.2f,8.1f)*smooth(-.42f,-1.73f,z)*smooth(.1f,.96f,-xn)*rake;
   c+=V(7.f)*smooth(323,334,v.f)*smooth(.1f,.98f,-xn);
   if(i<3)c+=V(2.7f);
   if(xn<0&&i>=4&&i<=12)c+=V(5.1f,4.5f,3.4f)*smooth(-.4f,-1.6f,z);
   if(i>12&&i<16)zz+=.027f*smooth(1,.1f,side);
   if(xn>.01f){
    float taper=.042f-.067f*smooth(1,1.81f,a.y);
    taper-=.056f*smooth(-1.91f,-2.51f,z)*fall((a.y-.818f)/.24f);
    xx+=taper*xn;
   }
   if(i>=14&&i<=15)c-=V(5.7f);
   if(xn>.9f&&i>=6&&i<9)c-=V(5.f);
   if(xn>.9f&&i<=7)c+=V(3.8f,2.7f,.2f)*smooth(.52f,-1.89f,z);
   if(xn>.9f&&i>=4&&i<8)c-=V(10,7,6)*smooth(-1.91f,-2.89f,z);
   if(i==15)c+=V(7,7,5)*smooth(.04f,.9f,-zn);
   c+=V(1.3f)*(noise(3.6f*xx+zz,3.7f*zz+.6f*a.y)-.5f);
   if(i==16||i==17)c-=V(5.f)*smooth(.04f,.9f,-zn);
   cur[i]=P({xx,a.y+sy,zz},c);
  }
  if(has)for(int i=1;i<N;i++)film.quad(prev[i-1],prev[i],cur[i],cur[i-1]);
  prev=cur;has=true;
 };
 for(int j=0;j<=44;j++){
  float z=-4.38f+3.82f*j/44.f;
  strip(.477f,z,1,0,-.53f*max(0.f,-z-1.97f));
 }
 for(int j=1;j<=18;j++){
  float a=j*1.5707963f/18.f;
  strip(.847f-.37f*cos(a),-.56f+.37f*sin(a),cos(a),-sin(a),0);
 }
 for(int j=1;j<=72;j++){
  float x=.847f+(3.158f-.847f)*j/72.f;
  if(x<1 && x+.034f>=1){strip(.992f,-.19f,0,-1,0);strip(1.f,-.19f,0,-1,0);strip(1.005f,-.19f,0,-1,0);}
  if(x>3.023f && x-.034f<=3.023f){strip(3.018f,-.19f,0,-1,0);strip(3.023f,-.19f,0,-1,0);strip(3.03f,-.19f,0,-1,0);}
  strip(x,-.19f,0,-1,0);
 }
 for(int j=1;j<=21;j++){
  float a=j*1.5707963f/21.f;
  strip(3.158f+.505f*sin(a),-.695f+.505f*cos(a),-sin(a),-cos(a),0);
 }
 for(int j=1;j<=45;j++){
  float z=-.695f-3.f*j/45.f;
  strip(3.686f,z,-1,0,.285f*(-z-2.12f+sqrtf(sq(-z-2.12f)+.024f)));
 }
 // Inner stair spine. Lens stabilisation changes the near perspective most
 // during the pan. Calibrate the local camera against the long, straight
 // groove. The solid railing remains a fixed sweep on a 0.60 rise/run.
 struct Groove {float x,y,slope;};
 constexpr Groove guide[]={
  {1194.859f,823.078f,0.5200f}, // 313
  {1174.534f,794.496f,0.5130f}, // 314
  {1156.298f,768.316f,0.5060f}, // 315
  {1140.078f,744.464f,0.5010f}, // 316
  {1125.967f,721.836f,0.5080f}, // 317
  {1111.663f,702.003f,0.5150f}, // 318
  {1095.698f,684.642f,0.5200f}, // 319
  {1078.487f,671.555f,0.5190f}, // 320
  {1060.019f,660.037f,0.5200f}, // 321
  {1039.851f,649.084f,0.5210f}, // 322
  {1016.328f,639.503f,0.5140f}, // 323
  {986.632f,626.049f,0.5090f}, // 324
  {955.554f,614.343f,0.4960f}, // 325
  {923.289f,601.904f,0.4830f}, // 326
  {893.643f,591.593f,0.4690f}, // 327
  {859.868f,580.631f,0.4510f}, // 328
  {828.214f,570.774f,0.4350f}, // 329
  {798.997f,562.408f,0.4210f}, // 330
  {777.253f,557.599f,0.4130f}, // 331
  {762.420f,553.755f,0.4070f}, // 332
  {747.039f,547.763f,0.4030f}, // 333
  {723.644f,538.455f,0.3960f}, // 334
 };
 V hinge=v.lens.screen({2.126f,1.303f,-1.734f});
 V lineEnd=v.lens.screen({2.126f,.145f,-3.664f});
 Groove mark=guide[std::clamp(v.f-313,0,21)];
 float local=smooth(308,313,v.f);
 float rollAdjust=(mark.slope-(lineEnd.y-hinge.y)/(lineEnd.x-hinge.x))*local;
 float offX=(mark.x-hinge.x)*smooth(312,313,v.f);
 float offY=(mark.y-hinge.y)*smooth(312,313,v.f);
 if(v.f<313)offY=-19*local;
 struct Rib{float x,y;V col;};
 const Rib spine[]={{2.46f,.03f,{137,130,111}},{2.43f,0,{148,142,127}},{2.405f,.045f,{117,111,93}},{2.39f,.015f,{148,142,126}},{2.38f,0,{148,144,132}},{2.265f,0,{147,146,136}},{2.237f,.016f,{146,144,137}},{2.22f,.154f,{144,144,135}},{2.211f,.203f,{140,139,131}},{2.201f,.218f,{132,131,121}},{2.182f,.224f,{115,110,96}},{2.176f,.223f,{151,149,137}},{2.148f,.231f,{149,149,138}},{2.148f,.36f,{147,146,135}},
  {2.148f,.49f,{146,145,135}},{2.148f,.613f,{145,144,134}},{2.149f,.719f,{144,143,133}},
  {2.149f,.81f,{143,142,132}},{2.149f,1.f,{141,141,130}},{2.16f,1.08f,{126,125,111}}};
 constexpr int M=sizeof(spine)/sizeof(*spine);
 std::array<Vertex,M> ap,bp;
 for(int j=0;j<=86;j++){
  float u=j/86.f,z=-1.32f-u*3.62f;
  float q=-z-1.734f;float bend=.5f*(q+sqrtf(q*q+.0065f));
  float sy=1.088f-.60f*bend;
  float curl=.018f*fall((z+1.32f)/.052f);
  for(int i=0;i<M;i++){
   auto a=spine[i];
   float dim=3.f+2.f*u-2.8f*smooth(323,333,v.f);
   float xoff=(a.x-2.185f)*.9f+2.126f;
   float r=(i<=3?.035f:0);
   float nose=fall((z+1.32f)/.1f);
   float dy=i<7?.104f*nose:0.f;
   if(i>=11){
    // The solid base curves around the well and broadens gently at the
    // landing. Sampling its section avoids a hard edge across the floor.
    float belly=smooth(.236f,.704f,a.y);
    float foot=smooth(.33f,.739f,a.y);
    float near=fall((z+1.32f)/.31f);
    xoff-=(.028f+ .104f*smooth(-2.42f,-1.69f,z))*belly;
    r+=.242f*foot*near;
    dim+=9.3f*near*smooth(.30f,.53f,a.y);
    dim+=1.8f*smooth(.446f,.86f,a.y);
    dy+=.004f*nose*foot;
   }
   if(i==3||i==1)dim+=1.f;
   if(i==2)dim+=37*fall((z+1.52f)/.36f);
   if(i==1||i==3)dim+=4.f*fall((z+1.44f)/.26f);
   if(i>11)dim+=7.f*smooth(1.5f,3.2f,-z);
   if(i==9||i==10)dim+=19.f*fall((z+1.43f)/.31f);
   if(i==9||i==10)dim-=4.1f*smooth(324,314,v.f);
   if(i==10)dim-=4.8f*smooth(-1.71f,-2.49f,z);
   if(i>=8&&i<=10)dim-=11.2f;
   if(i==7)dim-=1.3f;
   if(i==8||i==9)dim+=5.f*smooth(-2.12f,-3.23f,z);
   if(i==6||i==7)dim-=1.3f;
   if(i==3||i==4)dim+=2.6f;
   if(i<7)dim+=1.4f*noise(a.x*3.2f,z*7.f)-.7f;
   // The shallow cap picks up warmer light from the ochre side wall.
   float sideShade=5.f*smooth(-1.8f,-3.55f,z);
   dim+=sideShade+4.8f*smooth(325,315,v.f);
   V tint=i<=4?V(3,1,-3):V(0,0,0);
   if(i>=11)tint+=V(2.8f,3.2f,4.f);
   if(i>11)tint+=V(2.4f,2.3f,2.6f)*fall((a.y-.48f)/.24f);
   if(i>=8&&i<=10)dim+=3.f*smooth(-2,-3.5f,z);
   if(i==6||i==7)tint+=V(1.5f,1.3f,1.9f);
   bp[i]=P({xoff+curl,sy+a.y+dy,z-r},a.col-V(dim)+tint);
   V &px=bp[i].p;
   px.y+=offY*film.scale+rollAdjust*(px.x+.5f-hinge.x*film.scale);
   px.x+=offX*film.scale;
  }
  if(j)for(int i=1;i<M;i++)film.quad(ap[i-1],ap[i],bp[i],bp[i-1]);
  ap=bp;
 }
}

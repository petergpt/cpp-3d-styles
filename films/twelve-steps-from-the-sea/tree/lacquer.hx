#pragma once
// Shared C++ enamel transfer and corrosion formulas from keepsakes/keepsakes.cpp.
// Frozen with this negative for deterministic independent rendering.
namespace Lacquer {
using namespace std;
constexpr float pi=3.141592654f,deg=pi/180;
inline float sq(float a){return a*a;}
inline float sat(float f){return min(max(0.f,f),1.f);}
inline float smooth(float a){a=sat(a);return a*a*(3-2*a);}
inline float ss(float a,float b,float v){return smooth((v-a)/(b-a));}
inline float band(float a,float b,float e,float v){return ss(a-e,a+e,v)*ss(b+e,b-e,v);}
inline float frac(float v){return v-floorf(v);}
template<class T> inline T mix(T a,T b,float t){return a+(b-a)*t;}
struct V {
 float x,y,z;
 V():x(0),y(0),z(0){}
 V(float f):x(f),y(f),z(f){}
 V(float a,float b,float c=0):x(a),y(b),z(c){}
 V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
 V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
 V operator-()const{return {-x,-y,-z};}
 V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
 V operator*(float f)const{return {x*f,y*f,z*f};}
 V operator/(float f)const{return *this*(1.f/f);}
 V &operator+=(V a){return *this=*this+a;}
 V &operator*=(float a){return *this=*this*a;}
 float dot(V a)const{return x*a.x+y*a.y+z*a.z;}
 float len()const{return sqrtf(dot(*this));}
 V unit()const{return *this/sqrtf(dot(*this)+1e-15f);}
 V rot(float a)const{return {x*cosf(a)-y*sinf(a),x*sinf(a)+y*cosf(a),z};}
 V rotx(float a)const{return {x,y*cosf(a)-z*sinf(a),y*sinf(a)+z*cosf(a)};}
 V xy()const{return {x,y};}
 V cross(V a)const{return {y*a.z-z*a.y,z*a.x-x*a.z,x*a.y-y*a.x};}
};
inline V operator*(float a,V b){return b*a;}
inline float len(float x,float y){return sqrtf(x*x+y*y);}
V rgb(int r,int g,int b){V v=V(r,g,b)/255;return v*v;}
V hex(int color){return rgb((color>>16)&255,(color>>8)&255,color&255);}
inline uint32_t hash32(uint32_t n){n^=n>>16;n*=0x7feb352d;n^=n>>15;n*=0x846ca68b;n^=n>>16;return n;}
inline float grainHash(int i,int j=0){return (hash32(uint32_t(i)*34789u+uint32_t(j)*239849u)>>8)*(1.f/16777216.f);}
struct Rng{
 uint32_t seed;
 Rng(uint32_t s):seed(s){}
 float operator()(){return (hash32(++seed)>>8)*(1.f/16777216.f);}
 float operator()(float a,float b){return mix(a,b,(*this)());}
};
inline float nse(float x,float y){
 int i=floorf(x),j=floorf(y); float u=smooth(x-i),v=smooth(y-j);
 return mix(mix(grainHash(i,j),grainHash(i+1,j),u),mix(grainHash(i,j+1),grainHash(i+1,j+1),u),v);
}
inline float noise(float x,float y){return nse(x,y)-.5f;}
inline float nm(float x,float y,float f){return noise(x*f,y*f);}
inline float fb(float x,float y){
 return noise(x,y)*.58f+noise(2.1f*x+9,2.1f*y)*.25f+noise(x*4.32f+5,y*4.32f)*.12f+noise(x*9.2f,y*9.2f-5)*.05f;
}
inline float rid(float x){return 1-fabsf(x*2-1);}
inline float sdrect(float x,float y,float width,float height,float rad){
 float a=fabsf(x)-width+rad,b=fabsf(y)-height+rad;
 return min(max(a,b),0.f)+len(max(a,0.f),max(b,0.f))-rad;
}
inline float lineDist(V p,V a,V b){V d=b-a;return (p-a-d*sat((p-a).dot(d)/(d.dot(d)+1e-10f))).len();}
struct Paint {
 int w,h; float x0,y0,rate; vector<V> col;
 Rng rng{331}; float tooth=.16,drag=.04,child=0;
 Paint(float x,float y,float f,V bg):w(ceilf(x*f)),h(ceilf(y*f)),x0(-x*.5f),y0(-y*.5f),rate(f),col(w*h,bg){}
 V get(float x,float y)const{
  float xx=clamp((x-x0)*rate,0.f,float(w-1.001)),yy=clamp((y-y0)*rate,0.f,float(h-1.001));
  int i=xx,j=yy,k=j*w+i;
  return mix(mix(col[k],col[k+1],xx-i),mix(col[k+w],col[k+1+w],xx-i),yy-j);
 }
 void stroke(V a,V b,float sw,V c,float alpha=1){
  float e=sw+.2f;
  int i0=max(0,int((min(a.x,b.x)-x0-e)*rate)),i1=min(w-1,int((max(a.x,b.x)-x0+e)*rate));
  int j0=max(0,int((min(a.y,b.y)-y0-e)*rate)),j1=min(h-1,int((max(a.y,b.y)-y0+e)*rate));
  float seed=rng()*103;
  for(int j=j0;j<=j1;j++)for(int i=i0;i<=i1;i++){
   V p(x0+i/rate,y0+j/rate);float d=lineDist(p,a,b);
   float rough=grainHash(i,j),f=noise(i*.063f,j*.063f)+noise(i*.17f+4,j*.17f+seed)*.5f;
   d-=drag*(rough-.5f+f);
   float k=ss(sw*.58f+.045f,sw*.33f-.045f,d)*alpha*(1-tooth*sat(1.6f*rough+f-.19f));
   auto &v=col[j*w+i];v=mix(v,c,sat(k));
  }
 }
 void trail(initializer_list<V> pts,float sw,V c,float alpha=1){
  bool first=true;V prev;
  for(V p:pts){if(!first)stroke(prev,p,sw*rng(.87,1.16),c,alpha);first=false;prev=p;}
 }
 void ellipse(V a,float rx,float ry,float sw,V c,float alpha=1){
  int n=ceilf(6.4f*max(rx,ry)/.9f)+6;
  V q=a+V(rx,0);for(int i=1;i<=n;i++){float f=2*pi*i/n;V p=a+V(rx*cosf(f),ry*sinf(f));stroke(q,p,sw,c,alpha);q=p;}
 }
};
struct Finish{V col;float spec,rust;};
Finish enamel(float x,float y,float edge,V c,float metal=.18f,float dirt=0){
 float g=noise(6.7f*x,6.7f*y),fine=noise(14.5f*x,14.5f*y),pits=noise(1.63f*x,1.7f*y);
 float a=noise(x*.065f,y*.06f),b=noise(x*.29f,y*.3f),d=noise(x*.76f,y*.8f);
 float f=a*.47f+b*.38f+d*.23f+.22f*pits+.17f*g+.11f*fine+.31f*edge+.16f*dirt;
 float o=ss(.27f,.36f,f);
 float stain=ss(.13f,.35f,f);
 float scuff=ss(.46f,.54f,g+.31f*fine+.12f*d);
 float rust=ss(.34f,.45f,f+.16f*g);
 float s=ss(.50f,.58f,.6f*d+.57f*pits+.6f*fine+.05f*b);
 V corrosion=mix(hex(0x9a4b24),hex(0x3d2018),sat(.37f+.86f*(f-.46f)+.69f*g+.54f*fine+.42f*noise(2.4f*x,2.4f*y)));
 V oldgold=mix(hex(0xb39d72),hex(0x584329),sat(.5f+.55f*a+.74f*d+.52f*fine));
 V base=mix(c*(.88f+.18f*b+.24f*g+.25f*a+.12f*fine),oldgold,.29f*stain);
 base=mix(base,oldgold,sat(o*.83f+.6f*scuff+.46f*s));
 base=mix(base,corrosion,rust);
 return {base,(metal*(1-.74f*stain)+.29f*o+.23f*s+.22f*scuff)*(1-.9f*rust),rust};
}
// Two-colour transfer for a Victoria Harbour confectionery tin. Screen-printed
// on the sheet before drawing the metal over the die, so registration varies.
void junk(Paint& a,V center,float size,bool crayon){
 V sepia=crayon?hex(0x463a30):hex(0x54382b),red=crayon?hex(0xac311e):hex(0xa83116),gold=hex(0xc3974b),foam=hex(0xf9d895);
 V green=crayon?hex(0x285476):hex(0x2c6159);
 auto p=[&](float x,float y){return V(x,y)*size+center;};
 auto line=[&](V a0,V b,float d,V hue){a.stroke(a0,b,size*d,hue,crayon?.90f:.98f);};
 auto sail=[&](float x,float y,float w,float h,bool front){
  line(p(x+1,y-h-1.3f),p(x+1,y+2),.72f,sepia);
  for(int i=0;i<=110;i++){
   float u=i/110.f;
   float px=x-1.87f*u+.23f*sinf(8*u),ry=y-h*u,ry1=y-3.f-h*u*.78f;
   float width=w*sqrtf(max(0.f,1-sq(.92f*u)))+.74f*sinf(2.95f*u);
   V left=p(px,ry),right=p(px+width,ry1);
   V hue=mix(red,hex(0xdf6a2d),.32f+.17f*sinf(3.4f*u));
   line(left,right,.35f,hue);
   line(p(px-1.13f-2.f*u,ry-.51f),left,.39f,hue*.73f);
   if(i%18==0){
    line(p(px-1.8f-2*u,ry-.66f),right,.32f,sepia);
    if(!crayon)line(p(px+.58f,ry+.28f),p(px+width-.42f,ry1+.31f),.16f,foam);
   }
  }
  line(p(x+1,y-h-1.09f),p(x-5.1f,y-h-1.58f),.51f,red);
  line(p(x+1,y-h-1.29f),p(x-3.8f,y-h-.79f),.64f,red);
  line(p(x+1,y-h-1),p(x+(front?-8.f:8.f),y+1.2f),.15f,sepia);
 };
 sail(-8,7,8.f,13.f,true);sail(2.3f,6.6f,11.f,20.f,false);
 for(int i=0;i<25;i++){
  float u=i/24.f;
  line(p(-13.8f+3.6f*u,6.4f+u*4.6f),p(11.7f-u,7.6f+3.45f*u),.41f,sepia);
  line(p(10.8f-.4f*u,7.6f+u*3.4f),p(15.4f-3.7f*u,5.3f+u*5.68f),.37f,sepia);
 }
 line(p(-13.1f,7.9f),p(11,8.95f),.39f,foam);
 line(p(-15.4f,5.2f),p(-11.5f,10.2f),.6f,sepia);
 line(p(-4.4f,5.8f),p(.4f,6.06f),1.7f,gold);
 line(p(-4.9f,5.f),p(1.,5.26f),.78f,sepia);
 for(int i=0;i<6;i++)line(p(-12.1f+i*4,9.f+.17f*i),p(-11.6f+i*4,9.02f+.17f*i),.41f,foam);
 Rng rng(24);
 for(int j=0;j<4;j++){
  float xmax=17.f-j*1.6f;
  for(float x=-xmax;x<xmax;){
   float w=rng(1.56,8.4);float y=11.6f+j*1.2f+rng(-.29,.29);
   line(p(x,y),p(min(x+w,xmax),y+rng(-.24,.24)),rng(.20,.71),green);x+=w+rng(.27,1.31);
  }
 }
}
Paint litart(){
 Paint tex(156,98,14,1);tex.tooth=.083f;tex.drag=.035f;
 V teal=hex(0x3d7462),ochre=hex(0xc3954c),sun=hex(0xbd4f2a),cream=hex(0xe8c998);
 const float rx=29.8f,ry=21.6f;
 auto art=[&](float x,float y){
  float r=len(x/rx,y/ry),e=-sdrect(x,y,74.5f,46.04f,10.5f);
  V c=teal;
  if(r<1.12f)c=ochre;
  if(r<1.087f)c=teal*.68f;
  if(r<1.034f)c=ochre;
  if(r<1)c=cream;
  if(r<.965f){
   if(len(x+15,y+7)<5.2f)c=sun;
   if(y>10.85f)c=mix(cream,teal,.37f+.53f*ss(.0f,12.f,y-10.7f));
   else if(y>8.f-9.f*fabsf(sinf(x*.124f-1.5f))+.7f*noise(x*.7f,74)&&fabsf(x)>12)c=mix(cream,teal,.55f);
  }
  if((fabsf(e-5.1f)<.57f)||(fabsf(e-7.27f)<.25f))c=ochre;
  return c;
 };
 for(int j=0;j<tex.h;j++)for(int i=0;i<tex.w;i++){
  float x=i/tex.rate+tex.x0,y=j/tex.rate+tex.y0;
  tex.col[j*tex.w+i]=art(x,y);
 }
 for(int i=0;i<7;i++){
  float x=12+i*1.9f,y=-10+sinf(3.41f*i)*1.7f;
  if(i<3)tex.trail({{x-1.31f,y-.49f},{x-.47f,y-.33f},{x,y},{x+.54f,y-.43f},{x+1.56f,y-.76f}},.27f,hex(0x53604b));
 }
 junk(tex,{1,-.51f},1.06f,false);
 // A gold ornament at the ends of the oval, softened by abrasion.
 for(float hand:{-1.f,1.f}){
  V o(33*hand,0);
  for(float v:{-1.f,1.f}){
   for(int j=0;j<4;j++){
    V last=o;
    for(int i=0;i<40;i++){
     float u=float(i)/39,angle=u*(.92f+1.05f*j);
     V p=o+V((2.5f*j+u*(19-2*j)+2.7f*sinf(2*pi*u))*.88f*hand,v*(1.2f+j*2.52f)*sinf(angle)*(.46f+.54f*u));
     if(i)tex.stroke(last,p,.18f+.42f*sq(sinf(pi*u)),ochre,.93f);
     last=p;
    }
   }
  }
  tex.stroke(o,V(59*hand,0),.33f,ochre,.95f);
  tex.ellipse({60.3f*hand,0},.97f,1.f,.37f,ochre);
 }
 Rng rng(80);
 tex.tooth=.55f;tex.drag=.039f;
 for(int i=0;i<300;i++){
  float x=rng(-72,72),y=rng(-42,42),w=rng(.73,9.8);
  float q=rng(-.9,.7);
  tex.stroke({x,y},{x+w,y+w*q},rng(.05,.21),i%3==0?hex(0x988a68):hex(0x32241d),rng(.18,.67));
 }
 return tex;
}
}

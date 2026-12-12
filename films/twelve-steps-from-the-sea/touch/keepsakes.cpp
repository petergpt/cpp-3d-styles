// TWELVE STEPS FROM THE SEA
// Inserts. All world dimensions in millimetres. +z is up, +y is towards camera.
// Surfaces and pigment generated in object space. No textures or model files.
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <array>
#include <vector>
#include <string>
#include <initializer_list>
#include <cassert>
#include <chrono>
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
inline float bell(float x){return expf(-sq(x));}
inline float rid(float x){return 1-fabsf(x*2-1);}
inline float sdrect(float x,float y,float width,float height,float rad){
 float a=fabsf(x)-width+rad,b=fabsf(y)-height+rad;
 return min(max(a,b),0.f)+len(max(a,0.f),max(b,0.f))-rad;
}
inline float lineDist(V p,V a,V b){V d=b-a;return (p-a-d*sat((p-a).dot(d)/(d.dot(d)+1e-10f))).len();}
struct Paint {
 int w,h; float x0,y0,rate; vector<V> col;
 Rng rng{331}; float tooth=.16,drag=.04,child=0; bool graphite=false;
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
   float width=sw,load=1.f;
   if(graphite){
    // A long stroke changes width as the side of the lead rolls over.
    // Short, overlapping curves share the same paper tooth in millimetres.
    float pressure=.64f*noise(p.x*.60f+.17f*p.y,p.y*.683f+12)
                  +.4f*noise(p.x*1.64f,p.y*1.13f+3)+.29f*noise(p.x*.17f,p.y*.35f);
    float skip=noise(11.f*p.x+1.38f*p.y,6.1f*p.y)+.72f*noise(p.x*3.5f-p.y*.46f,p.y*13.4f);
    width*=1.04f+pressure*(.52f+.21f*child)+.17f*skip;
    load=1.f-.24f*ss(-.06f,-.44f,pressure)-.28f*ss(.188f,.55f,skip+f*.29f)+.061f*pressure;
    d-=.046f*skip+.047f*noise(p.x*1.76f,p.y*2.36f);
   }
   float k=ss(width*.573f+.045f,width*.34f-.045f,d)*alpha*load*(1-tooth*sat(1.6f*rough+f-.19f));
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
 // Stroke font by hand. Coordinates normalized to a ten-unit high page.
 struct Glyph{float width; const char*pts;};
 Glyph glyph(char c){
  switch(c){
   case 39:return {2.85,"2012"};
   case ',':return {2.91,"292a1c"};
   case 'A':return {8.1,"0923406379 1555"};
   case '7':return {7.5,"002050605429 1454"};
   case 'D':return {8.5,"101519 000020405061727475766758392918"};
   case 'M':return {10.3,"0905001325365773909999"};
   case 'T':return {8.1,"01105070 303439"};
   case 'U':return {8.4,"000408192949586570"};
   case 'a':return {6.5,"5434140507182939485654 555759"};
   case 'b':return {6.8,"101519 161524445557483918"};
   case 'd':return {6.5,"50545859 553414050718394857"};
   case 'e':return {6.4,"06163656553414050608194958"};
   case 'f':return {5.0,"514020121619 0444"};
   case 'g':return {6.6,"5424140507182939485654 555a4c2d0c"};
   case 'h':return {6.7,"101519 161524445559"};
   case 'i':return {3.1,"141619 1111"};
   case 'l':return {3.4,"101419"};
   case 'm':return {9.8,"040709 0614243539 36455464758589"};
   case 'n':return {6.6,"040709 061524445559"};
   case 'o':return {6.7,"34241405071839495856554434"};
   case 'p':return {6.7,"14191d 161524445557483918"};
   case 'r':return {5.3,"040709 06153444"};
   case 's':return {5.9,"5434140516264758391908"};
   case 't':return {5.0,"2127293948 0444"};
   case 'u':return {6.5,"04071839485554 5559"};
   case 'v':return {6.9,"041729395664"};
   case 'w':return {9.1,"04061829364548597884"};
   case 'y':return {6.8,"041628395854 5458493b2c1c0b"};
   default:return {3.8,""};
  }
 }
 void text(string s,V start,float sz,float weight,V c,float ang=0,float opacity=.97){
  float pen=0;int index=-1;
  for(auto ch:s){
   ++index;
   Glyph g=glyph(ch); float h=sz*rng(.91f-child*.061f,1.09f+child*.062f),w=sz*rng(.87f-child*.051f,1.05f+child*.095f);
   V offset=V(pen,sz*rng(-.061f-.051f*child,.061f+.031f*child));float tilt=rng(-.089f-.065f*child,.098f+.07f*child);
   if(s=="Twelve steps from the sea"){
    if(index==2)offset.x+=.28f;
    if(index>=3&&index<7)offset.x-=.41f;
    if(index>=7&&index<=11)offset.x-=1.21f;
    if(index>=13&&index<=16)offset.x+=.61f;
    if(index>16)offset.x+=.21f;
    if(index==4)offset.y+=.32f;
   }
   const char *p=g.pts;vector<V> path;
   auto writePath=[&](){
    if(path.size()<2){path.clear();return;}
    bool round=!strchr("AMTvw7",ch);
    if(round)for(int loop=0;loop<2;loop++){
     vector<V> q={path.front()};
     for(size_t i=1;i<path.size();i++){
      q.push_back(mix(path[i-1],path[i],.24f));q.push_back(mix(path[i-1],path[i],.76f));
     }
     q.push_back(path.back());path.swap(q);
    }
    float a=rng(.89f-.13f*child,1.08f+.16f*child),sig=rng(-1.f,1.f);
    if(child>0){
      vector<V> wobble={path.front()};
      for(int i=1;i<(int)path.size();i++){
       int m=max(1,int(ceilf((path[i]-path[i-1]).len()/(sz*.12f))));
       for(int k=1;k<=m;k++){
        V q=mix(path[i-1],path[i],k/float(m));
        q+=V(noise(q.x*1.29f,q.y*1.28f),noise(q.x*1.44f+42,q.y*1.17f+18))*sz*.037f*child;
        wobble.push_back(q);
       }
      }
      path.swap(wobble);
    }
    for(int i=1;i<(int)path.size();i++){
      V d=path[i]-path[i-1];
      float w=weight*a*(.91f+.076f*sinf(4.68f*i/path.size()+sig)+.16f*fabsf(d.unit().x)+rng(-.045f-.059f*child,.05f+.06f*child));
      if(path.size()==2&&d.len()<sz*.14f)w*=1.33f;
      if(child>0)w*=1.f+.28f*child*noise(path[i].x*.63f,path[i].y*.54f);
      stroke(path[i-1],path[i],w,c,opacity);
      // A retrace, increasingly out of register where the stroke tails off.
      if(graphite && child>.86f && (index==0||index==8||index==13||index==17)){
       float f=i/float(path.size());
       V drift(.16f+.18f*sin(f*4.1f+index),-.23f*f+.047f*index*.1f);
       uint32_t save=rng.seed;
       stroke(path[i-1]+drift,path[i]+drift,w*.63f,c,.36f*opacity);
       rng.seed=save;
      }
    }
    path.clear();
   };

   while(*p){
    if(*p==' '){p++;writePath();continue;}
    float px=(*p++)-'0';char v=*p++;float py=v>='a'?v-'a'+10:v-'0';
    V pt=start+(offset+V((px+rng(-.14f-child*.14f,.14f+child*.14f))*w*.1f,(py+rng(-.12f-child*.12f,.12f+child*.12f))*h*.1f).rot(tilt)).rot(ang);
    path.push_back(pt);
   }
   writePath();
   pen+=w*.1f*g.width+sz*(.046f+.017f*child);
  }
 }
};


enum Kind {SLATE,TIN,RIM,LINER,SHELL,LABEL,MAP,GLASS,VELVET,THREAD,SKIN,BRASS};
struct Vertex {
 V p, color, n;
 float luster=.04f,ao=1;
 Vertex(){}
 Vertex(V q,V c,float s=.04f,float o=1):p(q),color(c),luster(s),ao(o){}
};
struct Surface {
 int nx,ny; Kind mat;
 vector<Vertex> v;
 bool lid=false;
 Surface(int x,int y,Kind m,bool hinged):nx(x),ny(y),mat(m),v((x+1)*(y+1)),lid(hinged){}
 void normals(bool inv=false){
  for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++){
   int k=j*(nx+1)+i;
   V X=v[k+(i<nx)].p-v[k-(i>0)].p,Y=v[k+(j<ny)*(nx+1)].p-v[k-(j>0)*(nx+1)].p;
   v[k].n=(inv?Y.cross(X):X.cross(Y)).unit();
  }
 }
};
struct View{
 V center,eye,x,y,z;float f,scale,w,h;
 void set(int W,int H,V target,float width,float tilt,float yaw,float dist,float roll=0){
  z=V(0,sinf(tilt*deg),cosf(tilt*deg)).rot(yaw*deg);
  x=V(1,0).rot(yaw*deg);y=z.cross(x);
  V right=x*cosf(roll*deg)+y*sinf(roll*deg);
  y=z.cross(right);x=right;
  eye=target+z*dist;center=target;w=W;h=H;
  scale=W/width;f=scale*dist;
 }
 V project(V p)const{
  V q=p-eye; float d=-z.dot(q);return {w*.5f+x.dot(q)*(f/d),h*.5f+y.dot(q)*(f/d),d};
 }
};
struct Fragment{V p,n,col;float spec=0,ao=0,dep=1e6f;Kind mat=SLATE;};
struct Depth{
 int w,h;float scale;V x,y,dir,offset;
 vector<float> d;
 void setup(V light,int W,int H,float range,V center){
  dir=light.unit();x=V(0,1,0).cross(dir).unit();y=dir.cross(x);
  offset=center;w=W;h=H;scale=W/range;
  d.resize(w*h);fill(d.begin(),d.end(),-10000);
 }
 V project(V p)const{
  V q=p-offset;return {x.dot(q)*scale+.5f*w,y.dot(q)*scale+.5f*h,dir.dot(q)};
 }
 float visible(V p,float bias,float radius, int count=12)const{
  V q=project(p);
  static const V pts[20]={{.13,.01},{-.3,.27},{.04,-.47},{.34,.4},{-.56,-.112},{.52,-.33},{-.17,.65},{-.36,-.61},{.69,.25},{-.72,.34},{.35,-.76},{.32,.79},{-.79,-.43},{.91,-.2},{-.53,.8},{-.08,-.97},{.67,.72},{-.94,-.01},{.04,.2},{.103,-.31}};
  float acc=0;
  for(int k=0;k<count;k++){
   int u=int(q.x+pts[k].x*radius+.5f),v=int(q.y+pts[k].y*radius+.5f);
   if((unsigned)u>=w||(unsigned)v>=h){acc+=1;continue;}
   float dz=d[v*w+u]-q.z;
   acc+=ss(bias+.17f,bias,dz);
  }
  return acc/count;
 }
};
struct World{
 vector<Surface> meshes;
 bool hinged=false;
 V pivot={0,-45.8f,34.55f};
 int quality=1;
 template<class F> Surface& grid(int nx,int ny,Kind kind,F fun,bool inv=false){
  auto&m=meshes.emplace_back(nx,ny,kind,hinged);
  for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++)m.v[j*(nx+1)+i]=fun(float(i)/nx,float(j)/ny);
  m.normals(inv);return m;
 }
 // Regular sample lattice on each separate physical surface. No backface culling for thin paper or sheet metal.
 template<bool zpass,typename F> static void tri(V a,V b,V c,int w,int h,F draw){
  float minx=min(a.x,min(b.x,c.x)),maxx=max(a.x,max(b.x,c.x));
  float miny=min(a.y,min(b.y,c.y)),maxy=max(a.y,max(b.y,c.y));
  if(minx>w-1||miny>h-1||maxx<0||maxy<0)return;
  int x0=max(0,int(ceilf(minx))),y0=max(0,int(ceilf(miny))),x1=min(w-1,int(floorf(maxx))),y1=min(h-1,int(floorf(maxy)));
  if(x0>x1||y0>y1)return;
  V p=b-a,q=c-a;
  float det=p.x*q.y-p.y*q.x;if(fabsf(det)<1e-10f)return;
  float ix=q.y/det,iy=-q.x/det,jx=-p.y/det,jy=p.x/det;
  for(int y=y0;y<=y1;y++){
   float f=(x0-a.x)*ix+(y-a.y)*iy,g=(x0-a.x)*jx+(y-a.y)*jy;
   for(int x=x0;x<=x1;x++,f+=ix,g+=jx){
    if(f>-.00006f&&g>-.00006f&&f+g<1.00006f)draw(y*w+x,a.z+f*p.z+g*q.z,f,g);
   }
  }
 }
 vector<V> buf;
 vector<Fragment> sample;
 Depth key,fillDepth;
 View cam;
 float angle=0,ct=1,st=0;
 float flex=0,paperBend=0;
 struct Drop {int index;V start;float radius;};
 vector<Drop> drops;
 static float crown(float x,float y);
 // Read the paint and embossing directly below each bead. The refracted ray
 // follows the lift, so as a bead runs off the cream medallion it goes jade.
 int transferIndex=-1;
 struct Transfer {float z; V col;};
 Transfer underDrop(V p)const{
  const auto&m=meshes[transferIndex];
  float vscale=92.04f;
  if(abs(p.x)>64){
   float d=abs(p.x)-64;
   vscale*=min(1.f,(35.54f+sqrtf(max(0.f,10.55f*10.55f-d*d)))/46.02f);
  }
  float x=clamp((.5f+p.x/149.1f)*m.nx,0.f,m.nx-.001f);
  float y=clamp((.5f+p.y/vscale)*m.ny,0.f,m.ny-.001f);
  int i=int(x),j=int(y),a=i+j*(m.nx+1),b=a+m.nx+1;
  auto &A=m.v[a],&B=m.v[a+1],&C=m.v[b],&D=m.v[b+1];
  float u=x-i,v=y-j;
  return {mix(mix(A.p.z,B.p.z,u),mix(C.p.z,D.p.z,u),v),
          mix(mix(A.color,B.color,u),mix(C.color,D.color,u),v)};
 }
 V wetTransfer(V p,V n,V view,float cosine)const{
  constexpr float eta=.7502f;
  V ray=-eta*view+(eta*cosine-sqrtf(1-eta*eta*(1-cosine*cosine)))*n;
  auto unroll=[&](V d){return V(d.x,ct*d.y+st*d.z,ct*d.z-st*d.y);};
  V local=pivot+unroll(p-pivot),dir=unroll(ray);
  Transfer paint=underDrop(local);
  float rise=max(.0f,local.z-paint.z);
  float length=clamp(rise/max(.22f,-dir.z),0.f,2.16f);
  Transfer bent=underDrop(local+dir*length);
  float rim=ss(.065f,.008f,rise);
  float returnLight=expf(-sq((dir.x+.18f)/.29f)-sq((dir.y+.63f)/.25f));
  return mix(bent.col,paint.col,.16f)*(.94f-.27f*rim+.20f*returnLight);
 }
 void rainAt(float t){
  for(auto&d:drops){
   auto&m=meshes[d.index];
   float unstick=.29f+.047f*sinf(.83f*d.start.x)-.069f*(d.radius-1.f);
   float u=ss(unstick,.594f+.07f*sinf(.14f*d.start.x),t);
   float v=sq(u);
   float x=d.start.x+.121f*sinf(12.f*u)+u*(.9f+.55f*sinf(d.start.x));
   float y=d.start.y-(21.5f+.63f*d.start.y)*v;
   float stretch=1.+.75f*sinf(pi*v);
   // Each bead follows the embossed cartouche, even while sliding over its rim.
   for(int j=0;j<=m.ny;j++)for(int i=0;i<=m.nx;i++){
    auto&z=m.v[j*(m.nx+1)+i];
    float phi=1.69f*float(j)/m.ny,theta=2*pi*float(i)/m.nx;
    float p=d.radius*sinf(phi),dx=p*cosf(theta)/sqrtf(stretch),dy=p*sinf(theta)*stretch;
    dx*=1-.14f*sinf(theta)*sinf(pi*v);
    float dz=d.radius*.54f*cosf(phi)/sqrtf(stretch);
    z.p={x+dx,y+dy,crown(x+dx,y+dy)+dz+.014f};
   }
   m.normals(true);
  }
 }
 V movePaper(V p)const{
  float t=(p.x+23.f)/104.f;
  p.z+=flex*(t*t+.16f*t)+paperBend*p.y*.042f;
  p.x+=.25f*flex*t;
  return p;
 }
 V lift(V p)const{
  p=p-pivot;return pivot+V(p.x,p.y*ct-p.z*st,p.y*st+p.z*ct);
 }
 V tilt(V n)const{return V(n.x,n.y*ct-n.z*st,n.y*st+n.z*ct);}
 template<bool zpass>void raster(Surface&m,Depth&z){
  int w=zpass?z.w:int(cam.w),h=zpass?z.h:int(cam.h);
  if(buf.size()<m.v.size())buf.resize(m.v.size());
  float minx=w,maxx=0,miny=h,maxy=0;
  for(int i=0;i<(int)m.v.size();i++){
   V p=m.lid?lift(m.v[i].p):m.v[i].p;if(m.mat==MAP)p=movePaper(p);
   V t=buf[i]=(zpass?z.project(p):cam.project(p));
   minx=min(minx,t.x);maxx=max(maxx,t.x);miny=min(miny,t.y);maxy=max(maxy,t.y);
  }
  if(minx>=w||miny>=h||maxx<0||maxy<0)return;
  auto tf=[&](int i,int j,int k){
   V a=buf[i],b=buf[j],c=buf[k];
   tri<zpass>(a,b,c,w,h,[&](int l,float dep,float v,float t){
    if constexpr(zpass)z.d[l]=max(z.d[l],dep);
    else{
     Fragment &f=sample[l];if(dep>=f.dep||dep<0)return;
     auto &A=m.v[i],&B=m.v[j],&C=m.v[k];
     float u=1-v-t;
     f.p=A.p*u+B.p*v+C.p*t;f.n=A.n*u+B.n*v+C.n*t;
     if(m.lid){f.p=lift(f.p);f.n=tilt(f.n);}
     if(m.mat==MAP){f.n.x-=flex*(2.f*(f.p.x+23.f)/104.f+.16f)/104.f;f.n.y-=paperBend*.042f;f.p=movePaper(f.p);}
     f.col=A.color*u+B.color*v+C.color*t;f.ao=A.ao*u+B.ao*v+C.ao*t;
     f.spec=A.luster*u+B.luster*v+C.luster*t;f.mat=m.mat;f.dep=dep;
    }
   });
  };
  for(int j=0;j<m.ny;j++)for(int i=0;i<m.nx;i++){int a=i+(m.nx+1)*j,b=a+m.nx+1;tf(a,a+1,b);tf(b,a+1,b+1);}
 }
 void shadow(Depth&z,V L,int size,float range,V center,bool lid=true){
  z.setup(L,size,size*7/8,range,center);
  for(auto&m:meshes)if(lid||!m.lid)raster<true>(m,z);
 }
 void bakeAO(){
  // Horizon integration on the fixed assembly. Occlusion is attached to the material, never the frame.
  Depth zb;
  int N=7;
  for(int i=0;i<N;i++){
   float a=i*2*pi/N+.28f;
   V d=V(cosf(a),sinf(a),.77f+.14f*sinf(i*4.f)).unit();
   shadow(zb,d,838,195,V(0,0,12),false);
   for(auto&m:meshes)if(!m.lid&&m.mat!=SLATE){
    for(auto&v:m.v){
     V p=zb.project(v.p+v.n*.29f);
     int x=p.x+.5f,y=p.y+.5f;if((unsigned)x>=zb.w||(unsigned)y>=zb.h)continue;
     float delta=zb.d[y*zb.w+x]-p.z;
     float blocked=ss(.10f,.70f,delta)*(.42f+.58f*ss(63,3,delta));
     v.ao*=1-.172f*blocked;
    }
   }
  }
 }
 bool mapMode=false,lidShot=false,clue=false;
 void contact(){
  // Integrate near-field occlusion above the tissue. The heightfield is only
  // used to establish the soft contact penumbra below each overlapping layer.
  Depth tex;shadow(tex,{0,0,1},1430,160,{0,0,6},false);
  static V spokes[50];
  for(int a=0;a<50;a++){float th=2.399963f*a;spokes[a]=V(cosf(th),sinf(th))*(.28f+sq((a+.6f)/50.f)*11.f);}
  for(auto&m:meshes)if(m.mat==LINER||m.mat==LABEL||m.mat==SHELL||m.mat==THREAD){
   for(auto&v:m.v){
    V p=tex.project(v.p);
    float ao=0;
    for(V ang:spokes){
     int x=int(p.x+ang.x*tex.scale+.5f),y=int(p.y+ang.y*tex.scale+.5f);
     if((unsigned)x>=tex.w||(unsigned)y>=tex.h)continue;
     float dz=tex.d[y*tex.w+x]-p.z;
     float r=ang.len();
     ao+=ss(.16f+.43f*r,.35f+2.1f*r,dz);
    }
    v.ao*=expf(-(m.mat==SHELL?1.45f:2.58f)*ao/50.f);
   }
  }
 }
 void buildMap();
 int thumbIndex=-1;
 vector<Vertex> handAtRest;
 V pressPoint;
 float pinch=0,reach=0;
 void sculpt();
 void contactAt(float t);
 void buildTin();
 void makeShell(float x,float y,float scale,float angle,float seed);
 void makeLabel(string name,float x,float y,float ang,float width,float seed);
 void makeStone();
 void makeLid();
 void makeString();
 void grit(bool lid);
 void build(string shot){
  clue=shot=="clue";mapMode=shot=="map"||clue;lidShot=shot=="tin";
  if(mapMode)buildMap();else{
   buildTin();bakeAO();contact();
   if(lidShot){hinged=true;makeLid();hinged=false;sculpt();}
   else shadow(key,keyDir,1800,183,V(0,0,11));
  }
  size_t n=0;for(auto&m:meshes)n+=m.v.size();
  fprintf(stderr,"surface samples %zu\n",n);
 }
 V keyDir=V(-.59,-.51,1).unit();
 V shade(Fragment f,float t,float u,float v);
 void frame(int w,int h,float t);
};


// Growth structure of a pectinid. Each day's shell is laid on the previous growth front.
// Pigment and cross striae use this front rather than a projected texture.
void World::makeShell(float x,float y,float scale,float axis,float seed){
 const bool dad=seed<2;
 const float phase=seed*15.9f;
 // They have settled on different edges. The smaller valve leans towards
 // its mate. Neither the commissure nor the growth rings lie in a plane.
 auto place=[&](V p){
  p.z+=p.x*(dad?-.018f:.039f)+p.y*(dad?-.016f:.009f);
  return (p*scale).rot(axis*deg)+V(x,y,dad?5.07f:4.46f);
 };
 struct Record{float a,r,k,l,pr,fl,rr,scar,wear,dirt;V p;};
 auto shape=[&](float u,float v){
  float edge=fabsf(2*u-1),a=(u-.5f)*(dad?2.46f:2.33f);
  float arc=u*(dad?17.42f:13.86f)+.13f+.27f*sinf(8.f*u+phase)
          +.09f*sin(24*u+phase)+.068f*noise(18*u,seed);
  float phi=2*pi*(arc+.087f*sinf(6.4f*v+phase+9*u)+.032f*noise(7*u,8*v));
  float split=ss(.48f,.79f,v)*ss(.037f,0.f,abs(u-(dad?.323f:.71f)));
  float rib=.5f+.5f*cosf(phi)-.40f*split*bell(sinf(phi*.5f)*3.8f);
  float plate=ss(-.09f,.96f,rib),ribmass=.86f+.44f*noise(17*u+seed,v*1.6f);
  // Broken chips cut across several old growth fronts. Evaluate the
  // older fronts at the surviving radius, never stretch them to fit a chip.
  auto chip=[](float u,float center,float width,float depth){
   float d=(u-center)/width;
   return depth*sat(1.f-abs(d))*(.90f+.12f*sinf(11*d)+.21f*noise(d*12,center*7));
  };
  float bite=dad?chip(u,.218f,.049f,.132f)+chip(u,.253f,.024f,.071f)+chip(u,.813f,.017f,.056f)+chip(u,.569f,.022f,.034f):
                 chip(u,.688f,.057f,.129f)+chip(u,.641f,.026f,.079f)+chip(u,.126f,.048f,.047f);
  float rim=1.f+.037f*(plate-.5f)*ribmass+.006f*cosf(93*u+phase)+.029f*sinf(8*u+phase)
           -.224f*powf(edge,4.65f)+(dad?.048f:-.069f)*(u-.5f)+.007f*noise(128*u,seed);
  float loss=bite+.017f*ss(.16f,.47f,noise(u*72,41*seed))+.007f*nse(u*246,seed);
  float r=v*(rim-loss),front=1-v;
  float start=.48f+.037f*sinf(3.7f*a+phase)+.012f*noise(19*u,seed);
  float renewal=r-start;
  float r0=r+.013f*sinf(3*a+15*r)+.006f*sinf(9*a-19*r)+.006f*noise(6*u,21*r)+.005f*plate;
  float growth=(dad?46.5f:40.2f)*r0+6.f*sq(r0)+.76f*noise(r0*10,phase)+.37f*noise(r0*22,seed*.7f);
  float c=cosf(2*pi*growth),groove=.69f*c+.14f*cosf(4*pi*growth+.77f)+.19f*cosf(2*pi*growth*.259f+1.3f);
  float crest=cosf(phi*5.2f+.54f*sinf(v*11)+.31f*groove);
  float env=powf(max(0.f,sinf(v*2.904f)),.72f)*powf(max(.025f,1.f-powf(edge,1.74f)),.59f);
  float fan=(dad?11.85f:13.f)*env*(.91f+.105f*cosf(a*3.3f+phase))-.66f*v;
  float ridge=(1.14f*plate+.029f*crest-.52f)*(.25f+ss(.0f,.39f,v)*.75f)*ribmass;
  float scar=(.052f+.007f*sinf(47*u+phase))*ss(.008f,.006f,renewal)*ss(-.013f,-.005f,renewal);
  float wear=ss(.012f,.067f,loss)*ss(.051f,.002f,front);
  // Hairline starting at the actual knock in the lip, bifurcating behind it.
  float ex=(dad?.218f:.686f)+(dad?.14f:-.11f)*front+.0037f*sinf(97*front+phase)+.0022f*noise(132*v,seed);
  float line=ss(.0027f,.0002f,abs(u-ex))*ss(.275f,.111f,front);
  line=max(line,.72f*ss(.0019f,.0001f,abs(u-ex+(front-.08f)*.35f))*ss(.08f,.10f,front)*ss(.185f,.120f,front));
  float grit=noise(127*u,168*r),cavity=ss(.363f,.545f,grit+.32f*noise(u*42+phase,29*r)+.064f*(1-plate));
  float small=.064f*groove*(.85f+.69f*noise(27*u,23*r))+.035f*noise(140*u,394*r)+.061f*noise(25*u+3,r*12);
  float fl=ridge+small-.19f*cavity+.92f*scar-.10f*line-.32f*wear;
  float h=fan+fl*(.36f+.64f*ss(.01f,.18f,v))+(.52f+1.5f*front)-.33f*v
          +(.61f*sinf(3.5f*a+phase)-.16f)*v+.23f*ss(.94f,.995f,v)+.35f*bell(renewal*32);
  float xx=(dad?34.9f:32.7f)*r*sinf(a)*(1+.017f*sinf(9*a+phase))+.77f*sinf(4*v+phase)
            +r*(dad?-.91f:1.7f)+sin(a)*powf(edge,2.5f)*(3.6f*sin(v*pi));
  float yy=46.3f*r*cosf(a)*(1+.024f*sinf(a*5.7f+phase))+.41f*plate*v;
  return Record{a,r,phi,growth,plate,groove,crest,line,wear,cavity,V(xx,yy,h)};
 };
 auto pigmentation=[&](Record s){
  float u=s.a,r=s.r,p=s.pr;
  float grain=noise(u*311,r*528),ribs=noise(19*u+seed,r*1.9f),fibres=noise(u*86,r*18);
  float stops=noise(s.l*.23f+seed,u*2+3)+.32f*noise(s.l*.84f,u*4.5f);
  float freckle=noise(u*42+70,r*43),wash=noise(u*6+8*seed,r*5+92);
  V warm=dad?hex(0x8d4931):hex(0xac6157),cream=dad?hex(0xf3dfbe):hex(0xf8ebd3);
  float stripes=ss(.07f,.43f,ribs+wash*.53f+stops*.29f+.16f*freckle);
  float mottled=ss(.09f,.45f,noise(15*u+phase,22*r)+.36f*ribs+.39f*freckle+.48f*wash);
  float body=.18f+.37f*ss(.52f,.02f,r)+.22f*(1-p)+.39f*ss(.69f,.98f,r)+.12f*abs(u);
  float banding=.18f*ss(.22f,.36f,noise(4*u+seed,23*r)+.3f*freckle)+.16f*ss(.17f,.36f,noise(23*u+seed,3*r)+.3f*ribs)*ss(.38f,.98f,r);
  float blush=sat(body*(.17f+stripes*.66f+.63f*mottled)+.14f*stops+.035f*sinf(21*r)+.094f*wash+.076f*s.fl+banding);
  V col=mix(cream,warm,blush);
  float soil=ss(.16f,.48f,noise(u*8+phase,r*9)+.42f*noise(33*u,38*r)+.29f*freckle+.24f*grain);
  float groove=1-p;
  col=mix(col,hex(0x624a2d),sat(soil*(.08f+.54f*groove+.21f*ss(.4f,.1f,r))+.45f*s.dirt+.16f*groove*ss(.9f,1.f,r)));
  col*=.97f+.139f*fibres+.17f*grain+.097f*stops+.17f*wash+.08f*ribs+.034f*s.rr-.093f*s.fl+.10f*freckle;
  col=mix(col,hex(0xece0bf),sat(s.wear*(.87f+.44f*grain)+.24f*p*ss(.26f,.46f,freckle+.31f*wash)));
  col=mix(col,hex(0x34281c),.81f*s.scar);
  float xx=s.p.x,yy=s.p.y;
  // The child painted them separately. Age exposes the high points of the ribs
  // first. Small surviving pools of pigment remain sheltered against the lips.
  float X=xx+.11f*sinf(yy*4+phase)+.065f*grain+(dad?.3f:-.7f);
  float Y=yy+.095f*sinf(xx*2+.5f*phase)+.09f*freckle+(dad?.071f:-.116f)*xx+(dad?-.2f:1.2f);
  float eyeA=len((X+(dad?6.81f:6.03f))*1.06f,(Y-21.2f-.07f*X)*.89f)-1.14f;
  float eyeB=len((X-(dad?6.97f:6.14f))*.96f,(Y-(dad?21.2f:20.4f))*.76f)-(dad?1.06f:1.24f);
  auto curve=[&](float xp){return (dad?30.2f:30.6f)-(dad?.045f:.066f)*sq(xp-.14f)+.044f*xp+.188f*sinf(.67f*xp+seed);};
  float lo=dad?-7.9f:-6.32f,hi=dad?8.06f:6.61f,tx=clamp(X,lo,hi);
  float smile=len(X-tx,Y-curve(tx))-(.64f+.101f*cosf(.98f*X)+.19f*noise(.86f*X,4));
  float mark=min(min(eyeA,eyeB),smile)+grain*.19f+fibres*.15f+freckle*.09f;
  float chip=ss(.28f,.45f,grain*.56f+.33f*freckle+.36f*fibres+.45f*noise(4.67f*X,3.38f*Y)+p*.14f);
  if(dad)chip=max(chip,ss(.36f,.08f,len((X-4.06f)*.81f,(Y-curve(X)+.16f)*1.24f)+.19f*grain));
  float strength=ss(.19f,-.13f,mark)*sat(.967f-.043f*s.fl-.054f*grain-.071f*p-.68f*chip);
  V paint=mix(hex(0x271c12),hex(0x4f3729),sat(.41f+.39f*wash+.32f*grain));
  col=mix(col,paint*(.89f+.29f*grain),strength);
  return col;
 };
 int nx=seed<2?815:590,ny=seed<2?520:393;
 if(lidShot){nx*=.57f;ny*=.57f;}
 grid(nx,ny,SHELL,[&](float u,float v){
  Record s=shape(u,.0001f+v*.9999f);V col=pigmentation(s);
  float spec=(.057f+.042f*s.pr+.047f*noise(u*55,v*170))*(1-.71f*s.wear-.46f*s.dirt);
  float ao=.81f+.19f*s.pr;ao*=.91f+.09f*ss(.01f,.22f,v);
  return Vertex(place(s.p),col,spec,ao);
 });
 // Worn layered lip below the last growth ring.
 grid(nx,12,SHELL,[&](float u,float v){
  auto s=shape(u,1);V p=s.p;
  float c=.7f+.2f*cosf(v*2*pi*3.2f+.8f*sinf(62*u))+.17f*noise(173*u,10*v);
  p.z-=.76f*v+v*.24f*s.pr;
  p.x*=1-.016f*sq(v);p.y*=1-.016f*sq(v);
  return Vertex(place(p),pigmentation(s)*c,.048f,.81f);
 });
 for(int sign:{0,1}){
  grid(ny,14,SHELL,[&](float u,float v){
   auto s=shape(sign,u);V p=s.p;
   V p2=p; p2.x*=1-v*.08f; p2.z=mix(p.z,0.f,v);p2.y+=v*.28f;
   return Vertex(place(p2),pigmentation(s)*(.67f+.25f*noise(u*330,v*8)),.055f,.93f-.5f*v);
  },sign);
  grid(128,78,SHELL,[&](float u,float v){
   float h=(sign?1:-1);
   float x=h*u*(9.6f+1.6f*v)+.14f*sinf(v*7.f),y=v*(8.55f-4.95f*powf(u,2.5f))+2.45f*u-.91f+.24f*noise(32*u,v);
   float chip=ss(.83f,1.f,u);
   x+=.51f*chip*noise(31*v+seed,42*u);
   float f=sinf(5.4f*x-y*1.5f)+.37f*noise(x*11,y*9),z=.85f+.072f*f+1.71f*v*(1-u)+.47f*sinf(u*pi)+.19f*sinf(v*12);
   V p(x,y,z);
   V col=mix(hex(0xce835f),hex(0xf7dcaf),sat(.46f+.17f*f+.44f*noise(x*.8f,y*3)));
   float tarnish=ss(.03f,.54f,noise(x*.58f+seed,1.65f*y)+.54f*noise(x*3.6f,y*3.8f)+.37f*ss(4,0,y));
   col=mix(col,hex(0x4d3926),.72f*tarnish+.16f*ss(2,-1,y));
   return Vertex(place(p),col,.054f,.7f);
  },!sign);
 }
}
float blot(float x,float y){
 float coarse=noise(.1f*x,.1f*y),mid=noise(.47f*x,.47f*y),g=noise(x*2.8f,y*2.8f);
 return coarse*.48f+mid*.32f+g*.22f+.14f*noise(8*x,8*y);
}
// Thin crumpled wrapping compresses differently under the two valves.
// A puckered return runs along the seam where water wicked in under the lid.
float wrinkle(float x,float y){
 float h=.18f*noise(x*.13f,y*.16f);
 auto pinch=[&](float a,float b,float strength){
  float t=(a+.61f*noise(.23f*b,strength)+.86f*sin(.16f*b+strength*2.51f));
  float weight=ss(31,4,abs(b));
  float pinch=.74f+.38f*noise(b*.21f,strength)+.25f*noise(.43f*b,.32f*a);
  float side=ss(.3f,7.f,b)*ss(22,11,b);
  h+=weight*strength*(pinch*bell(t*.82f)-.22f*bell((t-2.f)*.56f)
       +side*.64f*bell((t-b*.38f)*1.34f)-side*.32f*bell((t-b*.37f+.88f)*.91f));
 };
 pinch(.67f*(x+49)+.74f*(y-7),.74f*(x+49)-.67f*(y-7),1.64f);
 pinch(.36f*(x-3)-.93f*(y+17),.93f*(x-3)+.36f*(y+17),1.07f);
 pinch(.86f*(x-54)+.51f*(y+7),.51f*(x-54)-.86f*(y+7),1.88f);
 pinch(.56f*(x-3)+.83f*(y-27),.83f*(x-3)-.56f*(y-27),1.11f);
 return h;
}
float tissue(float x,float y){
 float q=noise(x*.081f,y*.082f);
 float a=fabsf(noise(.092f*x+6,.057f*y+3)+.10f*noise(x*.24f,y*.31f));
 float w=sdrect(x,y,66,36,6);
 float bulk=1.76f*q+1.96f*a+.51f*noise(x*.26f,y*.19f)+.036f*noise(2*x,1.3f*y)+.015f*noise(7*x,8*y)+wrinkle(x,y);
 float under=max(ss(26,17,len(x+23,y+14)),ss(19,11,len(x-20,y-1)));
 return 3.06f+bulk*(1-.71f*under)+ss(-8,6,w)*(3.1f+2.32f*noise(.19f*x,.14f*y)+3.05f*noise(x*.084f,y*.056f));
}
void World::makeLabel(string name,float x,float y,float ang,float width,float seed){
 Paint paper(width+3,16,23,1);
 paper.tooth=.178f;paper.drag=.082f;paper.child=.72f;
 bool dad=seed<2;
 paper.text(name,V(dad?-12.72f:-6.39f,dad?-3.7f:-3.25f),dad?7.4f:7.25f,.84f,hex(0x2b2920),dad?-.014f:-.047f,.99f);
 const float zbase=3.94f;
 auto coord=[&](float u,float v){
  float ax=(u-.5f)*width,ay=(v-.5f)*13.24f;
  float ex=(noise(.8f*ay,seed)+.31f*noise(ay*4,8))*.47f;
  float ey=(noise(.45f*ax,seed)+.57f*noise(3*ax,7+seed))*.46f;
  float nx=fabsf(2*u-1),ny=fabsf(2*v-1);
  float corner=dad?ss(.70f,1.f,u)*ss(.51f,1.f,v):ss(.50f,.015f,u)*ss(.57f,1.f,v);
  ax+=(ex+1.f*ss(.68f,1.f,v))*(.14f+.89f*nx)+(dad?-2.8f:1.59f)*corner;
  ay+=(ey+.33f*cosf(.42f*ax))*(.21f+.81f*ny)-1.64f*corner+.24f*nx*sin(ay);
  float cut=dad?ss(.85f,1.f,v)*bell((ax+11)*1.47f):ss(.22f,.01f,v)*bell((ax-6)*1.35f);
  ay+=(dad?-1.28f:1.56f)*cut;
  float crease=(dad?.59f:-.72f)*ax+.77f*ay-(dad?10.83f:7.83f);
  float z=.38f*sinf(ax*.25f+seed)+.18f*noise(.42f*ax,.16f*ay)+1.24f*sq(nx)*(.48f+.49f*sinf(.39f*ay+seed))+.71f*powf(ny,5)*(.6f+.23f*sinf(.51f*ax+seed));
  z+=max(0.f,crease)*.85f-.29f*bell(crease*1.37f)+.14f*noise(ax*.46f,ay*.4f);
  return V(ax,ay,z);
 };
 grid(int(width*17),220,LABEL,[&](float u,float v){
  V p=coord(u,v);float a=p.x,b=p.y;
  float stain=blot(a+70*seed,b+10)+.05f*noise(11*a,11*b);
  float edge=ss(.24f,.02f,min(min(u,1-u)*2,min(v,1-v)))+.18f*ss(.044f,.005f,min(min(u,1-u)*2,min(v,1-v)));
  float tide=(dad? .37f*a+b+7.1f: -.45f*a-b+5.8f)+2.21f*stain+.27f*noise(3*a,3*b);
  float sepia=ss(1.4f,-2.5f,tide)*.44f+bell(tide*2.56f)*.21f;
  float abrasion=ss(.19f,.38f,stain+.36f*noise(a*4.2f,b*4.3f)+.24f*edge);
  float crease=(dad?.59f:-.72f)*a+.77f*b-(dad?10.83f:7.83f);
  V paperCol=mix(dad?hex(0xe4d0a9):hex(0xe1c899),hex(0x80512c),
                 sat(.44f*stain+.46f*edge+.15f*noise(4*a,4*b)+sepia+.29f*abrasion+.17f*bell(crease*2.73f)));
  paperCol*=.99f+.084f*noise(2*a,12*b)+.11f*noise(9*a,11*b);
  V pigment=paper.get(a,b);
  V col=paperCol*mix(pigment,V(1),sat(.028f+.24f*abrasion+.47f*sepia+.088f*noise(4*a,2.3f*b)));
  p.z+=zbase+.018f*noise(a*4,b*5);
  V p1=V(x,y)+p.rot(ang*deg);
  p1.z=max(p1.z,tissue(p1.x,p1.y)+.134f+.18f*abs(v-.5f));
  return Vertex(p1,col,.018f);
 });
}


// Constant-speed walk around a rolled corner. The painted stripes, hems and
// rolled wire all follow the original die, including small dents in its sides.
V around(float u,float inset=0){
 float r=10.f-inset,a=64,b=35.5f,c=10*pi*.5f;
 float l=u*4*(a+b+c);
 if(l<2*a)return {-a+l,-b-r};
 l-=2*a;
 if(l<c){float q=l/c*pi*.5f;return {a+r*sinf(q),-b-r*cosf(q)};}
 l-=c;if(l<2*b)return {a+r,-b+l};
 l-=2*b;
 if(l<c){float q=l/c*pi*.5f;return {a+r*cosf(q),b+r*sinf(q)};}
 l-=c;if(l<2*a)return {a-l,b+r};
 l-=2*a;if(l<c){float q=l/c*pi*.5f;return {-a-r*sinf(q),b+r*cosf(q)};}
 l-=c;if(l<2*b)return {-a-r,b-l};
 l-=2*b;float q=l/c*pi*.5f;return {-a-r*cosf(q),-b-r*sinf(q)};
}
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
// Give the strip nearest the macro lens enough samples to resolve the folds
// of metal and the chipped edge of the paint. Parametric distance itself stays
// continuous right round both back corners.
inline float perimeter(float u){
 constexpr float a=.5f,b=.5f+128.f/(4.f*(64.f+35.5f+5.f*pi));
 if(u<.248f)return a*(u/.248f);
 if(u<.838f)return mix(a,b,(u-.248f)/.59f);
 return mix(b,1.f,(u-.838f)/.162f);
}
// The broken surfaces have a steel core, a pale primer, repeated oxidation
// and a thin, dark damp boundary. All fields live on the rolled metal.
struct Scab { V c;float shine,h,shade; };
Scab ageing(Finish paint,float x,float z,float bed,float chip,float seed){
 float coarse=noise(.132f*x+seed,z*.128f);
 float change=noise(.51f*x+seed,z*.64f);
 float warp=.28f*change+.19f*noise(.72f*x+3.f,1.13f*z);
 float y=z+warp;
 float crust=noise(1.41f*x+seed,y*1.93f)+.39f*noise(3.74f*x+2.7f,3.84f*y);
 float pepper=noise(7.01f*x+seed,5.84f*z),granule=noise(3.74f*x,4.31f*z+seed);
 float mark=bed+.26f*coarse+.29f*change+.32f*crust+.19f*granule+.126f*pepper;
 float raw=ss(.39f,.57f,mark+.68f*chip);
 float iron=ss(.49f,.68f,mark+.51f*chip);
 float oxide=ss(.42f,.78f,mark+.49f*chip+.17f*pepper);
 float dark=ss(.54f,.88f,mark+.23f*chip+.11f*coarse-.14f*crust);
 float salt=ss(.37f,.53f,.61f*granule+.52f*pepper+.32f*crust+.11f*change+.13f*bed);
 float chalk=sat(salt*.71f+.20f*ss(.02f,.24f,coarse+.14f*change)*(1-dark));
 V c=mix(paint.col,hex(0xb2a477),.31f*chalk);
 V primer=mix(hex(0x9a764b),hex(0xdfcc9d),sat(.51f+.73f*pepper+.38f*crust));
 c=mix(c,primer,.77f*raw);
 V flake=mix(hex(0x673119),hex(0xa95823),sat(.47f+crust+.64f*granule-.52f*dark));
 V core=mix(hex(0x271d1c),hex(0x4e2d21),sat(.44f+.67f*crust+.36f*granule+.26f*pepper));
 c=mix(c,mix(flake,core,dark),iron);
 c=mix(c,hex(0xbfb89d),.64f*salt*ss(.15f,.61f,mark));
 float cleft=bell((mark+.51f*chip-.67f)/.081f)*(1-.31f*salt);
 float drip=ss(.25f,.41f,bed+.29f*change-.21f*crust)*(1.f-iron);
 float dent=ss(.49f,.69f,mark+.36f*chip);
 float h=.017f*granule-.028f*dent+.078f*oxide*(.58f+granule+.61f*pepper)+.036f*cleft+.027f*salt;
 float shine=paint.spec*(1-.74f*iron)*(1-.33f*chalk)+.071f*drip+.033f*raw;
 return {c*(.971f+.26f*pepper+.17f*crust-.29f*cleft-.07f*drip),shine,h,(1-.22f*cleft-.13f*dark)};
}
inline float runMark(float x,float z){
 float path=x-48.f+.28f*noise(.92f*z,5)+.098f*noise(3.f*z,x*.8f)-.024f*(34.f-z);
 return bell(path/(.8f+.17f*noise(x,2*z)))*ss(13.f,24.f,z);
}
inline float rimBuckle(float x){
 return -.23f*bell((x+19.1f)/3.18f)+.11f*bell((x+22.8f)/1.73f)
        -.146f*bell((x-9.6f)/1.83f)-.096f*bell((x-47.4f)/3.63f)+.046f*noise(x*.16f,2);
}
Scab seat(Finish metal,float x,float q,float z,int ring){
 float r=ring*1.417f,a=cosf(q),b=sinf(q);
 float y=z+b*.91f+a*.87f;
 float broken=.68f*bell((x+19.f+r)/(4.8f+.3f*r))+.57f*bell((x-7.87f+.51f*r)/2.4f)
              +.77f*bell((x-48.1f)/3.21f)+.31f*bell((x+47.21f)/8.9f);
 float tide=noise(x*.23f+r,.56f*y)+.31f*noise(x*1.1f,y*1.36f);
 float seat=.254f+.155f*ss(.85f,-.47f,b)+.232f*tide+.131f*noise(x*.047f,2.4f+r);
 float chip=sat(broken+.29f*noise(x*.53f+r,y*.81f)-.082f);
 Scab m=ageing(metal,x,y,seat,chip,r+6.35f);
 // Polished spots survive only at the crown and under the finger's catch.
 float polish=ss(.11f,.43f,tide+.17f*noise(x*.091f,1.7f))*(1-.85f*chip);
 float track=bell((b-.37f-.17f*noise(.38f*x,r+1.f))/.26f)*ss(.1f,.7f,a);
 m.c=mix(m.c,hex(0xc29e69),.26f*track*polish);
 m.shine*=.43f+.29f*track+.41f*polish;
 m.shade*=.675f+.32f*ss(-.37f,.61f,b);
 return m;
}
// A few flakes knocked free from the hem, mixed with angular quartz in the
// groove. Each grain has a shadow and a small physical silhouette.
void World::grit(bool lid){
 Rng rng(lid?593:1983);
 const float pockets[]={-51.6f,-35.f,-17.94f,-10.2f,7.4f,9.1f,18.26f,44.3f,48.21f};
 for(float center:pockets){
  int count=7+int(rng(0,21));
  for(int i=0;i<count;i++){
   float x=center+rng(-3.49f,3.49f)*sq(rng()),y,z;
   float roll=rng(1.15f,2.06f);
   if(lid){
    y=41.92f+rng(-2.8f,2.65f)*rng();z=crown(x,y)+.008f;
   }else{
    y=44.72f+1.02f*cosf(roll);
    z=34.4f+1.02f*sinf(roll)+rimBuckle(x)+.038f*noise(x*.49f,3);
   }
   float radius=.051f+.174f*sq(rng()),thin=rng(.28f,.78f),spin=rng(0,2*pi);
   if(i==2&&center<9)radius*=1.49f;
   V color=mix(hex(0x352216),hex(0xb36a37),rng(.14f,.85f));
   if(rng()>.79f)color=mix(hex(0x82735c),hex(0xd1c090),rng(.47f,.95f));
   grid(7,4,LABEL,[&](float u,float v){
    float a=2*pi*u,rad=radius*v*(.97f+.36f*noise(x+5.1f*u,7*v));
    V d=V(rad*cosf(a),rad*thin*sinf(a),radius*(.82f-.92f*sq(v))-.026f).rot(spin);
    if(!lid)d=d.rotx(roll-1.57f);
    return Vertex(V(x,y,z)+d,color*(.93f+.19f*noise(x+u*20,y+9*v)),.074f,.86f-.32f*v);
   },true);
  }
 }
}
void World::makeStone(){
 grid(850,535,SLATE,[&](float u,float v){
  float x=(u-.5f)*490,y=(v-.5f)*297;
  float n=noise(.078f*x,.117f*y),f=noise(2.6f*x,3*y),k=noise(x*.42f,y*.65f);
  float fissure=ss(.02f,.005f,fabsf(noise(x*.036f,y*.012f)+.065f*k));
  float h=-.9f+.18f*k+.43f*n+.077f*f-.06f*fissure;
  float moisture=ss(-.26f,.22f,-n-.36f*k);
  V stone=mix(hex(0x1b2626),hex(0x4b5145),sat(.38f+.36f*f+.29f*n+.52f*k+.19f*noise(x*.09f+7,y*.07f)));
  float ao=mix(.15f,1.f,ss(-4.f,21,sdrect(x,y,74,45.5,10)));
  return Vertex(V(x,y,h),stone*(1-.7f*fissure),.17f+.32f*moisture,ao);
 });
}
#include "../shells/pose.h"
void World::buildTin(){
 makeStone();
 auto coat=[](float u,float z,float inset,bool outside){
  u=perimeter(u);
  V p=around(u,inset);
  float x=u*450.f,q=noise(x*.29f,z*.52f);
  float dent=.10f*noise(x*.10f,z*.19f)+.011f*noise(x*3.3f,z*3.3f);
  p=around(u,inset+dent);p.z=z;
  V base=outside?hex(0x3d7462):hex(0x547164);
  if(z>30)base=hex(0x386c60);
  if(min(fabsf(z-6.1f),fabsf(z-7.85f))<.36f)base=hex(0xb78c4b);
  float edge=sat(.65f*ss(27,34,z)+ss(8,1,z)+.31f*fabsf(q));
  auto a=enamel(x,z,edge,base,.28f,.6f);
  if(p.y>38){
   float v=p.x,w=ss(38,44,p.y);
   float run=runMark(v,z)*w;
   float scar=ss(.91f,.11f,abs(len((v-57.f)*.51f,z-29.f)-4.1f)+.73f*q)*w;
   float ledge=bell((z-32.71f-.31f*q)/1.47f);
   float pocket=.54f*bell((v+17.7f)/4.29f)+.59f*bell((v-7.9f)/3.47f)+.67f*bell((v-48.2f)/4.38f);
   float below=ss(14,32,z)*(.20f+.38f*ledge+.41f*pocket+.11f*noise(.41f*v,.11f*z));
   float flake=ss(.4f,.95f,below+.19f*q+.31f*scar);
   Scab m=ageing(a,v,z,.007f+below*.55f,sat(.47f*scar+.34f*run+.48f*flake),9.036f);
   float wet=ss(.32f,.47f,noise(v*.124f,z*.07f)+.17f*noise(v*.89f,.24f*z)+.24f*ledge);
   m.c=mix(m.c,hex(0x392319),.72f*run);
   m.c*=1-.24f*wet;
   p.y+=m.h*w;
   return Vertex(p,m.c,m.shine+.075f*wet,m.shade*(.85f+.14f*ss(2,32,z)));
  }
  return Vertex(p,a.col,a.spec,.85f+.14f*ss(2,32,z));
 };
 for(int k=0;k<2;k++)grid(2080,137,TIN,[&](float u,float v){return coat(u,.18f+34.15f*v,k?1.41f:.27f,!k);},k==0);
 auto bead=[&](float z,float inset,float rad){
  grid(z>30?2890:1510,z>30?32:17,RIM,[&](float u,float v){
   u=perimeter(u);
   float x=u*450.f,a=v*2*pi;

   float r=rad+.037f*noise(u*1081,v*27)+.034f*noise(u*107,19*v);
   V p=around(u,inset-r*cosf(a));p.z=z+r*sinf(a)+.09f*noise(u*57,z);
   auto metal=enamel(x,v*4+z,1,hex(0xbba982),.83f,.57f);
   if(z>30&&p.y>38){
    float w=ss(38,43,p.y);
    Scab m=seat(metal,p.x,a,z,z>32?2:3);
    float tuck=rimBuckle(p.x)*w;
    p.z=z+r*sinf(a)+tuck+.038f*noise(p.x*.49f,3)+m.h*sinf(a);
    p.y+=m.h*cosf(a)+.52f*tuck;
    return Vertex(p,m.c,m.shine,m.shade*(.86f+.14f*sinf(a)));
   }
   return Vertex(p,metal.col,metal.spec,.86f+.14f*sinf(a));
  });
 };
 grit(false);
 bead(34.4f,.78f,1.02f);bead(.68f,.84f,1.02f);bead(31.f,.29f,.39f);
 grid(380,256,TIN,[&](float u,float v){
  float x=2*u-1,y=2*v-1;V p(x*72.3f,y*43.5f,.54f);
  if(fabsf(p.x)>64){float s=(fabsf(p.x)-64)/8.3f;p.y=y*(35.3f+8.2f*sqrtf(max(0.f,1-s*s)));}
  auto a=enamel(p.x,p.y,.5f,hex(0x6b6046),.14f,.9f);return Vertex(p,a.col,a.spec,.65f);
 });
 grid(910,621,LINER,[&](float u,float v){
  float x=141*(u-.5f),y=83.6f*(v-.5f);
  float edge=sdrect(x,y,70.6f,41.7f,9);
  if(edge>0){
   x-=copysignf(.8f*edge*ss(61,69,fabsf(x)),x);y-=copysignf(edge*ss(32,41,fabsf(y)),y);
  }
  float ruff=ss(-4,2,edge);
  x+=.91f*ruff*noise(y*.69f,x*2);y+=.87f*ruff*noise(x*.61f,y*2);
  float h=tissue(x,y);
  float s=blot(x+212,y-15),n=noise(x*4,y*4),wet=ss(-12.f,0.f,edge+3*noise(x*.24f,y*.18f));
  float stain=ss(.03f,.25f,s+.28f*wet);
  V col=mix(hex(0xbda681),hex(0x57391f),.43f*stain+.45f*wet);
  col=col*(.91f+.23f*n+.29f*s+.12f*noise(.5f*x,.57f*y));
  float brine=noise(x*.086f+26,y*.073f)+.48f*noise(x*.24f,y*.182f)+.23f*noise(1.4f*x,1.5f*y);
  float salts=ss(.42f,.49f,brine)*ss(-31.f,-3.f,edge);
  col=mix(col,hex(0x7c4b2e),.24f*salts);
  col*=1.f-.095f*ss(.072f,.017f,fabsf(brine-.383f))*ss(-23.f,0.f,edge);
  float seam=sdrect(x,y,57.f,30.f,20.f)+6.f*noise(x*.061f,y*.075f)+2.8f*s+.66f*n;
  float pool=len(.77f*(x+51),y-21)-15.9f+4.33f*s+.29f*n;
  float moisture=ss(-1.9f,2.46f,seam)+.44f*ss(-8,-.1f,seam)+.54f*ss(2.5f,-5.f,pool);
  float wick=bell(seam*1.97f)+.51f*bell((seam+2.2f)*3.2f)+.93f*bell(pool*2.9f);
  float mould=ss(.216f,.429f,.61f*noise(1.6f*x,1.6f*y)+.67f*s+.48f*n+.24f*noise(.23f*x,.31f*y));
  float valleys=ss(.11f,-.36f,wrinkle(x,y));
  col=mix(col,hex(0x492b19),sat(.25f*moisture+.38f*wick+.14f*valleys+.29f*mould));
  col=mix(col,hex(0x39412e),moisture*ss(.19f,.52f,brine+.32f*s)*.21f);
  col*=.96f+.14f*noise(6*x,1.11f*y)+.082f*noise(1.88f*x,6.8f*y)+.19f*ss(.47f,1.44f,wrinkle(x,y));
  return Vertex({x,y,h},col,.017f,1-.36f*wet-.10f*valleys);
 });
 // Remnants of the wrapper fold back from two walls. The torn flap has
 // a separate, bright fibre edge and sheds a close shadow on the layer below.
 for(int side:{-1,1})grid(384,126,LINER,[&](float u,float v){
  float t=2*u-1,fade=ss(1.f,.70f,abs(t)),k=side<0?1.f:-1.f;
  float y=(side<0?-2.f:-15.f)+t*(side<0?34.f:23.8f);
  float span=(side<0?14.8f:10.7f)*(1.01f-.34f*t*t+.16f*sinf(5*t+side)+.07f*noise(9*t,side));
  float border=ss(.74f,1.f,v);
  float x=side*(69.f-v*span-1.4f*noise(t*4.1f,v*.68f)-border*(.61f*noise(t*74,7*side)+.25f*noise(t*188,side)));
  y+=v*v*(k*3.05f+1.81f*sin(4*t+side))+.21f*noise(v*43,t*6);
  float line=6.77f*t+3.82f*v+.78f*noise(6*t,3*v)+1.48f*side;
  float fold=bell(1.91f*(line+1.64f))+.69f*bell(3.16f*(line+2.53f))-.52f*bell(2.9f*(line+1.11f));
  float rib=ss(.18f,.023f,abs(noise(5*t+side,2.4f*v)+.08f*noise(18*t,4*v)));
  float n=blot(x+75*side,y+98);
  float z=tissue(x,y)+fade*(.19f+2.19f*fold+.66f*rib+.13f*noise(t*31,v*17)+.21f*sin(9.41f*v+7*t)
      +border*(.68f+.42f*sin(11*t)+.51f*noise(t*22,v*4)))-(1-fade)*.51f;
  V c=mix(hex(0xbaa381),hex(0x654124),sat(.3f+.84f*n+.36f*(1-v)+.33f*ss(.35f,.42f,n+.23f*rib)));
  c*=.87f+.14f*noise(x*5,y*6)+.18f*ss(.977f,1.f,v)+.12f*fold;
  return Vertex({x,y,z},c,.021f,.89f);
 },side<0);
 // The flecks that have worked loose through decades in the roots. Tiny quartz
 // grains and rust flakes lie above the tide mark, casting their own occlusion.
 Rng sand(201);
 for(int cluster=0;cluster<84;cluster++){
  float x0=sand(-65,63),y0=sand(-35,35);
  if(cluster>=51){
   float u=sand(-pi,pi);
   if(cluster<62){x0=-23+26*cosf(u);y0=-10+22*sinf(u);}
   else if(cluster<71){x0=19+17*cosf(u);y0=3+15*sinf(u);}
   else if(cluster<77){x0=sand(-57,57);y0=sand(31,37);}
   else{x0=(cluster%2?1.f:-1.f)*sand(59,65);y0=sand(-28,28);}
  }
  int n=cluster<13?28:cluster<51?13:38;
  V core=mix(hex(0x552718),hex(0xbd8b55),sand(.07f,.69f));
  for(int i=0;i<n;i++){
   float t=sand(-pi,pi),r=10.f*sq(sand());
   float x=x0+.72f*r*cosf(t),y=y0+.65f*r*sinf(t);
   if(sdrect(x,y,67,39,8)>0)continue;
   float a=sand(.047f,.259f)+.32f*powf(sand(),12),b=a*sand(.40f,1.35f),h=a*sand(.32f,1.13f);
   float z=tissue(x,y)+.006f;
   V c=mix(core,hex(0xf1dbac),sq(sand()));
   float hue=sand(0,2*pi);
   grid(6,3,LABEL,[&](float u,float v){
    float f=u*2*pi+v*.68f,rad=v*(.94f+.27f*noise(u*4+x,v*6+y));
    V p=V(x,y,z)+V(a*rad*cosf(f),b*rad*sinf(f),h*(1-.76f*sq(v))-.053f*powf(v,8)).rot(hue);
    return Vertex(p,c*(.91f+.22f*noise(x+6*u,21*v)),.26f,.81f);
   },true);
  }
 }
 // Rust delaminated under the leaking front lip has collected against
 // the return of the wrapper, with a few fragments down inside the tin.
 for(int j=0;j<48;j++){
  float x=j<31?sand(32.f,59.f):sand(-65.f,-58.f);
  float y=j<31?sand(29.f,38.f):sand(-13.f,15.f);
  float w=.19f+1.03f*powf(sand(),2.53f),a=sand(-pi,pi),s=sand(.4f,1.25f);
  V center(x,y,tissue(x,y)+.064f);
  V oxide=mix(hex(0x2f2118),hex(0x94512e),sand(.06f,.77f));
  grid(10,6,TIN,[&](float u,float v){
   float t=2*u-1;
   V p=V(t*w,.74f*w*(v-.51f)*s*(1.15f-.55f*sq(t)+.47f*noise(9*u,j)),w*(.058f+.29f*sq(t)+.073f*noise(7*u,4*v))).rot(a);
   return Vertex(center+p,mix(oxide,hex(0x57705c),.54f*ss(.29f,.35f,noise(5*u,4*v))),.083f,.61f);
  });
 }
 // Loose flakes include a pale wedge from the large shell lip. Real
 // thickness, so the specks pick up the same moving glints as the valves.
 for(int j=0;j<15;j++){
  float x=j==0?-43.1f:j<6?sand(-47,-40):j<10?sand(23,31):sand(52,65);
  float y=j==0?6.44f:j<6?sand(4,9):j<10?sand(13,19):sand(16,34);
  float w=j==0?2.43f:sand(.32f,1.12f),a=sand(-pi,pi);
  V center(x,y,tissue(x,y)+.076f);
  grid(21,11,SHELL,[&](float u,float v){
   float s=2*u-1;
   V p=V(w*s,w*(v-.5f)*(.26f+1.22f*ss(1.f,.21f,abs(s))+.12f*noise(11*u,j)),
         w*(.08f+.27f*ss(1.f,.21f,abs(s))+.09f*cosf(5*s)-.12f*v)+.052f*noise(31*u,8*v)).rot(a);
   return Vertex(center+p,mix(hex(0x9e7050),hex(0xd6c4a2),sat(.59f+.17f*cosf(17*v)+.4f*noise(13*u,16*v))),.038f,.88f);
  });
 }
 // A few desiccated fibres caught in the wrapping, curved around folds.
 for(int j=0;j<23;j++){
  float x=j<9?sand(-62,-43):j<16?sand(41,60):sand(-34,9);
  float y=j<9?sand(-11,19):j<16?sand(-27,23):sand(26,34);
  float span=sand(3.1f,14.4f),a=sand(-2.8f,2.8f),bend=sand(.81f,2.9f),width=sand(.055f,.23f);
  V tint=mix(hex(0x503016),hex(0xcfb083),sand());
  grid(43,4,LINER,[&](float u,float v){
   float t=u-.5f;
   V p=V(x,y)+V(span*t,bend*sin(t*6.2f+j)+.22f*sin(17*t+j)+(v-.5f)*width*(1.f-sq(t*1.94f))).rot(a);
   p.z=tissue(p.x,p.y)+.042f+.11f*sin(pi*v)+.087f*t+.17f*powf(abs(t*2),8);
   return Vertex(p,tint*(.93f+.33f*noise(u*36,j)),.015f,.81f);
  });
 }
 makeString();
 makeShell(-29.2f,-32.4f,1.025f,-15.f,.71f);
 makeShell(26.7f,-11.4f,.71f,23.5f,3.93f);
 makeLabel("Daddy",-22.3f,22.3f,10.5f,35.6f,.71f);
 makeLabel("Me",24.3f,25.1f,-19.f,21.f,3.93f);
 settleShells(*this);
}
void World::makeString(){
 // A thin, tired school hair ribbon looped into a knot alongside the shells.
 // The warp threads are separate from the glossy weave raised at each edge.
 auto ribbon=[&](V a,V b,V c,V d,float w,float h,float twist,float phase){
  auto cost=[&](float t){
   float s=1-t;
   return a*(s*s*s)+b*(3*s*s*t)+c*(3*t*t*s)+d*(t*t*t);
  };
  grid(223,40,THREAD,[&](float u,float v){
   V p=cost(u),dir=(cost(u+.0003f)-cost(u-.0003f)).unit();
   V side=V(0,0,1).cross(dir).unit();
   float v0=v*2-1,theta=twist*sinf(pi*u+.38f)+.22f*sinf(13*u+phase)+.08f*sin(29*u+phase);
   float snag=bell((u-.68f)*27.f)*ss(.3f,.94f,v0);
   float transverse=sin(27*u+phase+.73f*v0)+.45f*cosf(49*u+1.2f*v0);
   float edge=ss(.84f,.96f,fabsf(v0));
   p+=side*(.5f*v0*w*(1.f-.26f*snag+.027f*noise(81*u,phase))*cosf(theta));
   p.z+=.5f*v0*w*sinf(theta)+h*sinf(pi*u)+.23f*cosf(4.f*v0+phase+4.f*u)+.024f*sinf(66*v);
   p.z=max(p.z,tissue(p.x,p.y)+.13f);
   p.z+=.118f*transverse+.038f*noise(u*86,v*4)+.05f*snag;
   float dirt=ss(.05f,.56f,noise(11*u+phase,4*v)+.41f*noise(73*u,16*v)+.36f*noise(224*u,48*v));
   float wear=ss(.07f,.46f,noise(19*u,4*v+phase)+.32f*transverse+.39f*noise(61*u,23*v));
   float brightness=.87f+.106f*sinf(78.f*v)+.102f*noise(263*u,21*v)+.16f*edge;
   V dye=mix(hex(0x771b17),hex(0xb05843),sat(.1f+.51f*noise(11*u,5*v)+.27f*edge+.43f*wear));
   dye=mix(dye,hex(0x482612),dirt*.58f);
   return Vertex(p,dye*brightness,.04f+.035f*wear,.85f);
  });
 };
 // One tail is trapped under the smaller shell. The other has come free.
 // A compressed flat loop turns inside-out at the knot and folds on itself.
 ribbon({42,14,4.8f},{34,11,4.12f},{22,7,3.84f},{16,7,3.64f},3.46f,.27f,.29f,.6f);
 ribbon({42,14,5.6f},{49,11,5.8f},{47,2,4.31f},{54,-3,4.93f},3.67f,-.16f,.49f,.8f);
 ribbon({54,-3,4.93f},{62,-4,5.89f},{52,11.1f,6.12f},{42.7f,14.4f,5.77f},3.47f,.16f,-.78f,2.25f);
 ribbon({43,15,5.9f},{54,15.1f,4.91f},{52.1f,17.3f,4.23f},{44,16.7f,5.5f},3.3f,.75f,-1.13f,1.4f);
 ribbon({42.7f,14.1f,5.86f},{40.7f,20.1f,5.4f},{43.1f,27.f,4.75f},{55.3f,30.2f,4.43f},3.56f,-.14f,.91f,.47f);
 ribbon({44.6f,14.2f,5.27f},{47,20,4.11f},{61,18,4.7f},{61.4f,25.7f,4.26f},3.37f,.26f,-.46f,2.3f);
 ribbon({40.86f,12.46f,5.48f},{42,10.3f,8.05f},{45,15.51f,8.45f},{42.83f,17.32f,5.08f},4.7f,.31f,.53f,.31f);
 // Faded blunt ends. Avoid a cut ribbon looking like the edge of a solid object.
 Rng lint(827);
 for(int n=0;n<46;n++){
  float x=n<23?55.3f:61.4f,y=n<23?30.2f:25.7f;
  V d=n<23?V(.962f,.265f):V(.042f,.99f),b(-d.y,d.x);
  float f=lint(-1.48f,1.48f),wave=lint(-.16f,.16f),reach=lint(.59f,2.46f)+.44f*sq(f);
  V base=V(x,y,n<23?4.43f:4.26f)+b*f;
  base.z=max(base.z,tissue(base.x,base.y)+.16f);
  V col=mix(hex(0x792622),hex(0xb26342),lint(.06f,.59f));
  grid(7,2,THREAD,[&](float u,float v){
   V p=base+d*(reach*u-.18f)+b*((v-.5f)*.071f+wave*sinf(4*u));
   p.z=max(p.z+.15f*cosf(2.9f*f+u)-.21f*u,tissue(p.x,p.y)+.054f);
   return Vertex(p,col,.035f);
  });
 }
}
inline float pow5(float x){float p=x*x;return p*p*x;}
inline float gauss(float x){return expf(-x*x);}
V World::shade(Fragment f,float t,float u,float v){
 if(f.dep>=9999)return hex(0x162427);
 V p=f.p,n=f.n.unit(),view=(cam.eye-p).unit();
 if(n.dot(view)<0)n=-n;
 float ndv=sat(n.dot(view));
 V r=n*(2*ndv)-view;
 float hL=ss(.25f,.92f,t),golden=mapMode?.13f:lidShot?.0f:hL;
 float open=lidShot?ss(.04f,1.3f,angle):1.f;
 float inside=ss(-1.f,-3.f,sdrect(p.x,p.y,74.f,45.f,10.f))*ss(36,32,p.z);
 float lum=1-inside*(1-open)*.982f;
 if(lidShot&&(f.mat==TIN||f.mat==RIM||f.mat==GLASS)){
  V d=p-pressPoint;
  V q(d.x,ct*d.y+st*d.z,ct*d.z-st*d.y);
  // The nail slips off and reseats. The small dark contact edge disappears
  // before the broader moving penumbra has cleared the metal.
  float occ=expf(-sq((q.x-5.f)/13.3f)-sq((q.y-1.6f)/6.43f)-sq((q.z+.46f)/5.66f));
  float touch=expf(-sq(q.x/5.7f)-sq((q.y-.47f)/1.16f)-sq((q.z+.28f)/1.96f));
  float crease=expf(-sq(q.x/3.21f)-sq((q.y-.64f)/.62f)-sq((q.z+.15f)/.99f));
  lum*=1.f-reach*(.29f+.13f*pinch)*occ;
  lum*=1.f-pinch*(.51f*touch+.41f*crease);
 }
 float keyAmt=.08f+2.38f*golden;
 V keyC=V(1.17f,.72f,.322f)*keyAmt;
 float zNoon=sat(n.z*.53f+.55f);
 V amb=mix(V(.055f,.081f,.082f),V(.51f,.734f,.85f),zNoon)*(.72f-.18f*golden);
 float x=p.x,y=p.y,z=p.z;
 float g1=1.f;
 if(!mapMode){
  float wind=sin(4.4f*t)+.36f*sinf(11.3f*t);
  float X=x+.58f*z+9.f*t+wind,Y=y+.48f*z+2.f*wind;
  float leaf=noise(.0212f*X+1.5f,.027f*Y+5.5f)+.42f*noise(.047f*X+.6f,.051f*Y+5.8f)+.10f*noise(.126f*X,.11f*Y+.20f*t);
  float gap=ss(-.27f,.11f,leaf)+.44f*ss(.12f,.43f,leaf);
  float wave=.49f*sinf(Y*.21f+X*.07f+1.78f*sinf(X*.082f-t*4.5f)+2*pi*t)+.27f*sinf(X*.36f+Y*.13f+12*t)+.52f*noise(X*.082f+2*t,Y*.09f);
  float caustic=sq(ss(.17f,.75f,wave));
  float pupil=gauss((X-8.f)*.018f)*gauss(Y*.023f);
  float K=sat(n.dot(keyDir));
  float occl=K<.01f?0:key.visible(p+n*.23f,.20f,2.9f,12);
  if(K>.01f&&(f.mat==LINER||f.mat==LABEL||f.mat==THREAD||f.mat==TIN)){
   float s2=key.visible(p+n*.82f,.32f,12.f,20);
   occl=.26f*occl+.43f*s2+.31f*key.visible(p+n*1.34f,.4f,23.f,20);
  }
  float sweep=ss(-22.f,27.f,(.67f*X+Y+8*wind+34.f+52.f*(t-.62f)));
  float shaft=gauss((.68f*X-Y-72.f+85.f*t+4.f*wave)/17.f);
  g1=(.11f+.64f*gap+.11f*pupil+.39f*caustic+.49f*shaft)*occl*(.44f+.63f*sweep);
  float shadow=ss(-.27f,.32f,leaf);
  amb=amb*(.61f+.28f*shadow+.19f*caustic+.13f*sweep+.29f*shaft)*(.85f+.38f*pupil);
  amb+=V(.038f,.028f,.016f)*(.59f+.41f*sinf(.025f*x+3*t))*(.8f-.8f*n.z);
  keyC=keyC*K*g1;
  if(lidShot){
   float canopyLight=gauss((x-4+21*t)/29.f)*gauss((y+1.6f)/18.6f)*ss(38,41,z)*ss(.08f,.72f,n.z);
   amb+=V(.166f,.142f,.086f)*canopyLight*(1-ss(.034f,.28f,t));
   float gloss=gauss((x-37+52*t-14*sinf(t*2.3f)+.36f*y)/13.f);
   keyC+=V(.298f,.194f,.098f)*gloss*occl*(1.f-.73f*open);
  }
  if(lidShot){
   float wrist=ss(24.f,49.f,x+.22f*y-29.f*gauss((t-.01f)/.1f)+2.f*sinf(31.f*t))*ss(.74f,.34f,t);
   amb*=1-.54f*wrist;
   keyC*=1-.79f*wrist;
  }
 }else{
  float sweep=x-.63f*y+17*noise(.018f*x+1.12f,.04f*y+2*t)+.83f*z;
  float rain=noise(x*.061f+y*.028f+.63f*t,y*.10f+2.1f*t);
  float pass=sweep+111-274*t;
  float pane=1-.55f*gauss((pass-5)/19)-.27f*gauss((pass+13)/4.67f);
  float dawn=.35f+.64f*ss(-80,-13,x+45*t)+.27f*ss(-33,54,x+14.f*t);
  float slip=ss(-1,1,rain+.7f*noise(.041f*x,.077f*y+.76f*t));
  float offset=x-.55f*y;
  float feet=1-.5f*ss(53,88,fabsf(y+1.35f*x-74+34*t));
  float sk=gauss((offset-111+131*t)/32.5f);
  float k=ss(-13,37,y+36-.29f*x);
  V slope=V(-.83f,.41f,.35f).unit();
  amb=V(.35f,.55f,.72f)*(.43f+.51f*sat(n.dot(V(-.07f,.24f,.83f).unit())))*pane*(.74f+.17f*slip+.12f*k);
  float window=.25f+.27f*dawn+.32f*sk+.104f*noise(.024f*x+t,.033f*y-.8f*t);
  keyC=V(1.02f,.72f,.395f)*(.15f+.81f*sat(n.dot(slope)))*window*pane;
  keyC+=V(.67f,.33f,.16f)*(gauss((pass+31)/13)*.23f+.21f*sk);
  if(clue){amb*=.88f;keyC*=.87f;}
  amb*=.86f+.14f*feet;
 }
 float ao=f.ao;
 if(f.mat==LINER||f.mat==LABEL||f.mat==SHELL||f.mat==MAP){
  float fibre=noise(p.x*11.f,p.y*16.f)+.46f*noise(p.x*6.3f,p.y*4.2f)+.31f*noise(p.x*8.4f,p.y*1.7f);
  f.col*=1+(f.mat==SHELL?.051f:.122f)*fibre;
 }
 if(f.mat==GLASS&&lidShot){
  V bent=wetTransfer(p,n,view,ndv);
  f.col=mix(f.col,bent,.8f);
 }
 V diffuse=f.col*((amb*ao+keyC*(.38f+.62f*ao))*lum);
 V color=diffuse;
 if(f.mat==SKIN){
  // Soft diffuse light transmitted through the pad. The thin nail has a
  // narrower, interrupted skylight reflection and a quiet jade bounce below.
  float plate=ss(.132f,.245f,f.spec);
  float tip=gauss((p.x-pressPoint.x+2.9f)/9.43f);
  float leafShade=.84f+.21f*sat(g1)+.09f*ss(-7,8,p.x-pressPoint.x);
  V L=V(-.24f,.008f,.97f).unit();
  float sky=ss(-.28f,1.19f,n.dot(L));
  float slip=ss(-.21f,.97f,n.dot(V(-.93f,.12f,.34f).unit()));
  float wrap=ss(-.85f,.67f,n.dot(V(.1f,.75f,.65f).unit()));
  float grazing=powf(1.f-ndv,2.5f);
  V light=mix(V(.017f,.018f,.021f),V(.492f,.565f,.63f),sky)*(.63f+.35f*wrap);
  light+=V(.015f,.048f,.043f)*ss(.6f,-.56f,n.z);
  light+=V(.17f,.092f,.061f)*(.28f*slip+.12f+.24f*sat(g1));
  light+=V(.048f,.024f,.012f)*tip*(.22f+.61f*slip);
  float warm=ss(-.11f,.93f,n.dot(V(-.98f,.03f,.23f).unit()));
  V scatter=V(.043f,.0116f,.005f)*tip*warm*(.63f+.89f*grazing)*(1-.86f*plate);
  scatter+=V(.028f,.0067f,.0041f)*gauss((p.x-pressPoint.x+4.7f)/4.44f)*ss(.22f,.83f,1-ndv)*(1-.87f*plate);
  V H=(view+V(-.43f,-.23f,.86f).unit()).unit();
  float source=powf(sat(n.dot(H)),mix(19.f,70.f,plate));
  float shine=powf(sat(n.dot((view+V(-.42f,.31f,.76f).unit()).unit())),26.f);
  float edge=gauss((r.x-.23f+.091f*r.y)/.111f)*gauss((r.y+.51f)/.34f);
  float pane=gauss((r.x-.17f)/.31f)*gauss((r.y+.17f)/.53f);
  float canopy=.64f+.36f*ss(-.26f,.06f,noise(7*r.x,6*r.y)+.19f*noise(14*r.x,17*r.y));
  V spec=V(.74f,.85f,.97f)*((.18f*f.spec+.014f)*source+.005f*grazing+.017f*shine);
  spec+=V(.70f,.87f,1.f)*(.081f*edge+.047f*pane)*plate*canopy;
  spec+=V(.047f,.053f,.056f)*gauss((r.x+.01f)/.35f)*gauss((r.y+.29f)/.41f)*(.51f+.45f*canopy);
  color=(f.col*light+scatter+spec)*ao*leafShade;
  color*=1.f-.31f*ss(5.f,24.f,p.x-pressPoint.x);
  color+=V(.011f,.006f,.003f)*grazing*warm*ao;
 }else if(f.mat==SHELL){
  V high=(keyDir+view).unit();
  float s=sat(n.dot(high)),h=powf(s,83.f)*g1;
  V soft=mix(V(.43f,.58f,.69f),V(1,.65f,.41f),golden);
  float wax=.051f*(.75f+.65f*golden)*ss(.74f,1.f,n.dot((view+V(-.42f,-.75f,.38f).unit()).unit()));
  color+=soft*((h*(.11f+.16f*golden)+wax)*f.spec*8.f*ao*lum);
  float nacre=cosf(12.f*ndv+9.f*noise(.023f*x,.053f*y)+.041f*x+3.1f*noise(.16f*x,.16f*y));
  float brittle=ss(.53f,.96f,1.f-ndv);
  float paperthin=ss(11.f,4.15f,p.z);
  V rim=mix(V(.089f,.160f,.171f),V(.31f,.134f,.062f),golden);
  color+=rim*lum*(paperthin*(.13f+.42f*golden)+brittle*.46f)*f.col;
  V lustre=mix(V(.14f,.088f,.17f),V(.075f,.18f,.174f),nacre*.5f+.5f);
  color+=lustre*(.27f+.65f*golden)*f.col*ss(.08f,.84f,ndv)*ao*lum;
 }else if(f.mat==LINER||f.mat==LABEL||f.mat==MAP||f.mat==THREAD){
  color+=V(.77f,.82f,.88f)*(.011f*powf(ndv,6)*ao*lum);
 }else{
  float sky=ss(-.21f,.42f,r.z);
  V env=mix(V(.012f,.014f,.013f),V(.099f,.205f,.27f),sky);
  float canopy=ss(-.1f,.24f,noise(r.x*6+.011f*x,r.y*6+y*.014f)+.29f*noise(r.x*16-.17f*t,r.y*23));
  env=env*(.22f+1.51f*canopy);
  float cA=ss(.28f,.95f,r.z)*gauss((r.x+.42f+.09f*r.y-.00085f*x)/.124f);
  float cB=gauss((r.y+.59f+.2f*r.x-.002f*y)/.071f)*ss(-.22f,.54f,r.z);
  float sun=powf(sat(r.dot(keyDir)),197);
  env+=V(.69f,.92f,.99f)*cA*(.5f+canopy)+V(.44f,.65f,.7f)*cB;
  env+=V(1.02f,.62f,.27f)*(sun*(.87f+5*golden)+.82f*gauss((r.x-.59f)/.045f)*gauss((r.y+r.z*.16f)/.54f));
  if(f.mat==GLASS){
   float glint=powf(sat(r.dot(V(-.35f,-.54f,.72f).unit())),62);
   float window=gauss((r.x+.12f)/.14f)*gauss((r.y+.63f-.17f*r.x)/.135f);
   float reflected=gauss((r.x-.76f)/.17f)*gauss((r.y+.36f)/.11f);
   env=env*(.325f+1.84f*pow5(1-ndv))+V(.75f,.92f,1.1f)*(glint*2.76f+window*4.81f)+V(1.17f,.73f,.39f)*(2.27f*reflected);
   color+=V(.008f,.021f,.017f)*ss(.28f,.92f,ndv)*.5f;
  }
  if(lidShot&&(f.mat==RIM||f.mat==TIN)){
   float a=powf(sat(n.dot((view+V(-.10,.4f,.93f).unit()).unit())),16);
   float streak=gauss((x-51+156.f*t)/9.3f)+.37f*gauss((x+30-38.f*t)/23.f);
   env+=V(1.f,.76f,.53f)*(a*streak*(f.mat==RIM?3.95f:.32f));
   if(f.mat==RIM)env+=V(.29f,.46f,.58f)*(.34f+.56f*gauss((x+18)/27.f))*ss(.09f,.71f,ndv);
  }
  color+=env*((f.spec*(.36f+.54f*pow5(1-ndv)))*ao*lum);
 }
 return color;
}
inline float film(float f){f=max(.0001f,f);float g=f*(1.25f+.84f*f)/(1.f+.92f*f+.75f*f*f);return min(1.f,sqrtf(g));}
void World::frame(int w,int h,float t){
 int W=(w*3+1)/2,H=(h*3+1)/2;
 float s=ss(-.1f,1.15f,t),drift=sinf(t*3.81f);
 float focus=0,blur=.6f,ev=1;
 if(mapMode){
  float start=ss(.01f,.65f,t),reveal=ss(-.14f,.78f,t);
  float tumbler=ss(.08f,.235f,t)-.7f*ss(.25f,.44f,t)+.58f*ss(.58f,.65f,t)-.54f*ss(.65f,.80f,t);
  flex=-3.3f+2.4f*tumbler+.73f*sinf(t*9.27f);
  paperBend=1-1.7f*tumbler+.27f*sinf(15.2f*t);
  if(clue){
   flex=.41f*sinf(5.4f*t)+2.f*gauss((t-.56f)/.125f);
   paperBend=.28f*sinf(7*t);
   cam.set(W,H,{-.92f+3.68f*t,-21.3f-.8f*t,10.2f},146-10*t,34-7*t,5.f-6*t,287-26*t,-7.f+5*t);
   focus=(cam.eye-V(0,-24.f,8.f)).dot(cam.z);blur=.75f-.20f*t;ev=1.09f;
  }else{
   cam.set(W,H,{-41.f+42.2f*reveal+.27f*sinf(16.f*t),1.56f-1.4f*reveal+.47f*tumbler,8.7f},93+92*reveal+1.f*t,40-25*reveal,-10+16.5f*reveal,209+118*reveal,1.8f-10.4f*reveal-.4f*tumbler);
   focus=(cam.eye-mix(V(-47,-1.5f,10),V(2,-6.4f,9.7f),ss(.13f,.62f,t))).dot(cam.z);
   blur=.67f-.38f*reveal;
  }
 }else if(lidShot){
  float flinch=.42f*gauss((t-.128f)/.019f);
  angle=deg*(flinch+9.f*ss(.18f,.49f,t)+93.f*ss(.405f,.914f,t)-1.8f*ss(.91f,.96f,t));
  ct=cosf(angle);st=sinf(angle);rainAt(t);contactAt(t);
  shadow(key,keyDir,1440,203,V(0,0,15));
  float follow=ss(.035f,.45f,t),resolve=ss(.47f,1.05f,t);
  // Follow the opening towards the insert as the hinge checks against
  // its stop. The small shift of weight precedes the overhead view.
  float lift=ss(.547f,1.073f,t);
  float ring=gauss((t-.916f)/.023f)-.53f*gauss((t-.942f)/.024f);
  cam.set(W,H,{6-6*s-3.7f*lift,7+20*follow-11*resolve-7.1f*lift,33+3*follow-14*resolve-3.21f*lift+.281f*ring},
          122+14*s+4.36f*lift,48+10*follow-4*resolve-7.21f*lift,14.f-16.f*s+6.8f*lift,253+36*s-11*lift,-3.f+.97f*lift-.083f*ring);
  ev=1.29f;
  V rack=mix(V(2,1,41),V(22,45,37),ss(.046f,.249f,t));
  rack=mix(rack,pressPoint+V(1.17f,4.29f,.38f),ss(.093f,.288f,t)*(1-ss(.44f,.62f,t)));
  rack=mix(rack,V(-12,44.62f,34.33f),ss(.447f,.662f,t));
  rack=mix(rack,V(-23.73f,-3.12f,18.78f),.756f*ss(.663f,1.027f,t));
  focus=(cam.eye-rack).dot(cam.z);
  blur=.72f+.45f*ss(.25f,.92f,t)-.272f*lift;
 }else{
  cam.set(W,H,V(-4.f+5*s,3.7f-2.55f*s,10.6f),181-25*s,22.5f-11.9f*s,9.5f-16.9f*s,329-47*s,-1.8f+s*2.5f);
  focus=(cam.eye-mix(V(-23,-1,17.7f),V(2,12,12),ss(0,.62f,t))).dot(cam.z);
  blur=.91f-.46f*s;
  ev=1.33f-.22f*s;
 }
 sample.assign(W*H,{});
 for(auto&m:meshes)if(m.mat!=SKIN)raster<false>(m,key);
 vector<V> lit(W*H);
 vector<float> coc(W*H);
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  int k=j*W+i;
  V col=shade(sample[k],t,i/float(W)-.5f,j/float(H)-.5f);
  lit[k]=col*ev;
  float delta=fabsf(sample[k].dep-focus);
  coc[k]=min(W*.021f,delta*blur*W*.00034f);
 }
 // Oversample crossing fine relief, then integrate a depth-aware ellipse on
 // the film plane. Minute near-field speculars retain their bright pupil.
 vector<unsigned char> out(w*h*3);
 vector<V> filmPlane(w*h);
 vector<float> blurMM(w*h);
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  float fx=(i+.5f)*W/w-.5f,fy=(j+.5f)*H/h-.5f;
  int ix=int(fx+.5f),iy=int(fy+.5f),k=j*w+i;
  V sum;float sw=0;
  for(int dj=-1;dj<=1;dj++)for(int di=-1;di<=1;di++){
   int xx=clamp(ix+di,0,W-1),yy=clamp(iy+dj,0,H-1);
   float a=max(.0f,1.27f-fabsf(xx-fx))*max(.0f,1.27f-fabsf(yy-fy));
   sum+=lit[xx+yy*W]*a;sw+=a;
  }
  filmPlane[k]=sum/sw;blurMM[k]=coc[ix+iy*W]*(float(w)/W);
 }
 // Keep the fingertip on its own optical layer. For a wide aperture,
 // the tip occludes only part of the pupil near its rim. Behind it the
 // original enamel lies at a different distance from the focus plane.
 struct Front { V radiance; float alpha=0,coc=0; };
 bool front=lidShot&&t<.677f;
 vector<Front> fg;
 int boundX=w,boundY=h,highY=0;
 if(front){
  fg.resize(w*h);
  raster<false>(meshes[thumbIndex],key);
  for(int j=0;j<H;j++)for(int i=W/2;i<W;i++){
   int k=j*W+i;
   if(sample[k].mat!=SKIN)continue;
   lit[k]=shade(sample[k],t,0,0)*ev;
   float delta=fabsf(sample[k].dep-focus);
   coc[k]=clamp(delta*blur*w*.000167f,.72f,w*.0148f);
  }
  for(int j=0;j<h;j++)for(int i=w/2;i<w;i++){
   float fx=(i+.5f)*W/w-.5f,fy=(j+.5f)*H/h-.5f;
   int ix=int(fx+.5f),iy=int(fy+.5f),k=j*w+i;
   float sw=0;Front f;
   for(int dj=-1;dj<=1;dj++)for(int di=-1;di<=1;di++){
    int xx=clamp(ix+di,0,W-1),yy=clamp(iy+dj,0,H-1);
    float a=max(.0f,1.27f-fabsf(xx-fx))*max(.0f,1.27f-fabsf(yy-fy));
    int l=xx+yy*W;sw+=a;
    if(sample[l].mat!=SKIN)continue;
    f.radiance+=lit[l]*a;f.alpha+=a;f.coc+=a*coc[l];
   }
   if(f.alpha>.0001f){
    f.radiance=f.radiance/sw;f.coc/=f.alpha;f.alpha/=sw;fg[k]=f;
    boundX=min(i,boundX);boundY=min(j,boundY);highY=max(j,highY);
   }
  }
 }
 int w2=(w+1)/2,h2=(h+1)/2;
 vector<V> diffuse(w2*h2);
 for(int j=0;j<h2;j++)for(int i=0;i<w2;i++){
  V sum;
  for(int dj=-1;dj<3;dj++)for(int di=-1;di<3;di++){
   int x=clamp(2*i+di,0,w-1),y=clamp(2*j+dj,0,h-1);
   float weight=(di==-1||di==2?1:3)*(dj==-1||dj==2?1:3);
   sum+=filmPlane[x+y*w]*weight;
  }
  diffuse[i+j*w2]=sum*(1.f/64.f);
 }
 constexpr int count=48;V disk[count];
 for(int p=0;p<count;p++){
  float a=2.39996323f*p,r=sqrtf((p+.5f)/count);
  disk[p]={r*cosf(a)*.86f,r*sinf(a)};
 }
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  int k=j*w+i;
  float radius=blurMM[k];V col=filmPlane[k];
  if(radius>.51f){
   V acc=col*.58f;float sum=.58f;
   for(int p=0;p<count;p++){
    V pt=disk[p]*radius;int xx=min(w-1,max(0,int(i+pt.x+.5f))),yy=min(h-1,max(0,int(j+pt.y+.5f)));
    int l=yy*w+xx;
    float wt=.16f+.84f*ss(radius*.18f,radius*.79f,blurMM[l]);
    V f=filmPlane[l];
    if(radius>3.3f)f=mix(f,diffuse[yy/2*w2+xx/2],ss(3.3f,11.f,radius));
    acc+=f*wt;sum+=wt;
   }
   col=acc/sum;
  }
  if(front&&i>=boundX-w/65-2&&j>=boundY-w/65-2&&j<=highY+w/65+2){
   float radius=fg[k].coc;
   if(radius<=0){
    for(int d=1;d<=w/31&&radius<=0;d*=2){
     for(int s=0;s<8&&radius<=0;s++){
      int xx=clamp(i+d*((s==0||s==1||s==7)?1:(s==3||s==4||s==5)?-1:0),0,w-1);
      int yy=clamp(j+d*((s==1||s==2||s==3)?1:(s==5||s==6||s==7)?-1:0),0,h-1);
      radius=fg[xx+yy*w].coc;
     }
    }
   }
   if(radius>.01f){
    V acc;float alpha=0;
    for(int s=0;s<count;s++){
     V o=disk[s]*radius;
     int x=clamp(int(i+o.x+.5f),0,w-1),y=clamp(int(j+o.y+.5f),0,h-1);
     const auto&f=fg[x+y*w];acc+=f.radiance;alpha+=f.alpha;
    }
    col=col*(1.f-alpha/count)+acc/count;
   }
  }
  float u=i/float(w)-.5f,v=j/float(h)-.5f;
  float vig=1.f-.21f*(sq(u*1.65f)+sq(v*1.56f));
  col*=powf(vig,1.85f);
  float d=grainHash(i,j)-.5f;
  for(int c=0;c<3;c++){
   float f=(c==0?col.x:c==1?col.y:col.z);
   out[3*k+c]=(unsigned char)clamp(int(film(f)*252.f+2.35f+d*.92f),0,255);
  }
 }
 if(fwrite(out.data(),1,out.size(),stdout)!=out.size())exit(1);
}
// Work in double before conversion to avoid the reciprocal-math optimisation
// using a different time for an isolated frame than a frame inside a chunk.
__attribute__((noinline)) static float playhead(int i,int n){return float(double(i)/double(max(1,n-1)));}
int main(int argc,char**argv){
 if(argc!=7)return 2;
 int W=atoi(argv[2]),H=atoi(argv[3]),N=atoi(argv[4]),A=atoi(argv[5]),frames=atoi(argv[6]);
 World world;
 auto start=chrono::steady_clock::now();world.build(argv[1]);
 auto seconds=[&](){auto end=chrono::steady_clock::now();double dt=chrono::duration<double>(end-start).count();start=end;return dt;};
 fprintf(stderr,"built in %.2fs\n",seconds());
 for(int i=A;i<A+frames;i++){world.frame(W,H,playhead(i,N));if(i==A||i%48==0)fprintf(stderr,"%s frame %d %.2fs\n",argv[1],i,seconds());else seconds();}
 return 0;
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
float World::crown(float x,float y){
  float d=-sdrect(x,y,74.5f,46.04f,10.5f);
  float r=len(x/29.8f,y/21.6f);
  float z=40.58f+.96f*ss(.3f,3.35f,d)+.65f*band(4,6.38,.95f,d)+.59f*ss(1.075f,1.01f,r);
  z+=.23f*noise(x*.067f+96,y*.072f)+.064f*noise(x*.25f,y*.25f)+.015f*noise(x*1.74f,y*1.7f)+.16f*cosf(x*.078f);
  z-=.68f*gauss((x+39)/21)*gauss((y-24)/13);
  z+=.37f*gauss((x+19)/12)*gauss((y-17)/11);
  return z;
}
void World::makeLid(){
 Paint tex(156,98,14,1);tex.tooth=.083f;tex.drag=.035f;
 V teal=hex(0x3d7462),ochre=hex(0xc3954c),sun=hex(0xbd4f2a),cream=hex(0xe8c998);
 const float rx=29.8f,ry=21.6f;
 auto shape=[](float x,float y){return World::crown(x,y);};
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
 auto pos=[](float u,float v){
  float x=(u-.5f)*149.1f,y=(v-.5f)*92.04f;
  if(fabsf(x)>64.f){float r=fabsf(x)-64.f; y*=min(1.f,(35.54f+sqrtf(max(.0f,10.55f*10.55f-r*r)))/46.02f);}
  return V(x,y);
 };
 transferIndex=int(meshes.size());
 grid(1440,876,TIN,[&](float u,float v){
  V p=pos(u,v);float x=p.x,y=p.y;
  float d=-sdrect(x,y,74.5,46.04,10.5),r=len(x/rx,y/ry);
  float bite=sat(1.11f*ss(12,.1f,d)+.24f*band(.96f,1.12f,.04f,r));
  auto e=enamel(x+91.f,y, bite,tex.get(x,y),.18f+.15f*ss(.71f,1.07f,r),.7f);
  p.z=shape(x,y)+e.rust*.07f;
  V col=e.col;
  if(d<14){
   // Crescent of lifted paint on the shoulder shared with the tree insert.
   float nick=len((x-53.f)*.68f,y-37.6f)-5.47f+.42f*noise(x*.92f,y*.81f);
   float peel=ss(1.03f,.05f,abs(nick))*ss(34.5f,41.f,y);
   float edge=ss(10,1,d)*(.28f+.17f*noise(.17f*x,.19f*y));
   Scab m=ageing(e,x,y,edge,.86f*peel,3.71f);
   float w=ss(13.f,5.f,d);
   col=mix(col,m.c,w);p.z+=m.h*w+.084f*peel;e.spec=mix(e.spec,m.shine,w);
  }
  // Traces of the sweep remain on the enamel. Damp fragments collect
  // around the edge, with a few broken veins lying across the abrasions.
  float wash=ss(11.f,44.f,-x-.29f*y+.91f*noise(.24f*x,.28f*y));
  float soil=ss(.184f,.69f,noise(.252f*x,.397f*y)+.38f*noise(2.776f*x,3.34f*y));
  float nick=ss(.431f,.76f,noise(1.53f*x,1.41f*y)+.29f*noise(.156f*x,.173f*y));
  float trace=ss(6.2f,1.18f,abs(y-17.78f-.13f*x-2.7f*noise(.061f*x,.125f*y)));
  float edge=ss(12.6f,.34f,d);
  float silt=sat((.327f*soil+.365f*nick)*wash+.613f*soil*edge+.209f*trace*nick);
  col=mix(col,hex(0x342315)*(.91f+.27f*soil),silt);
  p.z+=.178f*silt;
  return Vertex(p,col,e.spec*(1-.61f*silt),.95f);
 });
 grid(614,391,TIN,[&](float u,float v){
  V p=pos(u,v);float x=p.x,y=p.y;
  float d=-sdrect(x,y,74.5,46.04,10.5);
  float bite=ss(12,.1f,d);
  auto e=enamel(x,y,bite,hex(0x948866),.32f,.7f);
  p.z=shape(x,y)-.68f;
  return Vertex(p,e.col,e.spec,.71f);
 },true);
 grid(2678,117,TIN,[&](float u,float v){
  u=perimeter(u);
  float x=u*455.f+107.4f;
  V p=around(u,-.87f+.35f*ss(.76f,1.f,v)+.075f*noise(x*.12f,v*4));
  float z=31.89f+(shape(p.x,p.y)-31.89f)*v;
  p.z=z;
  float bite=.91f*ss(.39f,.02f,v)+.68f*ss(.75f,1.f,v);
  auto e=enamel(x,z,bite,v<.31f&&v>.21f?ochre:teal,.32f,.58f);
  if(p.y>38.f){
   float f=p.x,q=noise(.64f*f,z*.79f);
   float run=runMark(f,z);
   float shoulder=ss(.67f,1.f,v),rolled=ss(.39f,.03f,v);
   float patch=.72f*bell((f+18.7f+2.62f*v)/4.8f)+.68f*bell((f-6.6f-.73f*v)/2.63f)+.61f*bell((f-48.f)/3.16f);
   float lost=ss(.02f,.4f,patch+.12f*q-.33f)*(shoulder+.89f*rolled+.17f);
   float blade=ss(.2f,.06f,abs(z-35.7f-.094f*(f+8.f)-.17f*q))*bell((f+10.7f)/7.2f);
   float wash=ss(.04f,.51f,noise(.42f*f,.063f*z)+.31f*noise(.86f*f,.39f*z)+.08f*q);
   Scab m=ageing(e,f,z,.027f+.26f*shoulder+.21f*rolled+.123f*wash,sat(.69f*run+.69f*lost+.71f*blade),8.54f);
   p.y+=m.h+.12f*rimBuckle(f)*rolled;
   m.c=mix(m.c,hex(0x352218),.71f*run);
   return Vertex(p,m.c*(1-.18f*wash),m.shine+.086f*wash,m.shade*.965f);
  }
  return Vertex(p,e.col,e.spec,.97f);
 });
 for(int border=0;border<2;border++)grid(2890,32,RIM,[&](float u,float v){
  u=perimeter(u);
  float q=2*pi*v,r=.79f+.044f*noise(840*u,13*v);
  V p=around(u,-.76f-cosf(q)*r);
  float x=u*453;
  p.z=(border?shape(p.x,p.y)-.10f:31.86f)+r*sinf(q);
  auto e=enamel(x+83.f,v*6+border*22,1.f,hex(0xcab995),.81f,.68f);
  if(p.y>38.f){
   Scab m=seat(e,p.x,q,border?40.7f:31.86f,border);
   float buckle=rimBuckle(p.x)*ss(38,43,p.y);
   p.y+=m.h*cosf(q)+.22f*buckle;
   p.z+=m.h*sinf(q)+.51f*buckle;
   return Vertex(p,m.c,m.shine,.94f*m.shade);
  }
  return Vertex(p,e.col,e.spec,.94f);
 });
 grit(true);
 // Three drops overcome adhesion and run down the lacquer when the lid is lifted.
 for(auto&d:array<V,3>{V(-21.38f,24.2f,.97f),V(28.3f,34.1f,1.14f),V(4.3f,30.22f,1.77f)}){
  drops.push_back({int(meshes.size()),d,d.z});
  grid(38,14,GLASS,[&](float u,float v){
    return Vertex(V(u,v,0),tex.get(d.x,d.y)*(.97f-.79f*v),.86f,.91f);
  });
 }
 // Beaded salt water on the sloping lacquer. Tangents are adjusted to the deformed metal.
 for(int i=0;i<950;i++){
  float x=rng(-72.4f,72.4f),y=rng(-44.f,44.f);
  if(sdrect(x,y,72.5f,43.5f,10.f)>-1)continue;
  float q=shape(x,y),r=.105f+1.24f*powf(rng(),7.4f);
  if(i%4==0)r*=.54f;
  V tint=tex.get(x,y);
  float zX=(shape(x+.23f,y)-shape(x-.23f,y))/.46f,zY=(shape(x,y+.23f)-shape(x,y-.23f))/.46f;
  float sx=rng(.82f,1.16f),sy=rng(.89f,1.26f);
  float pinning=noise(.22f*x,.27f*y);
  float dome=.53f+.25f*pinning-.12f*ss(.64f,1.21f,r);
  float irregular=.029f+.044f*ss(.25f,1.13f,r);
  grid(r>.52f?24:13,r>.52f?9:6,GLASS,[&](float u,float v){
   float th=u*2*pi,phi=v*1.68f;
   float footprint=1.f+irregular*(sinf(th*3.f+.83f*x)+.43f*cosf(5*th+.76f*y))*sq(sinf(phi));
   float dx=r*cosf(th)*sinf(phi)*sx*footprint,dy=r*sinf(th)*sinf(phi)*sy*footprint,dz=dome*r*cosf(phi)+dx*zX+dy*zY;
   V c=mix(tint*.98f,tint*.19f,v);
   c+=V(.032f,.067f,.103f)*(.33f+.63f*ss(.8f,.1f,v));
   return Vertex(V(x+dx,y+dy,q+dz),c,.72f+.19f*pinning,.93f-.13f*sq(v));
  },true);
 }
}


// The child's page. A blunt blue pencil skips over the laid paper and
// graphite finds the furrows in the stock. The handwriting is part of the sheet.
void World::buildMap(){
 constexpr float sheetX=164.f,sheetY=94.f;
 Paint ink(172,101,18,1.f);
 Rng rng(345);
 V coast=hex(0x195273),water=hex(0x1d6981),sea=hex(0x3287a6);
 V red=hex(0x862216),trunk=hex(0x684023),pencil=hex(0x1c2430);
 V green=hex(0x43633a),lime=hex(0x768144);
 auto shore=[](float y){return -43.7f+5.f*sinf(.188f*y-.79f)+2.9f*sinf(.34f*y-1.54f)+.18f*noise(y*4,19);};
 ink.drag=.095f;ink.tooth=.76f;
 // Small scuffed pencil marks in the water.
 for(int i=0;i<280;i++){
  float y=rng(-12.6f,26.f),a=max(-81.f,shore(y)-rng(1.f,51.f)),b=min(shore(y),a+rng(2.3f,23.f));
  float v=ss(-13,-5,y)*ss(26,12,y);
  V c=i%7==0?coast:i%3==0?water:sea;
  float amount=v*rng(.2f,.58f);
  ink.stroke({a,y},{b,y+rng(-1.6f,1.1f)},rng(.25f,1.16f),c,amount);
 }
 for(int i=0;i<16;i++){
  float x=rng(-78.f,-58.f),y=rng(-9.f,21.f);
  V last(x,y);
  for(int j=1;j<=12;j++){
   V q(x+.88f*j,y+.61f*sin(1.14f*j));
   ink.stroke(last,q,rng(.25,.51),coast,.74f);last=q;
  }
 }
 ink.tooth=.40f;
 for(int k=0;k<3;k++){
  V prev;
  for(int i=0;i<65;i++){
   float y=-16+i*.698f;
   V p(shore(y)+k*.66f+rng(-.18,.19),y);
   if(i)ink.stroke(prev,p,rng(.34f,.81f),k==0?coast:sea,.81f-k*.26f);prev=p;
  }
 }
 ink.tooth=.237f;ink.drag=.11f;
 junk(ink,{-62.f,1.46f},.74f,true);
 // A ridge remembered above the roofs.
 ink.tooth=.63f;
 auto ridge=[&](float x){return -10+1.33f*sinf(x*.22f)+.88f*cosf(x*.45f)+.38f*noise(x,8)+.82f*gauss(x*.13f);};
 for(float x=-39;x<17;x+=.41f){
  float y=ridge(x)+rng(-.34f,.34f);
  ink.stroke({x,y},{x+2.75f,rng(-9,-6.1f)},rng(.24f,.55f),green,rng(.28f,.66f));
  ink.stroke({x,y},{x+.48f,ridge(x+.47f)},.26f,green,.75f);
 }
 ink.tooth=.31f;
 auto hut=[&](float x,float y,float w,float h){
  ink.trail({{x,y},{x-.1f,y-h},{x+w,y-h-.19f},{x+w+.08f,y-.16f},{x,y}},.39f,trunk,.84f);
  ink.trail({{x-1,y-h-.09f},{x+w*.45f,y-h-2.46f},{x+w+.84f,y-h-.12f},{x-1,y-h-.06f}},.49f,red,.84f);
  for(int k=1;k<7;k++)ink.stroke({x-.31f+w*k/7.f,y-h},{x+w*.46f,y-h-2.05f},.41f,red,.45f);
  for(float i=1;i<w-.2;i+=1.8f){
   ink.stroke({x+i,y-h+1.1f},{x+i+.06f,y-h+2.32f},.68f,coast,.82f);
  }
  ink.trail({{x+w*.38f,y},{x+w*.37f,y-1.8f},{x+w*.67f,y-1.9f},{x+w*.68f,y-.06f}},.29f,trunk,.83f);
 };
 hut(-29.5f,-.6f,6.56f,5.61f);hut(-10.27f,-.51f,6.36f,5.12f);
 // Her father's clock shop, with the two hands on the dial which give it away.
 ink.trail({{-22.1f,-.04f},{-22.4f,-8.71f},{-11.67f,-8.44f},{-11.42f,-.12f},{-22.1f,-.04f}},.44f,trunk,.94f);
 ink.trail({{-23.4f,-8.57f},{-17.2f,-11.31f},{-10.6f,-8.5f},{-23.4f,-8.57f}},.49f,red,.95f);
 for(int i=0;i<17;i++){
  float q=(i-8)*.72f;
  ink.stroke({-17.29f+q,-8.86f},{-17.13f+.91f*q,-10.98f+.37f*fabsf(q)},.52f,red,.72f);
 }
 ink.tooth=.134f;
 ink.ellipse({-17.1f,-5.66f},2.36f,2.28f,.53f,pencil);
 ink.trail({{-17.02f,-7.53f},{-17.07f,-5.67f},{-15.93f,-5.18f}},.48f,pencil);
 ink.trail({{-18.59f,-.13f},{-18.7f,-2.57f},{-15.89f,-2.52f},{-15.84f,-.03f}},.44f,pencil);
 for(float px:{-20.66f,-13.32f}){
  ink.stroke({px,-6.61f},{px+.09f,-4.82f},1.f,coast,.84f);
  ink.stroke({px,-2.76f},{px+.1f,-1.34f},1.f,coast,.84f);
 }
 ink.child=.64f;ink.drag=.04f;
 ink.text("Daddy's shop",{-33.3f,-18.82f},4.13f,.46f,hex(0x593a26),-.016f,.97f);
 ink.trail({{1.33f,-16.4f},{3.44f,-15.4f},{2.43f,-13.8f},{-2.9f,-12.91f},{-10.57f,-11.f}},.33f,trunk,.87f);
 ink.trail({{-8.32f,-12.61f},{-10.87f,-10.97f},{-7.96f,-10.39f}},.32f,trunk,.89f);
 ink.child=0;ink.drag=.1f;
 // Crown of the banyan. A child has gone over the crown again and again.
 V root(43,11.6f);
 for(int k=0;k<43;k++){
  float x=rng(-2.62f,2.4f);
  ink.trail({root+V(x*2.51f,.18f*x),root+V(x,.45f*x-4.f),root+V(x*.93f-1.2f,-13.f+x*.49f),root+V(x*4.f,-19.5f)},rng(.29f,.64f),trunk,rng(.31f,.91f));
 }
 ink.trail({{34.8f,11.4f},{39.1f,8},{40.2f,4},{39.3f,-2.8f},{35.4f,-7.1f},{31.8f,-8.6f}},.61f,trunk,.94f);
 ink.trail({{50.7f,12.2f},{46.2f,8.1f},{45.6f,4},{46.2f,-1.7f},{51.7f,-5.6f},{53.74f,-7}},.68f,trunk,.94f);
 ink.trail({{32.7f,11.82f},{39.5f,11.9f},{47.2f,12.4f},{52.11f,11.97f}},.68f,green,.8f);
 for(int i=0;i<6;i++){
  float x=30.1f+i*4.74f;
  ink.trail({{x,-6},{x-.35f,-1},{x+.45f,rng(.4f,6.4f)}},.32f,trunk,.56f);
 }
 for(int i=0;i<235;i++){
  float a=rng(-pi,pi),r=sqrtf(rng());
  float x=43+15.9f*r*cosf(a),y=-9.58f+6.7f*r*sinf(a);
  ink.tooth=rng(.37,.78);
  V c=i%4==0?lime:green;
  V last(x,y);
  for(int j=1;j<=9;j++){
   float f=a+j*.66f;
   V q(x+2.4f*cosf(f)+rng(-.33f,.33f),y+1.61f*sinf(f)+rng(-.47f,.47f));
   ink.stroke(last,q,rng(.3f,.85f),c,rng(.30f,.77f));last=q;
  }
 }
 ink.tooth=.23f;
 for(int i=0;i<9;i++){
  float cx=26.14f+i*3.68f,cy=-8.81f-7.88f*sinf((i+.3f)*pi/9.3f);V last;
  for(int j=0;j<=9;j++){
   float a=float(j)*pi/9.f;
   V q(cx+2.5f*(1-cosf(a)),cy-1.5f*sinf(a)+.18f*noise(i,j));
   if(j)ink.stroke(last,q,.37f,green,.67f);last=q;
  }
 }
 ink.tooth=.21f;
 // Both figures are here on the page, seen first in a peripheral glance.
 auto figure=[&](float x,float y,float s,bool girl){
  V p(x,y);
  V tint=girl?red:pencil;
  ink.ellipse(p+V(0,-6.51f)*s,1.07f*s,1.04f*s,.35f,tint,.83f);
  ink.trail({p+V(-1.42f,0)*s,p+V(0,-2.2f)*s,p+V(1.47f,0)*s},.43f,tint);
  if(girl)ink.trail({p+V(-1.52f,-2.26f)*s,p+V(0,-5.44f)*s,p+V(1.66f,-2.32f)*s,p+V(-1.52f,-2.26f)*s},.35f,tint);
  else ink.stroke(p+V(0,-5.48f)*s,p+V(-.04f,-2.3f)*s,.45f,tint);
  ink.trail({p+V(-2.6f,-3.15f)*s,p+V(0,-4.55f)*s,p+V(2.5f,girl?-5.7f:-2.7f)*s},.36f,tint);
 };
 figure(56.95f,11.5f,1.24f,false);figure(62.3f,11.75f,.91f,true);
 // Counted impressions. Each shoe has its own heel and toe mark and its own angle.
 ink.tooth=.26f;
 for(int i=0;i<12;i++){
  float u=i/11.f,x=-35.6f+u*65.11f;
  float y=7.85f+2.46f*sinf(6.1f*u)+.84f*cosf(7.1f*u)+(i%2==0?-1.22f:1.22f);
  float dir=.28f*cosf(6.1f*u)+(i%2?.10f:-.11f);
  V c=V(x,y);
  V tip=c+V(1.4f,.03f).rot(dir),heel=c+V(-1.f,0).rot(dir);
  ink.stroke(c+V(.34f,0).rot(dir),tip,1.67f,pencil,.93f);
  ink.stroke(heel,heel+V(-.26f,.04f).rot(dir),1.39f,pencil,.89f);
 }
 for(int i=0;i<3;i++){
  ink.stroke({32.53f+rng(-.43f,.69f),6.58f},{37.26f,11.38f+rng(-.39f,.66f)},.69f,red,.91f);
  ink.stroke({32.91f+rng(-.5f,.47f),11.92f},{36.83f,6.28f+rng(-.53f,.17f)},.76f,red,.94f);
 }
 ink.tooth=.16f;ink.drag=.083f;ink.child=.94f;
 ink.text("Twelve steps from the sea",{-62.52f,-32.16f},7.68f,.739f,pencil,.006f);
 ink.text("Under the big tree",{-32.f,18.78f},7.28f,.66f,pencil,-.019f);
 ink.child=1.3f;
 ink.text("Mei, age 7",{37.7f,30.9f},5.48f,.49f,hex(0x3b3932),-.093f);
 // The school sheet has lived folded in quarters and then in eighths. Each hinge has
 // several creases in the nearby fibres, with broken graphite along its highest line.
 auto fold=[](float x,float y){
  float u=x+.32f*sinf(.063f*y)+.13f*noise(.21f*y,3)+.085f*noise(y*1.06f,3)+.14f*noise(.02f*y,4);
  float v=y-.015f*x+.39f*noise(.044f*x,7)+.084f*noise(1.4f*x,9);
  return V(abs(u+.56f),abs(v-1.44f),abs(abs(u+.58f)-40.7f));
 };
 auto pos=[&](float x,float y){
  V d=fold(x,y);
  float dx=d.x,dy=d.y,dz=d.z;
  float fu=noise(x*.34f,y*.37f);
  float h=8.6f+1.32f*sinf(.057f*x+.5f*sinf(.16f*y))+.89f*cosf(.11f*y+.007f*x);
  h+=.69f*noise(.041f*x,.062f*y)+.32f*noise(.12f*x,.076f*y)+.11f*fu+.044f*noise(.51f*x,.61f*y);
  h+=1.15f*expf(-dx*.21f)-1.36f*expf(-dy*.24f)+.84f*expf(-dz*.31f);
  h+=.24f*expf(-dx*2.4f)-.31f*expf(-dy*1.6f)+.19f*expf(-dz*2.3f);
  h+=.14f*noise(.81f*x,1.02f*y)*ss(4,0,min(dx,min(dy,dz)));
  h+=.023f*noise(x*2.65f,y*2.52f)+.008f*noise(x*5.01f,y*6.23f);
  float edge=min(sheetX*.5f-fabsf(x),sheetY*.5f-fabsf(y));
  float corner=ss(sheetX*.5f+sheetY*.5f-17.f,sheetX*.5f+sheetY*.5f,fabsf(x)+fabsf(y));
  h+=ss(11,0,edge)*(.54f+.49f*sinf(.74f*x+.4f*y)+.32f*noise(.61f*x,.74f*y));
  h+=corner*(3.45f+noise(x,y));
  return h;
 };
 grid(2450,1385,MAP,[&](float u,float v){
  float x=sheetX*(u-.5f),y=sheetY*(v-.5f);
  V d=fold(x,y);
  float dx=sheetX*.5f-fabsf(x),dy=sheetY*.5f-fabsf(y);
  float edge=min(dx,dy);
  float crumple=ss(3.11f,.21f,min(d.x,min(d.y,d.z)));
  float inkLoss=ss(.44f,.017f,min(d.x,min(d.y,d.z)));
  float crease=ss(.6f,.17f,min(abs(d.x-1.1f),min(abs(d.y-.76f),abs(d.z-1.1f))));
  float corner=ss(sheetX*.5f+sheetY*.5f-6.3f,sheetX*.5f+sheetY*.5f,fabsf(x)+fabsf(y));
  float g=noise(9*x,8.09f*y),h=noise(2*x,1.7f*y),f=noise(.3f*x,.31f*y);
  float spots=blot(x+42,y-112),dark=ss(.22f,.33f,spots+.081f*h);
  float age=ss(10.9f,.45f,edge)*(.45f+.52f*noise(.2f*x,.14f*y))+.085f*crumple+.083f*crease+.10f*f+.36f*dark+.29f*corner;
  float fibres=.105f*g+.061f*h+.060f*spots+.038f*noise(3.67f*x,10*y)+.018f*noise(x*.42f,y*5);
  V wax=mix(hex(0xe3cfac),hex(0x754e2d),sat(age));
  wax= wax*(1+fibres+.082f*inkLoss-.098f*crease);
  float yy=y-.003f*x;
  float faint=ss(.142f,.056f,fabsf(frac((yy-2)/8.f)-.5f)*8);
  wax=mix(wax,hex(0x779899),faint*(.22f+.13f*h));
  wax=mix(wax,hex(0xb66d54),ss(.21f,.052f,fabsf(x+71.f-.004f*y))*.36f);
  V color=ink.get(x+.017f*h,y+g*.034f)*wax;
  color=mix(color,wax,sat(.072f+inkLoss*(.31f+.28f*h+.27f*f)+.15f*edge*.0f+.026f*h));
  x-=copysignf((.27f*g+.23f*f+.75f*noise(.36f*y,x*.9f)+corner*3.6f)*ss(2.74f,.21f,dx),x);
  y-=copysignf((.3f*h+.42f*f+.19f*g+corner*3.1f+2.92f*ss(.91f,.05f,d.x)+2.4f*ss(.91f,.04f,d.z))*ss(4.4f,.21f,dy),y);
  return Vertex({x,y,pos(x,y)},color,.023f,1-.125f*crumple);
 });
 // A soft dark field of wet woven cloth, a double-stitched edge, and
 // momentary highlights from the passing harbour lights beyond it.
 grid(660,342,VELVET,[&](float u,float v){
  float x=(u-.5f)*465.f,y=(v-.5f)*248.f;
  float seam=fabsf(y+.31f*x-57),q=sin(x*.17f-y*.08f);
  float z=-15.f+5*sinf(.062f*y+.024f*x)+3*q+4.6f*gauss(seam/2.5f);
  V col=mix(hex(0x0f1c24),hex(0x294140),.48f+.42f*noise(x*.09f,y*.07f));
  if(fabsf(seam-3.9f)<.43f&&frac(x*.32f)<.61f)col=hex(0x91846b);
  return Vertex({x,y,z},col,.04f,.74f);
 });
}


// The gripping thumb in material coordinates. s runs along the bone from its
// distal end. q is arclength round the dorsal side, positive towards camera.
void World::sculpt(){
 thumbIndex=int(meshes.size());
 grid(836,657,SKIN,[&](float u,float v){
  float s=.003f+56.f*powf(u,1.207f),a=2*pi*(v-.5f),q=7.94f*a;
  float c=cosf(a),sn=sinf(a),lat=abs(q);
  float fine=noise(9.41f*s,9.95f*q),pore=noise(5.52f*s,6.37f*q);
  float n1=noise(.43f*s,.39f*q),fiber=noise(.91f*s+.22f*q,.33f*q)+.22f*noise(1.7f*s,.87f*q);
  float red=noise(s*.33f+4,q*.38f-3)+.46f*noise(.87f*s,q*.89f);
  float wash=noise(.12f*s,.14f*q)+.37f*noise(s*.44f,q*.47f);
  // A shallow saddle and a slightly skewed, hand-clipped edge. The cuticle
  // turns beneath the plate at the root, the lateral fold stands proud of it.
  float yn=q+.073f*s-.50f+.20f*sinf(.31f*s)+.04f*noise(s*1.3f,17);
  float edge=.086f*noise(q*1.6f,s*.78f)+.026f*fine;
  float nick=.28f*gauss((yn-2.16f)/.44f)+.11f*gauss((yn+1.14f)/.53f);
  float start=1.94f+.052f*sq(yn)+.064f*yn+nick+.062f*noise(yn*2,5.f);
  float root=14.37f-.048f*sq(yn)-.028f*yn+.083f*noise(q*1.3f,9.f);
  float half=5.93f+.24f*gauss((s-7)/3.4f)-.55f*ss(10,14,s)-.61f*ss(5,2,s);
  float xdist=max(start-s,s-root),ydist=abs(yn)-half;
  float fillet=mix(1.38f,2.08f,ss(7,11,s));
  float sd=min(0.f,max(xdist,ydist)+fillet)+len(max(0.f,xdist+fillet),max(0.f,ydist+fillet))-fillet+edge;
  float plate=ss(.27f,-.289f,sd),fold=ss(2.3f,5.25f,s);
  float intact=.54f+.41f*noise(1.4f*s,.77f*q)+.23f*noise(.41f*s,1.45f*q);
  float ridge=gauss((sd-.72f)/.75f)*fold*intact;
  float ditch=gauss((sd-.063f)/.164f)*(.86f+.36f*noise(s*1.93f,1.87f*q));
  float lip=gauss((sd+.126f)/.32f)*ss(9.f,14.f,s)*intact;
  float grow=yn*(1+.008f*(s-9))+.011f*sq(s-7.f)*.13f;
  float stria=noise(.18f*s,grow*4.84f)+.35f*noise(.37f*s,9.29f*grow);
  float channel=gauss((grow-1.37f-.05f*sinf(.7f*s))/.11f)+.58f*gauss((grow+2.9f)/.14f);
  float free=ss(.32f,-.2f,s-2.95f-.050f*sq(yn)-.078f*yn-.069f*stria-.09f*n1)*plate;
  float lunule=ss(.93f,-.79f,len((s-15.42f)*1.36f,q+.83f)-4.41f+.22f*noise(yn*2,s))*plate;
  // Deep creases break, fork, and lose tension toward the sides of the IP
  // joint. There is a small fallow area over the extensor tendon.
  float relief=0,tension=0;
  struct Fold{float x,q,span,slope,bow,load,wide;};
  constexpr Fold creases[]={
   {15.79f, 3.34f,1.73f,-.17f,.054f,.42f,.10f},{16.97f,8.94f,3.44f,-.18f,.038f,.64f,.15f},
   {17.66f,11.5f,2.14f,.09f,-.067f,.39f,.085f},{18.36f,2.16f,3.11f,.23f,.012f,.52f,.12f},
   {19.06f,7.21f,2.57f,-.34f,.048f,.81f,.18f},{19.55f,9.08f,1.89f,.31f,-.07f,.41f,.094f},
   {20.92f,12.8f,3.75f,-.11f,.025f,.79f,.13f},{21.25f,4.71f,4.31f,-.16f,.057f,.94f,.163f},
   {22.16f,-.74f,3.55f,.21f,-.01f,.63f,.148f},{22.92f,7.94f,3.04f,.12f,-.053f,.66f,.139f},
   {23.91f,9.86f,2.01f,-.24f,-.031f,.68f,.107f},{25.8f,4.13f,2.92f,-.26f,-.057f,.41f,.129f},
   {26.53f,11.43f,4.19f,.25f,-.016f,.51f,.089f},{29.28f,6.1f,2.44f,-.47f,.074f,.38f,.09f},
   {31.81f,2.9f,3.2f,.29f,.05f,.39f,.11f},{33.76f,9.26f,2.9f,-.1f,.012f,.35f,.103f}};
  for(auto f:creases){
   float h=q-f.q;
   if(abs(h)>2.41f*f.span||abs(s-f.x)>4.8f)continue;
   float groove=f.x+f.slope*h+f.bow*h*h+.12f*sinf(1.42f*h+f.q)+.197f*noise(.95f*q,f.x)+.06f*noise(q*2.8f,f.q);
   float part=.78f+.28f*noise(.64f*q,f.x)+.15f*noise(q*1.19f,f.q);
   float strength=f.load*part*gauss(h/f.span)*ss(-.43f,.1f,noise(.38f*q+3,f.x)+.084f);
   float dx=s-groove,width=f.wide*(1+.25f*noise(1.47f*q,f.x));
   float slack=gauss(dx/width);
   relief+=strength*(-.114f*slack+.078f*gauss((dx-.24f)/.41f)+.037f*gauss((dx+.39f)/.33f));
   tension+=slack*strength;
  }
  // On the fingertip the dermal ridges turn back on themselves. On the
  // knuckle thin oblique folds cross the larger transverse ones.
  float run=.59f*s+.31f*q+.13f*sinf(.77f*q)+.083f*noise(.65f*s,.78f*q);
  float etched=gauss((noise(run,.24f*q)+.131f*fiber)/.070f)*ss(.08f,.44f,.37f+noise(.51f*s,.6f*q));
  float nested=gauss((noise(-.35f*s+q*.47f,.29f*q)+.151f*fiber)/.074f);
  float finefold=ss(-.16f,.5f,sd)*ss(3.4f,7.5f,lat)*ss(18.f,13.f,lat)*(etched+.53f*nested)*ss(1.8f,8.4f,s);
  float micro=ss(.05f,.38f,fiber)*gauss((.19f-abs(noise(2.98f*s+.85f*q,.78f*q)))/.066f);
  float whorl=sinf(2*pi*(len((s-7.2f)*.88f,lat-19.7f)*2.61f+.091f*noise(s*.47f,q*.5f)+.16f*sinf(.71f*q)));
  whorl*=ss(6.2f,12.5f,lat)*ss(20,11,s);
  float rough=.014f*fine+.028f*pore+.049f*fiber-.031f*micro+.013f*whorl-.043f*finefold;
  // The broad pad narrows behind the distal phalanx. The two condyles stand
  // at different heights under the loose skin. The web widens lower down.
  float tip=powf(max(.00001f,1-sq(max(0.f,1.f-s/7.1f))),.458f);
  float pad=gauss((s-8.85f)/5.85f),joint=gauss((s-22.9f)/4.25f);
  float flank=gauss((s-20.9f)/3.55f)*gauss((q-8.9f)/4.5f);
  float hollow=gauss((s-15.8f)/3.95f),web=ss(28,51,s);
  float wid=tip*(7.21f+1.03f*pad+1.035f*joint-.24f*hollow+4.05f*web+.42f*flank);
  float depth=tip*(5.96f+1.12f*pad+.95f*joint-.16f*hollow+3.54f*web);
  float y=wid*sn*(1-.067f*c+.019f*sn)+.28f*pad-.31f*joint+.56f*web;
  float z=depth*c-1.06f*pad*sq(min(0.f,c))+.30f*flank+.41f*joint*gauss(q/3.7f);
  z+=.21f*gauss((s-13.4f)/3.4f)*ss(.25f,.95f,c);
  float plateH=6.56f+.17f*gauss((s-8.2f)/5.9f)-.044f*sq(yn)-.014f*sq(s-8.7f)+.036f*stria-.023f*channel;
  z=mix(z,plateH,ss(2.03f,-.24f,sd));
  relief+=rough*(1-plate)+(.132f-.109f*ss(5.f,13.f,s))*plate+.115f*ridge-.039f*ditch+.009f*lip;
  y+=sn*relief;
  z+=c*relief;
  z-=.82f*ss(7.8f,1.3f,s)*ss(.09f,.9f,c);
  // Pigment follows the skin when the pad flattens. A few irregular lentigines,
  // an underlying vein and its branch, the cooler hills of the joint.
  auto spot=[&](float x0,float y0,float rx,float ry){
   return ss(1.49f,.34f,len((s-x0+.23f*fiber)/rx,(q-y0+.19f*n1)/ry)+.31f*pore+.24f*red);
  };
  float macula=.53f*spot(16.87f,4.26f,1.00f,.85f)+.46f*spot(16.52f,5.09f,.57f,.42f)
              +.41f*spot(24.87f,8.5f,1.81f,1.04f)+.31f*spot(22.9f,9.4f,.81f,.77f)
              +.56f*spot(12.14f,8.93f,.54f,.50f)+.27f*spot(6.81f,10.24f,.57f,.81f)
              +.38f*spot(30.3f,-1.41f,1.38f,.65f)+.44f*spot(27.72f,3.12f,1.22f,1.31f);
  float freckles=ss(.34f,.51f,noise(1.13f*s+4,q*1.19f)+.33f*noise(2.5f*s,q*2.4f)+.072f*fine);
  float veinAxis=q-(8.72f+.12f*(s-27.f)+.86f*sinf(s*.45f)+.32f*noise(s,1.7f));
  float vein=ss(12.f,28.f,s)*gauss(veinAxis/1.08f)+.6f*ss(31,22,s)*ss(15,24,s)*gauss((veinAxis+.34f*(s-26.f))/.53f);
  float flush=ss(9.2f,2.6f,s)+.68f*joint+.26f*ridge;
  V skin=mix(hex(0xd2a085),hex(0xb6604c),sat(.48f*flush+.37f*red+.27f*wash+.06f));
  skin=mix(skin,hex(0x7b6b60),.25f*vein);
  skin=mix(skin,hex(0x87523c),sat(.26f*freckles+macula+.089f*micro));
  skin=skin*(.98f+.129f*pore+.074f*fine+.19f*wash+.089f*n1-.089f*tension+.022f*whorl-.093f*finefold);
  V keratin=mix(hex(0xc88872),hex(0x9e5e56),sat(.17f+.25f*ss(-2.2f,.3f,sd)+.27f*red+.14f*wash));
  keratin=mix(keratin,hex(0xe6c6ac),.22f*lunule);
  keratin=mix(keratin,hex(0xd1c29d),.58f*free);
  keratin*=.964f+.148f*stria+.044f*fine+.059f*fiber-.061f*channel;
  V col=mix(skin,keratin,plate)*(.99f-.10f*ditch+.043f*ridge);
  col=mix(col,hex(0xddb990),.108f*lip);
  float dark=ss(3.73f,1.73f,s)*gauss((sd+.021f)/.22f)*ss(-.46f,.31f,n1+.54f*fine);
  col=mix(col,hex(0x58402e),.45f*dark);
  return Vertex(V(s,y,z),col,.064f+.035f*pore+(.282f+.087f*stria-.089f*free-.04f*channel)*plate*ss(.02f,-1.14f,sd),.994f-.055f*ditch-.054f*tension-.035f*finefold);
 });
 handAtRest=meshes[thumbIndex].v;
}
void World::contactAt(float t){
 float tick=t*125.f;
 float arrive=ss(-1.f,13.8f,tick),hitch=gauss((tick-16.05f)/1.41f);
 float release=ss(15.52f,18.31f,tick)-ss(19.78f,23.82f,tick);
 float seat=ss(21.f,24.8f,tick),effort=gauss((tick-26.8f)/3.4f);
 float strain=ss(27.f,46.f,tick)-ss(50.f,69.f,tick);
 pinch=arrive*(1.f-.91f*release);reach=arrive;
 float liftAngle=angle*.67f+.017f*sinf(1.2f+t*6.2f);
 float theta=(8.3f-12.9f*pinch-6.81f*ss(.31f,.53f,t)+3.1f*hitch-2.67f*effort)*deg;
 float swivel=.306f-.105f*ss(.39f,.59f,t)+.075f*release-.04f*seat+.021f*strain;
 float tremor=(.121f*sinf(51*t)+.046f*sinf(107.31f*t)+.032f*sinf(177.18f*t))*(1-.71f*pinch);
 float x0=23.97f+59.73f*powf(1-arrive,1.38f)+3.07f*release-1.17f*seat+tremor+1.14f*ss(.23f,.6f,t);
 float gap=3.6f*(1-arrive)+1.38f*release;
 V contact=V(x0+7.5f,46.26f,31.86f);
 pressPoint=lift(contact+V(-2.9f,0,0));
 Surface&m=meshes[thumbIndex];
 for(int k=0;k<(int)m.v.size();k++){
  const auto&r=handAtRest[k];
  V p=r.p;
  float s=p.x;
  float joint=ss(15.f,28.f,s);
  float phase=theta+(.12f+.095f*strain)*joint-.041f*ss(9.f,.3f,s);
  V g=p.rotx(phase);
  g.x-=7.5f;
  float pitch=swivel-(.105f-.068f*release+.054f*strain)*joint;
  g=V(g.x*cosf(pitch)+g.z*sinf(pitch),g.y,-g.x*sinf(pitch)+g.z*cosf(pitch));
  g=g.rot(.254f+.067f*pinch+.111f*joint-.067f*strain);
  g.z-=(.16f+.075f*release-.066f*strain)*max(.0f,s-22.f);
  g.y+=.067f*max(.0f,s-24.f);
  g.y+=7.72f+gap-.82f*pinch-.23f*hitch-.22f*effort;
  g.z+=-5.69f+2.39f*pinch+.52f*hitch-1.62f*release+.24f*seat;
  g=g.rotx(liftAngle-angle);
  // A section through the rolled lip. The conforming part of the pad moves
  // away from the wall and round the bead, displacing flesh either side.
  float z=g.z,pre=g.y;
  float metal=.73f*expf(-sq(z/1.02f))+.34f*ss(-1.3f,.13f,z)-.28f;
  if(abs(z)<.789f)metal=max(metal,sqrtf(.789f*.789f-z*z));
  float over=metal-g.y;
  float compression=.5f*(over+sqrtf(over*over+.032f))*ss(4.f,1.f,g.y)*ss(-12.f,-3.f,z);
  g.y+=compression;
  g.z+=.113f*compression*clamp(z,-1.f,1.f)*ss(.61f,1.42f,abs(z));
  g.x+=.072f*compression*clamp(g.x/3.f,-1.f,1.f);
  float cushion=gauss((pre-.94f)/2.21f)*gauss((z+.39f)/2.69f)*pinch;
  float fold=gauss((pre-2.42f)/1.37f)*gauss((z+.64f)/3.31f);
  g.y+=.16f*fold*pinch;
  Vertex &v=m.v[k];
  v.p=lift(contact+g);
  float dist=max(0.f,g.y-metal);
  float shadow=gauss(dist/2.54f)*gauss((g.z+.11f)/3.87f);
  v.ao=r.ao*(1.f-.67f*shadow-.16f*gauss(dist/.36f)*gauss(z/1.7f));
  v.color=mix(r.color,hex(0xe6bf9a),.35f*cushion+.21f*sat(.88f*compression));
  v.color=mix(v.color,hex(0xb45b4b),.23f*fold*pinch);
  float blanch=gauss((s-5.34f)/3.09f)*ss(2.11f,5.86f,p.z)*pinch;
  v.color=mix(v.color,hex(0xe3c4a9),(.085f+.073f*effort+.054f*hitch)*blanch);
 }
 m.normals(true);
}

#pragma once
#include "../street/rain.h"
// All dimensions are in metres. Geometry is re-created at each shutter sample.
struct P4 {
 float x,y,z,w;
 P4(float x=0,float y=0,float z=0,float w=0):x(x),y(y),z(z),w(w){}
 P4(V p,float q=0):x(p.x),y(p.y),z(p.z),w(q){}
};
struct Site {P4 p,n,uv;};
struct Cut {P4 dye,side,across,marks,fit,wear,model;};
struct Shower {P4 p,stats,rgb;};
struct Downstep {P4 ground,left,right;};
struct Info {P4 eye,forward,right,up,clock,dim;};
static_assert(sizeof(Site)==48 && sizeof(Info)==96 && sizeof(Cut)==112);
struct Passage : Crossing {
 Info camera;
 vector<Site> geo;
 vector<unsigned> ix,gore;
 vector<Cut> cloth;
 vector<Shower> rain;
 vector<Downstep> tracks;
 vector<unsigned> first,list,grid;
 vector<vector<unsigned>> tiles;
 int columns,lines;
 float shutter,centre;
 RayCam open,close;
 static constexpr int tile=20;
 static RayCam crane(int w,int h,float t,float jx=0,float jy=0){
  float s=t*7.25f;
  float x=-2.50f+s*.695f+.011f*sinf(s*8.3f);
  float y=-.20f+.049f*sinf(s*1.2f)+.018f*sinf(s*5.f);
  float height=(1.81f+9.18f*(.3f*t+.7f*ease(t*.96f)))*3.06f;
  float yaw=.35f+.27f*t, reach=.236f-.093f*ease(t);
  V target(x+.124f+.12f*sinf(t*pi*1.33f),y-.022f+.33f*ease(t),1.94f-.4f*t);
  V arm(-sinf(yaw)*height*reach,-cosf(yaw)*height*reach,height);
  RayCam cam;
  cam.setup(w,h,target+arm,target,2.625f,-.065f+.085f*ease(t),jx,jy);
  return cam;
 }
 Passage(int w,int h,float t,int q,float jx,float jy,int sample):Crossing(4,2,t,q,jx,jy){
  // A slight look across the first umbrella lets the wet ground see its
  // underside. Ease back towards a plan view as the kerb comes into shot.
  static_cast<RayCam&>(*this)=crane(w,h,t,jx,jy);
  centre=roundf(t*173.f)/173.f;
  open=crane(w,h,centre-.01025f/7.25f);
  close=crane(w,h,centre+.01025f/7.25f);
  py=widthWorld(0);wetwidth=py;
  shutter=.0215f/q;
  columns=(W+tile-1)/tile;lines=(H+tile-1)/tile;
  camera={P4(eye,fl),P4(F,columns),P4(R,ox),P4(U,oy),P4(s,py,time,XH),P4(W,H,q,sample)};
  tiles.resize(columns*lines);
  grid.assign(32*32*12,0);
  geo.reserve(320000);ix.reserve(2000000);gore.reserve(660000);
 }
 static constexpr unsigned plain=0xffffffffu;
 unsigned vertex(V p,V n,V uv,float shine=.12f){
  unsigned i=geo.size();
  geo.push_back({P4(p),P4(n),P4(uv,shine)});return i;
 }
 void face(unsigned a,unsigned b,unsigned c,unsigned material=plain){
  ix.push_back(a);ix.push_back(b);ix.push_back(c);gore.push_back(material);
 }
 void quad(unsigned a,unsigned b,unsigned c,unsigned d,unsigned material=plain){
  face(a,b,c,material);face(b,d,c,material);
 }
 // Capped, tapered solids are visible both from the crane and in the road.
 void capsule(V a,V b,float ra,float rb,V col,V spec=V(.04f)){
  if(dist2(a-b)<1.e-9f)return;
  V e=unit(b-a),v=unit(cross(e,abs(e.z)>.8f?V(1,0,0):V(0,0,1))),w=cross(e,v);
  int segments=clamp(int(.8f*fl*max(ra,rb)/max(.1f,project(a).z)),7,17);
  auto vtx=[&](V p,V n){return vertex(p,n,col,lum(spec));};
  unsigned A=vtx(a-e*(ra*.64f),-e),B=vtx(b+e*(rb*.64f),e);
  for(int i=0;i<=segments;i++){
   float u=i*tau/segments;V n=v*cosf(u)+w*sinf(u);
   unsigned j=vtx(a+n*ra,n-e*.15f);vtx(b+n*rb,n+e*.15f);
   if(i){face(A,j,j-2);quad(j-2,j-1,j,j+1);face(B,j-1,j+1);}
  }
 }
 void beadAt(V c,float r,V colour,float gain=1.f){
  capsule(c-V(0,0,r*.42f),c+V(0,0,r*.41f),r,r*.93f,colour*gain,V(.57f));
 }
 void sprite(V pos,V velocity,float radius,V light,float power,float haze=0.f,bool exposure=false){
  V a=project(pos);
  if(a.z<.42f||a.z>eye.z+2.f||pos.z<0.f||a.x<-.25f*W||a.x>W*1.25f||a.y<-.33f*H||a.y>H*1.33f)return;
  V d=project(pos+velocity*shutter)-a;
  if(exposure){
   V begin=open.project(pos-velocity*.01025f),end=close.project(pos+velocity*.01025f);
   a=(begin+end)*.5f;d=end-begin;
  }
  float blur=fl*radius/max(a.z,.25f);
  float r=sqrtf(sq(.56f)+sq(blur)+sq(haze));
  float l=sqrtf(sq(d.x)+sq(d.y)+.00001f);
  if(l>W*.126f)return;
  float gain=power*min(1.f,blur/.55f)*min(1.f,1.48f*blur/r);
  if(gain<.01f)return;
  float x=a.x-d.x*.5f,y=a.y-d.y*.5f;
  int x0=max(0,(int)floorf((min(x,x+d.x)-r*2)/tile)),x1=min(columns-1,(int)floorf((max(x,x+d.x)+r*2)/tile));
  int y0=max(0,(int)floorf((min(y,y+d.y)-r*2)/tile)),y1=min(lines-1,(int)floorf((max(y,y+d.y)+r*2)/tile));
  if(x0>x1||y0>y1)return;
  int i=rain.size();
  rain.push_back({P4(x,y,d.x,d.y),P4(1/(l*l),1/(r*r),a.z,gain),P4(light)});
  for(int v=y0;v<=y1;v++)for(int u=x0;u<=x1;u++)tiles[u+columns*v].push_back(i);
 }
 V glint(V p){
  return mix(V(.62f,.84f,1.f),V(1.f,.70f,.401f),sat(.19f+.72f*glow((p.x-.36f*p.y+2.34f)*1.8f)+.42f*glow((p.x-4.52f)*1.9f)));
 }
 void spray(V at,V normal,float t,int id,float size){
  if(t<0||t>.148f)return;
  int n=3+int(rnd(id)*4);
  for(int i=0;i<n;i++){
   int k=id*47+i*53;
   float u=rnd(k)*tau,up=.31f+.82f*rnd(k+18);
   V vel=(normal*up+V(cosf(u),sinf(u),0)*(.13f+.49f*rnd(k+9)))*size;
   V p=at+vel*t-V(0,0,4.91f*t*t);
   if(p.z<at.z-.003f)continue;
   float v=sm(.14f,.042f,t);
   sprite(p,vel-V(0,0,9.82f*t),size*(.00066f+.0013f*rnd(k+23)),glint(p),v*(.28f+.49f*rnd(k+108)));
  }
 }
 void air(){
  // Rain moves through world space with a shared horizontal gust and
  // size-dependent terminal velocity. Cull fine, distant drops progressively.
  const float s=centre*7.25f;
  float drift=-1.94f*s+.29f*sinf(2.05f*s-.61f)+.147f*sinf(4.1f*s),dy=-1.38f*s+.32f*cosf(1.4f*s);
  float wx=-1.94f+.58f*cosf(2.05f*s-.61f)+.60f*cosf(4.1f*s),wy=-1.38f-.45f*sinf(1.4f*s);
  float xmin=eye.x,xmax=eye.x,ymin=eye.y,ymax=eye.y;
  for(int x:{0,W})for(int y:{0,H}){
   V p=world(x,y,0);
   xmin=min(xmin,p.x);xmax=max(xmax,p.x);ymin=min(ymin,p.y);ymax=max(ymax,p.y);
  }
  for(int x=floorf(xmin-drift-1.f);x<xmax-drift+1.1f;x++)
   for(int y=floorf(ymin-dy-1.f);y<ymax-dy+1.1f;y++){
    unsigned cell=unsigned(x)*3122383u+unsigned(y)*82344721u;
    for(unsigned j=0;j<2960;j++){
     unsigned k=cell+j*85387u;
     float size=rnd(k+45),vt=5.24f+size*3.89f;
     float z=40.f*fract(rnd(k+53)-s*vt/40.f);
     if(z>eye.z-.52f||z<.06f)continue;
     float depth=eye.z-z;
     float density=1.f/(1.f+sq(depth/7.5f));
     float selection=sm(density*1.12f,density*.72f,rnd(k+99));
     if(selection<.01f)continue;
     V p(x+rnd(k+137)+drift,y+rnd(k+60)+dy,z);
     V a=project(p);
     if(a.x<-W*.12f||a.x>W*1.12f||a.y<-H*.15f||a.y>H*1.15f)continue;
     float proximity=sm(.66f,.085f,depth/eye.z);
     float haze=(.000145f+.0026f*sq(proximity))*W;
     float focus=sm(.025f,.15f,depth/eye.z)*sm(.04f,.44f,z);
     float light=.27f+.93f*glow((p.x+.62f*p.y+2.1f)*1.36f)+.44f*glow((p.y-1.2f)*2.6f);
     float power=(.026f+.126f*sq(rnd(k+37)))*focus*selection*(.54f+.61f*light);
     V velocity(wx+.23f*signedrnd(k+2),wy+.19f*signedrnd(k+5),-vt);
     sprite(p,velocity,.00061f+.00113f*size,glint(p),power,haze,true);
    }
   }
  first.reserve(tiles.size()+1);first.push_back(0);
  for(auto&v:tiles){
   list.insert(list.end(),v.begin(),v.end());first.push_back(list.size());
  }
  if(list.empty())list.push_back(0);
  if(rain.empty())rain.resize(1);
 }
 void track(const Walker&a){
  Downstep step;step.ground=P4(a.base.x,a.base.y,a.rb,a.dir);
  for(int h:{-1,1}){
   float fp=fract(a.phase/tau+(h>0?0.f:.5f));
   float swing=sm(0,.19f,fp)*sm(.5f,.19f,fp);
   float reach=fp<.5f?2*ease(fp*2)-1.f:3.f-4.f*fp;
   V p=a.base+V(a.dir*(reach*a.stride-.056f),(.104f-.018f*swing)*h,0);
   (h<0?step.left:step.right)=P4(p.x,p.y,fp,a.stride);
   if(fp>.49f&&fp<.65f){
    float delta=(fp-.49f)*1.19f;
    for(int j=0;j<3;j++)spray(p+V(a.dir*.046f*j,h*.041f,.004f),V(.23f*a.dir,.34f*h,.98f),delta-j*.025f,a.id*539+h*59+j*294,1.29f);
   }
  }
  unsigned pos=tracks.size();tracks.push_back(step);
  int cx=floorf(a.base.x)+16,cy=floorf(a.base.y)+16;
  for(int y=max(0,cy-1);y<=min(31,cy+1);y++)for(int x=max(0,cx-1);x<=min(31,cx+1);x++){
   auto* row=&grid[(y*32+x)*12];if(*row<11){row[++row[0]]=pos;}
  }
 }
 void shoe(const Walker&,V,V,int);
 void body(const Walker&);
 void canopy(const Walker&);
 void make(){
  for(auto&a:gang){
   V p=project(a.tip);
   float z=fl/p.z;
   if(p.x< -3.2f*z||p.x>W+3.2f*z||p.y< -3.2f*z||p.y>H+3.2f*z)continue;
   if(!a.lead){
    float press=.58f*sinf(a.id*23.71f+.92f*s)+.34f*sinf(a.phase+.67f*a.id);
    a.n=unit(a.n+V(.139f*signedrnd(a.id*85)+a.dir*.044f*press,
                    .105f*signedrnd(a.id*83)+.064f*press,0));
    a.v=unit(cross({0,1,0},a.n));a.w=cross(a.n,a.v);
    a.yaw+=.113f*press;
    if(a.id==835||a.id==636)a.color=V(.213f,.129f,.149f);
    if(a.id==769||a.id==1033)a.color=V(.097f,.176f,.187f);
    if(a.id==704||a.id==904)a.color=V(.081f,.123f,.189f);
    if(a.id==900||a.id==704||a.id==839)a.pattern=1;
    if(a.id==834||a.id==638||a.id==771||a.id==967){
     a.pattern=4;a.color=V(.41f,.49f,.514f);
    }
   }
   track(a);body(a);canopy(a);
  }
  air();
 }
};

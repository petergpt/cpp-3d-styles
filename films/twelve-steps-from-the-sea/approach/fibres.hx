#pragma once
#include <csignal>
namespace Passenger {
#include "../passenger/lighting.hpp"
}

// Directly reuse the comb, per-strand melanin, accumulative fibre shadow and
// longitudinal highlights of the seat and crossing shots. The walk is shot
// from the opposite side. Here a positive comb-space Z points to the nape.
struct WalkHair {
 using F=Passenger::V;
 static constexpr float mm=.001092f;
 struct Point{V p,colour;float width;};
 vector<Point> points;
 vector<Passenger::hair::Strand> paths;
 WalkHair(const Camera&camera,const People::Pace&pace){
  static const Passenger::hair::Groom groom;
  People::Upper upper(pace);
  auto frame=upper.head();
  V eye=unit(camera.e-frame.h),right=unit(cross(Y,eye)),up=cross(eye,right);
  auto local=[&](V a){return F(dot(right,a),dot(up,a),dot(eye,a));};
  Passenger::Shot light(32,16,0.f);
  float sec=pace.frame/24;
  light.sec=sec;
  light.head={local(-frame.x),local(frame.y),local(-frame.z)};
  light.key=local(unit(V{-3.69f,4.26f,-1.49f}-frame.h));
  light.sky=local(unit(Y*.89f+V{-.12f,0,-.51f}));
  light.edge=local(unit(V{4.07f,4.28f,5.57f}-frame.h));
  light.keyColor=F(.733f,.907f,.97f);
  light.skyColor=F(.207f,.259f,.294f)*(.85f+.15f*pace.lift);
  light.edgeColor=F(.28f,.143f,.071f);
  Passenger::hair::LightField field(light,groom);
  Passenger::Expose expose(light,field);
  // Each family is represented by deterministic samples without changing
  // the full optical depth. The same samples are used for every exposure.
  constexpr int interval=3;
  points.reserve(groom.fibres.size()/interval+1024);
  paths.reserve(groom.locks.size()/interval+16);
  // Follow the acceleration of the head, with a separate angular lag
  // at the hanging ends. A wet parting stays put when she looks up.
  auto earlier=[](float f){return People::Upper(People::Pace(f)).head();};
  auto lag=earlier(pace.frame-1.82f),prior=earlier(pace.frame-3.64f);
  auto comb=[&](V d){return V{-dot(d,frame.x),dot(d,frame.y),-dot(d,frame.z)};};
  V delta=(prior.h-lag.h)+(frame.h-lag.h);
  V drag=comb(-delta)*(.34f/(mm*sqrtf(1+delta.len2()/.00017f)));
  V along=comb(frame.x-lag.x),high=comb(lag.y-frame.y),back=comb(frame.z-lag.z);
  V gravity=comb(-Y)+Y;
  float gust=.74f*sine(sec*1.37f)+.24f*sine(sec*3.11f);
  for(int i=0;i<groom.locks.size();i+=interval){
   int id=min(int(groom.locks.size()-1),i+int(h1(i+881)*interval));
   auto run=groom.locks[id];
   const auto*f=groom.fibres.data()+run.first;
   paths.push_back({int(points.size()),run.n});
   for(int j=0;j<run.n;j++){
    F p=f[j].p;
    float tip=sq(f[j].tip),loose=ss(1.4f,7.4f,f[j].frizz),low=ss(-24.f,-76.f,p.y);
    float contact=low*ss(17.f,61.f,p.z);
    float temple=ss(-36.f,-76.f,p.x)*ss(29.f,-33.f,p.z)*expf(-sq((p.y-38.f)/43.f));
    p.x+=8.71f*temple;
    p.z+=11.61f*temple;
    p.y-=4.31f*temple;
    // The nearer temple has slipped forward over the tortoiseshell arm.
    // Keep the tips clear of the earring and of the front of the lens.
    float side=ss(35.f,68.f,p.x)*ss(48.f,1.f,p.z)*ss(82.f,23.f,p.y);
    p.x+=(7.23f+.53f*tip)*side;
    p.z-=(10.42f+2.84f*tip)*side;
    p.y-=(2.6f+7.32f*tip)*side;
    V angular=(along*p.x+high*p.y+back*p.z)*.218f;
    V offset=(drag+angular+gravity*3.54f)*(tip*(.44f+.43f*low+.36f*loose));
    p.x+=offset.x+tip*(.52f+loose)*(.96f*gust+.42f*sine(f[j].phase+2.1f*sec));
    p.z+=offset.z-tip*(.58f+.51f*f[j].damp)*.73f*gust-1.4f*contact*pace.dip;
    p.y+=offset.y*.57f-low*(3.84f+tip*1.61f*f[j].damp);
    F tangent=light.head.vec(Passenger::uni(f[min(run.n-1,j+1)].p-f[max(0,j-1)].p));
    F normal=light.head.vec(Passenger::uni((p-F(-1.41f,15.36f,8.4f))*F(1.12f,.928f,1.f)));
    F c=expose.hairColor(f[j],tangent,p,normal);
    float reflected=ss(.33f,.91f,normal.y)*(.036f+.075f*f[j].white)*(1-.86f*pace.lift);
    float glancing=ss(-23.f,84.f,p.y)*ss(-.69f,.51f,normal.z);
    float silver=(.431f+.57f*f[j].white)*(.044f+.956f*glancing);
    c=c*F(.92f,.955f,.97f)+F(.19f,.068f,.041f)*reflected+F(.025f,.032f,.035f)*silver;
    V colour{c.x,c.y,c.z};
    points.push_back({V{p.x,p.y,p.z}*mm,colour,f[j].width*mm*interval});
   }
  }
 }
};

// A small premultiplied layer over the face and ear. Accumulating area
// along the dominant projected axis keeps fine hairs stable below a pixel.
struct HairImage {
 struct Pixel{V c;float alpha=0,depth=0;};
 int x0=0,y0=0,w=0,h=0;
 vector<Pixel> film;
 void paint(const WalkHair&hair,const Camera&cam,const People::Pace&pace,
            int pw,int ph,int px,int py,const vector<FaceRef>&surface){
  auto head=People::Upper(pace).head();
  V centre=cam.project(head.h);
  float radius=.178f*cam.fl/max(.3f,centre.z-.185f);
  x0=max(px,int(centre.x-radius-1));
  y0=max(py,int(centre.y-radius-1));
  w=min(px+pw,int(centre.x+radius+2))-x0;
  h=min(py+ph,int(centre.y+radius+2))-y0;
  if(w<=0||h<=0)return;
  film.resize(w*h);
  struct Projected{V p;float diameter;};
  struct Link{int index,next;};
  constexpr int bins=608;
  array<int,bins> first;first.fill(-1);
  vector<Projected> path(hair.points.size());
  vector<Link> links;links.reserve(hair.points.size());
  for(auto run:hair.paths){
   for(int j=0;j<run.n;j++){
    int k=run.first+j;
    auto point=hair.points[k];
    V world=head.h-head.x*point.p.x+head.y*point.p.y-head.z*point.p.z;
    V p=cam.project(world)-V{x0+.5f,y0+.5f,0};
    path[k]={p,cam.fl*point.width/p.z};
    if(!j)continue;
    float depth=.5f*(p.z+path[k-1].p.z)-centre.z;
    int bin=std::clamp(int(.5f*bins+depth*1871.f),0,bins-1);
    links.push_back({k-1,first[bin]});first[bin]=int(links.size()-1);
   }
  }
  auto add=[&](int x,int y,float z,float area,V pigment){
   if(unsigned(x)>=unsigned(w)||unsigned(y)>=unsigned(h)||area<.000009f)return;
   Pixel&q=film[x+y*w];
   if(q.alpha>.998f||surface[x+x0-px+(y+y0-py)*pw].inv*z>1.000016f)return;
   float a=min(.971f,area)*(1-q.alpha);
   q.c+=pigment*a;q.alpha+=a;q.depth=max(q.depth,1/z);
  };
  for(int bin=0;bin<bins;bin++)for(int l=first[bin];l>=0;l=links[l].next){
   int k=links[l].index;
   auto&p=path[k];auto&q=path[k+1];V d=q.p-p.p;
   bool horizontal=abs(d.x)>=abs(d.y);
   float x=horizontal?p.p.x:p.p.y,y=horizontal?p.p.y:p.p.x;
   float dx=horizontal?d.x:d.y,dy=horizontal?d.y:d.x;
   if(abs(dx)<.0001f)continue;
   float slope=dy/dx,len=sqrtf(1+slope*slope);
   float low=min(x,x+dx),high=max(x,x+dx);
   int i0=max(0,int(floorf(low+.5f))),i1=min((horizontal?w:h)-1,int(floorf(high+.5f)));
   for(int i=i0;i<=i1;i++){
    float a=max(low,i-.5f),b=min(high,i+.5f);
    float t=(.5f*(a+b)-x)/dx,across=y+t*dy;
    int j=int(floorf(across));float frac=across-j;
    float area=len*mix(p.diameter,q.diameter,t)*(b-a);
    V pigment=mix(hair.points[k].colour,hair.points[k+1].colour,t);
    float z=mix(p.p.z,q.p.z,t);
    if(horizontal){add(i,j,z,area*(1-frac),pigment);add(i,j+1,z,area*frac,pigment);}
    else{add(j,i,z,area*(1-frac),pigment);add(j+1,i,z,area*frac,pigment);}
   }
  }
  // Tone-map only after the premultiplied strand colours have mixed.
  for(auto&q:film)if(q.alpha>.00001f){
   V v=q.c/q.alpha;
   auto c=Passenger::develop({v.x,v.y,v.z});
   q.c=V{c.x,c.y,c.z}*(q.alpha*.949f);
  }
 }
 V over(int x,int y,V back,float ref,float&depth)const{
  x-=x0;y-=y0;
  if(x<0||y<0||x>=w||y>=h)return back;
  const auto&q=film[x+y*w];
  if(q.depth<=ref)return back;
  // Through the fringe the background continues to scatter light. A
  // binary depth cutoff makes a dark outline around otherwise faint tips.
  depth=max(depth,mix(ref,q.depth,ss(.062f,.924f,q.alpha)));
  return q.c+back*(1-q.alpha);
 }
};

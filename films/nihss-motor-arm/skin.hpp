#pragma once
#include "surface.hpp"
struct Digit {
 double x,y,z,length,radius,spread,flex;
 V center(double d)const{
  double t=d/length;
  return {x+spread*d,y-flex*d-5.0*sq(max(0.,t-.38))-1.85*smooth(.68,1.,t),z+d};
 }
 double dist(V p)const{
  double d=p.z-z,t=clamp(d/length,0.,1.);
  V v=p-center(t*length);
  double r=radius*(1.03-.24*t+.125*bell(t/.18)+.083*bell((t-.455)/.085)+.059*bell((t-.767)/.08)+.018*bell((t-.97)/.1));
  double w=r*(1-.08*smooth(.8,1.,t));
  double h=r*(1.01+.075*bell((t-.2)/.14));
  double dorsal=sat(v.y/6);
  double ridges=(.17*cos((t-.47)*167+v.x*.31)*bell((t-.46)/.054)+.11*cos((t-.765)*202)*bell((t-.766)/.036));
  double nail=smooth(.78,.88,t)*smooth(.82,.46,abs(v.x)/r);
  return sqrt(sq(v.x*r/w)+sq(v.y*r/h)+sq(v.z*1.06))-r+dorsal*(ridges+.37*nail);
 }
};
constexpr Digit fingers[]={
 {-28.4,1.0,91,72,9.3,-.052,.073},
 {-8.4,3.4,94,80.5,9.7,-.008,.122},
 {11.3,1.6,91,75,9.2,.034,.157},
 {29.3,-2.2,83,59.8,8.4,.119,.272}};
double taper(V p,V a,V b,double r0,double r1){
 V d=b-a; double t=sat(dot(p-a,d)/dot(d,d));return len(p-a-d*t)-line(r0,r1,t);
}
struct Profile{double z,w,h,cx,cy;};
constexpr Profile sections[]={
 {-417,48,47,0,0},{-371,51,49,0,-1},{-326,46,46,1,0},
 {-284,42,42,2,-1},{-270,41,40,2,-2},{-256,40,39,1,-3},
 {-242,40,39,-1,-1},{-212,42,40,-2,1.3},{-181,40,37,-2,1.2},
 {-143,37.3,34.2,-1,0},{-108,33.6,29.5,-1,-.4},{-72,30.2,24.5,-1,0},
 {-42,28.4,21.3,-.2,.7},{-22,27.7,18.9,1,.35},{-10,28.8,18.5,1.4,0},
 {0,28.4,17.9,1.1,-.7},{12,30.7,18.2,1,-1.1},{29,35,18.7,1.1,-1.25},
 {54,38.9,17.6,.9,-1.8},{73,40.9,15.8,.8,-1.6},{87,39.1,14.7,.1,-1.3},
 {103,34.2,11.2,-1,-.6},{114,24,8,0,0},{126,21,6,0,0}};
Profile profile(double z){
 int i=1;while(i+2<int(size(sections))-1&&z>sections[i+1].z)i++;
 auto a=sections[i-1],b=sections[i],c=sections[i+1],d=sections[i+2];
 double w=c.z-b.z,t=sat((z-b.z)/w);
 auto curve=[&](double Profile::*f){return line(b.*f,c.*f,ramp(t))+w*t*(1-t)*((1-t)*(c.*f-a.*f)/(c.z-a.z)-t*(d.*f-b.*f)/(d.z-b.z));};
 return {z,curve(&Profile::w),curve(&Profile::h),curve(&Profile::cx),curve(&Profile::cy)};
}
inline double vessel(V p){
 double z=p.z,x=p.x;
 double m=x+8+6*sin(.029*z+.7)+1.3*sin(z*.108)+.7*cos(z*.18);
 double n=x-12-4*cos(.044*z)+1.2*sin(.107*z);
 double bridge=x-3-.41*(z-34)-2*sin(z*.14);
 double r=bell(m/1.72)*smooth(-206,-90,z)*smooth(87,45,z);
 r+=.86*bell(n/1.52)*smooth(-112,-43,z)*smooth(89,57,z);
 r+=.73*bell(bridge/1.58)*smooth(0,18,z)*smooth(62,48,z);
 return min(1.,r);
}
double limbField(V p){
 double z=p.z;
 if(z>1&&abs(p.y)>48)return abs(p.y)-40;
 if(z<-5&&(abs(p.x)>57||abs(p.y)>56))return 9.;
 double f=150;
 if(z<115){
  Profile q=profile(z);
  double a=(p.x-q.cx)/q.w,b=(p.y-q.cy)/q.h;
  double d=(sqrt(a*a+b*b)-1)*q.h;
  if(abs(d)<10){
   // Olecranon, epicondyles and extensor masses run into the carpus.
   d-=1.9*bell((z+255)/16)*smooth(-.63,-.97,b);
   d-=2.4*bell((z+252)/12)*smooth(.66,.99,abs(a));
   d+=1.05*bell((z+268+5*a)/17)*smooth(.5,.96,b);
   d-=2.1*bell((a+.65+.0017*(z+185))/.39)*bell((z+186)/66);
   d-=2.1*bell((a-.51)/.28)*bell((z+145)/67);
   d-=2.65*bell((z+12)/8)*bell((a-.83)/.26)*smooth(.1,.37,b);
   d-=1.4*bell((z+8)/7)*bell((a+.9)/.22);
   if(b>0){
    double hump=0;
    for(auto& finger:fingers){
     double cx=finger.x*line(.32,1.,sat((z+35)/125));
     double u=p.x-cx;
     hump+=1.24*bell(u/3.55)*bell((z-35)/63);
     hump+=2.25*bell(u/7.3)*bell((z-finger.z+5)/10);
    }
    d-=smooth(.16,.72,b)*(hump+.59*vessel(p));
    d+=.28*bell((z-2+2*a)/1.35)*smooth(.5,.9,b);
   }
   d+=.27*sin(3*a+.051*z)*cos(4*b-.059*z);
  }
  f=roundMax(d,z-99+9*sq(a)+5*a,6.);
  f=max(f,-z-392.);
 }
 if(z>-6){
  // Thenar and first web space. Three phalangeal sections of the thumb.
  f=blend(f,eggD(p-V{-25,-6,38},18,16,32),7);
  f=blend(f,taper(p,{-24,-3,24},{-44,-10,58},15,12),6);
  f=blend(f,taper(p,{-44,-10,58},{-52,-16,85},12,10.5),3);
  f=blend(f,taper(p,{-52,-16,85},{-55,-23,105},10.5,9.1),3.6);
  f=blend(f,eggD(p-V{-32,-6,68},12,8.6,24),6);
 }
 if(z>59)for(auto& d:fingers){
  if(abs(p.x-d.x)>24)continue;
  f=blend(f,d.dist(p),line(7.,1.5,smooth(92,115,z)));
 }
 return f;
}
struct Skin {
 Mesh mesh;
 struct Strand{int id;V offset;double grey;};
 vector<Strand> hairs;
 Skin(){
  auto portrait=[](V p,V n,auto field){
   double mottling=noise(p*.045)*7+noise(p*.13)*5+noise(p*.47)*5.6+noise(p*.92)*6.2;
   double freckle=smooth(.47,.88,noise(p*.41))*smooth(-.2,.4,noise(p*.066));
   double dorsal=smooth(.15,.69,n.y);
   double tendon=vessel(p)*dorsal;
   double warm=bell((p.z+258)/22)+bell((p.z-93)/14)+.36*bell((p.z+9)/9);
   double wrinkles=0,nail=0,tip=0;
   if(p.z>88)for(auto& d:fingers){
    double t=(p.z-d.z)/d.length;
    V q=p-d.center(p.z-d.z);
    double x=q.x/d.radius;
    if(abs(x)>1.23)continue;
    warm+=.83*bell((t-.458)/.095)+.67*bell((t-.755)/.09)+.68*bell((t-.995)/.14);
    double s=t+.01*x*x+.005*noise(p*.34);
    wrinkles+=(.52+.48*sin(229*s))*(bell((s-.45)/.062)+bell((s-.765)/.032))*dorsal;
    double m=sq(x/.652)*sq(x/.58)+sq((t-.943)/.084);
    nail+=smooth(1.34,.73,m)*smooth(.28,.74,n.y);
    tip+=smooth(.97,1.021,t);
   }
   double k=mottling-30*freckle-25*wrinkles;
   V alb=V{182,129,101}+V{1,.91,.83}*k+V{6,-11,-10}*warm-V{21,6,1}*tendon;
   alb=alb+V{12,7,7}*smooth(-.3,-1.,n.y);
   alb=mix(alb,V{214,165,147}+V{14,23,18}*tip,sat(nail));
   double oc=0;
   if(p.z>35){
    for(double r:{3.,8.,16.,29.})oc+=sat(1-field(p+n*r)/r);
   }
   double scatter=1-.122*oc;
   double h=1-.52*smooth(-311,-348,p.z);
   return Point{p,n,alb,scatter*h,.56+.63*nail+.13*noise(p*.023)};
  };
  mesh.build({-67,-60,-397},{67,60,193},1.08,limbField,portrait);
  for(int i=0;i<int(mesh.vs.size());i++){
   auto& a=mesh.vs[i];V p=a.p;
   if(p.z < -285||p.z>52||a.n.y<-.45||hash3(i,2,82)<.961)continue;
   V axis=V{hash3(i,6,23)*2.1,.2,3.+hash3(i,41,8)*1.5};
   hairs.push_back({i,axis-a.n*dot(axis,a.n)+a.n*1.0,hash3(i,3,0)});
  }
 }
};
struct Frame3 {
 V l,u,d;
 Frame3(V axis,int s):d(unit(axis)){
  l=unit(ex-d*dot(ex,d))*s;u=unit(cross(d,l))*s;
 }
 V operator()(V q)const{return l*q.x+u*q.y+d*q.z;}
};
void limb(Scene& g,const Skin& skin,int side,bool active,double t,int pat){
 Pose p=armAt(side,active,t,pat);
 g.material=2;
 Frame3 a(p.E-p.S,side),b(p.R-p.E,side);
 double tilt=active?p.fore+deg*(2.1+(pat?3.3*ramp((t-2.1)/7.8):0)):13*deg;
 Frame3 hand(along(tilt)+ex*(active?.004*side:-.30*side),side);
 double relax=active?1.+.07*sin(2.1*t)+.13*pat*ramp((t-2.1)/7.8):1.34;
 auto skinning=[&](V q,V n,V& pos,V& normal){
  double e=smooth(-317,-194,q.z),w=smooth(-31,35,q.z);
  double roll=(active?(side>0?.275:.14):.24)*smooth(-210,12,q.z);
  auto spin=[&](V v){return V{v.x*cos(roll)-v.y*sin(roll),v.y*cos(roll)+v.x*sin(roll),v.z};};
  q=spin(q);n=spin(n);
  // Retarget the rest surface's 255 mm elbow landmark to this forearm.
  q.z*=q.z<0?rig::forearm/.255:1.;
  if(q.z>98)q.y-=(relax-1)*.0024*sq(q.z-98);
  V pa=p.E+a(q+ez*(rig::forearm*1000))*.001,pb=p.R+b(q)*.001,pc=p.R+hand(q)*.001;
  pos=mix(mix(pa,pb,e),pc,w);
  // Offset the bend towards the inside of the joint to preserve its volume.
  if(!active)pos=pos+(b.d-a.d)*(.016*bell((q.z+rig::forearm*1000)/48.));
  normal=unit(mix(mix(a(n),b(n),e),hand(n),w));
 };
 skin.mesh.draw(g,[&](const Point& v){
  V pos,n;skinning(v.p,v.n,pos,n);
  double shadow=v.shade;
  if(!active)shadow*=.83-.04*sat(-n.x*side);
  return lightPoint(g,pos,n,v.albedo,shadow,v.glint,true);
 });
 for(const auto& h:skin.hairs){
  auto& pt=skin.mesh.vs[h.id];V pos,n;skinning(pt.p,pt.n,pos,n);
  if(dot(n,g.cam.view)<-.06)continue;
  V aa=g.cam.project(pos),bb=g.cam.project(pos+b(h.offset)*.001);
  int steps=int(len(aa-bb))+1;
  for(int j=0;j<steps;j++){
   V m=mix(aa,bb,j/double(steps));
   int x=int(m.x),y=int(m.y);if(x<1||x>=W-1||y<1||y>=H-1)continue;
   int id=y*W+x;if(abs(g.z[id]-m.z)>.004)continue;
   V c=color(g.buf[id]);
   double light=dot(n,g.light);
   double value=h.grey>.36?47+36*light:-40;
   g.buf[id]=rgb(c+V{1,.96,.94}*(value*.30*(1.-j/double(steps))));
  }
 }
}

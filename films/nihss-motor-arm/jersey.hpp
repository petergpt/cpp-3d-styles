#pragma once
#include "surface.hpp"
// A tailored knit surface: rest coordinates are relative to the shoulder line.
// Soft unions connect the sleeve heads to the torso without sphere overlaps.
struct Jersey {
 int side;
 Mesh mesh;
 struct Sleeve {
  double x,y,d,hem,r,angle;
  Sleeve(V p,int s,bool reach){
   x=s*p.x-rig::halfSpan*1000;
   double z=p.z-1000*rig::restZ;
   y=reach?p.y:z*.978+p.y*.208;
   d=reach?z:-p.y*.978+z*.208;
   x-=reach?.029*d:.114*d;
   angle=atan2(y,x);
   hem=170+4.2*sin(3*angle+.2)+2.4*cos(2*angle)+1.2*sin(5*angle);
   r=sqrt(x*x+y*y);
  }
  double field(bool reach)const{
   double a=angle;
   double shoulder=bell((d+1)/72);
   double width=63+4*shoulder+4.8*bell((d-105)/58);
   double b=d+17*sin(2*a+.9)+4.2*sin(3*a)+d*.087*cos(a);
   double fold=4.8*bell((b-142)/13)-3.9*bell((b-126)/8)+3.2*bell((b-96)/17);
   fold+=2.3*sin(6*a+d*.021)+1.7*cos(9*a-d*.015)+1.1*sin(3*a+d*.06+.9*cos(5*a));
   fold+=5.9*bell((d-51+34*sin(a+.6))/13)-3.3*bell((d-36+34*sin(a+.6))/9);
   fold+=1.5*bell((d-83+13*cos(a*4))/9);
   double end=hem-d;
   width+=(fold*smooth(0,38,end)+2.7*bell((end-33)/11)+1.8*sin(6*a+d*.004))*smooth(-6,85,d);
   width-=2.2*bell((end-26)/2.8);
   width+=1.8*bell((end-4)/2);
   double f=sqrt(sq(r)+sq(min(d,0.)*1.12))-width;
   double edge=roundMax(f,-end,4.0);
   // The inside of the cuff turns back toward the skin.
   return roundMax(edge,min(end-18,50.-r),2);
  }
 };
 double field(V p)const{
  double x=p.x,y=p.y,z=p.z;
  double a=abs(x),u=x*side;
  double width=181-7*bell((y+225)/82)+14*bell((y+97)/86)+12*bell((y+408)/118);
  double depth=123+13*bell((y+142)/83)+17*bell((y+423)/113);
  double center=15+26*smooth(-194,-415,y);
  double r=pow(sq(sq(x/width))+sq(sq((z-center)/depth))+.99*sq(x/width)*sq((z-center)/depth),.25);
  double edge=(r-1)*156;
  double cap=y-121+.325*a+.00051*x*x+.0047*sq(z-4);
  double f=roundMax(edge,cap,63.);
  double rho=sqrt(x*x+sq((z-3)*.94));
  double trim=95-.56*(z-3);
  f=blend(f,roundMax(rho-82,y-trim,8),22.);
  f=roundMax(f,min(64-rho,y-10),5.);
  if(abs(f)<31&&y<55){

   double h=y+97+.44*u+.0016*u*u;
   double drape=6.7*bell((h-50)/22)-4.3*bell((h-26)/11);
   drape+=5.7*bell((h+28)/24)-3.9*bell((h+4)/12);
   drape*=bell((u-100)/119);
   double rib=y+245-.23*u-21*sin(u*.014);
   drape+=5*bell((rib+49)/23)-4.1*bell((rib+74)/12)+3.1*bell((rib+97)/23);
   drape+=3.7*bell((rib-68)/14)*smooth(76,190,a);
   drape+=5.5*bell((y+386-.28*u)/26)-3.5*bell((y+363-.28*u)/16);
   double w=x+.15*y+9*sin(.026*y+.009*x)+5*sin(z*.061);
   drape+=smooth(-117,-270,y)*(2.5*sin(.049*w+.087*z)+1.2*sin(.11*w));
   drape+=2.5*noise(p*.023)+1.5*noise(p*.04)+.45*noise(p*.084);
   drape+=4*bell((u-159+.15*y)/13)*bell((y+119)/124);
   f-=drape*smooth(53,-56,y);
  }
  if(a>59&&y>-333){
   bool active=u>0;
   Sleeve arm(p,x>0?1:-1,active);
   if(arm.d<249&&arm.d>-160&&arm.r<149){
    double delta=arm.field(active);
    double joint=active?line(43,11,smooth(7,114,arm.d)):line(36,11,smooth(0,130,arm.d));
    f=blend(f,delta,joint);
   }
  }
  return max(f,-y-540);
 }
 double weight(V p)const{
  return smooth(66,175,p.x*side)*smooth(-92,17,p.z)*smooth(-168,-75,p.y);
 }
 V locate(V p,double h,double angle,double t)const{
  double b=weight(p);
  double v=b*angle,c=cos(v),sn=sin(v);
  double pivot=1000*rig::restZ;
  double y=p.y*c-(p.z-pivot)*sn+b*1000*rig::lift(angle);
  double z=(p.z-pivot)*c+p.y*sn+pivot+b*1000*rig::advance(angle);
  y+=h*1000*smooth(-413,-12,p.y);
  z+=h*720*bell((p.y+150)/150)*smooth(40,146,p.z)*(1-b);
  return {p.x*.001-.006*b*side,rig::restY+y*.001,z*.001};
 }
 V collar(double a,double v)const{
  double r=66+19*v;
  double z=3+r*sin(a);
  return {r*cos(a),98-.56*(z-3)-10*v+2*sin(v*pi),z};
 }
 V bib(double u,double v)const{
  double x=(u-.5)*32+.8*sin(v*4);
  double y=55-218*v;
  double lo=69,hi=204;
  for(int j=0;j<13;j++){
   double z=.5*(lo+hi);
   if(field({x,y,z})<0)lo=z;else hi=z;
  }
  return {x,y,hi+2.3+1.6*bell((u-.06)/.052)+.96*bell((u-.93)/.042)};
 }
 vector<V> placket;
 Jersey(int s):side(s){
  auto volume=[&](V p){return field(p);};
  auto mat=[&](V p,V n,auto& field){
   bool reach=p.x*side>0;
   Sleeve arm(p,p.x>0?1:-1,reach);
   double end=arm.hem-arm.d;
   double cuff=(arm.r<100&&abs(p.x)>107)?smooth(29,24,end):0;
   double y=p.y;
   double a=abs(p.x);
   double oc=0;
   for(double d:{7.,19.,54.,99.})oc+=sat(1-field(p+n*d)/d);
   double k=1-.174*oc;
   if(cuff&&end>3&&arm.r<58)k*=.25;
   k*=1-.6*bell((y-61)/83)*bell(p.x/122)*bell((p.z-59)/110);
   k*=1-.25*bell((p.x-33)/81)*bell((p.y+33)/70)*smooth(49,103,p.z);
   if(p.z>69&&y<37&&y>-173)k*=1-.47*bell((a-16)/4.8);
   double weave=9*noise(p*.36)+3*noise(p*.078)+3*noise(p*.61);
   V col=mix({49,85,96},{35,62,72},cuff)+V{.88,.96,1}*weave;
   // Raglan seam running from the neckline to the axilla.
   double seam=a-(102.-.51*y+.00083*y*y);
   double visibility=smooth(72,40,y)*smooth(-126,-72,y)*smooth(13,86,p.z);
   k*=1+visibility*(.11*bell((seam-3)/2.4)-.29*bell(seam/1.65)+.09*bell((seam+4)/2.1));
   if(cuff>.5)col=col+V{1,1,1}*(5*cos(127*arm.angle)+9*bell((end-5)/1.2)+6*bell((end-20)/1.25));
   return Point{p,n,col,k,.17};
  };
  mesh.build({-306,-550,-174},{306,164,269},2.65,volume,mat);
  for(int j=0;j<=96;j++)for(int i=0;i<=20;i++)placket.push_back(bib(i/20.,j/96.));
 }
 void draw(Scene& g,double t,int pat)const{
  double h=breathing(t);Pose pose=armAt(side,true,t,pat);double angle=pose.down;
  g.material=1;g.castingA=pose.S;g.castingB=pose.E;
  auto P=[&](V p){return locate(p,h,angle,t);};
  mesh.draw(g,[&](const Point& v){
   V pos=P(v.p),n=v.n;double tilt=angle*weight(v.p);
   if(tilt!=0)n={n.x,n.y*cos(tilt)-n.z*sin(tilt),n.y*sin(tilt)+n.z*cos(tilt)};
   double dx=v.p.x*side;
   double shade=v.shade;
   if(dx>40&&v.p.z<178&&v.p.y<0)
    shade*=1-.3*bell((dx-155)/81)*bell((v.p.y+105+135*angle)/88);
   return lightPoint(g,pos,n,v.albedo,shade,v.glint,false);
  });
  auto band=[&](double u,double v){return P(collar(2*pi*u,v));};
  g.patch(212,18,0x223f4b,band,.013);
  for(double v:{.11,.84})g.patch(210,3,0x4b6770,[&](double u,double j){
   return band(u,v+j*.039)+ey*.00064;
  },.01);
  auto flap=[&](double u,double v){
   u=clamp(u*20,0.,19.999);v=clamp(v*96,0.,95.999);
   int i=int(v)*21+int(u);
   return P(mix(mix(placket[i],placket[i+1],u-int(u)),mix(placket[i+21],placket[i+22],u-int(u)),v-int(v)));
  };
  g.patch(20,96,0x134253,flap,.01);
  for(double u:{.08,.91})g.patch(3,130,0x375f6a,[&](double i,double v){return flap(u+.017*i,v)+ez*.00063;},0);
  for(double v:{.28,.58,.88}){
   V o=flap(.5,v);
   V up=unit(flap(.5,v-.01)-flap(.5,v+.01)),n=unit(cross(ex,up));
   g.material=0;
   g.oval(o+n*.001,ex*.0072,up*.0074,n*.0019,0x0c222b,30,.07);
   g.oval(o+n*.0026,ex*.006,up*.006,n*.0014,0x736b55,30,.32);
   for(int a:{-1,1})for(int b:{-1,1})g.egg(o+n*.004+ex*(a*.00125)+up*(b*.00125),.00079,.00079,.00079,0x171818,10,.0);
   g.material=1;
  }
 }
};

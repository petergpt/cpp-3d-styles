#pragma once
#include "scene.hpp"
#include "rig.hpp"
constexpr int skin=0xb07b60, lip=0x9d5045, hair=0x302735, shirt=0x6c8895, trim=0x415f73, pants=0x2b4058;
struct Pose{
 V S,E,R,F; // shoulder, elbow, wrist, middle fingertip
 double down,fore;
};
double breathing(double t){return .003*sin(1.6*t)+.0008*sin(3.2*t);}
V along(double a){return {0,-sin(a),cos(a)};}
V dorsal(double a){return {0,cos(a),sin(a)};}
Pose armAt(int side,bool test,double t,int pattern){
 double d=pattern?ramp((t-2.1)/7.8):0;
 double a=test?(24*d+.23*sin(3.7*t)+.12*sin(9*t)+.07*sin(18.4*t))*deg:78*deg;
 double b=test?a-(6*d+.32*sin(2.1*t))*deg:20*deg;
 V S={side*rig::halfSpan,rig::restY+breathing(t),rig::restZ};
 if(test)S=S+V{-.006*side,rig::lift(a),rig::advance(a)};
 V E=S+unit(along(a)+ex*(side*(test?.029:.114)))*rig::humerus;
 V R=E+unit(along(b)-ex*(side*(test?.057:.335)))*rig::forearm;
 double w=test?b+deg*(1.2+2*d):20*deg;
 V F=R+along(w)*.099-ex*(.002*side)+(along(w+.07)*.47+along(w+.15)*.29+along(w+.23)*.24)*.089;
 return {S,E,R,F,a,b};
}

#include "skin.hpp"
#include "jersey.hpp"
void body(Scene& g,const Jersey& jersey,int s,double t,int pat){
 double h=breathing(t);
 g.material=0;
 for(int i:{-1,1})g.egg({i*.11,.464,.233},.106,.113,.284,0x263543,48);
 g.egg({0,.724,-.201},.276,.261,.061,0x263743,62);
 g.egg({0,.718,-.18},.269,.26,.063,0x303f46,62);
 g.material=2;
 g.patch(108,60,0x925943,[&](double u,double v){
  double a=u*pi*2,r=.053+.023*bell((v-.26)/.208)+.003*bell((v-.89)/.12);
  r+=.006*bell((cos(a)+.64-.34*v)/.16)+.001*sin(v*25+sin(a)*4);
  return V{r*cos(a),.947+.25*v+h,r*1.04*sin(a)+.027*v-.008};
 });
 jersey.draw(g,t,pat);
}

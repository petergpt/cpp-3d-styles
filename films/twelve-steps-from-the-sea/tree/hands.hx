#pragma once
#include "palm.hx"
struct Hands {
 Geometry&g;const Held&a;
 void lay(const Palm&hand,float d){
  float relax=d>0?ss(-1.15f,.667f,a.sec):ss(-2.14f,-.637f,a.sec);
  float press=pulse((a.sec-(d>0?-.63f:-1.478f))/.427f);
  float tremor=.15f*sinf(a.sec*2.17f+d*.928f)+.093f*sinf(a.sec*3.49f-.874f*d);
  V shift=d>0?V{.61f+2.74f*(1-relax),-5.63f+3.46f*(1-relax),.247f+tremor}:
              V{1.02f+4.54f*(1-relax),2.71f+3.74f*(1-relax),.137f+tremor};
  shift.z+=.46f*press;
  auto skin=[&](V p,V n,P uv){
   float pad=ss(15.5f,36.f,p.z)*ss(62.f,31.f,p.y)*ss(97,69,p.x);
   float ridge=ss(16.7f,34.1f,p.z)*ss(51.3f,31,p.y);
   p+=shift*pad;
   p.z+=.081f*press*(p.x-74)*ridge;
   if(p.z>17.f&&abs(p.y)<45.91f&&p.x<75.39f){
    float x=abs(p.x)-63.81f,y=abs(p.y)-35.54f;
    float gap=sqrtf(sq(max(x,0.f))+sq(max(y,0.f)))-10.33f;
    p.z+=max(0.f,35.32f-p.z)*ss(1.46f,-.79f,gap);
   }
   p.x*=d;n.x*=d;
   return Vert{a.at(p),unit(a.vec(n.x,n.y,n.z)),uv};
  };
  Mat flesh{SKIN,0xb78166,d<0?580.f:581.f};
  vector<Vert> nodes;nodes.reserve(hand.nodes.size());
  for(auto&v:hand.nodes)nodes.push_back(skin(v.p,v.n,{v.open,0}));
  for(auto&t:hand.faces)g.tri(nodes[t[0]],nodes[t[1]],nodes[t[2]],flesh);
  // Short unvarnished nail. Project the nail bed back to the contour along
  // the normal of the distal phalanx before forming the eponychium.
  constexpr int nc=37,nr=35;
  Vert row[nc+1];
  V ax=hand.thumbAxis(),top=hand.thumbN(),right=hand.thumbX();
  float twist=(d<0?-.193f:.132f);
  top=rotate(top,ax,twist);right=unit(cross(ax,top));
  for(int j=0;j<=nr;j++){
   Vert last,old;float v=j/float(nr);
   for(int i=0;i<=nc;i++){
    float u=i/float(nc)*2-1;
    float s=6.03f+v*14.24f+sq(u)*(1.72f-4.37f*v)+.186f*sin(6.3f*u+7.2f*v);
    float across=u*(6.237f-.559f*v)*(.71f+.29f*ss(0,.21f,v)-.088f*ss(.85f,1,v));
    V p=hand.thumbBase()+ax*s+right*(across-.683f);
    float lo=-.72f,hi=13;
    for(int k=0;k<15;k++){
     float h=.5f*(lo+hi);
     if(hand.fieldAt(p+top*h)>0)hi=h;else lo=h;
    }
    p+=top*lo;
    float edge=min(1-abs(u),2*min(v,1-v));
    V n=hand.normal(p,1.21f);
    p+=n*(.004f+.211f*ss(-.019f,.18f,edge)+.075f*(1-sq(u)));
    n=unit(n+right*(.117f*u)+ax*(.078f*(v-.42f)));
    Vert q=skin(p,n,{u,v});
    if(i&&j)g.quad(old,row[i],q,last,{SKIN,0xc48f7b,561.f});
    old=row[i];last=q;row[i]=q;
   }
  }
 }
 void make(){
  static const Palm hand;
  lay(hand,-1);lay(hand,1);
 }
};

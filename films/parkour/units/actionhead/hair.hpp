#pragma once
#include "head.hpp"
// One physical coiffure in the performer's coordinates. A smooth outer scalp,
// carved parting and curved ridges carry the local anisotropic fibre shading.
// Low-frequency colour variation lives in space. Stretching this field along
// the local comb direction produces tuft groups with unequal widths and ends.
static unsigned scramble(unsigned x){
 x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;return x^(x>>16);
}
static F grit(int x,int y,int z){
 uint32_t h=scramble((unsigned)x*0x13a5ba1du+(unsigned)y*0x9e3779b9u+(unsigned)z*0xb5314263u);
 return int(h&0xffffu)*(1.f/32768)-1;
}
static F cloud(F x,F y,F z){
 int a=int(floorf(x)),b=int(floorf(y)),c=int(floorf(z));
 F i=smooth(0,1,x-a),j=smooth(0,1,y-b),k=smooth(0,1,z-c);
 auto row=[&](int u,int v){return mix(grit(a,u,v),grit(a+1,u,v),i);};
 auto slab=[&](int v){return mix(row(b,v),row(b+1,v),j);};
 return mix(slab(c),slab(c+1),k);
}
struct Groom {
 bool older;
 F hairline(F t)const{
  F a=fabsf(t);
  F edge;
  if(older){
   edge=-66.f-6*bell(t+.06f,.30f)+24*bell(t-.72f,.32f)+7*bell(t+.70f,.17f);
   edge=mix(edge,-18.f,smooth(.57f,.94f,a));
   edge=mix(edge,24.f,smooth(.83f,1.24f,a));
   edge-=30*bell(a-1.53f,.21f);
   edge=mix(edge,51.f,smooth(1.62f,2.16f,a));
   edge-=12*smooth(2.27f,2.99f,a);
  }else{
   edge=-40.f-10*bell(t+.32f,.22f)+6*bell(t-.16f,.47f);
   edge+=.75f*bell(t-.27f,.36f)-1.5f*bell(t-.80f,.28f);
   edge=mix(edge,-23.f,smooth(.52f,.95f,a));
   edge=mix(edge,17.f,smooth(.83f,1.20f,a));
   edge-=26*bell(a-1.51f,.19f);
   edge=mix(edge,68.f,smooth(1.61f,2.12f,a));
  }
  edge+=1.8f*sinf(9*t+.8f)+.95f*sinf(11*t+1.5f)+.6f*sinf(27*t);
  return edge;
 }
 F shortSwirl(F q,F x,F z)const{
  return cloud(q*.49f,x*.046f,z*.04f)+.4f*cloud(.84f*q,x*.07f,45+z*.07f);
 }
 Node hair(F a,F b)const{
  F t=(a-.5f)*2*pi;
  F end=acosf(clamp(-(hairline(t)+19)/105.f,-1.f,1.f));
  F u=max(.0001f,b*end);
  F ct=cosf(t),st=sinf(t),su=sinf(u),cu=cosf(u);
  V dir{st*su,-cu,ct*su};
  F x=88*dir.x,y=-19+105*dir.y,z=-7+106*dir.z;
  F front=smooth(-30,65,z),back=smooth(1,-73,z);
  F crest=bell(x-9,51)*smooth(-12,57,z)*smooth(-12,-70,y);
  F partX=-25+.086f*(z-35)+2.8f*sinf(.054f*z+.35f)+.87f*sinf(.135f*z);
  F d=x-partX;
  F part=bell(d,older?8:4.4f)*smooth(-26,29,z)*smooth(-8,-57,y);
  F lock=smooth(-9,15,d);
  F side=abs(dir.x);
  F u0=(x+.12f*y+2.7f*sinf(.093f*y)+.5f*sinf(.15f*z));
  F m=cloud(x*.038f+55,y*.042f,z*.05f);
  F roll=cloud(x*.062f,y*.048f+44,z*.047f);
  F o=cloud(x*.08f,y*.065f,z*.083f+3);
  F nape=u0+6.2f*m+3*roll+2.7f*sinf(.079f*y+.061f*x);
  F swept=y-.12f*z+12*sinf(.025f*x+.13f)+5*roll+1.5f*o+.13f*x;
  F brow=cloud(swept*.109f,x*.025f,z*.032f);
  F brow2=cloud(swept*.23f+12,x*.041f,z*.037f+5);
  F brow3=cloud(swept*.6f,x*.056f+47,z*.049f);
  F rear=cloud(nape*.12f,y*.049f+2,z*.037f+4);
  F rear2=cloud(nape*.29f+40,y*.058f,z*.065f+11);
  F rear3=cloud(nape*.71f,y*.13f,z*.1f);
  F dome=cloud((z+4*roll+.12f*x)*.15f,x*.031f,y*.04f);
  F comb=smooth(9,-54,z)*(1-.32f*smooth(.75f,.96f,side));
  F cap=smooth(-62,-112,y);
  F fg=mix(brow,dome,cap)+.44f*brow2+.23f*brow3;
  F bg=rear+.61f*rear2+.24f*rear3;
  F wave=mix(fg,bg,comb);
  F fil=mix(brow3,rear3,comb);
  F knot=m+.7f*roll+.39f*o;
  // The heavy fringe sweeps from the part above his left eyebrow.
  // Each broad lock turns over on itself. A narrow occluded groove is
  // followed by a wider, satin-lit ridge, all in the volume of the cut.
  F sweep=smooth(-29,-10,x)*smooth(80,53,x)*smooth(25,65,z);
  F path=y+5.3f*sinf(.054f*x+.35f)+.15f*(z-79)-.113f*x
        +1.63f*roll+.89f*m;
  F swale=0, rollLight=0;
  auto lockTurn=[&](F line,F outset,F size,F edge,F extra){
   F q=path-line+extra;
   F root=bell(q,size),lip=bell(q+size*1.63f,size*1.5f);
   F shade=bell(q+.28f*size,size*.77f);
   swale+=outset*edge*(lip-.72f*root);
   rollLight+=edge*(.108f*lip-.194f*shade)*(.93f+.29f*roll);
  };
  lockTurn(-43,3.9f,3.5f,sweep*bell(x-17,42),.071f*x);
  lockTurn(-56,3.2f,3.9f,sweep*bell(x-15,37),1.05f*sinf(x*.11f));
  lockTurn(-70,2.6f,4.5f,sweep*bell(x-13,44),2.6f*sinf(x*.064f+1));
  lockTurn(-86,1.6f,4.9f,sweep*bell(x-11,40),.11f*x);
  // The short side is combed up and back over the ear. Its crests are
  // tighter and a little more salt-and-pepper than the large front wave.
  F temple=smooth(42,79,abs(x))*smooth(-85,-54,y)*smooth(10,-18,y);
  F shortComb=y+.29f*z+5*sinf(.049f*z+.9f)+.085f*(x+50)+2*roll;
  F fringe=temple*(.63f+.34f*bell(x+60,23));
  F strandLine=cloud(.147f*shortComb+32,x*.028f,z*.019f)
             +.54f*cloud(.29f*shortComb+43,x*.035f,z*.03f);
  swale+=1.9f*fringe*strandLine;
  rollLight+=.21f*fringe*strandLine;
  F shell=older?.64f:1.f;
  F lift=(older?.76f:1.f)*(1.95f*wave+.27f*fil+1.82f*knot)+shell*swale;
  lift+=(older?2:5.5f)*crest-(older?3.5f:5.6f)*part-3*smooth(.7f,.99f,side)*smooth(-60,0,y);
  F edge=smooth(.865f,1.f,b);
  F curl=smooth(.72f,.98f,b)*front;
  // The tucked underside intersects the scalp, leaving a rolled edge.
  lift-=edge*(5+11*smooth(.9f,1,b));
  V pos={x,y,z};
  pos+=dir*lift;
  pos.x+=1.8f*front*lock;
  if(older){
   F top=smooth(-56,-124,pos.y);
   pos.y+=top*(15.0f-3*bell(x+29,24));
   pos.y-=4*bell(x+32,41)*front*smooth(-32,-81,y);
   pos.x*=1+.018f*bell(y+49,31);
   pos.x-=5.f*top;
   pos.z+=7*front*bell(x+14,38)*bell(y+71,22);
  }
  pos.y+=.81f*curl-4.2f*smooth(.947f,1,b)*front;
  pos.z+=(older?8:14)*crest+(older?6:11)*curl;
  pos.y-=3.5f*crest*lock;
  if(!older){
   pos.z+=7.4f*back*bell(y+22,65);
   pos.y+=5.5f*smooth(-50,-117,y);
   pos.z+=5.f*crest;
   pos.y+=1.8f*bell(x-14,38)*front;
   pos.x*=.978f;
   // A soft asymmetric roll under the fringe. The long lock has a
   // trailing tip while the short side is brushed tightly upwards.
   F fringeEnd=smooth(.57f,.94f,b)*front;
   pos.y+=1.5f*fringeEnd*bell(x-12,27)-2.5f*fringeEnd*bell(x+40,24);
   pos.z+=3.6f*bell(x-16,31)*fringeEnd-5.8f*bell(x+38,24)*fringeEnd;
   pos.y-=2.55f*bell(x-6,51)*smooth(-82,-112,y);
   pos.z-=4.7f*back*bell(y-15,35);
   pos.z-=6.2f*front*bell(y+33,21)*smooth(12,-20,x);
   pos.z-=1.7f*front*bell(y+37,18);
   pos.y+=1.5f*fringeEnd*o;
   pos.y-=2.3f*front*bell(x-8,16)*bell(y+35,21);
  }
  pos.z-=5.5f*back*smooth(-10,47,y);
  pos.z-=7.f*back*bell(y-37,25);
  pos.z+=(older?5:4)*front*bell(y+54,20);
  if(older)pos.y+=4*front*bell(x+12,39)*bell(y+58,22);
  // Taper the temple and nape at the sideburns, not at the crown.
  pos.x*=1-.043f*abs(dir.x)*smooth(-40,10,y);
  F dark=part*(older?.12f:.235f)*(.81f+.22f*roll)+.058f*edge;
  if(older){
   dark+=.109f*smooth(-92,-42,y)*front;
   dark+=.065f*side*smooth(-90,0,y);
  }
  if(older)dark+=.26f*bell(t-.46f,.40f)*smooth(.67f,.95f,b);
  else dark+=.09f*bell(t+.26f,.22f)*smooth(.75f,.93f,b);
  F strand=(.079f+.108f*back)*wave+.053f*fil+.046f*knot;
  strand+=shell*rollLight;
  if(!older){
   strand-=.088f*smooth(-8,-50,x)*smooth(-23,59,z)*smooth(14,-40,y);
   strand+=.026f*smooth(-15,22,x)*smooth(-8,70,z)*bell(y+46,29);
   strand-=.037f*bell(x+25,19)*smooth(-30,47,z)*smooth(-48,-85,y);
  }
  if(!older){
   F root=bell(t-1.02f,.56f)*bell(y+25,49)+bell(t+1.02f,.56f)*bell(y+25,49);
   strand+=.07f*root-.053f*comb*bell(y+51,32);
   strand+=.1f*comb*roll+.078f*comb*o;
  }
  // A tight valley under the parted locks darkens the roots. The deeper
  // silver streaks follow the comb as it curls across the forehead.
  strand+=front*(.043f*brow+.026f*brow2)*smooth(-8,-34,y);
  if(!older){
   strand-=.034f*front*bell(d,7.f)*smooth(-35,-54,y);
   strand+=.024f*front*bell(y+39,22);
  }
  // Clusters at the crown break up the star-shaped radial highlights.
  F crown=smooth(-77,-112,y);
  strand+=crown*(.042f*cloud(z*.19f+y*.08f,x*.038f,y*.052f)
                  -.034f*roll+.054f*dome);
  strand+=.058f*temple*shortSwirl(shortComb,x,z);
  F value=1+strand-dark-.052f*back+.004f*crest;
  if(!older){
   value+=.055f*smooth(-2,-46,x)*front*smooth(.80f,1,b);
   value-=.042f*bell(x+46,23)*bell(y+58,34);
   value+=.05f*edge*front;
  }
  return {pos,{},V{value,value,value+.013f*back},.04f,1,0};
 }
};
// Short tapered guard hairs interrupt the outline. The curved ribbons hug the
// same scalp in object space so subpixel highlights travel through every turn.
void fibres(Mesh&m,const Groom&g){
 uint32_t seed=749931u;
 auto rand01=[&](){seed=1664525u*seed+1013904223u;return (seed>>8)*(1.f/16777216.f);};
 constexpr int segments=12;
 m.v.reserve(m.v.size()+1040*2*(segments+1));
 for(int h=0;h<1020;h++){
  int type=h%10; F side=rand01()>.5f?1.f:-1.f;
  F t0,t1,b0,b1,arc;
  if(type<3){
   // The centre part turns out over the brow.
   F root=(g.older?-.46f:-.35f)+.06f*(rand01()-.5f);
   t0=root+(side>0?.15f:-.14f)*rand01();
   t1=root+side*(.68f+1.07f*rand01());
   b0=.45f+.55f*rand01();
   b1=clamp(b0-.02f+.27f*rand01(),.52f,1.02f);
   arc=.07f*(rand01()-.5f);
  }else if(type<6){
   // Longer temple locks, lifted over the pinna and tucked into the nape.
   t0=side*(.17f+1.3f*rand01());t1=t0+side*(.53f+.73f*rand01());
   b0=.50f+.50f*rand01(); b1=clamp(b0+.22f*(rand01()-.43f),.54f,1.015f);
   arc=.065f*(rand01()-.15f);
  }else{
   // Broken lengths at the occiput, predominantly vertical.
   t0=side*(1.5f+rand01()*1.63f); t1=t0-.2f+.40f*rand01();
   b0=.09f+.66f*rand01(); b1=min(1.018f,b0+.29f+.43f*rand01());
   arc=.05f*(rand01()-.45f);
  }
  F wav=rand01()*pi*2, lift=.35f+2.2f*rand01(), radius=.21f+.48f*rand01();
  F tone=.69f+.70f*rand01();
  array<Node,segments+1> strand;
  for(int i=0;i<=segments;i++){
   F w=F(i)/segments, bell=sinf(w*pi);
   F t=mix(t0,t1,w)+.027f*bell*sinf(5*w+wav);
   F b=mix(b0,b1,w)+bell*(arc+.007f*sinf(10*w+wav));
   if(type<6){
    // Use absolute latitude at temples so hairs bridge the stepped hairline.
    F q=mix(acosf(clamp(-(g.hairline(t0)+19)/105.f,-1.f,1.f))*b0,
            acosf(clamp(-(g.hairline(t1)+19)/105.f,-1.f,1.f))*b1,w);
    F limit=acosf(clamp(-(g.hairline(t)+19)/105.f,-1.f,1.f));
    b=mix(b,q/limit+.034f*bell,.71f);
   }
   b=clamp(b,.001f,1.f);
   if(t>pi)t-=2*pi;if(t<-pi)t+=2*pi;
   Node v=g.hair(.5f+t/(2*pi),b);
   V N=V{v.p.x*1.17f,v.p.y+19,v.p.z+7}.unit();
   v.n=N; v.p+=N*(lift*bell+.95f*sq(w)-.28f);
   F raw=mix(tone,1.f,.13f);v.albedo=v.albedo*(.56f+.44f*raw);
   v.spec=.025f;
   strand[i]=v;
  }
  for(int i=0;i<=segments;i++){
   F w=F(i)/segments;
   Node v=strand[i];
   V tangent=(strand[min(segments,i+1)].p-strand[max(0,i-1)].p).unit();
   V width=v.n.cross(tangent).unit()*(radius*(.80f+.27f*sinf(pi*w))*smooth(1,.65f,w));
   int ix=int(m.v.size());
   Node l=v,r=v;l.p=l.p-width;r.p=r.p+width;
   m.v.push_back(l);m.v.push_back(r);
   if(i>0){m.tri.push_back({ix-2,ix-1,ix,Hair});m.tri.push_back({ix-1,ix+1,ix,Hair});}
  }
 }
}
// A swept lock has its own closed section and undercut. Its visible crest
// breaks the silhouette, with the curved base shadowing the upper temple.
void forelock(Mesh&m,bool old){
 if(old){
  m.grid(100,44,Hair,[&](F u,F v){
   F t=2*pi*v;
   F q=smooth(.53f,1,u),r=smooth(.0f,.12f,u)*smooth(1.f,.84f,u);
   F x=-55.f+119.f*u;
   F y=-73.f+32.f*q-4.6f*sinf(u*3.72f)+8.5f*bell(u-.64f,.25f);
   F z=77+13.f*bell(u-.31f,.39f)-26.f*q;
   F angle=t+.20f*sinf(4*u+2*t);
   F ridge=cloud(u*11.f,3+cosf(t)*5.f,7+sinf(t)*5.f);
   F wr=1+.126f*ridge+.053f*sinf(t*12+6*u)+.04f*sinf(t*19+u*14);
   F dy=16.4f*r*wr*cosf(angle);
   F dz=21.1f*r*wr*sinf(angle);
   V p={x-4*r*cosf(angle),y+dy,z+dz};
   F wave=.046f*sinf(t*23+2*u)+.071f*ridge+.071f*cloud(u*3,dy*.65f,dz*.55f)+.084f*cloud(u*2,dy*.18f,dz*.18f);
   F light=1.02f+.075f*bell(u-.15f,.17f)-.19f*smooth(1,12,dy)-.10f*q;
   return Node{p,{},gray(light+wave),.04f,1};
  },true);
 }
 for(F side:{-1.f,1.f}){
  // Focused temporal wisps descend in front of each ear.
  m.grid(19,28,Hair,[&](F u,F v){
   F t=(u-.5f)*2*pi;
   F r=(.74f+.26f*sinf(v*pi))*smooth(1.f,.74f,v)*smooth(0,.27f,v);
   F x=side*((old?69.f:71.f)-4*v+3.5f*sinf(pi*v)+r*(6.7f*cosf(t)+1.5f*sinf(5*t+v*4)));
   F y=-33.f+(old?61.f:50.f)*v+1.3f*sinf(3*t);
   F z=48-27*v+r*10*sinf(t);
   F value=1.046f-.05f*v+.084f*sinf(9*t+v*3)+.051f*cosf(7*t+v);
   return Node{{x,y,z},{},gray(value),.026f,1};
  },side>0);
 }
}
// The hair is combed tightly for the run. Flatten the front wave in the
// airflow, preserving the part over the crown in the two overhead views.
Mesh sweptHair(){
 Mesh m; Groom g{false};
 m.grid(264,130,Hair,[&](F a,F b){return g.hair(a,b);});
 forelock(m,false);
 for(auto&v:m.v){
  V globe=V{v.p.x*1.15f,v.p.y+19,v.p.z+7}.unit();
  v.n=(globe*.67f+v.n*.33f).unit();
 }
 fibres(m,g);
 for(auto&v:m.v){
   v.albedo=v.albedo*V{174,172,168};
   v.spec*=170;
 }
 return m;
}

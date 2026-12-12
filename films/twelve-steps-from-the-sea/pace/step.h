#pragma once
#include "../street/cinema.h"
template<int N>
float cubic(float x,const float(&curve)[N][2]){
 int i=0;
 if(x<=curve[0][0])return curve[0][1];
 if(x>=curve[N-1][0])return curve[N-1][1];
 while(x>curve[i+1][0])i++;
 int k=max(0,i-1),l=min(N-1,i+2);float dx=curve[i+1][0]-curve[i][0];
 float t=(x-curve[i][0])/dx;
 float m0=dx*(curve[i+1][1]-curve[k][1])/(curve[i+1][0]-curve[k][0]);
 float m1=dx*(curve[l][1]-curve[i][1])/(curve[l][0]-curve[i][0]);
 return mix(curve[i][1],curve[i+1][1],ease(t))+t*(1-t)*(m0*(1-t)-m1*t);
}
float radius(float x){
 const float w[][2]={{-120,.18},{-118,11.82},{-114,18.93},{-107,24.94},{-93,29.64},{-74,30.9},{-54,30.2},{-28,31.4},{-6,34.4},{22,40.6},{47,43.19},{71,40.61},{94,34.04},{107,26.07},{116,16.9},{120,9.23},{121,.21}};
 return cubic(x,w);
}
float sole(float x){return 10.61f+14.35f*sm(27,-76,x)+5.32f*sm(70,123,x)+1.67f*sm(-105,-121,x);}
float instep(float x){
 const float h[][2]={{-120,33},{-118,56},{-112,76.5},{-99,82.3},{-82,80},{-59,77.8},{-36,79},{-17,78.2},{-3,73.3},{15,63.6},{26,55},{38,50.8},{58,45.6},{76,43},{90,40.24},{106,36.3},{116,30.7},{121,22.1}};
 return cubic(x,h);
}
float symmetry(float x){return -3.7f*sm(-21.f,116.f,x)+1.96f*gauss((x+27.f)*.047f);}
#include "gait.h"
enum Surface { CALFSKIN, VAMP, RUBBER, SOLE, EDGE, YARN, PIPING, WOOL, HOSE, BUCKLE, STITCH, HOLE, RIM, PANEL };
struct Form{V p,n,uv;};
struct Face{Form a,b,c;Surface mat;};
struct Set{
 vector<Face> geom;
 float sideTag=0;
 template<typename F> void skin(int nx,int ny,F fn,Surface mat,float flip=1.f){
  vector<Form> mesh((nx+1)*(ny+1));
  for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++){
   float u=i/float(nx),v=j/float(ny);
   mesh[j*(nx+1)+i]={fn(u,v),{},V(u,v,sideTag)};
  }
  for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++){
   Form &q=mesh[j*(nx+1)+i];
   V dx=mesh[j*(nx+1)+min(i+1,nx)].p-mesh[j*(nx+1)+max(i-1,0)].p;
   V dy=mesh[min(j+1,ny)*(nx+1)+i].p-mesh[max(j-1,0)*(nx+1)+i].p;
   q.n=unit(cross(dx,dy))*flip;
  }
  for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){
   int l=i+j*(nx+1);
   auto &a=mesh[l],&b=mesh[l+1],&c=mesh[l+nx+2],&d=mesh[l+nx+1];
   geom.push_back({a,b,c,mat});geom.push_back({c,d,a,mat});
  }
 }
 template<class Fn> void cord(Fn line,float rad,Surface mat,int n=45,int sides=7,V hint={0,0,1}){
  skin(n,sides,[&](float u,float v){
   V a=line(u),d=unit(line(min(1.f,u+.0004f))-line(max(0.f,u-.0004f)));
   V y0=unit(cross(d,hint)),z0=cross(y0,d);
   return a+(y0*cosf(tau*v)+z0*sinf(tau*v))*rad;
  },mat,-1);
 }
 void last(const Foot&f,const Balance&pose,float frame){
  sideTag=f.side;
  auto loc=[&](float a,float b,float h){return f.p(a,b+f.side*symmetry(a),h);};
  auto xof=[](float u){return .5f-120.5f*cosf(u*pi);};
  auto skinTop=[&](float x,float a,float pad=0.f){
   float w=radius(x),side=cosf(a),s=sinf(a);s=max(.00003f,s);
   float b=side*w*(1-.089f*sq(s))*(1+.029f*sinf(a*2.3f)*sm(88,-22,x));
   float z=mix(sole(x)-.61f,instep(x),powf(s,.689f));
   float pinch=sm(-2.f,15.f,x)*sm(68.f,33.f,x)*(.35f+.75f*s);
   float crease=.75f*sinf(x*.43f-.052f*b+.077f*z+.63f*sinf(x*.23f))+1.02f*sinf(x*.19f+b*.138f-.12f*z);
   float worn=fb(.31f*x+.153f*b,.279f*z+f.side,495)*.54f+fb(.069f*x+.044f*b,.121f*z,4)*.96f;
   float line=x+.22f*b+1.65f*sinf(b*.153f+f.side);
   float crack=gauss((line-31.f)*.31f)+.68f*gauss((line-40.6f)*.43f)+.49f*gauss((line-23.2f)*.42f);
   float compression=sm(16.f,39.f,x)*sm(80.f,55.f,x)*sm(17.f,8.f,z);
   float disp=worn+pinch*crease*(.96f+f.bend*4.5f)
             -(.88f+3.5f*f.bend)*crack*s*sm(7.f,24.f,z)
             +compression*(f.pressure*.46f+f.settle*.52f);
   float sideSag=sm(-141,-112,x)*sm(34,-14,x)*2.63f;
   float tension=.76f*gauss((x-64.f)*.083f);
   return loc(x,b+side*(pad+disp-s*sideSag+tension),z+s*(disp+pad)+.33f*sideSag+sm(36.f,70.f,x)*sm(119.f,96.f,x)*s*1.89f);
  };
  skin(136,55,[&](float u,float v){return skinTop(xof(u),v*pi);},CALFSKIN,-1);
  // A moccasin apron stitched just inside a subtly raised leather cord.
  auto edge=[&](float u,float t,float pad){
   float x=-2.f+112.7f*sinf(u*pi);
   float a=.94f+.615f*(1.f-cosf(u*pi))+.38f*(u-.5f);
   a+=.037f*sinf(2*pi*u);
   return skinTop(x,a+t,pad);
  };
  cord([&](float u){return edge(u,0,.77f);},.00158f,PIPING,105,8);
  for(int j=0;j<42;j++)cord([&](float u){return edge((j+.10f+u*.59f)/42.f,.037f*cosf(pi*j/42.f),1.82f);},.00033f,STITCH,3,4);
  // Stacked soles and heel. A hand-burnished bevel catches wet ground light.
  auto soleBand=[&](float u,float v,int which){
   float x=xof(u),w=radius(x),side=v;
   float profile=0,base=0;
   if(which==0){profile=1.124f-.018f*cosf(v*tau);base=mix(.56f+max(0.f,sole(x)-10.7f),sole(x)-2.2f,v);}
   if(which==1){profile=1.088f+.018f*sinf(pi*v);base=sole(x)-2.63f+v*3.22f;}
   if(which==2){profile=1.04f+.061f*cosf(.5f*pi*v);base=sole(x)+.5f+2.07f*sinf(.5f*pi*v);}
   float scuff=fb(x*.154f,.09f*base+f.side,882);
   float nick=sm(.18f,.38f,scuff-.22f*d2(x*.663f,f.side));
   if(which==0)base=max(.53f,base+(.88f*nick+.17f*scuff)*sq(1-v));
   return V(x,profile*w+.56f*scuff-.43f*nick,base);
  };
  for(float m:{1.f,-1.f}){
   for(int o=0;o<3;o++)skin(112,6,[&](float u,float v){V r=soleBand(u,v,o);return loc(r.x,r.y*m,r.z);},o==0?RUBBER:o==1?EDGE:RIM,-m);
   auto bead=[&](float u){V r=soleBand(u,.89f,2);return loc(r.x,r.y*m,r.z);};
   cord(bead,.00084f,EDGE,92,5);
   for(int j=0;j<62;j++)cord([&](float u){return bead((j+.18f+.53f*u)/62.f)+f.Z*.00083f;},.00034f,YARN,2,4);
  }
  skin(93,4,[&](float u,float v){float x=xof(u);return loc(x,radius(x)*1.112f*(2*v-1),max(0.f,sole(x)-10.7f)+.6f);},SOLE,-1);
  auto hp=[&](float u,float v){
   float a=tau*u,front=sm(.44f,.961f,cosf(a));
   float x=-82.51f+cosf(a)*(34.82f+v*1.2f)+3.6f*front;
   float w=radius(x)*(.911f+.048f*v);
   float y=w*clamp(sinf(a)*1.72f,-1.f,1.f);
   return loc(x,y,mix(.02f,max(3.f,sole(x)-10.4f),v));
  };
  skin(86,8,hp,RUBBER,1);
  skin(86,3,[&](float u,float v){return mix(hp(u,0),loc(-83,0,.04f),v);},SOLE,-1);
  cord([&](float u){return hp(u,.218f);},.00068f,EDGE,87,5);
  // The shoe's saddle and aged metal bit describe the curved vamp in silhouette.
  auto strap=[&](float u,float v){
   float a=.094f+v*(pi-.188f),x=mix(-5.3f,17.5f,u)+4.23f*sinf(a);
   return skinTop(x,a,1.33f+1.1f*sinf(pi*u));
  };
  skin(18,57,strap,VAMP,-1);
  for(float u:{.041f,.954f})cord([&](float v){return strap(u,v);},.00077f,EDGE,57,6,{1,0,0});
  for(int j:{-1,1}){
   auto arch=[&](float t){
    float a=1.571f+j*(.588f+.294f*cosf(t*tau));
    return skinTop(10.4f+6.1f*sinf(tau*t),a,3.93f);
   };
   cord(arch,.00187f,BUCKLE,48,7,{0,1,1});
  }
  cord([&](float t){return skinTop(10.2f,1.187f+.769f*t,5.23f);},.00213f,BUCKLE,23,9,{1,0,0});
  // Ankle in fine ribbed hose. The trouser leg hangs from the knee and kinks at the cuff.
  V ankle=f.ankle(),knee=pose.joint(f);
  Foot delayed(frame-1.82f,f.side<0),prior(frame-3.64f,f.side<0);
  V lag=delayed.ankle()-ankle;
  V pull=prior.ankle()-delayed.ankle()*2.f+ankle;
  // The hem hangs off the calf and settles later than the ankle. Bend
  // compresses the rear folds while the front is drawn over the shin.
  V drag=V(lag.x*.145f-pull.x*.128f,lag.y*.22f,lag.z*.37f-pull.z*.192f);
  drag.x=.022f*tanhf(drag.x/.022f);
  float flex=sm(.985f,.866f,dot(unit(knee-pose.hip[f.side<0]),unit(ankle-knee)));
  float bearing=sm(-.084f,.154f,(knee-ankle).x);
  float foldForce=.52f*bearing+.39f*flex+.34f*f.settle;
  float travel=.5f*dot(ankle-prior.ankle(),f.flat);
  V axis=unit(knee-ankle),across=unit(cross(V(0,1,0),axis)),b=cross(axis,across);
  auto legring=[&](float v,float a,float w,float d){
   return ankle+axis*v+across*(w*cosf(a))+b*(d*sinf(a));
  };
  // The narrow Achilles tendon, ankle bones and front of the tibia
  // interrupt the ribbing of the stocking, also in silhouette.
  skin(72,40,[&](float u,float v){
   float a=u*tau,h=mix(-.026f,.208f,v),ca=cosf(a),sa=sinf(a);
   float mal=gauss((h-.008f-.006f*f.side*sa)*54.f);
   float cuff=gauss((h-.015f)*61.f);
   float rib=.00071f*cosf(a*5.f+h*34.f)+.00042f*sinf(7*a-19*h);
   float crease=h+.0041f*ca-.0024f*sa+.002f*sinf(3*a);
   rib+=.00083f*gauss((crease-.014f)*260.f)-.00074f*gauss((crease-.0191f)*231.f);
   rib+=.00047f*gauss((crease-.0228f)*233.f)*sm(-.66f,.8f,ca);
   float tendon=gauss((h-.046f)*16.f),calf=sm(.062f,.222f,h);
   float front=.0346f-.0038f*tendon+.005f*calf+rib+.0015f*ca*ca;
   float back=.0321f-.0098f*tendon+.0163f*calf+.0042f*sq(ca)+.76f*rib;
   float wide=.0278f+.0057f*mal+.0094f*calf+rib-.0042f*tendon+.0015f*cuff;
   return legring(h,a,ca>0?front:back,wide)-across*(.0041f*calf);
  },HOSE);
  // A shaped, stitched quarter folds over the edge of the stocking.
  auto quarter=[&](float u,float v){
   float a=tau*u,ca=cosf(a),sa=sinf(a);
   float x=-60.6f+50.9f*ca;
   float high=77.3f-3.06f*sa*sa+2.79f*cosf(2*a)+3.39f*ca+.61f*sinf(4*a+.37f*f.side);
   float y=sa*(29.9f+2.88f*ca);

   float h=mix(33.4f+4.7f*ca,high,v);
   V base=loc(-62.8f+56.5f*ca,sa*(32.6f+3.3f*ca),h);
   V top=loc(x,y,h);float slope=sm(.0f,1.f,v);
   float give=.00149f+.00053f*sinf(7*a+3*v+f.side)+.00067f*fb(19*u,4*v+f.side,44);
   float worn=.00062f*gauss((v-.53f+.117f*sinf(4*a))*9.8f);
   return mix(base,top,slope)+f.Y*(sa*(give*sinf(pi*v)-worn));
  };
  skin(91,21,quarter,PANEL);
  cord([&](float u){return quarter(u,1);},.00208f,PIPING,99,9);
  for(int j=0;j<78;j++)cord([&](float u){float a=(j+u*.52f)/78.f;return quarter(a,.88f)+f.Y*(.00064f*sinf(a*tau));},.00034f,YARN,3,4);
  for(float side:{-1.f,1.f}) {
   cord([&](float v){return quarter(side*(.15f+.046f*v),.04f+v*.92f)+f.Y*(side*.00041f);},.00075f,EDGE,24,5,{1,0,0});
  }
  // The crease and side seam stay fixed in the cloth. The lower folds
  // buckle over the ankle, then the mass of the hem lags and settles.
  auto garment=[&](float u,float v,float tuck){
   float a=tau*u,ca=cosf(a),sa=sinf(a),near=gauss(v*3.8f);
   float hem=.0371f+.0022f*f.side+.0034f*sinf(3*a+f.side*.62f)
            +.0029f*sa-.0049f*ca+.0044f*flex+.0025f*f.ankleLean-.0038f*f.settle
            +.043f*travel*(.44f+.48f*ca)-.002f*f.pressure;
   float h=mix(hem,.428f,v)+.0031f*sinf(5*a-2.2f*v)*near;
   float angle=a+.24f*v+.082f*sinf(2.4f*v+.68f*f.side)+near*(.66f*travel-.045f*bearing)*f.side;
   float hinge=h-.019f*ca-.017f*sa+.0081f*sinf(3*a+.46f*f.side)+.012f*(bearing-.4f)*ca+.037f*travel;
   float fold=.009f*gauss((hinge-.107f)*50.f)-.007f*gauss((hinge-.133f)*56.f)
             +.0048f*gauss((hinge-.161f-.009f*ca)*39.f);
   float diagonal=h+.024f*ca+.007f*sinf(4*a+.74f*f.side)-.005f*f.ankleLean+.008f*f.settle;
   fold*= (.56f+.48f*foldForce+.39f*f.settle)*(.76f-.29f*ca+.16f*sa);
   fold+=(.0037f*gauss((diagonal-.078f)*101.f)-.0026f*gauss((diagonal-.088f)*87.f))
              *(.44f+.32f*sa*f.side+.25f*f.ankleLean+.44f*f.settle);
   float w=.0508f+.0151f*sm(0.f,.65f,v)+.0035f*gauss((v-.076f)*9.f);
   float press=gauss(sa*6.4f)*(.003f+.002f*sm(.125f,.35f,h));
   float drape=.0043f*cosf(4*angle+.77f*f.side)+.0033f*sinf(7*angle-h*13.f)
              +.0015f*cosf(11*angle+8*h+f.side);
   float m=w+fold+drape+press-tuck-.0019f*bearing*ca+.0025f*flex*near;
   V pos=legring(h,a,m*1.075f,m*.928f);
   pos+=near*(drag+V(.0027f*ca-.002f*foldForce,.0017f*f.side,.0017f*sa*f.ankleLean));
   pos-=across*(.0065f*gauss((v-.37f)*4.f)+.0034f*near*foldForce);
   // Gravity pulls the hem off square with a tilting shin.
   pos.z+=near*(.82f*axis.x*ca+.62f*axis.y*sa)*m;
   return pos;
  };
  skin(91,51,[&](float u,float v){return garment(u,v,0);},WOOL);
  skin(91,3,[&](float u,float v){return garment(u,0,v*.0029f)+V(0,0,-.00061f*sinf(v*pi));},WOOL);
  skin(91,2,[&](float u,float v){return mix(garment(u,0,.0021f),ankle+axis*.116f,v);},HOLE);
  cord([&](float u){return garment(u,.030f,-.00049f);},.00053f,HOLE,96,5);
  cord([&](float u){return garment(u,.027f,-.00067f);},.00046f,WOOL,96,5);
  for(int i=0;i<79;i++)cord([&](float u){return garment((i+.19f+.5f*u)/79.f,.032f,-.00042f);},.00023f,WOOL,2,4);
  float line=f.side>0?.245f:.754f;
  cord([&](float v){return garment(line,v,-.00071f);},.00114f,WOOL,53,6,{0,1,0});
 }
 float sec=0;
};

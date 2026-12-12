#pragma once
#include "street.h"
struct Stall:District{
 // Marker-pen lines in the fruit seller's own hand. Glyphs use a 100 unit em.
 struct Stroke{float x,y;};
 int blackink,scarlet,paper;
 V signP,signR,signU,signN;float signW,signH;
 V card(float u,float v,float depth=0)const{
   float corner=ss(.76f,1.f,u)*ss(.62f,1.f,v),dogear=ss(.149f,.004f,u+.53f*v);
   float crease=fabsf(u+.084f*v-.526f);
   float curl=.0049f*sinf(3.8f*u+v*1.14f)+.014f*sq(max(0.f,(u-.75f)*4))*(v-.35f)+.0011f*sinf(26*u+v);
   curl+=.0103f*corner-.015f*dogear-.0032f*ss(.093f,.0f,crease);
   return signP+signR*((u-.5f)*signW-.0046f*corner+.0038f*dogear)+signU*((.5f-v)*signH+.0038f*corner-.0046f*dogear)+signN*(curl+depth);
 }
 int paintID=0;
 void write(float x0,float y0,float w,float h,float slant,float tilt,float width,initializer_list<Stroke> line){
  int strokeID=paintID++;int ink=blackink;Random r(strokeID+912);
  auto signpoint=[&](Stroke xy){float x=xy.x*.01f,y=xy.y*.01f;
   return Stroke{x0+w*(x+(1-y)*slant),y0+h*(y+tilt*(x-.5f))};};
  vector<V> control,pts;
  for(auto q:line){auto z=signpoint(q);control.push_back({z.x*signW,z.y*signH,0});}
  bool curvy=line.size()>8;
  int count=int(control.size());
  for(int j=0;j<count-1;j++){
    V a=control[max(0,j-1)],b=control[j],c=control[j+1],d=control[min(count-1,j+2)];
    int n=max(2,int(ceilf(length(b-c)/.00131f)));
    for(int i=0;i<n;i++){
      float q=float(i)/n;
      V z=lerp(b,c,q);
      if(curvy)z=(b*2.f+(c-a)*q+(a*2.f-b*5.f+c*4.f-d)*sq(q)+(b*3.f-c*3.f-a+d)*(sq(q)*q))*.5f;
      pts.push_back(z);
    }
  }
  pts.push_back(control.back());
  float phase=r(0,6.28f),broad=r(.91f,1.17f);
  int k=int(pts.size());
  for(int j=0;j<k;j++){
   V tangent=unit(pts[min(k-1,j+1)]-pts[max(0,j-1)]);
   V normal(-tangent.y,tangent.x,0);float t=j/float(k-1);
   float pressure=broad*(.86f+.141f*sinf(t*5.32f+phase)+.082f*cosf(phase+t*12.35f));
   pressure*=curvy?1.f:.8f+.2f*ss(.0f,.16f,t)*ss(1.f,.85f,t);
   float nib=1.f-.186f*fabsf(dot(normal,V(.52f,.853f,0)));
   float w2=width*pressure*nib;
   V p=pts[j]+normal*(.072f*width*sinf(16.f*t+phase));
   V a=p+normal*w2*r(.966f,1.051f),b=p-normal*w2*r(.963f,1.032f);
   V l=card(a.x/signW,a.y/signH,.00035f),q=card(b.x/signW,b.y/signH,.00035f);
   int id=vert(l,signN);vert(q,signN);if(j)quad(id-2,id-1,id+1,id,ink);
  }
  for(int j:{0,k-1}){
   V p=pts[j];float radius=.65f*width*broad;
   oval(card(p.x/signW,p.y/signH,.0003f),signR*radius,signU*radius*.88f,signN*.000083f,ink,9,5);
  }
 }
 void brush(int id,float x,float y,float ww,float hh,float skew,float tilt,float thick){
  auto s=[&](initializer_list<Stroke> path,float wide=1.f){write(x,y,ww,hh,skew,tilt,thick*wide,path);};
  if(id==0){ // 砂
   s({{3,19},{20,18},{43,14}});s({{25,17},{19,38},{4,63}});s({{15,50},{17,89}});
   s({{15,51},{36,47},{34,78},{16,81}});s({{61,29},{51,45},{41,54}});
   s({{68,6},{66,36},{66,61},{60,65},{55,60}});s({{82,23},{92,36},{96,46}});
   s({{91,50},{81,68},{66,81},{41,94}},1.1f);
  }else if(id==1){ // 糖
   s({{4,21},{12,32}});s({{30,17},{24,34}});s({{4,43},{32,39}});s({{18,9},{18,59},{17,94}});
   s({{17,44},{10,62},{3,73}});s({{19,48},{30,61}});
   s({{60,5},{67,14}});s({{37,23},{91,17}});s({{37,23},{37,52},{34,74},{26,92}});
   s({{47,33},{84,29},{83,55},{46,57}});s({{40,46},{93,40}});s({{64,23},{62,63}});
   s({{44,69},{45,93}});s({{44,69},{85,65},{83,89},{46,91}});
  }else if(id==2){ // 桔
   s({{2,36},{39,30}});s({{21,8},{20,50},{18,96}});s({{20,35},{13,54},{2,71}});s({{22,40},{35,57}});
   s({{42,28},{70,24},{96,22}});s({{68,4},{65,46}});s({{44,49},{91,43}});
   s({{43,63},{46,93}});s({{43,63},{89,58},{87,89},{45,91}});
  }else if(id==3){ // $
   s({{85,22},{73,16},{49,15},{25,22},{18,33},{24,42},{50,49},{72,54},{81,62},{79,72},{60,81},{33,83},{11,75}});
   s({{56,1},{50,47},{43,95}},.62f);
  }else if(id==4){s({{7,27},{27,19},{54,8},{51,46},{47,96}},1.07f);}
  else if(id==5){
   s({{50,45},{29,33},{21,24},{25,14},{40,7},{60,6},{78,12},{82,22},{76,32},{62,41},{31,56},{16,68},{12,80},{19,89},{35,94},{55,93},{71,88},{81,78},{80,68},{71,57},{50,45}});
  }else if(id==6){ // 斤
   s({{76,6},{53,14},{23,21}});s({{23,21},{23,46},{19,68},{9,88}});s({{22,46},{61,42},{95,38}});s({{64,43},{63,95}});
  }else if(id==7){s({{8,98},{76,6}},.65f);}
 }
 void price(V p,float w,float h,float yaw,float roll){
  blackink=mat({INK,color(0x191314)});scarlet=mat({INK,color(0xab2715)});paper=mat({BOARD,color(0xebbc73),.12f});
  signP=p;signW=w;signH=h;V a(cosf(yaw),0,sinf(yaw)),b=unit(Y+V(.106f,0,-.125f));
  signN=unit(cross(b,a));b=cross(a,signN);
  signR=a*cosf(roll)+b*sinf(roll);signU=b*cosf(roll)-a*sinf(roll);
  surface(105,46,paper,[&](float u,float v){
    float edge=ss(.92f,1.f,v)*ss(.214f,.0f,u);
    float thickness=.00204f*noise(V(u*96.f,v*41.f,.11f));
    float left=ss(.03f,.0f,u),right=ss(.96f,1.f,u);
    float cut=.064f*ss(.072f,.0f,u)*ss(.90f,1.f,v)+.036f*ss(.023f,.0f,fabsf(u-.809f))*ss(.92f,1.f,v);
    float pinch=ss(.06f,.0f,fabsf(v-.488f))*ss(.96f,1.f,u);
    V p=card(u-.029f*pinch,v-cut);
    p+=signR*(thickness*(left+right))+signU*(thickness*(ss(.042f,0.f,v)+ss(.96f,1.f,v)));
    return p+signN*(edge*edge*.0023f);
  });
  V q=card(.474f,.58f,-.011f),r=card(.477f,2.16f,-.016f);
  pipe(r,q,.0052f,.0053f,wood,9,true);
  int tin=mat({METAL,color(0x966840)});
  block(card(.474f,.974f,.0009f),signR*.0174f,signU*.0068f,signN*.0019f,tin);
  for(float s:{-.01f,.01f}){
   V pt=card(.474f,.992f,.0031f)+signR*s;
   rod(pt,pt+signU*.016f,.00072f,nail);
   rod(pt+signU*.016f,pt+signU*.018f-signR*s,.00072f,nail);
  }
  brush(0,.079f,.041f,.24f,.342f,.044f,-.034f,.00251f);
  brush(1,.351f,.025f,.242f,.364f,.042f,.032f,.00225f);
  brush(2,.647f,.043f,.254f,.326f,.036f,-.04f,.00265f);
  int saved=blackink;blackink=scarlet;
  write(.036f,.374f,.9f,.048f,0,0,.00112f,{{3,72},{29,62},{53,35},{81,50},{100,9}});
  blackink=saved;
  brush(3,.040f,.472f,.158f,.333f,.087f,-.03f,.00330f);
  brush(4,.208f,.40f,.187f,.505f,.06f,.0f,.00466f);
  brush(5,.353f,.405f,.259f,.511f,.116f,-.022f,.00417f);
  brush(7,.612f,.544f,.107f,.345f,.0f,.00f,.00291f);
  brush(6,.724f,.544f,.198f,.33f,.05f,-.08f,.00254f);
  Random rain(215);for(int j=0;j<62;j++){
   float x=rain(.012f,.98f),y=rain(.024f,.982f),d=rain(.00033f,.00165f);
   oval(card(x,y,.00039f),signR*d,signU*(d*rain(1,1.5f)),signN*(d*.54f),drop,7,4);
  }
 }
};

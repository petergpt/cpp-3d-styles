#pragma once
#include "sculpture.h"
struct Frame3{
 V o,a,b,c;
 V at(float x,float y,float z)const{return o+a*x+b*y+c*z;}
};
struct Fruit{
 V q;float r;V axis;float spin,sat;
};
struct Market:Stage{
 int rusty,wood,darkwood,spice,black,cord,clip,moss,blue,white,nail,drop,beige,crate,paint,wire,green;
 vector<V> lights;
 Fruit picked{};
 int batch=0;
 Market(){
  v.reserve(780000);f.reserve(1400000);mats.reserve(6500);
  rusty=mat({METAL,color(0x724635)});wood=mat({WOOD,color(0xbb824a)});
  darkwood=mat({WOOD,color(0x49342a)});spice=mat({WOOD,color(0x996950)});
  black=mat({PIPE,color(0x161919)});cord=mat({MATTE,color(0x242421)});
  clip=mat({METAL,color(0x78736a)});nail=mat({METAL,color(0xb8ac8b)});
  moss=mat({ENAMEL,color(0x385349)});blue=mat({ENAMEL,color(0x154d5a)});
  white=mat({MATTE,color(0xc4b9a2)});drop=mat({DROP,color(0xfaf3cf)});
  beige=mat({WALL,color(0xc1a672)});crate=mat({ENAMEL,color(0x8c2518)});
  paint=mat({PIPE,color(0x8f3825)});wire=mat({PIPE,color(0x242a29)});
  green=mat({PIPE,color(0x617529)});
 }
 // A leaf is slightly folded, with a curling two-piece axis. Normals on either
 // side of its midrib are distinct and the pigment follows that exact fold.
 void leaf(V origin,V dir,float l,float width,Random&r,int quality=1){
  V longitudinal=unit(dir),s0=perp(longitudinal);
  if(s0.y<0)s0=-s0;
  float roll=r(-.94f,.94f),bend=r(.16f,.42f),twist=r(-.58f,.58f),wav=r(-.04f,.04f);
  V across=unit(s0*cosf(roll)+cross(s0,longitudinal)*sinf(roll));
  V up=unit(cross(across,longitudinal));if(up.y<0)up=-up;
  V stem=origin+longitudinal*l*.13f+Y*l*.07f;
  V end=origin+longitudinal*l;
  V tint=lerp(color(0x28572a),color(0x668836),r())*r(.74f,1.26f);
  int lm=mat({LEAF,tint,r(),r()});
  auto center=[&](float t){return lerp(stem,end,t)+Y*(l*(bend*t*(1-t)-.155f*sq(t)))+across*(wav*l*sinf(PI*t));};
  auto q=[&](float t,float v){
   float s=(v-.5f)*2,h=powf(max(0.f,sinf(PI*t)),.734f)*(1.19f-.52f*t),w=width*h;
   return center(t)+across*(w*s*(1.f+.033f*sinf(t*31.f)))+up*(w*(-.28f*fabsf(s)+twist*s*(t-.3f)+.103f*sinf(9.f*t+4*s)));
  };
  surface(quality?20:5,quality?8:2,lm,q);
  pipe(origin,stem,.00148f,.00104f,green,5);
  if(quality)for(int j=0;j<4;j++)pipe(center(.2f*j)+up*.00022f,center(.2f*(j+1))+up*.00016f,.00043f*(1-.16f*j),.00039f*(1-.17f*j),green,4);
  if(quality&&r()<.26f)for(int j=0;j<3;j++){float d=r(.00065f,.0016f);ball(q(r(.21f,.87f),r(.19f,.8f))+up*.25f*d,V(d,d*.65f,d),drop,6,4);}
 }
 // A bead is a truncated dome, with its lower rim just inside the skin. The
 // flattening of the liquid cap and the little gravity sag are visible in macro.
 struct Bead{V p,normal,across,along;float r;int material;};
 struct RindPatch{V center;int first=0,last=0,material=0;} patch;
 pair<V,V> peelAt(V direction)const{
   direction=unit(direction);
   for(int i=patch.first;i<patch.last;i++){
     const Tri& tri=f[i];const auto&a=v[tri.a],&b=v[tri.b],&c=v[tri.c];
     V e=b.p-a.p,h=c.p-a.p;V test=cross(direction,h);float den=dot(test,e);
     if(fabsf(den)<1.e-13f)continue;
     V d=patch.center-a.p;
     float u=dot(d,test)/den;if(u<0||u>1)continue;
     float w=dot(direction,cross(d,e))/den;if(w<0||u+w>1)continue;
     V pos=a.p+e*u+h*w;if(dot(pos-patch.center,direction)<0)continue;
     return {pos,unit(a.n+(b.n-a.n)*u+(c.n-a.n)*w)};
   }
   return {patch.center+direction*.0375f,direction};
 }
 vector<Bead> beads;
 void bead(const Bead&b,float extra=0.f){
   int first=v.size(),nx=b.r>.0014f?15:9,ny=b.r>.0014f?7:5;
   float size=b.r;
   for(int j=0;j<=ny;j++){
    float t=float(j)/ny,y=cosf(t*1.72f),w=sinf(t*1.72f);
    for(int i=0;i<=nx;i++){
     float a=TAU*i/nx,x=w*cosf(a),z=w*sinf(a);
     V radius=b.across*x+b.along*((1.08f+extra)*z-.107f*y)+b.normal*(.728f*y-.053f);
     V norm=unit(b.across*x+b.along*(z/(1.08f+extra))+b.normal*y/.728f);
     vert(b.p+radius*size,norm,i/float(nx),t);
    }
   }
   grid(first,nx,ny,b.material);
 }
 void citrus(V p,V axis,float radius,float spin,float hue,int type,Random&r,int lod,bool leafy){
  int m=0;float squash=r(.84f,.96f);
  if(type==0){V c=lerp(color(0xe24b06),color(0xff8710),hue);m=mat({ORANGE,c*r(.87f,1.14f),r(),hue});}
  if(type==1){m=mat({PEAR,lerp(color(0x507827),color(0xb0b442),r()),r(),hue});squash=r(.92f,1.11f);}
  if(type==2){m=mat({BERRY,lerp(color(0x74101e),color(0xb53327),r()),r(),hue});squash=r(.92f,1.09f);}
  if(type==3){m=mat({PRUNE,lerp(color(0x2b132c),color(0x582938),r()),r(),hue});squash=r(.95f,1.08f);}
  V ax=perp(axis),az=cross(axis,ax);
  float flat=r(.917f,1.073f),lobes=r(.010f,.031f);
  if(lod<1){oval(p,ax*radius,az*radius*flat,axis*radius*squash,m,8,6);return;}
  bool hero=type==0&&p.z>.5f&&p.z<.941f&&p.x>-.013f&&p.y>1.015f;
  bool close=p.z<2.05f&&p.z>-.7f;
  int w=hero?42:lod>1?22:close?18:14,h=hero?28:lod>1?14:close?13:9;
  int st=v.size();
  float phase=r(-PI,PI),screw=r(-.038f,.038f);
  // The blossom end sits off the stem axis. Pears swell below a crooked
  // neck, apples have five raised shoulders and loose-skinned citrus fold
  // into the stalk. Keep this independent of the box settling sequence.
  Random tree(6911+int(mats[m].seed*1869211.f));
  float arch=tree(-.087f,.09f),neck=tree(.27f,.53f),dimple=tree(.051f,.161f);
  float polar=type==2?.258f:type==1?.118f:dimple;
  if(type==1)squash*=tree(1.05f,1.19f);
  if(type==0)squash*=tree(.884f,1.044f);
  float dip=tree(-PI,PI),suture=tree(-.45f,.65f);
  int flutes=type==0?int(7+tree()*4):5;
  for(int j=0;j<=h;j++){
   float t=float(j)/h,a=t*PI,cs=cosf(a),sn=sinf(a);
   float basin=(cs>0?polar:polar*.57f)*expf(-(type==2?12.f:18.f)*sn*sn);
   float profile=type==1?1.f-.42f*neck*cs-neck*ss(.06f,.87f,cs)*.56f:
                 type==2?1.f+.124f*cs+.057f*sq(cs):1.f;
   for(int i=0;i<=w;i++){
    float u=float(i)/w,b=u*TAU,s=sinf(b),c=cosf(b),fold=cosf(flutes*b+phase+cs*.49f);
    float pressure=.049f*ss(.68f,.99f,cosf(b-dip))*ss(.47f,.01f,fabsf(cs-suture));
    float l=profile+lobes*(.45f+1.48f*p4(cs))*fold+.025f*sinf(3*b+phase+cs*.6f)+screw*cs-pressure;
    V radial=ax*c+az*(s*flat);
    V d=radial*(l*sn)+axis*(cs*(squash-basin+(type==2?.094f:.039f)*fold*p4(cs)*sn));
    d+=ax*(arch*cs*(type==1?1.48f:1.f))+az*(screw*sq(cs));
    vert(p+d*radius,axis*cs,u,t);
   }
  }
  // Differentiate the actual shoulder, including its small pressure dents.
  // Both UV edges share one normal and meet at a single pole at each end.
  for(int j=1;j<h;j++)for(int i=0;i<=w;i++){
    int row=st+j*(w+1),k=row+i;
    V across=v[row+(i+1)%w].p-v[row+(i+w-1)%w].p;
    V down=v[k+w+1].p-v[k-w-1].p;
    v[k].n=unit(cross(down,across));
  }
  grid(st,w,h,m);
  if(hero&&length(p-V(.1514f,1.0883f,.7080f))<.002f)patch={p,int(f.size())-w*h*2,int(f.size()),m};
  if(hero){
   Random beadsRandom(84472+int(7201*p.z)+int(8391*p.x));
   vector<V> spots;
   int count=beadsRandom(.0f,1.f)>.48f?54:22;
   float radBias=beadsRandom(.00121f,.00236f);
   for(int i=0;i<count;i++){
    float u=beadsRandom(0.f,w-.001f),t=beadsRandom(.047f,.572f)*h;
    int k=st+(int)u+(int)t*(w+1);
    float x=fr(u),y=fr(t);int k0=k,k1=k+1,k2=k+w+2,k3=k+w+1;
    auto interp=[&](V p0,V p1,V p2,V p3){return x>y?p0*(1-x)+p1*(x-y)+p2*y:p0*(1-y)+p2*x+p3*(y-x);};
    V a=interp(v[k0].p,v[k1].p,v[k2].p,v[k3].p);
    V n=unit(interp(v[k0].n,v[k1].n,v[k2].n,v[k3].n));
    if(dot(n,V(.62f,.91f,-.81f))<.06f)continue;
    V ex=perp(n),down=unit(cross(n,ex));if(down.y<0)down=-down;
    float d=.00036f+radBias*p4(beadsRandom());
    bool collision=false;for(V q:spots)if(length(a-q)<d+.00122f)collision=true;
    if(collision)continue;
    spots.push_back(a);
    int wm=mat({DEW,mats[m].c,beadsRandom(),d});mats[wm].skin=n;
    Bead item={a,n,ex,down,d,wm};bead(item);beads.push_back(item);
   }
  }
  V cap=v[st].p+axis*.0007f;
  if(type==0){
   if(hero){
     int moss=mat({LEAF,color(0x526024),.31f});
     oval(cap,ax*(.11f*radius),az*(.11f*radius),axis*.00175f,moss,13,6);
   }
   for(int i=0;i<5;i++){
    V dir=(ax*cosf(TAU*i/5+spin)+az*sinf(TAU*i/5+spin)),side=cross(dir,axis);
    float l=r(.135f,.238f)*radius;
    V end=cap+dir*l+axis*radius*.029f;
    if(hero){
     int petal=mat({LEAF,color(0x586820),.17f*i});
     surface(6,4,petal,[&](float t,float u){float b=2*u-1;
      return cap+dir*t*l+side*(.25f*l*b*sinf(PI*t))+axis*(.0004f+.0019f*t+.0004f*sinf(PI*t)-.0006f*fabsf(b));});
    }else this->flat(cap,cap+dir*.46f*l+side*.26f*l+axis*.0012f,end,cap+dir*.5f*l-side*.22f*l+axis*.001f,green);
   }
  }
  V twig=cap+axis*r(.005f,.010f)+ax*r(-.003f,.003f);
  if((type==1||type==2)&&close){
   V kink=twig+axis*tree(.003f,.006f);
   twig=kink+axis*tree(.006f,.019f)+ax*tree(-.008f,.008f)+az*tree(-.005f,.005f);
   int bark=mat({STEM,lerp(color(0x47301a),color(0x91752e),tree()),tree()});
   pipe(cap-axis*.002f,kink,.00265f,.00175f,bark,7);
   pipe(kink,twig,.00176f,.00137f,bark,7,true);
   pipe(twig,twig+axis*.00092f,.00135f,.00128f,wood,6,true);
   if(tree()<.19f)leaf(kink,unit(pol(spin)+Y*tree(.08f,.5f)),tree(.038f,.067f),tree(.007f,.014f),tree);
  }else pipe(cap-axis*.0018f,twig,.00195f,.0011f,darkwood,6,true);
  if(leafy){
   V b=twig+axis*r(.006f,.015f);
   pipe(twig,b,.00135f,.0012f,green,6,true);
   int count=r()>.57f?2:1;
   for(int j=0;j<count;j++){float a=spin+j*r(1.08f,2.98f);V dir=unit(pol(a)*.92f+Y*r(.0f,.59f)+axis*.08f);
    leaf(b,dir,r(.052f,.101f),r(.010f,.0189f),r,lod>1);}
  }
  if(lod>1&&r()<.54f){
   int k=1+int(5*r());for(int j=0;j<k;j++){
    float a=r(0,TAU),e=r(.04f,1.38f);V n=pol(a)*cosf(e)+Y*sinf(e);
    float d=r(.00058f,.00137f);
    V l=n-axis*(dot(n,axis)*(1-squash));
    ball(p+l*radius+n*(.22f*d),V(d,d*.9f,d),drop,6,4);
   }
  }
 }
 void fruitbox(float z,float x,float height,float w,float d,int type,int quality,int seed,float yaw=.0f){
  Random r(seed*4501+791);
  float slope=r(.29f,.40f),lean=r(-.052f,.044f);
  V ex=unit(V(cosf(yaw),-slope,sinf(yaw))),ez=unit(V(-sinf(yaw),lean,cosf(yaw))),ey=unit(cross(ez,ex));ez=cross(ex,ey);
  Frame3 t={V(x,height,z),ex,ey,ez};int side=seed%4==1?crate:seed%4==2?moss:wood;
  int wm=mat({WOOD,lerp(color(0x885530),color(0xbe996c),r()),r()});if(seed%4!=1)side=wm;
  Random carpentry(12359+seed*937);
  float b=.5f*w,e=.5f*d;
  block(t.o,ex*b,ey*.011f,ez*e,darkwood);
  int liner=mat({BAG,lerp(color(0x121c1a),color(0x363225),r()),r()});
  for(float i:{-1.f,1.f}){
   for(int j=0;j<3;j++){
    int board=side==wm?mat({WOOD,mats[wm].c*carpentry(.73f,1.3f),carpentry()}):side;
    float h=.021f+j*.044f+carpentry(-.001f,.001f);
    V end=ez*e+ey*carpentry(-.0024f,.0024f);
    block(t.at(b*i,h,0),ex*.0065f,ey*carpentry(.0175f,.0205f),end,board);
    block(t.at(0,h,e*i),ex*b,ey*.0198f,ez*.0065f,board);
    if(quality&&i>0&&side==wm){
     V top=t.at(b*i+.0061f,h+.0185f,0);
     for(int n=0;n<5;n++){
      float len=carpentry(.012f,.095f);
      V q=top+end*carpentry(-.94f,.62f);
      flat(q,q+ez*len,q+ez*(len*.63f)-ey*carpentry(.0009f,.005f),q-ey*.0009f,wood);
     }
    }
   }
   block(t.at((b-.009f)*i,.071f,0),ex*.002f,ey*.062f,ez*e,liner);
   block(t.at(0,.066f,(e-.009f)*i),ex*b,ey*.065f,ez*.002f,liner);
   for(float j:{-1.f,1.f}){
    block(t.at((b-.017f)*i,.068f,(e-.015f)*j),ex*.016f,ey*.072f,ez*.016f,side);
    block(t.at((b+.008f)*i,.068f,(e-.029f)*j),ex*.0055f,ey*.07f,ez*.019f,side);
    for(int k=0;k<3;k++)ball(t.at((b+.014f)*i,.016f+.045f*k,(e-.029f)*j),V(.0013f,.00335f,.00335f),nail,6,4);
   }
  }
  if(quality>0){
   for(int j=0;j<4;j++){
    float pos=r(-e+.03f,e-.035f);int s=mat({STICKER,lerp(color(0xb09267),color(0xe2c772),r()),r()});
    float span=r(.015f,.046f);
    if(carpentry()<.33f)continue;
    float slope=carpentry(-.17f,.17f),thick=carpentry(.008f,.017f);
    V loc=t.at(b+.0075f,.024f+.043f*(j%3),pos);
    surface(14,5,s,[&](float a,float v){
     float crease=ss(.62f,1.f,a)*ss(.4f,1.f,v);
     float cut=.003f*noise(V(seed+j,a*32.f,v*4.1f))*(ss(.19f,.0f,a)+ss(.86f,1.f,a));
     return loc+ez*((2*a-1)*span+cut-crease*.005f)+ey*((2*v-1)*thick+(a-.5f)*span*slope)+ex*(.007f*crease);
    });
   }
   surface(68,6,liner,[&](float a,float v){
    float bunch=ss(.19f,.0f,fabsf(a-fr(seed*.769f)));
    float flap=.119f+.011f*sinf(52.f*a+seed)+.009f*sinf(21.f*a+4)+.018f*bunch;
    float s=(.008f+.004f*sinf(93.f*a+seed))*sinf(PI*v);
    return t.at(b-.025f+.036f*v+s,flap+.022f*sinf(PI*v)-(.011f+.052f*bunch)*v*v,(a-.5f)*(d-.02f));
   });
  }
  float radius= type==2?.0395f:type==1?.039f:type==3?.032f:.0385f;
  int nx=int((w-.024f)/(2*radius)),ny=int((d-.024f)/(2*radius));vector<Fruit> fruit;
  for(int l=0;l<4;l++)for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){
   float x=(float(i)+.5f+(l%2?.21f:-.13f)+r(-.16f,.16f))/nx-.5f;
   float z=(float(j)+.5f+(l%2?.23f:-.16f)+r(-.18f,.18f))/ny-.5f;
   if(l>1&&sq((x+.029f)*1.88f)+sq(1.95f*z)>r(.80f,1.42f)-(l-2)*.57f)continue;
   float rad=radius*r(.885f,1.085f);
   V pos={x*(w-.015f),rad+.012f+radius*l*1.87f+r(.0f,.020f),z*(d-.01f)};
   V axis=unit(V(r(-.82f,.82f),r(.50f,1.37f),r(-1.f,.63f)));
   fruit.push_back({pos,rad,axis,r(-PI,PI),r()});
  }
  // Settle the pile, including the shift induced by the angle of the slatted box.
  for(int pass=0;pass<58;pass++){
   float pull=lerp(.0042f,.0002f,pass/57.f);
   for(int i=0;i<int(fruit.size());i++){
    auto&a=fruit[i];a.q.x+=pull*slope*.49f;a.q.y-=pull;
    for(int j=0;j<i;j++){
     auto &bb=fruit[j];V v=a.q-bb.q;v.y*=1.083f;float sd=dot(v,v),rr=(a.r+bb.r)*.985f;
     if(sd<rr*rr){
      V delta=v*(.52f*(rr/sqrtf(max(sd,1.e-10f))-1.f));delta.y/=1.083f;a.q+=delta;bb.q-=delta;
     }
    }
    a.q.x=max(-b+a.r+.013f,min(b-a.r-.013f,a.q.x));a.q.z=max(-e+a.r+.012f,min(e-a.r-.012f,a.q.z));a.q.y=max(a.q.y,.012f+.88f*a.r);
   }
  }
  // Reserve a loose apple at the top of the rear box. The seller takes that
  // actual fruit from the pile, leaving a space when the hand withdraws.
  Fruit *choice=nullptr;
  if(type==2&&x<0&&z>.1f&&z<.3f){
   float best=-1.e5f;
   for(auto&a:fruit){
    V p=t.at(a.q.x,a.q.y,a.q.z);
    float merit=p.y-2.87f*sq(p.x+.596f)-3.91f*sq(p.z-.362f);
    if(merit>best){choice=&a;best=merit;}
   }
  }
  for(auto&a:fruit){
   if(&a==choice){picked=a;picked.q=t.at(a.q.x,a.q.y,a.q.z);continue;}
   V q=a.q;float top=1.f;
   for(auto&bb:fruit)if(bb.q.y>q.y+.018f){V v=bb.q-q;float d=sq(v.x)+sq(v.z);top=min(top,d/sq(a.r+bb.r));}
   int lod=quality==0?0:top>.34f||q.x>b-.082f||q.z<.078f-e?quality:top>.16f?1:0;
   if(lod==0&&top<.082f&&q.x<b-.095f&&q.z>.089f-e)continue;
   V p=t.at(q.x,q.y,q.z);
   bool leafy=type!=3&&top>.37f&&r()<(type==0?.32f:.085f);
   citrus(p,a.axis,a.r,a.spin,a.sat,type,r,lod,leafy);
  }
 }
 void produce(){
  for(int i=-2;i<10;i++){
   float z=.66f*i+.14f;
   int type=i< -1?1:i<=1?0:i==2?2:i==3?1:i==4?0:(i+1)%4;
   fruitbox(z,.047f+.026f*sinf(i*6.9f),.918f+.019f*cosf(i*3.6f),.591f,.643f,type,i>=-1&&i<3?2:i>=3&&i<6?1:0,24+i,.032f*sinf(i*2.91f));
   if(i>=-1&&i<=6)fruitbox(z+.035f,-.559f,1.079f+.034f*cosf(2*i),.62f,.648f,i<=1?(i==1?1:2):i%3,i<=2?1:0,41+i,.013f);
  }
 }
};

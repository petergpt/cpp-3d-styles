#pragma once
#include "geometry.hx"
struct Harbour {
 Geometry&g;
 static const V sun;
 struct Vessel {V p;float scale,phase,speed;bool sails;};
 static array<Vessel,4> boats(float sec){
  return {{{{13.84f-sec*.416f,-1.338f+.037f*sine(sec*1.97f),42.44f},.761f,1.3f,-.416f,true},
           {{-7.27f+sec*.234f,-1.339f+.049f*sinf(sec*1.82f),57.47f},.547f,2.391f,.234f,false},
           {{48.24f-sec*.52f,-1.341f+.044f*sinf(sec*1.647f),125.8f},.803f,4.66f,-.52f,true},
           {{-39.8f+sec*.28f,-1.343f+.058f*sinf(sec*1.724f),147.09f},.903f,2.762f,.28f,true}}};
 }
 void junk(V o,float size,float phase,float sec,bool sail){
  // Waterline y=-1.34. Timber frame, turtle roof, reefed bamboo battens
  float roll=.017f*sine(sec*1.34f+phase)+.006f*sine(sec*1.942f+phase);
  V z=unit(Z+X*.12f);V y=rotate(Y,z,roll);V x=unit(cross(y,z));
  auto w=[&](float a,float b,float d){return o+(x*a+y*b+z*d)*size;};
  Mat hull{BOAT,0x38211b},rope{BOAT,0x271e17},band{BOAT,0x907247},cloth{BOAT,0x785139};
  auto line=[&](V p,V q,float r,Mat m){g.stick(p,q,r*size,m,4);};
  auto plank=[&](float a,float b,float d,float l,float h,float wd,Mat m){g.brick(w(a,b,d),x*(l*.5f*size),y*(h*.5f*size),z*(wd*.5f*size),m);};
  V a,b;
  for(int j=0;j<=16;j++){
   float u=j/8.f-1;float h=.69f+.596f*fourth(u)+.242f*u;
   V lower=w(u*4.226f,-.064f,-(1.067f-.564f*fourth(u))),upper=w(u*4.831f,h,-1.231f+.713f*fourth(u));
   if(j){g.quad(a,b,upper,lower,hull);line(b,upper,.047f,band);line(mix(a,b,.633f),mix(lower,upper,.633f),.028f,cloth);}
   a=lower;b=upper;
  }
  plank(.24f,.632f,0,8.62f,.154f,1.895f,hull);
  plank(1.45f,1.025f,.01f,3.31f,.896f,1.878f,hull);
  for(int j=0;j<7;j++)plank(.1f+j*.471f,1.271f,-.939f,.34f,.35f,.046f,j%3==0?band:rope);
  for(int i=0;i<11;i++){
   float u=i*.2f-1,v=u+.2f;
   V e=w(-.44f,1.912f-sq(u)*.522f,u*1.017f),f=w(-.44f,1.912f-sq(v)*.522f,v*1.017f);
   g.quad(e,f,f+x*3.781f*size,e+x*3.781f*size,cloth);
  }
  line(w(4.57f,1.113f,.347f),w(4.01f,2.53f,.347f),.061f,hull);
  line(w(4.276f,1.233f,.377f),w(5.314f,.116f,.649f),.091f,rope);
  // Bundled fishing nets, a spare yard and a fender over the stern.
  for(int j=0;j<4;j++){
   V q=w(-3.19f+j*.48f,.794f+.046f*sinf(4.71f*j),-.86f);
   g.ell(q,V{.341f,.174f,.25f}*size,{BOAT,j%2?0x4a4430:0x524638},8,x,y,z);
   line(q-y*.083f*size,q+y*.163f*size,.012f,rope);
  }
  line(w(-3.57f,.907f,-.961f),w(-.4f,1.14f,-.968f),.041f,band);
  for(int j=0;j<6;j++){
   V a=w(.21f+j*.511f,1.49f,-1.002f);
   line(a,a+y*.371f*size,.025f,hull);
  }
  g.ell(w(3.6f,.571f,-1.018f),V{.139f,.258f,.133f}*size,rope,9,x,y,z);
  for(int i=0;i<2;i++){
   if(!sail&&i)continue;
   float mx=i?2.872f:-1.661f;float h=sail?(i?5.263f:7.191f):3.659f;
   line(w(mx,.629f,.104f),w(mx-.26f,h,.104f),i?.042f:.064f,rope);
   line(w(mx-.22f,h-.3f,.104f),w(i?4.376f:-4.241f,1.141f,.02f),.012f,hull);
   if(!i)line(w(mx-.17f,h-.412f,.104f),w(3.447f,1.762f,.02f),.011f,hull);
   if(!sail)break;
   float breadth=i?1.82f:3.04f;
   auto panel=[&](float u,float v){
    float reach=(1-.37f*sq(v))*breadth;
    float dx=-.246f*breadth-.681f*v+u*reach;
    float dy=mix(1.62f+.338f*u,h-.169f-u*.817f,v)+.12f*sinf(u*PI)*v;
    float dz=-.063f-(.501f+.057f*sinf(sec*1.073f+phase+3*v))*sinf(u*PI)
              -.029f*sine(sec*1.987f+v*16+phase)-.084f*sq(sinf(PI*8*v));
    return w(mx+dx,dy,dz);
   };
   for(int j=0;j<8;j++){
    for(int k=0;k<8;k++)for(int l=0;l<4;l++){
     auto vertex=[&](int col,int row){
      float u=col/8.f,v=row/32.f;
      V normal=unit(cross(panel(u+.002f,v)-panel(u-.002f,v),panel(u,v+.002f)-panel(u,v-.002f)));
      return Vert{panel(u,v),normal,{u,v}};
     };
     auto a=vertex(k,4*j+l),b=vertex(k+1,4*j+l),c=vertex(k+1,4*j+l+1),d=vertex(k,4*j+l+1);
     Mat m{SAIL,mix(rgb(0x67301d),rgb(0xb35530),h2(j,i)*.5f+.245f),float(j)};
     g.quad(a,b,c,d,m);
     if(l==0)line(a.p,b.p,.028f,rope);if(j==7&&l==3)line(c.p,d.p,.029f,rope);
     if(k==0)line(a.p,d.p,.023f,hull);if(k==7)line(b.p,c.p,.024f,hull);
     if(k==3)line(a.p,d.p,.010f,band);
    }
    if(j%2==0)line(panel(1,(j+1)/8.f),w(i?4.531f:1.17f,1.23f,-.87f),.011f,rope);
   }
   V fe=w(mx-.25f,h-.077f,.092f);
   g.tri(fe,fe-Y*.253f*size,fe+V{.721f,.113f*sinf(sec*3.9f+phase),-.033f}*size,{SAIL,0xa53b26});
  }
 }
 void fleet(float sec){
  for(auto b:boats(sec))junk(b.p,b.scale,b.phase,sec,b.sails);
  for(int k=0;k<5;k++){
   float time=sec*1.05f+k*2.44f;
   V c{34.19f-2.19f*sec+k*1.354f,6.42f+.581f*k+.39f*sinf(time*.84f),60.81f+4.237f*k};
   for(float sign:{-1.f,1.f}){
    float tilt=.178f+.431f*sinf(time*.517f);
    V elbow=c+V{.26f*sign,.146f+.204f*sinf(time*3.66f)+tilt*.27f*sign,.215f};
    V tip=elbow+V{.233f*sign,-.071f+.242f*sinf(time*3.66f-.57f)+tilt*.32f*sign,.216f};
    g.stick(c,elbow,.029f,{BOAT,0x726a58},4,.026f);g.stick(elbow,tip,.031f,{BOAT,0x726a58},4,.004f);
   }
  }
 }
};

// Coordinates are slopes on the virtual plate. Far-side hills are built
// once for each column, with decreasing spatial frequency with distance.
const V Harbour::sun=unit(V{.185f,.105f,1});
struct Bay {
 struct Coast {float edge[5],c[5];V ash,sky;};
 int w; vector<Coast> hills;float time;
 // Rasterise the actual hulls, rigging and sails beneath the mean water plane.
 // Surface slopes will break up their reflections into discontinuous streaks.
 struct Ghost {float depth=0;V c;};
 int pw,ph;float pscale,centre;
 vector<Ghost> ghosts;
 array<Harbour::Vessel,4> craft;
 Bay(const Camera&cam,float sec,const Geometry&g,int begin,bool active):w(cam.w),hills(active?w:0),time(sec),craft(Harbour::boats(sec)){
  if(!active)return;
  pw=min(2160,w);pscale=pw/1.32f;ph=int(pscale*.267f);centre=cam.f.x/cam.f.z;
  ghosts.resize(pw*ph);
  auto mirror=[&](V p){
   V d=V{p.x,-2.68f-p.y,p.z}-cam.e;
   return V{(d.x/d.z-centre)*pscale+pw*.5f,-d.y/d.z*pscale,1/d.z};
  };
  for(int k=begin;k<g.faces.size();k++){
   const Tri&t=g.faces[k];
   if((t.m.k!=BOAT&&t.m.k!=SAIL)||t.a.p.y>5.f)continue;
   V a=mirror(t.a.p),b=mirror(t.b.p),c=mirror(t.c.p);
   V pigment=t.m.a*(t.m.k==SAIL?.93f:.63f)+V{.128f,.105f,.083f};
   paint(a,b,c,pw,ph,[&](int j,float u,float v){
    float d=a.z+u*(b.z-a.z)+v*(c.z-a.z);
    if(ghosts[j].depth<d)ghosts[j]={d,pigment};
   });
  }
  for(int i=0;i<w;i++){
   auto&h=hills[i];V dir=cam.ray(i+.5f,cam.h*.5f);float x=dir.x/dir.z;
   for(int j=0;j<5;j++){
    float u=x-.039f*j+2.91f*j;
    float noise=fb(u*12,12*j+.92f,7)*.038f+fb(u*38,j*2,5)*.009f;
    float y=0;
    if(j==0)y=.059f+.049f*pulse((x+.29f)*5.8f)+.026f*pulse((x-.47f)*9.2f)+.026f*fb(x*6,19,6);
    if(j==1)y=.014f+.089f*pulse((x-.405f)*8.3f)+.051f*pulse((x+.12f)*6.7f)+.037f*pulse((x+.401f)*11.83f);
    if(j==2)y=-.003f+.076f*pulse((x+.353f)*6.27f)+.037f*pulse((x-.613f)*7.52f)
                          +.017f*pulse((x+.054f)*16.56f);
    if(j==3)y=-.027f+.071f*pulse((x-.555f)*6.86f)+.069f*pulse((x+.62f)*4.41f);
    if(j==4)y=-.039f+.055f*pulse((x-.647f)*8.59f)+.064f*pulse((x+.46f)*5.54f);
    float foot=ss(-.011f,.074f,y);
    h.edge[j]=y+noise*(.267f+foot*.625f)+.0031f*fb(x*67.2f,j*8.723f,4);
    h.c[j]=.21f*fb(u*71,2.01f*j,4)+.5f*N(u*33,j*7);
   }
  }
 }
 V sky(int i,V ray)const{
  float x=ray.x/ray.z,y=ray.y/ray.z;
  auto&c=hills[i];float ysun=Harbour::sun.y/Harbour::sun.z,xsun=Harbour::sun.x/Harbour::sun.z;
  float offset=x-xsun,r2=sq(offset)+sq(y-ysun);
  float bearing=bell(offset*5.1f);
  // Long sunlit banks with a slightly cooler shelf above. Advect both
  // layers in angular space so the camera can move independently.
  V halo=V{1,.752f,.361f}*(.152f/(1+56*r2)+.372f/(1+653*r2)+.71f/(1+3120*r2));
  V color=mix(rgb(0xf1b976),rgb(0x7294a7),ss(.003f,.242f,y));
  color=mix(color,rgb(0xe6cb9b),.17f*ss(.43f,.07f,abs(offset)));
  float Xc=(x+time*.00115f)*7.37f,Yc=y*22.6f;
  float rib=fb(Xc*.61f,Yc*.58f+12.25f,4);
  float billow=fb(Xc*1.56f,Yc*1.63f+rib*.93f+16.4f,5);
  float torn=fb(6.71f*Xc+billow,4.93f*Yc+.83f*billow+53,4);
  float shelf=billow+.442f*rib+.235f*torn+.13f*N(3.7f*Xc,12*Yc+1.6f*rib);
  float cloud=ss(-.116f,.206f,shelf)*ss(.042f,.089f,y);
  float rim=ss(.25f,-.035f,shelf)*ss(-.17f,.1f,shelf);
  float through=ss(.006f,.139f,y)*ss(.251f,.11f,y);
  V shadow=mix(rgb(0x8b8590),rgb(0xefad61),sat(.46f+.33f*through-.31f*shelf+.24f*torn));
  V cloudcol=mix(shadow,rgb(0xffdda1),ss(.68f,-.12f,shelf)*.87f);
  color=mix(color,cloudcol,cloud*.89f);
  color+=V{.305f,.194f,.064f}*(rim*(.42f+.58f*bearing));
  color+=V{.116f,.08f,.054f}*(ss(.21f,.58f,fb(Xc*1.44f,Yc*5.77f+rib*1.31f+time*.011f,4))*ss(.087f,.211f,y));
  color+=halo*(1-.28f*cloud)+V{3.53f,3.09f,2.51f}*ss(.000049f,.000022f,r2);
  const V colours[5]={rgb(0xb59272),rgb(0x7b7870),rgb(0x435967),rgb(0x364a53),rgb(0x364349)};
  for(int j=0;j<5;j++){
   float r=c.edge[j]-y;
   if(r>-.00068f){
    V mountain=colours[j];
    float texture=fb(x*45.8f+y*6+14.23f*j,y*37+j*15,4)*.072f;
    float ridge=fb(x*95+y*51+34.81f*j,y*35.1f,4);
    float plume=N(x*13.12f+time*.0031f,y*83.1f+j*2.f);
    float fog=ss(.095f,.002f,y+.012f*plume)*(.482f-.041f*j);
    float flank=ss(.28f,-.44f,ridge+c.c[j]+.141f*plume);
    mountain=mountain*(.962f+.148f*c.c[j]+texture+ridge*.083f);
    mountain+=V{.082f,.057f,.025f}*(flank*ss(.008f,.037f,y));
    mountain=mix(mountain,rgb(0xe6c190),fog);
    mountain+=V{1,.777f,.451f}*(bearing*(.217f-j*.037f))+halo*(.367f-.053f*j);
    color=mix(color,mountain,ss(-.00044f,.00045f,r)*ss(-.012f,-.009f,c.edge[j]));
   }
  }
  return color;
 }
 V water(int i,V ray,V eye)const{
  float phi=ray.x/ray.z,v=ray.y/ray.z,du=phi-Harbour::sun.x/Harbour::sun.z;
  float t=time,level=1.34f+eye.y;
  float d=-level/min(-.003f,ray.y);V p=eye+ray*d;float x=p.x,z=p.z;
  // Fractal compression of wavelets at distance keeps the water moving
  // continuously after spatial filtering in the far channel.
  float sca=std::clamp(1.f/(1+.011f*d),.18f,1.f);
  float q=1.56f*sca,big=N(x*.57f+z*.121f+.124f*t,z*1.29f+t*.435f);
  float a=N((x*.87f+z*.21f)*q+t*.313f,(z*3.27f-x*.18f)*q+t*1.071f+big*.51f);
  float b=N((x*1.81f-z*.316f)*q-t*.529f,(z*7.931f+x*.37f)*q-t*2.07f+.77f*a);
  float c=N((x*4.95f+z*.225f)*q+t*.844f,(z*17.74f-x*.861f)*q+3.31f*t+1.13f*b);
  float rough=a*.56f+b*.331f+c*.261f+big*.234f;
  float lobe=ss(-.79f,.64f,rough);
  float near=ss(-.017f,-.18f,v),warm=bell(du*5.67f);
  V deep=mix(rgb(0x4f686a),rgb(0x102f3b),near);
  V shine=mix(rgb(0xe1b876),rgb(0x74969c),near);
  V qcol=mix(deep,shine,lobe*.96f)+V{.31f,.27f,.17f}*warm*(.36f+.64f*lobe);
  float tt=du+(.116f*a+.063f*b+.038f*c+.066f*big)*(.72f+.57f*near);
  float fire=pulse(tt/(.019f+.021f*near))*ss(-.343f,.381f,rough-.1f+b*.306f);
  float glitter=pulse((tt+.019f*c)/.012f)*ss(.012f,.211f,b+c*.724f);
  qcol+=V{1.13f,.966f,.68f}*(fire*1.45f+glitter*1.76f+.063f*warm);
  float other=pulse((phi+.14f)/.32f);
  qcol+=V{.211f,.17f,.093f}*(ss(.387f,.88f,rough+.282f*c)*other);
  float shore=ss(-.028f,-.005f,v);
  qcol=mix(qcol,rgb(0xeac795)+V{.24f,.22f,.15f}*warm,shore*.39f);
  const auto& ridge=hills[i];
  float range=ss(-.073f,-.003f,v);
  float hill=ss(.021f,.09f,max(ridge.edge[1],ridge.edge[2])+rough*.041f);
  qcol=mix(qcol,rgb(0x555f5d),range*hill*(.384f-.24f*warm));
  float slopeX=.013f*a-.009f*c+.012f*big;
  float slopeY=.029f*a+.023f*b+.017f*c+.009f*big;
  int sx=int((phi-centre+slopeX)*pscale+pw*.5f);
  int sy=int((-v+slopeY)*pscale);
  if(sx>=0&&sx<pw&&sy>=0&&sy<ph){
   const Ghost&ref=ghosts[sy*pw+sx];
   if(ref.depth>0){
    float path=(p.z-eye.z)*ref.depth;
    float fr=ss(1.125f,.927f,path)*ss(.20f,.63f,path);
    float wind=.39f+.43f*ss(.88f,-.23f,rough);
    qcol=mix(qcol,ref.c,fr*wind*(1-.86f*shore));
   }
  }
  // The bow parts the surface, pushing a thin fan of foam out behind it.
  for(const auto& ship:craft){
   float dx=(x-ship.p.x)/ship.scale, dz=(z-ship.p.z)/ship.scale;
   if(abs(dx)>14||abs(dz)>5)continue;
   float aft=ship.speed<0?dx:-dx;
   float breadth=abs(dz+.117f*dx)+.08f*b;
   float edge=breadth-(1.16f-.51f*fourth(sat(abs(dx)*.218f)));
   float contact=ss(5.47f,3.6f,abs(dx))*ss(1.16f,.09f,edge);
   float foam=ss(-5.1f,-4.09f,aft)*ss(13.f,3.7f,aft)*
       pulse((breadth-.629f-.194f*(aft+4.53f)-a*.197f-b*.089f)/.241f);
   float line=pulse(edge/.214f)*ss(5.03f,3.6f,abs(dx));
   qcol=mix(qcol,V{.185f,.157f,.114f},contact*.73f);
   qcol+=V{.72f,.583f,.359f}*((foam*.88f+line*.51f)*ss(-.26f,.42f,a-.837f*b+.674f*c));
  }
  return qcol;
 }
};

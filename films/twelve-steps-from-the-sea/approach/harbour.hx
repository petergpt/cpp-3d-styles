#pragma once
#include "geometry.hx"
struct Harbour {
 Geometry&g;
 static const V sun;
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
    float dz=-.063f-.501f*sinf(u*PI)-.029f*sine(sec*1.987f+v*16+phase);
    return w(mx+dx,dy,dz);
   };
   for(int j=0;j<8;j++){
    for(int k=0;k<6;k++){
     V a=panel(k/6.f,j/8.f),b=panel((k+1)/6.f,j/8.f),c=panel((k+1)/6.f,(j+1)/8.f),d=panel(k/6.f,(j+1)/8.f);
     Mat m{SAIL,mix(rgb(0x67301d),rgb(0xb35530),h2(j,i)*.5f+.245f),float(j)};
     g.quad(a,b,c,d,m);line(a,b,.021f,rope);if(j==7)line(c,d,.022f,rope);
     if(k==0)line(a,d,.016f,hull);if(k==5)line(b,c,.016f,hull);
    }
   }
   V fe=w(mx-.25f,h-.077f,.092f);
   g.tri(fe,fe-Y*.253f*size,fe+V{.721f,.113f*sinf(sec*3.9f+phase),-.033f}*size,{SAIL,0xa53b26});
  }
 }
 void fleet(float sec){
  junk({13.84f-sec*.416f,-1.338f+.037f*sine(sec*1.97f),42.44f},.761f,1.3f,sec,true);
  junk({-7.27f+sec*.234f,-1.339f+.049f*sinf(sec*1.82f),57.47f},.547f,2.391f,sec,false);
  junk({48.24f-sec*.52f,-1.341f+.044f*sinf(sec*1.647f),125.8f},.803f,4.66f,sec,true);
  junk({-39.8f+sec*.28f,-1.343f+.058f*sinf(sec*1.724f),147.09f},.903f,2.762f,sec,true);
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
 Bay(const Camera&cam,float sec):w(cam.w),hills(w),time(sec){
  for(int i=0;i<w;i++){
   auto&h=hills[i];V dir=cam.ray(i+.5f,cam.h*.5f);float x=dir.x/dir.z;
   for(int j=0;j<5;j++){
    float u=x-.039f*j+2.91f*j;
    float noise=fb(u*12,12*j+.92f,7)*.038f+fb(u*38,j*2,5)*.009f;
    float y=0;
    if(j==0)y=.059f+.049f*pulse((x+.29f)*5.8f)+.026f*pulse((x-.47f)*9.2f)+.026f*fb(x*6,19,6);
    if(j==1)y=.014f+.089f*pulse((x-.405f)*8.3f)+.051f*pulse((x+.12f)*6.7f)+.037f*pulse((x+.401f)*11.83f);
    if(j==2)y=.006f+.068f*pulse((x+.35f)*7.1f)+.043f*pulse((x-.613f)*8.92f);
    if(j==3)y=-.014f+.066f*pulse((x-.57f)*8.3f)+.069f*pulse((x+.62f)*4.41f);
    if(j==4)y=-.048f+.075f*pulse((x-.553f)*8.59f)+.047f*pulse((x+.499f)*3.54f);
    h.edge[j]=y+noise*(.67f+.16f*j);
    h.c[j]=.21f*fb(u*71,2.01f*j,4)+.5f*N(u*33,j*7);
   }
  }
 }
 V sky(int i,V ray)const{
  float x=ray.x/ray.z,y=ray.y/ray.z;
  auto&c=hills[i];float ysun=Harbour::sun.y/Harbour::sun.z,xsun=Harbour::sun.x/Harbour::sun.z;
  float offset=x-xsun,r2=sq(offset)+sq(y-ysun);
  float bearing=bell(offset*5.1f);
  V halo=V{1,.796f,.465f}*(.23f/(1+37*r2)+.474f/(1+420*r2)+.74f/(1+1700*r2));
  V color=mix(rgb(0xffde9e),rgb(0x7b9eaa),ss(-.042f,.327f,y));
  color=mix(color,rgb(0xbcc6bb),ss(.01f,.39f,abs(offset))*.251f);
  float Xc=(x+.021f*time*.031f)*5.71f,Yc=y*16.6f;
  float rib=fb(Xc*.587f,Yc*.701f+12.25f,4);
  float cirrus=fb(Xc*1.48f,Yc*1.71f+rib*1.641f+17,6);
  float rags=ss(-.14f,.441f,cirrus+rib*.33f-.13f);
  color=mix(color,V{1.06f,.87f,.629f},rags*.61f);
  color+=halo+V{2.8f,2.8f,2.4f}*ss(.000045f,.000024f,r2);
  const V colours[5]={rgb(0xbda982),rgb(0x817f70),rgb(0x435e66),rgb(0x364c53),rgb(0x364349)};
  for(int j=0;j<5;j++){
   float r=c.edge[j]-y;
   if(r>-.00068f){
    V mountain=colours[j];
    float texture=fb(x*45.8f+y*6+14.23f*j,y*37+j*15,4)*.072f;
    float ridge=fb(x*95+y*51+34.81f*j,y*35.1f,4);
    float fog=ss(.082f,.006f,y)*(.45f-.027f*j);
    mountain=mountain*(1+.102f*c.c[j]+texture+ridge*.037f);
    mountain=mix(mountain,rgb(0xe8cda1),fog);
    mountain+=V{1,.812f,.485f}*(bearing*(.29f-j*.049f))+halo*(.46f-.069f*j);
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
  V shine=mix(rgb(0xe1b876),rgb(0x769395),near);
  V qcol=mix(deep,shine,lobe*.96f)+V{.31f,.27f,.17f}*warm*(.36f+.64f*lobe);
  float tt=du+(.116f*a+.063f*b+.038f*c+.066f*big)*(.72f+.57f*near);
  float fire=pulse(tt/(.019f+.021f*near))*ss(-.343f,.381f,rough-.1f+b*.306f);
  float glitter=pulse((tt+.019f*c)/.012f)*ss(.012f,.211f,b+c*.724f);
  qcol+=V{1.13f,.966f,.68f}*(fire*1.45f+glitter*1.76f+.063f*warm);
  float other=pulse((phi+.14f)/.32f);
  qcol+=V{.211f,.17f,.093f}*(ss(.387f,.88f,rough+.282f*c)*other);
  float shore=ss(-.028f,-.005f,v);
  return mix(qcol,rgb(0xeac795)+V{.24f,.22f,.15f}*warm,shore*.45f);
 }
};

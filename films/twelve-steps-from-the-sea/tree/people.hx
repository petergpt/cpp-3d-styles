#pragma once
#include "geometry.hx"
#include "hands.hx"
struct People {
 Geometry&g;float sec;int headStart=0,headEnd=0;array<V,5> embrace{};
 Mat dark{CLOTH,0x242126},skin{SKIN,0xad6643},coat{COAT,0x1d4547},mail{SHIRT,0xddd7c4},gold{CLOTH,0xebe1bd},hair{HAIR,0x171616},silver{HAIR,0xa4a29d},bow{CLOTH,0xe32617},thread{CLOTH,0x373134};
 struct Ring{V p;float w,d;}; // custom rolled fabric camera-rear
 void loft(const vector<Ring>& body,Mat m,float folds,float seed,int k=30,V x=X,V z=Z,int steps=3) {
  vector<Ring> rings;
  for(int j=0;j<body.size()-1;j++){
   auto &a=body[j],&b=body[j+1];
   for(int i=0;i<steps;i++){
    float f=i/float(steps);
    rings.push_back({mix(a.p,b.p,f),mix(a.w,b.w,f),mix(a.d,b.d,f)});
   }
  }
  rings.push_back(body.back());
  vector<Vert> last(k+1);int n=rings.size();
  for(int i=0;i<n;i++){
   auto &c=rings[i],&b=rings[max(0,i-1)],&d=rings[min(n-1,i+1)];
   float u=i/float(n-1),q=max(.0001f,(d.p-b.p).len());
   V dz=unit(d.p-b.p);
   V cx=x,cz=z;
   if(abs(dot(x,dz))>.26f||abs(dot(z,dz))>.26f){
    cx=unit(x-dz*dot(x,dz));cz=unit(cross(cx,dz));
    if(dot(cz,z)<0)cz=-cz;
   }
   Vert old,prev;
   for(int j=0;j<=k;j++){
    float a=j*TAU/k;float v=cosf(a),w=sinf(a),area=1.07f-.27f*ss(.67f,1,u);
    float crease=.41f*sinf(a*7+seed+u*3.82f+N(6*v,u*4)*1.21f)
                 +.23f*sinf(a*15+seed+u*6.12f)+.24f*sinf(a*3+seed+u*21)
                 +.419f*N(u*6,5*v+seed);
    float fl=folds*area*crease;
    V p=c.p+cx*(v*c.w*(1+fl))+cz*(w*c.d*(1+fl*1.56f));
    V normal=unit(cx*(v*c.d)+cz*(w*c.w))-dz*((v*v*(d.w-b.w)+w*w*(d.d-b.d))/q);
    normal+=(cx*(-w)+cz*v)*(folds*(2.4f*cosf(a*7+seed+u*3.82f)+2.98f*cosf(a*15+seed+u*6.12f)))+dz*(folds*1.25f*sinf(a*3+seed+22*u));
    Vert vtx{p,unit(normal),{j/float(k),u}};
    if(i&&j)g.quad(old,last[j],vtx,prev,m);old=last[j];last[j]=vtx;prev=vtx;
   }
  }
 }
 #include "ribbon.hx"
 void humanHead(V neck,bool girl,bool senior,float yaw,float lean){
  Rnd rd(girl?171:106);float f=girl?.934f:1.f;V x=orient(X,yaw),z=orient(Z,yaw);
  V y=unit(Y+x*lean+z*.125f);x=unit(cross(y,z));z=unit(cross(x,y));
  auto p=[&](float a,float b,float c){return neck+(x*a+y*b+z*c)*f;};
  g.ell(p(0,.039f,0),{.053f*f,.099f*f,.053f*f},skin,16,x,y,z);
  V center=p(0,.148f,.016f);
  g.ell(center,V{.077f,.111f,.093f}*f,skin,20,x,y,z);
  for(float dir:{-1.f,1.f}){
   g.ell(p(dir*.077f,.118f,.017f),V{.0115f,.030f,.018f}*f,skin,12,x,y,z);
   g.ell(p(dir*.076f,.136f,.009f),V{.013f,.021f,.017f}*f,skin,10,x,y,z);
  }
  bool bob=girl||senior;
  Mat material=senior?Mat(HAIR,0xadaeaa,10):hair;
  auto surface=[&](float a,float t,float layer){
   float ca=cosf(a),sa=sinf(a);
   float back=ss(.84f,-.67f,sa);
   float strand=layer+.0018f*N(24*a,3*t)+.0023f*N(a*7,t*4+.51f)+.0024f*sinf(6*a+1.89f*t);
   if(bob)strand+=.0026f*ss(.49f,1,t)*sinf(a*4.73f+sec*1.09f+1.41f*t);
   float end=senior?mix(.151f,.008f,ss(.964f,-.239f,sa)):bob?mix(.176f,.031f,back):mix(.189f,.065f,back);
   end+=.021f*sq(ca)*min(1.f,1+sa)+.0031f*sinf(11*a+sin(a))+.0047f*N(a*12.83f,.82f);
   float phi=t*1.57f;
   float height=mix(.272f,end,1-cosf(phi));
   float size=sqrtf(sat(1-sq(max(0.f,(height-.161f)/.114f))));
   if(bob)size*=1.01f+.061f*sin(PI*t)*back-.087f*powf(t,4);
   else size*=.999f-.191f*powf(t,4);
   float width=senior?.116f:bob?.093f:.085f;float depth=senior?.127f:bob?.109f:.106f;
   if(senior){
    float wave=.0117f*sinf(2.29f*PI*t-.671f+ca*.839f)+.0059f*sinf(3.5f*PI*t+sa*.39f);
    size*=1.028f-.136f*ss(.731f,1,t);
    height+=.018f*ss(.752f,.132f,t)+.008f*(.42f+ca)*sinf(PI*t);
    return p(ca*size*(width+strand)+.007f*cosf(t*4.13f)+wave,height+strand*.36f,sa*size*(depth+strand+wave*.21f)-.012f-.008f*back*t);
   }
   return p(ca*size*(width+strand)+.008f*cosf(t*3.9f),height+strand*.45f,sa*size*(depth+strand)+.01f-.008f*back*t);
  };
  vector<Vert> band(97);
  for(int j=0;j<=20;j++){
   float t=j/20.f;
   Vert old,left;
   for(int i=0;i<=96;i++){
    float a=TAU*i/96.f;
    V q=surface(a,t,0);
    V nm=unit(x*cosf(a)*t+z*sinf(a)*t+y*max(0.f,1-1.7f*t));
    Vert v{q,nm,{a,t}};
    if(i&&j)g.quad(old,band[i],v,left,material);old=band[i];band[i]=v;left=v;
   }
  }
  for(int i=0;i<96;i++)g.tri(band[i].p,band[i+1].p,p(0,.113f,.006f),material);
  // Uneven hairline, brushed from an off-centre crown. Stray rim hairs
  for(int i=0;i<(senior?302:bob?487:109);i++){
   float a=rd.r(.03f,TAU-.03f),start=rd.r(0,.39f),end=rd.r(.87f,1.024f),lift=rd.r(-.001f,.003f);
   bool free=i%9==1;
   if(free){end+=.0071f+.021f*h1(i);lift+=.0015f;}
   auto loc=[&](float u){float m=mix(start,end,u);float loose=free?u*u:0;
     return surface(a-.35f*(1-u)+.56f*loose*(h1(i+73)-.46f),m,lift+.0025f*sinf(PI*u))
            +x*(loose*(.0036f+.0021f*sinf(1.29f*sec+.42f*i)));};
   V last=loc(0);Mat strand(HAIR,material.a*rd.r(.681f,1.29f),senior?11.f:1.f);
   for(int j=1;j<=7;j++){
    V q=loc(j/7.f);g.stick(last,q,rd.r(.00022f,.00089f),strand,3);last=q;
   }
  }
  if(senior){
   // A hint of the brass temples on the turned side
   for(float side:{-1.f,1.f}){
    V a=p(side*.081f,.135f,-.008f),b=p(side*.083f,.139f,.111f);
    g.stick(a,b,.0016f,Mat(METAL,0xb29058),5);
    V prev=b;
    for(int k=0;k<=18;k++){
     float theta=k*TAU/18;
     V q=p(side*(.064f+.029f*cosf(theta)),.131f+.021f*sinf(theta),.109f);
     if(k)g.stick(prev,q,.00122f,Mat(METAL,0x5c482f),4);prev=q;
    }
   }
  }
  if(girl){
   hairBow(p(-.0217f,.1337f,-.106f),x,y,z,f);
  }
 }
 void umbrella(V apex,V down,float angle,float size=1,bool resting=false){
  V d=unit(down),u=unit(cross(d,abs(d.z)<.94f?Z:Y)),v=cross(d,u);
  float shaft=.778f;
  if(resting){
   // The bottom two ferrules and the cane return make three stable points
   // of support. The wet cloth is gently compressed over the stone.
   float lower=atan2f(-v.y,-u.y);
   angle=lower-PI/8-3*PI/4+.017f;
   apex.y=.65f+.517f*sqrtf(max(0.f,1-d.y*d.y))*cosf(PI/8)-.279f*d.y;
   shaft=(apex.y-.672f-.052f*(1+sqrtf(1-d.y*d.y)))/(-d.y);
   V a=apex+d*shaft,fall=unit(d*d.y-Y),prev=a;
   for(int k=1;k<=24;k++){
    float th=3.64f*k/24;
    V p=a+(d*sinf(th)+fall*(1-cosf(th)))*.052f;
    g.stick(prev,p,.0167f,Mat(WOOD,0x66452c,7.3f),9);
    prev=p;
   }
   g.ell(prev,{.0167f,.0167f,.0167f},{WOOD,0x4b3023},10);
   g.stick(a-d*.036f,a+d*.004f,.0171f,{METAL,0x907752},9);
  }
  g.stick(apex-d*.036f,apex+d*shaft*size,.0065f,{METAL,0x1b2021},9);
  g.ell(apex-d*.017f,{.011f,.026f,.011f},{RUBBER,0x282729},10,u,d,v);
  auto point=[&](float t,float w){
   float a=angle+TAU*t/8;float x=frac(t),arch=4*x*(1-x);
   float strain=N(2.3f*cosf(a)+w*2.14f,2.9f*sinf(a)+w*1.47f);
   float radius=.517f*w*(1-.056f*arch*w+.006f*w*strain+.0014f*sinf(a*27+sec*.7f));
   float crease=(sinf(a*21+1.21f*w)+.61f*sinf(a*42+2.61f*w)+.34f*sinf(a*71-2.71f*w))*.00138f;
   float slope=.038f*w+.241f*powf(w,2.43f)+.012f*sinf(PI*w)*arch-.007f*arch*fourth(w)
              +(crease+.011f*strain+.004f*arch*sinf(w*16+5*a))*ss(0,.41f,w);
   V p=apex+size*((u*cosf(a)+v*sinf(a))*radius+d*slope);
   if(resting){
    float press=ss(.709f,.63f,p.y);
    p.x+=press*.009f*arch;p.z+=press*.007f;
    p.y=max(.6569f,p.y+.0033f*press);
   }
   return p;
  };
  for(int j=0;j<8;j++){
   float brightness=.89f+.081f*h1(j*31+14);
   Mat cotton(UMBRA,rgb(0xc92b1c)*brightness,j+5);Mat piping(UMBRA,0x691916);
   auto vert=[&](float a,float w){
     float k=max(w,.0031f);
     V n=unit(cross(point(a,k+.001f)-point(a,k-.001f),point(a+.003f,k)-point(a-.003f,k)));if(dot(n,d)>0)n=-n;
     return Vert{point(a,w),n,{a,w}};
   };
   for(int s=0;s<22;s++){
    float w=s/22.f,r=(s+1)/22.f;
    for(int k=0;k<33;k++){
     float a=j+k/33.f,b=j+(k+1)/33.f;
     g.quad(vert(a,w),vert(b,w),vert(b,r),vert(a,r),cotton);
     if(!k)g.stick(point(a,w),point(a,r),.00132f,piping,4);
     if(s==21)g.stick(point(a,1),point(b,1),.00217f,piping,4);
    }
   }
   g.ell(point(j,1),{.004f,.005f,.004f},{RUBBER,0x272420},6);
   g.stick(apex+d*.394f,point(j,.681f),.0023f,{METAL,0x2c2b29},4);
  }
 }
 #include "family.hx"
 #include "seated.hx"
 void standing(V p,float u){
  float lean=.041f+.031f*u;
  V x=orient(X,-.18f),z=orient(Z,-.18f);
  auto pt=[&](float a,float b,float c){return p+x*(a-b*lean)+Y*b+z*c;};
  for(float sign:{1.f,-1.f}){
   V ankle=pt(sign*.083f,.096f,.06f*sign),knee=pt(sign*.078f,.42f,.046f);
   g.stick(ankle,knee,.035f,dark,10,.057f);
   g.stick(knee,pt(sign*.069f,.87f,0),.058f,dark,10,.083f);
   g.ell(ankle+V{0,-.041f,.034f},{.046f,.049f,.106f},{RUBBER,0x1a1615},14,x,Y,z);
  }
  loft({{pt(0,.335f,-.018f),.213f,.173f},{pt(0,.427f,-.009f),.204f,.163f},{pt(0,.664f,-.01f),.189f,.147f},
   {pt(0,.815f,-.006f),.179f,.134f},{pt(0,.967f,-.009f),.164f,.116f},
   {pt(0,1.113f,-.017f),.172f,.118f},{pt(0,1.239f,0),.196f,.107f},{pt(0,1.281f,.03f),.167f,.092f},{pt(0,1.332f,.061f),.075f,.076f}},coat,.044f,3.92f,31,x,z);
  humanHead(pt(0,1.299f,.053f),false,true,-.21f,.049f);
  for(float sign:{1.f,-1.f}){
   V shoulder=pt(.159f*sign,1.219f,.007f),elbow=pt(.221f*sign,.99f,.06f),hand=pt(.125f*sign,sign>0?1.129f:1.064f,.227f);
   g.ell(shoulder,{.067f,.067f,.074f},coat,12);
   g.curve(shoulder,shoulder+x*(sign*.046f),elbow+Y*.103f,elbow,.071f,.065f,coat,13,13,.056f);
   g.ell(elbow,{.065f,.065f,.065f},coat,12);
   g.curve(elbow,elbow+z*.086f,hand-Y*.067f,hand,.066f,.047f,coat,11,11,.057f);
   g.ell(hand,{.032f,.045f,.031f},skin);
  }
  umbrella(pt(.111f,1.833f,.084f)+X*(.017f*sin(sec*1.047f)),{.065f,-1,.161f},.178f);
 }
};

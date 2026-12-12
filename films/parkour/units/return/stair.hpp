#pragma once
// Smooth eased change of grade at the top and bottom of each flight.
inline float ramp(float x,float width){return x<-width?0:x>width?x:sq(x+width)/(4*width);}
inline float grade(float z){return (ramp(z-G[11],.165f)-ramp(z-G[12],.20f))*G[13]/(G[12]-G[11]);}
inline C plaster(float v,float warmth=1){return C(v+3.4f*warmth,v+.5f*warmth,v-8*warmth);}
struct Stair:Draw {
 using Draw::Draw;
 void shell() {
  float xr=G[14],zb=G[16],th=G[17],j=G[24],front=G[25];
  // Limestone wall at the landing. The bands darken immediately underneath the return.
  rect({-3.7f,-1.9f,zb},{7.1f,0,0},{0,9.55f,0},60,70,[](V p,float u,float v){
   float shade=5*gate(1.7f,3.05f,p.y)-21*bell(p.y,1.33f,.49f)*bell(p.x,-.27f,1.38f)+7*bell(p.y,.43f,.82f)*bell(p.x,1.1f,.75f)-11*bell(p.y,-.57f,.16f)-8*gate(5,5.7f,p.y);
   C wall=C{139,132,115}+shade+V{1,2,5}*bell(p.x,-2,1);
   float aside=gate(-.9f,-1.64f,p.x)*gate(1.0f,2.54f,p.y);
   wall=mix(wall,C{136,139,132}+9*gate(2.8f,4.5f,p.y)-15*bell(p.y,2.9f,.36f),aside);
   wall=wall-8*bell(p.y,-.18f,.51f)*bell(p.x,-1.f,1.28f)-13*bell(p.y,1.36f,.24f)*bell(p.x,.64f,1.21f);
   return wall;
  });
  for(float x=-.63f;x<xr;x+=1.29f)
   for(float y=-1.f;y<5.f;y+=.5f)
    stroke({x,y,zb-.015f},{x,y+.5f,zb-.015f},{.0061f,0,0},{117,112,96});
  for(float y=th-3*1.31f;y<6.f;y+=1.31f)
   for(float x=(y>.8f?-.62f:-2.39f);x<xr-.06f;x+=.26f)
    stroke({x,y,zb-.018f},{min(x+.26f,xr),y,zb-.018f},{0,.005f,0},{123,115,99});
  auto wall=[](V p,float u,float v){
   float z=p.z,y=p.y;
   float h=grade(z)+G[5],falloff=bell(y,h-.07f,.52f);
   float a=gate(5.0f,0.25f,z),sun=gate(1.65f,-.7f,z);
   float q=11*a+2*sun-18*falloff+8*bell(z,6.4f,.86f)*bell(y,4.14f,.84f)-2*bell(y,G[23],.24f)-12*bell(y,5.4f,.8f)-31*bell(y,3.95f,.39f)*bell(z,.87f,.64f)+4*bell(z,3.15f,1.12f)-7*bell(y,4.93f,.52f)*bell(z,4.f,1.65f);
   return C{139,131,111}+q+C{3,4,11}*sun;
  };
  rect({xr,-.02f,j},{0,0,zb-j},{0,6.5f,0},55,58,wall);
  rect({xr,-.03f,-1.552f},{0,0,j+1.552f},{0,G[23]+.03f,0},15,22,wall);
  rect({front,-.04f,-1.56f},{0,0,1.56f+.255f},{0,2.96f,0},24,25,[](V p,float u,float v){
   return C{145,140,124}+(1-v)*6+13*gate(0,-1.9f,p.z)-12*bell(p.y,1,.42f)*bell(p.z,.1f,.55f);
  });
  // Joints in the warm wall panels follow two independent levels.
  for(float z:{j,2.305f,3.942f,5.486f}){
   for(float y=.03f;y<5.5f;y+=.18f){
    V p={xr-.012f,y,z};C albedo=wall(p,0,0);
    stroke(p,p+V{0,.18f,0},{0,0,.0045f},albedo-19);
    stroke(p+V{0,0,.008f},p+V{0,.18f,.008f},{0,0,.003f},albedo+5);
   }
  }
  for(int r=0;r<2;r++)for(float z=j;z<zb;z+=.093f){
   auto P=[&](float z){return V{xr-.012f,r?3.86f+.078f*(zb-z):3.19f-.054f*z,z};};
   V a=P(z),b=P(min(zb,z+.093f));C c=wall(a,0,0);
   stroke(a,b,{0,.0048f,0},c-22);
   stroke(a+V{0,.009f,0},b+V{0,.009f,0},{0,.0034f,0},c+6);
  }
  for(float z: {.24f,-.68f,-1.08f,-1.54f})
   stroke({front-.004f,0,z},{front-.004f,2.93f,z},{0,0,.0035f},{127,119,103});
  for(float y:{.024f,2.95f}){
   stroke({front-.004f,y,-1.54f},{front-.004f,y,.255f},{0,.004f,0},{121,114,98});

  }
  // Ceiling beyond the return flight and the notched soffit.
  rect({-3.95f,G[23],-1.565f},{7.35f,0,0},{0,0,1.565f+j},48,19,[](V p,float u,float v){
   return plaster(163-5*v-4*bell(p.x,G[25],.5f)+7*(1-u),.65f);
  });
  grid(30,26,[&](float u,float v){
   float z=j+v*5.6f, x=mix(-1.1f,front,u);
   float y=G[23]+.03f+ramp(v*5.6f-.60f,.26f)*.47f;
   float k=40*gate(.53f,1.75f,z)-6*gate(.7f,1.8f,z)*gate(.55f,.92f,u);
   k+=7*gate(2.72f,3.92f,z);
   k-=4*gate(356,378,t);
   return Vertex{{x,y,z},plaster(163-k+6*bell(x,1.9f,1),.85f+k*.029f)};
  });
  for(float xx:{front-.071f,front-.02f})
   for(int i=0;i<40;i++){
    auto lip=[&](float z){return V{xx,G[23]+.021f+ramp(z-j-.6f,.26f)*.49f,z};};
    stroke(lip(j+i*.08f),lip(j+(i+1)*.08f),{.003f,0,0},{141,137,123});
   }
  // Upper flight underside. The roll-over into a flat landing has a deep occlusion band.
 }
 void overhead() {
  // Contact shadow on the solid balustrade where the overhead return meets it.
  V a=cam.pixel({G[19],G[18]-.023f,G[21]}), b=cam.pixel({G[19],G[18]+G[22]*(G[21]-1.6f-.05f),1.6f});
  if(t<405)for(int y=max(0,int(a.y-248*s));y<min(h,int(a.y+28*s));y++){
   float dx=a.x+(y-a.y)*(b.x-a.x)/(b.y-a.y);float alpha=gate(a.y-230*s,a.y-161*s,y)*gate(a.y+7*s,a.y-12*s,y);
   for(int x=max(0,int(dx-15*s));x<min(w,int(dx+51*s));x++){
    float dist=(x-dx)/s;
    if(dist>-.02f){float shade=(39*bell(dist,2.5f,6.f)+15*bell(dist,2.f,14.f))*alpha;
       pix[y*w+x].c=pix[y*w+x].c-V{.96f,1,1.09f}*shade;}
   }
  }
  occ=255;overlay=true;
  auto underside=[](float x,float z) {
   float s=G[21]-z;
   return V{x,G[18]-.023f+G[22]*ramp(s-.05f,.19f),z};
  };
  grid(36,64,[&](float u,float v){
   float x=mix(G[20],G[19],u),z=G[21]+.05f-v*4.0f;
   z-=.087f*(gate(.07f,0,u)+gate(.94f,1,u))*gate(.1f,0,v);
   float k=2+6*gate(0,.8f,u)-7*gate(.8f,1,u)-17*gate(.38f,0,v*4)-10*gate(.25f,0,u)+6*gate(.3f,2.f,4*v);
   return Vertex{underside(x,z),C{152,152,145}+k+6*gate(357,385,t)-14*gate(.39f,.015f,v)-4*bell(u,.10f,.19f)+5*bell(u,.7f,.19f)*gate(.4f,1,v)-2*gate(.4f,.08f,v)};
  });
  for(float x:{G[20]+.115f,G[19]-.089f})
   for(int i=0;i<54;i++)
    stroke(underside(x,G[21]-.08f*i)+V{0,-.009f,0},underside(x,G[21]-.08f*(i+1))+V{0,-.009f,0},{.0036f,0,0},{135,132,124});
  occ=0;overlay=false;
 }
 void treads(){
  float x1=G[8]-G[9]*.5f+.005f;
  constexpr int N=13;
  float ht=G[13]/N,run=(G[12]-G[11])/(N-1);
  for(int i=0;i<N;i++){
   float z=G[11]+i*run+.012f,y=i*ht;
   float x0=G[6]-.018f+.217f*gate(1.55f,3.08f,z);
   auto stepShade=[&](V p,float u,float v){
     float occ=38*bell(x1,p.x,.24f)+22*bell(x0,p.x,.24f)+14*bell(v,0,.20f)+2*bell(v,1,.12f);
     occ+=6.f*(1-v)+4+12*gate(7.f,12.75f,i);
     return plaster(178-17*gate(0,N,i)-occ+2*noise(i*3+p.x*4,v),1.26f+.034f*i);
   };
   rect({x0,y,z},{x1-x0,0,0},{0,ht,0},18,5,stepShade);
   rect({x0,y+ht,z},{x1-x0,0,0},{0,0,run+.0006f},18,6,[&](V p,float u,float v){
     return stepShade(p,u,v)-C{13,14,16}-(v*v)*9+5*gate(.2f,0,v);
   });
   stroke({x0,y+ht,z-.001f},{x1,y+ht,z-.001f},{0,.002f,0},plaster(171-1.5f*i));
  }
  xz(G[13],-.08f,G[12],x1+.1f,G[16]-.2f,plaster(157));
  // Lower landing seen through the double-height well on the way out.
  rect({-2.25f,-1.88f,4.58f},{4.31f,0,0},{0,1.391f,0},28,8,[](V p,float a,float b){
   return C{138,138,131}-11*gate(.73f,1.f,b)+5*a;
  });
  rect({-2.25f,-.49f,4.58f},{4.31f,0,0},{0,0,.32f},30,4,[](V p,float a,float b){
   return plaster(157-10*b+4*a,1.1f);
  });
  rect({-2.25f,-.78f,4.91f},{4.31f,0,0},{0,0,1.89f},20,7,[](V p,float a,float b){return plaster(124-12*b);});
  // Return landing, with the upper and lower bands wrapping round the bend.
  for(int k=0;k<2;k++){
   float z=4.82f+k*.053f,y=G[13]+(k?G[5]:G[7])-.193f;
   rect({-.23f,G[13]-.018f,z},{1.792f,0,0},{0,y-G[13]+.018f,0},30,8,[&](V p,float u,float v){
    return plaster(137+5*gate(.1f,1,v)-2*bell(u,.98f,.077f),1.04f);
   });
  }
 }
 void rail(int side){
  // Main return spine, outer rail and the near lower run. Two offset ribbons are joined at the nose.
  float mid=side>0?G[8]:side<0?G[15]-.16f:0.f;
  float width=side?G[9]*.5f:G[6],offset=side?G[10]:0;
  float noseRadius=side?.115f:.09f;
  for(int tier=0;tier<2;tier++){
   float h=tier?G[5]:G[7], rad=tier?.051f:noseRadius;
   float w=width-(tier?(side?.053f:width-G[4]):0), z0=offset+(tier?G[36]:0);
   float left=mid-w,right=mid+w;
   auto top=[&](float z,float d) {
    if(side<0)return h-grade(z+.09f);
    if(side==0&&!tier&&d<0)return h-grade(z-.045f);
    if(side==0&&tier&&d<0)return h-.084f*ramp(z-.19f,.08f)+1.12f*grade(z);
    return h+grade(z)-(side>0?.193f*gate(2.18f,3.53f,z):0.f);
   };
   auto base=[&](float z,float d){
    if(tier)return side==0&&d<0?max(0.f,G[7]-grade(z)):top(z,d)-.205f;
    if(side<0)return -grade(z);
    return side>0?max(-.01f,grade(z)-.114f):min(grade(z),.03f)-grade(z)*.93f;
   };
   auto facing=[&](float angle,float y,float a,float z=0.f){
    float bright=1-gate(.06f,1.52f,abs(angle));
    float lower=12*gate(.16f,.0f,y);
    float shine=gate(.32f,.84f,bright);
    return mix(C{151,151,144},C{173,182,181},shine)-(side>0?8.f:0.f)+gate(.2f,1.f,a)*2-lower+2*bell(abs(angle),.62f,.26f)-5*bell(y,G[7],.09f)*(tier?1:0);
   };
   auto point=[&](float t,float a){
    float r=rad; float al=0,x=mix(left+r,right-r,med((t-.20f)/.6f,0,1));
    if(t<.2f)al=(t/.2f-1)*PI*.5f;
    if(t>.8f)al=((t-.8f)/.2f)*PI*.5f;
    x+=sinf(al)*r; float z=z0+r*(1-cosf(al));
    float y=mix(tier?G[7]-.012f:0.f,h,a);
    return Vertex{{x,y,z},facing(al,y,a)};
   };
   grid(40,12,[&](float u,float a){return point(u,a);});
   grid(40,3,[&](float u,float v){
    V p=point(u,1).p;p.z=mix(p.z,z0+rad,v);
    return Vertex{p,plaster((side?170.f:151.f)-6*v,1)};
   });
   for(int dir:{-1,1}){
    if(side>0&&dir>0)continue;
    float x=dir<0?left:right;
    float end=side==0?G[12]+.12f:side>0?4.595f:G[12]+1.54f;
    if(!side&&dir<0&&tier)end=.435f;
    if(!side&&dir>0&&!tier)end=1.31f;
    auto pos=[&](float z,float a){
     float xx=x;
     if(side==0&&tier&&dir==-1)xx+=gate(.12f,.40f,z)*.144f;
     if(side==0&&tier&&dir==1)xx+=gate(.15f,.52f,z)*(G[46]-G[4]+.022f);
     if(side>0&&dir<0)xx-=gate(G[11],G[12],z)*.075f;
     return V{xx,mix(base(z,dir),top(z,dir),a),z};
    };
    auto diffuse=[&](float z,float a){
     float warm=gate(.22f,3.25f,z);
     float ao=side>0?13*bell(a,0,.22f)+5*bell(a,1,.09f):5*bell(a,0,.16f);
     C c=side>0?mix(C{153,154,148},C{145,141,129},warm):mix(C{150,151,145},C{147,146,138},warm);
     c+=2*a-ao+2*bell(z,1.85f,1.2f)-8*bell(z,.31f,.14f)*a;
     if(tier)c+=C(2)+3*gate(.3f,.95f,a);
     if(side==0&&tier)c=c-5*bell(z,.28f,.19f);
     return c;
    };
    grid(75,12,[&](float u,float a){
     float z=mix(z0+rad,end,u);
     return Vertex{pos(z,a),diffuse(z,a)};
    });
    grid(75,4,[&](float u,float a){
     float z=mix(z0+rad,end,u);
     V p=pos(z,1);float w=side? (tier?.13f:.096f) : (tier?.086f:.085f);
     p.x-=dir*a*w;
     return Vertex{p,side==0&&tier?plaster(175+3*gate(0,.5f,a)-5*gate(.6f,0,z)-9*gate(1.2f,2.8f,z),1.15f):diffuse(z,1)+7-5*a};
    });
    if(side>0){
     // Both standing faces and their narrow copings continue around the
     // quarter-round of the return instead of ending in a square seam.
     float r=.225f+.053f*tier;
     auto turn=[&](float u,float a,float lip){
      V p=pos(end,a);float th=PI*.5f*u;
      p.x+=(r+lip)*cosf(th)-r;p.z+=(r+lip)*sinf(th);
      C c=mix(diffuse(end,a),plaster(139+4*a,1.04f),gate(0,1,u));
      if(lip>0)c+=5;
      return Vertex{p,c};
     };
     grid(24,12,[&](float u,float a){return turn(u,a,0);});
     grid(24,4,[&](float u,float a){return turn(u,1,a*.072f);});
    }
    for(float z: {z0+rad+.064f})if(z<end){
     V a=pos(z,0),b=pos(z,1);a.x+=dir*.002f;b.x+=dir*.002f;
     stroke(a,b,{0,0,.0024f},diffuse(z,.5f)-10);
    }
   }
   // Solid nose before the handrail splits into separate strips.
   grid(26,12,[&](float u,float v){
    float z=mix(z0+rad,G[11]-.11f,v);
    float x=mix(left,right,u);
    if(!side&&tier)x=mix(x, (u-.25f)*.11f,gate(z0+rad,G[11]-.1101f,z));
    if(!side&&!tier)x=mix(x,(u-.26f)*.27f,gate(z0+rad,G[11]-.1101f,z));
    return Vertex{{x,h,z},plaster((tier?(side?168.f:156.f):158.f)-13*gate(.2f,1,v),1.0f)};
   });
  }
  if(side>0){
   // The smooth plaster stringer sits just in front of the cut tread ends.
   // Give its sloping edge precedence over the step intersections.
   overlay=true;
   grid(92,10,[&](float u,float a){
    float z=mix(.422f,3.407f,u);
    float x=1.773f+.071f*gate(1.55f,.47f,z)+.009f*u;
    float y=grade(z)+.255f*a-.004f;
    float warm=gate(.22f,3.25f,z);
    C c=mix(C{153,154,148},C{145,141,129},warm);
    c+=2*bell(z,1.85f,1.2f)-9*bell(a,0,.48f)-14*bell(a,0,.066f)-1*warm;
    return Vertex{{x,y,z},c};
   });
   overlay=false;
  }
  if(!side){
   // Inner spine, the descending return's underside and flush seam at the overhead flight.
   grid(65,30,[&](float u,float v){
    float z=.13f+u*(G[21]-.13f);
    float x=mix(-G[4],.0f,gate(.15f,.53f,z));
    float ytop=G[5]+grade(z);
    float b=G[18]-.025f+.76f*(z-G[21]);
    x+=G[19]*gate(.55f,2.46f,z)*gate(1.93f,.06f,ytop-G[18]+.38f)*(1-v);
    x+=G[19]*gate(1.47f,2.84f,z)*gate(0.f,.8f,ytop-G[18]+.38f)*(1-v);
    x=min(G[19],x);
    float y=mix(b,ytop,v), seam=G[18]+G[22]*ramp(G[21]-z-.02f,.19f);
    float d=4*gate(.2f,.8f,v)+3*gate(1,2,z)+3*gate(.2f,.5f,z)-7*bell(z,.16f,.19f)-5*bell(ytop-y,.12f,.19f);
    return Vertex{{x,y,z},C{143,143,137}+d-22*bell(y,seam,.19f)-5*gate(.1f,1.7f,y)-6*gate(.73f,1.7f,z)};
   });
  }
 }
 void floor(){
  // Reflection is deliberately broad on the warm, lightly satin-finished terrazzo.
  rect({-4.1f,-.012f,-1.72f},{7.3f,0,0},{0,0,2.26f},108,50,[&](V p,float a,float b){
   float x=p.x,z=p.z;float ao=0,glow=0;
   for(int i:{-1,0,1}){
    float dx=max(0.f,abs(x-i*2.27f)-(i?.35f:.18f)),dz=min(0.f,z-.02f);
    float r=sqrtf(dx*dx+dz*dz);
    ao+=23*bell(r,0,.034f)+10*bell(r,0,.19f);
    glow+=7*bell(dx,0,.27f)*bell(z,-.48f,.36f);
   }
   return C{153,155,148}-ao+glow+3*gate(.5f,-1.6f,z)-6*bell(x,G[25],.18f);
  });
  stroke({-4,0,-.57f},{2.62f,0,-.57f},{0,0,.0033f},{136,134,127});
  stroke({-1.05f,0,-1.81f},{-1.05f,0,.3f},{.0032f,0,0},{135,133,126});
  xz(-1.901f,-3.1f,.52f,2.f,6.81f,plaster(152));
 }
};

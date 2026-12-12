#pragma once
#include "writing.h"

struct Night:Stall{
 struct Fixture{V p;V c;float radius;};
 vector<Fixture> signs;
 void bulb(V p,V radiance,float d){
   signs.push_back({p,radiance,d});
   ball(p,V(d),mat({GLOW,radiance}),10,6);
 }
 void life(){
  Random r(411);
  int wall=mat({WALL,color(0x243639)}),rip=mat({METAL,color(0x365353)}),rub=mat({PIPE,color(0x242728)});
  int brass=mat({METAL,color(0xa87145)});
  int ivory=mat({WALL,color(0x847652)}),cer=mat({ENAMEL,color(0x767567)});
  int glass=mat({PANE,V(.012f,.037f,.041f)}),blood=mat({ENAMEL,color(0x9f2015)});
  int gold=mat({GLOW,V(1.39f,.251f,.022f)}),pale=mat({GLOW,V(.77f,1.86f,1.43f)});
  int cold=mat({GLOW,V(1.7f,3.2f,3.61f)}),scar=mat({GLOW,V(6.1f,.449f,.106f)});
  // Fold-up canvas ends and a second, narrower arcade across the street.
  for(int i=0;i<6;i++){
   float z=4.2f+i*2.27f,x=3.42f+r(-.6f,.41f);
   int canvas=mat({WALL,lerp(color(0x416260),color(0xa64638),r()),r()});
   box(V(x+.51f,1.19f,z),.85f,2.36f,2.11f,wall);
   float top=r(1.84f,2.64f);
   block(V(x-.235f,top+.155f,z),V(.46f,.14f,0),Y*.033f,Z*1.16f,canvas);
   box(V(x-.69f,top-.113f,z),.047f,.237f,2.31f,canvas);
   for(int k=0;k<7;k++)box(V(x-.704f,top-.121f,z+1.12f-k*.34f),.039f,.219f,.044f,ivory);
   rod(V(x-.57f,top-.195f,z-.88f),V(x-.57f,top-.195f,z+.99f),.027f,i%3?cold:gold);
   for(int k=0;k<5;k++){
    float zz=z-.79f+k*.39f;
    box(V(x+.084f,1.086f,zz),.048f,1.93f,.375f,k%2?glass:rub);
    box(V(x+.006f,1.27f,zz),.06f,.035f,.424f,rip);
    box(V(x+.006f,1.27f,zz+.181f),.06f,1.82f,.019f,rip);
    for(int j=0;j<3;j++){
     V p(x-.121f,.73f+.192f*j,zz+r(-.06f,.1f));
     box(p,.261f,.172f,.35f,k%3?spice:blue);
    }
   }
   V post(x-.64f,0,z-1.015f);
   pipe(post,post+Y*top,.029f,.024f,rip,8);
   if(i!=0&&i!=3){
    int p=i%2?scar:gold;
    V a(x-.648f,2.564f,z-.921f);box(a,.433f,1.75f,.125f,blood);
    box(a-Z*.064f,.399f,1.704f,.012f,p);
    // 生果, picked out in red on a sun-faded light box.
    V face=a-Z*.082f;
    auto marker=[&](float x,float y,float x1,float y1){rod(face+X*x+Y*y,face+X*x1+Y*y1,.0175f,blood,7);};
    marker(-.052f,.65f,-.137f,.449f);marker(-.102f,.55f,.123f,.565f);
    marker(.006f,.694f,-.003f,.155f);marker(-.121f,.365f,.133f,.374f);marker(-.152f,.154f,.154f,.154f);
    marker(-.113f,-.044f,-.109f,-.314f);marker(.113f,-.043f,.11f,-.316f);
    marker(-.113f,-.046f,.113f,-.048f);marker(-.113f,-.181f,.113f,-.181f);
    marker(-.113f,-.311f,.113f,-.311f);marker(-.158f,-.418f,.159f,-.417f);
    marker(.001f,-.046f,.001f,-.682f);marker(.001f,-.414f,-.156f,-.65f);
    marker(.001f,-.414f,.156f,-.65f);
   }
  }
  // Narrow end of the lane. Large windows are occluded by tar roofs, guard rails,
  // drink coolers, lit signs and a van parked across the alley.
  for(int i=0;i<6;i++){
   float z=11.8f+r(-1.f,1.9f);
   V p(-1.05f+.996f*i,0,z);int k=i%2?rip:wall;
   box(p+Y*1.208f,1.223f,2.42f,1.263f,k);
   box(p+Y*2.55f-Z*.12f,1.33f,.174f,1.48f,black);
   for(int j=0;j<4;j++){
    V c=p+Y*(.94f+.32f*j)-Z*.667f;
    int m=mat({PANE,r()<.5f?V(.093f,.203f,.21f)*r(.14f,3.f):V(.339f,.146f,.045f)*r(.26f,2.3f),r()});
    box(c,.86f,.291f,.08f,m);box(c+X*.1f-Z*.061f,.043f,.32f,.011f,wall);
   }
   rod(p+V(-.47f,2.24f,-.788f),p+V(.44f,2.213f,-.788f),.025f,i%2?pale:gold);
   for(int j=0;j<7;j++){
    V a=p+V(r(-.41f,.41f),r(.33f,2.1f),-.906f);float q=r(.013f,.059f);
    V c=r()<.49f?V(2.66f,1.05f,.23f):V(.41f,1.82f,1.873f);
    bulb(a,c*r(.75f,3.71f),q);
   }
  }
  for(int i=0;i<14;i++){
   float z=r(5.8f,13.2f),y=r(2.81f,4.76f);
   V a(-.89f,y,z);
   cable(a,V(4.27f,y+r(-.6f,.54f),z+r(-1.9f,1.5f)),Y*r(-.72f,-.17f),r(.006f,.023f),rub,14);
  }
  for(int j=0;j<6;j++){
   V o(1.48f+.325f*j,3.66f+.117f*sinf(j),14.531f);
   rod(o-Y*1.57f,o+Y*.93f,.025f,wire);
   for(int i=0;i<12;i++)box(o+Y*(.188f*i-1.51f),.323f,.013f,.016f,black);
  }
  for(int i=0;i<9;i++){
   float z=r(5.2f,9.8f);V base(r(2.06f,3.11f),.145f,z);
   int m=i%2?blue:crate;
   box(base,.39f,.292f,.534f,m);
   for(int k=0;k<7;k++)box(base-X*.192f+Z*(.065f*k-.208f),.033f,.286f,.029f,moss);
   if(i%2==0)box(base+Y*.32f+Z*.042f,.396f,.29f,.518f,m);
  }
  // Rails, diagonal wall braces, hanging shopping bags and a scuffed enamel scale.
  for(int j=0;j<4;j++){
   V a(-.831f,2.172f,-.66f+j*1.588f);
   rod(a,a-Z*.6f-Y*.71f,.013f,rip);
   cable(a+Z*.71f,a+Z*1.39f-Y*.31f,Y*-.405f,.004f,cord);
   box(a-Y*.139f+Z*.682f,.042f,.221f,.324f,cer);
   if(j==1||j==3)for(int i=0;i<7;i++){
    float len=r(.124f,.301f);
    V b=a+Z*(.531f+i*.078f)+X*r(-.02f,.043f);
    cable(b,b-Y*.2f,X*.024f,.004f,wire);
    int m=mat({BAG,i%4==0?color(0xcc6b36):color(0xa79b75),r()});
    surface(12,8,m,[&](float u,float v){
     float w=.038f*powf(max(0.f,sinf(PI*v)),.48f)*(.71f+v)+.009f;
     return b-Y*(.186f+len*v)+pol(u*TAU)*w*(1+.12f*sinf(5*u*TAU+v*4));
    });
   }
   if(j!=2)continue;
   V c(-.687f,1.661f,1.137f);
   rod(c,c+Y*.81f,.004f,brass);
   pipe(c-X*.083f,c+X*.046f,.148f,.151f,paint,42,true);
   pipe(c+X*.046f,c+X*.051f,.141f,.139f,white,42,true);
   for(int i=0;i<36;i++){
    V n(0,sinf(TAU*i/36),cosf(TAU*i/36));
    rod(c+X*.052f+n*.116f,c+X*.052f+n*.132f,.002f,cord);
   }
   rod(c+X*.053f,c+X*.054f+Y*.091f+Z*.045f,.0046f,paint);
   for(int k=0;k<3;k++){
    V n=pol(TAU*k/3)*.178f;
    rod(c-Y*.147f,c-Y*.351f+n,.0026f,brass);
   }
   pipe(c-Y*.411f,c-Y*.354f,.12f,.179f,clip,28,true);
  }
  // Some cool points of light at the wet stall mouth.
  for(int i=0;i<6;i++){
   V a(.43f,1.989f,2.55f+1.66f*i);
   bulb(a,V(.79f,1.39f,1.74f)*r(.7f,2.f),r(.013f,.038f));
  }
 }
 void runoff(float time){
   // The last drop to let go of the wet paper hits the orange at t=.873.
   // It spreads on impact, then creeps down the dimpled skin.
   constexpr float meet=.873f,duration=5.75f;
   V from=card(.321f,.998f,.0018f);
   V topDir=unit(V(-.086f,.976f,-.217f));
   auto hit=peelAt(topDir);
   V land=hit.first+hit.second*.0012f;
   float flight=sqrtf(max(.002f,2.f*(from.y-land.y)/9.81f));
   float elapsed=(time-meet)*duration;
   if(elapsed<0){
     float grow=ss(.50f,.844f,time),d=.00028f+grow*.00218f;
     float progress=cl(1.f+elapsed/flight);
     V place=lerp(from,land,progress);
     place.y=lerp(from.y,land.y,progress*progress)-d*(1-progress);
     ball(place,V(d*.93f,d*(1.14f+.86f*progress),d*.92f),drop,13,9);
     return;
   }
   float q=ss(.0f,.79f,elapsed);
   V roll=V(.061f*q,0,-.871f*q);
   auto contact=peelAt(topDir+roll);
   V n=contact.second;
   V x=unit(cross(n,unit(V(.423f,0,-.656f)))),y=unit(cross(n,x));
   int mm=mat({DEW,mats[patch.material].c,.1f,.0031f});mats[mm].skin=n;
   float pulse=expf(-elapsed*21.f);
   bead({contact.first,n,x,y,.00281f+.00127f*pulse,mm},.18f*(1-q)+.073f*sinf(elapsed*19.f)*expf(-elapsed*5.f));
   for(int i=0;i<4;i++){
    V tangent=x*cosf(i*1.57f)+y*sinf(i*1.57f);float dt=.064f+.012f*i;
    if(elapsed<dt){
      V p=land+tangent*(elapsed*.151f)+Y*(4.905f*elapsed*(dt-elapsed));
      ball(p,V(.00049f+.00009f*(i%2)),drop,7,5);
    }
   }
 }
 void seller(float f){
  if(picked.r<=0)return;
  // The camera just catches the seller's sleeve and hand in the left margin.
  // Grasp, lift clear of the mound, then draw the apple towards the counter.
  float sec=f*137.f/24.f;
  float clasp=ss(-.07f,.36f,sec),lift=ss(.32f,.98f,sec),draw=ss(.61f,1.72f,sec),settle=ss(1.23f,1.94f,sec);
  float shift=ss(.44f,1.63f,sec),reach=1.f-shift;
  V apple=picked.q+V(-.185f*draw,.099f*lift-.078f*settle,-.282f*draw);
  float turn=.34f+.17f*sin(3.41f*sec)-.31f*draw;
  V fore=pol(turn),side=cross(fore,Y);
  V up=unit(Y-fore*(.26f*lift)+side*(.16f*draw));
  Random pip(69203);
  citrus(apple,unit(picked.axis+fore*(.53f*draw)-side*.24f*lift),picked.r,picked.spin,picked.sat,2,pip,1,false);
  int sleeve=mat({CANVAS,color(0x677a70),.51f}),fold=mat({CANVAS,color(0x819084),.72f});
  int apron=mat({CANVAS,color(0x244649),.37f}),stripe=mat({CANVAS,color(0x344640),.78f});
  int skin=mat({MATTE,color(0xb17c58),.092f}),pads=mat({MATTE,color(0xad694f),.13f});
  int pearl=mat({MATTE,color(0xce9579),.18f});
  V chest(-1.062f+.043f*reach,1.22f,.043f+.021f*reach);
  oval(chest,X*.142f,Z*.224f,Y*.318f,sleeve,25,18);
  oval(chest+X*.071f-Y*.057f,X*.103f,Z*.212f,Y*.278f,apron,22,16);
  V shoulder=chest+V(.012f,.258f-.028f*reach,.165f);
  V base=apple+up*(.0017f+.010f*(1-clasp));
  V wrist=base-fore*.107f+up*(picked.r+.02f);
  // Fixed bone lengths and a pole vector keep the elbow below the wrist.
  V arm=wrist-shoulder,dir=unit(arm),pole=V(-.24f,-.42f,-1.f);
  float span=max(.008f,length(arm));
  float along=(sq(.275f)-sq(.277f)+sq(span))/(2*span);
  V elbow=shoulder+dir*along+unit(pole-dir*dot(pole,dir))*sqrtf(max(0.f,sq(.275f)-sq(along)));
  V upperDir=unit(elbow-shoulder),lowerDir=unit(wrist-elbow);
  V right=unit(cross(upperDir,X)),back=cross(upperDir,right);
  auto cloth=[&](float u,float v){
   float a=u*TAU;
   float width=.063f+.027f*ss(.91f,.14f,v)+.005f*sinf(a*7.f+4.19f*v)+.004f*sinf(36*v+3*cosf(a));
   return lerp(shoulder,elbow,v*.91f)+(back*cosf(a)+right*sinf(a))*width;
  };
  surface(32,17,sleeve,cloth);
  oval(shoulder,X*.084f,Y*.085f,Z*.087f,sleeve,17,12);
  for(int j=0;j<5;j++){
   float a=.764f+j*.041f;
   surface(32,2,j==1?stripe:fold,[&](float u,float v){
    float k=a+.042f*v;
    V axis=lerp(shoulder,elbow,k*.91f);
    return axis+(cloth(u,k)-axis)*(1.027f+.026f*sinf(PI*v));
   });
  }
  pipe(shoulder+upperDir*.188f,elbow,.053f,.043f,skin,16,true);
  ball(elbow,V(.044f,.047f,.042f),skin,14,9);
  surface(22,13,skin,[&](float u,float v){
   V ex=unit(cross(lowerDir,side)),ez=cross(ex,lowerDir);
   float radius=.042f-.018f*v+.005f*sinf(TAU*v-.53f);
   return lerp(elbow,wrist,v)+(ex*cosf(u*TAU)*.91f+ez*sinf(u*TAU))*radius;
  });
  // Long work shirt pushed back a little from the wrist. The cuff gathers
  // around the forearm rather than ending in a hard elbow-to-palm join.
  V outer=unit(cross(lowerDir,side)),spanwise=cross(outer,lowerDir);
  auto cuff=[&](float u,float v){
   float a=TAU*u;
   float rad=.061f-.021f*v+.0034f*sinf(a*6.f+1.87f*v)+.003f*sinf(33.f*v+3.7f*cosf(a));
   V d=outer*cosf(a)+spanwise*sinf(a);
   return lerp(elbow,wrist,.789f*v)+d*rad;
  };
  surface(25,22,sleeve,cuff);
  surface(25,5,fold,[&](float u,float v){
   float a=.846f+v*.168f;V b=lerp(elbow,wrist,.789f*a);
   return b+(cuff(u,a)-b)*(1.09f+.022f*sin(PI*v));
  });
  V edge=lerp(elbow,wrist,.799f);
  pipe(edge,edge+lowerDir*.002f,.043f,.041f,stripe,18,true);
  V palm=base-fore*.051f+up*(picked.r+.009f);
  oval(lerp(wrist,palm,.27f),fore*.041f,side*.033f,up*.023f,skin,17,10);
  oval(palm,fore*.062f,side*.044f,up*.026f,skin,19,11);
  oval(palm-side*.024f-up*.011f,fore*.033f,side*.022f,up*.023f,skin,15,9);
  auto knuckle=[&](V a,V b,V c,V tip,float d){
   pipe(a,b,d*1.16f,d,skin,9,true);
   ball(b,V(d*1.035f),skin,9,6);
   pipe(b,c,d,d*.86f,skin,9,true);
   ball(c,V(d*.89f),pads,9,6);
   pipe(c,tip,d*.87f,d*.67f,pads,9,true);
   ball(tip,V(d*.691f),pads,9,6);
   V axis=unit(tip-c),across=unit(cross(axis,fore));
   V n=unit(cross(across,axis));
   if(n.x<0)n=-n;
   oval(lerp(c,tip,.73f)+n*(d*.72f),axis*.0068f,across*(d*.52f),n*.0009f,pearl,8,5);
  };
  for(int i=0;i<4;i++){
   float z=-.026f+i*.018f,off=i==3?.80f:i==0?.95f:1.f;
   float r=sqrtf(max(.00019f,sq(picked.r+.0079f)-sq(z)));
   V b=base+side*z;
   knuckle(b-fore*.026f+up*(r+.0065f),b+fore*(.011f*off)+up*r,
           b+fore*(r*.816f)+up*(r*.69f),b+fore*(r+.014f*(1-clasp))+up*(.006f+(1-off)*.046f),.0093f*off);
  }
  knuckle(palm-side*.022f,base-fore*.042f-side*.034f+up*.023f,
          base-fore*.019f-side*(picked.r+.004f)+up*.019f,base+fore*.004f-side*(picked.r+.008f)+up*.004f,.0122f);
 }
 void woman(float f){
  float seconds=(137.f/24.f)*f,beat=seconds*4.63f+.6f+.086f*sinf(seconds*2.53f);
  float stride=.212f,step=sinf(beat),rock=.017f*sinf(beat+.84f);
  float support=.0125f*cosf(2*beat-.26f)+.0032f*sinf(beat);
  V pos(1.381f+.296f*sin(2.88f*f)+rock,support,1.31f+3.74f*f+.014f*sinf(beat*2-.37f));
  int cloth=mat({RAINCOAT,color(0x254843),.6f}),coatdark=mat({RAINCOAT,color(0x172e2d),.21f});
  int sole=mat({PIPE,color(0x15191c)}),stocking=mat({MATTE,color(0x293739)}),skin=mat({MATTE,color(0xaa7659)});
  int silver=mat({SILVER,color(0x9fa09b)});
  // Legs and shoe uppers, born at the hip, with a bent leading knee.
  for(float side:{-1.f,1.f}){
   V leg=pos+X*(.081f*side);
   float push=side*step,up=max(.0f,side*cosf(beat));
   V foot=leg+Z*(stride*push)+Y*(.051f+up*.067f);
   V knee=leg+Y*.426f+Z*(.094f*push+.063f*up);
   V hip=leg+Y*.78f;
   pipe(hip,knee,.084f,.053f,coatdark,11,true);
   pipe(knee,foot,.058f,.032f,stocking,11,true);
   oval(foot+Z*.049f,X*.049f,Y*.051f,Z*.114f,sole,14,9);
   oval(foot+Z*.051f-Y*.033f,X*.053f,Y*.017f,Z*.114f,black,14,7);
  }
  V shoulder=pos+V(.012f*sinf(beat-.35f),1.231f-.003f*step,.067f+.007f*cosf(beat));
  float twistTorso=.079f*sinf(beat-.31f);
  auto shell=[&](float u,float v){
   float a=u*TAU;
   float w=lerp(.235f,.158f,v)-.014f*sinf(PI*v)+.033f*ss(.67f,.91f,v)-.114f*ss(.93f,1.f,v);
   float d=lerp(.177f,.121f,v)+.019f*sinf(PI*v)-.054f*ss(.93f,1.f,v);
   float wave=.006f*sinf(7*a+2.6f*v+.3f*step)+.0043f*sinf(16*a-7.5f*v+sidePhase(v,f));
   wave+=.0063f*ss(.57f,.8f,v)*sinf(25.f*v+4.5f*cosf(a)+.53f*step);
   wave+=.0046f*ss(.29f,.64f,v)*cosf(17.f*a+4.f*sinf(v*4.6f-.21f*step));
   float hem=(1-v)*(1-v);
   float g=.24f*(1-v)*sinf(beat);
   float turn=a+twistTorso*(2*v-1);
   return pos+V((w+wave)*cosf(turn)+rock*v,.336f+.961f*v+.014f*sinf(5*a+step)*hem+.011f*v*step*cosf(a),(d+wave)*sinf(turn)+.047f*v+g*hem*cosf(a)+.024f*hem*sinf(3*a+beat));
  };
  surface(78,38,cloth,shell);
  // Raglan seams, folded storm flap and a waist tab pull against the
  // counter-rotation of the shoulders. The hem follows a fraction later.
  int piping=mat({RAINCOAT,color(0x304d45),.45f}),fastener=mat({METAL,color(0x5b5141)});
  auto flap=[&](float u,float v){
    float a=.511f+.477f*u;
    float edge=.709f+.077f*sq(2*u-1)+.014f*sinf(u*9.21f+.19f*step);
    float height=lerp(.946f,edge,v);
    return shell(a,height)+pol(a*TAU+twistTorso)*(.003f+.009f*v+.004f*v*step*(u-.63f));
  };
  surface(42,9,piping,flap);
  for(int i=0;i<34;i++)rod(flap(i/34.f,1),flap((i+1)/34.f,1),.00194f,coatdark,4);
  ball(flap(.5f,.94f)-Z*.002f,V(.0057f,.0057f,.0028f),fastener,8,6);
  // Thrown-back collar and the doubled, stitched cape of the rain coat.
  V collar=shoulder+V(-.008f,.039f,-.022f);
  auto lapel=[&](float u,float v){
    float a=TAU*u;
    float width=.211f-.093f*v+.019f*sinf(PI*v);
    float rad=.161f-.062f*v+.014f*sinf(PI*v);
    return collar+V(width*cosf(a+twistTorso)+.004f*sinf(3*a+step),-.081f+.134f*v+.012f*cosf(a*3.f)+.004f*cosf(5*a)+.009f*step*cosf(a),
      rad*sinf(a+twistTorso)+.005f*sinf(8*a)+.026f*v);
  };
  surface(52,11,cloth,lapel);
  for(float row:{.01f,.07f,.935f})for(int j=0;j<36;j++)rod(lapel(j/36.f,row),lapel((j+1)/36.f,row),row>.9f?.0023f:.0014f,coatdark,5);
  V wrist=shoulder+V(.161f+.007f*step,-.193f+.007f*sinf(2*beat-.7f),.202f+.016f*sinf(beat-.57f));V pole=wrist+Z*.013f;
  for(float side:{-1.f,1.f}){
   V upper=shoulder+V(.15f*side,.011f*step*side,.15f*twistTorso*side);
   V elbow=shoulder+V(.179f*side,-.223f,side<0?.053f*step-.031f:-.044f);
   V hand=side>0?wrist:shoulder+V(-.199f-.009f*cosf(beat),-.466f+.018f*sq(step),.134f*sinf(beat-.38f)+.046f);
   V shoulderTop=upper+Y*.067f-X*(side*.029f);
   auto sleeve=[&](float u,float v){
    float a=u*TAU;
    float progress=ss(.004f,.728f,v);
    V q=lerp(shoulderTop,elbow,progress);
    if(v>.632f)q=lerp(q,hand,ss(.632f,1.f,v));
    V axis=unit(lerp(upper-elbow,elbow-hand,ss(.509f,.756f,v)));
    V sideway=unit(cross(Z,axis));if(sideway.x<0)sideway=-sideway;
    V into=unit(cross(sideway,axis));
    float width=(.081f-.029f*v+.0043f*sinf(a*6+v*11)+.0042f*sinf(39*v+.42f*cosf(4*a)))*ss(-.038f,.24f,v);
    return q+sideway*(width*cosf(a))+into*(width*1.058f*sinf(a));
   };
   surface(23,32,cloth,sleeve);
   pipe(lerp(elbow,hand,.909f),hand,.051f,.049f,coatdark,15);
   ball(hand,V(.034f,.048f,.035f),skin);
  }
  V head=shoulder+V(-.022f-.009f*step,.155f-.004f*cosf(2*beat-.48f),.049f+.018f*ss(.03f,.32f,f));
  ball(head-Y*.074f,V(.095f,.104f,.108f),coatdark,18,12);
  oval(shoulder+V(-.005f,.036f,.006f),X*.144f,Y*.074f,Z*.13f,coatdark,22,12);
  // Curved nape and lock-by-lock sweep from the crown. Only the back of
  // the head is present and the lower layers tuck under the high collar.
  auto cut=[&](float a,float v,float lift){
    float turn=a+.215f*sinf(PI*v)-.113f*sq(v)+.028f*sinf(6*a+5*v);
    float t=(2.586f+.108f*sinf(3*a)+.112f*cosf(a-.69f))*v;
    float curl=.0061f*sinf(9*a+v*3.1f)+.0021f*cosf(23*a-2*v)+lift;
    float w=(.110f+curl)*sinf(t)+.004f*v;
    float y=.131f*cosf(t)-.013f*v+.008f*cosf(a+1.3f)*v+.003f*sinf(a*10.f+f)*v*v;
    float back=.002f-.011f*sinf(PI*v)+.029f*sq(v);
    return head+V(w*cosf(turn)+.012f*sinf(PI*v),y,(w+.005f)*sinf(turn)+back);
  };
  surface(72,28,silver,[&](float u,float v){return cut(TAU*u,v,0);});
  Random gr(11639);
  for(int j=0;j<157;j++){
   float a=gr(PI-.37f,TAU+.27f),drift=gr(-.13f,.11f),length=gr(.76f,1.075f),lift=gr(.001f,.0068f),width=gr(.003f,.017f);
   int lock=mat({SILVER,lerp(color(0x73736f),color(0xc6c1b6),gr()),gr()});
   surface(2,11,lock,[&](float u,float v){
     float span=width*(.37f+.63f*sinf(PI*v));
     float wind=ss(.55f,1.f,v)*(.013f*sinf(seconds*5.73f+7*a)+.024f*step);
     return cut(a+(2*u-1)*span+v*drift+wind,length*v,lift*(.52f+.61f*sinf(PI*v)));
   });
  }
  V top=pos+V(.021f+.035f*sinf(beat-.64f),1.802f+.009f*cosf(beat*2-.79f),.056f+.021f*sinf(beat-.75f));
  V axis=unit(top-pole),xx=unit(cross(axis,Z)),zz=cross(xx,axis);
  int shaft=mat({METAL,color(0x262524)});
  pipe(pole-Y*.113f,top+axis*.051f,.0061f,.0043f,shaft,10,true);
  pipe(top+axis*.004f,top+axis*.062f,.014f,.006f,black,10,true);
  pipe(pole-Y*.128f,pole+Y*.033f,.013f,.013f,darkwood,9,true);
  int seam=mat({UMBRELLA,color(0x6a201c),.40f,-1.f});
  float twist=.318f+.075f*sinf(2.174f*f)+.044f*sinf(beat-.82f);
  for(int k=0;k<8;k++){
   float a=TAU*k/8+twist;
   float dye=rhash(k,15071);
   int fabric=mat({UMBRELLA,lerp(color(0xab231b),color(0xc33424),dye),dye,float(k)});
   auto clothAt=[&](float u,float v){
    V d0=xx*cosf(a)+zz*sinf(a),d1=xx*cosf(a+PI/4)+zz*sinf(a+PI/4);
    V radial=lerp(d0,d1,u);
    float bow=4*u*(1-u);
    float dist=.52f*v*(1+bow*(.061f-.041f*v));
    float h=.251f*(1-sqrtf(max(.0001f,1-.939f*v*v)))+.051f*v-.023f*bow*v;
    float seam=min(u,1-u),flutter=sinf(10.6f*seconds+3.3f*k+7.1f*u);
    float pull=expf(-seam*7.f)*sinf(seam*49.f+v*4)*bow;
    float tension=.0036f*sin(7.f*v+2*u+5*k)*bow+.008f*pull;
    float sag=lerp(rhash(k,273),rhash((k+1)%8,273),u)-.5f;
    h+=v*v*(tension+.016f*sag-.0028f*flutter*bow*v+.003f*bow*sinf(14*u+4*k)*v);
    return top+radial*dist-axis*h;
   };
   surface(28,24,fabric,clothAt);
   for(int j=0;j<24;j++){
    V q=clothAt(0,j/24.f),a1=clothAt(0,(j+1)/24.f);
    rod(q,a1,.00143f,seam,5);rod(q-axis*.004f,a1-axis*.004f,.00213f,shaft,5);
    rod(clothAt(j/24.f,1),clothAt((j+1)/24.f,1),.00225f,seam,5);
   }
   Random water(3739+k*137);
   for(int j=0;j<37;j++){
    float u=water(.018f,.985f),v=water(.45f,1.f),r=water(.00055f,.00197f);
    V pos=clothAt(u,v);
    V normal=unit(cross(clothAt(u+.003f,v)-pos,clothAt(u,v+.003f)-pos));
    if(dot(normal,axis)<0)normal=-normal;
    ball(pos+normal*(r*.23f),V(r,r*.82f,r),drop,6,4);
   }
   if(k==5){
    surface(5,14,seam,[&](float u,float v){
     V root=clothAt(.62f+.069f*(u-.5f),.871f);
     float flick=.007f*sinf(seconds*5.1f);
     return root+unit(root-top+axis*.19f)*(.021f*v+.012f*sinf(PI*v))-axis*(.093f*v)+xx*(flick*v*v);
    });
   }
   rod(top-axis*.252f,clothAt(0,.532f)-axis*.005f,.00185f,shaft,5);
   V q=clothAt(0,1);pipe(q,q+unit(q-clothAt(0,.97f))*.009f,.0043f,.0037f,shaft,6,true);
   float release=fr(seconds*(1.04f+.87f*dye)+rhash(k,21));
   float bead=.0008f+ss(.05f,.96f,release)*.0024f;
   ball(q-Y*(.0035f+bead),V(bead,1.58f*bead,bead),drop,7,5);
  }
 }
 static float sidePhase(float v,float f){return sinf(v*6.3f+f*5.17f);}
};

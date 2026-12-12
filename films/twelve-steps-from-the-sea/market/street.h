#pragma once
#include "produce.h"
struct District:Market{
 // Geometric seam also used as the birth line for runoff. Time is in shots.
 static V valance(float z,float v,float time){
   float flutter=sinf(z*3.1f-time*8.2f)+.46f*sinf(z*13+time*2.7f);
   float rip=.104f*ss(.083f,0.f,fabsf(z-1.32f))+.085f*ss(.028f,.012f,fabsf(z-2.09f))+.17f*ss(.041f,.014f,fabsf(z-3.58f));
   float y=2.236f-.316f*v-.027f*sin(4.13f*z)-.028f*cosf(1.75f*z)+v*(.017f*sinf(12*z)+.007f*noise(Z*(z*51.f))+.011f*flutter+rip);
   float x=.646f+v*(.035f+.011f*sinf(11.6f*z+1.5f*v)+.012f*sinf(23*z+3*fabsf(v-.82f))+.009f*flutter);
   return V(x,y,z);
 }
 void lamp(V center,float scale,int index,float time){
  Random r(index+957);float phase=r(0,6.28f),s=scale;
  V anchor=center+Y*.686f;
  float phase2=4.12f*time+phase;
  V axis=unit(Y+V(.018f*sinf(phase2)+r(-.033f,.033f),0,.033f*cosf(.83f*phase2)+r(-.045f,.045f)));
  center=anchor-axis*.686f;
  V ux=unit(cross(axis,Z)),uz=cross(ux,axis);
  int m=mat({DOME,lerp(color(0xf12413),color(0xa40d0e),r()),r(),float(index)});
  int ring=mat({LIP,color(0x71120f),r(),float(index)}),carbon=mat({FITTING,color(0x231c16),r()}),porcelain=mat({FITTING,color(0x9b7450)});
  int g=mat({BULB,V(12.5f,8.07f,3.78f)*(.89f+.19f*rhash(index,41)),r()});
  auto at=[&](float h){return center+axis*(h*s);};
  auto turned=[&](float y0,float rad0,float y1,float rad1,int j){pipe(at(y0),at(y1),s*rad0,s*rad1,j,48,rad1<.065f);};
  cable(anchor+Y*.29f,at(.25f),V(.009f,0,.008f),.0046f,cord);
  turned(.238f,.010f,.294f,.006f,carbon);
  turned(.209f,.025f,.245f,.021f,carbon);
  turned(.165f,.026f,.21f,.026f,carbon);
  for(int i=0;i<6;i++)turned(.193f+.007f*i,.027f,.196f+.007f*i,.027f,black);
  turned(.108f,.027f,.173f,.026f,porcelain);
  turned(.074f,.018f,.113f,.022f,carbon);
  for(int i=0;i<4;i++)turned(.076f+.007f*i,.02f,.08f+.007f*i,.02f,nail);
  turned(.152f,.046f,.176f,.04f,ring);
  turned(.170f,.035f,.182f,.033f,carbon);
  // Old spun shades are rarely circular at the lip. Carry the two local
  // knocks through the skirt and rolled edge, including the trapped drops.
  auto buckling=[&](float a){
    return -.0084f*ss(.941f,.998f,cosf(a-3.97f-.63f*sinf(phase)))+
            .0042f*ss(.92f,1.f,cosf(a-5.18f-.52f*cosf(phase)))+.0018f*sinf(5*a+phase);
  };
  auto dome=[&](float u,float t){
    float a=TAU*u;float b=.032f+.148f*t;
    float cut=powf(.5f+.5f*cosf(a*32.f+.1f),3.f);
    b+=.0025f*cut*sinf(PI*t);
    float y=.17f-.114f*(.55f*t+.45f*t*t)+.0016f*cut*sinf(PI*t)+.00075f*sinf(6*a+phase)*t;
    float dent=buckling(a)*t*t;
    return center+s*(axis*(y-dent*.54f)+(ux*cosf(a)+uz*sinf(a))*(b+dent));
  };
  int sides=index==0?224:128;
  surface(sides,16,m,dome);
  auto edge=[&](float u,float v){
    float a=TAU*u,b=TAU*v;
    return dome(u,1)+s*((ux*cosf(a)+uz*sinf(a))*(.0008f+.0027f*cosf(b))+axis*(.0041f*sinf(b)-.0016f));
  };
  surface(sides,10,ring,edge);
  if(index>=-1&&index<=2){
   // Broken strips of exposed metal catch the side light. Give the nearest
   // fixture a short cloth sleeve at the strain relief and a cable tie.
   Random repair(index+1391);
   for(int i=0;i<22;i++){
    float a=repair(.465f,.992f),b=repair(.0017f,.019f);
    int worn=repair()<.46f?rusty:clip;
    for(int j=0;j<3;j++){
     float u=a+b*j/3;
     pipe(edge(u,.883f),edge(u+b/3,.883f),repair(.00037f,.0012f),repair(.00036f,.00117f),worn,4);
    }
   }
   if(index==0){
    int tape=mat({CANVAS,color(0x5f6153),.4f});
    turned(.232f,.023f,.255f,.019f,tape);
    for(int j=0;j<2;j++)turned(.231f+j*.014f,.023f-j*.002f,.235f+j*.014f,.023f-j*.002f,black);
    cable(at(.243f)-ux*.019f,at(.218f)-ux*.059f-uz*.018f,V(-.004f,.013f,0),.0021f,tape,6);
   }
  }
  turned(.158f,.053f,.161f,.051f,ring);
  turned(.059f,.020f,.077f,.0176f,g);
  oval(at(.0385f),ux*(s*.034f),uz*(s*.034f),axis*(s*.042f),g,32,22);
  lights.push_back(at(.039f));
  for(int k=0;k<17;k++){
   float a=r(0,TAU),d=r(.0008f,.00235f);
   V pos=edge(a/TAU,.75f);
   ball(pos,V(d,d*r(1.03f,1.68f),d),drop,6,4);
  }
 }
 void set(float time){
  Random r(96);
  for(int i=-1;i<8;i++){
   float z=.469f+1.445f*i+.091f*sinf(5.f*i);
   lamp(V(.138f+r(-.089f,.078f),1.550f+r(-.031f,.066f),z),r(1.01f,1.24f),i,time*6);
  }
  for(int i=0;i<2;i++)lamp(V(-1.002f,1.69f+r(-.037f,.145f),-.29f+3.15f*i),r(.78f,.94f),i+15,6*time);
  // Ducts and timbers disappear into an old concrete arcade.
  int wall=mat({WALL,color(0x394035)}),con=mat({WALL,color(0x938771)}),galv=mat({METAL,color(0x616a63)});
  int counter=mat({WOOD,color(0x785845)}),under=mat({CANVAS,color(0x182821)}),shutter=mat({METAL,color(0x43524d)});
  box(V(-.33f,.365f,2.74f),1.31f,.706f,9.3f,under);
  box(V(-.355f,.754f,2.74f),1.41f,.063f,9.3f,counter);
  box(V(-.59f,.885f,2.74f),.687f,.193f,9.3f,darkwood);
  box(V(-1.63f,1.38f,3.82f),.12f,3.25f,12.83f,wall);
  box(V(-.55f,2.61f,3.82f),2.25f,.14f,13.6f,wall);
  for(int i=-1;i<=5;i++){
   float z=1.64f*i+.05f;
   box(V(-1.49f,1.36f,z),.28f,2.85f,.116f,con);
   box(V(-1.425f,1.93f,z+.81f),.08f,1.18f,1.53f,shutter);
   for(int j=0;j<23;j++)box(V(-1.369f,1.46f+.047f*j,z+.81f),.035f,.011f,1.53f,wire);
   for(int j=0;j<5;j++){
    float y=1.22f+j*.246f;
    box(V(-1.25f,y,z+.827f),.44f,.027f,1.48f,darkwood);
    for(int k=0;k<9;k++){
     V p(-1.13f+r(-.094f,.064f),y+.103f,z+.152f+k*.153f);
     int c=mat({BAG,lerp(color(0x473427),color(0xb37542),r()),r()});
     float h=r(.061f,.114f);
     bool label=r()<.68f;
     Random stock(382149+i*948+j*103+k*21);
     if(stock()<.27f)continue;
     float lean=stock(-.1f,.17f);
     V sx=unit(X+Z*lean),sz=unit(Z-X*lean);
     p.y=y+.014f+.89f*h;
     block(p,sx*.072f,Y*(h*.89f),sz*stock(.056f,.074f),c);
     if(label){
      V sticker=p+sx*.073f+Y*stock(-.026f,.029f);
      int id=mat({STICKER,lerp(color(0x917e62),color(0xe9d4a8),stock()),stock()});
      panel(sticker,sz*stock(.018f,.048f),Y*stock(.011f,.031f)+sz*stock(-.009f,.008f),id);
     }
    }
   }
  }
  int tarpaulin=mat({AWNING,color(0xa84132)}),edge=mat({AWNING,color(0x9f5038),.7f,1.f});
  // Cantonese red-white-blue woven awning, stitched strips, patchy valance.
  auto edgepoint=[&](float u,float v){return valance(-2.f+u*12.8f,v,time);};
  surface(510,12,edge,edgepoint);
  surface(220,8,tarpaulin,[&](float u,float v){return edgepoint(u,0)-X*(v*2.45f)+Y*(v*.265f+.028f*sinf(u*360.f+v*5.f));});
  for(int j=0;j<9;j++){
   float z=j*1.615f-.98f;
   rod(V(.616f,2.187f,z),V(-1.68f,2.49f,z+.098f),.021f,galv);
   cable(V(.23f,2.28f,z),V(.26f,2.33f,z+1.62f),V(.035f,-r(.05f,.20f),.0f),.0068f,wire,16);
  }
  for(int i=0;i<4;i++)rod(V(-.157f-.18f*i,2.31f,-2),V(-.157f-.18f*i,2.29f,9),.021f,i%2?black:rusty);
  rod(V(.62f,2.194f,-2.25f),V(.62f,2.19f,10.85f),.024f,galv);
  for(int i=0;i<5;i++){
   float z=-.399f+2.735f*i;
   V p(.425f+r(-.045f,.035f),0,z);
   if(i==0)p.x=-.74f;
   V off(.026f,2.31f,-.022f);
   rod(p,p+off,.023f,galv,14);
   for(int k=0;k<18;k++){
    float t=(k/6)*.28f+.34f+r(-.025f,.025f);V h=p+off*t;
    pipe(h,h+Y*r(.006f,.018f),.026f,.026f,k%4?wire:rusty,14);
   }
   rod(p+Y*1.914f,p+Y*2.38f-X*.41f,.016f,rusty);
   if(i>0)for(int j=0;j<4;j++){
    V u=p+Y*1.76f+Z*.08f*j;
    cable(u,u+Z*r(.037f,.175f)-Y*r(.13f,.38f),X*.045f,.004f,cord);
   }
  }
  int neon=mat({GLOW,V(2.8f,3.86f,3.52f)}),yellow=mat({GLOW,V(4.7f,2.6f,1.1f)});
  for(int i=0;i<5;i++){
   V start(-1.138f,1.989f,1.846f*i-.242f);
   rod(start,start+Z*1.19f,.0213f,i%3==0?yellow:neon,10);
   box(start+Z*.598f+Y*.036f,.11f,.044f,1.3f,wall);
  }
  // Beyond the canopy, torpid pools of light under windows and shop doors.
  int road=mat({STREET,color(0x263d3a)}),dwall=mat({WALL,color(0x2b4446)}),frame=mat({METAL,color(0x213f41)});
  panel(V(1,-.035f,10),X*10,Z*20,road);
  box(V(1.3f,4.8f,17.73f),16,11,.5f,dwall);
  for(int j=0;j<10;j++){
   float z=j*2.21f+1.25f;
   box(V(4.22f,4.6f,z),.43f,10,2.19f,con);
   box(V(3.842f,1.46f,z),.36f,3.2f,.27f,frame);
   box(V(3.72f,2.89f,z+1.1f),.91f,.39f,2.19f,wall);
   for(int k=0;k<5;k++){
    V p(3.961f,1.176f,z+.315f+k*.39f);
    V c=r()<.4f?V(.66f,.39f,.147f):V(.114f,.259f,.26f);
    int m=mat({PANE,c*r(.12f,2.f),r()});
    box(p,.051f,2.29f,.362f,m);
    box(p+Y*.45f-X*.04f,.03f,.03f,.377f,frame);
   }
   for(int k=0;k<3;k++){
    V p(.13f+1.86f*k,1.8f,z);
    if(k==1&&j<5)continue;
    if(z<6.f&&k==0)continue;
    V c=r()<.5f?V(2.82f,1.11f,.24f):V(.7f,1.47f,1.53f);
    int glow=mat({GLOW,c*r(1.1f,4.7f)});
    ball(p+Y*r(-.5f,1.006f),V(r(.021f,.086f)),glow,9,6);
   }
   for(int k=0;k<7;k++){
    V c=r()<.57f?V(.69f,1.24f,1.08f):V(1.6f,.85f,.45f);
    int m=mat({PANE,c*r(.036f,.92f),r()});
    V pane(-2.95f+j*.97f,1.45f+k*1.818f,17.42f);
    box(pane,.697f,1.248f,.167f,m);
    if(k<3){
     Random tenant(1761+j*931+k);
     float rail=tenant(-.27f,.28f);
     box(pane+V(0,rail,-.095f),.692f,.051f,.038f,frame);
     if(tenant()<.62f)box(pane+V(tenant(-.13f,.22f),0,-.11f),.049f,1.23f,.035f,frame);
     if(tenant()<.49f){
      float height=tenant(.14f,.82f);
      int blind=mat({PANE,c*tenant(.025f,.23f),tenant()});
      box(pane+V(0,.628f-height*.5f,-.131f),.67f,height,.02f,blind);
     }
     if(tenant()<.37f){
      float side=tenant()<.5f?-1:1;
      box(pane+V(side*.293f,-.06f,-.176f),.119f,1.11f,.013f,dwall);
     }
     if(tenant()<.37f){
      V unit=pane+V(tenant(-.17f,.17f),-.537f,-.238f);
      box(unit,.403f,.286f,.34f,con);
      for(int k=0;k<5;k++)box(unit+V(0,k*.041f-.081f,-.174f),.344f,.018f,.013f,frame);
     }
    }
   }
  }
 }
};

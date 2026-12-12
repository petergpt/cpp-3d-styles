#pragma once
#include "space.hpp"

// Transmitted view across the atrium. Recesses on the opposite elevation use
// two additional depth planes for the warm jamb and shadowed glass behind it.
inline V courtyard(const Ray &r){
 const V p=r.X(-10.f);
 const float y=p.y-.018f,z=p.z;
 const float haz=smooth(7,37,z);
 const float sheen=smooth(4.7f,14,z);
 const float nearest=smooth(7.6f,5.3f,z);
 float stria=noise(1.8f*z,16*y)-.5f;
 float ribbon=1.8f*std::sin(14.48f*y+.025f*z)+1.2f*std::sin(30.2f*y)+stria*1.8f;
 V col;
 if(z>=34.7f){
  float tree=1.f-smooth(-2.07f,-1.42f,y);
  float seed=noise(p.z*2.1f,y*4.7f)*.6f+noise(p.z*6,y*17)*.4f;
  col=mix(V(197,191,165)+V(63,68,65.f)*(seed-.5f),V(207,207,204),tree);
  // Slender trees behind the open end of the gallery. Forking trunks and
  // reflected crowns remain fixed in the courtyard as the camera moves.
  if(y>-2.33f&&y<2.85f){
   float u=(z-34.7f)*1.23f;
   float x=repeat(u+.09f*y+.048f*std::sin(y*8.2f+.36f*u),1.74f);
   float stem=line(x,.036f+.012f*y,.039f)*smooth(-2.12f,-.73f,y);
   float fork=line(abs(x)+.46f*(y+.64f),.031f,.035f)*box(y,-2.22f,-.67f,.23f);
   float leaves=noise(z*7.f+2.4f*y,12.7f*y);
   col-=V(42,37,25)*max(stem,.74f*fork);
   col+=V(23,27,21)*(leaves-.46f)*box(y,-2.24f,-.34f,.35f);
   col=mix(col,V(159,178,180),box(y,-.47f,.19f,.07f)*.82f);
  }
  if(y>.19f&&y<1.03f)col=V(144,153,151);
  if(y<-2.95f&&y>-4.21f)col=V(172,172,162);
  if(y<-6)col=V(172,179,180);
  col-=V(5.5f,4.2f,6)*box(y,-3.18f,.06f,.12f);
  return col;
 }
 if(y<-7.76f){
  col=mix(V(147,161,169),V(163,176,167),sheen);
  col-=V(2,7,11)*nearest;
  col+=V(6,4,6)*smooth(11,24,z);
  col-=V(28,30,26)*line(y+7.78f,.024f,.043f);
  return col;
 }
 const bool upper=y<-3.16f;
 const bool lower=y>.784f;
 if(upper){
  col=mix(V(149,165,173),V(159,174,179),sheen)+V(ribbon*.70f);
  col+=V(6.4f,6,6)*nearest;
  col-=V(4.2f,2.8f,1)*smooth(-4.44f,-3.83f,y);
  col-=V(23,24,20)*line(y+7.74f,.021f,.035f);
 } else if(lower){
  col=V(135,144,139)+V(6*sheen+ribbon*.6f)-V(3,4.5f,6.9f)*nearest;
 } else {
  col=V(153,162,162)+V(6*sheen+ribbon*.80f-14*fall((y+2.97f)/.5f));
  col+=V(0,1.3f,3.4f)*nearest;
 }
 // Limestone courses and fine joints in the rear wall.
 col-=V(3.2f)*line(repeat(z-8.76f,1.82f),.008f,.026f);
 col-=V(1.5f)*line(repeat(y-.20f,.423f),.011f,.031f);
 if(y>-3.42f&&y<-2.965f){
  col=mix(V(146,159,166),V(150,164,169),sheen);
  col-=V(22)*line(y+3.f,.013f,.036f);
 }
 if(y>.212f&&y<.793f){
  col=mix(V(121,140,146),V(144,155,156),sheen);
  col-=V(24.f)*line(y-.246f,.018f,.045f);
  col-=V(6.f)*fall((y-.715f)/.095f);
  col+=V(5.f)*line(y-.287f,.01f,.02f);
 }
 float j=(z>20.35f)?1.f:0.f;
 float z0=mix(6.885f,22.64f,j),z1=mix(8.72f,25.09f,j);
 float top=upper?mix(-5.993f,-6.75f,j):(lower?1.005f:-2.465f);
 float bot=upper?mix(-3.71f,-4.13f,j):(lower?3.95f:.204f);
 if(z>z0&&z<z1&&y>top&&y<bot){
  const V q=r.X(-10.61f);
  float dep=(z1-z)/max(.01f,q.z-z);
  float ovh=(q.y-top);
  float far=0.8f*haz+j*.2f;
  V inside;
  if(upper){
   inside=V(124,129,121)+V(5)*smooth(top,bot,y)-V(9,12,17)*fall((z-z0)/.51f);
   inside-=V(9)*line(repeat(q.y+.2f,.88f),.008f,.02f);
  } else {
   inside=V(94,95,88)-V(23,25,27)*smooth(z0+.70f,z0+1.39f,q.z);
   float arch=soft((q.z-z0-1.516f)/.043f)*soft((q.y-top-.245f)/.048f);
   inside=mix(inside,V(45,37,28)+V(9*fall((q.y-top)/.5f)),arch);
   inside-=V(2)*fall((q.z-z0-1.46f)/.20f);
   inside+=V(4.5f)*smooth(top,top+1.1f,y);
   inside+=V(10,11,11)*smooth(top+.4f,bot,q.y);
  }
  if(dep<1)inside=(upper?V(137,150,154):V(133,140,139))-V(9.f*fall((dep-1.f)/.36f));
  inside-=V(3.2f)*line(repeat(y,.42f),.009f,.027f);
  if(dep<1)inside+=V(2,2,4);
  if(dep<1)inside-=V(10.f)*line(z-z1,.009f,.014f);
  if(upper&&ovh<.20f){
   float under=smooth(-.29f,.20f,ovh);
   inside=V(130,140,142)-V(8,9,12)*under;
   inside-=V(12)*line(q.z-z0-1.20f,.021f,.034f)*line(ovh-.14f,.013f,.024f);
   inside+=V(4)*line(ovh-.031f-.08f*dep,.018f,.022f);
  }else if(!upper&&ovh<.074f)inside=V(125,130,127)-V(8.f*fall((ovh-.07f)/.07f));
  if(!upper&&dep>=1){
   inside+=V(5,5,3)*smooth(top,top+.5f,q.y);
   inside+=V(6,6,5)*line(q.y-top-1.76f,.022f,.042f);
   inside-=V(5)*line(q.z-z0-1.33f,.018f,.035f);
  }
  if(upper&&q.z<z1){
   inside+=V(7.f)*fall((q.y-top-.32f)/.34f);
   inside-=V(17,18,17)*bump((q.z-z0-1.087f)/.04f,(q.y-top-.05f)/.035f);
   inside-=V(8.f)*line(q.z-z0-1.74f,.011f,.013f);
   inside-=V(6.f)*line(q.y-top-1.65f,.018f,.024f);
  }
  inside-=V(14.f)*fall((y-top)/.20f);
  inside-=V(5.f)*fall((q.z-z1)/.06f);
  if(!upper&&!lower){
   inside=mix(inside,V(136,142,143),.54f*smooth(.015f,.19f,y));
   inside-=V(5,5,3)*fall((y+.5f)/.34f);
   inside+=V(4,5,3)*smooth(-2.2f,-2.43f,y);
  }
  if(lower)inside=mix(inside,V(153,155,146),.18f*smooth(1.8f,2.61f,y));
  col=mix(inside,V(145,154,154),far*.77f);
  if(lower)col-=V(10.2f,11.6f,12.8f)*smooth(1.12f,1.58f,y);
  else if(upper)col-=V(4,6,7)*fall((y+5.64f)/.51f);
  else col+=mix(V(-2,-1,0),V(5.4f,6,4.4f),j);
 }
 float bay0=12.04f,bay1=17.23f;
 if(!j&&z>bay0&&z<bay1&&((upper&&y<-3.82f)||(!upper&&!lower&&y>-3.f&&y<.18f)||(lower&&y>.805f))){
  const V q=r.X(-10.46f);
  float yb=upper?-5.86f:(lower?1.36f:-2.132f);
  col=upper?V(100,119,130):V(91,104,106);
  if(y>yb) {
   col+=V(11)*smooth(bay0+.2f,bay1,z);
   if(q.z<bay0+1.43f)col=upper?V(86,85,81):V(88,95,90);
   if(q.z>bay0+3.55f)col+=upper?V(-7,-8,-10):V(3,1,1);
   col+=V(17.f)*line(repeat(q.z-bay0-.32f,1.385f),.014f,.035f);
   col-=V(13.f)*line(repeat(q.z-bay0-.26f,1.385f),.016f,.026f);
  }
  if(abs(y-yb)<.176f)col+=V(19,21,23);
  if(y>yb+.9f&&!upper)col-=V(11,13,11);
  if(upper){
   col+=V(27,31,33)*box(y,-7.77f,-7.13f,.06f);
   col+=V(11,15,15)*box(y,-4.82f,-3.80f,.026f)*box(q.z,bay0+.5f,bay0+2.22f,.026f);
   col-=V(7)*line(q.y+5.328f,.009f,.018f);
   col+=V(10,12,12)*line(q.z-bay0+1.58f,.027f,.022f);
  }else{
   float light=box(q.z,bay0+1.52f,bay0+3.35f,.025f)*box(y,-1.8f,-.57f,.03f);
   col+=V(8,13,12)*light;
   col+=V(5,7,7)*line(q.z-bay0-2.1f,.02f,.04f);
   col-=V(3,3,3)*box(q.z,bay0+.98f,bay0+1.2f,.034f);
  }
  col-=V(7)*line(z-bay1,.05f,.02f);
  if(z>bay1-.35f)col+=V(12);
  if(!upper) {
   col-=V(7,11,10)*fall((z-13.04f)/.52f);
   col+=V(9,10,6)*fall((z-12.39f)/.42f);
  }
  if(upper)col+=V(3,3,1)*fall((z-15.3f)/1.4f);
  if(!lower){
   float y0=upper?-5.64f:-1.956f;
   float bar=box(y,y0,y0+1.72f,.03f);
   float uz=repeat(q.z-bay0-.235f,1.483f);
   col-=V(15,14,13)*line(uz,.019f,.033f)*bar;
   col+=V(20,22,23)*line(uz+.068f,.025f,.036f)*bar;
   col-=V(9,8,7)*line(y-(y0+.073f),.019f,.043f);
   col+=V(24,26,23)*line(uz+.096f,.033f,.044f)*line(y-y0-.14f,.045f,.051f);
   if(upper){
    col+=V(12,13,10)*box(q.z,bay0+.41f,bay0+2.54f,.032f)*box(y,-4.86f,-3.82f,.038f);
    col-=V(7,9,9)*box(q.z,bay0+.15f,bay0+1.18f,.029f)*box(y,-5.56f,-4.97f,.03f);
   }else{
    col+=V(2,4,4)*box(y,-2.21f,-1.992f,.024f);
    col+=V(1,2,3)*box(y,-.856f,-.28f,.028f);
    col-=V(10,11,9)*line(y-.76f+.079f*q.z,.043f,.073f);
   }
  }
  if(upper){
   col-=V(6.6f,7.7f,7.3f);
   col+=V(4,5,7)*smooth(-5.49f,-5.86f,y);
  }else if(!lower){
   col-=V(5.3f,5.4f,7.f);
   col-=V(3.f)*fall((y+1.63f)/.38f);
  }else{
   col+=V(11,11,10);
   col-=V(26,27,25)*smooth(1.4f,1.83f,y);
  }
 }
 // Across the void, a clear guard floats above the exposed slab edges.
 if(y>-.48f&&y<.20f){
  col=mix(col,V(132,156,162),.125f);
  col+=V(16,18,18)*line(y+.332f,.023f,.029f);
  col-=V(14,17,16)*line(y-.166f,.016f,.016f);
  col+=V(7)*line(repeat(z-6.97f,1.77f),.008f,.018f);
 }
 if(y<-3.48f&&y>-4.76f)col=mix(col,V(151,172,177),.073f);
 if(y>-3.86f&&y<.34f) {
  float guard=box(y,-.49f,.28f,.045f);
  col+=V(8,11,11)*line(y+.493f,.016f,.028f);
  col-=V(7,8,9)*fall((y+.29f)/.31f);
  col+=V(3.f)*line(y+.47f,.022f,.021f);
  col+=V(-2.6f,-.5f,1.4f)*guard;
  col-=V(22,25,25)*line(y-.273f,.019f,.023f);
  col-=V(25,26,24)*line(y-.041f,.011f,.021f);
  col-=V(6,8,8)*line(repeat(z-8.64f,3.52f),.014f,.028f)*guard;
 }
 if(!upper&&lower)col-=V(15,16,11)*fall((y-.995f)/.45f)*fall((z-5.1f)/2.4f);
 if(!upper&&z>25.1f)col+=V(3,3,1)*fall((z-30)/2.9f);
 col-=V(12,10,9)*line(z-8.762f,.008f,.016f)*box(y,-5.9f,.17f,.09f);
 col-=V(1.2f,1.7f,1.6f)*box(z,16.4f,23.94f,2.1f);
 col-=V(1.8f,1.8f,3.8f)*box(y,-3.55f,-2.77f,.14f);
 return mix(col,V(156,166,169),haz*.43f);
}

// The exterior gallery is two panels deep. Direct sun is clipped by the
// roof beams. The area behind the guard receives a dim second image.
inline V gallery(const Ray &r,V past,float x,float z){
 float lift=smooth(-3.3f,.6f,z);
 float seam=line(repeat(z,1.319f),.003f,.007f);
 V c=V(146,157,163)+V(18,14,13)*lift+V(3.5f*fall((x+.81f)/.53f));
 c-=V(5.f)*seam;
 c-=V(7.f)*fall((x-glass)/.17f);
 float beam=box(x,-3.161f,-.885f,.034f)*edge(z+1.683f+.008f*(x+.91f),.026f);
 float gap=line(repeat(z-.591f,2.287f),.125f,.021f);
 beam*=1-gap;
 c+=V(4.6f,6.2f,5.4f)+V(2.7f,0,0)*smooth(-1.31f,-.6f,x);
 c-=V(2.2f,3.6f,3.6f)*smooth(-2.15f,-2.92f,z);
 c-=V(5.5f,1.8f,4.2f)*smooth(.4f,2.18f,z);
 c=mix(c,V(207,204,205)+V(2.7f*lift),beam);
 float glassEdge=edge(x+2.044f,.006f);
 V vc=mix(past,V(130,150,151),.23f);
 vc+=V(9.f,10.f,8.f)*fall((x+2.074f)/.18f);
 vc-=V(11.f,11.f,9.f)*line(x+2.21f,.012f,.02f);
 vc-=V(6.f,6.f,5.f)*line(x+2.47f,.016f,.028f);
 vc=mix(vc,V(173,184,184),beam*.67f);
 vc=mix(vc,V(139,152,151),.24f*smooth(.055f,.36f,z+1.91f)*smooth(-2.427f,-1.947f,x));
 vc-=V(5.7f,7.2f,3.4f)*(1-beam);
 vc+=V(2.3f,1.5f,.9f)*beam;
 c=mix(vc,c,glassEdge);
 c-=V(66,63,60)*line(x+2.044f,.013f,.014f);
 return c;
}

inline V atrium(const Ray &r,const V &pane,const View &v){
 V c=courtyard(v.transmitted(r));
 if(r.d.y>0){
  V floor=r.Y(0);
  if(floor.x> -3.3f&&floor.x<-.25f)c=gallery(r,c,floor.x,floor.z);
  else if(floor.x< -3.3f&&floor.x>-10)c=mix(c,V(140,152,151),.11f);
 }
 // Far guard. The milled green edge catches light along just one side.
 V fence=r.X(-2.044f);
 if(fence.y>-.827f&&fence.y<.003f){
  float joint=repeat(fence.z+2.591f,3.978f);
  c=mix(c,V(117,148,154),.037f);
  c-=V(73,59,56)*line(joint,.011f,.014f);
  c+=V(49,44,9)*bump(joint/.013f,(fence.y+.377f)/.034f);
  c+=V(69,64,56)*bump((joint+.01f)/.015f,(fence.y+.086f)/.038f);
  c+=V(97,96,97)*line(joint+.004f,.007f,.009f)*line(fence.y+.767f,.02f,.024f);
  c+=V(40,39,25)*line(joint,.007f,.016f)*line(fence.y+.336f,.034f,.046f);
  c-=V(18,16,12)*line(joint-.027f,.004f,.014f);
  c+=V(31,27,24)*line(joint-.014f,.005f,.008f);
  c+=V(6)*line(fence.y+.821f,.003f,.006f);
 }
 // A repeated line of tiny, dark stand-offs in the guard.
 V pegs=r.X(-1.568f);
 pegs.y+=v.pegElevation;
 if(pegs.y>-.105f&&pegs.y<.01f){
  float k=repeat(pegs.z+2.923f-.044f*smooth(.04f,.117f,v.pitch)+.05f*smooth(.123f,.18f,v.pitch)+.033f*smooth(.26f,.34f,v.pitch),.268f);
  float spread=smooth(.11f,.36f,v.pitch);
  float peg=line(k,.0083f+.009f*spread,.004f+.014f*spread)*box(pegs.y,-.096f,0,.006f);
  float opacity=(1.f-.60f*smooth(-2.31f,-.86f,pegs.z))*v.pegWeight;
  c=mix(c,V(56,74,78),peg*opacity);
  c+=V(13,15,14)*line(k+.012f,.003f,.006f)*opacity;
 }
 // Pale specular return of the skylight in the glass and double glazing.
 Ray mirror{{2*glass-r.o.x,r.o.y,r.o.z},{-r.d.x,r.d.y,r.d.z}};
 if(mirror.d.y<-.01f){
  V light=mirror.Y(-2.35f);
  float lit=box(light.x,.178f,.42f,.045f)*box(light.z,-3.91f,-1.21f,.14f);
  c=mix(c,V(195,202,183),.088f*lit);
  float shade=box(light.x,.39f,1.84f,.034f)*box(light.z,-3.92f,-1.05f,.15f);
  c=mix(c,V(165,171,159),.12f*shade);
 }
 // The reflected rising flight and its narrow bright skylight, solved in
 // virtual space. These slant across the stationary arcade as the lens dives.
 V reflected=mirror.X(.413f);
 float a=reflected.y+1.471f,b=reflected.z+.744f;
 float windowGlow=edge(-a-.893f*b,.036f)*edge(-a+1.36f*b,.059f)*edge(a+1.265f+.065f*b,.04f);
 float penumbra=box(b,-.5f,.74f,.065f)*box(a,-1.14f,.15f,.065f);
 float facet=box(b,-1.41f,-.31f,.06f)*box(a,-.48f,.05f,.049f);
 c=mix(c,V(174,182,179),.15f*penumbra);
 c-=V(5.8f,5.1f,4.2f)*box(a,-.84f,.13f,.16f)*box(b,-1.50f,.03f,.18f);
 c-=V(3.5f,2.5f,1.4f)*windowGlow;
 c=mix(c,V(204,210,192),windowGlow*(.14f+.17f*fall(b/.5f)));
 float skylight=box(a,-.31f,.026f,.019f)*box(b,-.075f,.35f,.019f);
 c+=V(11,12,13)*skylight;
 c+=V(11,15,14)*line(a+.12f-.36f*b,.076f,.036f)*box(b,-.78f,.37f,.034f);
 c+=V(7,9,10)*line(b+.195f-.42f*a,.021f,.036f)*box(a,-.86f,-.12f,.06f);
 c=mix(c,V(181,192,193),.17f*facet);
 c+=V(7,8,6)*line(b+.7f,.085f,.05f)*box(a,-.89f,-.31f,.04f);
 c-=V(6,6,5)*line(a+.14f*b+.86f,.009f,.024f)*windowGlow;
 // A second, dimmer return at the inner face of the laminate.
 float mirrorWall=box(b,-1.9f,-.84f,.07f)*box(a,-.38f,.22f,.06f);
 c=mix(c,V(185,196,195),.084f*mirrorWall);
 c+=V(4,5,6)*line(a-.405f,.065f,.14f);
 // With increasing obliquity, the second image of the return wall
 // brightens in the window while the arcade behind it falls out of focus.
 float fresh=smooth(.45f,.78f,r.o.x);
 float fade=box(b,-1.33f,.85f,.29f)*box(a,-.76f,1.08f,.21f);
 c=mix(c,V(154,165,171),fade*.076f);
 c=mix(c,V(134,143,139),smooth(.29f,.73f,r.o.x)*.035f);
 c+=V(4,4,5)*line(b-.26f,.12f,.08f)*box(a,-1.53f,.1f,.11f)*(1-fresh);
 c-=V(6,5,4)*fall((b+.31f)/.46f)*box(a,-1.73f,.33f,.12f);
 c+=V(3,5,5)*line(a-.90f,.03f,.05f);
 c=mix(c,V(160,171,169),.055f+.045f*smooth(-3.5f,-1.1f,pane.z));
 c+=V(-2.4f,-1.4f,-.7f)+V(2.4f,2.7f,2.2f)*smooth(.13f,.434f,v.pitch);
 c-=V(.1f,1.9f,2)*smooth(-.48f,-.84f,dot(r.d,v.lens.ex));
 V revealPoint=r.Z(0);
 if(revealPoint.x>reveal&&revealPoint.x<glass){
  float occl=fall((revealPoint.y+2.35f)/.21f)+fall(revealPoint.y/.27f);
  c=V(169,169,171)-V(10*occl+5*line(repeat(revealPoint.y,.465f),.008f,.026f));
 }
 V overhead=r.Y(-2.35f);
 if(r.d.y<0&&overhead.x>reveal&&overhead.x<glass&&overhead.z<=0){
  c=V(140,148,146)+V(15.f*smooth(-4.f,0.f,overhead.z));
  float x=overhead.x;
  c-=V(57,59,57)*line(x-glass+.115f,.0032f,.004f);
  c-=V(35,41,40)*line(x-glass+.095f,.0024f,.0035f);
 }
 // Rear and near silicone joints, with a thin secondary reflection.
 float x=pane.z;
 float nd=abs(x-nearJoint),fd=abs(x-farJoint);
 float zAngle=std::max(.001f,-r.d.x);
 float d0=min(nd*zAngle,fd*zAngle);
 float w=nd<fd?.0031f:.0018f;
 float blur=.0016f+.002f*smooth(-3.6f,0.f,x);
 c=mix(c,V(36,43,46),line(d0,w,blur)*(nd<fd?.93f:.58f));
 float t=min(abs(pane.y),abs(pane.y+2.35f));
 float zWidth=(max(0.f,-pane.z)+.02f)*.0004f;
 c=mix(c,V(24,29,29),line(t,.0095f+zWidth,.005f));
 c+=V(14.f)*line(t-.017f,.0025f,.0037f);
 c=mix(c,V(22,25,26),line(pane.z*zAngle,.012f,.005f));
 return c;
}

inline V window(const Ray &r,const V &side,const View &v){
 if(side.y<0&&side.y>-2.35f){
  const V g=r.X(glass);
  if(g.z<0&&g.y<0&&g.y>-2.35f)return atrium(r,g,v);
  V back=r.Z(0);
  if(back.x>glass&&back.x<=0&&back.y<=0&&back.y>=-2.35f){
   float m=fall((back.y+2.35f)/.19f)+fall(back.y/.14f);
   V c=V(171,168,170)-V(m*9.f+3.2f*line(repeat(back.y,.46f),.008f,.022f));
   c-=V(14.f)*line(back.x,.0026f,.004f);
   return mix(c,V(33,34,34),line(back.x-glass,.012f,.003f));
  }
  if(g.y>=0){
   V sill=r.Y(0);
   V c=V(152,155,157)+V(13.f*smooth(-3.f,0,sill.z));
   c-=V(9,8,8)*line(sill.x+.058f,.005f,.006f);
   c-=V(4.5f)*line(repeat(sill.z,1.319f),.005f,.01f);
   c-=V(22,23,24)*fall((sill.x-glass)/.029f);
   c=mix(c,V(57,63,63)+V(40*smooth(.53f,.74f,r.o.x)),line(sill.x-glass,.008f,.005f));
   c+=V(8)*line(sill.x-glass-.026f,.0025f,.008f);
   c+=V(2.4f)*line(repeat(sill.z,1.319f)+.012f,.003f,.009f);
   return c;
  }
  V overhead=r.Y(-2.35f);
  V c=V(132,135,133)+V(28.f*smooth(-3.5f,0,overhead.z));
  c-=V(22)*fall((overhead.x-glass)/.04f);
  c=mix(c,V(17,19,19),line(overhead.x-glass,.018f,.0035f));
  return c;
 }
 if(side.y<=-2.35f){
  V ledge=r.Y(-2.35f),rear=r.Z(0.f);
  V c=V(162,166,160)+V(9.f*smooth(-2.35f,-2.8f,side.y));
  if(ledge.x>.204f){
   c=mix(V(172,180,182),V(184,188,184),smooth(-.3f,0.f,rear.x));
   c-=V(126,123,119)*line(rear.x-glass,.011f,.005f);
   c+=V(9)*line(rear.x-glass-.028f,.009f,.015f);
   c=mix(c,V(205,201,203),edge(rear.y+3.929f,.027f));
   c+=V(14,11,13)*box(rear.y,-4.57f,-4.36f,.02f)*box(rear.x,-.27f,-.204f,.01f);
  }else{
   c+=V(6,6,5)*fall((ledge.x-.117f)/.061f)-V(10.f)*fall(ledge.x/.045f);
   c-=V(2.f)*line(repeat(ledge.z,1.32f),.01f,.03f);
  }
  return c;
 }
 if(side.y<.827f){
  V c=V(130,125,114)+V(9.f*smooth(-4,0,side.z)+4*fall(side.y/.1f))-V(7.f*fall(side.z/.17f));
  c+=V(5.f)*fall((side.y-.33f)/.21f);
  c-=V(6.f)*line(repeat(side.z,1.319f),.005f,.012f);
  return c;
 }
 V rear=r.Z(0),pane=r.X(glass);
 // A deep back jamb is seen through the lower pane. As the camera turns,
 // the reflected pale cap washes across the dark channel underneath it.
 float bounce=smooth(-4.447f,-4.292f,r.o.z);
 auto channel=[&](V base){return mix(base,V(145,142,132),bounce);};
 if(pane.z>0){
  V c=V(161,154,154)-V(9*fall(rear.y/.4f)+4*line(repeat(rear.y,.464f),.012f,.033f));
  if(rear.y>3.027f)return channel(V(44,41,41));
  c-=V(3.5f,1.4f,.5f)*smooth(1.38f,2.46f,rear.y);
  c-=V(6.f)*line(repeat(rear.y,.484f),.012f,.018f);
  return mix(c,V(49,46,46),line(rear.x-glass,.018f,.009f));
 }
 V floor=r.Y(3.027f);
 if(floor.x>glass&&floor.z<0)return channel(V(40,38,40));
 float sunshine=box(pane.z,-1.44f,-.735f,.036f)*edge(2.051f+1.11f*(pane.z+.72f)-pane.y,.048f);
 V c=mix(V(141,157,164)+V(10.f*fall((pane.z+.735f)/.24f)),V(207,204,205),sunshine);
 c-=V(17,14,13)*fall((pane.z+.04f)/.16f);
 c-=V(12,10,8)*line(pane.z+.86f,.004f,.025f);
 c-=V(17,17,15)*line(pane.z,.013f,.034f);
 c-=V(4.f)*line(repeat(pane.y,.46f),.015f,.03f);
 c+=V(6,2,-1)*fall((pane.z+.23f)/.28f);
 c-=V(20,16,16)*line(repeat(pane.z,1.76f),.010f,.032f);
 if(rear.x>-.683f&&rear.y<3.34f){
  V reveal=V(158,157,154)-V(8,7,7)*fall((rear.y-2.94f)/.52f);
  reveal-=V(13,12,11)*line(repeat(rear.y,.482f),.014f,.022f);
  reveal-=V(11.f)*line(rear.y-3.03f,.031f,.029f);
  reveal-=V(10,9,6)*smooth(-.44f,-.34f,rear.x);
  reveal-=V(25,22,20)*line(rear.x-glass,.017f,.013f);
  c=mix(c,reveal,.9f*edge(rear.x+.683f,.022f)*edge(3.34f-rear.y,.14f));
 }
 return c;
}

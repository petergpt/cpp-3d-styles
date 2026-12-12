#pragma once
#include "sleeve.h"
namespace pk {
// Pattern dimensions are body units, independent of the character's image size.
// A single waist contour is used for the jeans, yoke, loops and leather belt.
// Changes of camera distance across the set produce local magnification at
// the foot plane, most apparent in the dive and overhead reverse angle.
inline float lowerLens(float f){
 return ramp(f,{{0,1},{138,1},{145,1.29f},{156,1.29f},{164,1.22f},{169,1},{198,1},{205,1.17f},{220,1.17f},{225,1},{277,1},{285,1.18f},{294,1.18f},{301,1},{310,1},{316,1.16f},{330,1.16f},{335,1},{464,1},{465,1.28f},{475,1.28f},{481,1},{553,1}});
}
struct JeansCut {
 Body &b;
 float k,quiet,stage,turn,flex,gain,stance;
 float vault,twist,flight,reverse,cellar,window,liftOff,compression,indigo;
 float brace,rail,sit,leap,folded;
 // A tuck tilts the pelvic block, but not as far as the much more mobile
 // rib cage above it. Keep the two anchored together at the waist line.
 V L,halfLight,albedo;
 JeansCut(Body& h): b(h),k(h.scale){
  quiet=1-ss(87,97,h.f);
  stage=ss(505,518,h.f);
  turn=ss(106,121,h.f)*ss(191,163,h.f);
  flex=0;
  for(int j=0;j<2;j++){
   V thigh=unit(h.pose[lk+j]-h.pose[lhip+j],h.pd);
   flex+=.5f*ss(.82f,-.19f,dot(h.pd,thigh));
  }
  stance=ss(65,87,h.f)*ss(97,89,h.f);
  gain=.9f+turn*.37f+.4f*ss(387,421,h.f)*ss(450,433,h.f)-.35f*stage;
  float f=h.f;
  window=ss(117,126,f)*ss(176,160,f);
  cellar=ss(149,161,f)*ss(180,171,f);
  twist=ss(257,271,f)*ss(303,290,f);
  liftOff=ss(426,435,f)*ss(454,447,f);
  flight=ss(449,456,f)*ss(465,464,f);
  reverse=ss(464,465,f)*ss(480,475,f);
  vault=ss(220,229,f)*ss(257,252,f)+ss(292,300,f)*ss(317,310,f);
  compression=ss(256,257,f)*ss(276,265,f)+ss(319,328,f)*ss(335,334,f);
  indigo=ss(256,257,f)*ss(298,285,f);
  brace=ss(146,154,f)*ss(169,164,f);
  sit=ss(292,299,f)*ss(309,303,f);
  rail=ss(305,314,f)*ss(335,334,f);
  leap=ss(450,459,f)*ss(465,464,f);
  folded=ss(464,465,f)*ss(473,468,f);
  L=unit(mix(h.key,V{.26f,-.53f,-.82f},flight*.77f+reverse*.46f));halfLight=unit(L+F);
  albedo=h.navy+V{-1.f,2.f,3.1f}*turn;
  // The stairwell goes into the shade below the skylight. On the return
  // arc the open windows throw a broad reflection along the raised leg.
  albedo+=V{-5.f,.65f,5.6f}*indigo+V{-1.7f,.4f,3.2f}*liftOff;
  albedo+=V{6.1f,7.8f,9.1f}*flight+V{1.f,5.2f,10.f}*reverse;
  gain+=.12f*turn+.21f*flight+.12f*reverse+.09f*quiet;
 }
 V twill(V N,float stress,float w,float v,float lift=1.f){
  float lambert=dot(N,L);
  float fibres=fb(w*56.2f+27,v*.105f+8.31f)-.5f;
  float glint=powf(pos(dot(N,halfLight)),13.f);
  float rim=ss(.44f,.02f,abs(N.z))*(.72f+.28f*lambert);
  float light=7.5f*lambert+4.85f*pos(lambert)-4.55f+glint*6.6f+rim*6.5f;
  // Pigment, warp and the pale worn cross-thread live in the cut panels.
  // Restrict high-frequency contrast below the shutter's sampling interval.
  float fibreLift=ss(.2f,.8f,k);
  float slab=fb(11.1f*w+7.81f,.043f*v)-.5f;
  float warp=fb(32.5f*w-v*.032f+11,.035f*v)-.5f;
  float nap=fibres*(1.45f+2.5f*fibreLift)+warp*2.55f+slab*2.2f;
  float windowLight=ss(.05f,-.7f,N.x)*pos(-N.z)*pos(.72f-N.y)*flight*4.8f;
  // The two folded thighs shade each other under the overhang. A large
  // luminous ceiling gives a softer falloff than the side-lit corridor.
  float shelter=reverse*ss(472,468,b.f);
  float value=(light+nap+stress+windowLight)*gain;
  value=mix(value,.59f*value-3.1f,shelter);
  value-=ss(471,473,b.f)*ss(480,477,b.f)*3.6f;
  V hue=mix(V{.86f,.98f,1.11f},V{.66f,1.0f,1.39f},turn);
  return clamp3((albedo+hue*value)*lift,2.f,116.f);
 }
 V radial(float a){return b.pa*sinf(a)+b.pn*cosf(a);}
 // The belt sits a little forward during the sprint. Its rear panel
 // flattens against the sacrum as the torso pivots into profile.
 V wrap(float x,float y,float z){
  float lean=ss(96,103,b.f)*ss(107,105,b.f)*ss(-110,-64,y);
  float lower=ss(-110,-12,y);
  float full=ss(-104,-56,y);
  float squeeze=.085f*flight+.075f*cellar+.026f*vault+.028f*reverse;
  float width=1.f-lower*(.112f*flight+.03f*reverse+.07f*cellar);
  float depth=1.f-lower*squeeze;
  float pressure=lower*(flight*12.f+reverse*2.f);
  float twistOut=ss(467,471,b.f)*ss(477,473,b.f);
  y+=twistOut*x*.116f*(1-.61f*lower);
  V q=b.belt(x*width,y,z*depth)-k*lean*(X*(z>0?.35f*z:.19f*z)+Y*(.102f*z));
  // The seat compresses over the hip as the chest folds over the thigh.
  q+=k*(V{-11.f,-4.f,0}*(flight*full)+V{1,-11,5}*(cellar*lower));
  q-=b.pd*k*pressure;
  // The torso rotates much farther than the pelvis. Keep the back rise
  // below the small of the back throughout the approach and high tuck.
  float gather=ss(8.f,-106.f,y);
  float back=ss(52.f,-87.f,z);
  float raised=leap*(.29f+.71f*back);
  q+=k*gather*(V{-6,51,0}*raised+V{-4,41,0}*rail+
                V{1,22,0}*sit+V{6,15,0}*brace+V{4,12,0}*folded);
  // On the concave side of the bend the lower yoke is compressed.
  // Continue the outside over the hip, instead of a ledge at the belt.
  return rounded(q,ss(-116,-26,y));
 }
 V rounded(V q,float fade){
  float influence=brace+sit+rail+leap+folded;
  if(influence<.0001f)return q;
  V centre=b.hp+k*(V{-12,0,0}*leap+V{-9,21,0}*rail+V{-14,23,0}*sit+
                      V{2,10,0}*brace+V{-2,17,0}*folded);
  V d=(q-centre)/k;
  float side=dot(d,b.pa);
  V radial=d-b.pa*side;
  float compact=leap*ss(458,462,b.f);
  float t=sqrtf(sq(side/(131.f-4.1f*compact))+sq(radial.x/(105.f-6.f*leap-5.3f*compact))+
                 sq(radial.y/(93.f-6.f*leap+6.f*rail-4.8f*compact))+sq(radial.z/109.f));
  float weight=(leap+.92f*rail+.86f*sit+.85f*brace+.68f*folded);
  // Preserve the profile of the leather and the pocket seams.
  float w=mix(.32f,.991f,fade)*weight;
  return mix(q,centre+d*(k/std::max(t,.107f)),w);
 }
 V offset(float y){
  float w=quiet*(3.5f-17.5f*ss(20,158,y))+stage*(-6-9*ss(25,135,y));
  float incline=ramp(b.f,{{89,0},{95,-9},{99,-22},{102,-27},{104,-23},{105,-18},{106,-4},{107,0}});
  return b.pa*(k*w)+X*(k*incline*ss(-109,3,y));
 }
 // A saddle-shaped back yoke dips towards the centre seam. At the front the
 // waistband follows the rib cage and drops a little under the buckle.
 float top(float a){
  float x=sinf(a),z=cosf(a);
  return -102.f+5.5f*z+6.5f*pos(z*z*z)+1.6f*pos(-z)+
         (2.6f*quiet-4.f*stage)*x-3.4f*turn;
 }
 float clothWidth(float y){
  float v=ss(-95,76,y);
  return val(sat((y+113)/211.f),{117,120,123,129,134,137,139,139,134,120,94,57,24,0})+stance*(1-v)*5.f;
 }
 float clothDepth(float y){
  return val(sat((y+113)/211.f),{91,92,93,98,102,103,105,103,102,93,81,62,37,0});
 }
 V seat(float a,float q,float lift=0){
  float x=sinf(a),z=cosf(a);
  float base=top(a);
  float y=mix(base,94.f,q)+stage*(4.f+9.f*pos(z))*ss(.46f,.2f,q);
  float r=clothWidth(y);
  float depth=clothDepth(y);
  float rear=pos(-z),fx=abs(x);
  float dart=bell((y+44-14*rear)/3.6f)*rear;
  float pocket=bell((y+51+13*fx)/3.3f)*ss(.55f,.9f,fx);
  float pull=sin(22*a+y*.087f+.8f*sinf(2*a-y*.063f))*ss(-74,-108,y);
  lift+=pull*.48f+dart*1.14f+pocket*.6f;
  float dimple=bell((fx-.54f)/.34f);
  float backseat=rear*(7.6f+4.f*flex+9.3f*dimple)*bell((y-4.f)/67.f);
  float foldUnder=bell((y-19.f+fx*27.f)/6.4f)+.6f*bell((y-31.f+fx*26.f)/5.2f);
  lift+=rear*dimple*foldUnder*(1.2f+1.8f*flex)*ss(-44,2,y);
  float seatPressure=ss(441,452,b.f)*ss(465,464,b.f);
  float seatcrease=rear*bell((a-sign(a)*pi)/.108f)*ss(-71,35,y)*5.8f;
  // Keep the return below the crotch rounded under foreshortening.
  float flap=ss(.60f,1.f,q);

  if(q>.56f){
   float baseY=mix(base,94.f,.56f),phi=(q-.56f)/.44f*(.5f*pi);
   float m=ss(.56f,.73f,q);
   float tuck=ss(464,465,b.f)*ss(471,467,b.f);
   float yEnd=68.f+7.5f*flex+tuck*13.3f-5.f*seatPressure+5.2f*cellar+34.f*leap;
   yEnd+=5.f*dimple*rear*ss(.97f,.78f,q);
   y=mix(y,mix(baseY,yEnd,sinf(phi)),m);
   r=mix(r,(134.f+flex*5.7f+tuck*4.f)*cosf(phi),m);
   depth=mix(depth,(101.f+flex*7.f+tuck*5.f)*cosf(phi),m);
   backseat*=1.f-flap; seatcrease*=1-flap;
   lift*=1-flap;
  }
  V p=wrap((r+lift)*spow(x,.946f),
    y-7.f*fx*ss(.47f,.76f,q)*(1-flap),
    (depth+backseat-seatcrease+lift)*spow(z,.94f));
  return p+offset(y);
 }
 bool stanceCut()const {return b.f<92||b.f>=516;}
 // A planted stance needs a continuous pattern from hip to knee. The two
 // front panels share the fly, then part on the inseam. At the back there
 // is an independent rise. This also keeps the cloth smooth in the low angle.
 V planted(float r,float q,float sg,float face){
  float alpha=asinf(powf(sat(r),1.f/.946f));
  float a=sg*(face>0?alpha:pi-alpha);
  V p=seat(a,min(.997f,q));
  if(q<.28f)return p;
  float y=-96.f+190.f*q;
  float t=sat((y+90.f)/465.f);
  float w=val(t,{120,130,137,139,138,136,134,133,132,130,128,125,122,118,116,112});
  float sweep=-14.f*ss(7,153,y)+2.f-11.f*stage+2.1f*sg*ss(94+stage*44,153+stage*44,y);
  sweep+=(1-stage)*(3.5f-6.f*ss(0,77,y)-8.f*bell((b.f-77.f)/6.f)*ss(19,141,y))+stage*5.5f;
  float expand=stance*(7.f+12.f*ss(32,155,y));
  float radius=w+expand-4.3f*stage*ss(61,180,y);
  float crotch=93.f+stage*39.f;
  float gap=pos(y-crotch);
  gap=std::min(gap*(.135f+.13f*stance),37.f);
  gap+=2.4f*ss(crotch-3.f,crotch+3.f,y);
  float x=mix(gap,radius,r);
  // The outside leg bears the weight just before push-off.
  if(sg<0)x+=ss(86,91.6f,b.f)*ss(103,98,b.f)*ss(-55.f,113.f,y)*46.f*r;
  float left=ss(.38f,.84f,q);
  float split=ss(.39f,.91f+.125f*stage,q);
  float arc=pos(1-r*r),roundness=pos(1-sq(2*r-1));
  float base=face>0?103.f:110.f;
  float reach=val(t,{93,90,91,90,89,88,85,83,79,74,68,63,61,57,51,48});
  float d=mix(base*powf(arc,.45f),reach*powf(roundness,.43f),split);
  float low=y+4.6f*sinf(4.6f*r+sg*.8f);
  float crease=low+24.f*sg*(r-.5f)+12.f*r+3.5f*ss(.76f,1.f,r);
  float scrunch=.44f+.8f*bell((r-.69f)/.39f);
  float wear=1.28f*bell((crease-80.f)/83.f);
  float turn=sin(crease*.141f+.85f*sg+.81f*cosf(r*6.7f));
  float fade=bell((y-70.f)/77.f);
  float fold = (turn+.52f*sinf(crease*.305f-.4f*sg+4.f*r))*scrunch*wear;
  float physical=(1.15f*bell((low-19-16*r)/7.f)-.95f*bell((low-27-21*r)/6.f));
  d+=sinf(pi*r)*(fold+physical*fade-1.5f*bell((r-.12f)/.041f));
  x+=r*(1.15f*sinf(y*.19f+sg*2.1f)+.59f*sinf(y*.43f+.7f*sg))*fade;
  V result=b.hp+k*(b.pa*(sweep+x*sg) +b.pd*(y-sg*x*b.pa.y*left)+b.pn*(face*d));
  return mix(p,result,ss(.286f,.536f,q));
 }
 void straight(){
  auto &R=b.R;
  // The split point is a ring at the physical inseam. Both halves share
  // exactly the same centre vertices until this point.
  for(float sg:{-1.f,1.f}) for(float face:{1.f,-1.f}){
   R.sheet(69,174,[&](float u,float v){return planted(.5f-.5f*cosf(pi*u),2.23f*v,sg,face);},
    [&](float u,float v,V w,V n){
     float r=.5f-.5f*cosf(pi*u),q=2.23f*v;
     float y=-96.f+190.f*q;
     float fade=bell((y-66.f)/74.f);
     float cr= y+24.f*sg*(r-.5f)+12.f*r+3.1f*sinf(3.6f*r+sg*.64f);
     float weave=2.55f*sinf(cr*.141f+.43f*sg+.96f*cosf(r*7.2f))+
                 1.83f*sinf(cr*.306f+4.3f*r+sg*.82f);
     float lines=3.f*bell((y+17*r-34.f)/4.8f)-3.8f*bell((y+17*r-42.f)/4.9f);
     float fly=-8.f*bell((r-.011f)/.045f)*ss(-87,-54,y)*ss(79,52,y);
     float pressure=5.7f*ss(0,.28f,r)*ss(.95f,.56f,r)*bell((y-153)/73.f);
     float wear=ss(.045f,.32f,r)*ss(1.f,.79f,r);
     float shade=-4.6f*bell((q-.155f)/.068f)-3.f*bell((q-.305f)/.09f);
     shade+=fade*(weave*.77f*wear+.63f*lines*ss(.09f,.31f,r)) + fly + .47f*pressure;
     shade-=9.f*ss(.22f,.04f,r)*bell((y-88.f)/51.f);
     shade+=1.4f*sg+2.f*bell((r-.74f)/.31f)*bell((y-41)/74.f);
     shade+=2.4f*ss(.86f,.974f,r);
     return twill(n,shade,r*1.74f*sg,y);
    });
  }
 }

 V leather(float a,float v,float elevated=0){
  float x=sinf(a),z=cosf(a);
  float y=top(a)+v*28.8f+stage*(4.f+9.f*pos(z));
  float r=122.1f+4.5f*v+stance*4.f;
  float d=96.6f+4.f*v+stage*6.f;
  float edge=.95f*bell((v-.11f)/.083f)+.85f*bell((v-.89f)/.08f);
  float layer=pos(cosf(a-.35f))*ss(-.28f,-.14f,a)*ss(.98f,.89f,a);
  return wrap(r*spow(x,.955f),y,d*spow(z,.947f))+
      offset(y)+radial(a)*k*(edge+layer*2.2f+elevated);
 }
};
inline void Body::trousers(){
 JeansCut cut(*this);
 float k=scale;
 if(hp.y-258*k>R.h/R.scale)return;
 int rings=big?124:74,lines=big?85:52;
 // Rolled-in upper waist. The shirt overlaps this in most poses. The return
 // remains closed on the tumble and in the low-angle shot from beneath.
 R.sheet(rings,9,[&](float u,float t){
   float a=(u-.5f)*tau;
   V base=cut.seat(a,0);
   return mix(base,hp-pd*(127.f*k),t)-pd*(sin(pi*t)*14.f*k);
  },[&](float,float t,V p,V n){return navy*(.82f-.4f*t);},true);
 if(cut.stanceCut())cut.straight();
 else R.sheet(rings,lines,[&](float u,float v){return cut.seat((u-.5f)*tau,v);},
 [&](float u,float v,V p,V n){
  float a=(u-.5f)*tau,x=sinf(a),z=cosf(a);
  float fly=bell((a+.043f)/.053f)*ss(.9f,.42f,v);
  float shade=-7.f*bell((v-.16f)/.045f)-4.6f*fly-2.3f*bell((v-.82f)/.14f);
  shade-=1.8f*bell((abs(a)-pi)/.09f);
  shade+=2.25f*bell((v-.24f)/.05f)+.8f*sin(18*a+v*7.6f);
  float seatlight=ss(-.38f,-.94f,z)*(.45f+.55f*abs(x));
  shade+=4.1f*seatlight*bell((v-.38f)/.28f);
  float saddle=bell((v-.63f+.088f*abs(x))/.042f);
  float returnShade=bell((v-.704f+.058f*abs(x))/.037f);
  shade+=ss(-.35f,-.84f,z)*ss(.065f,.38f,abs(x))*(saddle*2.9f-returnShade*4.5f);
  shade-=2.9f*ss(-.46f,-.95f,z)*bell((v-.78f)/.17f);
  shade+=3.3f*pos(-z)*bell((v-.416f)/.073f)*bell((abs(x)-.6f)/.25f);
  float y=mix(cut.top(a),94.f,v);
  float hip=ss(.075f,.59f,abs(x))*ss(.99f,.7f,abs(x))*pos(z);
  float cr=y+13.f*abs(x)-2.f*sinf(6*a)-3.f*sign(x);
  shade+=hip*(4.f*bell((cr-22)/6.f)-4.2f*bell((cr-29)/5)+3.f*bell((cr-36)/5));
  return cut.twill(n,shade,a,y);
 },true);
 // At each hip the rolled scoop, brass rivets and twin stitching stand proud of the cloth.
 for(float sg:{-1.f,1.f}){
  auto pocket=[&](float t,float extra=0.f){
   float a=sg*(.57f+t*.82f);
   float v=.168f+.159f*(1.f-powf(1-t,6.2f))-.058f*t*t+extra;
   return cut.seat(a,v,1.85f);
  };
  R.strand(31,[&](float t){return pocket(t,.012f);},1.26f*k,navy*.69f,.27f,6);
  R.strand(31,[&](float t){return pocket(t);},1.03f*k,navy*1.59f,.31f,6);
  R.strand(28,[&](float t){return pocket(t,.027f);},.55f*k,navy*1.5f,.21f,5);
  for(float t:{.035f,.832f}){
   V normal=cut.radial(sg*(.553f+t*.99f));V rivet=pocket(t,.022f)+normal*(1.8f*k);
   R.ball(rivet,grey*(2.38f*k),V{127,118,102},.57f,12);
   if(big)R.ball(rivet+key*(2.1f*k),grey*(.95f*k),V{201,194,172},.31f,9);
  }
  // Stitched chevron yoke and two separate five-sided patch pockets.
  auto yoke=[&](float t,float d){return cut.seat(sg*mix(1.56f,pi,t),.167f+.159f*t+d,1.5f);};
  R.strand(40,[&](float t){return yoke(t,0);},1.5f*k,navy*1.82f,.28f,6);
  R.strand(40,[&](float t){return yoke(t,.018f);},.8f*k,navy*.69f,.25f,5);
  if(pn.z>-.86f){
   auto patch=[&](float u,float v,float d=0){
    float a=sg*(1.813f+.998f*u-.028f*v);
    float q=.273f+.074f*u+v*(.274f-.024f*u+.077f*(1-abs(2*u-1)));
    return cut.seat(a,q,1.66f+d+1.35f*bell((v-.05f)/.05f));
   };
   R.sheet(34,19,[&](float u,float v){return patch(u,v);},
    [&](float u,float v,V p,V n){float t=2.0f*bell((v-.06f)/.06f)-2.2f*bell((v-.12f)/.07f);
      float washed=3.2f*bell((u-.39f)/.26f)*bell((v-.62f)/.26f);
      float pressure=2.4f*bell((v-.75f+.13f*cosf(pi*u))/.029f);
      return cut.twill(n,t+washed+pressure-1.2f,1.9f+u,v*63);});
   for(float d:{0.f,.045f}){
    float r=d==0?1.09f:.59f;
    V c=navy*(d==0?1.8f:1.5f);
    R.strand(30,[&](float u){return patch(u,d,.84f);},r*k,c,.24f,5);
    R.strand(30,[&](float u){return patch(u,1-d,.85f);},r*k,c,.24f,5);
    for(float v:{d,1-d})R.strand(20,[&](float t){return patch(v,t,.85f);},r*k,c,.25f,5);
   }
  }
 }
 auto fly=[&](float t,float da){
  float tuck=ss(464,465,f)*ss(470,468,f);
  float a=-.063f+.056f*ss(.68f,1.f,t)+da,q=.153f+(.594f-.247f*tuck)*t;
  if(cut.stanceCut())return cut.planted(powf(abs(sinf(a)),.946f),q,sign(a),1)+pn*(1.2f*k);
  return cut.seat(a,q,1.85f);
 };
 R.strand(30,[&](float t){return fly(t,0);},1.73f*k,navy*.58f,.21f,7);
 R.strand(30,[&](float t){return fly(t,.021f);},1.05f*k,navy*1.37f,.26f,6);
 R.strand(30,[&](float t){return fly(t,.072f);},.87f*k,navy*1.23f,.18f,5);
 for(float v:{0.f,1.f}){
  R.sheet(172,5,[&](float u,float t){
   float a=(u-.5f)*tau;
   return mix(cut.leather(a,v),cut.seat(a,v*.152f,-7),t);
  },[&](float,float,V,V n){return V{24,22,24}*(1.05f+.31f*dot(key,n));},true);
 }
 R.sheet(172,19,[&](float u,float v){return cut.leather((u-.5f)*tau,v);},
  [&](float u,float v,V p,V n){
   float a=(u-.5f)*tau;
   float glint=powf(pos(dot(n,unit(V{.63f,-.16f,-.77f}))),17)*24.f;
   glint+=powf(pos(dot(n,unit(V{-.84f,-.04f,-.57f}))),25)*17.f;
   float upper=bell((v-.134f)/.052f)+.86f*bell((v-.85f)/.052f);
   float shade=4*n.x+glint*1.58f+upper*24.4f+21.f*bell((abs(a)-.95f)/.28f)*bell((v-.49f)/.29f)+1.2f*sinf(v*62+a*3)-5.f*ss(.13f,.02f,v)+.78f*fb(a*74.f,v*4.f);
   float grain=(fb(93*a,11*v)-.5f)*4.f;
   float thread=ss(.42f,.74f,sinf(131*a))*(bell((v-.153f)/.035f)+bell((v-.818f)/.031f));
   float sheen=ss(.84f,.97f,abs(n.x))*(4.8f+4.f*pos(-n.y));
   return V(25.5f,24.7f,25.8f)+grey*(shade+grain+thread*9.5f+sheen+cut.stage*22.f);},true);
 for(float sg:{-1.f,1.f})for(float a0:{.47f,1.87f,2.9f}){
  float a=sg*a0;
  R.sheet(12,22,[&](float u,float v){float q=a+(u-.5f)*.112f;float h=2.05f+1.48f*sinf(pi*v);
   return cut.leather(q,mix(-.15f,1.51f,v),h);},[&](float u,float v,V p,V n){
    return cut.twill(n,3.4f+(bell((u-.12f)/.073f)+bell((u-.88f)/.07f))*11.6f,a+u*.1f,v*45.f);});
 }
 auto clasp=[&](float x,float y,float z){return cut.leather(asinf(x/123.f),.515f,z)+pd*y*k;};
 // A hollow rounded buckle, its sprung tongue, keeper and belt holes.
 // A folded hip pushes the clasp into the waistband. Without this the
 // buckle catches the skylight through the cloth of the nearer thigh.
 float inward=ss(459,462,f)*ss(465,464,f)*24.2f;
 auto trim=[&](float x,float y,float z){return clasp(x-2.8f,y,z+4.f-inward);};
 V silver{96,91,87};
 for(float sg:{-1.f,1.f}){
  R.strand(22,[&](float t){return trim(-19.4f+t*38.8f,sg*13.8f,1.2f);},1.8f*k,silver,.74f,9);
  R.line(trim(sg*21.3f,-12,1.2f),trim(sg*21.3f,12,1.2f),1.77f*k,silver,.81f);
  for(float d:{-1.f,1.f})R.strand(8,[&](float t){return trim(sg*(19.4f+1.92f*sinf(.5f*pi*t)),d*(11.9f+1.9f*cosf(.5f*pi*t)),1.2f);},1.78f*k,silver,.66f,8);
 }
 for(float side:{-1.f,1.f}){
  // Polished bevel and a slightly pitted, darker inner edge.
  R.strand(24,[&](float u){return trim(-18+36*u,side*14.1f,2.88f);},.52f*k,
    side<0?V{128,125,122}:V{162,155,146},.39f,6);
  R.line(trim(side*21.6f,-11.f,2.88f),trim(side*21.6f,3.f,2.88f),.5f*k,V{142,139,134},.49f);
 }
 R.line(trim(-2,0,2),trim(21,.2f,2),1.35f*k,silver,.85f);
 R.line(trim(23,-13,2),trim(23,13,2),2.42f*k,V{113,112,107},.94f);
 for(int i=0;i<3;i++)R.ell(trim(35+i*16,0,.33f),pa*(2.02f*k),pd*(1.69f*k),pn*(1.5f*k),V{5,6,10},.55f,10);
}

inline void Body::leg(int j){
 if(f<92||f>=516)return;
 const float sg=j==0?1.f:-1.f,k=scale;
 JeansCut cut(*this);
 V a=pose[lhip+j],kn=pose[lk+j],ank=pose[la+j];
 // Put the leg root inside the acetabulum. The neutral stance is calibrated
 // from the continuous weight transfer, since both knees lie below the crop.
 if(f<107){
  // The camera has cropped both knees. Stage their transfer before the cut
  // so that the standing leg remains loaded as the pelvis turns over it.
  float slope=j?ramp(f,{{88,-.29f},{92,-.53f},{95,-.77f},{97,-.64f},{99,-.54f},{101,-.26f},{102,-.09f},{103,-.03f},{104,.012f},{105,.35f},{106,.83f}}):
                ramp(f,{{88,.08f},{92,.08f},{95,.20f},{97,.23f},{99,.15f},{100,.02f},{101,-.12f},{102,-.19f},{103,-.19f},{104,-.19f},{105,-.21f},{106,-.13f}});
  a=hp+pa*(sg*65*k)+cut.offset(0);
  float bring=ramp(f,{{92,0},{95,0},{98,7},{101,14},{103,23},{105,20},{106,11}});
  a+=X*k*bring*(j==1?1.f:-.38f);
  float z=(kn.z-a.z)/k;
  V dir=unit(V{slope,1,z/274.f},Y);
  kn=a+dir*(293*k);
  ank=kn+dir*(294*k);
 }else{
  a=mix(a,hp+pa*(sg*64*k),.73f);
  // Pull the ball of the femur inside the compressed pelvic mass.
  float tuck=ss(464,465,f)*ss(471,468,f);
  float drawIn=.20f*cut.flight+.24f*cut.cellar+.054f*tuck;
  // The camera crosses the bent knee during the vault and its silhouette
  // sits outside the other thigh. The boots remain on their marked arc.
  kn+=k*cut.sit*(j?V{-11,-23,-14}:V{2,-4,6});
  // On the first scramble the fabric bears down on the nearer knee;
  // the calf stays clear of the wrist as the body rolls away.
  float pressDown=ss(154,159,f)*ss(166,162,f);
  if(!j)kn+=k*pressDown*V{-22,-12,-6};
  kn+=k*tuck*(j?V{-16,-12,0}:V{22,7,0});
  a=mix(a,hp,drawIn)+k*V{-8.f*cut.flight,-2.f*cut.flight-8.f*cut.cellar,0};
 }
 if(min(a.y,min(kn.y,ank.y))>900+116*k)return;
 float angle=dot(unit(kn-a,pd),unit(ank-kn,pd));
 // Ease into the knee over a longer section of the femur and tibia. The
 // inner bend gathers while the patellar side is stretched over the cap.
 Sweep b(a,kn,ank,(47.f+24.f*ss(.9f,-.49f,angle))*k);
 float bent=ss(.94f,-.61f,dot(b.u,b.v));
 float hipFlex=ss(.9f,-.55f,dot(b.u,pd));
 // Parallel transport a seam frame around the bend. This avoids the sudden
 // inversion that a fresh cross product at each knee ring would introduce.
 V axis=unit(pa-b.u*dot(b.u,pa),b.w);
 V seed=unit(cross(b.u,b.w),pn);
 // The leg's bend normal carries the condyles as the knee turns out.
 // Restrict axial twist so a nearly straight knee cannot flip the weave.
 float localRoll=std::clamp(atan2f(dot(axis,seed),dot(axis,b.w)),-pi,pi);
 float bias=ss(.92f,-.08f,angle);
 float offset=asinf(std::clamp(dot(axis,seed),-.998f,.998f));
 float target=localRoll-offset*sign(dot(axis,b.w))*bias*.54f;
 float ax=cosf(target),ay=sinf(target);
 float tension=ss(106,120,f)*ss(162,149,f)+.63f*ss(410,419,f)*ss(454,439,f);
 float accent=ss(460,470,f)*ss(483,475,f);
 float broad=1.f+.055f*tension+.078f*accent+.039f*ss(257,266,f)*ss(312,298,f);
 float legato=1.f+ss(107,121,f)*ss(487,482,f)*.046f;
 const float release=ss(449,457,f)*ss(465,464,f);
 const float drive=ss(411,421,f)*ss(449,439,f);
 const float hold=ss(126,131,f)*ss(145,139,f);
 const float takeOff=ss(143,150,f)*ss(163,154,f);
 // The pair of tilted material folds follows strain at the crotch, the
 // compression fold on the inside of the knee, and the weight at the cuff.
 auto fold=[&](float a,float t,float v){
  float side=sin(a)*sg,front=cos(a);
  float phase=3.45f*side+.44f*sg+1.15f*front;
  float below=(t-.5f)*590;
  float knee=bell((below-7)/59.f);
  float ankle=bell((t-.94f)/.061f);
  float run=sinf(.218f*below+phase+2.3f*cosf(2*a+2.5f*v))+.69f*sinf(.327f*below-1.1f*phase+.32f*sg);
  float fold=run*knee*(1.50f+2.13f*bent)*(.84f-.38f*front);
  float bunched=.73f+hold*.88f+drive*.33f+bent*.47f;
  float rear=ss(.62f,-.39f,front);
  float fan=below+side*(7.5f+4.f*sg)-16.4f*front+6.1f*sinf(3.f*a+sg*.4f);
  float gather=2.35f*bell((fan+43.f)/7.7f)-2.05f*bell((fan+34.f)/5.9f)
             +2.71f*bell((fan+17.f)/6.4f)-2.f*bell((fan+10.f)/6.f)
             +2.1f*bell((fan-26.f)/8.f)-2.f*bell((fan-35.f)/7.f);
  fold+=gather*bunched*(.2f+.53f*rear+.44f*abs(side));
  // The stiff hem breaks across the vamp. Each side keeps its own phase.
  float stack=590*(t-.913f)+9.f*side+10.f*front-3.f*sg;
  fold+=1.95f*bell((stack+17.f)/6.2f)-1.36f*bell((stack+9.f)/5.1f);
  fold+=2.26f*bell((stack-10.f)/6.5f)-1.42f*bell((stack-18.f)/5.f);
  fold+=ankle*(1.98f*sinf(107*t+phase*1.55f)+1.4f*sinf(157*t+phase));
  fold+=(1.5f*sinf(5*a+2*v)+.77f*sinf(8*a-1.7f*sg+7*v))*ss(.44f,.91f,t);
  float d=590*t-14*side+9.f*front+3.1f*sin(2*a+sg*2);
  float major=sin(.125f*d+2.6f*sg+side*.54f);
  float secondary=.57f*sin(.26f*d-1.6f*sg-5.7f*side);
  fold+=(major+secondary)*bell((d-72.f)/65.f)*(.82f+1.05f*hipFlex)*(.49f+.62f*abs(front));
  return fold;
 };
 struct Ring{
  V centre,across,ahead,along,exterior;float run,width,depth;
 };
 const int length=big?172:99;
 vector<Ring> rings(length+1);
 for(int i=0;i<=length;i++){
  float v=float(i)/length;
  V dir=b.tangent(v),across=unit(b.w*ax+cross(dir,b.w)*ay,pa),ahead=unit(cross(dir,across),pn);
  float t=v<b.t0?.5f*v/b.t0:.5f+.5f*(v-b.t0)/(1-b.t0);
  // Sections through the adductors, broad quadriceps, medial knee and
  // two unequal heads of the calf. These are not scaled circular tubes.
  float wide=val(t,{59.f,67.f,68.5f,65.5f,60.f,56.f,51.f,47.f,45.f,42.f,43.8f,43.5f,39.f,37.f,35.8f,37.f,38.6f});
  float deep=val(t,{71.f,82.f,82.f,77.f,69.f,61.f,54.f,49.f,48.7f,45.8f,47.5f,48.2f,42.f,39.f,38.f,37.6f,38.2f});
  wide+=cut.stage*2.7f*bell((t-.215f)/.18f);
  float trouser=broad*mix(1.f,legato,ss(.24f,.76f,t))*mix(1.f,lowerLens(f),.79f*ss(.62f,.98f,t));
  // Preserve width as the moving camera comes underneath the bent knee.
  float tuck=ss(464,465,f)*ss(481,476,f);
  float slide=ss(297,303,f)*ss(319,314,f);
  float dash=ss(140,149,f)*ss(173,160,f);
  float press=ss(.065f,.236f,t)*ss(1.01f,.905f,t);
  trouser*=(1.f+press*(.068f*slide+.064f*dash+.128f*tuck*ss(.055f,.56f,t)));
  float kneePull=bell((t-.50f)/.073f);
  float thighShape=bell((t-.238f)/.219f);
  float cuffShape=ss(.74f,.94f,t);
  float hipShape=ss(.32f,.025f,t);
  float sideKick=release*(j?1.f:.50f);
  float back=ss(441,451,f)*ss(465,464,f)*hipShape;
  float unwrap=ss(464,465,f)*ss(471,468,f);
  // A bent leg foreshortens and the legs come to different distances
  // from the lens. Local scale belongs to the garment, not the joint.
  trouser*=1.f-sideKick*(.062f+.145f*thighShape)+.065f*cut.cellar*press;
  trouser*=1.f+.042f*release*bell((t-.184f)/.23f);
  trouser*=1.f+.036f*drive*thighShape+.052f*drive*kneePull;
  trouser*=1.f-.055f*hold*ss(.18f,.33f,t)+.032f*hold*hipShape;
  trouser*=1.f+.056f*takeOff*ss(.6f,.81f,t)+.095f*slide*ss(.46f,.91f,t);
  trouser*=1.f-.094f*tuck*hipShape-.05f*tuck*press+.042f*tuck*cuffShape;
  trouser*=1.f+unwrap*(.062f-.107f*ss(.49f,.72f,t))+.056f*back;
  trouser*=1.f+(.086f*takeOff+.068f*slide)*bell((t-.722f)/.262f);
  trouser*=1.f+unwrap*(.012f*thighShape+.022f*kneePull);
  // The knees close, then the straighter leg takes the landing.
  float land=ss(471,474,f)*ss(481,477,f);
  trouser*=1.f+land*(.073f*press+.055f*thighShape-.022f*cuffShape);
  trouser*=1.f+.073f*cut.compression*press+.052f*cut.twist*ss(.4f,.81f,t);
  // Gently compress the folded crotch. The cloth on the inside of a
  // bent leg cannot retain the full radius of the outer hamstring.
  deep*=1.f-.11f*hipFlex*hipShape-.07f*bent*kneePull;
  wide*=1.f-.067f*hipFlex*hipShape-.04f*cut.cellar*hipShape;
  V outer=unit(cross(dir,b.w),ahead);
  float cuffDrop=(12.8f-5.f*bent-(j?0.f:10.7f)*cut.reverse)*ss(.91f,.998f,t);
  // The patella is a separate stress point, fabric hangs clear below it.
  float shank=bell((t-.7f)/.10f);
  float calf=bell((t-.648f)/.087f);
  float femur=bell((t-.306f)/.14f);
  float foldPressure=ss(1,.55f,angle);
  V step=across*sg*(2.45f*femur-3.51f*calf+2.4f*shank-1.96f*kneePull);
  step+=ahead*(3.3f*femur-5.2f*calf-2.f*shank+1.8f*kneePull);
  // The knee centre follows the hinge but its visible turning point is
  // towards the patella, away from the pinched cloth behind the joint.
  step+=outer*(kneePull*foldPressure*(7.5f+9.f*bent));
  V p=b.path(v)+k*(dir*cuffDrop+step);
  float blend=ss(.31f,.012f,t);
  trouser*=1.f-blend*(.13f*cut.leap+.093f*cut.rail+.075f*cut.brace);
  trouser*=1.f+.049f*cut.rail*press+.16f*cut.brace*thighShape+
       .087f*cut.sit*ss(.25f,.52f,t)*ss(.94f,.80f,t);
  p+=k*blend*V{-7.f*cut.rail,14.f*cut.rail+16.f*cut.sit+7.f*cut.leap,0};
  p+=k*cut.rail*thighShape*V{-3,9,0};
  p+=k*cut.leap*ss(457,461,f)*ss(465,462,f)*thighShape*V{-2,-6,0};
  trouser*=1.f+cut.brace*ss(.2f,.61f,t)*ss(1.f,.88f,t)*.16f;
  rings[i]={p,across,ahead,dir,outer,t,wide*trouser,deep*trouser};
 }
 auto point=[&](float u,float v){
  auto &p=rings[lroundf(v*length)];
  float a=u*tau,side=sinf(a),front=cosf(a),t=p.run;
  float d=fold(a,t,v);
  float seam=bell((front+.10f)/.048f);
  d+=seam*1.08f+.88f*bell((t-.988f)/.008f);
  float heel=ss(.91f,1.f,t)*(-6.4f*front+2.3f*side*sg+2.f*sinf(3.f*a+.7f));
  float out=dot(p.across*side+p.ahead*front,p.exterior);
  float medial=pos(-side*sg);
  float faces=ss(-.21f,.61f,front);
  float inside=ss(-.12f,-.94f,out);
  float cap=ss(.29f,.94f,out);
  float flexion=ss(.96f,.12f,angle);
  float kneePress=bell((t-.50f)/.073f)*flexion;
  float pad=4.9f*cap-5.7f*inside;
  // Tensor fasciae latae, vastus medialis, patella and upper tibial plane.
  float belly=2.7f*bell((t-.215f)/.112f)*pos(side*sg)*faces;
  belly+=3.2f*bell((t-.397f)/.079f)*medial*(.35f+.65f*faces);
  belly+=3.7f*bell((t-.628f-.043f*medial)/.096f)*ss(.31f,-.64f,front);
  belly+=2.5f*bell((t-.678f)/.154f)*bell((side*sg+.19f)/.26f)*faces;
  belly-=2.4f*bell((t-.574f)/.035f)*(.73f+.42f*medial);
  belly+=1.72f*bell((t-.453f)/.038f)*pos(side*sg);
  float fabric=d+pad*kneePress+belly;
  // Smooth the bunched inner arc instead of letting adjacent cross
  // sections reverse where the hem presses into the folded thigh.
  float gather=1.f-.165f*bent*inside*kneePress;
  float x=side*(p.width+fabric),z=front*(p.depth+fabric);
  float knee=ss(.42f,.53f,t)*ss(.58f,.53f,t);
  if(front>0)z+=2.05f*knee*(1.f-side*side)*gather;
  return p.centre+k*((p.across*x+p.ahead*z)*gather+p.along*heel);
 };
 int m=big?96:60;
 auto dye=[&](float u,float v,V w,V n){
  auto &p=rings[lroundf(v*length)];
  float a=tau*u,t=p.run,side=sinf(a)*sg,front=cosf(a);
  float seam=bell((front+.075f)/.051f)-.63f*bell((front-.001f)/.033f);
  float stress=4.f*bell((t-.255f)/.139f)+6.f*bell((t-.495f)/.073f)+1.56f*bell((t-.775f)/.12f);
  float shadow=8.5f*bell((t-.058f)/.134f)*ss(-.35f,-.98f,side);
  shadow+=2.f*bell((t-.01f)/.051f);
  float y=590*t;
  float crease=y-10.f*side+3.f*sin(3.4f*side+4*t+sg*.76f);
  float abrasion=ss(.25f,.81f,abs(front))*bell((crease-73.f)/73.f);
  float wash=sin(.135f*(y-12.f*side+.56f*sg))+ .56f*cosf(.31f*crease+1.94f*sg);
  float faded=(3.3f*wash+2.f*bell((crease-88)/9.f))*abrasion;
  float whisker=1.78f*fb(a*7+sg,9.8f*t);
  float light=seam*5.5f+stress*(.22f+.78f*pos(front))-shadow+faded+whisker-1.62f;
  light+=11.5f*tension*bell((t-.38f)/.156f)*pos(-front)*ss(-.7f,.25f,n.x);
  light+=2.7f*tension*ss(.55f,.95f,t);
  float under=ss(.43f,-.67f,front);
  float xKnee=y-295.f+side*(7.5f+4.f*sg)-16.4f*front+6.1f*sinf(3.f*a+sg*.4f);
  float creaseShade=bell((xKnee+32.f)/5.9f)+bell((xKnee+8.f)/5.f)+.85f*bell((xKnee-33.f)/5.f);
  float creaseHigh=bell((xKnee+45.f)/7.7f)+bell((xKnee+20.f)/6.4f)+.8f*bell((xKnee-21.f)/8.1f);
  light+=(creaseHigh*4.1f-creaseShade*4.4f)*(.2f+.65f*under+.31f*abs(side))*(1.f+bent*.6f+hold*.65f);
  light+=3.1f*bell((y-103.f)/72.f)*ss(.3f,.87f,abs(front));
  light-=5.45f*ss(.74f,.12f,side)*ss(.265f,.028f,t);
  light+=2.36f*bell((t-.643f)/.088f)*pos(-front);
  light-=3.4f*bell((t-.573f)/.066f)*ss(-.16f,-.8f,side);
  light-=5.7f*ss(.80f,.99f,t)*ss(.01f,-.91f,front);
  light+=release*(j?8.3f:4.2f)*ss(.23f,.55f,t)*ss(.95f,.72f,t);
  light-=ss(125,131,f)*ss(152,143,f)*(9.9f+1.2f*sg)*ss(.365f,.51f,t);
  // Reduce reflected skylight on the tucked-in, far leg. Distinct
  // planes are still readable where the two knees overlap in projection.
  light-=cut.folded*(j==0?5.8f:2.7f)*ss(.84f,.3f,t);
  light+=cut.sit*(j?5.7f:-3.9f)*ss(.12f,.39f,t)*ss(.96f,.65f,t);
  light+=cut.leap*(j?-3.f:2.1f)*ss(.02f,.15f,t)*ss(.65f,.38f,t);
  light+=(t>.98f?-2.9f:0.f);
  return cut.twill(n,light,a,y);
 };
 R.sheet(m,length,point,dye,true);
 // Round and close the proximal return. In a deep tuck this part of the
 // leg can emerge below the pelvis, so an open sweep would leave square holes.
 auto &root=rings[0];
 R.sheet(m,22,[&](float u,float v){
   float a=.5f*pi*v;
   float radius=(50.0f+6.2f*hipFlex-14.f*cut.flight-13.f*cut.cellar-13.f*cut.rail-8.f*cut.leap)*k;
   return root.centre+(point(u,0)-root.centre)*cosf(a)-root.along*(radius*sinf(a));
  },[&](float u,float v,V p,V n){return cut.twill(n,-1.89f-.85f*v,u*tau,-58*v);},true);
 if(ank.y<900+110*k&&ank.y>-110*k){
  auto &end=rings.back();
  R.sheet(m,6,[&](float u,float v){return mix(point(u,1),end.centre-end.along*k*16,v);},
    [&](float u,float v,V p,V n){return navy*(.64f-.22f*v);},true);
  R.strand(m,[&](float u){return point(u,.995f);},1.08f*k,navy*1.38f,.29f,5);
  // Pull the rear sock up under the cuff. The opposite shoe is rolled
  // inwards here, so a full ankle cylinder would pierce the leather.
  float bootFit=j?0.f:cut.reverse;
  R.ell(ank-end.along*(k*12.f*bootFit),end.across*((23-3.5f*bootFit)*k),
        end.along*((35-9*bootFit)*k),end.ahead*((27-6.5f*bootFit)*k),V{21,21,22},.26f,17);
  R.strand(m,[&](float u){return point(u,.983f);},.82f*k,navy*1.42f,.26f,5);
 }
 if(k>.27f && f>=107){
  float m0=j?.7335f:.2665f;
  R.strand(length,[&](float v){return point(m0,v);},.89f*k,navy*1.42f,.28f,5);
  R.strand(length,[&](float v){return point(m0+.0085f,v);},.63f*k,navy*.82f,.27f,5);
 }
}

// Foot markers are the talocrural joint and toe tip. The latter is 100 units
// forward and 36 down in shoe space. Undo that pitch to get the actual sole.
inline void Body::shoes(int j){
 if(f<107) return;
 const float side=j?-1.f:1.f;
 const float rollOver=ss(318,325,f)*ss(335,334,f);
 const float kick=ss(448,456,f)*ss(465,464,f);
 const float sky=ss(464,465,f)*ss(476,471,f);
 const float dash=ss(408,418,f)*ss(452,444,f);
 const float dive=ss(140,148,f)*ss(174,162,f);
 const float vault=ss(257,262,f)*ss(290,281,f);
 const float kneeSlide=ss(294,301,f)*ss(319,311,f);
 const float chamber=ss(159,173,f)*ss(223,212,f);
 const float k=scale*lowerLens(f)*(1.f+dive*.075f+dash*.105f+kick*.132f+
      rollOver*.068f+vault*.102f+kneeSlide*.126f+chamber*.106f-(j==0?.10f:.025f)*sky);
 const V A=pose[la+j],T=pose[lt+j],K=pose[lk+j];
 if((A.y>900+138*k || A.y<-138*k || A.x<-138*k || A.x>1600+138*k))return;
 V d=unit(T-A,pn),sh=unit(K-A,-pd);
 V lift=unit(sh-d*dot(sh,d),unit(-Y+d*d.y,pa));
 constexpr float c=.940887412f, s=.338719469f;
 V along=unit(d*c+lift*s,pn),up=unit(lift*c-d*s,-pd);
 // Supination on the high kick exposes the rubber, then the nearer foot
 // rolls out on the reverse angle. The two shoes read at different depths.
 float bank=(j?.35f:.14f)*kick+(j?.57f:.408f)*sky;
 bank+=ss(461,464,f)*ss(465,464,f)*(j?.103f:.17f);
 bank+=kneeSlide*(j?-.33f:-.23f)+dive*(j?.06f:.085f);
 bank+=.08f*rollOver*side;
 up=rotate(up,along,bank);
 V across=unit(cross(along,up),pa);
 float archFlex=rollOver*ss(324,333,f);
 float skylight=ss(438,458,f)*ss(480,470,f);
 float soleVisible=ss(-.38f,.45f,up.z);
 // One shared last defines every layer, including both closed ends of the sole.
 // The arch curls up on its medial side, the toe box is rounder than the heel.
 auto width=[](float t){
  float w=val(t,{24.4f,26.3f,26.2f,25.1f,23.6f,24.8f,28.1f,30.1f,31.4f,30.4f,28.1f,26.1f,23.f});
  return w*sqrtf(pos(1-sq(pos(1-t/.145f))))*sqrtf(pos(1-sq(pos(1-(1-t)/.168f))));
 };
 auto cap=[&](float t){
  float deflection=8.5f*archFlex*sq(ss(.6f,1.f,t));
  return 6.6f*ss(.74f,1.f,t)+2.3f*ss(.078f,0.f,t)+deflection;};
 auto sidewall=[&](float t,float x){
  return (x*width(t)*(1-.038f*x*side*bell((t-.42f)/.19f)) + side*(1.6f*bell((t-.47f)/.21f)-2.65f*ss(.53f,1.f,t)));};
 // The free foot points away from the shin. Perspective shortens its
 // visible depth well before the viewer can see the opposite side.
 float farSole=j?0.f:sky;
 auto pos3=[&](float t,float x,float h){
  return A+((t*(144.f+9.f*farSole)-39.f)*along+
      across*(sidewall(t,x)*(1.f-.146f*farSole))+up*((cap(t)+h)*(1.f-.066f*farSole)))*k;
 };
 auto instep=[&](float t,float x){
  float height=val(t,{50.f,55.f,58.f,62.f,62.f,58.f,47.f,40.5f,33.f,29.f,24.f,20.f,15.f});
  height+=2.4f*ss(.18f,.42f,t)*(1-ss(.55f,.71f,t));
  height*=sqrtf(pos(1-sq(pos(1-t/.045f))))*sqrtf(pos(1-sq(pos(1-(1-t)/.096f))));
  float crown=powf(pos(1-powf(abs(x),2.63f)),.49f);
  float toeBump=2.5f*bell((t-.839f)/.115f);
  height+=toeBump;
  float crease=.95f*bell((t-.705f+.043f*x)/.018f)+1.25f*bell((t-.674f+.038f*x+.026f*x*x)/.017f);
  float fold=(1.8f+.73f*archFlex)*bell((t-.65f+.035f*x)/.016f);
  float ridge=2.6f*bell((t-.308f)/.075f)*ss(.51f,.92f,abs(x));
  return -32.f+(height-crease-fold+ridge)*crown;
 };
 auto upper=[&](float t,float x){return pos3(t,x,instep(t,x));};
 auto bottom=[&](float t,float x){
  float arch=4.1f*bell((t-.415f)/.105f)*(1-.41f*side*x);
  float edge=1.25f*ss(.822f,.994f,abs(x));
  return -44.f+arch+edge+1.13f*ss(.30f,.33f,t)*ss(.35f,.33f,t);};
 int length=big?74:45;
 int span=big?32:22;
 V shoe=mix(V{24,24,25},V{43,42,41},skylight);
 shoe+=V{5.f,5.f,5.6f}*(dive+kneeSlide);
 float dusty=skylight*(.78f+.22f*soleVisible);
 V rubber=mix(V{26,26,27},V{78,76,73},dusty);
 if(j==0)rubber+=V{1,1,1}*(kick*4.5f-sky*24.f);
 V keyLight=unit(key+F*.56f);
 R.sheet(span,length,[&](float u,float t){return upper(t,-cosf(u*pi));},
  [&](float u,float t,V w,V n){
   float x=-cosf(u*pi);
   float glint=powf(pos(dot(n,keyLight)),21.f)*22.f;
   glint+=9.5f*ss(.6f,.94f,abs(n.x))*(.64f+.36f*pos(-n.y));
   glint+=1.85f*sin(37.f*t+.72f*x)*ss(.43f,.8f,t);
   float scuff=1.50f*(fb(t*47,9*u)-.5f);
   float heel=.85f+.15f*ss(.19f,.27f,t);
   float seam=bell((t-.36f-.12f*abs(x))/.012f)*ss(.4f,.77f,abs(x));
   return shoe*(heel*(.87f+.32f*dot(key,n))-.21f*seam)+grey*(glint+scuff+3*ss(.26f,0.f,abs(n.z)));
  });
 R.sheet(24,length+16,[&](float u,float t){float x=u*2-1;return pos3(t,x,bottom(t,x));},
  [&](float u,float t,V p,V n){
   float x=2*u-1;
   float land=.65f+.35f*ss(.41f,.72f,t);
   float wear=3.2f*bell((t-.68f)/.24f)+2.4f*bell((t-.12f)/.13f);
   float herring=cosf(2*pi*(18.4f*t+abs(x)*.45f));
   float edge=ss(.79f,.93f,abs(x));
   float tread=-ss(.65f,.93f,herring)*5.4f*land*(1.f-edge);
   float scuff=4.3f*(fb(19*x,63*t)-.5f)*land;
   float joint=-8.f*bell((t-.318f)/.027f)+2.8f*bell((t-.293f)/.017f);
   float heelBand=2.9f*bell((t-.087f)/.03f)+1.65f*bell((t-.76f)/.09f);
   return rubber*(.94f+.14f*dot(key,n))+grey*(joint+scuff+wear+tread+heelBand-9.f*edge);});
 for(float edge:{-1.f,1.f}){
  R.sheet(length,11,[&](float t,float v){
   float width=edge*(1+.036f*sinf(v*pi)+.019f*bell((v-.83f)/.087f));
   return pos3(t,width,mix(bottom(t,edge),-32.f,v));},
   [&](float t,float v,V q,V n){
    float bead=3.6f*bell((v-.84f)/.08f)-3*bell((v-.65f)/.062f);
    float crease=2.7f*bell((v-.08f)/.036f)-3.1f*bell((v-.60f)/.066f);
    float frontBand=4.1f*bell((t-.63f)/.36f)*(v-.16f);
    V sideRubber=mix(V{24.5f,23.9f,24.3f},V{53.3f,52.8f,51.9f},skylight);
    sideRubber+=grey*(j?5.5f:-11.f)*sky;
    return sideRubber*(.99f+.18f*dot(key,n))+grey*(bead+crease+frontBand+1.6f*skylight);
   });
  if(big){
   R.strand(48,[&](float t){return pos3(t,edge,-31.95f);},.88f*k,V{46,45,45},.25f,6);
   R.strand(48,[&](float t){return pos3(t,edge*1.012f,bottom(t,edge)+1.62f);},.6f*k,rubber*.96f,.21f,6);
   R.strand(22,[&](float v){float x=edge*(.46f+v*.52f);return upper(.36f+.12f*abs(x),x)+up*.26f*k;},.6f*k,V{37,36,35},.14f,6);
  }
 }
 // Five cross-laces and two lapped leather facings follow the double-curved vamp.
 if(k>.18f){
  for(int i=0;i<5;i++){
   float t=.396f+.047f*i;
   R.strand(11,[&](float z){float x=(z*2-1)*.53f;
     return upper(t+side*x*.022f,x)+up*k*(1.1f+1.45f*bell(x/.24f));},
     1.82f*k,V{39.f,37.5f,38},.36f,6);
  }
  for(float edge:{-1.f,1.f})R.strand(9,[&](float z){
    return upper(.38f+.214f*z,edge*(.35f+.11f*z))+up*.86f*k;},
    1.f*k,V{22,21,22},.33f,5);
 }
}
}

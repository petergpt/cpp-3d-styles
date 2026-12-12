#pragma once
#include "model.hpp"

// An asymmetric silver quiff. All lengths are in the head sculptor's units.
// Each guide grows from a follicle, turns over a roll, and combs back down
// the scalp. The fine fibres and the rolls share a continuous growth field.
namespace silver_groom {

struct Dice {
 uint32_t x=9133;
 F next(){x^=x<<13;x^=x>>17;x^=x<<5;return F(x>>8)*(1.f/16777216.f);}
 F sign(){return next()*2-1;}
};
inline V arc(V a,V b,V c,V d,F k) {
 return b+.5f*k*((c-a)+k*(2*a-5*b+4*c-d+k*(3*b-a-3*c+d)));
}
template<int K> inline V curve(const V (&q)[K],F u){
 F h=sat(u)*(K-1);int j=min(K-2,int(h));
 return arc(q[max(0,j-1)],q[j],q[j+1],q[min(j+2,K-1)],h-j);
}
template<int M,int K>inline V ribbon(const V (&q)[M][K],F u,F v){
 F h=sat(u)*(M-1);int j=min(M-2,int(h));
 return arc(curve(q[max(0,j-1)],v),curve(q[j],v),curve(q[j+1],v),curve(q[min(M-1,j+2)],v),h-j);
}

// The roots sit just inside the frontal bone. On the brow the crest rolls
// forward before turning over, hanging lower where it meets the right temple.
inline V wave(F u,F v) {
 static constexpr V comb[][8]={
  {{-53,-53,38},{-61,-68,49},{-67,-80,45},{-66,-90,22},{-64,-94,-16},{-66,-73,-60},{-61,-34,-83},{-55,19,-72}},
  {{-47,-62,42},{-57,-72,58},{-64,-92,60},{-60,-106,36},{-53,-110,-12},{-49,-92,-63},{-46,-48,-92},{-41,14,-89}},
  {{-39,-68,49},{-46,-76,67},{-53,-94,75},{-47,-113,54},{-32,-120,3},{-31,-104,-53},{-31,-69,-91},{-28,15,-100}},
  {{-26,-70,56},{-33,-75,74},{-37,-94,84},{-27,-112,66},{-12,-123,18},{-9,-113,-47},{-16,-70,-96},{-12,14,-105}},
  {{-13,-71,63},{-19,-75,81},{-17,-94,89},{-7,-108,74},{7,-120,22},{12,-109,-39},{4,-70,-97},{4,12,-107}},
  {{0,-72,64},{-3,-77,83},{6,-94,90},{14,-105,73},{26,-114,22},{30,-105,-38},{22,-67,-94},{22,15,-101}},
  {{11,-73,63},{14,-79,86},{26,-90,89},{38,-100,69},{48,-105,25},{49,-95,-36},{40,-63,-87},{38,17,-94}},
  {{21,-74,62},{26,-81,83},{38,-87,86},{52,-89,69},{62,-92,26},{64,-79,-28},{55,-57,-75},{53,17,-82}},
  {{29,-72,58},{36,-78,79},{46,-77,82},{63,-76,62},{75,-76,24},{76,-65,-26},{67,-40,-65},{63,18,-70}},
  {{36,-66,54},{42,-68,72},{54,-64,75},{70,-61,55},{83,-59,19},{84,-50,-23},{76,-32,-58},{69,16,-59}},
  {{41,-54,56},{47,-55,68},{59,-52,67},{74,-47,49},{88,-42,15},{87,-33,-24},{80,-18,-49},{71,20,-52}},
  {{50,-40,55},{54,-40,62},{66,-38,56},{77,-34,37},{89,-30,7},{87,-23,-23},{78,-12,-43},{70,19,-47}},
  {{56,-35,45},{60,-32,54},{70,-31,47},{79,-30,31},{87,-26,5},{84,-20,-22},{77,-7,-41},{68,16,-47}}
 };
 V p=ribbon(comb,u,v);
 // Feather the inward-facing end where the part meets the rounded temple.
 if(u<.18f){
  F fill=smooth(.18f,0.f,u)*bell(v-.49f,.22f);
  p.x-=2.8f*fill;
  p.y+=5.f*fill;
 }
 // The short central peak is pushed down by the longer, reversed wave.
 F roots=smooth(.36f,0.f,v);
 p.y+=roots*(5.2f*bell(u-.34f,.14f)-2.15f*bell(u-.55f,.095f)+2.1f*bell(u-.82f,.13f));
 p.x+=roots*(2.35f*bell(u-.58f,.082f)-1.3f*bell(u-.77f,.14f));
 p.z+=roots*(4.6f*bell(u-.54f,.13f));
 // Continue the long curl into the temple, rounding the exposed rim.
 F turn=smooth(.78f,.995f,u);
 p.y+=turn*(.3f*bell(v-.22f,.19f)-5*bell(v-.64f,.21f));
 p.x-=turn*2.f*bell(v-.2f,.21f);
 p.y+=3.5f*bell(v-.33f,.165f)*bell(u-.25f,.16f);
 F crest=bell(v-.526f,.195f)*bell(u-.363f,.39f);
 p.y-=3.3f*crest;
 p.y-=6.5f*smooth(.38f,.09f,v)*bell(u-.32f,.25f);
 p.x+=.78f*sinf(91*u)*bell(v-.057f,.061f);
 p.y+=1.89f*sinf(116*u+.9f*sinf(61*u))*bell(v-.075f,.078f);
 p.x+=3.9f*smooth(.29f,.01f,v)*bell(u-.63f,.32f);
 p.x+=4.17f*bell(v-.247f,.149f)*bell(u-.32f,.38f);
 p.y-=2.56f*smooth(.29f,.03f,v)*bell(u-.18f,.41f);
 p.y+=2.76f*bell(u-.56f,.14f)*smooth(.24f,.08f,v);
 p.y+=.84f*sinf(73*u+sin(19*u)+.3f*v)*bell(v-.07f,.073f);
 p.y-=3.9f*bell(u-.7f,.21f)*bell(v-.155f,.146f);
 p.z+=.96f*bell(v-.11f,.14f)*sinf(u*137);
 p.y-=3.8f*smooth(.69f,.25f,v)*bell(u-.61f,.36f);
 p.y-=4.25f*bell(v-.24f,.22f)*bell(u-.78f,.21f);
 p.z+=13.f*smooth(.80f,1.f,v)*bell(u-.42f,.47f);
 p.y-=6.f*smooth(.8f,1.f,v);
 return p;
}

// The part lies well off centre. On one side a buoyant roll flicks out,
// on the other the longer fringe casts a soft shadow onto the straight comb.
inline V wing(F u,F v,int side) {
 static constexpr V comb[][6]={
  {{48,-59,42},{54,-76,44},{62,-84,27},{65,-87,-2},{64,-80,-45},{52,-33,-78}},
  {{49,-57,45},{58,-67,54},{73,-74,31},{78,-73,-7},{72,-60,-51},{59,-17,-78}},
  {{55,-46,43},{62,-54,53},{79,-60,37},{87,-60,0},{82,-45,-43},{67,-5,-71}},
  {{55,-36,45},{65,-42,51},{80,-47,34},{89,-43,-2},{83,-25,-44},{73,13,-60}},
  {{57,-27,43},{67,-30,47},{81,-33,29},{89,-26,-1},{83,-10,-36},{70,29,-54}},
  {{58,-17,44},{67,-19,41},{76,-20,25},{84,-12,-4},{78,3,-33},{69,40,-53}},
  {{60,-6,39},{67,-8,38},{73,-7,24},{79,0,-5},{74,14,-34},{66,51,-49}},
  {{62,5,33},{67,3,33},{71,3,23},{74,6,1},{70,21,-34},{60,55,-45}}
 };
 V p=ribbon(comb,u,v);
 if(side>0){
  p.y+=smooth(.81f,.18f,u)*(17.f+3.1f*sinf(v*3.f))+5.f*bell(u-.59f,.32f);
  p.x+=2.6f*bell(v-.48f,.3f)*bell(u-.46f,.31f);
  p.z-=5.f*bell(u-.26f,.32f);
  p.y+=(v-.31f)*24.f*bell(v-.36f,.45f)-7*bell(v-.08f,.19f)*bell(u-.46f,.45f);
  p.y+=9.f*smooth(.12f,.46f,v)*bell(u-.45f,.46f);
  p.x-=3.4f*bell(v-.48f,.37f)*smooth(.28f,.65f,u);
  p.z+=4.f*bell(u-.66f,.32f)*bell(v-.13f,.23f);
 }else{
  p.y-=5.3f*bell(v-.47f,.38f)*bell(u-.17f,.22f);
  p.x-=8.5f*smooth(.32f,.00f,u)*bell(v-.44f,.34f);
  p.y+=6.1f*bell(u-.33f,.35f)*bell(v-.54f,.28f);
  p.y+=(.28f-v)*9*bell(u-.57f,.4f)*bell(v-.29f,.29f);
  p.x+=3.4f*bell(v-.51f,.22f)*bell(u-.29f,.27f);
  p.x-=3.5f*bell(v-.31f,.23f)*smooth(.37f,.76f,u);
  p.x+=3.1f*bell(v-.25f,.21f)*smooth(.51f,.12f,u);
  p.y-=4.8f*bell(v-.41f,.23f)*smooth(.42f,.12f,u);
 }
 p.y-=4.f*bell(v-.41f,.29f)*smooth(.68f,.96f,u);
 p.x-=5.7f*smooth(.60f,.99f,u)*bell(v-.41f,.29f);
 p.z-=5.4f*smooth(.58f,1.f,u)*bell(v-.14f,.29f);
 p.x-=15.f*smooth(.71f,1.f,v)*smooth(.43f,1.f,u);p.x*=side;return p;
}
inline V sideburn(F u,F v,int side){
 // At the lobe, grow the short tips directly from an arc of the skull.
 // Root and tip are buried a fraction of a unit in the surface, so that
 // the finer hairs emerge softly rather than leaving a floating hard edge.
 F top=-35+u*7;
 F bottom=29.2f+6.5f*bell(u-.42f,.28f)-4.1f*u+(side<0?-2.5f:2.1f);
 F y=mix(top,bottom,v)+1.83f*sin(18*u+v*8)*smooth(.63f,.93f,v);
 auto ring=radiusAt(y);
 F tuck=smooth(.56f,.98f,v);
 F a=mix(1.018f+.051f*tuck,1.582f-.159f*tuck,u)+.052f*sinf(v*5.f+u*1.15f)+.112f*v;
 F c=cosf(a);
 F body=smooth(.035f,.52f,v)*smooth(1.04f,.76f,v);
 F width=ring.rx*(1-.026f*smooth(16.f,59.f,y));
 F x=width*sinf(a)+body*(1.8f+1.7f*bell(u-.55f,.38f))-.51f;
 F z=(ring.front+ring.back)*.5f+((ring.front-ring.back)*.5f)*(c+.31f*c*(1-c));
 z+=1.8f*body-1.6f+smooth(.3f,0.f,u)*.8f;
 return {side*x,y,z};
}
inline V nape(F u,F v){
 F a=(2*u-1.f)*1.54f;
 F t=cosf(a),l=sinf(a);
 F y=-64+v*(98+32*bell(abs(a)-1.12f,.55f)-26*bell(abs(a)-1.54f,.12f));
 F x=l*(79+4*sinf(v*pi)-14*sq(v)-5*sq(v*v));
 F z=-17-t*(69+21*sinf(v*pi)-42*sq(v))-14*sq(v)+11*smooth(.87f,1.f,v)*bell(abs(a)-.63f,.67f);
 x+=2.7f*sinf(3.f*v+1.5f*a);
 return {x,y,z};
}
// This lock goes over the part, curls down and finally turns up at the tip.
// Its shaded lower edge is exposed most strongly from the lower camera.
inline V forelock(F u,F v){
 static constexpr V locks[][9]={
  {{-33,-75,64},{-23,-88,84},{-4,-103,81},{23,-107,72},{45,-98,65},{67,-76,52},{80,-62,28},{86,-51,9},{83,-44,-22}},
  {{-26,-73,66},{-16,-86,91},{4,-99,89},{26,-99,84},{44,-87,79},{60,-68,71},{73,-53,53},{82,-45,23},{89,-33,-16}},
  {{-16,-73,70},{-8,-84,91},{10,-94,95},{30,-94,90},{46,-82,82},{56,-62,76},{69,-48,62},{83,-41,26},{88,-35,-14}},
  {{-5,-72,72},{0,-81,91},{14,-89,94},{29,-89,90},{43,-77,85},{54,-56,77},{65,-42,63},{80,-39,35},{88,-33,-7}},
  {{1,-72,72},{6,-80,90},{17,-86,92},{29,-85,89},{40,-75,82},{51,-51,75},{62,-37,64},{78,-36,40},{88,-31,0}},
  {{6,-72,71},{11,-79,87},{18,-83,88},{29,-82,85},{38,-70,78},{48,-47,72},{60,-35,60},{74,-34,41},{88,-29,4}},
  {{9,-73,67},{15,-78,84},{22,-80,81},{29,-78,79},{36,-68,75},{46,-45,70},{59,-34,59},{73,-35,39},{85,-30,7}}
 };
 V p=ribbon(locks,u,v);
 F leadingEdge=smooth(.83f,1.f,u);
 p.y-=3.05f*bell(v-.67f,.31f);
 p.y-=1.8f*bell(v-.29f,.19f);
 p.x-=4.5f*bell(v-.39f,.27f)*smooth(.19f,.92f,u);
 p.x-=7.5f*smooth(.32f,.09f,v);
 p.y-=leadingEdge*bell(v-.37f,.27f)*1.1f;
 p.z-=9.2f*leadingEdge*bell(v-.34f,.29f);
 p.z-=4.1f*bell(u-.31f,.28f)*bell(v-.145f,.12f);
 p.z+=1.7f*bell(u-.5f,.39f)*bell(v-.365f,.18f);
 p.z-=6.f*smooth(.35f,.12f,u)*bell(v-.3f,.29f);
 p.y+=1.25f*sinf(27*v+11*u)*bell(v-.6f,.29f)+1.05f*sinf(v*15-u*10);
 p.z+=1.5f*sinf(19*u+12*v)*smooth(.06f,.29f,v);
 return p;
}
// The short comb over the ear tucks forward into the darker back locks.
inline V behind(F u,F v,int side) {
 static constexpr V rows[][6]={
  {{74,-30,-7},{78,-10,-10},{75,2,-14},{67,22,-19},{65,40,-21},{57,54,-23}},
  {{74,-41,-23},{79,-15,-27},{76,2,-28},{73,24,-29},{66,46,-32},{54,65,-32}},
  {{70,-53,-45},{77,-29,-47},{75,0,-47},{72,21,-46},{61,48,-43},{49,69,-36}},
  {{60,-55,-66},{66,-28,-70},{65,-4,-70},{60,20,-68},{52,47,-58},{45,63,-44}},
  {{46,-58,-81},{54,-29,-86},{51,-2,-89},{47,20,-77},{44,37,-66},{40,51,-52}},
  {{25,-70,-90},{32,-41,-99},{30,-14,-100},{29,9,-95},{27,29,-78},{26,42,-62}},
  {{-3,-63,-92},{-2,-36,-101},{0,-12,-106},{2,10,-96},{2,23,-81},{2,32,-66}}
 };
 V p=ribbon(rows,u,v);
 p.x=side*(p.x-5*bell(u-.09f,.21f)*bell(v-.38f,.2f));
 p.x-=side*6.6f*smooth(.52f,.89f,v)*bell(u-.25f,.33f);
 p.x-=side*8.9f*smooth(.78f,1.f,v)*bell(u-.25f,.33f);
 p.y+=(side>0?5.4f:1.2f)*smooth(.49f,1.f,v)*bell(u-.25f,.27f);
 p.z+=4.f*smooth(.64f,1.f,v)*bell(u-.25f,.24f);
 p.z+=3.7f*smooth(.74f,1.f,v)+4.3f*bell(u-.16f,.25f)*smooth(.51f,.91f,v);
 p.y+=1.f*bell(u-.26f,.19f)*smooth(.51f,.94f,v);
 p.y+=1.74f*sinf(u*44.f+v*7.f)*smooth(.8f,1.f,v);
 p.z+=7.4f*smooth(.83f,1.f,v)*bell(u-.37f,.19f);
 return p;
}

enum Zone {Front,Left,Right,Lear,Rear,Back,TailL,TailR,Curl};
inline V lock(Zone s,F u,F v){
 if(s==Curl)return forelock(u,v);
 if(s==TailL||s==TailR)return behind(u,v,s==TailL?-1:1);
 if(s==Front)return wave(u,v);
 if(s==Left||s==Right)return wing(u,v,s==Left?-1:1);
 if(s==Back)return nape(u,v);
 return sideburn(u,v,s==Lear?-1:1);
}
inline V outer(V p){return V{p.x,(p.y+16)*.91f,(p.z+4.f)*.89f}.unit();}
inline F streak(F u,F v) {
 return .54f*sinf(174*u+2.6f*sinf(7*u+8*v)+1.52f*sinf(32*u-13*v))+
        .26f*sinf(352*u+2.f*cosf(33*u+8*v)+.66f*cosf(35*v))+
        .2f*sinf(511*u+.82f*cosf(425*u+16*v)+.75f*sinf(13*v+46*u));
}
// Correlated clumps. The two scales have different pitches, so the little
// splits in a curl occasionally meet, diverge or disappear into its base.
inline F grain(int x,int y){
 uint32_t k=uint32_t(x)*0x8543be35u+uint32_t(y)*0xd7a710c5u;
 k^=k>>15;k*=0xb4f89a4du;k^=k>>17;
 return F(k>>8)*(2.f/16777216.f)-1.f;
}
inline F variation(F x,F y){
 int i=int(floorf(x)),j=int(floorf(y));
 F f=x-i,g=y-j;f=f*f*(3-2*f);g=g*g*(3-2*g);
 return mix(mix(grain(i,j),grain(i+1,j),f),mix(grain(i,j+1),grain(i+1,j+1),f),g);
}
inline F bundles(Zone s,F u,F v){
 F k=F(s)*31.4f;
 F wobble=.78f*sinf(16*v+7*u)+.42f*sinf(31*v+28*u)+.22f*sinf(46*v+22*u);
 F a=variation(27*u+.71f*wobble+k,5*v);
 F b=variation(64*u+1.44f*wobble+k,12*v+1.4f*a);
 F c=variation(117*u+2.35f*wobble+k,19*v+.8f*b);
 F trough=smooth(-.04f,-.58f,b);
 F intensity=10*a+12*b+10*c-14*trough+2.55f;
 F streng=(s==Front?.39f+.34f*smooth(.26f,.67f,u):(s==Curl?.5f:.62f));
 return intensity*streng;
}
inline V strandColor(Zone s,F u,F v,F delta){
 F l=179;
 if(s==Curl){
  l=175+8*bell(v-.58f,.21f)-7*bell(v-.38f,.2f);
  l-=35*smooth(.245f,.045f,v);
  l+=4*spot(u-.32f,v-.15f,.32f,.14f);
  l-=19*bell(v-.33f,.22f)*smooth(.70f,.995f,u);
  l-=12*bell(v-.4f,.26f)*smooth(.86f,1.f,u);
  l-=11*bell(v-.7f,.26f)*smooth(.83f,.994f,u);
  l-=14*smooth(.72f,1.f,v);
  l+=6*sinf(36*u+5*v+1*sinf(v*18));
 }else if(s==TailL||s==TailR){
  l=135-20*v-15*bell(v-.47f,.41f)+9*bell(u-.16f,.19f)-16*bell(v-.2f,.15f);
  l+=9*sinf(25*u+3*v);
 }else if(s==Front){
  l=178+1.5f*smooth(.05f,.59f,u)-4*bell(u-.79f,.14f)-6*bell(u-.17f,.15f);
  l-=12*bell(u-.04f,.084f)+9*bell(u-.56f,.064f)*bell(v-.48f,.19f);
  l+=5.f*bell(v-.24f,.13f);
  l-=(44+28*bell(u-.64f,.17f))*smooth(.286f,.045f,v);
  l-=17*spot(u-.565f,v-.166f,.086f,.09f);
  l+=10*spot(u-.73f,v-.205f,.14f,.11f);
  l-=5*bell(u-.75f,.19f)*sinf(192*u+24*v);
  l-=smooth(.51f,.95f,v)*28;
 }else if(s==Back){
  l=143+9*bell(v-.16f,.35f)-13*v;
 }else if(s==Lear||s==Rear){
  l=145+24*smooth(.39f,.8f,v)-15*u-12*bell(v-.28f,.29f)-23*smooth(.8f,1.f,v);
 }else{
  l=(s==Left?164.f:170.f)-15*smooth(.41f,.95f,v)-16*smooth(.4f,.04f,v);
  l+=7*bell(v-.4f,.17f);
  if(s==Right){
   l-=26*bell(u-.48f,.145f)*bell(v-.39f,.38f);
   l-=8*bell(u-.67f,.27f);
   l-=11*bell(u-.53f,.22f)*bell(v-.45f,.34f);
  }
  else l-=8*bell(u-.07f,.09f);
 }
 F combing=bell(v-.43f,.34f);
 F flow=36*u+3*sinf(9*v+u*4)+1.5f*sinf(16*v+5*u)+.81f*sinf(27*u-12*v);
 F lowlight=bell(cosf(flow),.35f);
 l-=combing*(3*sinf(flow)+5*lowlight-1.7f);
 if(s==Front)l-=7.1f*combing*bell(cosf(19*u+3.1f*sinf(8*v+1.3f*u)),.25f);
 F body=smooth(.03f,.23f,v)*smooth(1.f,.69f,v);
 F irregular=bundles(s,u,v);
 l+=irregular*(.27f+.54f*body);
 if(s==Front){
  l-=6*bell(v-.4f,.19f)*bell(u-.5f,.16f);
  l-=13*spot(u-.51f,v-.437f,.092f,.054f);
  l-=9*spot(u-.72f,v-.39f,.19f,.13f);
 }else if(s==Curl){
  l-=5+16*bell(v-.58f,.2f)*bell(u-.915f,.17f);
  l-=5*spot(u-.2f,v-.3f,.14f,.18f);
 }else if(s==Rear||s==Lear)l-=5;
 F warmth=sat((170-l)*.029f+.35f);
 l+=delta*.82f;
 return {l+7+2*warmth,l-.5f,l-5.f-3*warmth};
}
// Mid-scale combing marks displace the surface in stable material coordinates.
// Small colour and twist differences then separate the individual locks.
inline V combed(Zone s,F u,F v){
 F heading=bell(u-.69f,.32f);
 F action=s==Front?(.5f+.8f*heading):.71f;
 F ripple=action*(.008f*sinf(18*v+11*u)+.0035f*sinf(29*v+16*u)+.003f*sinf(42*v-13*u));
 F h=smooth(.02f,.3f,v)*smooth(1.f,.65f,v);
 V p=lock(s,sat(u+h*ripple),v);F k=streak(u,v);
 if(s==Front){
  F crest=smooth(.21f,.57f,v)*smooth(.9f,.61f,v);
  p.y+=crest*(1.35f*sinf(47*u+7*sinf(v*6.f)+2*sinf(26*v+18*u))+1.1f*sinf(13*u-v*17));
 }
 if(s==Left||s==Right){
  F comb=1.9f*bell(v-.43f,.27f);
  p.y+=comb*(sinf(38*u+4*v+.7f*sinf(18*v))+.51f*sinf(19*u-13*v));
 }
 F fringe=s==Front?1.f:(s==Curl?.42f:.74f);
 F swell=smooth(0,.12f,v)*smooth(1,.75f,v);
 V n=outer(p);
 p+=n*(fringe*swell*(1.08f*k+.94f*sinf(56*u+2*sinf(15*u+4*v)+9*v)));
 return p;
}
inline void closeScalp(Mesh&m){
 m.grid(120,29,Hair,[](F u,F v){
  F a=(u*2-1)*pi;F h=abs(a);
  F start=-79+5*bell(a-.08f,.39f)+21*smooth(.45f,.95f,h)+47*smooth(.85f,1.38f,h)+7*smooth(1.26f,1.53f,h)+27*smooth(1.69f,2.1f,h)-12*smooth(2.07f,2.82f,h);
  F y=mix(-108.98f,start,v);auto sec=radiusAt(y);
  F puff=1.2f+3.8f*smooth(.97f,.65f,v);
  V p{(sec.rx+puff)*sinf(a),y,(sec.front+sec.back)*.5f+((sec.front-sec.back)*.5f+puff)*cosf(a)};
  F g=139+4*cosf(23*a+6*v)+8*smooth(1.f,.79f,v);
  return Node{p,{},V{g+9,g,g-7},2,1,0};
 });
}
inline void shell(Mesh&m,Zone s,int U,int H){
 int start=(int)m.v.size();
 const bool reversed=(s==Front||s==Left||s==Lear||s==Back);
 m.grid(U,H,Hair,[s](F u,F v){
  V p=combed(s,u,v);F d=streak(u,v);
  V col=strandColor(s,u,v,13*d+5.2f*sinf(80*u+3*sinf(9*v)));
  return Node{p,{},col,4+2*d,1,0};
 },reversed);
 for(int i=start;i<(int)m.v.size();i++){
  auto &q=m.v[i];V radial=outer(q.p);
  if(q.n.dot(radial)<-.18f)q.n=q.n*(-1.f);
  q.n=mix(q.n,radial,s==Curl?.68f:.47f).unit();
  if(s==Curl){
   F t=smooth(62.f,81.f,q.p.z);
   q.n=mix(q.n,radial,.27f*t).unit();
  }
 }
}

inline void fibers(Mesh&m,Zone s,int count,int steps,Dice&dice){
 // Each group shares a parent guide. Sibling filaments diverge by small
 // amounts near the root and separate again at the tip.
 struct Knot{V p,n,c;F glint;};
 for(int group=0;group<count;group++){
  F ua=dice.next();F va=dice.next()*.71f;
  if(group%5==0)va=.003f;
  F reach=.18f+dice.next()*.35f;
  F shear=.055f*dice.sign(),phase=2*pi*dice.next();
  F pop=9.f*dice.sign();int family=4+int(dice.next()*6);
  bool stray=(group%11==0 || (s==Front && group%7==4));
  F curl=(stray?5.64f:1.27f)*(.4f+dice.next());
  if(s==Front&&ua>.48f) shear+=.018f;
  if(s==Curl){va*=.88f;reach=.32f+.4f*dice.next();curl*=.61f;}
  if(s==Lear||s==Rear){reach=.43f+.4f*dice.next();va*=.48f;}
  for(int k=0;k<family;k++){
   F u0=sat(ua+.011f*dice.sign()),v0=sat(va+.02f*dice.sign());
   F du=shear+.009f*dice.sign(),dv=min(reach*(.85f+.29f*dice.next()),1.f-v0);
   F brightness=pop+17.f*dice.sign()+10.f*dice.sign();
   F phase2=phase+.48f*dice.sign();
   F width=(.072f+.131f*dice.next())*(stray?.65f:1.f);
   F lift=curl*(.44f+.88f*dice.next());
   Knot q[25];
   for(int j=0;j<=steps;j++){
    F t=F(j)/steps;
    F u=sat(u0+t*du+.005f*sinf(5*t+phase)+.0017f*sinf(t*12+phase2));
    F v=sat(v0+dv*t);V p=combed(s,u,v);V n=outer(p);
    F w=sinf(pi*t);
    F offset=lift*w+.35f*sinf(9*t+phase2)+.16f;
    if((s==Front||s==Curl)&&v<.22f){
     F wave=bell(u-.45f,.32f);
     p.z+=wave*(3.68f+lift*1.3f)*smooth(.20f,.02f,v);
     p.y+=wave*(4.43f+lift*2.37f)*smooth(.16f,.025f,v);
    }
    if(s==Lear||s==Rear)offset*=.67f;
    p+=n*offset;
    F shimmer=4*sinf(12*t+phase)+5*cosf(t*8+phase2);
    F d=brightness+shimmer+8*streak(u,v)-5*(1-w);
    q[j]={p,n,strandColor(s,u,v,d),3.4f+4.8f*w};
   }
   for(int j=0;j<=steps;j++){
    F t=F(j)/steps;
    V tangent=(q[min(j+1,steps)].p-q[max(j-1,0)].p).unit();
    V side=q[j].n.cross(tangent).unit();
    V n=tangent.cross(side).unit();
    F w=width*(1-.92f*t*t)*(.78f+.22f*smooth(0,.18f,t));
    int h=int(m.v.size());auto&pt=q[j];
    m.v.push_back({pt.p-side*w,mix(n,pt.n,.62f).unit(),pt.c-gray(2),pt.glint,1,0});
    m.v.push_back({pt.p+side*w,mix(n,pt.n,.62f).unit(),pt.c+gray(2),pt.glint,1,0});
    if(j){m.tri.push_back({h-2,h,h+1,Hair});m.tri.push_back({h-2,h+1,h-1,Hair});}
   }
  }
 }
}
} // namespace silver_groom

inline void silver(Mesh&m){
 using namespace silver_groom;
 int start=int(m.v.size());
 m.v.reserve(start+405000);m.tri.reserve(m.tri.size()+425000);
 closeScalp(m);
 shell(m,Back,68,32);shell(m,TailL,52,24);shell(m,TailR,52,24);shell(m,Left,86,38);shell(m,Right,86,38);
 shell(m,Lear,42,15);shell(m,Rear,42,15);
 shell(m,Front,212,65);shell(m,Curl,76,65);
 Dice dice;
 fibers(m,Back,82,12,dice);fibers(m,Left,236,14,dice);
 fibers(m,Right,290,14,dice);fibers(m,Lear,94,12,dice);fibers(m,Rear,132,12,dice);
 fibers(m,Front,736,17,dice);
 fibers(m,Curl,189,18,dice);
 fibers(m,TailL,53,13,dice);fibers(m,TailR,56,13,dice);
 // A sweep laid sideways by the comb, slightly flattened at the peak.
 // Transform the thin filaments and the volume beneath them together.
 for(int i=start;i<int(m.v.size());++i){
  auto&q=m.v[i];auto&p=q.p;
  F cap=smooth(-43,-105,p.y)*smooth(-55,18,p.z);
  F fringe=cap*smooth(-103,-71,p.y);
  p.x+=6.7f*cap-8.3f*fringe+3.1f*spot(p.x+61,p.y+50,18,33);
  p.y-=1.47f*cap+4.62f*fringe;
  F rack=smooth(-41,-92,p.y)*smooth(-72,33,p.z);
  p.x+=rack*(3.1f+3.21f*smooth(-52,1,p.x));
  p.y-=3.1f*spot(p.x-1,p.y+94,24,27);
  p.y+=1.46f*spot(p.x-40,p.y+76,23,14);
  p.x+=4.32f*spot(p.x+75,p.y+26,19,24);
  p.y+=3.4f*spot(p.x+77,p.y+48,20,20);
  // A soft curve at the temple. Let the longest tips tuck under the
  // swept-back hair above the ear instead of hanging out from the head.
  F tail=smooth(-17,-65,p.z)*smooth(-18,45,p.y);
  p.x*=1-.064f*tail;
  p.z+=3.2f*tail;
  p.y-=1.6f*tail;
  F temple=smooth(-35,-5,p.y)*smooth(43,25,p.y)*smooth(52,78,abs(p.x));
  p.x*=1.f-.031f*temple;
  p.z-=2.6f*cap;
  F depth=spot(p.x-37,p.y+75,13.6f,16.4f)*smooth(38,57,p.z);
  F part=spot(p.x-8.73f-.37f*(p.y+108),p.y+109,17,4.67f)*smooth(79,45,p.z);
  q.albedo+=gray(1.12f*cap-4.4f*spot(p.x-23,p.y+83,36,13)-9.3f*depth-24.6f*part);
  q.albedo+=V{-4.2f,-1.5f,.76f} + gray(-4.6f*smooth(-24,66,p.y));
  // Carry the front wave all the way into the part. Its overhang is
  // visible edge-on, so move the guide shells and all filaments together.
  F comb=smooth(16,55,p.z)*spot(p.x-3.f,p.y+89.f,54.f,25.f);
  F hock=smooth(10,36,p.z)*spot(p.x-43,p.y+57,22,30);
  p.x+=comb*(.31f*(p.y+83.f)+4.43f)-hock*1.7f;
  p.y+=comb*(3.31f-.047f*p.x)+hock*.63f;
  p.z+=comb*7.13f+hock*1.73f;
  p.y+=1.72f*smooth(35,72,p.z)*spot(p.x-15,p.y+69,23,18);
  p.x-=2.62f*spot(p.x+64,p.y+13,16,33);
  q.albedo+=gray(6.2f*comb+3.4f*cap+3.46f*hock);
  // The outside of the wave is convex where it leaves the part, then
  // reverses direction under gravity. Fold the guide and fibres together.
  F vertical=smooth(-38,-85,p.y);
  F top=smooth(-77,-112,p.y);
  F hairline=smooth(12,61,p.z)*bell(p.y+74,23);
  F split=spot(p.x-31,p.y+71,18,26)*smooth(29,74,p.z);
  p.x-=3.7f*split;
  p.x-=smooth(40,77,p.x)*vertical*(3.6f+1.55f*top);
  p.x+=1.61f*spot(p.x+69,p.y+57,12,34);
  p.y+=top*(1.3f+5.7f*smooth(8,70,p.x)+3.9f*smooth(-31,-62,p.x));
  p.y-=2.45f*hairline*bell(p.x+6,33);
  p.y+=3.27f*split;
  p.z-=2.51f*split;
  q.albedo+=gray(5.1f*top+3.3f*hairline-6.15f*split);
  // The broad wave catches daylight unevenly. The flyaways and the
  // patches below them move together so the grain never swims in motion.
  F v1=variation(p.x*.105f+p.y*.019f,(p.y+.41f*p.x)*.047f+.016f*p.z);
  F v2=variation((p.x-.2f*p.z)*.041f,(p.y+.17f*p.z)*.21f);
  q.albedo+=gray(6.8f*v1+3.97f*v2);
  p.y+=(1.16f*v1+.58f*v2)*smooth(-21,-104,p.y);
  p.x+=2.13f*smooth(8,35,p.y)*smooth(20,-32,p.z)*smooth(47,74,abs(p.x))*(p.x<0?1:-1);
 }
}

// Diffuse transmittance under the rolled fringe. Evaluate at an unposed
// skin point before applying the room light. Above the temporal ridge the
// occluder is close to the scalp, so its penumbra is short and soft.
inline F silverShadow(V p){
 using namespace silver_groom;
 if(p.y>43 || p.z<8)return 1.f;
 F x=p.x,y=p.y;
 F b=std::abs(x);
 F front=smooth(12,46,p.z);
 F root=-73.2f-3.3f*bell(x-19,15)+5.6f*bell(x+10,17);
 F straight=.151f*smooth(root+18,root-4,y)*smooth(57,28,b);
 F crescent=spot(x-29-.42f*(y+66),y+66,10.3f,16.5f);
 F overhang=spot(x-32-.56f*(y+56),y+56,14.3f,18.5f);
 F deep=.253f*crescent+.146f*overhang;
 F temple=.115f*spot(b-58-.22f*(y+34),y+31,9.4f,28.f);
 F edge=.104f*spot(b-63,y-7,6.2f,23.f);
 F part=.116f*spot(x+49,y+55,15,12);
 F cast=front*(straight+deep+part)+(temple+edge)*smooth(8,26,p.z);
 return 1.f-std::min(.397f,cast);
}


// One rest shape for the address. The crown and the two swept wings were
// fitted together from different turns of the same head. Each group moves
// its shell, roots and flyaways together, before any camera projection.
inline void addressGroom(Mesh& m){
 using namespace silver_groom;
 struct Guide {V centre,radius,shift;};
 constexpr Guide guides[]={
    {{-58.000f,-69.000f,16.000f},{27.000f,27.000f,74.000f},{-4.129f,-10.321f,0.620f}},
    {{-22.000f,-114.000f,10.000f},{31.000f,30.000f,77.000f},{-8.098f,2.443f,4.528f}},
    {{22.000f,-109.000f,9.000f},{32.000f,28.000f,72.000f},{2.457f,-0.518f,-2.396f}},
    {{57.000f,-87.000f,0.000f},{27.000f,29.000f,74.000f},{-0.584f,-5.291f,-5.302f}},
    {{-79.000f,-29.000f,13.000f},{21.000f,38.000f,68.000f},{-0.265f,-1.361f,-0.222f}},
    {{78.000f,-33.000f,11.000f},{23.000f,44.000f,75.000f},{-0.224f,-0.033f,-2.375f}},
 };
 for(auto& q:m.v){
   auto& p=q.p;F x=p.x,y=p.y,z=p.z;
   V shift={};
   for(auto a:guides){
    V r=p-a.centre;
    F fall=sq(r.x/a.radius.x)+sq(r.y/a.radius.y)+sq(r.z/a.radius.z);
    if(fall<6.5f)shift+=a.shift*expf(-fall);
   }
   F fringe=smooth(40,78,z)*spot(x-11,y+83,42,24);
   F curl=smooth(47,76,z)*spot(x-43,y+58,26,26);
   F wing=spot(x+68,y+24,25,38)*smooth(2,30,z);
   F tail=spot(x-66,y-24,23,46)*smooth(9,-39,z);
   F temple=spot(x-62,y-12,18,29)*smooth(12,38,z);
   F cap=smooth(-41,-89,y);
   p+=shift*.86f;
   p.x-=fringe*(8.9f+.131f*(y+83))+curl*2.56f;
   p.y+=fringe*(3.32f+.021f*x)+.43f*curl;
   p.z+=fringe*4.32f+curl*4.7f;
   F body=smooth(12,57,z)*spot(x+24,y+77,31,16);
   p.y+=5.3f*body;
   p.x-=6.1f*body;
   p.x+=2.3f*wing-1.8f*temple-6.2f*tail;
   p.y+=9.9f*wing+2.53f*temple+13.f*tail;
   F nape=spot(x-55,y-40,31,26)*smooth(-13,-40,z);
   p.y+=17.9f*nape;
   p.x-=3.9f*nape;
   // A soft mass of hair at the collar, swept behind the helix.
   F lock=smooth(10,52,y)*smooth(23,-11,z)*smooth(18,36,x);
   p.x-=lock*(1.03f+.087f*(y-17));
   p.y+=lock*(3.11f+4.4f*sinf(x*.47f+z*.15f));
   p.z-=lock*(6.4f+5.4f*variation(z*.15f,x*.4f));
   p.y-=4.7f*lock*bell(z+25,31);
   F combed=smooth(5,42,y)*smooth(30,2,z)*smooth(26,66,x);
   p.x-=2.4f*combed;
   p.y+=1.3f*sinf(.98f*x+.77f*z)*combed;
   p.z-=1.6f*combed;
   p.x+=3.7f*spot(x-48,y+86,32,23);
   p.y+=3.41f*spot(x+26,y+102,34,16);
   p.y+=3.87f*spot(x+1,y+104,45,24);
   p.y-=3.33f*spot(x+40,y+86,27,22);
   p.y-=2.13f*spot(x+19,y+69,20,14)*smooth(19,70,z);
   p.x-=2.33f*spot(x-39,y+66,28,34)*smooth(26,68,z);
   p.x+=3.36f*spot(x-58,y+42,21,31)*smooth(0,38,z);
   p.y-=3.28f*spot(x+4,y+65,42,14)*smooth(22,71,z);
   p.y+=4.64f*spot(x+18,y+101,32,17);
   p.x-=5.6f*spot(x-32,y+62,24,27)*smooth(16,72,z);
   F wave=spot(x-7,y+75,53,31)*smooth(14,76,z);
   p.z+=4.47f*wave;
   p.x-=4*wave;
   p.y+=1.81f*spot(x+56,y+45,20,29);
   p.x-=.81f*spot(x+59,y+38,16,28);
   p.z+=1.91f*spot(x-59,y-9,21,31)*smooth(11,31,z);
   p.y-=2.3f*spot(x-42,y+83,28,21);
   p.z+=3.6f*wing+3.8f*temple;
   p.y+=cap*(.21f*sinf(x*.48f+y*.14f)+.37f*variation(x*.21f+y*.2f,z*.06f));
   F slope=.27f*y+.07f*z-.08f*x+1.17f*sinf(.092f*x-.049f*y);
   F comb=variation(slope,x*.025f)+.51f*variation(slope*2.3f,z*.055f);
   F part=spot(x-17,y+81,12,7)*smooth(46,80,z);
   F shades=(14.f*comb-4.4f)*lock+2.4f*fringe+3.7f*body+13.2f*wing+21.6f*temple-10.8f*part;
   shades+=cap*(6.3f*comb+3.1f*variation(.13f*x,.33f*z));
   shades-=5.7f*wave+5.33f*spot(x-39,y+53,23,18);
   shades+=2.4f*cap+4.51f*wing;
   shades+=combed*(13.6f*variation(.38f*x-.063f*y+.09f*z,.013f*y)+5.43f*variation(1.44f*x-.081f*y+.09f*z,.06f*y));
   shades+=(5.9f*variation(x*.3f+.11f*y,y*.04f)+4.8f*variation(x*.3f-.12f*z,y*.06f))*wave;
   // Back-combed front edge. Three-quarter views constrain the break
   // of the curl separately from the tuck of the roots behind it.
   F brow=smooth(42,68,p.z);
   F lift=brow*spot(p.x+6,p.y+66,45,23);
   F breakLine=brow*spot(p.x-28,p.y+59,20.6f,26);
   F capLine=spot(p.x-19,p.y+92,34,17)*smooth(23,68,p.z);
   p.y-=4.2f*lift+2.6f*breakLine;
   p.y+=2.16f*spot(p.x+7,p.y+66,21,15)*brow;
   p.y-=3.51f*spot(p.x+53,p.y+84,20,22)*smooth(0,30,p.z);
   p.x-=3.41f*spot(p.x+53,p.y+84,18,24)*smooth(0,30,p.z);
   p.x+=9.2f*breakLine+2.17f*lift+3.56f*capLine;
   p.z+=2.54f*breakLine;
   F tuck=spot(p.x+61,p.y+22,23,33)*smooth(-2,37,p.z);
   p.x+=4.96f*tuck;
   p.y+=4.21f*tuck;
   F turn=spot(p.x-71,p.y-16,18,22)*smooth(1,24,p.z);
   p.y+=5.16f*turn;
   p.x-=.58f*turn;
   p.z+=1.95f*turn;
   F roll=spot(p.x+38,p.y+84,30,24)*smooth(-11,55,p.z);
   p.x-=3.11f*roll;
   p.y-=1.74f*roll;
   shades-=7.36f*breakLine+1.92f*lift;
   shades+=7.94f*turn;
   F tips=smooth(15,41,p.y)*smooth(25,-3,p.z)*smooth(36,54,p.x);
   F grain=variation(.54f*p.x+.12f*p.y+.09f*p.z,.045f*p.y);
   p.x+=tips*(2.25f*grain-3.65f);
   p.z-=3.3f*tips;
   p.y+=tips*(grain*4.12f+3.8f);
   shades+=tips*(21*grain+.86f);
   shades+=6.9f*spot(p.x-11,p.y+87,65,25)*smooth(19,75,p.z);
   shades+=4.73f*turn;
   q.albedo+=gray(shades)+V{1.58f,.48f,-.21f};
 }
}

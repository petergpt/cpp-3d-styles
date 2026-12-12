#pragma once
#include "../finale/features.hpp"
#include "../finale/silver.hpp"
// Live expression controls. Local displacements are in millimetres.
// The eyes anticipate the head turn by a few frames. The cheek and lip
// controls respond later, at foot or palm contact. Everything deforms in
// the skull's coordinates, including the crease between the brows.
struct Expression {
 F gazeX,gazeY,open,brow,effort;
 F focus,alarm,brace,air,glance,fall;
 static Expression at(F t){
  auto beat=[&](F a,F b,F c,F d){return smooth(a,b,t)*smooth(d,c,t);};
  F aim=beat(238,250,276,289)+beat(344,363,375,384);
  F land=beat(282,290,299,307)+beat(310,318,325,334);
  F lean=beat(380,392,402,414);
  F alert=beat(375,382,388,395)+beat(414,419,424,434);
  F turn=beat(413,419,428,443);
  F run=beat(422,431,449,459);
  F fall=beat(462,466,473,482);
  F shock=beat(464,465,470,477);
  F blink=bell(t-286.6f,1.10f)+bell(t-401.5f,1.45f)+bell(t-456.9f,1.10f);
  F bracing=beat(257,261,268,275)+beat(279,283,286,289)
            +beat(354,363,374,378)+beat(391,394,402,417)+beat(446,451,460,466);
  F glance=beat(414.5f,417.9f,421.1f,425.6f);
  F focus=sat(.82f*aim+.46f*lean+.87f*land+.45f*bracing+.58f*run);
  F strain=sat(.39f*aim+.75f*bracing+.69f*land+.55f*run+.97f*fall);
  return {
   1.7f*aim+2.1f*land-3.45f*turn-1.2f*run-1.35f*glance-1.4f*fall,
   2.25f*aim+1.3f*land+1.7f*lean-1.15f*run+1.1f*fall-.60f*alert,
   clamp(.86f-.24f*focus+.15f*alert-.13f*bracing-.11f*fall-.88f*blink,.025f,1.07f),
   1.95f*aim-.84f*bracing+2.65f*alert+2.78f*run+2.42f*shock,
   strain,focus,alert,bracing,run,glance,fall};
 }
 // Lift one arch, lower its inner end, narrow the eyelid and tense the
 // muscles that pull the lip on the near side. The ears remain rigid.
 V expression(V p)const{
  if(p.z<37||p.y < -55||p.y > 101)return p;
  const F u=fabsf(p.x),side=p.x<0?-1.f:1.f;
  F front=smooth(37,67,p.z);
  F arch=spot(u-31,p.y+14,20,7.4f);
  F outer=spot(u-43,p.y+12,14,8);
  F pinch=spot(u-13,p.y+10,10,9);
  F tension=spot(u-25,p.y-11,20,8.5f);
  F lip=spot(u-20,p.y-59,12,9.5f);
  F mouth=spot(p.x,p.y-60,26,11);
  F chin=spot(p.x,p.y-81,25,14);
  F jaw=spot(u-43,p.y-56,17,24);
  F corner=spot(u-25,p.y-50,9,14);
  F flare=spot(u-13,p.y-31,6,7);
  F dx=-(1.18f*focus+.48f*glance)*pinch+1.66f*effort*flare;
  dx+=1.85f*effort*jaw-1.9f*brace*lip-1.25f*fall*lip;
  F dy=-arch*(brow+side*(1.46f*alarm-.37f*focus))-outer*(1.1f*alarm+.6f*air);
  dy+=pinch*(1.35f*focus+.75f*brace+.4f*air);
  dy-=.91f*effort*tension;
  dy+=lip*(1.25f*brace+.17f*air+.42f*glance-side*(.64f*glance+1.05f*air-1.5f*fall));
  dy-=.85f*effort*corner;
  F dz=pinch*(1.16f*focus+.66f*air)+.65f*arch+1.4f*effort*tension;
  dz+=1.3f*effort*corner+1.95f*effort*flare+1.07f*brace*chin;
  dz+=mouth*(2.0f*glance+1.4f*brace-.90f*air);
  // Give the eye socket a touch of upward tension in the sprint.
  dy-=1.42f*air*spot(u-31,p.y+2,21,15);
  dy+=1.14f*air*spot(u-7,p.y-29,16,15);
  dz-=2.45f*air*spot(u-6,p.y-77,29,27);
  return p+V{dx*side,dy,dz}*front;
 }
};

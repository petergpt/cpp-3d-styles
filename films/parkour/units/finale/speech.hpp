#pragma once
#include "acting.hpp"
namespace modelling {
// These are muscle and jaw keys, not a sequence of meshes. The sculpt remains
// continuous through the labial stops and the moment he takes off.
struct Delivery {
 F span,open,upper,drop,lean,slide,profile,bow,incisor,purse,pinch,tongue,lower;
};
#include "delivery.inc"
struct Speech {
 bool on=false;
 F f=0,weight=0,up=0,drop=0,lean=0,sway=0,profile=1,bow=0,incisor=0;
 F leftBrow=0,rightBrow=0,reach=0,flare=0,focus=0,raise=0,vergence=0;
 F purse=0,press=0,tongue=0,lower=0,jaw=0,offset=0,cheek=0,blink=0;
 F pullL=0,pullR=0,chin=0,phrase=0,awe=0;
 Speech(performance::Expression&e,F t,bool live):f(t){
  using performance::cue;
  if(!live || t<0 || t>=94)return;
  on=true;
  weight=smooth(94,88,t);
  int a=std::min(89,int(t)),b=std::min(89,a+1);
  auto at=[&](F Delivery::* key){
   int l=std::max(0,a-1),r=std::min(89,b+1);
   return hermite(delivery[l].*key,delivery[a].*key,delivery[b].*key,delivery[r].*key,sat(t-a));
  };
  F w=weight;
  e.q=mix(e.q,max(0.f,at(&Delivery::open)),w);
  e.wide=mix(e.wide,at(&Delivery::span),w);
  up=at(&Delivery::upper);drop=at(&Delivery::drop);lean=at(&Delivery::lean);
  sway=at(&Delivery::slide);profile=at(&Delivery::profile);bow=at(&Delivery::bow);
  incisor=max(0.f,at(&Delivery::incisor));purse=at(&Delivery::purse);
  press=at(&Delivery::pinch);tongue=at(&Delivery::tongue);lower=at(&Delivery::lower);
  e.teeth=mix(e.teeth,sat(incisor/6.7f),w);
  e.round=mix(e.round,purse,w);
  e.showLower=mix(e.showLower,lower,w);
  // The lower teeth continue their arc behind the lip seal. The visible
  // aperture cannot drive the jaw directly, particularly on "about Mac".
  jaw=cue(t,{{0,1.8},{5,1.8},{8,2.25},{12,1.7},{15,2.3},{18,4.95},{21,1.5},
       {26,.6},{32,.35},{35,1.4},{38,1.95},{42,.6},{46,1.4},{49,2.9},{54,1.05},{58,.94},
       {61,3.29},{63,3.6},{66,5.3},{68,5.9},{71,6.2},{74,7.3},{77,5.24},{81,5.28},{84,5.96},{88,1.7},{93,0}});
  offset=cue(t,{{0,0},{9,1.75},{14,3.1},{18,4.16},{22,3.22},{28,1.4},{35,.53},
          {41,.38},{49,2.7},{55,1.7},{62,2.4},{68,2.28},{73,1.91},{80,1.62},{86,1.05},{93,0}});
  cheek=cue(t,{{0,0},{5,.04},{7,.21},{11,.72},{15,.97},{18,.93},{24,.71},{28,.34},
        {32,.08},{36,.025},{40,-.07},{46,-.04},{51,.08},{60,.02},{65,-.1},{69,-.05},
        {74,.03},{78,-.08},{81,-.15},{85,.01},{89,.16},{93,0}});
  // A lip can seal while the corners are still under tension. Separate
  // those two gestures, including the pressure of the tongue against the
  // lower incisors. The upper row never rides with the mandible.
  drop+=.42f*cue(t,{{0,1.05},{4,1.6},{8,1.61},{13,1.8},{18,2.1},{22,1.79},{27,1.01},{31,1.42},
        {36,1.65},{41,2.24},{47,1.64},{53,1.1},{59,.43},{66,1.03},{70,1.55},{74,.46},{80,.37},{85,.68},{89,.4}});
  up+=cue(t,{{0,.15},{5,.36},{10,-.29},{18,-.43},{23,-.43},{29,-.38},{35,-.18},{44,.02},{63,.19},{74,-.02},{82,-.5},{92,0}});
  e.q+=w*cue(t,{{0,0},{5,0},{7,-.98},{11,-.73},{14,-.13},{18,1.85},{22,-.22},{26,-.83},{33,0},{36,-.28},{39,1.6},
       {42,.88},{49,1.03},{54,.76},{58,.43},{63,0},{66,.72},{69,0},{71,0},{74,1.36},{77,-.04},{81,-.73},{84,1.1},{88,0}});
  e.q=max(0.f,e.q);
  e.wide-=w*(.32f+.57f*cheek+1.15f*purse);
  incisor=std::min(e.q,incisor*(1.087f+.041f*cheek));
  e.clench*=1-.28f*w;
  e.brow+=w*(.113f*e.clench-.062f*cheek);
  e.smile=mix(e.smile,cheek,w);
  drop-=1.91f*purse;
  lean-=.45f*purse;
  e.q*=1-.059f*purse;
  // The stop releases into the vowel from one side, then the
  // commissures draw in for the sibilant while the jaw carries on.
  e.wide-=w*cue(t,{{0,.46},{5,.05},{10,.64},{18,.53},{27,1.16},{35,.14},{39,.81},{44,1.39},
         {50,1.46},{57,1.72},{63,.17},{68,.02},{74,1.82},{77,1.04},{81,.63},{84,1.6},{88,.42}});
  e.q=max(0.f,e.q+w*cue(t,{{0,0},{6,0},{8,.59},{13,-.51},{16,.17},{18,.15},{22,.03},
        {26,-.65},{32,-.32},{36,.11},{39,1.16},{41,.76},{44,.22},{49,.94},{52,.33},{59,.17},{63,0},
        {66,-.16},{69,0},{71,0},{73,-.94},{74,-1.52},{76,-.37},{79,.17},{81,.58},{84,-1.19},{88,.26}}));
  incisor*=cue(t,{{0,1},{8,1.01},{12,.9},{18,.91},{24,.89},{30,.91},{34,.90},{39,.9},{46,.79},
        {48,.77},{55,.74},{59,.77},{62,.93},{68,1.f}});
  up+=cue(t,{{0,0},{8,-.29},{13,.27},{18,.18},{24,.31},{32,-.14},{36,.16},{39,.21},{48,-.24},
        {53,-.23},{61,.34},{70,.36},{74,-.23},{77,-.15},{82,.27},{86,-.23},{89,0}});
  // Reprojection of the two commissures against their independent
  // trajectories. The left side releases first on the long consonant.
  pullL=cue(t,{{0,1.07},{5,.52},{8,-1.4},{12,-.7},{17,-.33},{21,-.25},{28,-.65},
        {32,-.79},{38,-1.5},{43,-1.75},{48,-2.14},{53,-1.91},{59,-1.46},{63,-.61},
        {67,-1.73},{72,-2.19},{74,-2.3},{77,-1.7},{80,-.54},{81,-.35},{84,-1.4},{88,-1.75},{93,0}});
  pullR=cue(t,{{0,.12},{5,-.08},{8,-.96},{13,-.49},{18,.21},{23,.42},{28,-.43},{32,-.98},
        {37,-.7},{41,-.69},{45,-.73},{49,-1.04},{53,-1.29},{59,-.54},{63,.15},
        {68,-.9},{72,-1.33},{74,-1.14},{77,-.27},{81,1.45},{84,-.35},{89,-.65},{93,0}});
  chin=cue(t,{{0,.78},{7,1.51},{14,1.54},{18,1.18},{22,2.22},{26,2.55},{31,.66},{37,.63},
        {41,1.24},{46,2.41},{52,1.92},{56,1.64},{60,2.96},{64,3.47},{68,2.41},{73,3.38},
        {76,2.78},{81,2.55},{84,1.93},{88,.32},{93,0}});
  phrase=cue(t,{{0,0},{31,0},{36,.32},{43,.77},{47,1},{55,.74},{60,.21},{64,0}});
  awe=cue(t,{{0,0},{70,0},{75,.16},{78,.43},{81,1},{82,.97},{84,.26},{87,0}});
  F release=cue(t,{{0,0},{5,0},{7,.51},{9,.16},{13,.21},{16,.94},{18,1.63},{21,1.12},{24,.18},
          {26,1.21},{29,.11},{31,.46},{35,0},{38,-.61},{42,.23},{44,.14},{49,-.51},
          {54,-.25},{60,.66},{63,0},{65,0},{67,-.65},{69,0},{71,0},{74,-1.22},{77,.18},{80,-.08},{81,.43},{83,-.14},{87,-.43},{89,0}});
  release+=cue(t,{{0,0},{11,0},{16,.33},{18,.71},{21,.17},{27,0},{39,.1},{43,.18},
       {48,.61},{52,.88},{57,.16},{61,0},{70,0},{74,-.81},{77,.02},{81,-.13},{84,-.18},{88,0}});
  if(e.q>.5f)e.q=max(.03f,e.q+w*release);
  up+=cue(t,{{0,.41},{7,-.14},{12,.05},{18,.47},{25,.4},{31,-.52},{36,.44},{40,.61},{43,.69},
          {49,.21},{53,.15},{58,0},{60,-.26},{63,.4},{66,-.02},{73,-.07},{77,-.04},{81,.83},{84,.17},{88,-.03}});
  e.wide-=w*(awe*.82f+.34f*phrase+.87f*cheek);
  sway+=.6f*awe+.59f*e.alert;
  pullL-=.56f*e.alert;
  pullR+=.22f*phrase;
  up+=.175f*cheek+.21f*phrase;
  incisor+=cue(t,{{0,0},{7,.03},{10,.26},{18,.25},{23,0},{30,.2},{39,.21},{46,.56},{51,.52},
           {57,.36},{59,.67},{60,.35},{61,0},{73,0},{76,.54},{77,.85},{78,.74},{79,.31},{80,0}});
  // The left frontalis tenses sooner. The right brow holds while the
  // outside of the left one relaxes. All distances here are millimetres.
  leftBrow=w*cue(t,{{0,1.4},{6,.66},{11,-1.67},{17,-1.36},{24,.04},{31,1.51},{37,.99},{43,.43},{59,.4},
             {62,.06},{65,.95},{71,-1.15},{76,-1.03},{84,-.6},{88,-1.38},{93,0}});
  rightBrow=w*cue(t,{{0,.55},{7,1.09},{12,1.22},{19,.21},{24,.56},{31,1.59},{35,.98},{42,-.57},{56,-.18},
             {61,-.62},{65,.68},{69,.38},{75,1.97},{81,1.92},{85,1.33},{90,0}});
  reach=w*cue(t,{{0,.42},{7,1},{17,1.18},{26,.98},{32,.63},{39,.34},{59,.22},{68,.82},{77,1},{89,.72}});
  focus=w*cue(t,{{0,-.78},{5,-.27},{8,-1.16},{12,-.55},{16,-1.38},{20,-1.49},{24,-1.43},{29,-.7},
           {34,-.63},{39,-.92},{49,-.83},{63,-.51},{67,-.69},{73,-.35},{80,-.18},{85,-.37},{89,0}});
  vergence=w*cue(t,{{0,.16},{8,-.34},{15,-.41},{25,-.48},{34,-.55},{46,-.32},{64,-.32},
           {68,-.38},{76,-.56},{81,-.47},{88,-.29}});
  raise=w*cue(t,{{0,.11},{6,.28},{12,.79},{18,.86},{24,.74},{31,.14},{36,.11},{42,.43},{52,.48},
           {59,.29},{67,.12},{70,-.06},{75,.11},{82,.43},{88,.15}});
  e.eye+=w*(1-e.blink)*cue(t,{{0,.2},{6,.2},{12,.68},{19,.71},{26,.62},{31,.55},{36,1.12},
           {40,.91},{44,1},{53,.85},{61,.43},{65,-.33},{69,-.67},{74,-.34},{83,-.91},{87,.18}});
  // Nostril exposure follows the small tip toward the light. This is
  // independent of the large opening of the lower lip on the vowel.
  flare=w*cue(t,{{0,.39},{7,.22},{14,.09},{18,.02},{25,.08},{31,.31},{35,.21},
            {40,.0},{49,.07},{59,.08},{63,.15},{68,.68},{73,.94},{81,1},{87,.6},{93,0}});
  blink=cue(t,{{0,0},{32,0},{35,.06},{36,.18},{37,.12},{39,0},{85,0},{87,.14},{88,.44},{90,.78},{92,.22},{94,0}});
 }
 F height(F x,F span)const{
  F u=std::clamp(x/span,-1.f,1.f),r=abs(u),r2=u*u;
  F cupid=(.22f+.23f*purse)*bell(x-1.3f,3.95f)-(.12f+.16f*purse)*bell(abs(x)-5.6f,3.1f);
  F angle=lean+.35f*cheek-.28f*press;
  F lobe=-.47f*bell(x+18,8)*cheek+.46f*bell(x+7,13)*press;
  F corner=(1.32f*press+.58f*cheek)*smooth(.48f,.99f,r);
  F hollow=(.92f-.47f*cheek)*bell(x-3.1f,4.3f)*purse;
  F muscle=(u<0?pullL:pullR)*smooth(.14f,.93f,r);
  return up+lobe+corner+hollow+muscle+(drop-1.54f*purse-.64f*press)*(.27f*r2+.73f*powf(r,4.85f))+angle*u+cupid+bow*4*r2*(1-r2);
 }
 F aperture(F t,F opening)const{
  F dome=1-powf(abs(t),2.78f-.19f*purse-.83f*phrase-.83f*awe);
  F tension=profile*.42f+.265f+.125f*purse;
  return opening*powf(max(0.f,dome),tension)*(1.f+.024f*t+.006f*sinf(7*t)-.105f*t*phrase+.029f*cheek*t-.041f*awe*t);
 }
};
} // namespace modelling

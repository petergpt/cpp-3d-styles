#pragma once
#include "cinema.h"
#include "../finish/type.h"
// When the remembered wave withdraws, it exposes an inlaid line in the real pavement.
struct Bronze {
 Letterpress tc{"舊海岸線","Songti-TC-Bold",220,.16f};
 Letterpress en{"FORMER SHORELINE","Baskerville-SemiBold",160,.105f};
 float lettering(float x,float y)const{
  if(abs(x)>.327f||abs(y)>.091f)return 0.f;
  return max(tc.mask(x,-y+.030f,.27f),en.mask(x,-y-.039f,.522f));
 }
};
float rounded(float x,float y,float a,float b,float r){
 x=abs(x)-a+r;y=abs(y)-b+r;
 return sqrtf(sq(max(0.f,x))+sq(max(0.f,y)))+min(max(x,y),0.f)-r;
}
struct Waterprint:Frame{
 const Bronze &sign;
 float time,sec,pp,detail,withdrawal;
 float sunPos,edgeLight;
 Waterprint(const Bronze& b,int w,int h,float t,float jx,float jy):Frame(w,h),sign(b){
  time=t;sec=7.5f*t;
  float travel=sm(.024f,.87f,t),tilt=sm(.22f,.98f,t);
  float yaw=.482f-.261f*sm(.005f,.94f,t);
  V look(.09f-.137f*travel,-.012f+.196f*tilt,0);
  float hyp=1.04f+.68f*(.25f*t+.75f*travel);
  float angle=.869f-.234f*tilt;
  V observer=look+V(-sinf(yaw)*cosf(angle),-cosf(yaw)*cosf(angle),sinf(angle))*hyp;
  setup(w,h,observer,look,1.117f,.007f*sinf(2*pi*t),jx,jy);
  pp=hyp/(fl*sinf(angle));
  detail=sat((w-420.f)/1480.f);
  withdrawal=mix(-.634f,1.1f,sm(.051f, .504f,t))+.57f*sm(.355f,.56f,t);
  sunPos=.325f-.19f*sm(.0f,.38f,t);
  edgeLight=sm(.26f,.5f,t)*sm(1.f,.68f,t);
 }
 V sea(float x,float y,float edge,float drift,float frontV)const{
  float t=sec;
  // Several bands of long-crested wavelets over the same shallow swell.
  float w1=sinf(38*y+10.7f*x+2.81f*t+sinf(x*12.6f+y*7.2f));
  float w2=sinf(y*91.f-x*15.f+t*4.7f+.6f*sinf(y*17+x*9.5f));
  float w3=sinf(y*202.f+x*29.f-t*6.7f+1.1f*sinf(34.f*x-27.f*y+1.63f*t));
  float w4=sinf(276.f*y-51.f*x+t*7.99f+1.08f*cosf(22*x+27.f*y-.89f*t));
  float v=fb(x*17.f+.33f*t,y*83.f-1.87f*t,402);
  float tiny=fb(x*76.f-1.2f*t,y*273.f+t*2.113f,93);
  float ridge=.037f*w1+.035f*w2+.025f*w3+.021f*w4+.195f*v+.074f*tiny;
  float nx=fb(13.f*x-.41f*t,16.f*y+.82f*t,150)*.31f+fb(x*50.f+.25f*t,82.f*y-t,118)*.225f;
  float ny=ridge+.031f*sinf(y*27.f+x*9.f+1.1f*t);
  float cell=sm(.02f,.25f,edge);
  float xx=x+.357f*y - sunPos;
  float az=xx+nx*3.23f+.055f*sinf(x*8.57f+y*19.f);
  float tilt=ny+.028f-.073f*y;
  float flash=glow(az*14.7f)*glow(tilt*84.f);
  float shine=glow(az*5.3f)*glow(tilt*10.2f);
  float l=sm(-.112f,.138f,ny);
  V ocean=mix(V(.064,.163,.186),V(.301,.446,.451),l*.88f+.073f);
  V palette=mix(V(.12,.205,.207),V(.59,.663,.657),sm(-.156f,.121f,ny+.05f));
  ocean=mix(ocean,palette,.40f+.23f*sm(-.55f,.54f,x));
  ocean+=V(.564,.327,.118)*shine+V(2.69,1.86,.823)*flash;
  ocean+=V(.095,.051,.009)*glow(xx*5.63f);
  ocean+=V(.11,.12,.132)*(w3*.13f+tiny*.4f);
  float inner=sm(.12f,.012f,abs(edge-.094f));
  ocean*=.73f+.233f*cell+.18f*inner;
  // Sun catches the lip of the returning wave. Foam is transported with it.
  if(edge<.228f){
   float u=x+.019f*sinf(13*y+6.21f*t);
   float v0=(y-.68f*withdrawal)+.092f*sinf(8.7f*x+1.13f*t);
   float lace=fb(u*42.f,v0*52.f,8263)*.85f+fb(x*96.f,v0*123.f,4013)*.67f+.25f*d2(x*291.f,v0*337.f,93);
   float rush=1.f-sm(.014f,.148f,edge-.03f*drift);
   float mixf=sm(.69f,1.01f,rush+lace*1.8f);
   // Clusters of different sized air pockets break apart as the thin
   // returning film drains. Only a short arc of an individual wall flashes.
   float bubble=0.f,arc=0.f;
   float su=u*132.f+.72f*lace+v0*12.f,sv=165.f*v0+.69f*lace+u*4.1f;
   int fu=int(floorf(su)),fv=int(floorf(sv));
   if(rush+lace>.25f){
    for(int a=fu-1;a<=fu+1;a++)for(int b=fv-1;b<=fv+1;b++){
     float du=su-a-.08f-.84f*chash(a,b),dv=sv-b-.08f-.84f*chash(a,b,103);
     if(abs(du)>.59f||abs(dv)>.59f)continue;
     float diameter=.061f+.418f*sq(chash(a,b,513));
     float dist=sqrtf(du*du+dv*dv)-diameter;
     bubble=max(bubble,sm(.035f,-.072f,dist));
     arc=max(arc,gauss(dist*18.f)*sat(.64f-.94f*dv-.37f*du));
    }
   }
   float mist=d2(u*417,v0*510,74),froth=d2(u*253.f,v0*287.f,175);
   float dense=sm(.11f,.93f,rush+.86f*lace+.51f*froth+.38f*mist);
   float whitecap=(.52f+.29f*sm(.071f,.006f,edge)+.14f*mist)*mixf+.21f*dense;
   float margin=sm(.017f,.003f,edge+.011f*froth+.006f*mist);
   float milk=sat(whitecap*(1.f-.39f*bubble)+.23f*arc*dense+.51f*margin+.19f*mist*dense);
   float shade=.73f+.17f*lace+.14f*gauss((edge-.016f)*96.f)+.11f*arc+.13f*mist;
   V white=mix(V(.881,.953,.962),V(1.04,.93,.751),.21f+.6f*glow(3*xx))*shade;
   ocean=mix(ocean*mix(.63f,1.f,sm(.008f,.028f,edge)),white,milk);
   ocean+=V(.34,.26,.147)*gauss((edge-.007f)*350.f)*(.57f+.49f*drift);
  }
  return ocean;
 }
 V mirroredTown(float x,float y,float dx,float dy,float blur)const{
  // The reflected skyline is upside down and distorted by wind and expanding wave fronts.
  float u=x-.214f*y+dx+.0073f*sec,v=y+.093f*x+dy;
  float ux=u+.057f*v;
  float sp=clamp(.0022f+.014f*blur,.001f,.018f);
  V sky=mix(V(.378,.546,.608),V(.126,.261,.328),sm(-.29f,1.31f,v));
  float lightWell=glow((ux-.063f+.077f*v)*6.2f);
  sky+=V(.16,.181,.169)*(lightWell*(.58f+.31f*sm(.76f,.08f,v)));
  V city=sky;
  for(int band=0;band<2;band++){
   float q=ux*(band?3.2f:5.4f)+.21f*band+.14f;
   int id=floorf(q);float r=fract(q);
   float base=chash(id,band,33),style=chash(id,band,57);
   // Roof plant, set-backs and a returning facade. Windows are grouped
   // into occupied floors, curtained bays and the occasional stairwell.
   float top=(band?.13f:-.34f)+(band?.44f:.55f)*base+
             .4f*expf(-sq((ux-.12f)*4.3f))+.16f*abs(ux);
   float rack=sm(.13f,.15f,r)*sm(.39f,.36f,r);
   float plant=sm(.635f,.665f,r)*sm(.83f,.798f,r);
   float rim=top-rack*(.016f+.044f*style)-plant*(.041f+.037f*base);
   float cover=sm(rim-sp,rim+sp,v);
   if(cover<.0001f)continue;
   float edge=sm(.01f,.039f,min(r,1-r));
   float turn=.67f+.19f*style;
   float face=sm(turn-.019f,turn+.019f,r);
   float floor=(v-top-(r-.5f)*(.056f-.085f*style))*(band?21.f+8.f*style:31.f+8.f*base);
   float bay=(r+max(0.f,r-turn)*.51f)*(band?7.f+floorf(4*base):9.f+floorf(6*style));
   float A=fract(bay),B=fract(floor);int ai=floorf(bay),bi=floorf(floor);
   float occupancy=chash(id*23+ai,bi,band+6),floorUse=chash(id,bi,232+band);
   float cut=chash(ai+301*id,bi,37);
   float frame=sm(.074f,.205f,A)*sm(.939f,.817f,A)
              *sm(.126f,.257f,B)*sm(.80f+.125f*style,.66f+.13f*style,B)*sm(.10f,.29f,floor);
   float curtain=mix(.27f,1.f,sm(.15f,.39f,A+.57f*(.47f-cut)));
   frame*=curtain*(1-.51f*gauss((A-.53f)*18.f));
   V pane=mix(V(.44,.666,.754),V(.99,.627,.314),sat(.63f*cut+.52f*floorUse));
   V tower=V(.044,.089,.117)*(.69f+.59f*base)+V(.028,.048,.05)*sat(.81f+.32f*sinf(22*r));
   float on=sm(.49f,.80f,.77f*occupancy+.32f*floorUse);
   float stair=gauss((r-turn*.57f)*33.f)*sm(.13f,.41f,floor);
   tower+=pane*(.63f*on+.14f*stair+.048f)*frame*(.72f+base*.62f);
   tower+=V(.036,.051,.06)*sm(.06f,.02f,abs(B-.081f));
   tower*=((.56f+.46f*edge)*(.98f-.31f*face))*(.86f+.14f*sm(.06f,.19f,floor));
   city=mix(city,mix(tower,V(.103,.165,.19),band?.056f:.32f),cover);
  }
  float sign=.445f+.025f*cosf(4.5f*v);
  float red=glow((ux-sign)*39.f)*sm(.056f,.47f,v)*(.65f+.35f*sq(cosf((v+.26f)*38)));
  float turquoise=glow((ux+.427f+.18f*v)*27.f)*(.49f+.45f*sq(sinf(v*44.f)))*sm(-.41f,.24f,v);
  city+=V(1.17,.22,.032)*red+V(.12,.72,.7)*turquoise;
  float along=ux+1.95f-(sec-2.59f)*1.364f;
  float carBand=glow((v-.58f)*7.4f);
  float streak=glow((along+.043f)*27.f)+.71f*glow((along-.071f)*30.f);
  city+=V(1.928,1.457,.72)*streak*(.89f*carBand+.29f*glow((v-.13f)*3.f));
  // A smear of vermilion reaches the puddle before we see Mei again.
  float sc=sm(.505f,.955f,time),shift=.87f-.84f*sc;
  float walk=sec*4.38f;
  float ox=ux+.062f-shift+.009f*sinf(walk-.33f),oy=(v-.427f+.008f*sq(sinf(walk))) *.77f;
  ox-=(.093f+.047f*sinf(walk-.35f))*oy;
  float local=abs(ox);
  if(local<.48f) {
   float head=sq(ox/.087f)+sq((oy-.143f)/.091f);
   float torso=sm(.193f,.168f,local+.05f*gauss((oy-.195f)*11.f))*sm(.143f,.203f,oy);
   V shade=V(.035,.075,.075)*(.68f+.51f*glow(ox*15.f));
   city=mix(city,shade,sc*torso);
   city=mix(city,V(.283,.325,.32)*(.64f+.27f*cosf(79*ox)),sc*sm(1.21f,.72f,head));
   float cane=sm(.006f,.0034f,abs(ox-.019f+oy*.07f))*sm(.016f,-.05f,oy-.157f)*sm(-.09f,-.017f,oy);
   city=mix(city,V(.022,.027,.025),sc*cane);
   float q=clamp(ox/.377f,-1.f,1.f),cap=1-q*q;
   // Reflection of the side profile. Tip is below the scalloped hem.
   float rim=.085f-.023f*cap+.015f*cosf(q*10.3f+.14f)+.006f*q;
   float lo=-.180f*cap+.035f*abs(q);
   float cover=sm(lo-.006f,lo+.008f,oy)*sm(rim+.009f,rim-.009f,oy)*sm(.376f,.35f,local);
   float cloth=sm(.11f,.73f,(oy-lo)/max(.014f,rim-lo));
   float th=atan2f(ox,oy+.181f);
   float fold=.64f+.106f*cosf(th*8.f)+.062f*cosf(th*16.f)+.121f*d2(ox*23.f,oy*9.f,124);
   V silk=V(.903,.074,.036)*(.51f+.41f*fold+.14f*cloth+.12f*q);
   silk+=V(.34,.204,.09)*glow((q-.57f)*6.97f)*.42f;
   silk*=.66f+.34f*sm(.0f,.14f,rim-oy);
   silk=mix(silk,V(.129,.021,.018),sm(rim-.037f,rim-.03f,oy));
   city=mix(city,silk,cover*sc*.987f);
   city=mix(city,V(.036,.045,.051),sm(.012f,.006f,abs(ox)) * sm(.041f,.016f,abs(oy+.191f))*sc);
  }
  return city;
 }
 float rings(float x,float y,float freq,float t,int seed,float amp,V&disp)const{
  float a=x*freq,b=y*freq;
  int i=floorf(a),j=floorf(b);
  // Vary both the impact point and the interval. A drop raises a fast
  // outward lip followed by a lower ring. Only its sunward arc catches light.
  float g=chash(i,j,seed),clock=t*(.66f+.57f*g)+g*49.2f;
  float v=fract(clock);
  if(v>.918f)return 0;
  int cycle=seed+int(floorf(clock))*111;
  float mass=chash(i,j,cycle+661);
  if(mass<.18f)return 0;
  float u=fract(a)-(.239f+.52f*chash(i,j,cycle+111));
  float w=fract(b)-(.242f+.514f*chash(i,j,cycle+71));
  u+=w*.048f+.012f*v;w*=.956f+.096f*g;
  float r=sqrtf(u*u+w*w);
  float k=r-(.208f+.051f*mass)*v*(1.21f-.21f*v);
  if(abs(k)>.098f)return 0;
  float width=.012f+.011f*v;
  float lip=gauss(k/width)-.74f*gauss((k+.022f)/(width*1.19f))
           +.29f*gauss((k+.047f)/(width*1.23f))*sm(.12f,.38f,v);
  float l=amp*sm(0,.046f,v)*sm(.93f,.19f,v)*(.361f+.79f*mass)*lip;
  disp+=V(u,w,0)*(l*(1.95f-.93f*v));
  float catchLight=sat(.38f+(.57f*w-.42f*u)/max(.012f,r));
  return l*(.15f+.8f*catchLight)+.12f*amp*sm(.13f,.02f,v)*sm(.051f,.001f,r);
 }
 // Scuff arcs cut across the casting, independent of letter and panel edges.
 // Evaluate only the near neighbour of each staggered old shoe track.
 float scrape(float x,float y,float size,int id,float wear)const{
  float u=(x+.37f*y)*size+.618f*id,v=(y-.37f*x)*size+.127f*id;
  int i=floorf(u),j=floorf(v);
  float g=chash(i,j,id);
  if(g<.31f)return 0;
  float a=fract(u)-.52f,b=fract(v)-.49f;
  float dir=chash(i,j,id+214)*3.49f;
  float s=sinf(dir),c=cosf(dir);
  float t=a*c+b*s,z=b*c-a*s;
  if(abs(t)>.428f)return 0;
  z-=.052f*signedrnd(id+i*702u+j*59u)+(.84f*g-.45f)*t*t;
  float k=pp*size;
  if(abs(z)>.062f+k)return 0;
  float e=(.0029f+.0047f*g)+k*.36f;
  float polish=gauss(z/e)-.48f*gauss((z-e*1.39f)/e)+.32f*gauss((z+.032f)/e);
  return polish*sm(.414f,.077f,abs(t))*(.62f+wear)*(.42f+.96f*abs(c))*sm(.19f,.62f,g);
 }
 V street(float x,float y,float edge,float u,int X,int Y)const{
  float film=sm(-.116f,.174f,fb(x*3.6f,y*2.18f,1731)+y*.38f);
  float drag=sm(-.22f,.029f,edge);
  float rough=fb(x*52.5f,y*53.1f,31);
  float detail1=d2(x*348.f,y*336.f,74),fine=d2(x*1008.f,y*970.f,1044);
  float coarse=d2(x*14.f,y*14.f,33);
  float mineral=fb(121.f*x+43.f*y,79.f*y-7.f*x,8513);
  float fleck=rough*.57f+.58f*detail1+.38f*fine+.53f*mineral;
  float paper=clamp(.65f+fleck*.58f+.083f*coarse,.33f,1.37f);
  float gloss=sm(-.31f,.26f,.32f*rough+.42f*coarse+.67f*film-.21f);
  V disp{};
  float ripple=rings(x,y,8.1f,sec*1.34f,849,.62f,disp)+rings(x+.132f,y+.208f,5.54f,sec*1.33f,63,1.f,disp)+rings(x-.024f,y+.054f,15.f,sec*1.95f,219,.334f,disp);
  float wav=.0029f*sinf(101.f*y+sec*2.87f+12.f*x+2.17f*rough)
           +.0019f*sinf(29.f*y-18.f*x+1.59f*sec);
  float blur=.026f+.58f*(1-gloss);
  float nx=(fb(x*16.33f+sec*.05f,y*49.f+sec*.42f,9)*.017f+wav+.041f*fleck*blur)+disp.x*.34f;
  float ny=(fb(x*59.f+sec*.18f,y*17.f-sec*.09f,59)*.021f-.33f*wav+.059f*rough*blur)+disp.y*.66f;
  float teeth=sm(.052f,.47f,rough-.26f*coarse+.21f*mineral);
  nx+=.0035f*mineral+.0047f*detail1;
  ny+=.0093f*mineral+.0151f*detail1*(.63f-.38f*film);
  V ref=mirroredTown(x,y,nx,ny,blur);
  float k=chash((int)floorf(x/.632f+.27f+floorf(y/.354f)*.5f),(int)floorf(y/.354f),716);
  float xe=abs(fract(x/.632f+.27f+floorf(y/.354f)*.5f)-.5f),ye=abs(fract(y/.354f)-.5f);
  float joint=min((.5f-xe)*.632f,(.5f-ye)*.354f);
  float rimNoise=rough*.0026f+.0011f*fine-.0035f*teeth-.0013f*mineral;
  float stone=sm(.00208f,.0047f,joint+rimNoise);
  float grout=sm(.010f,.0021f,joint+rimNoise);
  float grit=sm(.222f,.547f,fleck)*.27f;
  float glimmer=sm(.392f,.608f,fleck)*sm(.24f,.6f,lum(ref));
  V granite=V(.192,.21,.21)*(.71f+.34f*k+.09f*coarse)*(paper*stone)+V(.34,.346,.332)*grit*stone;
  granite+=V(.164,.157,.13)*(gauss((joint+rimNoise-.0045f)*701.f)*(.56f+rough));
  granite+=V(.161,.128,.084)*(grout*sm(.113f,.385f,detail1+.49f*fine+.32f*rough));
  granite+=V(.19,.172,.149)*(stone*sm(.16f,.411f,mineral+.22f*fine));
  granite*=1-.46f*sm(-.13f,-.38f,mineral+.19f*detail1);
  float mirror=(.18f+.46f*film+.176f*gloss+.05f*drag)
             *(1-.157f*teeth-.21f*grout*(1-.74f*film)+.058f*mineral);
  float shift=sm(-.48f,.24f,y);
  V out=granite*(.86f-.45f*gloss)+ref*mirror*(.69f+.31f*shift);
  out+=V(1,.916,.75)*(.32f*glimmer+.127f*ripple);
  if(edge>-.123f){
   float retreat=sm(-.123f,-.007f,edge);
   float remnant=sm(.137f,.34f,rough+.81f*mineral+.25f*u)*retreat;
   out=mix(out,V(.697,.769,.748)*(.74f+.28f*coarse+.39f*fleck),.47f*remnant);
   out+=V(.19,.139,.069)*gauss((edge+.011f+.007f*rough)*178.f)
            *(.33f+.45f*sm(-.21f,.16f,detail1+.69f*u));
  }
  float halfW=.363f,halfH=.102f;
  float boundary=rounded(x,y,halfW,halfH,.017f);
  float metric=min(boundary,abs(y)-.0115f);
  // Dark bedding mortar and a polished arris where boots have worn the brass.
  if(metric<.014f){
   float nick=sm(.12f,.48f,mineral+.76f*detail1+.25f*fine);
   float margin=metric+rough*.0015f+.00215f*nick+.0004f*fine;
   float border=sm(.012f,.001f,margin);
   out*=1.f-.71f*border;
   out+=V(.077,.067,.044)*border*sm(.096f,.47f,detail1+.38f*mineral+.7f*fine);
   float qx=x+.015f*y;
   float brush=.24f*d2(qx*376.f,y*2943.f,72)+.19f*d2(x*79.f,y*1294.f,300);
   // Abrasion follows pedestrian traffic through the middle. Water creeps
   // out of the rebate and from the four counterbores, carrying copper salts.
   float hx=x-copysignf(.329f,x),hy=y-copysignf(.069f,y);
   float screw=sqrtf(hx*hx+hy*hy);
   int corner=(x<0?1:0)+(y<0?2:0);
   float turn=chash(corner,3,52);
   float drain=gauss((hx+.14f*hy+.005f*rough)/(.0039f+.018f*turn))
              *sm(.008f,-.003f,hy)*sm(-.075f,-.021f,hy);
   float seep=sm(.031f+.011f*turn,.006f,screw+.007f*mineral+.007f*rough);
   float bite=sm(-.031f,-.009f,margin+.011f*rough+.008f*mineral);
   float rub=glow((x-.31f*y+.026f+coarse*.036f)*5.67f)*sm(-.002f,-.029f,margin);
   float bloom=fb(8.5f*x+7,13.f*y,338);
   float pits=sm(.182f,.418f,-mineral-.50f*fine+rough*.42f);
   float patina=sat(.392f+.79f*bloom+.34f*rough+.169f*detail1+.11f*fine+.26f*bite
                       +(.15f+.39f*turn)*seep+.22f*drain-.18f*rub+.22f*pits);
   float scratch=scrape(x,y,11.9f,47,rub)+.68f*scrape(x,y,23.2f,79,rub)
                +.81f*scrape(x,y,15.1f,83,rub);
   float sweepx=(x+.24f*y-.235f+.405f*sm(.34f,.85f,time)+.028f*rough);
   float glow1=.104f+.46f*glow((sweepx+.282f)*8.f)+.27f*glow((sweepx-.198f)*22.f);
   float highlight=glow((x+.23f*y-.335f+.119f*sec+.011f*fleck+.009f*coarse)*61.f);
   V metal=V(.783,.558,.273)*(.726f+glow1+.21f*highlight+.088f*rub);
   V oxide=mix(V(.254,.19,.116),V(.081,.193,.156),sm(.49f,.96f,patina+.22f*mineral+.15f*bite));
   metal=mix(metal,oxide,sm(.216f,.834f,patina)*.92f+.041f);
   metal*=.812f+brush*.58f+.127f*detail1+.093f*fine-.22f*pits;
   metal+=ref*.164f+V(.082,.063,.034)*glow1+V(.076,.106,.111)*ripple;
   metal+=V(.351,.251,.143)*(gauss((margin+.00139f)*648.f)
                            *(.71f+.26f*sinf(-y*8.f+x*10.f))*(1-.65f*nick));
   if(boundary<.005f){
    float line=abs(boundary+.009f+.00061f*mineral+.00043f*detail1);
    float groove=sm(.00182f,.00042f,line);
    metal*=1.f-(.64f-.19f*nick)*groove;
    metal+=V(.152,.111,.069)*gauss((line-.00181f)*1369.f)*(.87f+.31f*fine);
    float inner=sign.lettering(x,y),bigger=sign.lettering(x+.00107f,y-.00145f),edgeInk=sign.lettering(x-.00051f,y+.00071f);
    V ink=V(.063,.067,.053)*(.86f+.51f*detail1+.56f*patina)+V(.211,.136,.082)*(1-edgeInk);
    ink+=V(.098,.11,.078)*(pits*.72f+seep*.31f+.73f*nick);
    metal+=V(.338,.269,.18)*(bigger*(1-inner))*(.83f+.22f*detail1-.24f*nick);
    metal=mix(metal,ink,inner*(1-.098f*nick));
    if(screw<.0112f){
     // Oxidised, independently clocked slotted brass heads. Marks around
     // the slot survive on one side from the last turn of the screwdriver.
     float radius=.00773f+.00051f*turn;
     float z=sqrtf(sat(1-sq(screw/radius)));
     float angle=.36f+pi*turn;
     float slot=hx*cosf(angle)-hy*sinf(angle),along=hx*sinf(angle)+hy*cosf(angle);
     float burr=.00033f*sm(.003f,.007f,abs(along))*detail1;
     float cut=sm(.00121f,.00026f,abs(slot+burr))*sm(.0071f,.0051f,screw);
     float scar=gauss((slot-.00109f-burr)*2133.f)*sm(.0068f,.0026f,abs(along));
     V stud=V(.474,.344,.182)*(.49f+.64f*z+.39f*hy/radius+.19f*turn);
     stud*=.89f+.18f*detail1+.16f*fine-.18f*seep-.23f*pits;
     stud+=V(.619,.512,.371)*gauss(sqrtf(sq(hx+.0021f)+sq(hy-.0043f))*479.f);
     stud+=V(.227,.187,.116)*scar;
     stud=mix(stud,V(.042,.042,.037)*(.87f+.57f*detail1),cut);
     float well=sm(.0105f,.0087f,screw+.00053f*mineral);
     metal=mix(metal,V(.059,.061,.045)*(.91f+detail1),well);
     metal=mix(metal,stud,sm(radius+.00035f,radius-.00049f,screw));
    }
   }else metal*=.81f+.18f*d2(x*6.f,y*.1f);
   metal+=V(.186,.147,.104)*scratch*(.58f+.42f*glow1+.49f*highlight+.41f*detail1);
   DropHit drops;
   float beads=.37f+.42f*patina+.23f*mineral;
   drops.add(x,y,37.5f,9442,beads);
   drops.add(y,x,67.4f,1712,.79f*beads);
   drops.add(x,y,113.f,5243,.53f*beads);
   metal*=1.f-.74f*drops.shade;
   metal+=mix(V(1.f,.79f,.51f),V(.56,.86,1.f),sat(x+.51f))*(drops.light*(.55f+glow1*.53f));
   metal*=.68f+.32f*sm(-.11f,.006f,edge*-1);
   out=mix(out,metal,sm(pp,-pp,margin));
  }
  return out;
 }
 void paint(){
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   V p=world(i+.5f,j+.5f,0);float x=p.x,y=p.y;
   float fr=.059f*cosf(x*7.8f-.47f*sec)+.029f*sinf(x*19.4f+1.23f*sec)+.058f*fb(x*11.35f,y*7.75f-sec*.75f,401);
   float n=fb(x*43.1f,y*43.1f-sec*1.32f,91);
   float edge=y-withdrawal+x*.323f+fr+.019f*n;
   float mask=sm(-.005f,.004f,edge);
   V wet,water;
   if(mask<.9999f)wet=street(x,y,edge,n,i,j);
   if(mask>.0001f)water=sea(x,y,edge,n,0.f);
   V col=mix(wet,water,mask);
   col*=.98f-.101f*sq((i+.5f)/W*2.f-1.f)-.052f*sq((j+.5f)/H*2.f-1.f);
   col+=V(.097,.067,.031f)*(sm(.11f,0.01f,abs(edge))*.48f);
   float right=sm(.45f,.99f,time);
   float lamp=glow((x+.36f+.13f*y+n*.019f)*13.f);
   float du=gauss((x+.455f*y-.32f+sec*.18f)*4.62f);
   float sweep=gauss((x+.097f*y-2.86f+sec*.782f)*16.5f);
   col+=V(.077,.086,.075)*(lamp*.41f+du*.22f);
   col+=V(.316,.205,.084)*(sweep*edgeLight*(.54f+.316f*n));
   col*=1.f-.28f*right*sm(.09f,.61f,y);
   C[j*W+i]=col;
   Z[j*W+i]=p.y;
  }
  // Follow focus, water surface to the engraved line, then into the reflection.
  vector<V> scratch=C;
  const int N=24;
  float tx[N],ty[N];
  for(int j=0;j<N;j++){
   float r=sqrtf((j+.5f)/N);
   tx[j]=r*cosf(j*2.399963f);ty[j]=r*sinf(j*2.399963f)*.83f;
  }
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   int k=i+j*W;
   float y=Z[k],focus=sm(.683f,.953f,time);
   float d=abs(y+.028f-.664f*focus);
   float coc=sm(.073f,.731f,d)*(.82f+.21f*focus)+.39f*focus*sm(.91f,.0f,y);
   float sky=1.f-sm(.06f,.28f,time);
   coc=mix(coc,sm(.08f,.57f,d)*.76f+.26f*sm(.00f,.17f,time),sky);
   float R=(.00029f+.00493f*coc)*W;
   if(R<.57f)continue;
   V acc=C[k]*.74f;float weight=.74f;
   for(int j0=0;j0<N;j0++){
    float u=std::clamp(i+tx[j0]*R,.0f,float(W-2)),v=std::clamp(j+ty[j0]*R,.0f,float(H-2));
    int x=int(u),b=int(v),ii=x+W*b;
    V a=mix(mix(C[ii],C[ii+1],u-x),mix(C[ii+W],C[ii+W+1],u-x),v-b);
    float importance=1.f+.79f*sm(.62f,1.15f,lum(a));
    acc+=a*importance;weight+=importance;
   }
   scratch[k]=mix(C[k],acc/weight,sm(.55f,1.38f,R));
  }
  C.swap(scratch);
 }
};

#pragma once
#include "rig.h"
namespace pk {
struct Sweep{
 V a,b,c;V q0,q1;V u,v,w;
 float d0,d1,t0,b0,b1;
 Sweep(V A,V B,V C,float radius):a(A),b(B),c(C){
  d0=dist(A,B);d1=dist(B,C);
  float r0=min(d0*.44f,radius);float r1=min(d1*.44f,radius);
  q0=B+unit(A-B)*r0;q1=B+unit(C-B)*r1;
  t0=std::clamp(d0/max(d0+d1,1.f),.18f,.82f);
  b0=t0*(1-r0/max(.1f,d0));b1=t0+(1-t0)*r1/max(.1f,d1);
  u=unit(b-a,Y);v=unit(c-b,Y);w=unit(cross(u,v),perp(u));
 }
 V path(float t)const{
  if(t<b0)return mix(a,q0,t/b0);
  if(t<b1)return bez(q0,b,q1,(t-b0)/max(.001f,b1-b0));
  return mix(q1,c,(t-b1)/(1-b1));
 }
 V tangent(float t)const{
  if(t<=b0)return u;
  if(t>=b1)return v;
  return unit(mix(b-q0,q1-b,(t-b0)/max(.001f,b1-b0)),u);
 }
};
inline void Body::arm(int j){
 V s=pose[ls+j],e=pose[le+j],p=pose[lw+j];
 float d= j==0?1:-1, k=scale;
 if(f<92){

  // The acromion is buried inside the sleeve. Follow the rounded shoulder cap.
  s=mix(s,sh+ac*(d*117*k),.76f);s.y+=k*(j==1?10.5f:7.5f);
  s+=ac*k*(j==0?3.5f:4.5f);
  if(j==1&&f>0&&f<30)e.x+=k*ramp(f,{{0,0},{5,-3},{13,5},{18,2},{24,-2},{30,0}});
  if(j==0)e.x+=k*3.7f;
  e.y+=k*(j==0?9.4f:8.0f);
  if(f<88)e.z-=k*4;
 }
 // The cuff on the planted forearm drops over the back of the wrist.
 if(f>=152&&f<=178){
  float overhang=!j?ramp(f,{{152,0},{156,2},{159,10},{166,11},{173,9},{178,0}}):
    ramp(f,{{152,0},{156,8},{159,9},{162,1},{167,1},{169,8},{171,7},{174,0}});
  p.y+=overhang;
 }
 float sprint=ss(92,105,f)*ss(512,482,f);
 float vault=ss(391,400,f)*ss(414,408,f);
 float planted=ss(125,135,f)*ss(193,176,f);
 float roll=ss(160,168,f)*ss(181,174,f);
 float stage=ss(515,520,f);
 // At a hand plant the humerus rolls into the shoulder socket. Keep the
 // shoulder on the seam of the yoke as the loaded arm swings underneath it.
 V outer=unit(s-sh,ac*d);
 float profile=ss(411,422,f)*ss(461,446,f);
 float dive=ss(464,465,f)*ss(481,470,f);
 float absorb=.16f*sprint+.36f*roll+.33f*vault+.41f*profile+.25f*dive;
 s=mix(s,sh+outer*(117.5f*k),absorb);
 s+=down*k*(5.4f*sprint+1.4f*stage-3.4f*profile)-front*k*(8.3f*vault+3.2f*planted);
 s-=outer*k*(9.4f*profile+10.1f*dive+7.2f*vault+4.1f*roll);
 s+=front*k*(9.4f*vault);
 s-=front*k*(profile*5.4f+dive*6.f);
 if(f<91)e+=ac*(k*d*1.6f);
 float wdiam=detail(13+j).z;
 float cw=wdiam>0?std::clamp(.5f*wdiam/k+4.4f,24.f,30.f):26.7f;
 V arm=unit(e-s),fore=unit(p-e,arm);
 float dupper=dist(e,s),dlower=dist(p,e);
 if(dupper<1) return;
 // A continuous curved loft around the bend. Radius is preserved through the crook.
 Sweep b(s,e,p,43*k);
 V axis=b.w;
 if(dot(axis,ac)<0)axis=-axis;
 // The material frame follows the arm in 3D, with a projected bias so
 // a bent elbow does not flip the weave as the wrist crosses the torso.
 V fixed=unit(cross(b.u,F),-X);
 float A=dot(fixed,axis),B=dot(fixed,cross(b.u,axis));
 auto sideframe=[&](V tangent){return unit(axis*A+cross(tangent,axis)*B,axis);};
 float elbowAngle=ss(.89f,-.29f,dot(arm,fore));
 float reach=ss(.81f,-.45f,dot(arm,down));
 float cuff=std::clamp((43.5f+stage*7.5f)*k/max(.1f,dlower),.12f,.42f);
 float cuffStart=1-cuff*(1-b.t0);
 auto lengthAt=[&](float v){
  return (v<b.t0?dupper/b.t0:dlower/(1-b.t0))*(v-b.t0)/k;
 };
 auto radii=[&](float v){
  float q=v<b.t0?.5f*v/b.t0:.5f+.5f*(v-b.t0)/(1-b.t0);
  float r=val(q,{41.2f,43.5f,43.4f,42.2f,41.1f,39.1f,37.8f,36.5f,35.5f,34.7f,34.8f,
       36.6f,36.1f,34.7f,33.1f,31.6f,29.1f,27.7f,26.8f,26.2f,25.4f});
  r+=(sprint*1.65f+3.6f*vault+2.4f*planted)*ss(.97f,.47f,q);
  r+=bell(q/.173f)*(3.3f+1.6f*reach+5.1f*sprint+4.1f*vault+4.2f*roll-2.3f*dive);
  r+=bell((q-.175f)/.153f)*(4.5f*vault+2.65f*roll+1.7f*planted);
  r+=1.1f*elbowAngle*bell((q-.53f)/.095f);
  r-=1.6f*portrait*bell((q-.29f)/.157f);
  r+=1.45f*bell((v-cuffStart+.036f)/.027f);
  return mix(r,cw*.99f,ss(cuffStart-.014f,cuffStart+.003f,v));
 };
 // A family of tapered, overlapping creases. The sign of the transverse
 // gradient reverses through the elbow, but not the direction of the weave.
 auto pleat=[](float z,float w){
  float a=z/w;return .89f*bell((a+1)*.87f)-bell(a*1.29f)+.26f*bell((a-1.4f)*.77f);
 };
 auto radialAt=[&](float a,float v){
  V dir=b.tangent(v),axis0=sideframe(dir);
  return axis0*cosf(a)+unit(cross(dir,axis0),X)*sinf(a);
 };
 V bendAxis=unit(arm-fore,outer),elbowOut=unit(mix(bendAxis,outer,.32f),outer);
 float phase=j?.62f:-.41f;
 // The blouse bunches into short diagonal folds on the flexor side of
 // the sleeve when the full body weight bears on the planted hands.
 auto loadFold=[&](float z,float side,float a,auto ridge){
  float band=ss(-5.f,14.f,z)*ss(113.f,58.f,z);
  float run=z+21.f*side+3.7f*sinf(2.f*a+.021f*z+phase);
  float fan=ss(.87f,-.28f,side)*band*(j==0?1.f:.64f);
  return fan*(ridge(run-8.f,5.1f)+1.46f*ridge(run-19.f+.07f*z,4.4f)+
      1.23f*ridge(run-32.f+7.1f*side,4.5f)+.91f*ridge(run-51.f+12.6f*side,6.4f));
 };
 auto envelope=[&](float uu,float v){
  float a=tau*uu;
  V centre=b.path(v),tangent=b.tangent(v),radial=radialAt(a,v);
  float dy=lengthAt(v),u=dot(radial,outer);
  float t=ss(0,b.t0,v),q=sat(v/b.t0),qf=sat((v-b.t0)/(1-b.t0));
  float out=dot(radial,elbowOut),frontward=dot(radial,front);
  float r=radii(v);
  float foldCentre=dy+4.5f*sinf(2*a+.75f*j)+2.2f*sinf(3.f*a+phase+7*v);
  float hip=cosf(a+.12f*j-.46f*v);
  float high=ss(0,.16f,q)*ss(1.1f,.65f,q);
  float cinch=ss(.95f,-.4f,out);
  float elbow=bell((dy+3)/57.f)*(.45f+.95f*elbowAngle)*(.41f+.82f*cinch);
  // Oblique lines fan upwards from the underarm. Their spacing is wider
  // on the pulled outer arm and compressed on the inside of the elbow.
  float pull=u+.16f*sinf(2*a+q*6+phase)-.26f*frontward+.08f*sinf(q*7+phase);
  float line=41.f*pull+q*(78.f+16.f*portrait)-6.3f*reach+5.4f*sinf(3.1f*q+phase);
  float mod=high*(.79f-.22f*planted)*(j?.78f:1.23f)*(1.66f*pleat(line-10.f,6.1f)+1.48f*pleat(line-26.f,7.4f)
              +1.77f*pleat(line-45.f,6.8f)+.92f*pleat(line-66.f,10.5f));
  mod+=high*(1.04f*sinf(5*a+2.f*q+phase)+.71f*sinf(7*a+1.7f*q+1.73f*hip));
  float upper=ss(-117,-57,dy)*ss(8,-24,dy);
  mod+=upper*(1.78f*pleat(dy+59.f+39.f*u+3.1f*sinf(3*a+phase),9.1f)
      +1.22f*pleat(dy+35.f+17.f*u-5.f*hip,6.8f));
  float G=foldCentre+14.2f*u+3.f*hip,H=foldCentre-18.f*u-2.2f*hip;
  mod+=elbow*(2.18f*pleat(G+27.f,6.9f)+1.81f*pleat(G+13.f,5.8f)+1.5f*pleat(G-4.f,7.6f)
      +1.44f*pleat(H-11.f,7.5f)+1.54f*pleat(H-24.f,6.3f)+1.67f*pleat(H-42.f,8.4f));
  // The cuff traps a few deep longitudinal pleats. They gradually unwind
  // toward the broad extensor surface on the outside of the forearm.
  float run=(cuffStart-v)*dlower/((1-b.t0)*k);
  float forearm=ss(1,27,dy)*ss(-2.f,12.f,run);
  float twist=4.6f*hip+11.4f*sinf(a+qf*1.8f+phase);
  mod+=forearm*(1.54f*pleat(run-16.f-twist,6.3f)+1.81f*pleat(run-36.f-1.51f*twist,7.3f)
       +1.21f*pleat(run-57.f+twist,8.1f)+1.42f*pleat(run-79.f+.71f*twist,9.9f));
  mod+=forearm*(.7f*sinf(5*a+qf*3+phase)+.89f*sinf(7*a-2*qf+1.9f*hip))*ss(111.f,17.f,run);
  mod+=.33f*(sinf(11*a+v*19)+.58f*sinf(13*a+v*21+hip))*ss(0,.13f,v);
  r+=mod*ss(-1.f,6.f,run)*(1.f-.42f*planted-.27f*stage-.24f*profile);
  if(vault>.0f)r+=1.49f*vault*loadFold(v*dupper/(b.t0*k),u,a,pleat);
  r+=1.07f*bell((run+3.3f)/2.f)+.49f*bell((v-.995f)/.008f);
  // Oval deltoid and triceps, an asymmetric elbow and a flatter inner forearm.
  r+=ss(0,15,run)*(-2.65f*sq(u)*bell((q-.52f)/.4f)*ss(0,-80,dy)
       +2.4f*out*bell((dy-1.f)/26.f)-1.32f*sq(hip)*bell((dy-89.f)/46.f));
  float upperArc=sinf(pi*q),lowerArc=sinf(pi*qf);
  centre+=outer*k*((3.7f+1.1f*portrait)*upperArc+2.6f*lowerArc);
  centre-=down*k*(reach*6.2f*upperArc);
  centre+=front*k*(upperArc*(2.7f+sprint*3.6f)-lowerArc*2.7f);
  if(f<92){
   centre+=ac*k*((j==0?1.7f:-2.2f)*upperArc+2.6f*t*ss(.73f,b.t0,v));
   centre+=Y*(k*4.8f*ss(b.t0-.16f,b.t0+.04f,v)*ss(.94f,b.t0+.14f,v));
  }
  if(j==1&&f>=119&&f<=124)
   r*=1+(.34f+.66f*ss(.14f,.7f,v))*ramp(f,{{119,.2f},{120,1.30f},{121,1.20f},{122,.8f},{123,.35f},{124,0}});
  V position=centre+radial*(k*r);
  float easeIn=ss(.48f,.02f,q)*ss(40.f,0.f,dy);
  position+=front*(k*dot(radial,front)*easeIn*(8.3f+8.6f*sprint+6.4f*vault));
  return position;
 };
 int nu=big?89:53;
 auto surf=[&](float u,float v,V p0,V n){
  float a=tau*u,dy=lengthAt(v),q=sat(v/b.t0);
  V rd=radialAt(a,v);
  float side=dot(rd,outer),inner=ss(.13f,-.92f,side);
  float dark=inner*(.063f+.217f*bell((q-.51f)/.36f))*ss(19,-36,dy);
  float pitch=dot(n,key);
  float run=(cuffStart-v)*dlower/((1-b.t0)*k);
  float hem=ss(1.f,-2.4f,run);
  float accent=-14.3f*bell((run-1.f)/2.15f)+5.4f*hem+4.4f*bell((run+3.7f)/1.83f);
  float seam=-3.05f*bell((sinf(a*.5f)-.31f)/.036f)-2.6f*bell((v-.988f)/.0026f);
  float bend=bell((dy-3.3f)/59.f)*(.61f+1.07f*elbowAngle)*(.47f+.89f*ss(.78f,-.32f,dot(rd,elbowOut)));
  float G=dy+4.5f*sinf(2*a+.75f*j)+2.2f*sinf(3*a+phase+7*v)+14.2f*side;
  float H=G-32.2f*side-5.2f*cosf(a+.12f*j-.46f*v);
  auto shadow=[](float z,float w){float x=z/w;return 5.6f*bell((x+.91f)*.95f)-13.3f*bell(x*1.47f);};
  float material=bend*(shadow(G+25.f,6.f)+shadow(G+11.f,5.f)+shadow(G-4,6.f)+shadow(H-9,6.7f)+shadow(H-25.f,7.5f)+shadow(H-43,7.1f));
  float drag=41.f*(side+.16f*sinf(2*a+q*6+phase)-.26f*dot(rd,front)+.08f*sinf(q*7+phase))+q*(78.f+16.f*portrait)-6.3f*reach+5.4f*sinf(3.1f*q+phase);
  float fan=ss(-8,-65,dy)*ss(.01f,.31f,q)*(.86f-.36f*planted);
  material+=fan*(j?.69f:1.47f)*(.73f*shadow(drag-9,7.f)+.88f*shadow(drag-25,7.4f)+.86f*shadow(drag-45.f,7.7f)+.55f*shadow(drag-66.f,10.f));
  material+=ss(2.f,18.f,run)*ss(0.f,37.f,dy)*(.95f*shadow(run-19.f-13.f*sinf(a+v*3),8.3f)
      +.78f*shadow(run-43.f-17.f*sinf(a+v*3),7.5f));
  float shoulderSeam=ss(.02f,.47f,q)*ss(1.16f,.73f,q);
  V torso=(p0-sh)/k;
  float t=dot(torso,down),z=dot(torso,front)-4.8f;
  float dx=abs(dot(torso,ac));
  float rr=std::clamp(144.f-.207f*t,116.f,149.f);
  float edge=sqrtf(sq(dx/rr)+sq(z/99.f));
  dark+=ss(1.24f,.95f,edge)*shoulderSeam*ss(.18f,-.7f,side)*(.16f+.097f*portrait);
  float window=.75f+.36f*(j==0);
  material+=window*fan*shadow((side-.1f)*41.f+q*87.f+5.7f*cosf(phase+q*5.f)-33.7f,6.f);
  float elbowLight=(.55f+.45f*elbowAngle)*ss(.71f,-.16f,side);
  material+=elbowLight*bell((dy-7.f)/56.f)*(1.22f*shadow(dy-28.f+11.f*side,6.4f)+
       1.35f*shadow(dy+6.f+24.f*side,5.8f)+.97f*shadow(dy+32.f+28.f*side,7.6f));
  if(portrait>0.f){
   // The underarm seam pinches first, making a fan of fine oblique folds.
   float x=dot(p0-sh,ac)*d/k;
   float under=ss(91,117,x)*ss(169,139,x)*ss(-27,15,t)*ss(188,96,t);
   float slack=(1.f+.31f*elbowAngle)*under*portrait;
   float line=t+1.47f*(x-121.f)+4.3f*sinf(.035f*t+phase);
   material+=slack*(1.48f*shadow(line-47.f,5.7f)+1.83f*shadow(line-69.f+.18f*t,4.8f)
               +1.12f*shadow(line-82.f+.12f*t,7.2f)+1.21f*shadow(line-115.f,6.7f));
   float crease=x-112.f-.023f*t-4.f*sinf(.028f*t+phase);
   material-=slack*(23.f*bell(crease/6.6f)+11.f*bell((crease-4.f)/12.2f));
   float fold=dy+12.5f*side+.11f*t;
   material+=portrait*inner*bell((dy-8.f)/54.f)*(1.79f*shadow(fold-11.f,4.1f)+
       1.54f*shadow(fold-30.f+6.f*side,5.4f)+1.04f*shadow(fold+8.f,5.f));
  }
  if(vault>.0f)material+=1.32f*vault*loadFold(v*dupper/(b.t0*k),side,a,shadow);
  material*=1.f-.22f*profile-.23f*dive;
  float sky=4.3f+6.f*sprint+1.8f*stage+1.3f*vault-6.7f*planted;
  float light=6.5f*pitch+6.4f*pos(pitch)-4.3f+3.9f*pos(-n.y);
  light-=4.6f*planted*pos(-n.y);
  light+=ss(414,424,f)*ss(464,451,f)*6.f;
  light-=ss(.68f,-.32f,side)*ss(0.f,-49.f,dy)*ss(.16f,.42f,q)*9.1f;
  light-=5.8f*bell((dy-17.f)/66.f)*portrait;
  light+=2.5f*ss(.38f,.01f,-n.z);
  float aniso=relief(j+2,u,v,p0,.8f);
  float fibre=1.14f*sinf(17*a+5.f*v+.5f*sinf(a+v*14.f))+.71f*sinf(27*a+v*17);
  return cotton(p0,n,sky+accent+seam+material+fibre+light,1.f-dark)+V{1.02f,1,.98f}*aniso;
 };
 R.sheet(nu,big?184:107,envelope,surf,true);
 // Sweep the head of the sleeve over the acromion into the back yoke.
 // Medial controls turn inwards, giving the underarm a concave transition.
 V inside=sh+outer*(60.f*k)+down*(10.f*k);
 auto cap=[&](float u,float v){
  V rim=envelope(u,0),rad=unit(rim-s,outer);
  float outward=dot(rad,outer),lift=ss(-.91f,.23f,outward);
  float back=pos(-dot(rad,front));
  V outT=unit(envelope(u,.006f)-rim,arm);
  V start=rim-outT*k*(12.2f+10.8f*lift);
  V join=inside+outer*k*(39.f+19.f*lift);
  join-=down*k*(27.f+42.f*lift+4.1f*sprint+6.4f*back);
  join+=down*k*dive*(19.f+13.f*lift);
  join+=down*k*portrait*(3.2f+6.6f*lift);
  join-=outer*k*(6.7f*roll+4.9f*vault+3.5f*profile);
  join+=rad*k*(18.f+8.f*lift);
  V end=inside+rad*k*28.f-down*k*10.f;
  V p0=cubic(rim,start,join,end,v);
  V low=s+(rim-s)*cosf(.5f*pi*v)-arm*(k*27.6f*sinf(.5f*pi*v));
  p0=mix(p0,low,.19f*roll+.12f*planted);
  // On a two-hand plant the seam slips toward the spine. Continue the
  // fabric over the shoulder blade instead of turning it back on itself.
  if(vault>0.f){
   V seat=sh+(outer*60.f-front*70.f+down*21.f)*k;
   V high=sh+(outer*(121.f+13.f*lift)-front*91.f+down*13.f+rad*26.f)*k;
   V from=rim+(unit(-arm*.71f-front*.48f,-arm)*k*(30.f+9.f*lift));
   V into=seat+rad*(21.f*k);
   p0=mix(p0,cubic(rim,from,high,into,v),vault);
  }
  // With the arm overhead the sleeve instead continues down the ribs,
  // narrowing under tension before it disappears into the side seam.
  if(dive>0.f){
   V seat=sh+(outer*55.f+down*76.f)*k;
   V guide=sh+(outer*(91.f+13.f*lift)+down*(50.f+6.f*lift)+rad*38.f)*k;
   V close=cubic(rim,rim-outT*k*36.f,guide,seat+rad*(21.f*k),v);
   p0=mix(p0,mix(low,close,j==1?.88f:.34f),dive);
  }
  return p0;
 };
 R.sheet(nu,32,cap,[&](float u,float v,V p0,V n){
  float light=dot(n,key),ridge=2.6f*ss(0.f,.54f,v)-8.f*planted-5.5f*vault;
  float tension=vault+.61f*dive;
  float g=v*.77f+.46f*dot(unit(p0-s,outer),outer)+.061f*sinf(3*u*tau+phase);
  float strain=tension*ss(.03f,.31f,v)*ss(.91f,.54f,v);
  float sail=ss(.02f,.49f,vault)*ss(.44f,.02f,v);
  ridge+=sail*(3.7f*pleat((v-.32f)+.18f*sinf(2*tau*u),.10f)-3.1f);
  ridge+=strain*(7.7f*pleat(g-.23f,.087f)+9.4f*pleat(g-.39f,.073f)+11.1f*pleat(g-.54f,.081f));
  ridge+=3.9f*vault-4.1f*dive;
  V c=cotton(p0,n,4.5f+5.4f*sprint+ridge+6.5f*light+7.3f*pos(light)+1.4f*sinf(6*u*tau+v*4),1.f);
  float taper=ss(.016f,.57f,v);
  c=mix(c,blue+grey*(8.4f+ridge),.37f*tension);
  return mix(c,blue+grey*(2.6f+ridge),.36f*dive*taper);
 },true);
 // Inner fabric, button tab, two rolled and stitched cuff boundaries.
 R.sheet(nu,8,[&](float u,float v){
  V edge=envelope(u,1);
  return mix(edge,p-fore*(12*k),v);
 },[&](float u,float v,V q,V n){V rim=radialAt(tau*u,1.f);
   float window=ss(-.61f,.69f,dot(rim,key));
   float bounce=(.21f+.29f*window)*ss(.68f,0.f,v);
   return blue*(.38f-.092f*v+bounce)+V{7.f,4.f,3.f}*window;},true);
 for(float h : {cuffStart+.0024f,.997f}){
  R.strand(nu,[&](float t){return envelope(t,h);},.77f*k,blue*(h>.94f?.98f:.84f),.17f,6);
 }
 if(big){
  R.strand(nu,[&](float t){return envelope(t,.986f);},.43f*k,blue*.93f,.10f,6);
  V x=unit(cross(fore,axis),Y);
  V ray=unit(x*-.5f+axis*(d*.4f));
  V knob=p+ray*(cw*k)-fore*(13.f*k);
  R.ell(knob,axis*(3.65f*k),fore*(3.65f*k),ray*(1.6f*k),V{205,199,195},.39f,18);
 }
 if(f>=518){
  // Two small pearl buttons on the cuff with a gauntlet button further up.
  V up=unit(F-fore*dot(F,fore),Y);
  V ort=unit(cross(fore,up),X);
  V ray=unit(up+ort*(.16f*d));
  for(float dd:{12.f,34.f,72.f}){
   float v=1.f-dd*k/max(1.f,dlower)*(1.f-b.t0);
   V o=b.path(v)+ray*k*(radii(v)+2.6f)+ort*k*(dd>58.f?d*3.f:0.f);
   R.ell(o+fore*(.68f*k)-ray*.68f*k,ort*3.6f*k,fore*3.7f*k,ray*1.2f*k,blue*.71f,.1f,14);
   R.ell(o,ort*(2.94f*k),fore*(3.02f*k),ray*(1.41f*k),V{170,181,194},.143f,17);
  }
 }
 // In portrait shots, the hand rig owns the wrist and the complete watch.

}
} // namespace pk
#include "action_palms.h"

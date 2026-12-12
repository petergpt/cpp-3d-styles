#pragma once
#include "rain.h"
// Raised seams, ripstop glints and sessile drops live in material coordinates.
struct DropHit{
 float light=0,shade=0,side=0;
 void add(float u,float v,float k,int s,float visibility=1.f){
  int x=floorf(u*k),y=floorf(v*k);
  float z=chash(x,y,s);if(z>.67f)return;
  float h=chash(x,y,s+1813);
  float r=(.045f+.135f*h*h);
  float a=(fract(u*k)-(.226f+.548f*fract(z*13.2f)))/r,b=(fract(v*k)-(.22f+.56f*fract(h*5.61f)))/r;
  float rr=a*a+b*b;
  if(rr>1.8f)return;
  float l=gauss(3.9f*sqrtf(sq(a+.28f)+sq(b+.42f)))+.47f*gauss(3.f*sqrtf(sq(a-.16f)+sq(b-.52f)));
  light+=(l+.042f*sm(1.05f,.78f,rr))*visibility;
  shade+=sm(1.51f,.48f,rr)*(.36f+.29f*gauss(7*(rr-.72f)))*visibility;
  side+=a*sm(1.22f,.53f,rr)*visibility;
 }
};
// A rib has one rest length and one bending stiffness, shared by both gores.
// Motion changes that bend. Weathering and packing marks stay on the cloth.
void Crossing::canopy(const Walker&a){
 V at=project(a.tip);
 float rad=a.rb*fl/at.z;if(at.x<-1.45f*rad||at.x>W+1.45f*rad||at.y<-1.51f*rad||at.y>H+rad*1.49f)return;
 float model=rnd(a.id*431+12);
 int segs=a.lead?8:(model<.15f?6:model<.74f?8:model<.93f?10:12);
 float du=tau/segs;
 int S=std::clamp(int(rad/14.f),7,28),T=std::clamp(int(rad/12.f),10,36);
 float height=a.lead?.556f:.346f+.227f*rnd(a.id*77);
 float tension=(a.lead?.81f:.64f+.69f*rnd(a.id*711))*(8.f/segs);
 float roughness=(a.lead?.81f:.53f+.63f*rnd(a.id+17))*(1.f-.19f*a.age);
 float fp=a.rb/rad,detail=sm(52.f,205.f,rad),finer=sm(189.f,602.f,rad);
 struct Rib{float length,tilt,bend,flex;};
 Rib rib[13];
 for(int i=0;i<segs;i++){
  int r=i*139+a.id*529;
  float gust=a.gust*sinf(a.yaw+i*du-.24f);
  rib[i]={.013f*signedrnd(r)+.004f*gust,.021f*signedrnd(r+7),
          (.019f+.018f*a.age)*signedrnd(r+29)-.013f*gust,
          .006f*signedrnd(r+99)+.003f*gust};
 }
 rib[segs]=rib[0];
 for(int seg=0;seg<segs;seg++){
  unsigned key=a.id*911u+seg*431u;
  float seed=rnd(key+3),skew=signedrnd(key+13),pack=rnd(key+53);
  float bias=1+.042f*signedrnd(key+33);
  float phi=a.yaw+du*(seg+.5f);
  V side=a.v*cosf(phi)+a.w*sinf(phi);
  V across=cross(a.n,side);
  float breath=(.38f+.62f*seed)*a.gust*(side.y-.35f*side.x);
  float flutter=.006f*sinf(s*5.7f+phi+a.id)+.009f*breath;
  float sag=(.028f+.013f*seed+.007f*breath)*tension;
  float pull=(.096f+.017f*skew+.014f*a.age)*(8.f/segs)*(8.f/segs);
  bool dipped=a.lead?seg==2:(a.id%segs==seg&&a.age>.51f);
  bool crushed=a.lead?(seg==2||seg==5||seg==0):seed>.66f;
  if(dipped)pull+=.019f;
  float ribPhase=seed*tau;
  auto shape=[&](float u,float v){
   float bulge=4.f*u*(1-u),v2=v*v;
   auto &l=rib[seg],&r=rib[seg+1];
   float th=a.yaw+du*(seg+u)+mix(l.tilt,r.tilt,u)*v;
   float curtain=sm(.64f,1.f,v);
   float pleat=sinf((3.9f+pack*1.8f)*pi*u+ribPhase+v*2.49f);
   float loose=bulge*curtain*(flutter+.0091f*pleat+.0036f*sinf(u*26.f-v*3.f+phi));
   if(dipped)loose+=.071f*curtain*bulge*gauss((u-.64f)*4.3f);
   if(crushed){
    float q=u-.52f+.115f*v-.033f*skew;
    loose+=(.014f*gauss(13.f*q)-.0076f*gauss(10.f*(q+.094f)))*v*bulge*sm(.12f,.68f,v);
   }
   float bend=mix(l.bend,r.bend,u),flex=mix(l.flex,r.flex,u);
   float basin=sag*v2*bulge*(1.f+.32f*skew*(u-.5f)-.38f*curtain);
   float hgt=-a.rb*(v*.026f+v2*(height+bend+.064f*v2)+basin+loose+flex*sinf(v*pi));
   float radius=a.rb*v*(1.f+mix(l.length,r.length,u)*v-pull*bulge*v2-.43f*loose);
   return a.tip+(a.v*cosf(th)+a.w*sinf(th))*radius+a.n*hgt;
  };
  auto lambert=[&](V uv,V N,int x,int y,float z)->V {
   float u=uv.x,v=uv.y;
   V it=eye+ray(x+.5f,y+.5f)*z;
   V view=unit(eye-it);
   // Flat cutting coordinates. Neither the rain beads nor the weave swim
   // as the canopy rolls and flexes. U is the approximate warp direction.
   float U=v*a.rb*(1.f+.178f*v*v),B=(u-.5f)*du*a.rb*v;
   float edge=min(u,1-u)*du*v*a.rb;
   float hem=(1-v)*a.rb*1.46f;
   float slate=sm(.034f,.155f,v);
   float tex=d2(B*106.f,U*56.f,key),broad=fb(B*14.f+2.5f,U*6.3f,key+4);
   float patch=d2(B*4.8f,U*4.3f,key+61);
   float sideSign=u<.5f?1.f:-1.f;
   float lip=edge+.00056f*tex;
   float foot=min(.007f,fp);
   float seam=sm(.0041f+foot,.0006f-foot*.35f,lip)*slate;
   float ridge=gauss((lip-.0025f)/(.0012f+foot*.62f))*slate;
   // Sharp old fold lines flatten into short waves near the dry crown.
   // The surrounding, progressively slacker wet fabric hangs between ribs.
   float line=(u-.46f-.085f*skew-.058f*skew*v+.016f*broad)*v*a.rb*du;
   float fold=line/(.006f+.004f*seed+foot);
   float set=sm(.09f,.37f,v)*(.58f+.46f*sinf((4.f+pack*6)*v+ribPhase)+.56f*broad);
   float crease=fold*gauss(fold)*set;
   float flutter=sm(.53f,.97f,v);
   float biasFold=(U+.72f*B-.334f-.188f*pack+.01f*broad)/(.0043f+foot);
   float diagonal=biasFold*gauss(biasFold)*sm(.19f,.06f,abs(B+.051f*skew));
   float gather=sm(.055f,.004f,edge)*slate;
   float pucker=sinf(U*(144.f+pack*54.f)+55.f*edge+skew)*gather;
   float gatherLine=u-.52f+.115f*v-.033f*skew+.009f*tex+.024f*broad;
   float pressed=0,trap=0,drain=0;
   if(crushed){
    float peak=gatherLine/(.016f+.014f*v+foot*2);
    float valley=(gatherLine+.075f+.022f*sinf(6.7f*v+ribPhase))/(.021f+.014f*v+foot*2);
    pressed=(peak*gauss(peak)-.51f*valley*gauss(valley))*sm(.12f,.53f,v);
    trap=(gauss(peak)*.13f+.068f*gauss(valley))*sm(.27f,.69f,v);
   }
   if(dipped){
    float path=u-.63f-.066f*sinf(4.1f*v+.12f)-.021f*broad-.004f*tex;
    float run=gauss(path/(.021f+.043f*flutter+.011f*tex));
    drain=sm(.32f,.92f,v)*(run*(.66f+.39f*(broad+.38f*tex))+.28f*gauss((path-.04f)*6.3f));
   }
   float wrinkles=.045f*sinf(u*(25.f+13.f*seed)+v*6.f+ribPhase)*flutter
                 +.024f*tex+.074f*broad+.29f*crease+.047f*pucker+.29f*pressed;
   float channel=sm(.028f,.004f,lip)*slate;
   N=unit(N+across*(wrinkles+sideSign*(.058f*ridge-.025f*channel))
          +side*(.093f*diagonal+.014f*pucker+.035f*tex+.021f*broad));
   float rim=1.f-sat(dot(view,N));
   V sky(-.46,.74,.90);
   V lamp=unit(V(-.72f,.51f,.42f)),light=unit(V(.58f,-.2f,.76f));
   float diffuse=sm(-.63f,1.37f,dot(N,sky));
   float hot=max(0.f,dot(N,lamp));
   float facing=max(0.f,dot(N,light));
   V R=N*(2*dot(N,view))-view;
   float facingCard=sat(.36f+.53f*R.z+.33f*R.y);
   V c=a.color;
   if(a.pattern==1){
    float stripe=fract((B+.17f*U)*29.f);
    float bands=sm(.077f,.026f,abs(stripe-.8f))*.145f+sm(.032f,.011f,abs(stripe-.61f))*.104f;
    c=mix(c,V(.74,.73,.65),bands*sm(40.f,140.f,rad));
   }
   if(a.pattern==2){
    float av=fract((U+B*.41f)*13.4f),bv=fract((B-U*.41f)*13.4f);
    c*=.80f+.17f*sm(.52f,.46f,av)+.18f*sm(.4f,.52f,bv);
    c+=V(.33,.29,.25)*(.30f*(gauss((av-.11f)*21)+gauss((bv-.91f)*21)));
   }
   if(a.pattern==3)c+=V(.085,.076,.062)*sm(.014f+foot,.007f,abs(hem-.032f));
   float wicking=sat(.60f+.47f*tex+.88f*broad+.18f*skew);
   float wetSeam=sm(.008f+.015f*wicking,.002f,edge)*(.31f+wicking)*slate;
   float tide=sm(.039f+.027f*broad,.004f,hem)*(.48f+wicking);
   float wet=sat(.54f+.41f*tex+.51f*broad+.19f*patch+.4f*wetSeam+.16f*tide);
   float localExposure=sat(.48f+.25f*sinf(it.x*1.8f+it.y*.5f)+.27f*cosf(it.x*.8f-it.y*.99f));
   float ambient=.335f+.474f*diffuse+.091f*facing+.118f*hot+.132f*localExposure;
   float lightbox=glow((R.x+.37f+.28f*R.y)*4.4f)*sm(-.59f,.39f,R.y+.45f*R.z);
   float slit=glow((R.x+.61f+.08f*R.y)*17.f)*sm(-.03f,.69f,R.y);
   float far=glow((R.x-.49f-.04f*R.z)*5.3f)*sm(-.16f,.6f,R.z+.31f*R.y);
   V halfRay=unit(unit(sky)+view),tangent=unit(across-N*dot(N,across));
   float shine=gauss(4.6f*dot(tangent,halfRay))*gauss(2.31f*dot(cross(N,tangent),halfRay))*sat(dot(N,halfRay));
   float sheen=roughness*(.38f+.36f*facingCard+.39f*rim)*(.52f+.64f*wet);
   float wear=(.37f+.42f*a.age)*sat(.39f+patch+1.2f*broad+.34f*tex);
   float grad=1.f+tex*.074f+broad*.152f+patch*.084f-.118f*tide-.14f*wetSeam+.077f*diagonal
              -.082f*gauss(fold)*set-trap+.183f*pressed-.255f*drain;
   V warmRef(1.f,.675f,.387f),coolRef(.604f,.81f,.94f);
   if(a.lead){
    // Light transmitted through one layer stays red. The rolled hem and
    // the seam allowances below have two or three layers of cloth.
    c*=V(1,.75f+.37f*diffuse,.76f+.48f*diffuse);
    c+=V(.092,.019,.007)*(.51f+.56f*hot+.39f*sm(.83f,.16f,v));
   }
   c=mix(c,V(.54,.44,.32),.079f*wear);
   c*=ambient*bias*grad;
   c+=coolRef*((.008f+.041f*facingCard+.107f*shine+.091f*far)*sheen);
   c+=warmRef*((.103f*lightbox+.116f*slit)*(.47f+.69f*localExposure)*(.38f+wet)*roughness);
   c+=V(.43,.65,.79)*((.074f+.128f*facingCard)*sq(rim));
   if(a.lead)c+=V(.048,.006,.002)*(.38f+.62f*hot+.19f*diffuse);
   // Unequal seam allowance, relief on the lit side and short lockstitches.
   float thread=sm(.0001f,.00095f,foot),stitch=sm(.16f,.32f,fract((U+.0002f*tex)*216.f));
   stitch*=sm(.92f,.74f,fract((U+.0002f*tex)*216.f));
   float sew=mix(stitch,.35f,thread);
   float piping=gauss((hem-.0085f-.0006f*tex)/(.00068f+foot*.65f));
   float reinforce=sm(.027f,.013f,edge+.28f*hem)*sm(.067f,.021f,hem);
   c*=1-.225f*seam-.19f*sm(.011f+foot,.007f,hem)-.17f*reinforce;
   c+=V(.145,.112,.09)*((.29f+.46f*sew+.29f*sideSign)*ridge+(.38f+.4f*sew)*piping)*detail;
   c*=1-.23f*sm(.004f+foot,.0002f,hem);
   if(finer>.03f){
    // Warp and weft are lighter on creases that have been repeatedly folded.
    float yarn=d2(B*947.f,U*317.f,key+101)+.64f*d2(B*261.f,U*872.f,key+179);
    c*=1+.096f*finer*yarn*(.77f+wear+.68f*abs(crease));
   }
   if(seg==(a.id+2)%segs&&v>.475f&&v<.92f&&u>.30f&&u<.73f){
    float strip=B-(.084f*(U-.412f)+.0056f*sinf(26*U))+.0006f*tex;
    float end=U-.487f+.076f*strip+sq(strip)*9.f;
    float in=max(abs(strip)-.0136f,max(.288f-U,end));
    float edgeRoll=gauss((in+.0021f)/(.00096f+foot*.42f));
    float shadow=sm(.006f,.0001f,in-.0031f)*sm(.30f,.465f,U);
    V strap=c*(.70f+.14f*cosf(131.f*strip-1.3f)+.062f*sinf(U*47.f));
    strap+=V(.167,.141,.119)*edgeRoll*(.46f+.44f*sew);
    c=mix(c*(1-.36f*shadow),strap,sm(foot,-foot,in));
    float dx=strip/.0076f,dy=(end+.016f)/.0077f,r=dx*dx+dy*dy;
    if(r<1.44f){
     float l=gauss((sqrtf(r)-.86f)*8.f);
     V snap=V(.102,.111,.107)*(.74f+.39f*dy)+V(.31,.253,.164)*(l*(.63f+.45f*dx));
     snap+=V(.58,.58,.52)*gauss(5.8f*sqrtf(sq(dx+.38f)+sq(dy-.39f)));
     c=mix(c,snap,sm(1.24f,.93f,r));
    }
   }
   if(detail>.02f){
    // Worn proofing sheds water unevenly. Small, pinned beads give way to
    // a drop that spills down a crease and leaves a darker, tapered track.
    DropHit dp;float beads=detail*sat(.49f+.48f*broad+.31f*patch+.33f*seed);
    dp.add(B,U,46.f,key+99,.77f*beads);
    dp.add(U*.98f,B,86.f,key+17,beads*sm(83,325,rad));
    dp.add(B,U,158.f,key+67,beads*.52f*finer);
    float trail=0;
    for(int j=0;j<2;j++){
     float stream=.15f+.70f*rnd(key+232+37*j);
     float wander=.009f*sinf(12.f*v+ribPhase)+.003f*sinf(38.f*v+skew);
     float lateral=(u-stream-wander)*du*v*a.rb;
     if(abs(lateral)>.008f||v<.20f)continue;
     float age=fract(s*(.37f+.33f*rnd(key+342+j))+rnd(key+31+j));
     float start=.22f+.43f*rnd(key+40+j),to=start+1.08f*age*age;
     float len=(v-to)*a.rb*1.33f;
     float size=.0021f+.0014f*age;
     trail+=gauss(lateral/(size*.55f))*sm(start,start+.09f,v)*sm(.001f,-.025f,len)*sm(-.23f,.0f,len);
     float ax=lateral/size,ay=len/(size*1.38f),rr=sq(ax)+sq(ay);
     if(rr<1.4f){
      dp.shade+=.48f*sm(1.31f,.51f,rr);
      dp.light+=.93f*gauss(3.5f*sqrtf(sq(ax+.28f)+sq(ay+.39f)))+.28f*gauss(3.1f*sqrtf(sq(ax-.21f)+sq(ay-.63f)));
     }
    }
    c*=1.f-min(.72f,dp.shade*.83f+trail*.17f*detail);
    c+=mix(coolRef,warmRef,sm(-1,1,-R.x))*(dp.light*(.40f+.35f*diffuse+.32f*shine)+dp.side*.042f+trail*detail*sheen*.09f);
   }
   float sweep=glow((it.x-.26f*it.y-2.3f+1.2f*s)*2.17f)*sm(.0f,.76f,s);
   c*=.93f+.14f*localExposure;
   c+=warmRef*(sweep*(.029f+.063f*hot+.106f*slit+.082f*lightbox+.13f*shine));
   return c;
  };
  Vertex rows[2][30];
  for(int j=0;j<=T;j++){
   float v=max(.00006f,j/float(T));
   Vertex* row=rows[j&1],*old=rows[1-(j&1)];
   for(int i=0;i<=S;i++){
    float u=i/float(S);
    V p=shape(u,v);
    V tu=shape(min(1.f,u+.002f),v)-shape(max(0.f,u-.002f),v);
    V tv=shape(u,v+.002f)-shape(u,max(0.f,v-.002f));
    V normal=unit(cross(tv,tu));
    row[i]={project(p),normal,V(u,v,0)};
    if(j&&i){
     tri(old[i-1],old[i],row[i-1],lambert);
     tri(row[i-1],old[i],row[i],lambert);
    }
   }
  }
  V tip=shape(0,1),direction=unit(tip-shape(0,.977f)),pin=tip+direction*.012f;
  V brass=V(.47,.356,.21)*(.67f+.49f*pack);
  capsule(tip-direction*.009f,pin,.0044f,.003f,brass,V(.34,.32,.22));
  bead(project(pin),.0035f,brass,.82f);
  float drop=fract(s*(.67f+.64f*seed)+pack);
  if(rad>100.f&&drop>.43f){
   float fall=max(0.f,drop-.83f);
   V bottom=pin+V(-fall*.097f,fall*.061f,-.003f-4.57f*fall*fall);
   bead(project(bottom),.0029f*sm(.43f,.84f,drop),V(.31,.38,.39),.78f);
  }
 }
 // A blackened wood cap over an oxidised brass washer, with a narrow pin.
 V t=a.tip;
 bead(project(t+a.n*.002f),.0182f,V(.284,.198,.117),.93f);
 bead(project(t+a.n*.011f),.0141f,V(.153,.137,.119),.92f);
 capsule(t+a.n*.012f,t+a.n*.035f,.0083f,.0046f,V(.101,.093,.087),V(.16,.16,.14));
 capsule(t+a.n*.035f,t+a.n*.040f,.0052f,.0047f,V(.43,.33,.215),V(.28,.21,.15));
 bead(project(t+a.n*.040f),.0046f,V(.253,.21,.165),.83f);
}
void Crossing::atmosphere(){
 for(int i=0;i<int(C.size());i++){
  float v=float(i/W)/H,u=(i%W)/float(W);
  float b=.34f+.66f*glow((u-.21f)*6.f);
  float light=glow((u-.75f)*4.f)*gauss((v-.12f)*2.7f);
  float rad=sq((u-.5f)*1.42f)+sq((v-.45f)*1.05f);
  C[i]*=V(.98f,.998f,.985f)*(1.02f-.29f*rad);
  C[i]+=V(.027,.048,.063)*(light*(.65f+.35f*sinf(s)))+V(.081,.037,.011)*glow((u+.14f)*6.5f);
  C[i]+=V(.018,.034,.039)*(b*(.31f+.69f*sat((Z[i]-2.f)*.10f)))*(1.f-.58f*v);
 }
 // Foreshortened rain seen down the axis of the crane. Each drop accelerates
 // toward its vanishing point and catches only part of the reflected light.
 int count=1120;
 float wind=.19f+.082f*sinf(2.05f*s-.66f)+.044f*sinf(s*.79f+1.68f);
 for(int i=0;i<count;i++){
  float t=s*(.78f+.62f*rnd(i*343+1))+rnd(i*88+12);
  int cycle=int(floorf(t));
  float age=fract(t),g=chash(i,cycle,667);
  float x0=chash(i,cycle,3)*1.42f-.18f,y0=chash(i,cycle,27)*1.44f-.37f;
  float dx=(.52f-x0)*.29f-wind*(.64f+.36f*g),dy=(.53f-y0)*.31f+.32f;
  float x=(x0+dx*age)*W,y=(y0+dy*age)*H;
  float f=(.006f+.046f*g*g)*(1.f-.39f*age),vx=dx*f*W,vy=dy*f*H;
  int n=max(1,int(sqrtf(vx*vx+vy*vy)));
  float power=(.013f+.099f*powf(rnd(i+218),3.f))*sm(0,.11f,age)*sm(1.f,.87f,age);
  V light=mix(V(.62,.798,.947),V(1.f,.762,.443),glow((x/W-.214f)*6.5f));
  for(int j=0;j<n;j++){
   float k=(j+.5f)/n;
   float u=x-k*vx,v=y-k*vy;
   int p=int(floorf(u)),q=int(floorf(v));
   if(p<0||q<0||p>=W-1||q>=H-1)continue;
   float alpha=power*tent((2*k-1)*.94f)*(.81f+.38f*g),fu=fract(u),fv=fract(v);
   V glow=light*alpha;
   int index=q*W+p;
   C[index]+=glow*((1-fu)*(1-fv));C[index+1]+=glow*(fu*(1-fv));
   C[index+W]+=glow*((1-fu)*fv);C[index+W+1]+=glow*(fu*fv);
  }
 }
}

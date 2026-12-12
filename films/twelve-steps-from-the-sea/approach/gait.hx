#include "support.hx"
void slipper(const Shoe&s,int sign){
 Mat leather{RUBBER,0x202529,31},welt{RUBBER,0x181818,32},piping{RUBBER,0x3d3732,33};
 auto p=[&](float a,float b,float c){return s.at(a,b,c);};
 struct Form{float f,w,l,h;};
 const Form stations[]={{-.002f,.012f,.011f,.069f},{.002f,.029f,.004f,.081f},{.013f,.037f,0,.086f},{.039f,.039f,0,.082f},{.071f,.038f,.001f,.081f},{.103f,.036f,.009f,.073f},{.135f,.042f,.002f,.065f},{.161f,.044f,0,.055f},{.184f,.043f,0,.047f},{.198f,.041f,0,.043f},{.219f,.036f,.0085f,.038f},{.233f,.022f,.014f,.032f},{.239f,.005f,.018f,.024f}};
 vector<Vert> band(25);
 int k=0;
 for(auto q:stations){
  const auto &prev=stations[max(0,k-1)],&next=stations[min(12,k+1)];
  float inv=1.f/(next.f-prev.f);
  Vert left,old;
  for(int j=0;j<=24;j++){
   float a=j*TAU/24.f,r=cosf(a),v=sinf(a),depth=.5f*(q.h-q.l);
   V pos=p(q.w*copysignf(powf(abs(r),.71f),r)-sign*.004f*ss(.126f,.221f,q.f),q.l+depth*(1+copysignf(powf(abs(v),.57f),v)),q.f);
   float b=ss(.142f,.189f,q.f);
   float round=r*(.18f+.82f*r*r),dome=v*(.23f+.77f*v*v);
   float slope=(next.w-prev.w)*abs(round)+(v<0?next.l-prev.l:next.h-prev.h)*dome;
   V nn=unit(s.x*round+mix(s.y,s.toeY,b)*dome-mix(s.z,s.toeZ,b)*(.82f*slope*inv));
   Vert cur{pos,nn,{q.f,j/24.f}};
   if(k&&j)g.quad(old,band[j],cur,left,v<-.37f?welt:leather);
   old=band[j];band[j]=cur;left=cur;
  }
  k++;
 }
 for(float d:{-1.f,1.f}){
  g.curve(p(d*.038f,.016f,.017f),p(d*.04f,.014f,.085f),p(d*.047f,.01f,.17f),p(d*.034f-sign*.004f,.019f,.221f),.0017f,.0013f,piping,12,4,0);
  g.curve(p(d*.035f,.045f,.12f),p(d*.042f,.039f,.18f),p(d*.036f-sign*.004f,.039f,.215f),p(-sign*.004f,.036f,.225f),.0019f,.0016f,piping,10,5,0);
 }
 g.curve(p(-.035f,.046f,.11f),p(-.027f,.08f,.113f),p(.03f,.08f,.115f),p(.034f,.046f,.112f),.0061f,.0065f,welt,12,6,0);
 // A turned collar and small brass snaffle carry through the cut.
 V quarter;
 for(int j=0;j<=28;j++){
  float a=TAU*j/28;
  V edge=p(.032f*sinf(a),.079f+.0035f*cosf(a)-.004f*sq(sinf(a)),.06f+.052f*cosf(a));
  if(j)g.stick(quarter,edge,.0022f,piping,5);
  quarter=edge;
 }
 for(float side:{-1.f,1.f}){
  V last;
  for(int j=0;j<=13;j++){
   float theta=TAU*j/13,spread=.0098f*cosf(theta);
   V loc=p(side*(.033f+.62f*spread),.063f-.82f*spread,.117f+.0114f*sinf(theta));
   if(j)g.stick(last,loc,.0022f,{METAL,0x967041,34},6);
   last=loc;
  }
 }
 g.curve(p(-.031f,.067f,.119f),p(-.017f,.084f,.119f),p(.017f,.084f,.119f),p(.031f,.067f,.119f),.0024f,.0024f,{METAL,0x967041,34},10,6,.011f);
 g.ell(p(0,.013f,.035f),{.037f,.013f,.034f},welt,13,s.x,s.y,s.z);
}
// The guide vector lives in the bend plane. Project the complete guide,
// including turnout, before normalising so that both bone lengths are exact.
static V jointBend(V hip,V ankle,V guide,float first,float second){
 V e=ankle-hip;float len=e.len();V axis=unit(e);
 float m=(sq(first)-sq(second)+sq(len))/(2*max(.001f,len));
 V toward=unit(guide-axis*dot(guide,axis));
 return hip+axis*m+toward*sqrtf(max(0.f,sq(first)-sq(m)));
}
static V kneeOf(const Pace&a,int sign){
 return jointBend(a.joint(sign),a.foot(sign).ankle,a.z+a.x*(sign*.052f),Pace::thigh,Pace::shin);
}
#include "tailoring.hx"
#include "performance.hx"
void mac(const Pace&a,const Upper&b,V kl,V kr,const Pace&late,const Pace&prior){
 // Bias-cut skirt. Its front is pushed out by each knee separately. The
 // sewn back vent splits in two as the knees pass and closes under gravity.
 V hip=b.hip;
 Mat facing(COAT,0x224443,13),binding(COAT,0x193333,14),stitch(COAT,0x3d5956,15);
 // The waxed skirt is heavy. Cloth rides up over an advancing knee
 // almost at once, then settles back over several frames on the way down.
 struct Press{float now,slack,rise,lateral;};
 auto weight=[&](V knee,int sign){
  V at=late.root+Y*Pace::hipHeight,back=prior.root+Y*Pace::hipHeight;
  float present=dot(knee-hip,a.z),before=dot(kneeOf(late,sign)-at,a.z),older=dot(kneeOf(prior,sign)-back,a.z);
  float history=.51f*before+.31f*older+.18f*present;
  float settle=-Pace::softMin(-present,-history,.018f);
  return Press{present,history,settle,dot(knee-hip,a.x)};
 };
 Press near=weight(kl,-1),far=weight(kr,1);
 float sweep=std::clamp((far.slack-near.slack)/.115f,-1.12f,1.12f);
 float swell=(prior.vertical-a.vertical)/.014f;
 float drift=dot(prior.root-a.root,a.z)+.052f*a.step;
 float cling=.0092f*std::clamp(swell,-1.f,1.f)-.29f*drift;
 float seconds=a.frame/24;
 const int rings=46,bands=72;
 struct Section {float y,w,d,z;};
 const Section cut[]={{.454f,.197f,.147f,.001f},{.497f,.198f,.147f,.001f},{.573f,.19f,.146f,-.003f},
  {.715f,.186f,.152f,-.01f},{.817f,.181f,.15f,-.006f},{.889f,.17f,.139f,-.009f},{.961f,.16f,.13f,-.017f},
  {1.026f,.162f,.131f,-.018f},{1.098f,.17f,.135f,-.014f},{1.162f,.178f,.133f,-.005f},
  {1.206f,.19f,.125f,.008f},{1.239f,.191f,.116f,.014f},{1.268f,.161f,.102f,.023f},{1.301f,.084f,.078f,.034f}};
 auto cloth=[&](int i,int j){
  float t=i/float(rings),u=j/float(bands),angle=TAU*u-PI*.5f;
  float c=cosf(angle),d=sinf(angle),height=mix(cut[0].y,cut[13].y,t);
  int q=0;while(q<12&&height>cut[q+1].y)q++;
  auto&lo=cut[q];auto&hi=cut[q+1];float blend=sat((height-lo.y)/(hi.y-lo.y));
  float w=mix(lo.w,hi.w,blend),r=mix(lo.d,hi.d,blend),z=mix(lo.z,hi.z,blend);
  float skirt=ss(.881f,.448f,height),hem=ss(.738f,.453f,height);
  float opening=ss(.634f,.449f,height)*ss(.091f,0,min(u,1-u));
  float puff=ss(.681f,.39f,height);
  float wind=.0072f*sine(4*angle+seconds*2.57f+1.5f*t)+.0048f*sine(7*angle-seconds*1.67f+t*4.3f);
  float fold=.0059f*sine(7*angle+2.49f*t+.36f*sweep)+.0047f*sine(11*angle-4.1f*t+1.36f)
             +.0028f*sine(17*angle+5.71f*t+.57f)+.0026f*sine(4*angle+22*t+2.3f);
  fold*=.61f+.24f*skirt+.22f*sine(3*angle-.47f);
  fold+=.0044f*sine(8.2f*t+6*angle+sweep)*ss(1.197f,.827f,height);
  // Two wandering compression creases just under the pocket welts.
  float crushed=(height-.84f-.061f*c-.045f*d+.007f*sine(3*angle))/ .021f;
  fold+=(.0056f*pulse(crushed-1.1f)-.006f*pulse(crushed)+.0027f*pulse(crushed+1.16f))*sq(c);
  float transfer=ss(-.735f,.735f,c),front=ss(-.46f,.672f,d);
  float history=mix(near.slack,far.slack,transfer),riseKnee=mix(near.rise,far.rise,transfer);
  float tension=ss(.041f,.142f,riseKnee),kink=height-.57f-.065f*c*sweep+.035f*d;
  fold+=sq(d)*(.0026f*Pace::gauss((kink-.026f)*39)-.004f*Pace::gauss(kink*47))*tension;
  float slip=skirt*(-.014f+.098f*history+.012f*c*sweep-.34f*cling);
  float push=skirt*(.007f+.296f*riseKnee+.078f*history+.003f*swell);
  z+=mix(slip,push,front);
  float rise=hem*(.017f*d+.012f*sq(d)+.0085f*c*sweep+.0064f*swell+.0104f*sine(3*angle+.761f)
                  +.0056f*sine(6*angle)-.0138f+.021f*tension*front+.21f*wind);
  float ventWidth=opening*(.007f+.019f*sq(sweep)+.009f*sq(swell)+.013f*a.dip);
  float clothX=c*(w+fold)+opening*(u<.5f?1:-1)*ventWidth;
  float depth=d*(r+fold)+z+wind*puff+.0066f*c*sweep*skirt;
  // Drape across the two knees rather than translating the entire skirt
  // with an average knee. Ease each contact out across the front panel.
  float y=height+rise;
  for(auto pad:{near,far}){
   float across=clothX-pad.lateral;
   float r0=.079f+.012f*ss(.48f,.75f,y);
   float muzzle=pad.now*ss(.855f,.447f,y)+r0-.62f*sq(across)/r0;
   float allow=ss(.037f,.553f,d)*ss(.83f,.56f,y);
   depth=mix(depth,-Pace::softMin(-depth,-muzzle,.027f),allow);
  }
  V anchored=b.p(clothX,height+b.breath*ss(.986f,1.242f,height),depth);
  float trail=.163f*(prior.side-a.side)+.0048f*b.swing;
  V hanging=hip+Y*(height-Pace::hipHeight)+a.x*(clothX+trail*skirt)+a.z*depth;
  return mix(anchored,hanging,ss(.89f,.598f,height))+Y*rise;
 };
 // Shared vertices and normals from the deformed surface preserve folds
 // at grazing angles, including the changing borders of the opening.
 vector<Vert> strip((rings+1)*(bands+1));
 auto v=[&](int i,int j)->Vert&{return strip[i*(bands+1)+j];};
 for(int i=0;i<=rings;i++)for(int j=0;j<=bands;j++)v(i,j)={cloth(i,j),{},{j/float(bands),i/float(rings)}};
 for(int i=0;i<=rings;i++)for(int j=0;j<=bands;j++){
  V across=v(i,min(bands,j+1)).p-v(i,max(0,j-1)).p;
  V along=v(min(rings,i+1),j).p-v(max(0,i-1),j).p;
  v(i,j).n=unit(cross(along,across));
  if(i&&j)g.quad(v(i-1,j-1),v(i-1,j),v(i,j),v(i,j-1),i==1?facing:coat);
  if(!i&&j)g.stick(v(i,j-1).p,v(i,j).p,.0024f,binding,4);
  if(i==1&&j)g.stick(v(i,j-1).p,v(i,j).p,.0011f,stitch,3);
 }
 for(int i=1;i<=rings;i++){
  for(int j:{0,bands/4,bands/2,bands*3/4,bands}){
   if((j==0||j==bands)&&i>11&&j==bands)continue;
   V q=v(i-1,j).p,p=v(i,j).p;
   g.stick(q,p,j==bands/2?.0035f:.0016f,binding,4);
   if((j==0||j==bands)&&i<=11)g.quad(q,p,p+a.z*.013f,q+a.z*.013f,binding);
  }
 }
 // Stitching and angled pocket openings sit on the deformed outer shell.
 for(int sgn:{-1,1}){
  int j=sgn<0?48:24;
  for(int i=21;i<31;i++){
   int j0=j+sgn*((i-21)/3),j1=j+sgn*((i-20)/3);
   V q=v(i,j0).p+v(i,j0).n*.002f,r=v(i+1,j1).p+v(i+1,j1).n*.002f;
   g.stick(q,r,.006f,binding,5);
   g.stick(q+v(i,j0).n*.0022f,r+v(i+1,j1).n*.0022f,.0045f,facing,5);
  }
 }
 for(int q:{20,26,32,38}){
  V o=v(q,bands/2).p;
  g.ell(o+v(q,bands/2).n*.001f,{.008f,.008f,.0034f},{RUBBER,0x453629},9,b.x,b.up,b.f);
 }
}
void sleeve(const Pace&a,const Upper&b,int sign){
 Arm arm(a,b,sign);
 bool hold=sign>0;
 Mat cuff{COAT,0x305354,16},binding{COAT,0x18383a,14};
 V shoulder=arm.shoulder,hand=arm.hand,elbow=arm.elbow;
 V upper=unit(elbow-shoulder),lower=unit(hand-elbow),wrist=hand-lower*.048f;
 V outside=b.x*sign;
 float flex=1-dot(upper,lower);
 // Axial wrinkling is strongest on the inside of a flexed elbow.
 vector<Ring> sleeve={
   {wrist,.044f,.045f},{wrist-lower*.022f,.048f,.047f},{wrist-lower*.046f,.05f,.051f},
   {mix(wrist,elbow,.28f)+outside*.004f,.052f,.055f},{mix(wrist,elbow,.52f),.055f,.06f},
   {mix(wrist,elbow,.71f)-outside*.002f,.058f,.059f},{mix(wrist,elbow,.85f),.059f,.063f},
   {elbow+outside*.003f,.062f,.066f},{mix(elbow,shoulder,.124f)+outside*.003f,.061f,.063f-.003f*flex},
   {mix(elbow,shoulder,.19f)+outside*.002f,.064f,.068f},{mix(elbow,shoulder,.34f),.065f,.066f},
   {mix(elbow,shoulder,.64f)+outside*.004f,.071f,.075f},{shoulder+upper*.024f,.074f,.08f},{shoulder,.068f,.074f}};
 // Parallel-transport the cross sections across both bends. This prevents
 // a fabric frame change when the forearm swings through horizontal.
 V ref=unit(b.x*.93f-b.f*.15f);
 vector<Vert> band(29);
 vector<Ring> rings;
 for(int j=0;j+1<sleeve.size();j++)for(int k=0;k<3;k++){
  float t=k/3.f;auto &q=sleeve[j],&r=sleeve[j+1];
  rings.push_back({mix(q.p,r.p,t),mix(q.w,r.w,t),mix(q.d,r.d,t)});
 }
 rings.push_back(sleeve.back());
 for(int i=0;i<rings.size();i++){
  auto&c=rings[i];V along=unit(rings[min(int(rings.size()-1),i+1)].p-rings[max(0,i-1)].p);
  ref=unit(ref-along*dot(ref,along));V other=unit(cross(ref,along));
  float t=i/float(rings.size()-1);
  Vert left,old;
  for(int j=0;j<=28;j++){
   float theta=j*TAU/28,cx=cosf(theta),cy=sinf(theta);
   V radial=ref*cx+other*cy;
   float wave=5*theta+t*8.1f+sign;
   float crease=82.f*t+2.3f*cx+1.5f*cy+1.4f*flex;
   float strain=bell((t-.53f)/.153f)*(.45f+.47f*flex)*(.63f-.29f*sign*cx);
   float delta=.0023f*sine(wave)+.0016f*sine(9*theta-7*t)+.0054f*strain*sine(crease);
   V n=unit(radial+(ref*cy-other*cx)*(.164f*cosf(wave))-.55f*along*strain*cosf(crease));
   Vert point{c.p+ref*(cx*c.w)+other*(cy*c.d)+radial*delta,n,{j/28.f,t}};
   if(i&&j)g.quad(old,band[j],point,left,i<6?cuff:coat);
   old=band[j];band[j]=point;left=point;
  }
 }
 g.ell(shoulder,{.07f,.069f,.076f},coat,17,b.x,b.up,b.f);
 g.ell(elbow,{.058f,.06f,.062f},coat,15);
 g.stick(wrist-lower*.014f,wrist-lower*.01f,.048f,binding,17,.047f);
 g.stick(wrist-lower*.056f,wrist-lower*.051f,.054f,binding,18,.054f);
 g.ell(wrist-lower*.033f+outside*.049f,{.004f,.008f,.008f},{RUBBER,0x574239},9,b.x,b.up,b.f);
 g.stick(wrist-lower*.019f,hand,.024f,skin,10,.025f);
 if(hold){
  V out=unit(b.x-b.cane*dot(b.cane,b.x)),around=unit(cross(out,b.cane));
  g.ell(hand+out*.019f-around*.004f,{.021f,.041f,.028f},skin,15,out,b.cane,around);
  for(int i=0;i<4;i++){
   V q=hand+b.cane*((i-1.52f)*.0154f);
   g.curve(q+out*.025f-around*.006f,q+out*.019f+around*.032f,q-out*.027f+around*.024f,q-out*.014f-around*.008f,
           .0085f,.0065f,skin,8,6,.021f);
  }
  g.curve(hand+out*.026f+b.cane*.006f,hand+out*.019f+b.cane*.044f-around*.025f,
          hand-out*.014f+b.cane*.035f-around*.017f,hand-out*.019f+b.cane*.016f,.011f,.008f,skin,9,7,.02f);
 }else{
  V normal=unit(outside-lower*dot(lower,outside)),wide=unit(cross(normal,lower));
  // Loose fingers curl a little towards the leg, then open before contact.
  float loose=1-ss(.06f,.83f,a.reach);
  float pendulum=Pace::twist(a.frame-5.12f,4.23f)*a.step;
  V down=unit(lower*.372f-b.up*(.57f-.53f*a.reach)
             +b.f*(.062f+.534f*a.reach+.026f*b.lag+loose*(.069f*pendulum-.045f))
             +outside*(.028f*loose*b.fall));
  float present=ss(158.7f,173,a.frame);
  down=unit(mix(down,Arm::touchAxis,present));
  normal=unit(mix(unit(normal+b.f*(.156f+.127f*b.swing+loose*(.131f+.071f*b.lag))),Arm::touchNormal,present));
  wide=unit(cross(normal,down));normal=unit(cross(down,wide));
  g.ell(hand,{.0187f,.041f,.032f},skin,15,normal,down,wide);
  // A staggered knuckle arc and separate bends prevent a closed mitten
  // silhouette. The middle fingers uncurl last as the palm turns to the root.
  const float lengths[4]={.041f,.052f,.059f,.053f},curl[4]={.67f,.72f,.55f,.312f};
  for(int i=0;i<4;i++){
   float flex=curl[i]*(1-.89f*ss(.027f*i,1,a.reach))+.045f*b.lag+
              loose*(.115f+.042f*pendulum-.036f*b.fall+.046f*ss(78,109,a.frame));
   float l=lengths[i],spread=i-1.5f;
   V start=hand+wide*(spread*.0143f)+down*(.024f-.0021f*sq(spread));
   V knuckle=start+down*.008f+normal*.0012f;
   V middle=knuckle+down*(l*.46f)-normal*(.0094f*flex)+wide*(spread*.002f);
   V end=middle+down*(l*(.503f-.323f*flex))-normal*(.0321f*flex)+wide*(spread*(.002f+.002f*a.reach));
   g.ell(knuckle,{.0075f,.010f,.0076f},skin,9,normal,down,wide);
   g.curve(start,knuckle,knuckle+down*.0075f,middle,.0076f,.0065f,skin,6,6,.017f);
   g.curve(middle,middle+down*(.013f-.005f*flex),end+normal*(.01f*flex),end,.0065f,.0054f,skin,6,6,.017f);
   g.ell(end,{.0051f,.0051f,.0051f},skin,7);
  }
  g.curve(hand+wide*.019f-down*.019f,hand+wide*.04f-down*.007f,hand+wide*.046f+down*.012f-normal*.009f,hand+wide*.039f+down*.026f-normal*.021f,.0105f,.0067f,skin,9,7,.018f);
 }
}
void walk(float frame){
 Pace a(frame);Upper b(a);
 Pace late(frame-1.82f),prior(frame-3.64f);
 V kl=trouser(a,-1,late,prior),kr=trouser(a,1,late,prior);
 mac(a,b,kl,kr,late,prior);
 auto p=[&](float lr,float y,float fb){return b.p(lr,y+b.breath,fb);};
 Mat flap{COAT,0x325756,16},seam{COAT,0x193a3b,14};
 // The rain cape moves over the loaded right shoulder. Its lower
 // seam trails the shift and the raised arm takes up the slack.
 Upper lag(late),back(prior);
 float slope=.039f+.067f*a.lift-.021f*b.swing-.046f*a.reach;
 V crossGrain=unit(b.x+b.up*slope);
 float drape=.21f*dot(lag.neck-b.neck,b.f)+.003f*b.follow;
 auto seamPoint=[&](float lr,float y,float fb){return p(lr,y+lr*slope,fb+drape);};
 loft({{seamPoint(0,1.137f,-.018f),.184f,.145f},{seamPoint(0,1.153f,-.018f),.185f,.146f},
   {p(0,1.221f,.004f),.202f,.129f},{p(0,1.267f,.018f),.174f,.119f},
   {p(0,1.299f,.031f),.115f,.096f}},flap,.029f,6.8f,48,crossGrain,b.f);
 loft({{p(0,1.248f,-.009f),.145f,.121f},{p(0,1.288f,.004f),.133f,.122f},
   {p(0,1.319f,.029f),.116f,.109f},{p(0,1.343f,.034f),.114f,.107f}},flap,.035f,3.6f,42,b.x,b.f);
 for(int edge=0;edge<2;edge++){
  V last;
  for(int j=0;j<=40;j++){
   float t=j*PI/40;
   V v=p(.1155f*cosf(t),1.337f-.008f*edge+.002f*sinf(3*t),.031f-.109f*sinf(t));
   if(j)g.stick(last,v,.0017f,edge?flap:seam,5);last=v;
  }
 }
 g.curve(seamPoint(-.166f,1.139f,-.078f),seamPoint(-.098f,1.131f,-.187f),seamPoint(.092f,1.133f,-.188f),seamPoint(.165f,1.14f,-.079f),.0022f,.0024f,seam,24,5,.02f);
 humanHead(b.head());
 V impulse=(back.apex-lag.apex)+(b.apex-lag.apex);
 V recoil=-impulse*(.34f/sqrtf(1+impulse.len2()/.000285f));
 umbrella(b.apex,-b.cane,b.hood,recoil);
 V grip=b.grip,cane=b.cane;
 g.stick(grip-cane*.066f,grip+cane*.051f,.0123f,{RUBBER,0x32251b},12);
 g.stick(grip+cane*.045f,grip+cane*.051f,.013f,{METAL,0x846749},11);
 g.curve(grip-cane*.059f,grip-cane*.14f,grip-cane*.152f-b.f*.062f,grip-cane*.093f-b.f*.062f,.0092f,.0093f,{RUBBER,0x37271b},14,8,.017f);
 for(int sign:{-1,1})sleeve(a,b,sign);
}

struct DropHit{
 float light,shade,side;
 void add(float u,float v,float k,int s,float visibility=1.f){
  int x=floor(u*k),y=floor(v*k);
  float z=chash(x,y,s);if(z>.67f)return;
  float h=chash(x,y,s+1813);
  float r=(.061f+.158f*h*h);
  float a=(fract(u*k)-(.226f+.548f*fract(z*13.2f)))/r,b=(fract(v*k)-(.22f+.56f*fract(h*5.61f)))/r;
  float rr=a*a+b*b;
  if(rr>1.8f)return;
  float l=gauss(2.7f*sqrt(sq(a+.28f)+sq(b+.42f)))+.47f*gauss(3.f*sqrt(sq(a-.16f)+sq(b-.52f)));
  light+=(l+.042f*sm(1.05f,.78f,rr))*visibility;
  shade+=sm(1.51f,.48f,rr)*(.36f+.29f*gauss(7*(rr-.72f)))*visibility;
  side+=a*sm(1.22f,.53f,rr)*visibility;
 }
};

float3 canopyLight(Cut panel,float2 uv,float3 N,float3 it,float3 view,float s){
    float u=uv.x,v=uv.y;
    float3 side=panel.side.xyz,across=panel.across.xyz;
    float du=panel.side.w,fp=panel.across.w,rb=panel.dye.w;
    float seed=panel.marks.x,skew=panel.marks.y,pack=panel.marks.z,bias=panel.marks.w;
    float clothAge=panel.fit.x,roughness=panel.fit.y,detail=panel.fit.z,finer=panel.fit.w;
    bool dipped=panel.wear.x>.5f,crushed=panel.wear.y>.5f,hero=panel.wear.z>.5f;
    int style=int(panel.wear.w),id=int(panel.model.x),seg=int(panel.model.y),segs=int(panel.model.z);
    uint key=id*911u+seg*431u;
    float rad=panel.model.w,ribPhase=seed*tau;
   // Flat cutting coordinates. Neither the rain beads nor the weave swim
   // as the canopy rolls and flexes. U is the approximate warp direction.
   float U=v*rb*(1.f+.178f*v*v),B=(u-.5f)*du*rb*v;
   float edge=min(u,1-u)*du*v*rb;
   float hem=(1-v)*rb*1.46f;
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
   float line=(u-.46f-.085f*skew-.058f*skew*v+.016f*broad)*v*rb*du;
   float fold=line/(.006f+.004f*seed+foot);
   float set=sm(.09f,.37f,v)*(.58f+.46f*sin((4.f+pack*6)*v+ribPhase)+.56f*broad);
   float crease=fold*gauss(fold)*set;
   float flutter=sm(.53f,.97f,v);
   float biasFold=(U+.72f*B-.334f-.188f*pack+.01f*broad)/(.0043f+foot);
   float diagonal=biasFold*gauss(biasFold)*sm(.19f,.06f,abs(B+.051f*skew));
   float gather=sm(.055f,.004f,edge)*slate;
   float pucker=sin(U*(144.f+pack*54.f)+55.f*edge+skew)*gather;
   float gatherLine=u-.52f+.115f*v-.033f*skew+.009f*tex+.024f*broad;
   float pressed=0,trap=0,drain=0;
   if(crushed){
    float peak=gatherLine/(.016f+.014f*v+foot*2);
    float valley=(gatherLine+.075f+.022f*sin(6.7f*v+ribPhase))/(.021f+.014f*v+foot*2);
    pressed=(peak*gauss(peak)-.51f*valley*gauss(valley))*sm(.12f,.53f,v);
    trap=(gauss(peak)*.13f+.068f*gauss(valley))*sm(.27f,.69f,v);
   }
   if(dipped){
    float path=u-.63f-.066f*sin(4.1f*v+.12f)-.021f*broad-.004f*tex;
    float run=gauss(path/(.021f+.043f*flutter+.011f*tex));
    drain=sm(.32f,.92f,v)*(run*(.66f+.39f*(broad+.38f*tex))+.28f*gauss((path-.04f)*6.3f));
   }
   float wrinkles=.045f*sin(u*(25.f+13.f*seed)+v*6.f+ribPhase)*flutter
                 +.024f*tex+.074f*broad+.29f*crease+.047f*pucker+.29f*pressed;
   float channel=sm(.028f,.004f,lip)*slate;
   N=normalize(N+across*(wrinkles+sideSign*(.058f*ridge-.025f*channel))
          +side*(.093f*diagonal+.014f*pucker+.035f*tex+.021f*broad));
   float rim=1.f-sat(dot(view,N));
   float3 sky=float3(-.46,.74,.90);
   float3 lamp=normalize(float3(-.72f,.51f,.42f)),light=normalize(float3(.58f,-.2f,.76f));
   float diffuse=sm(-.63f,1.37f,dot(N,sky));
   float hot=max(0.f,dot(N,lamp));
   float facing=max(0.f,dot(N,light));
   float3 R=N*(2*dot(N,view))-view;
   float facingCard=sat(.36f+.53f*R.z+.33f*R.y);
   float3 c=panel.dye.xyz;
   if(style==1){
    float stripe=fract((B+.17f*U)*29.f);
    float bands=sm(.077f,.026f,abs(stripe-.8f))*.145f+sm(.032f,.011f,abs(stripe-.61f))*.104f;
    c=mix(c,float3(.74,.73,.65),bands*sm(40.f,140.f,rad));
   }
   if(style==2){
    float av=fract((U+B*.41f)*13.4f),bv=fract((B-U*.41f)*13.4f);
    c*=.80f+.17f*sm(.52f,.46f,av)+.18f*sm(.4f,.52f,bv);
    c+=float3(.33,.29,.25)*(.30f*(gauss((av-.11f)*21)+gauss((bv-.91f)*21)));
   }
   if(style==3)c+=float3(.085,.076,.062)*sm(.014f+foot,.007f,abs(hem-.032f));
   float wicking=sat(.60f+.47f*tex+.88f*broad+.18f*skew);
   float wetSeam=sm(.008f+.015f*wicking,.002f,edge)*(.31f+wicking)*slate;
   float tide=sm(.039f+.027f*broad,.004f,hem)*(.48f+wicking);
   float wet=sat(.54f+.41f*tex+.51f*broad+.19f*patch+.4f*wetSeam+.16f*tide);
   float localExposure=sat(.48f+.25f*sin(it.x*1.8f+it.y*.5f)+.27f*cos(it.x*.8f-it.y*.99f));
   float ambient=.335f+.474f*diffuse+.091f*facing+.118f*hot+.132f*localExposure;
   float lightbox=glow((R.x+.37f+.28f*R.y)*4.4f)*sm(-.59f,.39f,R.y+.45f*R.z);
   float slit=glow((R.x+.61f+.08f*R.y)*17.f)*sm(-.03f,.69f,R.y);
   float far=glow((R.x-.49f-.04f*R.z)*5.3f)*sm(-.16f,.6f,R.z+.31f*R.y);
   float3 halfRay=normalize(normalize(sky)+view),tangent=normalize(across-N*dot(N,across));
   float shine=gauss(4.6f*dot(tangent,halfRay))*gauss(2.31f*dot(cross(N,tangent),halfRay))*sat(dot(N,halfRay));
   float sheen=roughness*(.38f+.36f*facingCard+.39f*rim)*(.52f+.64f*wet);
   float wear=(.37f+.42f*clothAge)*sat(.39f+patch+1.2f*broad+.34f*tex);
   float grad=1.f+tex*.074f+broad*.152f+patch*.084f-.118f*tide-.14f*wetSeam+.077f*diagonal
              -.082f*gauss(fold)*set-trap+.183f*pressed-.255f*drain;
   float3 warmRef=float3(1.f,.675f,.387f),coolRef=float3(.604f,.81f,.94f);
   if(hero){
    // Light transmitted through one layer stays red. The rolled hem and
    // the seam allowances below have two or three layers of cloth.
    c*=float3(1,.75f+.37f*diffuse,.76f+.48f*diffuse);
    c+=float3(.092,.019,.007)*(.51f+.56f*hot+.39f*sm(.83f,.16f,v));
   }
   c=mix(c,float3(.54,.44,.32),.079f*wear);
   c*=ambient*bias*grad;
   c+=coolRef*((.008f+.041f*facingCard+.107f*shine+.091f*far)*sheen);
   c+=warmRef*((.103f*lightbox+.116f*slit)*(.47f+.69f*localExposure)*(.38f+wet)*roughness);
   c+=float3(.43,.65,.79)*((.074f+.128f*facingCard)*sq(rim));
   if(hero)c+=float3(.048,.006,.002)*(.38f+.62f*hot+.19f*diffuse);
   // Unequal seam allowance, relief on the lit side and short lockstitches.
   float yarnMix=sm(.0001f,.00095f,foot),stitch=sm(.16f,.32f,fract((U+.0002f*tex)*216.f));
   stitch*=sm(.92f,.74f,fract((U+.0002f*tex)*216.f));
   float sew=mix(stitch,.35f,yarnMix);
   float piping=gauss((hem-.0085f-.0006f*tex)/(.00068f+foot*.65f));
   float reinforce=sm(.027f,.013f,edge+.28f*hem)*sm(.067f,.021f,hem);
   c*=1-.225f*seam-.19f*sm(.011f+foot,.007f,hem)-.17f*reinforce;
   c+=float3(.145,.112,.09)*((.29f+.46f*sew+.29f*sideSign)*ridge+(.38f+.4f*sew)*piping)*detail;
   c*=1-.23f*sm(.004f+foot,.0002f,hem);
   if(finer>.03f){
    // Warp and weft are lighter on creases that have been repeatedly folded.
    float yarn=d2(B*947.f,U*317.f,key+101)+.64f*d2(B*261.f,U*872.f,key+179);
    c*=1+.096f*finer*yarn*(.77f+wear+.68f*abs(crease));
   }
   if(seg==(id+2)%segs&&v>.475f&&v<.92f&&u>.30f&&u<.73f){
    float strip=B-(.084f*(U-.412f)+.0056f*sin(26*U))+.0006f*tex;
    float end=U-.487f+.076f*strip+sq(strip)*9.f;
    float in=max(abs(strip)-.0136f,max(.288f-U,end));
    float edgeRoll=gauss((in+.0021f)/(.00096f+foot*.42f));
    float shadow=sm(.006f,.0001f,in-.0031f)*sm(.30f,.465f,U);
    float3 strap=c*(.70f+.14f*cos(131.f*strip-1.3f)+.062f*sin(U*47.f));
    strap+=float3(.167,.141,.119)*edgeRoll*(.46f+.44f*sew);
    c=mix(c*(1-.36f*shadow),strap,sm(foot,-foot,in));
    float dx=strip/.0076f,dy=(end+.016f)/.0077f,r=dx*dx+dy*dy;
    if(r<1.44f){
     float l=gauss((sqrt(r)-.86f)*8.f);
     float3 snap=float3(.102,.111,.107)*(.74f+.39f*dy)+float3(.31,.253,.164)*(l*(.63f+.45f*dx));
     snap+=float3(.58,.58,.52)*gauss(5.8f*sqrt(sq(dx+.38f)+sq(dy-.39f)));
     c=mix(c,snap,sm(1.24f,.93f,r));
    }
   }
   if(detail>.02f){
    // Worn proofing sheds water unevenly. Small, pinned beads give way to
    // a drop that spills down a crease and leaves a darker, tapered track.
    float island=fb(B*21.f,U*13.f,key+873);
    DropHit dp={0,0,0};float beads=detail*sat(.60f+1.08f*broad+.79f*patch+.31f*seed+.68f*island);
    dp.add(B,U,46.f,key+99,.77f*beads);
    dp.add(U*.98f,B,86.f,key+17,beads*sm(83,325,rad));
    dp.add(B,U,158.f,key+67,beads*.30f*finer);
    float trail=0;
    for(int j=0;j<4;j++){
     float stream=.15f+.70f*rnd(key+232+37*j);
     float wander=.009f*sin(12.f*v+ribPhase)+.003f*sin(38.f*v+skew);
     float lateral=(u-stream-wander)*du*v*rb;
     if(abs(lateral)>.008f||v<.20f)continue;
     float age=fract(s*(.37f+.33f*rnd(key+342+j))+rnd(key+31+j));
     float start=.22f+.43f*rnd(key+40+j),to=start+1.08f*age*age;
     float len=(v-to)*rb*1.33f;
     float size=.0025f+.0021f*age;
     trail+=gauss(lateral/(size*.55f))*sm(start,start+.09f,v)*sm(.001f,-.025f,len)*sm(-.23f,.0f,len);
     float ax=lateral/size,ay=len/(size*1.38f),rr=sq(ax)+sq(ay);
     if(rr<1.4f){
      dp.shade+=.48f*sm(1.31f,.51f,rr);
      dp.light+=.93f*gauss(3.5f*sqrt(sq(ax+.28f)+sq(ay+.39f)))+.28f*gauss(3.1f*sqrt(sq(ax-.21f)+sq(ay-.63f)));
     }
    }
    c*=1.f-min(.72f,dp.shade*.83f+trail*.17f*detail);
    c+=mix(coolRef,warmRef,sm(-1,1,-R.x))*(dp.light*(.56f+.42f*diffuse+.38f*shine)+dp.side*.042f+trail*detail*sheen*.09f);
    // Water runs to the low side of a seam. The two paths join at a
    // crease and shed one larger bead. A darker wet track remains behind.
    if(hero&&v>.21f&&(seg==2||seg==4||seg==5||seg==6)){
     float tick=fract(s*(.89f+.38f*pack)+.738f*skew+float(seg)*.39f);
     float front=.28f+tick*(.165f+.86f*tick);
     float route=(seg==2||seg==5?.84f:.115f)+.021f*sin(v*12.3f+skew)+.006f*sin(v*39.f)+.004f*broad;
     float joining=sm(.66f,.38f,v);
     float bend=(seg==2||seg==5?-1.f:1.f)*.122f*joining;
     float crosscut=du*v*rb;
     float across1=(u-route)*crosscut;
     float across2=(u-route-bend)*crosscut;
     float branch=sm(.64f,.55f,v);
     float dist=(front-v)*rb*1.32f;
     float active=sm(.26f,.39f,v)*sm(.004f,.026f,dist)*sm(.128f,.019f,dist)*sm(1.27f,.94f,front);
     float width=.00091f+.0006f*tick+.00041f*island+.00045f*min(fp*428.f,1.f);
     float hill=gauss(across1/width)+branch*gauss(across2/(.78f*width));
     float rim=gauss((across1+width*.81f)/(.47f*width))+.62f*branch*gauss((across2+width*.68f)/(.49f*width));
     float beadSize=.0024f+.0028f*sq(tick);
     float2 h=float2(across1,dist*.65f)/beadSize;
     float head=sm(1.18f,.54f,dot(h,h));
     c*=1.f-.26f*hill*active-.27f*head;
     float spec=gauss(length(h+float2(.37f,.24f))*3.1f)+.37f*gauss(length(h-float2(.11f,.58f))*4.3f);
     c+=coolRef*(spec*.74f+active*rim*(.13f+.23f*beads));
    }
   }
   float sweep=glow((it.x-.26f*it.y-2.3f+1.2f*s)*2.17f)*sm(.0f,.76f,s);
   c*=.93f+.14f*localExposure;
   c+=warmRef*(sweep*(.029f+.063f*hot+.106f*slit+.082f*lightbox+.13f*shine));

   // Broken reflections in the wet warp follow the bend of the fabric.
   float band=glow((R.x-.28f*R.y-.47f)*11.f)*sm(.22f,.84f,R.z);
   float sheenBreak=sm(-.33f,.28f,broad+.63f*tex+patch*.27f-.063f);
   float collected=sm(.24f,.92f,v)*sm(.29f,.94f,wet);
   float runnel=sm(.15f,.89f,v)*gauss((abs(u-.45f-skew*.16f+.025f*broad)-.132f)*66.f);
   float pulse=sm(.11f,.0f,abs(fract(s*(.49f+.23f*seed)+pack-v*.92f)-.5f));
   float glimmer=(.017f+.057f*sheenBreak)*(.55f+collected);
   c+=coolRef*(glimmer*(band*1.51f+slit*.64f)+runnel*pulse*(.23f+.22f*shine));
   c+=warmRef*(glimmer*lightbox*.55f);
   // The wet cloth darkens unevenly as runoff saturates the lower panels.
   float wash=sm(-.23f,.33f,patch*1.17f+broad+.33f*tex);
   float fabric=sm(.81f,.15f,dot(N,normalize(float3(-.78f,.39f,.75f))));
   c*=1.f-.087f*wash*(.3f+.7f*v)-.051f*fabric;
   if(hero){
    c*=float3(.88f,.97f,.98f)*(1.f-.105f*fabric);
    c+=float3(.115f,.080f,.059f)*(glow((R.x-.22f*R.y+.21f)*9.f)*(.29f+.56f*wash)*sm(-.23f,.84f,R.y));
   }
   return c;
}

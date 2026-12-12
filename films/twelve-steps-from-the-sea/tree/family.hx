// The two seated figures share one set of contacts. Metres in world space,
// with +Z out to the bay. Their hips stay on the granite throughout.
struct Kin {
 V root,x,z;
 float scale,lean,yaw,breath,settle;
 bool little;
 V at(float a,float b,float c)const{
  float upper=ss(.168f,.51f,b),rise=breath*upper;
  // Her ribs move towards him. Her outside shoulder stays under his palm.
  if(little){
   a-=.012f*ss(-.04f,-.164f,a)*ss(.307f,.468f,b);
   a+=(.012f+.016f*settle)*ss(.109f,.242f,b)*ss(.497f,.267f,b);
  }
  float rib=rise-(little?.0057f:.0038f)*upper*settle;
  float roll=(little?.021f:-.007f)*a*upper*(.29f+.71f*settle);
  if(!little){
   float turn=yaw*(.21f+.79f*ss(.078f,.467f,b));
   V across=orient(X,turn),front=orient(Z,turn);
   return root+X*(b*lean-.008f*settle*ss(.085f,.23f,b)*ss(.51f,.24f,b))+across*a+Y*(b+rib+roll)+front*c+
          Z*(.077f*b-.51f*rise+.008f*upper*settle);
  }
  // She turns towards him first. The near shoulder swings round to
  // bring the right upper arm out along his flank.
  float turn=yaw*ss(.092f,.484f,b);
  V across=orient(X,turn),front=orient(Z,turn);
  return root+(X*(b*lean)+across*a+Y*(b+rib+roll)+front*c+
        Z*(.061f*b-.51f*rise-.012f*upper-.003f*upper*settle))*scale;
 }
};
// Her palm stops travelling when they touch. The small squeeze that
// follows flexes only her fingers and the fabric beneath them.
static float fmGather(float seconds){return ss(8.948f,10.66f,seconds);}
static float fmBell(float v){return expf(-v*v);}
static V joint(V s,V w,float upper,float lower,V pole){
 V chord=w-s;float length=chord.len();
 V line=unit(chord),bend=unit(pole-line*dot(pole,line));
 float reach=.5f*(length+(sq(upper)-sq(lower))/max(length,1.e-5f));
 return s+line*reach+bend*sqrtf(max(0.f,sq(upper)-sq(reach)));
}
static Ring fmBlend(const vector<Ring>&knots,float u){
 int end=int(knots.size())-1;
 float f=sat(u)*end;int i=min(end-1,int(f));f-=i;
 auto&b=knots[i];auto&c=knots[i+1];auto&a=knots[max(0,i-1)];auto&d=knots[min(end,i+2)];
 auto blend=[&](auto l,auto x,auto y,auto r){
  return x+((y-l)+(l*2.f-x*5.f+y*4.f-r+(x*3.f-l-y*3.f+r)*f)*f)*(.5f*f);
 };
 return {blend(a.p,b.p,c.p,d.p),blend(a.w,b.w,c.w,d.w),blend(a.d,b.d,c.d,d.d)};
}
// The shirt is sewn as a continuous surface around the moving armhole.
// Its 64 columns and 52 rows put the left side at column 32. A loop
// of 64 shared vertices circles the shoulder at row 38.
// Remove a curved opening in the back and front panels. The turned sleeve
// reuses the same boundary, including the section tucked under the arm.
static constexpr int fmSide=8,fmCy=38,fmCx=32,fmLoop=8*fmSide;
array<Vert,fmLoop> yoke{};
static bool fmInsideArmhole(int i,int j){
 return i>fmCy-fmSide&&i<=fmCy+fmSide&&j>=fmCx-fmSide&&j<fmCx+fmSide;
}
static void fmRoundYoke(vector<Vert>&cloth,int n,int ring){
 const auto old=cloth;
 auto get=[&](float y,float x){
  int i=int(y),j=int(x);float dx=x-j,dy=y-i;
  auto row=[&](int off){return mix(old[off].p,old[off+1].p,dx);};
  return mix(row(i*ring+j),row((i+1)*ring+j),dy);
 };
 for(int i=1;i<n;i++)for(int j=1;j<ring-2;j++){
  int x=j-fmCx,y=i-fmCy,d=max(abs(x),abs(y));
  if(!d||d>=fmSide+7)continue;
  float a;
  if(y==d)a=-x;
  else if(x==-d)a=2*d-y;
  else if(y==-d)a=4*d+x;
  else a=6*d+y;
  a*=PI/(4*d);
  float blend=ss(fmSide+7,fmSide,d);
  float xx=mix(float(x),-d*sinf(a),blend);
  float yy=mix(float(y), d*cosf(a),blend);
  cloth[i*ring+j].p=get(i+yy-y,j+xx-x);
 }
}
void fmRememberSeam(const vector<Vert>&cloth,int stride){
 for(int k=0;k<fmLoop;k++){
  int a=fmSide,x=0,y=0;
  if(k<a){x=-k;y=a;}
  else if(k<3*a){x=-a;y=2*a-k;}
  else if(k<5*a){x=k-4*a;y=-a;}
  else if(k<7*a){x=a;y=k-6*a;}
  else{x=8*a-k;y=a;}
  yoke[k]=cloth[(fmCy+y)*stride+fmCx+x];
 }
}
void fmJoinYoke(vector<Vert>&shirt,int n,int stride){
 int end=roundf(.649f*n);
 for(int j=0;j<=fmLoop;j++){
  float v=j/float(fmLoop),angle=TAU*v;
  float crown=cosf(angle),back=-sinf(angle);
  const Vert& a=yoke[j%fmLoop];V b=shirt[end*stride+j].p;
  V chord=b-a.p;
  float len=max(.001f,chord.len());
  V start=chord-a.n*dot(chord,a.n);
  V exit=shirt[(end+2)*stride+j].p-shirt[(end-2)*stride+j].p;
  V normal=unit(mix(a.n,unit(b-shirt[end*stride+(j+fmLoop/2)%fmLoop].p),.5f));
  V t0=unit(mix(chord,unit(start)*len,.678f))*len;
  V t1=unit(mix(chord,unit(exit)*len,.72f))*len;
  for(int i=0;i<end;i++){
   float u=i/float(end),f=sq(u)*(3-2*u);
   V center=mix(a.p,b,f)+t0*(u*sq(1-u))-t1*(sq(u)*(1-u));
   float fold=u-.694f+.126f*crown+.05f*back;
   float ease=.0022f+.00038f*crown+.00115f*back;
   float crease=.0029f*fmBell((fold+.084f)/.083f)-.0022f*fmBell(fold/.056f);
   float seam=.0011f*fmBell((fold+.29f)/.04f)-.0011f*fmBell((fold+.345f)/.035f);
   float ripple=.00127f*sinf(3*angle+u*5.5f)+.00053f*sinf(13*angle+.9f);
   shirt[i*stride+j].p=center+normal*(sq(sinf(PI*u))*(ease+crease+seam+ripple));
  }
 }
}
// Transport a cross section around a curved limb. Normal variation follows
// the actual cloth, including compression on the inside of a turn.
void fmSweep(const vector<Ring>&knots,Mat m,V axis,float fabric=0,float seed=0,
             int around=22,int sub=3,bool hem=false,bool upright=false,V guidedEnd={},float guideFrom=.72f){
 int n=(int(knots.size())-1)*sub,stride=around+1;
 vector<Ring> path(n+1);vector<Vert> map(stride*(n+1));
 for(int i=0;i<=n;i++)path[i]=fmBlend(knots,i/float(n));
 V across=axis;
 for(int i=0;i<=n;i++){
  auto&r=path[i];
  float u=i/float(n);
  V t=upright?Y:unit(path[min(n,i+1)].p-path[max(0,i-1)].p);
  if(m.id==39)across=unit(mix(X,axis,ss(.131f,.71f,u)));
  if(m.id==40)across=unit(mix(X,axis,.21f+.79f*ss(.158f,.678f,u)));
  across=unit(across-t*dot(t,across));
  if(guidedEnd.len2()>.5f&&u>guideFrom){
   V target=unit(guidedEnd-t*dot(t,guidedEnd));
   if(dot(target,across)<0)target=-target;
   across=unit(mix(across,target,ss(guideFrom,1,u)));
  }
  V other=unit(cross(across,t));
  for(int j=0;j<=around;j++){
   float v=j/float(around),theta=TAU*v,ca=cosf(theta),sa=sinf(theta);
   float pull=.15f*sinf(3*theta+seed+5.7f*u)+.46f*sinf(6*theta-2.3f*u+.77f*sinf(8.7f*u+seed));
   pull+=.21f*sinf(11*theta+seed+5.1f*u+.8f*sa)+.12f*sinf(17*theta-3.8f*u+seed);
   float crease=u-.56f-.15f*ca+.05f*sa;
   float fold=.51f*fmBell((crease-.049f)/.056f)-.76f*fmBell(crease/.04f);
   if(upright){
    fold=.54f*sinf(24.f*u+3.6f*ca+seed)*fmBell((u-.263f)/.162f);
    fold+=.38f*fmBell((u-.595f-.13f*ca)/.039f)-.48f*fmBell((u-.639f-.13f*ca)/.029f);
    pull*=.48f+.68f*ss(.82f,.27f,u);
   }
   if(hem)fold+=.31f*fmBell((u-.91f)/.037f)-.19f*fmBell((u-.86f)/.019f);
   float amp=1.f+fabric*(pull+fold);
   V p=r.p+across*(ca*r.w*amp)+other*(sa*r.d*amp);
   if(upright&&m.id==40){
    // The yoke lifts towards his left shoulder, and the back gathers
    // diagonally above the waist where the tucked cotton has slack.
    float back=ss(.08f,-.73f,sa);
    float line=u-.604f+.116f*ca+.02f*sinf(4.1f*ca+.69f);
    float gather=u-.235f+.071f*ca+.026f*sinf(3.33f*ca+1.f);
    float dart=.0049f*fmBell((line+.046f)/.038f)-.0056f*fmBell(line/.022f)
              +.0038f*fmBell((line-.051f)/.027f);
    float pleat=.0052f*fmBell((gather+.056f)/.043f)-.0071f*fmBell(gather/.028f)
               +.004f*fmBell((gather-.057f)/.031f);
    float lift=ss(.395f,.709f,u)*ss(.957f,.777f,u);
    float shoulder=ss(.319f,-.492f,ca)*ss(.146f,-.661f,sa);
    float add=.022f;
    float stress=u-.714f+.134f*ca-.038f*sinf(3.61f*ca+.37f);
    float tension=.0087f*fmBell((stress+.035f)/.032f)-.0048f*fmBell(stress/.021f);
    p.z-=add*shoulder*lift+tension*back*ss(.55f,-.39f,ca);
    p.x-=.009f*lift*ss(-.04f,-.96f,ca);
    float scapula=fmBell((u-.673f)/.185f)*ss(-.27f,.695f,ca)*ss(.23f,-.71f,sa);
    p.z-=.012f*scapula;
    p.x+=.008f*scapula;
    p.y+=.001f*lift*shoulder;
    p.z-=.009f*fmBell((u-.734f)/.168f)*ss(.21f,-.87f,ca)*back;
    p+=other*((dart*(.47f-.53f*ca)+pleat)*back);
    // A little ease gathers at the waist where her hand tightens.
    float liftHand=fmGather(sec);
    float along=v-(.725f+.023f*liftHand);
    float high=p.y-(.885f+.058f*liftHand)-(.123f+.228f*liftHand)*along;
    float pinch=fmBell((along-.056f)/.069f)*(.58f+.42f*liftHand);
    float run=high+.35f*along;
    float crease=.0028f*fmBell((run+.022f)/.019f)-.0037f*fmBell((run+.05f)/.014f);
    crease+=.0022f*fmBell((high-.071f+.216f*along)/.017f);
    p+=other*(pinch*(.003f*fmBell(high/.035f)+crease));
    p.y+=ss(.585f,.842f,u)*(.0042f*sinf(3*theta+.63f)-.0034f*ca);
   }
   if(m.id==77){
    float fold=u-.536f+.106f*sa+.071f*ca;
    float armhole=ss(.606f,.19f,u);
    float gather=.0061f*fmBell(fold/.043f)-.0044f*fmBell((fold+.054f)/.03f);
    p.z+=gather*ss(.16f,-.57f,sa);
    p.x-=.033f*sq(armhole);p.y+=.006f*armhole+gather*ca;
    p.z-=.0197f*armhole*ss(.14f,-.677f,sa);
   }
   if(m.id==79){
    // The outer tendon turns over the elbow. The bony ridge tapers
    // away before the rounder forearm muscles meet the wrist.
    float elbow=fmBell((u-.356f)/.071f);
    float flex=fmBell((u-.539f)/.123f);
    float ulna=fmBell((u-.652f)/.201f);
    float crest=powf(sat(.5f+.5f*cosf(theta-1.474f-.48f*u)),5);
    float bend=powf(sat(.5f-.5f*cosf(theta-1.67f)),4);
    V radial=unit(p-r.p);
    p+=radial*((.0061f*crest-.0028f*bend)*elbow+.0037f*flex*bend+.0016f*ulna*crest);
    float palm=ss(.724f,.992f,u);
    p.z-=palm*(.00091f*sinf(11.6f*theta+.41f*u)+.00153f*fmBell((u-.94f)/.044f));
   }
   if(m.id==44&&m.k==COAT){
    float rear=ss(.28f,-.92f,sa),orn=ss(.019f,.156f,u);
    float bias=.065f*ca+.051f*sinf(3.71f*theta+.583f);
    float crimp=.0147f*fmBell((u-.336f+bias)/.069f)-.0104f*fmBell((u-.266f+bias)/.047f);
    p.z-=orn*rear*(crimp+.0044f*sinf(5.f*theta-3.78f*u+.72f));
    p.y+=orn*(.0061f*ca+.0047f*sinf(6.2f*theta+u*4.39f)+.0039f*sinf(3.1f*theta-u*.71f));
    p.y-=.024f*(1-rear)*ss(.31f,.71f,u);
   }
   if(m.id==76){
    float rear=ss(.28f,-.767f,sa);
    float fall=ss(.41f,-.906f,ca);
    float strain=u-.582f-.092f*ca-.037f*sinf(3.14f*theta+1.04f);
    float crease=.0041f*fmBell((strain+.044f)/.042f)-.0048f*fmBell(strain/.031f);
    float slack=.0032f*fmBell((strain-.067f)/.049f)-.0021f*fmBell((strain-.115f)/.026f);
    p+=unit(p-r.p)*((.22f+.78f*rear)*(crease+slack));
    float pit=ss(.05f,-.79f,ca)*fmBell((u-.336f)/.186f);
    p.y-=.026f*pit+fall*ss(.16f,.706f,u)*.009f;
    p.x+=.029f*pit;
    p.z-=.011f*rear*fmBell((u-.35f)/.18f);
    float dart=u-.383f+.045f*ca+.033f*sa;
    float seam=.0023f*fmBell((dart-.02f)/.017f)-.0022f*fmBell(dart/.012f);
    float turned=.0021f*fmBell((u-.841f)/.029f)-.0013f*fmBell((u-.79f)/.017f);
    p+=unit(p-r.p)*(seam+turned);
    p=p-t*((.011f*fall+.026f*sa-.003f*ca)*ss(.401f,1.f,u));
   }
   if(hem)p+=t*(.0037f*ss(.6f,1.f,u)*(sinf(3*theta+seed)+.43f*sinf(7*theta)));
   map[i*stride+j]={p,{},P{v,u}};
  }
 }
 if(m.id==40)fmRoundYoke(map,n,stride);
 if(m.id==76)fmJoinYoke(map,n,stride);
 for(int i=0;i<=n;i++)for(int j=0;j<=around;j++){
  auto&v=map[i*stride+j];
  V along=map[min(i+1,n)*stride+j].p-map[max(i-1,0)*stride+j].p;
  V aroundT=map[i*stride+(j+1)%around].p-map[i*stride+(j+around-1)%around].p;
  V nm=unit(cross(along,aroundT));
  if(dot(nm,v.p-path[i].p)<0)nm=-nm;
  v.n=nm;
  if(m.id==76&&i<5)v.n=unit(mix(yoke[j%fmLoop].n,nm,ss(0,5,i)));
 }
 if(m.id==40)fmRememberSeam(map,stride);
 for(int i=1;i<=n;i++){
  Mat cloth=m;
  if(m.id==76)cloth.a*=1.f-.027f*ss(.02f,.4f,i/float(n))*ss(.78f,.464f,i/float(n));
  if(hem&&i==n-4)cloth.a*=.851f;
  if(hem&&i==n)cloth.a*=.881f;
  for(int j=0;j<around;j++){
   if(m.id==40&&fmInsideArmhole(i,j))continue;
   int k=(i-1)*stride+j;
   g.quad(map[k],map[k+1],map[k+stride+1],map[k+stride],cloth);
  }
 }
 Mat inner=m;if(hem)inner.a*=.668f;
 for(int j=0;j<around;j++){
  if(m.id!=76)g.tri(path.front().p,map[j+1].p,map[j].p,m);
  int q=n*stride+j;g.tri(path.back().p,map[q].p,map[q+1].p,inner);
 }
}
// His crop is brushed off centre. The clippers follow the ridge behind
// each ear and taper at the nape. Fine hairs sit on that same surface.
void fmFatherHead(V neck,float yaw,float lean){
 V x=orient(X,yaw),z=orient(Z,yaw);
 V y=unit(Y+x*lean+z*.125f);x=unit(cross(y,z));z=unit(cross(x,y));
 auto p=[&](float a,float b,float c){return neck+x*a+y*b+z*c;};
 fmSweep({{p(0,-.024f,-.001f),.065f,.056f},{p(-.002f,.028f,-.001f),.053f,.052f},
          {p(0,.061f,.002f),.052f,.053f},{p(0,.09f,.008f),.059f,.065f},
          {p(0,.12f,.016f),.065f,.077f}},skin,x,.003f,2,32,4);
 g.ell(p(0,.148f,.016f),{.076f,.11f,.092f},skin,30,x,y,z);
 for(float dir:{-1.f,1.f}){
  V normal=unit(x*dir*.78f-z*.626f);
  V width=unit(cross(normal,y));
  V root=p(dir*.0746f,.123f,.009f);
  auto ear=[&](float a,float b,float c){
   return root+width*(a*dir-.16f*b)+y*b+normal*c;
  };
  g.ell(ear(.001f,.001f,0),{.0147f,.0262f,.0087f},skin,21,width,y,normal);
  g.ell(ear(-.0014f,-.0169f,-.0012f),{.0092f,.01f,.0075f},skin,16,width,y,normal);
  g.ell(ear(.0007f,.0008f,.0051f),{.0086f,.015f,.004f},Mat(SKIN,0x935433),17,width,y,normal);
  Mat rim(SKIN,0xb36c48);
  V prev;
  for(int i=0;i<=14;i++){
   float u=i/14.f,v=mix(-1.354f,3.81f,u);
   V at=ear(.0115f*cosf(v),.0204f*sinf(v)+.002f,.0046f-.0014f*sinf(v));
   if(i)g.stick(prev,at,mix(.0029f,.0018f,u),rim,6);
   prev=at;
  }
 }
 auto scalp=[&](float a,float t,float extra){
  float u=cosf(a),v=sinf(a),back=ss(.199f,-.803f,v);
  float jaw=ss(.151f,.921f,v);
  float line=mix(.152f,.0699f,back)+.047f*jaw;
  line+=.004f*sq(u)+.0013f*sinf(a*4+.88f)+.0005f*sinf(a*10+1.22f)+.0007f*N(a*9.4f,1.68f);
  float b=mix(.271f,line,1-cosf(t*1.5707963f));
  float cap=sqrtf(sat(1-sq(max(0.f,(b-.162f)/.1095f))));
  float taper=ss(.144f,.065f,b);
  float root=ss(.025f,.38f,t)*ss(1.018f,.54f,t);
  float wave=root*(.0016f*sinf(a*4+2.119f*t)+.0018f*N(a*6.1f+1.21f*t,2.9f*t)+.001f*sinf(a*13+7.3f*t));
  float w=cap*(.084f-.0248f*taper+wave+extra+.0014f*fmBell((b-.106f)/.026f));
  float r=cap*(.102f-.037f*taper+wave+extra+.0019f*fmBell((b-.098f)/.029f));
  float part=.0117f*sq(1.f-t)-.0024f*t;
  return p(u*w+part,b+.33f*wave+.43f*extra,v*r+.011f-.005f*taper);
 };
 const int n=88;vector<Vert> band(n+1);
 for(int k=0;k<=24;k++){
  float t=k/24.f;
  Vert old,left;
  for(int j=0;j<=n;j++){
   float a=TAU*j/n;
   V s=scalp(a,t,0),nm=unit(cross(scalp(a+.002f,t,0)-scalp(a-.002f,t,0),
                                  scalp(a,t+.0012f,0)-scalp(a,t-.0012f,0)));
   if(dot(nm,s-p(0,.15f,.015f))<0)nm=-nm;
   Vert vtx{s,t<.05f?y:nm,{a,t}};
   if(j&&k)g.quad(old,band[j],vtx,left,hair);
   if(j&&!k)g.tri(left,vtx,Vert{p(.0117f,.2718f,.011f),y,{a,.001f}},hair);
   old=band[j];band[j]=vtx;left=vtx;
  }
 }
 for(int i=0;i<n;i++)g.tri(band[i].p,band[i+1].p,p(0,.113f,.006f),hair);
 // Individual clipped hairs soften the transition to bare skin.
 for(int i=0;i<146;i++){
  float a=mix(3.37f,6.037f,(i+h1(i+726)*.64f)/146.f);
  float h=.991f+.0077f*h1(i+11),r=.00028f+.00036f*h1(i+731);
  V root=scalp(a-.0074f,h,.001f),tip=scalp(a,1.f,.0008f)-y*(.0012f+.0028f*h1(i+53));
  g.stick(root,tip,r,Mat(HAIR,0x29221d),4,.00013f);
 }
 Rnd rd(1506);
 for(int i=0;i<194;i++){
  bool fly=!(i%13);
  float a=rd.r(.032f,TAU-.032f),start=rd.r(.035f,.52f),end=rd.r(.829f,1.011f);
  float outer=fly?rd.r(.0012f,.0037f):rd.r(-.0006f,.0016f);
  float curl=rd.r(.78f,1.16f),r=rd.r(.00024f,.00064f);
  Mat strand(HAIR,hair.a*rd.r(.69f,1.35f),2);
  V last;
  for(int j=0;j<=8;j++){
   float u=j/8.f,h=mix(start,end,u);
   V at=scalp(a-curl*.406f*sq(1-u)+.023f*sinf(5.7f*u+3*a),h,outer+.0011f*sinf(PI*u));
   if(j)g.stick(last,at,r*(1-.6f*u),strand,3,r*(1-.68f*u));
   last=at;
  }
 }
}
void fmTorso(const Kin&k,float squeeze){
 auto p=[&](float x,float y,float z){
  float gather=ss(.03f,.18f,y)*ss(.465f,.285f,y);
  return k.at(x+(k.little?.012f:-.014f)*gather*(1.f-.72f*k.settle),y,z);
 };
 float h=k.scale;bool child=k.little;
 Mat m=child?gold:mail;m.id=child?39:40;
 vector<Ring> cloth={
  {p(0,-.007f,-.005f),.154f*h,.108f*h},{p(0,.026f,-.004f),.181f*h,.127f*h},
  {p(0,.063f,-.002f),.188f*h,.136f*h},{p(0,.116f,.003f),.176f*h,.124f*h},
  {p(0,.168f,.004f),(child?.174f:.173f)*h,.112f*h},{p(0,.223f,.005f),.162f*h,.109f*h},
  {p(0,.285f,.001f),.163f*h,.113f*h},{p(0,.372f,-.011f),.176f*h,.124f*h},
  {p(0,.427f,-.014f),.182f*h,.126f*h},{p(0,.477f,-.013f),.187f*h,.115f*h},
  {p(0,.519f,-.011f),.182f*h,.106f*h},{p(0,.548f,-.006f),.149f*h,.094f*h},
  {p(0,.575f,.001f),.097f*h,.077f*h},{p(0,.592f,.006f),.069f*h,.067f*h}};
 fmSweep(cloth,m,k.x,child?.039f:.047f,child?1.5f:3.89f,child?57:64,4,false,true);
 if(child){
  // A loose cotton skirt spreads over the seat and falls past the lip.
  fmSweep({{p(0,-.005f,.066f),.24f*h,.176f*h},{p(0,.024f,.062f),.258f*h,.211f*h},
    {p(-.002f,.072f,.044f),.241f*h,.193f*h},{p(0,.122f,.009f),.213f*h,.156f*h},
    {p(0,.189f,.002f),.172f*h,.125f*h},{p(0,.231f,.001f),.161f*h,.12f*h}},
    gold,k.x,.063f,1.66f,48,4,false,true);
  fmSweep({{p(0,.201f,.002f),.172f*h,.13f*h},{p(0,.207f,.002f),.174f*h,.131f*h},
    {p(0,.239f,0),.17f*h,.125f*h},{p(0,.244f,0),.164f*h,.121f*h}},
    Mat(CLOTH,0xae8053),k.x,.019f,3,38,2,false,true);
  fmSweep({{p(0,.514f,-.016f),.155f*h,.104f*h},{p(0,.553f,-.012f),.147f*h,.109f*h},
    {p(0,.596f,-.003f),.108f*h,.09f*h},{p(0,.618f,0),.081f*h,.079f*h}},
    Mat(SHIRT,0xece4d4),k.x,.021f,2,38,3,false,true);
 }else{
  // Fit the neckband underneath the turned-down points so no strip of
  // bare neck opens between collar and back when he leans.
  fmSweep({{p(0,.538f,-.007f),.105f,.095f},{p(0,.569f,-.004f),.098f,.091f},
    {p(0,.598f,.004f),.076f,.078f},{p(0,.621f,.008f),.071f,.068f}},
    Mat(SHIRT,0xbfb8a7),k.x,.014f,1.2f,38,3,false,true);
  fmSweep({{p(0,.554f,-.015f),.11f,.096f},{p(0,.565f,-.014f),.109f,.098f},
    {p(0,.596f,.002f),.089f,.087f},{p(0,.614f,.008f),.076f,.075f}},
    mail,k.x,.02f,1.77f,44,3,false,true);
 }
 // The knees face the bay. They follow the seated pelvis as he turns
 // towards her from the ribs.
 float angle=child?k.yaw*.14f:k.yaw*.21f;
 for(int side:{-1,1})g.ell(p(.084f*side,.083f,.161f),V{.089f,.081f,.21f}*h,
                        child?gold:dark,24,orient(X,angle),Y,orient(Z,angle));
 V neck=p(0,.593f,.014f);
 float yaw=(child?k.yaw+.042f:.098f+.071f*squeeze)+.026f*sinf(sec*.91f);
 float lean=k.lean+(child?.063f:-.177f);
 if(!child){
  // He bends his head a fraction after she has moved, then rests
  // against her hair. The weight stays with his ribs and his right hand.
  float nest=ss(9.24f,11.45f,sec)-.104f*ss(11.88f,13.35f,sec);
  lean-=.099f*nest;
  yaw+=.061f*nest;
  neck.y-=.005f*nest;
 }
 if(child){
  V up=unit(Y+orient(X,yaw)*lean+orient(Z,yaw)*.125f);
  V right=unit(cross(up,orient(Z,yaw))),front=unit(cross(right,up));
  V crown=neck+(up*.268f+right*.008f+front*.01f)*.934f;
  g.ell(crown,V{.025f,.0055f,.028f}*.934f,hair,26,right,up,front);
  humanHead(neck,true,false,yaw,lean);
 }
 else fmFatherHead(neck,yaw,lean);
}
// The sleeve and the two lengths of bare arm are built over the same
// shoulder, elbow and wrist. The skin runs unbroken inside the turned hem.
void fmArm(V S,V E,V W,bool child,float side,float effort,const vector<Ring>&returnHand={},V palmAxis={}){
 float q=child?.742f:1.f;
 V upper=unit(E-S),lower=unit(W-E);
 V point=unit(upper-lower);
 V sideway=unit(cross(upper,lower));
 V a=E-upper*((returnHand.empty()?.061f:.082f)*q),b=E+lower*((returnHand.empty()?.072f:.091f)*q);
 auto crook=[&](float u){
  V k=E+point*((returnHand.empty()?.009f:.013f)*q);
  return mix(mix(a,k,u),mix(k,b,u),u);
 };
 vector<Ring> skinPath={
  {mix(S,E,.404f),.054f*q,.05f*q},{mix(S,E,.56f),.054f*q,.051f*q},
  {mix(S,E,returnHand.empty()?.67f:.649f),.049f*q,.047f*q},{a,.0427f*q,.041f*q},
  {crook(.208f),.0396f*q,.0393f*q},{crook(.403f),.037f*q,.037f*q},
  {crook(.572f),.036f*q,.0356f*q},{crook(.737f),.038f*q,.038f*q},
  {crook(.882f),.041f*q,.04f*q},{b,.0425f*q,.041f*q},
  {mix(E,W,.438f),.0401f*q,.038f*q},{mix(E,W,.594f),.0345f*q,.0329f*q},
  {mix(E,W,.784f),.03f*q,.0271f*q},{W-lower*(.028f*q),.0273f*q,.023f*q}};
 V along=unit(.677f*X-.731f*Z),width=-unit(cross(Y,along));
 if(!returnHand.empty()){
  width=palmAxis;
  skinPath.insert(skinPath.end(),returnHand.begin(),returnHand.end());
 }else if(child){
  skinPath.push_back({W,.027f*q,.022f*q});
  g.ell(W,V{.023f,.022f,.022f}*q,skin,17);
 }else{
  // As the pisiform and thumb pad find the stone the wrist extends
  // gradually. Carry the forearm surface over the carpal bones and on
  // to the four bases of the fingers so no loose palm intersects it.
  auto hand=[&](float f,float drop){return W+along*f-Y*drop;};
  skinPath.insert(skinPath.end(),{
   {W-lower*.011f,.0271f,.0221f},{hand(.003f,.002f),.0287f,.0229f},
   {hand(.011f,.009f),.0304f,.021f},{hand(.024f,.014f),.0333f,.0198f},
   {hand(.046f,.016f),.0387f,.0183f},{hand(.07f,.0178f),.0395f,.0152f},
   {hand(.088f,.0187f),.033f,.0123f}});
 }
 fmSweep(skinPath,skin,sideway,.0022f,3.71f,32,4,false,false,child&&returnHand.empty()?V{}:width,.575f);
 V lift=unit(Y-upper*dot(Y,upper));
 V cuff=mix(S,E,(returnHand.empty()?(child?.59f:.571f):.522f)+effort*.017f);
 V axis=X;
 Mat shortSleeve=child?gold:mail;shortSleeve.id=child?78:77;
 float cap=child?.761f:1;
 // Gravity keeps the undersides of the sleeves lower than the arm.
 fmSweep({{S-upper*(.066f*cap),.028f*cap,.038f*cap},
  {S-upper*(.041f*cap),.059f*cap,.063f*cap},
  {S-upper*(.015f*cap),.073f*cap,.076f*cap},
  {S+upper*(.022f*cap),.079f*cap,.082f*cap},
  {mix(S,cuff,.398f)-lift*(.004f*cap),.074f*cap,.079f*cap},
  {mix(S,cuff,.67f)-lift*(.006f*cap),.066f*cap,.068f*cap},
  {mix(S,cuff,.825f)-lift*(.004f*cap),.064f*cap,.068f*cap},
  {cuff-upper*(.009f*cap)-lift*(.004f*cap),.064f*cap,.066f*cap},
  {cuff-lift*(.003f*cap),.064f*cap,.065f*cap},
  {cuff+upper*(.002f*cap)-lift*(.003f*cap),.057f*cap,.057f*cap}},
  shortSleeve,axis,child?.049f:.071f,4.42f+side,44,5,true);
}
void fmFinger(V root,V a,V b,V tip,V across,float rad){
 Mat warm(SKIN,0xb36c4a);
 fmSweep({{root,rad,rad*.91f},{mix(root,a,.42f),rad*.93f,rad*.902f},
   {a,rad*.937f,rad*.889f},{mix(a,b,.57f),rad*.811f,rad*.779f},
   {b,rad*.816f,rad*.782f},{tip,rad*.676f,rad*.67f}},warm,across,0,0,10,2);
 g.ell(tip,{rad*.677f,rad*.677f,rad*.677f},warm,8);
}
// Heel of the palm, thumb mound and independently curled digits. The palm
// normal is the surface supporting it, either the stone or her knees.
void fmRest(V w,V direction,V top,float scale,float side){
 V d=unit(direction-top*dot(direction,top)),x=unit(cross(top,d))*(-side);
 auto p=[&](float a,float b,float h){return w+(x*a+d*b+top*h)*scale;};
 if(scale<1)fmSweep({{p(0,-.008f,.003f),.025f*scale,.018f*scale},{w,.028f*scale,.019f*scale},
  {p(.002f,.018f,-.009f),.031f*scale,.019f*scale},{p(.002f,.047f,-.016f),.039f*scale,.0184f*scale},
  {p(.001f,.072f,-.018f),.039f*scale,.015f*scale},{p(0,.09f,-.019f),.033f*scale,.011f*scale}},
  skin,x,0,0,19,3);
 for(int j=0;j<4;j++){
  float a=.0258f-j*.0172f;
  static constexpr float reach[]={.15f,.161f,.155f,.138f};
  float e=reach[j];
  V root=p(a,.076f-.003f*j,-.018f),prox=p(a*1.16f,.106f-.002f*j,-.019f-.0009f*j);
  V distal=p(a*1.3f,e-.018f,-.025f),end=p(a*1.37f,e,-.0273f-.00042f*j);
  fmFinger(root,prox,distal,end,x,(.0093f-.00057f*j)*scale);
 }
 g.ell(p(.025f,.041f,-.016f),V{.021f,.033f,.016f}*scale,skin,14,x,d,top);
 fmFinger(p(.025f,.023f,-.013f),p(.046f,.045f,-.018f),p(.056f,.068f,-.024f),
          p(.052f,.089f,-.026f),top,.0129f*scale);
}
// Her shoulder and the fingers share a frame. The cuff compresses under
// the pads of the fingers where the little sleeve gives way to skin.
struct FamilyContact{
 V shoulder,down,outer,rear;
 float draw;
 FamilyContact(V base,V elbow,float press):shoulder(base),down(unit(elbow-base)),draw(press){
  outer=unit(-X+down*dot(X,down));rear=unit(cross(down,outer));
 }
 V on(float along,float angle,float lift=0)const{
  float r=.056f-.0043f*ss(.041f,.115f,along)-.016f*ss(.127f,.148f,along)-.006f*ss(.002f,-.029f,along);
  angle+=.071f*draw;
  return shoulder+down*along+(rear*cosf(angle)+outer*sinf(angle))*(r+lift);
 }
 V wrist()const{return on(-.003f-.003f*draw,-.132f,.035f);}
};
// Place his elbow on the circle cut by the two bone lengths. The wrist
// stays on her shoulder while the elbow settles with the weight of his arm.
static V fmReach(V S,V W,float upper,float lower,float height){
 V chord=W-S;float d=chord.len();
 V u=unit(chord),y=unit(Y-u*u.y),rear=unit(cross(u,y));
 float reach=.5f*(d+(sq(upper)-sq(lower))/d);
 V m=S+u*reach;
 float r=sqrtf(max(.00001f,sq(upper)-sq(reach)));
 float v=std::clamp((height-m.y)/(r*y.y),-.96f,.96f);
 return m+(y*v+rear*sqrtf(1-v*v))*r;
}
void fmWrap(const Kin&dad,const FamilyContact&c,float press){
 float weight=c.draw;
 // His shoulder turns with the yoke. She sits a little nearer the
 // camera, so his forearm can rest on the far sleeve without lifting
 // the elbow away from her. Keep the two lengths constant as they lean.
 V S=dad.at(-.132f,.487f,-.027f)+V{-.008f,.025f-.006f*weight,.041f};
 V W=c.wrist();
 V E=fmReach(S,W,.269f,.25f,mix(W.y,S.y,.549f+.009f*weight)+.0006f*press);
 V upper=unit(E-S),lower=unit(W-E),point=unit(upper-lower),fold=unit(cross(upper,lower));
 auto p=[&](float along,float theta,float h){return c.on(along+.006f,theta+.023f,h);};
 // One path right through the flexors, carpal arch and back of the hand.
 // Ease both bones through the elbow to let the triceps turn into the
 // olecranon without a ball at the joint.
 V a=E-upper*.079f,b=E+lower*.08f;
 auto elbow=[&](float u){V k=E+point*.021f;return mix(mix(a,k,u),mix(k,b,u),u);};
 V fan=unit(c.down*.746f-c.outer*.631f+c.rear*.217f);
 V heel=p(.014f,-.048f,.022f),mcp=p(.067f,.654f,.0134f);
 V bridge=mix(heel,W-lower*.042f,.456f);
 V align=mix(bridge,W,.364f);
 embrace={mix(S,E,.625f),elbow(.5f),mix(E,W,.467f),W,mcp};
 vector<Ring> path={
  {mix(S,E,.465f),.047f,.044f},{mix(S,E,.545f),.047f,.043f},
  {mix(S,E,.618f),.045f,.043f},{a,.043f,.041f},
  {elbow(.17f),.0394f,.0398f},{elbow(.34f),.037f,.0384f},
  {elbow(.5f),.0364f,.0373f},{elbow(.66f),.0376f,.0379f},
  {elbow(.84f),.0407f,.0392f},{b,.0421f,.04f},
  {mix(E,W,.445f),.0404f,.038f},{mix(E,W,.609f),.0357f,.0326f},
  {mix(E,W,.792f),.0291f,.0258f},{mix(W-lower*.039f,align,.59f),.0275f,.0233f},
  {align,.0271f,.0224f},{mix(align,heel,.846f),.0324f,.0197f},{p(.034f,.162f,.0179f),.0381f,.0184f},
  {p(.052f,.438f,.0142f),.0407f,.015f},{mcp,.0357f,.0127f}};
 Mat offered=skin;offered.id=79;
 fmSweep(path,offered,fold,.0031f,2.14f,46,5,false,false,fan,.64f);
 for(int j=0;j<4;j++){
  static constexpr float place[]={.043f,.058f,.073f,.087f};
  static constexpr float ends[]={.104f,.127f,.141f,.139f};
  static constexpr float curl[]={2.063f,1.913f,1.655f,1.233f};
  float h=place[j],z=ends[j],theta=.925f-.19f*j,k=curl[j]+.045f*weight-.117f;
  V root=p(h,theta,.0113f);
  V prox=p(mix(h,z,.432f),mix(theta,k,.47f),.0104f-.00041f*j);
  V distal=p(mix(h,z,.769f),mix(theta,k,.792f),.0082f);
  V tip=p(z,k,.0052f);
  g.ell(root,V{.0117f,.0104f,.0103f}*(1-.041f*j),skin,15);
  fmFinger(root,prox,distal,tip,fan,.0099f-.00052f*j);
 }
 g.ell(p(.016f,.255f,.0111f),{.0187f,.022f,.0167f},skin,16,c.down,c.outer,c.rear);
 fmFinger(p(.014f,.102f,.0144f),p(.009f,.386f,.009f),p(.012f,.755f,.0081f),
          p(.021f,1.203f,.0041f),c.down,.0118f);
 // The deltoid carries the sleeve from the yoke onto the upper arm.
 // Follow the actual bone, leaving ease along the underside of the cuff.
 V cap=dad.at(-.085f,.48f,-.011f);
 auto along=[&](float u){
  return mix(S,E,u)-Y*(.0062f*ss(.221f,.57f,u));
 };
 Mat cotton=mail;cotton.id=76;
 fmSweep({{dad.at(-.044f,.481f,.003f),.046f,.061f},
  {cap,.063f,.075f},{mix(cap,S,.54f),.073f,.081f},
  {S,.076f,.086f},{along(.103f),.077f,.081f},
  {along(.217f),.073f,.074f},{along(.349f),.067f,.066f},
  {along(.466f),.062f,.062f},{along(.546f),.058f,.059f},
  {along(.571f),.059f,.061f},{along(.589f),.058f,.06f},
  {along(.595f),.054f,.056f}},
  cotton,Y,.039f,2.27f,fmLoop,8,true);
}
// Her right hand finds his back below the shoulder blade. Fit the palm
// and the tips of the fingers to the back panel at this instant, including
// its changing curvature as he turns. All distances in metres.
void fmReturn(const Kin&girl,const Kin&dad,int first,int last,float t,float press){
 // Locate a height and a circumferential position in the woven panel.
 // This keeps the skin in contact even as the fingers pass the silhouette.
 auto surface=[&](float u,float y,float depth){
  for(int i=first;i<last;i++){
   const Tri&q=g.faces[i];if(q.m.id!=40)continue;
   float x=q.a.uv.x,h=q.a.p.y;
   if(u<min(x,min(q.b.uv.x,q.c.uv.x))||y<min(h,min(q.b.p.y,q.c.p.y))||
      u>max(x,max(q.b.uv.x,q.c.uv.x))||y>max(h,max(q.b.p.y,q.c.p.y)))continue;
   float du=q.b.uv.x-x,dv=q.c.uv.x-x,hu=q.b.p.y-h,hv=q.c.p.y-h;
   float det=du*hv-dv*hu;
   if(abs(det)<1.e-11f)continue;
   float f=((u-x)*hv-(y-h)*dv)/det,b=((y-h)*du-(u-x)*hu)/det;
   if(f<-.0001f||b<-.0001f||f+b>1.0001f)continue;
   V point=q.a.p*(1-f-b)+q.b.p*f+q.c.p*b;
   V normal=unit(q.a.n*(1-f-b)+q.b.n*f+q.c.n*b);
   return point+normal*depth;
  }
  return V{dad.root.x,y,dad.root.z-.11f-depth};
 };
 float gather=fmGather(sec);
 V S=girl.at(.154f,.493f,-.029f);
 float seam=.725f+.023f*gather;
 float y=.885f+.058f*gather+.238f*dad.breath-.00091f*dad.settle;
 float dy=.123f+.228f*gather;
 V hand=unit(X+Y*dy),up=unit(Y-X*dy);
 auto rest=[&](float v,float u,float depth){
  V p=hand*v+up*u;
  return surface(seam+p.x*(.938f+.077f*ss(.024f,.139f,p.x)),y+p.y,depth);
 };
 V W=rest(0,0,.017f);
 V E=joint(S,W,.217f,.193f,V{-.071f,-1,-.515f});
 V lower=unit(W-E);
 vector<Ring> palm={{W-lower*.01f,.019f,.0162f},{W,.0191f,.0157f},
    {rest(.015f,.001f,.014f),.0227f,.0144f},
    {rest(.031f,.0017f,.013f-.0008f*press),.0276f,.0133f},
    {rest(.047f,.001f,.0109f),.0283f,.0116f},
    {rest(.057f,.0005f,.009f),.0256f,.0096f},
    {rest(.063f,.0004f,.008f),.0229f,.0088f}};
 fmArm(S,E,W,true,1,gather,palm,up);
 // The thumb settles first. Her shortest two fingers follow a little
 // later and pull a loose wrinkle of his shirt towards her.
 float ease=ss(.741f,.865f,t);
 for(int j=0;j<4;j++){
  static constexpr float tips[]={.104f,.108f,.0994f,.085f};
  static constexpr float fan[]={.0021f,-.0009f,-.0019f,-.0052f};
  float curl=ss(.637f+.011f*j,.724f+.008f*j,t)-.216f*ease;
  float a=.0187f-.0122f*j,r=.0068f-.00021f*j;
  float h=.056f+(j==1?.003f:0),l=tips[j]-(.002f+.001f*j)*curl;
  float b=a*(1.02f-.127f*curl)+fan[j]-(.0021f+.00051f*j)*curl;
  V root=rest(h,a,.0092f),prox=rest(mix(h,l,.433f),mix(a,b,.372f),.0074f+(.0017f+.00068f*j)*curl);
  V distal=rest(mix(h,l,.771f),mix(a,b,.831f),.006f+.0013f*curl),tip=rest(l,b,.0045f);
  g.ell(root,V{.008f,.0073f,.0078f},skin,10);
  fmFinger(root,prox,distal,tip,up,r);
 }
 fmFinger(rest(.018f,.014f,.013f),rest(.029f,.026f,.011f),
          rest(.042f,.033f,.0087f),rest(.055f,.034f-.002f*press,.005f),hand,.0085f);
}
void family(float t){
 float begin=ss(.567f,.748f,t),reply=ss(.604f,.783f,t);
 float weight=ss(.62f,.789f,t)-.117f*ss(.827f,.929f,t);
 float release=ss(.804f,.936f,t),press=fmBell((t-.762f)/.067f);
 auto seatedPose=[&](bool little){
  float yaw=little?-.256f-.078f*begin:.338f+.138f*reply;
  float breath=.0031f*sinf(1.43f*sec+(little?.312f:1.824f))+.0008f*sinf(sec*2.489f);
  float lean=little?.091f+.105f*begin+.0026f*sinf(sec*1.94f)-.003f*release:
                    -.021f-.094f*reply+.0026f*sinf(sec*1.94f-.49f)+.002f*release;
  return Kin{little?V{.135f,.665f,1.f}:V{.509f,.663f,.998f},orient(X,yaw),orient(Z,yaw),
             little?.797f:1.f,lean,yaw,breath,weight,little};
 };
 Kin girl=seatedPose(true),dad=seatedPose(false);
 fmTorso(girl,weight);int panel=g.faces.size();
 fmTorso(dad,weight);int edge=g.faces.size();
 // The outside hand stays in her lap. Its elbow gives by a
 // few millimetres as the weight of his hand settles on her sleeve.
 V gS=girl.at(-.164f,.488f,-.008f)-Y*(.0041f*press);
 V gE=gS+unit(V{-.068f+.009f*weight,-.193f,.064f+.004f*weight})*.223f;
 V gW=gE+unit(V{.152f-.011f*weight,-.038f,.152f})*.193f;
 fmArm(gS,gE,gW,true,-1,weight);
 fmRest(gW,unit(X*.929f+Z*.368f),Y,.733f,-1);
 fmReturn(girl,dad,panel,edge,t,press);
 // His ribs turn towards her as she leans in. Bind the wrist to her
 // sleeve and let the upper arm follow the turn of his chest.
 FamilyContact clasp(gS,gE,weight);
 fmWrap(dad,clasp,press);
 // The far hand stays planted on the wall. The elbow rotates outward
 // a fraction as he leans in to meet her.
 V other=dad.at(.163f,.462f,-.012f);
 V heel{.77f,.685f,.95f};
 V crook=joint(other,heel,.28f,.25f,V{1,0,-.132f+.039f*weight});
 fmArm(other,crook,heel,false,1,weight);
 fmRest(heel,unit(X*.677f-Z*.731f),Y,1.f,1);
}

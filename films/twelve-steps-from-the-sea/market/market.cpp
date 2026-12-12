#include "weather.h"
struct World{
 Night s;vector<Plate> shadow;size_t nVerts,nFaces,nMat;
 void build(){
  s.produce();
  s.price(V(.181f,1.300f,.752f),.242f,.172f,.82f,-.097f);
  s.life();
  nVerts=s.v.size();nFaces=s.f.size();nMat=s.mats.size();
 }
 void motion(float t){
  s.v.resize(nVerts);s.f.resize(nFaces);s.mats.resize(nMat);s.lights.clear();shadow.clear();
  s.set(t);s.seller(t);s.woman(t);s.runoff(t);
  for(int i:{1,2,3}){
   V p=s.lights[i];
   int dim=i==3?656:1216;
   shadow.emplace_back(Lens(p,p-Y,dim,dim,dim*.321f,Z),true);
   shadow.back().paint<true>(s);
  }
 }
};
struct Shot{
 const World&w;const Night&s;float t;int W,H;Lens lens;Plate p;vector<V> im;float focal;vector<V> reflections;int rw,rh;
 Shot(const World&world,int width,int height,float time):w(world),s(world.s),t(time),W(width),H(height),lens(camera(width,height,time)),p(lens),im(W*H){
  p.paint(s);
  reflectStreet();
  V sign=.5f*(V(.18f,1.32f,.75f)+V(.232f,1.113f,.641f));
  focal=lerp(lens.cam(s.lights[1]).z,lens.cam(sign).z,ss(.19f,.598f,t));
  focal=lerp(focal,lens.cam(V(.184f,1.099f,.689f)).z,ss(.498f,.888f,t));
 }
 static Lens camera(int w,int h,float t){
  V eye(1.057f-.271f*sm(t)+.012f*sinf(TAU*t),1.361f-.078f*sm(t)+.0037f*sinf(20.5f*t),-1.636f+1.732f*t);
  float yaw=-.283f-.316f*sm(t),pitch=-.018f-.098f*sm(t);
  float lean=ss(.36f,.979f,t);
  V end(.431f+.0016f*sin(16.72f*t),1.216f+.0013f*cosf(21*t),.377f+.021f*(t-1));
  eye=lerp(eye,end,lean);
  V fw=unit(V(sinf(yaw),pitch,cosf(yaw)));
  V fruit(.188f,1.089f,.689f);
  fw=unit(lerp(fw,unit(fruit-eye),ss(.45f,.989f,t)));
  return Lens(eye,eye+fw,w,h,(.845f+.073f*ss(.4f,.94f,t))*w,Y,.006f*sinf(5*t-1));
 }
 void reflectStreet(){
  rw=W/3;rh=H/3;
  Lens mirror=lens;
  mirror.pos.y=-.07f-lens.pos.y;
  mirror.fw.y*=-1;mirror.rt.y*=-1;mirror.up.y*=-1;mirror.w=rw;mirror.h=rh;mirror.f=lens.f*rw/W;
  Plate map(mirror);
  map.paint(s,true);
  reflections.resize(rw*rh);
  for(int i=0;i<rw*rh;i++){
   V c(.049f,.094f,.137f);
   if(map.iz[i]>0){
    auto&m=s.mats[s.f[map.hit[i].tri].m];Kind k=m.kind;
    c=m.c*V(.094f,.141f,.169f);
    if(k==GLOW||k==BULB||k==PANE)c=m.c;
    if(k==DOME||k==LIP)c=V(.741f,.011f,.006f);
    if(k==UMBRELLA)c=m.c*V(.155f,.135f,.28f);
    if(k==STREET)c=V(.07f,.12f,.141f);
    if(k==RAINCOAT)c=V(.004f,.013f,.016f);
   }
   reflections[i]=c;
  }
 }
 float ambient(int x,int y,V n,V point,float z)const{
  static const float xx[]={.263f,-.239f,.051f,.276f,-.493f,.537f,-.181f,-.345f,.792f,-.82f,.361f,.325f};
  static const float yy[]={0,.223f,-.395f,.315f,-.097f,-.337f,.604f,-.644f,.277f,.271f,-.81f,.946f};
  float rad=min(98.f,lens.f*.082f/z),total=0;
  for(int k=0;k<12;k++){
   int u=x+int(xx[k]*rad),v=y+int(yy[k]*rad);
   if(u<0||u>=W||v<0||v>=H)continue;
   float j=p.iz[v*W+u];if(j<=0)continue;
   V d=lens.pos+lens.ray(u,v)/j-point;float d2=dot(d,d);
   if(d2<.0144f)total+=max(0.f,dot(n,d)/sqrtf(max(.0000001f,d2))-.085f)*(1-d2/.0144f);
  }
  return max(.13f,1-total*.274f);
 }
 V shade(int x,int y)const{
  int idx=y*W+x;
  float inv=p.iz[idx];
  if(inv==0)return V(.086f,.264f,.34f);
  auto &h=p.hit[idx];auto &tri=s.f[h.tri];auto &m=s.mats[tri.m];auto&a=s.v[tri.a];auto&b=s.v[tri.b];auto&c=s.v[tri.c];
  float z=1.f/inv,u=a.u+(b.u-a.u)*h.u+(c.u-a.u)*h.v,v=a.v+(b.v-a.v)*h.u+(c.v-a.v)*h.v;
  V ray=lens.ray(x,y),eye=-unit(ray),point=lens.pos+ray*z;
  V n=unit(a.n+(b.n-a.n)*h.u+(c.n-a.n)*h.v);
  if(dot(n,eye)<0)n=-n;
  Kind k=m.kind;
  V base=m.c,emit;V domeNormal=n;
  float seed=m.seed;
  float wet=.107f,gloss=.18f,ao=1;
  bool citrus=k==ORANGE||k==BERRY||k==PEAR||k==PRUNE;
  if(k==BULB){
   float bloom=ss(.03f,.83f,dot(n,eye)),soot=.88f+.12f*ss(.89f,.26f,n.y);
   return m.c*lerp(V(.278f,.213f,.13f),V(1.34f,1.23f,1.03f),bloom)*soot;
  }
  if(k==GLOW)return base;
  if(k==PANE)return base*(.74f+noise(point*4)*.36f);
  if(k==DOME||k==LIP){
   float rib=p4(.5f+.5f*cosf(u*TAU*32));
   // The lamp swings in the draught. Grime, stamped ribs and translucent
   // thinned patches remain in shade coordinates as the bulb swings with it.
   V local(cosf(u*TAU)*6.f+seed*31,sinf(u*TAU)*6.f,v*5);
   float stain=fb(local)+.243f*noise(local*8.9f);
   float soot=ss(.065f,.417f,fb(local*V(1.7f,1.7f,.47f))+.29f*stain);
   float rim=ss(.78f,1.f,v);
   float edge=ss(.0f,.071f,v)*ss(1.f,.78f,v);
   float light=.221f+.36f*ss(.02f,.33f,v)+.72f*ss(.29f,.95f,v);
   float grooves=p8(.5f+.5f*cosf(121.f*v))*.045f;
   if(k==DOME){
    float l=(light+(.35f*rib+grooves)*edge)*(.721f+.39f*stain)*(1.f-.46f*soot);
    V shell=lerp(V(.715f,.012f,.003f),V(1.01f,.041f,.004f),seed)*l;
    float burnt=ss(.24f,.46f,stain+.18f*soot)*(.56f+.44f*rim);
    shell*=1-.64f*burnt;
    if(n.y<0)shell+=lerp(V(2.64f,.798f,.142f),V(.335f,.046f,.009f),ss(.04f,1.f,v))*(1-.21f*rib-.18f*soot-.34f*burnt);
    emit=shell;
   }else{
    float chip=ss(.073f,.34f,stain+.38f*noise(local*4.1f));
    emit=V(.233f,.013f,.003f)*(.91f-.68f*chip)+V(.79f,.238f,.052f)*ss(-.46f,-.95f,n.y)*(.75f-.54f*soot);
    base=lerp(base,color(0x7e6b45),chip*.7f);
   }
   wet=.47f-.22f*soot;gloss=.52f;base*=.58f;
   n=unit(n+nvec(local*4.11f)*.035f);
  }else if(k==ORANGE||k==PEAR||k==BERRY||k==PRUNE){
   float size=lens.f/z;
   float macro=fb(point*51.f+V(seed*18));
   float medium=noise(point*246.f);
   V pores=nvec(point*708.f+V(seed));
   float dark=ss(-.195f,-.49f,pores.x);
   float micro=ss(295,1398,size);
   base*=1.f+.22f*macro+.094f*medium+micro*(.16f*pores.y-.33f*dark);
   // A stem end can stay green after the rest of the mandarin ripens.
   // Blush, dry rubs and individual lenticels break up the specular lobe.
   float stem=ss(.19f+.088f*macro,.018f,v);
   float dry=ss(.16f,.50f,macro+.44f*medium+.21f*(seed-.53f));
   float rub=ss(.235f,.406f,noise(point*V(91.f,148.f,104.f))+.47f*macro+.17f*medium);
   float scar=rub*ss(.24f,.79f,seed);
   if(k==ORANGE){
    base.y*=1+.62f*macro+.165f*medium;
    float moss=ss(.92f,.07f,seed)*ss(.24f+.12f*macro,.015f,v);
    base=lerp(base,color(0x879522),.78f*moss);
    base=lerp(base,color(0x894b12),scar*.73f);
   }else if(k==BERRY){
    float blush=ss(-.13f,.59f,noise(point*V(227,51,208))+.91f*macro+seed*.157f);
    base+=V(.18f,.045f,.004f)*blush;
    base=lerp(base,color(0xcf9944),.45f*stem);
    base=lerp(base,color(0x461d13),scar*.81f);
   }else if(k==PEAR){
    base=lerp(base,color(0xc1943e),cl(.69f*dry+.47f*stem));
    base=lerp(base,color(0x613817),.72f*scar);
   }
   if(k!=PRUNE){
    float fleck=ss(.354f,.481f,pores.z+.16f*medium)*micro;
    base=lerp(base,k==BERRY?color(0xedb778):color(0x783e17),fleck*(k==BERRY?.54f:.68f));
   }
   base*=1-.51f*ss(.093f,.021f,v);
   float fine=ss(1040.f,3480.f,size);
   if(k==ORANGE&&fine>.002f){
    Lenticel cell=oilglands(point*918.f);
    float pit=ss(.116f,.0005f,cell.d2),lip=ss(.074f,.018f,fabsf(cell.d2-.138f));
    float skin=1.f+fine*(-.154f*pit+.031f*lip+.067f*noise(point*2211.f));
    base*=skin;
    V tangent=cell.offset-n*dot(cell.offset,n);
    n=unit(n+tangent*((-.962f*pit+.133f*lip)*fine));
   }
   n=unit(n+(.052f+.052f*dry)*nvec(point*173.f)+pores*((.147f-.053f*fine)*micro));
   float skin=k==PEAR?.209f:k==ORANGE?.315f:k==BERRY?.361f:.19f;
   wet=skin*(.57f+.77f*seed)*(.98f-.38f*dry-.37f*scar);
   gloss=(k==BERRY?.94f:.73f)*(.74f+.41f*m.aux)*(1-.52f*scar);
  }else if(k==MATTE&&m.seed<.2f){
   float bounce=ss(-.87f,.37f,n.y)*(.68f+.32f*cl(-n.z));
   emit+=base*V(.108f,.071f,.045f)*bounce;
   wet=.059f;gloss=.073f;
  }else if(k==STEM){
   base*=.84f+.54f*noise(V(17*u,2*v,seed*22));
   wet=.071f;gloss=.08f;
  }else if(k==LEAF){
   float d=fabsf(v-.5f);
   float wave=10.6f*u-1.76f*d-.87f*d*d+.14f*seed+.031f*sinf(17.f*u);
   float vein=ss(.029f,.002f,d)+.52f*ss(.065f,.008f,fabsf(fr(wave)-.5f))*ss(.48f,.12f,d);
   float margin=ss(.438f,.503f,d)*ss(.046f,.34f,noise(point*376.f)+.27f);
   float patches=fb(point*V(67,174,118));
   base*=.83f+.32f*fb(175.f*point)+.18f*(v>.5f)+.23f*patches;
   base+=V(.094f,.116f,.013f)*vein+V(.11f,.094f,.019f)*margin;
   n=unit(n+.081f*nvec(point*167.f)+.036f*nvec(point*613.f));wet=.51f;gloss=.84f;
  }else if(k==DEW){
   // The rind is visible through the cap. Direct light is evaluated on
   // the substrate, while the sky and lamp reflect on the water surface.
   n=m.skin;wet=.04f;gloss=.12f;
  }else if(k==DROP){
   float rim=p4(1-cl(dot(n,eye)));
   base=V(.237f,.151f,.054f)+V(.27f,.356f,.36f)*rim;
   wet=1.8f;gloss=2.11f;emit+=V(.52f,.716f,.854f)*ss(.57f,.84f,n.y)+V(.862f,.534f,.238f)*ss(-.41f,-.93f,n.y);
  }else if(k==WOOD){
   float grain=fb(point*V(59,327,18))+noise(point*V(34,112,5));
   float dirt=fb(point*13.f);base*=max(.17f,.85f+.325f*grain+.49f*dirt);
   float edge=ss(.039f,.002f,min(min(u,1-u),min(v,1-v)));
   base*=.82f+.32f*edge;n=unit(n+nvec(point*183.f)*.066f);
   wet=.156f;gloss=.26f;
  }else if(k==STICKER){
   float edge=min(min(u,1-u),min(v,1-v)),ragged=fb(point*222.f);
   float ink=ss(.24f,.29f,v)*ss(.85f,.82f,v)*ss(.04f,.11f,u)*ss(.86f,.72f,u);
   float bars=ss(.43f,.62f,rhash(int(u*42.f),int(seed*294.f)));
   base*=max(.14f,.93f+.36f*ragged-.37f*ss(.16f,.02f,edge)-.67f*ink*bars);
   wet=.127f;gloss=.16f;
  }else if(k==METAL||k==PIPE||k==ENAMEL||k==FITTING){
   float spot=fb(point*58.f),rust=ss(.19f,.45f,spot);
   base=lerp(base,color(0x7b381f),rust*(k==METAL?.82f:.17f));
   base*=1+.37f*fb(point*14.f)+.12f*noise(point*384.f);
   n=unit(n+nvec(point*123.f)*(.05f+.13f*rust));wet=k==PIPE?.34f:.76f;gloss=k==PIPE?.34f:.86f;
  }else if(k==AWNING){
   float stripe=fr((point.z+point.x*.048f+noise(point*6.f)*.007f)*3.44f);
   base=stripe<.322f?color(0xa84236):stripe<.632f?color(0xc7b69a):color(0x254561);
   float fog=fb(point*19.f)+.25f*noise(point*328.f);
   base*=.83f+.49f*fog;
   if(m.aux>.5f&&(v>.933f||v<.058f))base*=.51f;
   emit=base*V(.056f,.091f,.114f);
   wet=.385f;gloss=.39f;
  }else if(k==BOARD||k==INK){
   float paper=fb(point*186.f),water=fb(point*37.f)+.37f*noise(point*230.f);
   float edge=min(min(u,1-u),min(v,1-v));
   if(k==BOARD){
    float wick=v-.884f-.044f*sinf(11.f*u)+.112f*water+.021f*paper;
    float tide=ss(-.014f,.003f,wick),line=ss(.024f,.003f,fabsf(wick));
    float edgeWet=ss(.047f+water*.045f,.0f,edge);
    float crease=fabsf(u+.084f*v-.526f);
    base*=.968f+.24f*paper+.19f*water-.26f*edgeWet;
    base*=1-.237f*tide-.161f*line-.144f*ss(.016f,.003f,crease);
    base+=V(.07f,.048f,.022f)*ss(.012f,.0f,fabsf(crease-.012f));
    base=lerp(base,color(0x7b431d),.34f*ss(.25f,.56f,water+.13f*paper));
   }else{
    float skip=ss(.31f,.49f,noise(point*V(931.f,671.f,812.f))+.22f*paper);
    base=base*(1+.6f*paper)+V(.079f,.046f,.021f)*skip;
   }
   wet=.058f+.21f*ss(.17f,.43f,water);gloss=.16f;
   n=unit(n+nvec(point*222.f)*.041f);
  }else if(k==BAG||k==CANVAS){
   float a=fb(point*V(109,9,93));base*=.76f+.47f*a;n=unit(n+nvec(point*V(54,8,67))*.29f);
   wet=.45f;gloss=.7f;
  }else if(k==WALL){
   base*=.76f+.55f*fb(point*4.f)+.27f*fb(point*59.f);wet=.053f;gloss=.07f;
  }else if(k==RAINCOAT){
   V weave(u*49.f,v*9.7f,seed*17.f);
   float patina=fb(weave),bead=ss(.26f,.49f,noise(weave*V(4,5,1))+.23f*patina);
   base*=.92f+.39f*patina-.18f*bead;n=unit(n+nvec(weave*2.1f)*.107f);
   wet=.157f+.26f*bead;gloss=.38f+.31f*bead;
   emit+=V(.013f,.042f,.042f)*(.119f+.53f*cl(n.y)+.59f*p4(1-cl(dot(eye,n))));
   emit+=V(.047f,.026f,.012f)*cl(-n.x)*ss(1.03f,1.39f,point.y)*(.58f+.46f*patina);
  }else if(k==SILVER){
   float streak=fb(V(u*135.f+v*4.1f,v*8.7f,seed*13.1f))+.219f*noise(V(u*217.f,v*12.2f,seed*23));
   base*=.81f+.58f*streak;
   float cut=ss(1.255f,1.501f,point.y),rim=p4(1-cl(dot(n,eye)));
   base*=.18f+.74f*cut;wet=.076f;gloss=.087f;
   emit+=base*V(.127f,.155f,.163f);
   emit+=V(.192f,.113f,.064f)*rim*(.27f+.73f*ss(.35f,-.74f,n.x));
  }else if(k==UMBRELLA){
   float edge=ss(.048f,.002f,min(u,1-u)),hem=ss(.968f,.995f,v);
   V weave(u*11.f+seed*31.f,v*9.f,seed*17.f);
   float soak=fb(weave*V(.73f,.52f,1.f)),faded=ss(.11f,.48f,soak);
   float seam=ss(.015f,.002f,fabsf(min(u,1-u)-.033f));
   float run=ss(.238f,.434f,noise(weave*V(3.5f,.74f,1.f))+.28f*soak);
   base*=(1-.21f*edge-.18f*hem-.12f*seam)*(.96f+.31f*soak-.21f*run);
   base=lerp(base,color(0xa55a3b),faded*.14f);
   n=unit(n+nvec(weave*4.f)*.043f);
   float facing=cl(dot(n,Y)),rim=p4(1-cl(dot(n,eye)));
   emit+=base*V(.421f,.169f,.102f)*(.16f+.84f*facing);
   emit+=V(.109f,.073f,.048f)*cl(-n.x)*(.17f+.64f*run+.29f*rim);
   emit+=V(.084f,.138f,.165f)*facing*(.014f+.31f*run+.47f*rim);
   wet=.172f+.23f*run;gloss=.41f+.33f*run;
  }else if(k==STREET){
   V fl=point*V(15.f,2.f,45.f);fl.y=t*.842f;
   float surface=fb(fl),pool=fb(point*V(2.73f,5,2.41f));
   V normal=nvec(fl*V(.91f,.25f,.6f));
   float rough=ss(-.32f,.62f,pool);
   float uvx=cl((x+.5f)/W+.022f*normal.x),uvy=cl((y+.5f)/H+(.079f+.104f*rough)*surface);
   V city=reflections.empty()?V(.014f,.037f,.048f):reflections[min(rh-1,int(uvy*rh))*rw+min(rw-1,int(uvx*rw))];
   float sparkle=.52f+.74f*ss(.18f,.51f,surface);
   return city*(sparkle*(.29f+.61f*(1-rough)))+V(.013f,.048f,.071f)*(.129f+.614f*rough+.24f*surface);
  }
  if(z<4.35f)ao=ambient(x,y,n,point,z);
  float nv=cl(dot(n,eye)),grazing=p4(1-nv);
  V reflect=n*(2*nv)-eye;
  float outside=ss(-.89f,.38f,point.x);
  float raised=cl(.46f+.53f*n.y+.21f*n.x),skyFacing=cl(.39f+.53f*n.x+.21f*n.y-.19f*n.z);
  V light=(V(.013f,.021f,.021f)+V(.038f,.111f,.163f)*(raised*outside)+V(.044f,.143f,.209f)*(skyFacing*outside))*ao;
  V spec;
  float skySpec=(.009f+.42f*p4(cl(reflect.x*.86f+reflect.y*.29f+reflect.z*.29f)))*ss(-.27f,.43f,reflect.y);
  spec+=V(.38f,.706f,.92f)*skySpec*(.47f+2.36f*grazing)*wet*ao*outside;
  float line=ss(.051f,.004f,fabsf(reflect.y-.49f))*ss(-.18f,-.74f,reflect.x);
  if(citrus)line*=.08f;
  if(k==UMBRELLA||k==SILVER||k==RAINCOAT)line*=.13f;
  spec+=V(.27f,.47f,.419f)*line*wet*ao;
  // The broad scuffed windows facing the fruit counter become broken cool highlights.
  if(citrus||k==LEAF||k==DROP||k==ENAMEL){
   // Reflect actual positions on the opposite wall. The old latitude line
   // cut through every piece of fruit at the same angle, wet or dry.
   float distance=(3.02f-point.x)/max(.24f,reflect.x);
   float window=reflect.z*distance+point.z,level=point.y+distance*reflect.y;
   int bay=int(floorf(window/1.23f));
   float gate=ss(.28f,.81f,reflect.x)*ss(-1.02f,.26f,window)*ss(9.f,6.f,window);
   float span=ss(.56f,.28f,fabsf(fr(window/1.23f)-.5f));
   float box=ss(.48f,.09f,fabsf(level-1.77f-.52f*rhash(bay,7)));
   float pane=span*box*(.12f+.81f*p4(rhash(bay,89)))+.044f;
   spec+=V(.178f,.385f,.521f)*pane*gate*(.53f+1.4f*grazing)*wet*ao;
  }
  if(point.x<-.194f&&z<6){
   float spill=ss(-.168f,-1.22f,point.x)*(.32f+.68f*ss(-.68f,.77f,sinf(3.74f*point.z)));
   light+=V(.116f,.196f,.19f)*(spill*(.17f+.83f*raised))*ao;
  }
  int nearLamp=max(0,min(8,(int)roundf((point.z-.46f)/1.445f)+1));
  for(int j=nearLamp-1;j<=nearLamp+1;j++){
   if(j<0||j>=9)continue;
   V to=s.lights[j]-point;float d2=dot(to,to);if(d2>6.3f)continue;
   float d=sqrtf(d2);V L=to/max(.001f,d);float nl=dot(n,L),diff=cl((nl+.13f)*.886f);
   if(k==LEAF)diff+=.43f*cl(-nl);if(diff<.0001f)continue;
   float cone=.016f+.984f*ss(.09f,.78f,L.y);
   if(k==DOME||k==LIP)cone*=.024f;
   float vis=1;
   if(j>=1&&j<=3&&L.y>.32f&&k!=DOME&&k!=LIP&&k!=FITTING)
    vis=.062f+.938f*w.shadow[j-1].visible(point,.0029f+.0035f*(1-cl(nl)),74.f);
   float flux=.31f*cone*vis/(d2+.048f);
   flux*=.23f+.77f*ss(-1.03f,-.11f,point.x);
   V power=lerp(V(1.107f,.557f,.248f),V(1.057f,.666f,.367f),rhash(j,937))*flux;
   light+=power*diff*(.48f+.52f*ao);
   V half=unit(L+eye);float nh=cl(dot(half,n));
   float soft=p64(nh),hot=p256(nh);
   spec+=power*(wet*(soft*.11f+hot*(.31f+gloss*.44f)+p4(hot)*(.43f+gloss*2.22f)))*min(1.f,ao+.28f);
   if(citrus)light+=V(.018f,.004f,.001f)*(.09f+raised)*ao/(d2+.12f);
  }
  if((citrus||k==LEAF||k==DEW||k==DROP||k==STEM)&&t>.6f){
   // A warm shaft through the striped tarpaulin crosses only the front of the pile.
   float memory=ss(.654f,.946f,t);
   V center(.181f,1.102f,.683f);
   V a=point-center,source=unit(V(.66f,.547f,-.322f));
   V normal=unit(cross(V(.073f,-.022f,.008f),source));
   float across=dot(a,normal)+.037f*(1-memory);
   float stripe=ss(.043f,.018f,fabsf(across))*(1-ss(.036f,.122f,length(a)));
   float flux=memory*stripe*(1+.18f*noise(V(point.x*33.f,point.y*23.f,point.z*23.f)));
   V sun=V(1.09f,.711f,.295f)*flux;
   float incidence=cl(dot(n,source));
   light+=sun*(.148f+.94f*incidence)*(.27f+.73f*ao);
   float shape=cl(dot(n,unit(source+eye)));
   spec+=sun*wet*(.094f*p16(shape)+.58f*p64(shape)+3.38f*p256(shape));
   if(k==DEW)emit+=sun*(.03f+.07f*incidence);
  }
  float haze=1-expf(-.043f*max(.0f,z-1.32f));
  V out=base*light+spec+emit;
  if(k==DEW){
   V D=domeNormal;
   float cosE=cl(dot(D,eye)),rim=ss(.34f,.018f,cosE);
   V R=D*(2*cosE)-eye;
   float cap=ss(.21f,.88f,v);
   V bulbDir=unit(s.lights[1]-point);
   V upper=unit(bulbDir-n*dot(n,bulbDir));
   float profile=dot(D,upper);
   float rebound=ss(-.19f,-.782f,profile)*ss(.98f,.76f,v);
   float shadowArc=ss(.12f,.69f,profile)*ss(.14f,.88f,v);
   float sparkle=cl(dot(D,unit(bulbDir+eye)));
   float specular=.36f*p64(sparkle)+2.76f*p256(sparkle);
   float sky=ss(.28f,.69f,R.x+.17f*R.y)*ss(-.17f,.31f,R.y);
   out*=.77f+.21f*(1-cap)-.48f*rim-.31f*shadowArc;
   out+=base*(.14f+.72f*rebound)*(V(.16f)+light*.92f);
   out+=V(.391f,.649f,.793f)*(sky*(.118f+.386f*rim));
   out+=V(.263f,.471f,.593f)*(.051f+.104f*rim)*ss(.33f,.78f,R.y);
   out+=V(1.f,.81f,.64f)*specular;
   out+=V(.339f,.151f,.017f)*rebound;
  }
  return lerp(out,V(.031f,.092f,.105f),haze);
 }
 void shutter(int frames){
  if(frames<18)return;
  // A short exposure from the moving camera. Reproject every surface position
  // into the second lens to integrate its own apparent speed across the gate.
  float extent=.149f/float(frames-1);
  Lens end=camera(W,H,t+extent);
  vector<V> copy=im;
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){
    int i=y*W+x;
    V a=lens.pos+lens.ray(x,y)/max(.028f,p.iz[i]);
    V v=end.project(end.cam(a));
    float vx=v.x-x,vy=v.y-y;
    float distance=sqrtf(vx*vx+vy*vy);
    if(distance<.5f)continue;
    float clamp=min(1.f,W*.0039f/distance);
    vx*=clamp;vy*=clamp;
    int n=distance<1.4f?1:distance<3.2f?2:4;
    V c=copy[i];float total=1.f;
    for(int j=-n;j<=n;j++)if(j!=0){
      float frac=j/(n+.32f);
      float xx=max(0.f,min(W-1.01f,x+vx*frac)),yy=max(0.f,min(H-1.01f,y+vy*frac));
      int id=int(xx)+W*int(yy);float u=fr(xx),v=fr(yy);
      float w=(1-.21f*frac*frac);
      c+=lerp(lerp(copy[id],copy[id+1],u),lerp(copy[id+W],copy[id+W+1],u),v)*w;
      total+=w;
    }
    im[i]=c/total;
  }
 }
 void weather();
 void mist();
 void lensblur();
 void bloom();
 void run(int outW,int outH,int frames){
  for(int y=0;y<H;y++)for(int x=0;x<W;x++)im[y*W+x]=shade(x,y);
  mist();lensblur();shutter(frames);weather();bloom();
  vector<unsigned char>rgb(outW*outH*3);
  auto tonemap=[](float a){
    float z=max(0.f,a*.926f);
    float y=z*(1.998f*z+.098f)/(z*(1.95f*z+.976f)+.176f);
    return (unsigned char)min(255.f,255.f*sqrtf(y+.00125f));
  };
  // Box integration of the supersampled camera negative. Exact footprint
  // weights keep a one-pixel stem, awning thread or raindrop from blinking.
  float hx=float(W)/outW,hy=float(H)/outH;
  for(int y=0;y<outH;y++)for(int x=0;x<outW;x++){
   int i=y*outW+x;V c;
   float x0=x*hx,x1=(x+1)*hx,y0=y*hy,y1=(y+1)*hy;
   for(int j=int(y0);j<H&&j<y1;j++)for(int k=int(x0);k<W&&k<x1;k++){
    float area=(min(x1,k+1.f)-max(x0,float(k)))*(min(y1,j+1.f)-max(y0,float(j)));
    c+=im[j*W+k]*area;
   }
   c*=1.f/(hx*hy);
   rgb[3*i]=tonemap(c.x);rgb[3*i+1]=tonemap(c.y);rgb[3*i+2]=tonemap(c.z);
  }
  if(fwrite(rgb.data(),1,rgb.size(),stdout)!=rgb.size())exit(1);
 }
};
#include "rain.h"
struct A4{
 float x,y,z,w;
 A4&operator+=(A4 q){x+=q.x;y+=q.y;z+=q.z;w+=q.w;return *this;}
 A4&operator-=(A4 q){x-=q.x;y-=q.y;z-=q.z;w-=q.w;return *this;}
};
void Shot::lensblur(){
 int maxR=max(3,int(.0164f*W));
 vector<A4> buf((W+1)*H);
 vector<vector<int>> radii(maxR+1);
 for(int k=0;k<=maxR;k++)for(int y=-k;y<=k;y++)radii[k].push_back(int(.82f*sqrtf(sq(k+.35f)-sq(y))+.23f));
 float focusInv=1.f/focal;
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   int i=x+W*y;
   float coc=W*(.0168f-.0094f*ss(.68f,.976f,t))*(p.iz[i]-focusInv);
   int a=min(maxR,int(fabsf(coc)+.22f));
   V c=im[i];float wt=1.f/(1.f+2.59f*a*(a+.76f));
   if(coc>1)wt*=1.12f;else if(coc<-1)wt*=.685f;
   A4 q={c.x*wt,c.y*wt,c.z*wt,wt};
   int start=max(-y,-a),end=min(H-y-1,a);
   for(int j=start;j<=end;j++){
    int w=radii[a][a+j];int index=(y+j)*(W+1);
    buf[index+max(0,x-w)]+=q;buf[index+min(W,x+w+1)]-=q;
   }
 }
 for(int y=0;y<H;y++){
  A4 q={0,0,0,0};
  for(int x=0;x<W;x++){
   q+=buf[(W+1)*y+x];im[y*W+x]=V(q.x,q.y,q.z)/max(.00001f,q.w);
  }
 }
}
void Shot::bloom(){
 constexpr int mul=4;int nx=(W+mul-1)/mul,ny=(H+mul-1)/mul;
 vector<V> a(nx*ny),b(nx*ny);
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){V q=im[y*W+x];a[(y/mul)*nx+x/mul]+=q*(ss(.48f,1.61f,q.peak())*(1.f/(mul*mul)));}
 for(int pass=0;pass<3;pass++){
  float sigma=.00183f*W*(1<<pass*2)/mul;
  for(int i=0;i<3;i++){
   int r=max(1,int(sigma+.5f));float norm=1.f/(2*r+1);
   for(int y=0;y<ny;y++){
    V sum;for(int j=-r;j<=r;j++)sum+=a[y*nx+max(0,j)];
    for(int x=0;x<nx;x++){b[y*nx+x]=sum*norm;sum+=a[y*nx+min(nx-1,x+r+1)]-a[y*nx+max(0,x-r)];}
   }
   for(int x=0;x<nx;x++){
    V sum;for(int j=-r;j<=r;j++)sum+=b[max(0,j)*nx+x];
    for(int y=0;y<ny;y++){a[y*nx+x]=sum*norm;sum+=b[min(ny-1,y+r+1)*nx+x]-b[max(0,y-r)*nx+x];}
   }
  }
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   float xx=(x+.5f)/mul-.5f,yy=(y+.5f)/mul-.5f;
   int i=max(0,min(nx-2,(int)xx)),j=max(0,min(ny-2,(int)yy));float u=cl(xx-i),v=cl(yy-j);int q=i+j*nx;
   V c=lerp(lerp(a[q],a[q+1],u),lerp(a[q+nx],a[q+nx+1],u),v);
   im[y*W+x]+=c*(pass==0?.039f:pass==1?.052f:.062f);
  }
 }
}
int main(int argc,char**argv){
 if(argc!=7||string(argv[1])!="market")return 2;
 int width=atoi(argv[2]),height=atoi(argv[3]),total=atoi(argv[4]),first=atoi(argv[5]),count=atoi(argv[6]);
 if(width<32||height<16||total<1||first<0||first+count>total||count<0)return 2;
 initnoise();
 World world;world.build();
 if(getenv("MARKET_INFO"))fprintf(stderr,"%zu vertices %zu triangles, %zu materials\n",world.s.v.size(),world.s.f.size(),world.s.mats.size());
 for(int i=first;i<first+count;i++){float t=i/float(max(1,total-1));world.motion(t);int aaW=width+width/4,aaH=height+height/4;Shot fr(world,aaW,aaH,t);fr.run(width,height,total);}
 return 0;
}

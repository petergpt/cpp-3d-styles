#pragma once
#include "harbour.hx"
enum View {FIND,OLD,MEM,HOLLOW};
struct Light {
 View which;
 bool past,wide,macro;
 const Shadows&sh;const Camera&cam;float sec;
 V key;
 const Shadows* personal=nullptr;
 const Shadows* grip=nullptr;
 const Held* held=nullptr;
 const array<V,5>* embrace=nullptr;
 #include "skin.hx"
 Light(View shot,const Shadows&s,const Camera&c,float time):which(shot),past(shot==MEM),wide(shot==FIND),macro(shot==HOLLOW),sh(s),cam(c),sec(time),key(s.key){}
 V fog(V col,float z,float x,float y)const{
  if(macro)return col;
  if(past){
   float humid=1-expf(-max(0.f,z-8)*.0082f);V h={.89f,.73f,.49f};return mix(col,h,humid*.85f);
  }
  float humid=1-expf(-max(0.f,z-(wide?10.5f:3.9f))*.0222f);
  return mix(col,mix(rgb(0x31535b),rgb(0x66858a),ss(.015f,.47f,y)),humid);
 }
 V tower(V p,V n,V tint,float seed)const{
  float a=abs(n.z)>.5f?p.x:p.z;
  float u=a/2.967f+seed*.121f,v=p.y/2.77f;
  int i=floorf(u),j=floorf(v);float x=frac(u),y=frac(v);
  U h=hash2(i+int(seed*171),j);float r=h1(h),l=h1(h+18),k=h1(h+1705);
  float light=h1(h+377);V col=tint*(.39f+.121f*N(u*1.3f,v*.25f)+.069f*N(u*6,v*3));
  col*=n.z<-.5f?V{.671f,.781f,.817f}:V{.441f,.48f,.523f};
  if(y<.12f)col*=.71f;
  if(y>.16f&&y<.856f&&x>.038f&&x<.963f){
   col=mix(rgb(0x132629),rgb(0x3e5356),r*.67f+.112f*N(x*2,y*4));
   if(light<.263f){
    V lcol=k<.23f?V{.59f,.786f,.743f}:k<.81f?V{.92f,.613f,.319f}:V{.85f,.765f,.56f};
    col=lcol*(.54f+.79f*l);
    if(r<.38f)col*=.54f+.19f*sinf(x*34.f+seed);
    if(y<.394f+.164f*N(x*5,seed))col*=.44f;
    if(x>.643f+.22f*k)col*=.386f+.139f*N(x*34,seed);
    if(y>.713f&&y<.749f&&x>.23f&&x<.7f)col*=1.8f;
   }
   if(frac(x*(k>.64f?4:3))<.079f||abs(y-.676f)<.023f||abs(y-.24f)<.021f)col*=.173f;
   if(r<.21f&&y<.38f&&frac(x*10)<.186f)col*=.21f;
  }
  return col;
 }
 V shade(const Tri&t,V p,V n,P uv,V ray,float dep)const{
  V vd=unit(-ray);float iv=abs(dot(n,vd));if(dot(n,vd)<0)n=-n;
  Mat m=t.m;Kind kind=m.k;float offset=m.id;
  if(kind==GLOW)return fog(m.a*1.193f,dep,ray.x,ray.y);
  if(kind==SEAM)return fog(signs.read(int(m.id),uv),dep,ray.x,ray.y);
  if(kind==HOUSE)return fog(tower(p,n,m.a,m.id),dep,ray.x,ray.y);
  if(kind==CHAISE){
   V r=reflect(-vd,n);
   float strip=ss(.019f,.001f,abs(n.y-.131f))+.33f*pulse((n.y-.707f)*17);
   float ribbon=pulse((r.y-.437f)*4.67f)*(.517f+.46f*N(p.x*.8f,414.36f));
   float l=sat(.617f*N(p.x*1.3f+r.x*.814f,p.y*3.34f)+.5f);
   V light=mix(V{.231f,.611f,.652f},V{1.11f,.617f,.196f},l);
   V col=m.a*(.49f+.36f*ss(-.61f,.67f,n.y)+.081f*N(p*3));
   if(m.id==1)col+=V{.073f,.199f,.231f}*ss(.124f,.71f,n.y);
   col+=light*((.531f*strip+.362f*ribbon)*(.392f+.61f*l));
   col+=V{.521f,.532f,.491f}*sq(ss(.73f,.11f,iv))*.198f;
   return fog(col,dep,ray.x,ray.y);
  }
  if(kind==STORE){
   float sh=m.id==53?.72f:1;
   float x=frac(p.x*1.86f),y=frac(p.y*1.34f);
   float illum=(x<.069f||y<.094f)?.41f:.8f;
   if(m.id==53)illum=.5f+.22f*sinf(p.y*99);
   return fog(m.a*illum*sh*.652f,dep,ray.x,ray.y);
  }
  if(kind==BOAT||kind==SAIL){
   V col=m.a*(.482f+.129f*sine(p.y*35.f));
   if(kind==SAIL){
    float weft=N(uv.x*27,uv.y*91),panel=frac(uv.y*8);
    float seam=ss(.19f,.008f,min(panel,1-panel));
    float lamp=ss(.56f,.98f,abs(dot(n,key)));
    float weather=fb(uv.x*5,uv.y*7.73f+.41f*offset,3);
    col=m.a*(.883f+.148f*weft+.206f*weather-.13f*seam);
    col+=V{.35f,.161f,.057f}*(lamp*(.77f+.23f*weft)*(.82f+.28f*weather));
   }
   return fog(col,dep,ray.x,ray.y);
  }
  V base=m.a;
  float spec=0,rough=.4f,dither=0,moss=0,receiver=1;
  bool nearby=macro||dep<(wide?19.f:13.f);
  float burn=ss(.73f,.11f,iv);
  float occDistance=macro?.033f:.468f;
  float ao=nearby?sh.ao(p,n,occDistance):1.f;
  float direct=nearby?sh.light(p,n):.77f;
  float nearShadow=1;
  if(macro&&personal){
   ao*=.21f+.79f*personal->ao(p,n,.035f);
   nearShadow=.14f+.86f*personal->light(p,n);
   direct*=nearShadow;
  }
  if(!macro&&personal&&kind!=HAIR&&p.x>-.66f&&p.x<1.83f&&p.y>.37f&&p.y<1.86f&&p.z>-.46f&&p.z<1.68f){
   float shade=personal->ao(p,n,past?.163f:.139f);
   ao*=past?.272f+.728f*shade:.47f+.53f*shade;
   direct*=.19f+.81f*personal->light(p,n);
  }
  if(embrace&&(m.id==39||m.id==78||m.id==40||kind==SHIRT)){
   // The overcast fill comes from the open harbour. Integrate the angle
   // covered by the arm and the palm at each point on her sleeve.
   const auto&path=*embrace;
   const float section[]={.05f,.041f,.041f,.024f,.022f};
   float shade=0;
   for(int j=1;j<5;j++){
    V v=path[j]-path[j-1];float u=sat(dot(p-path[j-1],v)/max(v.len2(),.00001f));
    V toward=path[j-1]+v*u-p;float r=mix(section[j-1],section[j],u);
    float d=max(.001f,toward.len()),angle=sat(dot(n,toward)/d+.21f);
    float occlusion=angle*(.67f*bell(max(0.f,d-r)/(.823f*r))+.33f*sat(1.4f*r/d));
    shade=max(occlusion,shade);
   }
   if(m.id==76||m.id==77)shade=0;
   ao*=1-.56f*shade;
   direct*=1-.37f*shade;
  }
  if(which==OLD&&kind==SKIN&&offset>=500)return fingers(m,uv,p,n,vd,ao,direct);
  if(which==OLD&&grip&&(kind==COAT||kind==CLOTH)&&p.y>.746f&&p.y<1.12f){
   float read=ss(.221f,.151f,(held->origin-p).len())*ss(3.92f,2.92f,sec);
   ao*=1-.76f*read*(1-grip->ao(p,n,.129f));
   direct*=1-.85f*read*(1-grip->light(p,n));
  }
#ifdef HOLLOW_SURFACE
  if(macro){V hc;if(hollowSurface(m,uv,p,n,vd,key,ao,direct,hc))return hc;}
#endif
  if(nearby&&!macro&&(kind==WOOD||kind==ROOT||kind==GRANITE)){
   // Broad moving penumbras over the bark and stone. The crisp leaf
   // silhouettes and the warmer, scattered part of the light share a wind.
   V q=p-key*dot(p,key);
   float sieve=N(q.x*4.14f+q.z*2.51f+sin(sec*1.19f)*.119f,q.y*5.21f+q.z*1.19f);
   float leaf=N(q.x*16.f+q.z*4.89f+.351f*sin(sec*1.37f),q.y*13.1f+.13f*cos(sec*1.52f));
   float mask=ss(-.51f,.54f,sieve+.39f*leaf);
   ao*=.93f+.075f*mask;
   direct*=.676f+.322f*mask;
  }
  if(kind==LID||kind==BRASS||kind==ENAMEL){
   static Lacquer::Paint art=Lacquer::litart();
   float x=uv.x,y=uv.y;
   float d=-Lacquer::sdrect(x,y,74.5f,46.04f,10.5f);
   float rad=sqrtf(sq(x/29.8f)+sq(y/21.6f));
   Lacquer::Finish enamel=kind==LID
     ?Lacquer::enamel(x+91,y,sat(1.11f*ss(12,.1f,d)+.24f*Lacquer::band(.96f,1.12f,.04f,rad)),art.get(x,y),.18f+.15f*ss(.71f,1.07f,rad),.7f)
     :kind==BRASS?Lacquer::enamel(x,y,1,Lacquer::hex(0xcab995),.81f,.68f)
     :Lacquer::enamel(x,y,.13f+.56f*ss(6,.1f,y),Lacquer::hex((abs(y-7)<.4f||abs(y-10)<.29f||abs(y-34.1f)<.417f)?0xc3954c:0x3d7462),.36f,.67f);
   base=powV({enamel.col.x,enamel.col.y,enamel.col.z},.5f);
   float rust=enamel.rust;
   // Express all marks in the same physical coordinate system, across
   // the rolled edge, lacquer and brass. One millimetre is one unit.
   static const TinFrame local;
   V delta=(p-local.o)*1000;
   float sx=dot(delta,local.x),sy=-dot(delta,local.z),height=dot(delta,local.y);
   float X=sx+.042f*sy,Y=kind==LID?sy:height;
   float crust=fb(X*.27f+14.7f,Y*.36f-15.4f,4);
   float fleck=N(X*2.71f,Y*2.54f),salt=N(X*8.1f,Y*6.7f);
   float stains=fb(X*.074f,Y*.071f,4);
   float swell=ss(.11f,.61f,crust+.33f*fleck+.34f*stains);
   float streak=abs(sx-48.04f-.043f*(height-36)-.29f*N(height*.243f,5.57f));
   float track=(pulse(streak/(1.38f+1.13f*ss(19,35,height)))+
                .52f*pulse((streak-2.34f)/.51f))*ss(5.f,22.f,height)*ss(40,44,sy);
   float berm=ss(5.4f,-.24f,height+.68f*crust+1.96f*stains-.029f*abs(sx));
   float joint=pulse((height-31.31f)/.752f);
   float flake,soil,chalk;
   if(kind==LID){
    float broken=abs(sqrtf(sq((sx-48.f)/10.61f)+sq((sy-41.79f)/4.64f))-1.022f);
    float crescent=ss(.531f,.059f,broken+.099f*fleck)*ss(45.7f,41.0f,sy);
    float edge=ss(12.1f,1.27f,d-.76f*crust);
    flake=ss(.41f,.61f,.74f*crescent+.279f*edge+.43f*crust+.214f*fleck+.18f*stains);
    float leaves=pulse((sx+49)/24.f)*pulse((sy+27)/16.6f);
    float tide=pulse((sy+30+3.18f*stains+.76f*crust)/2.01f)*ss(13,-16,sx);
    soil=sat(.69f*leaves+.29f*tide+.251f*edge+.18f*ss(-17,-42,sy)
            +.47f*ss(-.61f,.34f,stains)*edge+.26f*crust+.113f*fleck);
    soil*=.25f+.75f*ss(.91f,1.57f,rad);
    chalk=ss(.274f,.67f,stains+.54f*crust+.224f*salt)*(.612f-.354f*ss(1.24f,.91f,rad));
   }else{
    float score=fb(X*.51f,height*.097f,3);
    float runs=ss(.173f,.67f,score+.18f*fleck+.35f*stains)*ss(1.f,24,height);
    flake=ss(.452f,.614f,.324f*joint+.369f*berm+.31f*track+.29f*runs
               +.41f*crust+.211f*fleck+.146f*stains);
    soil=sat(.718f*berm+.532f*joint+.427f*track+.328f*runs+.168f*crust+.108f*fleck);
    chalk=ss(.223f,.71f,score+.247f*salt+.29f*crust)*.48f;
   }
   float pit=sat(max(flake,rust*.87f)+.076f*swell);
   V oxide=mix(rgb(0x41231a),rgb(0xa04a20),sat(.419f+.39f*crust+.27f*fleck+.25f*salt));
   base=mix(base,oxide,flake*.97f);
   base=mix(base,rgb(0xaca17e),chalk*(1-pit)*.55f);
   V soilHue=mix(rgb(0x272519),rgb(0x52452b),sat(.54f+.36f*crust+.27f*salt));
   base=mix(base,soilHue,soil*.893f);
   base*=1-.114f*soil-.077f*chalk+.038f*salt;
   rust=pit;n=unit(n+V{N(p*1243),N(p*873),N(p*2275)}*(.018f+.211f*rust+.084f*soil));
   rough=.147f;spec=enamel.spec*.676f*(1-.92f*soil)*(1-.57f*chalk);
   // The key arrives through a gap in the canopy. Sample a small angular
   // extent from the shadow plate, giving the near twigs a soft penumbra.
   auto &sun=sh.all[0];float broad=0;
   for(int j=0;j<8;j++){
    float a=j*2.39996f,r=(j+.4f)*.000327f;
    V r0=sun.x*(r*cosf(a))+sun.y*(r*sinf(a));
    r0+=key*(-dot(n,r0)/max(.33f,dot(n,key)));
    broad+=sun.shadow(p+n*.00021f+r0,1.16f,1);
   }
   direct=.167f*direct+.104125f*broad*nearShadow;
   float canopy=fb(.033f*sx+.017f*sy+sec*.028f,.042f*sy-.019f*height+sec*.031f,3);
   direct*=.73f+.269f*ss(-.51f,.21f,canopy);
   float rise=ss(.52f,1,n.y);
   float shell=ss(39.f,74.f,abs(sx))*.23f+.195f*ss(-4.f,-44.f,sy);
   float aoeta=(.569f+.431f*ao)*(1-.81f*shell)*(1-.61f*berm-.35f*joint);
   V fillcol=V{.317f,.459f,.521f}*aoeta;
   float glint=sq(ss(.92f,.983f,dot(unit(V{.23f,.63f,-.523f}+vd),n)));
   V glow=V{.674f,.758f,.744f}*(.091f*rise+spec*(.184f+.42f*glint));
   float spot=bell((p.x-.018f)/.063f)*bell(p.z/.081f);
   V col=base*(fillcol+V{.623f,.62f,.547f}*((.241f+.759f*direct)*sat(.12f+dot(n,key))*spot+rise*.029f));
   col+=glow*aoeta*(.124f+.877f*direct)*(.714f+.286f*spot)*(1-.83f*rust)*(1-.85f*soil);
   col*=1-.31f*berm-.245f*joint;
   return col;
  }else if(kind==DROP){
   float spec1=p8(sat(dot(n,unit(vd+V{.38f,.74f,-.36f}))));
   float spec2=p8(sat(dot(n,unit(vd+V{-.39f,.11f,.8f}))));
   V c=m.a*V{.796f,.881f,.921f}*(.26f+.34f*ao);
   c+=V{.184f,.224f,.217f}*ss(.51f,.03f,iv);
   c+=V{.834f,.954f,1.023f}*(1.19f*sq(sq(spec1))+.436f*spec2)*(.47f+.53f*direct);
   return c;
  }else if(kind==WOOD||kind==ROOT){
   float u=uv.x*TAU,v=uv.y;
   float weft=uv.x*51.f+offset+1.176f*N(uv.x*12+offset,v*2.82f)+N(p*4.31f);
   float fx=fb(weft*1.31f,v*3.471f,5);
   float grain=N(weft*2.83f,v*15.31f);
   float folds=ss(.16f,.67f,-fx);
   float marks=fb(p*(macro?175:38),4);
   float ridges=fb(p*(macro?33:6),4);
   float lint=N(p*(macro?886:284));
   float fibre=N(weft*.87f+marks*1.42f,v*(macro?144.f:13.7f)+2.17f*fx);
   float scale=macro?223.f:61.f;
   float chip=fb(p*scale,3);
   float fissure=ss(.32f,.74f,-.43f*fx-.48f*fibre-.54f*marks+.124f*lint);
   float tear=ss(.32f,.63f,chip+.3f*fibre+.17f*lint);
   float hue=.954f+.213f*fx+.293f*marks+.231f*ridges+.077f*grain+.122f*lint
             -.31f*folds+.147f*fibre-.32f*fissure+.09f*chip;
   base*=hue;
   moss=ss(.031f,.49f,ridges+.4f*marks+.14f*lint+.091f*n.y-.084f);
   base=mix(base,mix(rgb(0x2c3923),rgb(0x687142),sat(.59f+.31f*marks))*hue,moss*.539f);
   float lichen=ss(.46f,.63f,marks*.77f+N(p*(macro?535.f:19.f))*.361f+grain*.081f-.04f);
   base=mix(base,rgb(0xb6ae86),lichen*.43f);
   base=mix(base,rgb(0x8f6948)*(.73f+.24f*lint),tear*(.23f+.42f*fissure));
   n=unit(n+X*(.107f*fx+.179f*marks+.07f*grain+.136f*fibre)+
              Y*(.139f*lint+.146f*ridges+.121f*chip)+Z*(.14f*marks-.18f*fissure));
   spec=(past?.019f:.093f)*(.62f+marks*.43f)*(1-.73f*fissure);rough=.32f;
   if(!macro&&kind==ROOT){
    // Long fibres pull round the flare of the roots. Short, broken
    // ridges catch the overcast sky along the edges of the bark plates.
    float foot=ss(.18f,.013f,p.y);
    float joint=ss(.132f,.012f,abs(p.z+.049f))*ss(.073f,.008f,abs(p.y-.36f));
    float u=uv.x*203.7f+offset+1.921f*N(uv.x*17.32f,v*2.6f)
           +.73f*N(uv.x*47.31f,v*6.59f)+.471f*marks+.123f*lint;
    float channel=N(u,10.1f*v+fibre);
    float flute=N(u*2.311f+.41f*channel,v*13.46f+offset);
    float split=ss(.363f,.683f,channel-.371f*flute+.176f*chip);
    float edge=ss(.187f,.492f,-flute)*ss(.21f,.59f,channel)*(1-split);
    float chalk=ss(.49f,.66f,marks+.393f*grain+.311f*lint+.137f*fibre);
    float variance=.943f+.125f*flute+.069f*lint-.306f*split+.235f*edge;
    base*=variance*(1-.317f*foot-.273f*joint);
    base=mix(base,rgb(0x867864)*(.87f+.16f*lint+.16f*flute),chalk*.27f);
    V tangent=unit(cross(n,Y+Z*.036f));
    n=unit(n+tangent*(.232f*flute-.117f*channel+.094f*lint)+Y*(.073f*grain));
    spec*=.69f+.233f*flute+.739f*edge+.197f*foot;
   }
  }else if(kind==GRANITE||kind==CEMENT||kind==MORTAR){
   float scale=kind==CEMENT?1:4;
   float broad=fb(p*scale*1.5f,5),mid=fb(p*scale*12.61f,4),fine=N(p*(macro?1644:411)),finer=N(p*(macro?541:117));
   float striation=fb((p.x+.681f*p.z)*17.53f+offset,p.y*2.174f,4);
   float pits=ss(.42f,.67f,fine+.42f*finer-.374f*mid);
   float salt=ss(.41f,.829f,finer+fine*.271f);
   base*=(1+.217f*broad+.209f*mid+.15f*fine+.168f*finer-.33f*pits+.13f*salt+.168f*striation);
   moss=ss(.28f,.682f,broad+.435f*mid+.197f*fine+.24f*striation-.14f*n.y);
   if(kind==GRANITE)base=mix(base,rgb(0x394026)*(.861f+.19f*fine),moss*.87f);
   if(kind==CEMENT){
    float sag=ss(.24f,.57f,striation+mid*.11f+broad*.431f);
    base*=1-.26f*sag;
    if(frac(p.y*.837f)<.009f||frac(p.x*.328f)<.003f)base*=.79f;
   }
   n=unit(n+V{.091f*mid+.139f*finer,.177f*fine,.113f*broad+.052f*fine});
   spec=past?.027f:.209f*(.86f+.42f*broad);rough=.416f;
  }else if(kind==LEAF||kind==FERN||kind==GRASS){
   float vein=ss(.048f,.006f,abs(uv.y-.5f));float x=uv.x;
   float speck=N(uv.x*31.1f+offset,uv.y*14.2f-offset);
   float edge=ss(.373f,.52f,abs(uv.y-.5f)+.081f*speck);
   float age=N(uv.x*3.47f+offset,uv.y*4.17f+.17f*offset);
   float lesions=ss(.41f,.84f,.541f*speck+.431f*age+.17f*edge);
   float sidevein=ss(.124f,.031f,abs(frac(uv.x*8.52f-abs(uv.y-.5f)*3.31f+.072f*age)-.51f));
   base=mix(base,rgb(0x856134)*(.89f+.16f*speck),sat(.771f*lesions+.36f*edge*ss(-.3f,.66f,age)));
   float f=dot(n,key);
   float lit=past?(.51f+.49f*direct):(.351f+.65f*direct);
   float subsurf=(.39f+.61f*sat(abs(f)))*lit;
   V sss=past?V{1.33f,.956f,.296f}:V{.64f,.91f,.49f};
   V col=base*(past?V{.312f,.381f,.317f}:V{.34f,.552f,.571f})*(.21f+.79f*ao)+
        base*sss*(past?1.f:.483f)*subsurf*(.43f+.57f*ao);
   col*=.882f+.184f*x+.17f*vein+.075f*sidevein+.079f*speck+.13f*age;
   if(past){
    float transmit=ss(.46f,.95f,abs(f))*(.5f+.5f*direct)*(.61f+.39f*ao);
    col+=V{.19f,.143f,.027f}*(transmit*(1-.65f*vein-.42f*lesions));
   }
   float gloss=dot(n,unit(key+vd));col+=(past?V{.741f,.65f,.357f}:V{.487f,.67f,.654f})*(p8(gloss)*.383f*direct*ao);
   if(kind==GRASS)col*=.83f;
   return fog(col,dep,ray.x,ray.y);
  }else if(kind==HAIR){
   float strand=sin(uv.x*74+uv.y*5.2f+N(uv*21.5f)*2);
   if(m.id==10){
    float h=uv.x*.1531f+.026f*sinf(6*uv.y+1.319f*cosf(uv.x));
    float ridge=.51f*N(h*167,uv.y*3)+.34f*N(h*267,uv.y*4.41f)+.26f*N(h*733,uv.y*6.81f);
    base*=.76f+.17f*ridge+.081f*sinf(uv.x*5+uv.y*9.7f)+.29f*ss(.95f,.16f,uv.y);
   }else if(m.id==11){
    base*=.799f;
    if(!wide){
     float centre=.071f+.021f*ss(.39f,5.9f,sec);
     V scalp=unit((p-V{centre,1.344f,1.109f})*V{1.19f,1.f,1.083f});
     n=unit(n*.24f+scalp*.76f);
     iv=abs(dot(n,vd));burn=ss(.73f,.11f,iv);
    }
   }
   else base*=.75f+.109f*strand+.131f*N(uv.x*104,uv.y*3);
   spec=past?.018f:.027f;rough=.263f;
  }else if(kind==SHIRT||kind==COAT||kind==CLOTH){
   float grain=N(uv.x*347,uv.y*193),crumple=fb(uv.x*27,uv.y*11,3);
   float tension=sin(uv.x*33.6f+uv.y*24.1f+crumple*1.51f);
   float slub=.53f*N(uv.x*104,uv.y*16)+.47f*N(uv.x*19,uv.y*61);
   base*=.979f+.101f*crumple+.048f*grain+.043f*slub;
   if(m.id==76){
    float fold=uv.y-.58f-.13f*cosf(TAU*uv.x)+.011f*crumple;
    float foldShadow=.193f*pulse((fold+.046f)/.033f)-.107f*pulse(fold/.044f);
    float selvedge=pulse((uv.y-.858f+.005f*crumple)/.022f);
    float t=TAU*uv.x;
    float cut=uv.y-.222f+.068f*cosf(t)-.031f*sinf(t)+.003f*slub;
    float line=pulse(cut/.009f)-.52f*pulse((cut-.023f)/.014f);
    float hem=pulse((uv.y-.813f+.007f*slub)/.012f);
    float thread=.77f+.23f*cosf(uv.x*281.8f);
    base*=1.f+ss(0,.25f,uv.y)*(-.016f-.085f*selvedge-.5f*foldShadow+.017f*slub+.018f*crumple)
          -.116f*thread*line-.169f*hem*thread;
    n=unit(n+X*(.081f*selvedge+.039f*crumple)+Y*(foldShadow*.37f));
   }
   if(m.id==77||m.id==78){
    float loop=cosf(TAU*uv.x);
    float diagonal=uv.y-.519f+.096f*loop+.02f*crumple;
    float stripe=pulse((diagonal-.048f)/.047f)-pulse(diagonal/.031f);
    float run=ss(.067f,.407f,uv.y)*ss(.751f,.436f,uv.y);
    float thread=pulse((uv.y-.838f-.008f*slub)/.007f);
    base*=.97f+.157f*stripe*run-.114f*thread+.053f*slub;
   }
   if(m.id==44&&kind==COAT){
    float facing=ss(.693f,.819f,uv.y);
    float seam=pulse((uv.y-.197f+.0047f*slub)/.017f);
    float edge=pulse((uv.y-.151f+.004f*grain)/.013f);
    base*=.924f-.549f*facing-.158f*seam+.132f*edge;
    ao*=1-.53f*facing;
   }
   if(m.id==63){
    base*=.89f+.149f*crumple+.074f*grain;
    base+=V{.175f,.038f,.022f}*(sq(1-iv)*ao);
   }
   if(kind==COAT&&!macro){
    float w=uv.x,h=uv.y;
    float diagonal=sin(2.8f*crumple+w*71.f+h*21.21f);
    float wet=ss(.31f,.663f,crumple+.41f*slub);
    float run=N(w*136.f,h*9.14f);
    float fleck=N(w*351.f+h*31.f,h*307.f-w*31.1f);
    float stitch=pulse((h-.873f-.013f*crumple)/.0087f);
    float raised=ss(.763f,.983f,fleck+.26f*run);
    base*=1-.118f*wet+.086f*diagonal+.053f*run+.071f*fleck-.078f*stitch;
    base+=V{.049f,.075f,.071f}*(raised*(.28f+.72f*wet));
    n=unit(n+Y*(.084f*diagonal+.08f*run)+X*(.05f*grain));
   }
   if(m.id>=38&&m.id<=40){
    float u=uv.x-.75f,v=uv.y,back=ss(.29f,.148f,abs(u));
    float seamY=m.id==40?.573f:.624f;
    float seam=(v-seamY-.75f*sq(u)-.005f*crumple);
    float gathering=ss(.47f,.19f,v);
    float hem=pulse((v-.119f+.021f*crumple)/.012f);
    float stitch=pulse(seam/.0051f)*(.72f+.28f*cosf(uv.x*432));
    base*=1-back*stitch*.155f-.119f*hem+.087f*gathering*tension;
    base*=1-.29f*pulse((v-.035f)/.123f)-(m.id==40?.084f:.174f)*back*ss(.693f,.896f,v);
    base*=1-.174f*ss(.143f,.027f,abs(uv.x-.509f))*ss(.243f,.531f,v);
    n=unit(n+Y*(back*ss(.038f,.007f,abs(seam))*.132f+gathering*tension*.201f));
   }
   n=unit(n+X*(.142f*crumple+.047f*slub)+Z*(.043f*grain));
   spec=kind==COAT?.035f:.018f;
  }else if(kind==UMBRA){
   float seam=sq(sq(bell(min(frac(uv.x),1-frac(uv.x))*28.f)));
   float cloth=fb(uv.x*7.2f,uv.y*2.1f,4),weave=N(uv.x*162,uv.y*144);
   float rib=sin(uv.x*22+1.21f*uv.y+cloth*1.36f);
   float crease=sin(uv.x*41-uv.y*3.61f+cloth*.43f);
   V source=unit(V{-.318f,.884f,-.268f});
   float bright=sat(dot(n,source)),back=sat(dot(n,unit(V{.932f,.216f,.294f})));
   float streak=dot(n,unit(source+vd));
   float run=fb(p.x*34+p.z*18,p.y*5.2f,3);
   float dry=ss(.18f,.61f,cloth+.26f*run);
   float wet=ss(.24f,-.49f,run+.41f*cloth)+.19f*ss(.89f,.706f,p.y);
   float shade=.492f+.41f*bright+.156f*back+.025f*rib+.015f*crease+.173f*cloth;
   shade-=.143f*seam+.19f*ss(.23f,.003f,uv.y)+.124f*ss(.846f,1,uv.y);
   shade*=1-.149f*wet+.068f*dry;
   V fabric=base*shade+V{.066f,.026f,.014f}*(.461f+bright);
   fabric+=V{.62f,.714f,.742f}*p8(sat(streak))*(.083f+.019f*crease+.067f*cloth+.061f*wet);
   fabric+=V{.381f,.177f,.107f}*(seam*.184f+sq(burn)*.18f);
   float hem=ss(.977f,.986f,uv.y)*ss(.999f,.991f,uv.y);
   float stitches=ss(.42f,.62f,sinf(uv.x*394))*hem;
   fabric+=V{.146f,.063f,.022f}*stitches;
   fabric*=.38f+.62f*ss(.651f,.729f,p.y);
   // Dew beads on the ribbed cloth, traces down the fall line
   P flat{uv.x*max(.04f,uv.y)*49.2f,uv.y*69.52f};
   for(int i=0;i<2;i++){
    P a=flat*(i?1.433f:1);U id=hash2(floorf(a.x),floorf(a.y)+23*i);
    float dx=frac(a.x)-.13f-.74f*h1(id+2),dy=frac(a.y)-.17f-.66f*h1(id+17);
    float sz=(i==0?.147f:.181f)*(.27f+.83f*h1(id));
    float q=(dx*dx+dy*dy*.711f)/sq(sz);
    if(q<1.42f){
     float coat=ss(1.29f,.583f,q);
     fabric*=1-.318f*coat;
     float f=pulse((dy/sz+.411f)*4.4f)*pulse((dx/sz-.142f)*3.31f);
     float rim=ss(.641f,.983f,q)*ss(.77f,.17f,dy/sz);
     fabric+=V{.719f,.806f,.781f}*((f+.35f*rim)*coat);
    }
   }
   return fog(fabric*((.979f+.069f*weave)*(.789f+.211f*ao)),dep,ray.x,ray.y);
  }else if(kind==ROAD){
   float x=p.x,y=p.z;
   float a=fb(p.xz()*.771f,4),b=N(p.xz()*33),c=N(p.xz()*159);
   V asphalt=base*(.43f+.152f*a+.105f*b+.062f*c);
   if(y<1.07f){
    float u=frac(x*.91f+floorf(y*1.391f)*.5f),v=frac(y*1.391f);
    asphalt*=.958f+.083f*N(floorf(x*.91f),floorf(y*1.391f));
    if(u<.013f||v<.014f)asphalt*=.48f;
    if((u>.988f||v>.978f)&&a>-.623f)asphalt*=1.54f;
   }
   return fog(asphalt*V{.717f,.959f,1.07f}*(.28f+ao*.72f),dep,ray.x,ray.y);
  }else if(kind==METAL){spec=.39f;rough=.227f;}
  else if(kind==SKIN){
   base*=.984f+.046f*N(p*188);
   spec=.031f;
   if(past){
    float u=uv.x,v=uv.y;
    float grain=N(u*118.1f,v*231.3f);
    float freckle=N(u*41.9f,v*62.1f);
    float tint=fb(u*13.3f,v*16.1f,3);
    float crease=ss(.57f,.89f,-grain+.21f*freckle);
    base*=.989f+.041f*tint+.034f*grain+.036f*freckle-.048f*crease;
    if(m.id==79){
     float bone=pulse((v-.343f)/.062f),wrist=pulse((v-.772f)/.037f);
     float extensor=sin(u*TAU*4.f+v*5.6f+tint*.35f)*pulse((v-.624f)/.19f);
     float tendon=.043f*extensor+.027f*tint;
     base+=V{.067f,-.023f,-.018f}*(bone+.454f*wrist);
     base*=1+tendon-.057f*bone-.033f*wrist;
     n=unit(n+V{.88f,.31f,-.29f}*(.042f*grain+.039f*tint+1.27f*tendon));
    }
   }
  }
  if(kind==GRANITE&&p.y>.617f&&p.y<.686f&&!wide&&!macro){
   float shade=bell((p.x-(past?.364f:.131f))/(past?.437f:.219f))*pulse((p.z-1.012f)/.342f);
   if(!past)shade+=.77f*pulse((p.x-.896f)/.376f)*bell((p.z-.476f)/.312f);
   base*=1-.537f*sat(shade);direct*=1-.64f*sat(shade);
  }
  float wrap=ss(-.351f,1,dot(n,key)),hemi=(n.y*.5f+.5f);
  V ambient=past?mix(V{.253f,.211f,.201f},V{.511f,.541f,.556f},hemi):mix(V{.148f,.213f,.237f},V{.437f,.611f,.637f},hemi);
  V src=past?V{1.01f,.749f,.402f}:V{.321f,.414f,.423f};
  if(macro){
    ambient=mix(V{.074f,.119f,.124f},V{.342f,.434f,.428f},hemi);
    src={.543f,.573f,.495f};
    float side=ss(.055f,.139f,abs(p.x));
    ambient*=1-.24f*side;
    src*=.74f+.26f*ss(.165f,.021f,abs(p.x));
   }
  V col=base*ambient*(.252f+.748f*ao)+base*src*(direct*wrap*(.417f+.582f*ao));
  if(!macro&&(kind==ROOT||kind==WOOD)){
   // Raking skylight grazes the turning planes of the buttress while
   // retaining the rock-dark crevices and damp channels between them.
   V open=unit(V{.84f,.21f,-.35f});
   float lift=ss(-.18f,.94f,dot(n,open))*ss(2.98f,.67f,p.y);
   float valley=.165f+.835f*ao;
   float dew=p8(sat(dot(n,unit(open+vd))));
   if(past)col+=base*V{.414f,.276f,.129f}*(lift*valley);
   else col+=(base*V{.37f,.465f,.45f}*lift+V{.021f,.026f,.023f}*dew)*valley;
  }
  V half=unit(vd+key);
  float gd=sat(dot(n,half));float glow=p8(gd);float glint=sq(sq(glow));
  V specular=src*spec*(glow*.548f+glint*(1.72f+rough));
  col+=specular*(.18f+.82f*direct);
  specular=src*(spec*.36f*sq(sat(reflect(-vd,n).y))*.81f*ao);
  col+=specular*(.319f+.681f*burn);
  if(past){
   col+=V{1,.655f,.226f}*(direct*burn*burn*((kind==HAIR?.026f:.063f)+spec*.32f)*ao);
   if(kind==SHIRT||kind==CLOTH||kind==SKIN||kind==HAIR){
    float rim=ss(.611f,.028f,iv);
    V port=unit(V{-.816f,.381f,-.49f});
    float gaze=sat(.549f*dot(port,n)+.425f);
    float bounce=sat(.56f*dot(n,V{.49f,-.731f,-.353f})+.356f);
    // The harbour fills the shadow side of the forearm. A deeper occlusion
    // immediately under the cuff separates it from the child's sleeve.
    if(kind==HAIR){
     float fibre=N(uv.x*56.83f+uv.y*3.7f,uv.y*4.89f);
     float crown=ss(.175f,.89f,n.y+.084f*fibre);
     float anisotropy=pulse((n.y-.59f+.071f*fibre)/.29f);
     col+=V{.062f,.049f,.043f}*((.757f+.24f*fibre)*(.492f*crown+.351f*anisotropy));
     col+=V{.061f,.041f,.021f}*(sq(rim)*sat(n.x+.57f*n.y)*(.746f+.29f*fibre));
    }
    if(kind==SKIN){
     col+=V{.128f,.078f,.042f}*(gaze*(.15f+.85f*ao));
     col+=V{.112f,.061f,.041f}*(bounce*ao);
     col+=V{.083f,.055f,.029f}*(rim*ao);
     float round=ss(-.381f,1,dot(n,unit(V{-.62f,.822f,-.431f})));
     col+=V{.061f,.041f,.027f}*(round*ao);
     col*=.821f+.179f*ao;
     col+=V{.131f,.052f,.021f}*(rim*rim*ss(-.16f,.88f,n.y)*ao);
    }
    if(kind==SHIRT||kind==CLOTH){
     col+=base*V{.092f,.078f,.051f}*(gaze*ao);
     col*=.755f+.249f*ao;
    }
    col+=V{1,.68f,.313f}*((kind==HAIR?.037f:.164f)*sq(rim)*max(.17f,sat(n.x+.42f*n.y)));
   }
  }else{
   float b=bell((p.x+2.93f)*.21f)*bell((p.y-1.72f)*.352f)*bell((p.z-2.12f)*.215f);
   V lamp=unit(V{4.37f,4.83f,6.03f}-p);
   col+=base*V{.351f,.159f,.052f}*(sq(sat(dot(n,lamp)))*b*ao);
   col+=V{.371f,.159f,.043f}*(b*burn*.056f);
   if(!macro){
    float sideKey=ss(-.33f,.93f,dot(n,unit(V{.93f,.593f,.179f})));
    float nearGlow=bell((p.x+1.63f)/3.62f)*bell((p.y-2.92f)/3.61f)*bell((p.z-.336f)/3.87f);
    col+=V{.521f,.228f,.047f}*base*(nearGlow*sideKey*ao);
    float wetBark=p8(sat(dot(n,unit(vd+V{.26f,.714f,.675f}))));
    col+=V{.376f,.396f,.337f}*(nearGlow*wetBark*ao*spec*2.33f);
    float bleed=bell((p.x-.311f)/.757f)*bell((p.y-1.874f)/.969f)*bell(p.z/1.03f);
    col+=V{.071f,.146f,.173f}*(bleed*ss(-.71f,.187f,n.y)*ao);
    if(kind==HAIR)col+=V{.113f,.118f,.116f}*(ss(-.193f,.991f,n.y));
   }
  }
  if(macro){
   float rim=ss(.07f,.017f,p.z)*ss(.17f,.035f,abs(p.x));
   V glare=unit(V{-.71f,.76f,.46f});
   float damp=dot(n,unit(glare+vd));
   col+=V{.445f,.255f,.129f}*(rim*(.169f*sq(sat(dot(n,glare)))+.57f*p8(sq(sat(damp))))*ao);
   col*=.773f+.337f*bell((p.x+.018f)/.054f);
  }
  return fog(col,dep,ray.x,ray.y);
 }
};

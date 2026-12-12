#pragma once
#include "harbour.hx"
enum View {FIND,OLD,MEM,HOLLOW};
struct Light {
 View which;
 bool past,wide,macro;
 const Shadows&sh;const Camera&cam;float sec;
 V key;const Shadows*self=nullptr;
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
 V shade(const Tri&t,V p,V n,P uv,V ray,float dep,bool person=false)const{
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
   V col=m.a*(kind==SAIL?.78f+.145f*N(p*2.1f):.488f+.13f*sine(p.y*35.f));
   return fog(col,dep,ray.x,ray.y);
  }
  V base=m.a;
  float spec=0,rough=.4f,dither=0,moss=0,receiver=1;
  bool nearby=macro||dep<(wide?19.f:13.f);
  float burn=ss(.73f,.11f,iv);
  float occDistance=macro?.033f:.468f;
  float ao=nearby?sh.ao(p,n,occDistance):1.f;
  float direct=nearby?sh.light(p,n):.77f;
  if(person&&self){
   // The moving collar, free arm and canopy cast into the character pass.
   float nearAO=self->ao(p,n,.103f);
   ao*=.50f+.50f*nearAO;
   direct*=.205f+.795f*self->light(p,n);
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
   n=unit(n+V{N(p*1243),N(p*873),N(p*2275)}*(.018f+.176f*rust));
   rough=.147f;spec=enamel.spec*.754f;
   float rise=ss(.52f,1,n.y);
   float aoeta=.73f+.26f*ao;
   V fillcol=V{.321f,.412f,.442f}*aoeta;
   float glint=sq(ss(.92f,.983f,dot(unit(V{.23f,.63f,-.523f}+vd),n)));
   V glow=V{.674f,.758f,.744f}*(.132f*rise+spec*(.194f+.44f*glint));
   float spot=bell((p.x-.018f)/.063f)*bell(p.z/.081f);
   V col=base*(fillcol+V{.761f,.649f,.458f}*((.22f+.78f*direct)*sat(.12f+dot(n,key))*spot+rise*.038f));
   col+=glow*aoeta*(.124f+.877f*direct)*(.714f+.286f*spot)*(1-.83f*rust);
   return col;
  }else if(kind==DROP){
   if(person&&m.id==91)return V{.534f,.642f,.67f}*(.911f+.31f*burn);
   float spec1=p8(sat(dot(n,unit(vd+V{.38f,.74f,-.36f}))));
   float spec2=p8(sat(dot(n,unit(vd+V{-.39f,.11f,.8f}))));
   V c=m.a*V{.796f,.881f,.921f}*(.26f+.34f*ao);
   c+=V{.184f,.224f,.217f}*ss(.51f,.03f,iv);
   c+=V{.748f,.878f,.897f}*(.681f*sq(sq(spec1))+.279f*spec2)*(.16f+.84f*direct);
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
   float f=dot(n,key);
   float lit=past?(.51f+.49f*direct):(.351f+.65f*direct);
   float subsurf=(.39f+.61f*sat(abs(f)))*lit;
   V sss=past?V{1.33f,.956f,.296f}:V{.64f,.91f,.49f};
   V col=base*(past?V{.312f,.381f,.317f}:V{.34f,.552f,.571f})*(.21f+.79f*ao)+
        base*sss*(past?1.f:.483f)*subsurf*(.43f+.57f*ao);
   col*=.87f+.22f*x+.108f*vein+.099f*N(uv.x*27,uv.y*13+offset);
   float gloss=dot(n,unit(key+vd));col+=(past?V{.741f,.65f,.357f}:V{.487f,.67f,.654f})*(p8(gloss)*.383f*direct*ao);
   if(kind==GRASS)col*=.83f;
   return fog(col,dep,ray.x,ray.y);
  }else if(kind==HAIR){
   float strand=sin(uv.x*74+uv.y*5.2f+N(uv*21.5f)*2);
   if(m.id==10){
    float h=uv.x*.1531f+.026f*sinf(6*uv.y+1.319f*cosf(uv.x));
    float ridge=.51f*N(h*167,uv.y*3)+.34f*N(h*267,uv.y*4.41f)+.26f*N(h*733,uv.y*6.81f);
    float nape=ss(.64f,.997f,uv.y)*ss(.58f,-.5f,sinf(uv.x));
    base=mix(base,rgb(0x564f48),.67f*nape);
    base*=.76f+.17f*ridge+.052f*sinf(uv.x*5+uv.y*9.7f)+.22f*ss(.95f,.16f,uv.y);
   }else if(m.id==11)base*=.73f;
   else if(m.id==12)base*=.79f+.081f*strand;
   else base*=.75f+.109f*strand+.131f*N(uv.x*104,uv.y*3);
   spec=past?.018f:.042f;rough=.263f;
  }else if(kind==SHIRT||kind==COAT||kind==CLOTH){
   // All cloth detail is attached to the sewn panels, including streaks
   // running down the grain and dark, rain-soaked cuff and hem edges.
   float grain=N(uv.x*191.f+offset,uv.y*336.f);
   float crumple=fb(uv.x*21.f+offset,uv.y*9.1f,3);
   float crease=N(uv.x*64.81f+uv.y*3.462f,uv.y*12.27f+offset);
   float wet=ss(-.43f,.597f,.48f*crease+.65f*crumple+N(uv.x*8.1f,uv.y*3.1f));
   if(kind==COAT)wet=sat(wet*.69f+.251f*ss(1.067f,1.304f,p.y)+.4f*ss(.626f,.393f,p.y));
   if(m.id==23)grain+=.87f*sine(uv.x*TAU*36);
   base*=(1.055f+.121f*crumple+.046f*grain+.066f*crease)*(1-.12f*wet);
   n=unit(n+X*(.11f*crumple)+Z*(.041f*grain)+Y*(.039f*crease));
   spec=kind==COAT?.032f+.083f*wet:.024f+.025f*wet;
   rough=.34f-.15f*wet;
  }else if(kind==UMBRA){
   float t=uv.x,r=uv.y,dist=min(frac(t),1-frac(t));
   float seam=pulse(dist*35),pull=pulse((dist-.04f)*29);
   float radial=fb(t*13.3f+r*.51f,r*2.37f,4),dye=fb(t*3.8f,r*3.82f,3);
   float grain=N(t*227.f,r*249.1f);
   float wrinkles=.63f*N(t*48+r*2.34f,r*5.6f)+.37f*N(t*72.13f-r,r*2.71f);
   float runoff=ss(.29f,.75f,N(t*63.17f+.213f*N(t*5.4f,r*9),r*3.1f)+.329f*radial);
   float damp=sat(.36f+.41f*radial+.22f*dye+.53f*runoff+.28f*seam+.31f*ss(.71f,1,r));
   float rim=ss(.964f,.995f,r),bind=ss(.011f,.0021f,abs(.982f-r));
   bool thread=offset==26;
   n=unit(n+V{.057f*wrinkles,.041f*radial,.031f*grain});
   V sky=unit(V{-.379f,.844f,-.319f}),shop=unit(V{.74f,.23f,.65f});
   float broad=sat(dot(n,sky)),back=sat(dot(n,shop));
   float satRed=.512f+.391f*broad+.153f*back+.13f*radial+.069f*dye+.042f*wrinkles;
   satRed*=1-.149f*damp-.116f*seam+.068f*pull-.097f*rim-.128f*bind;
   satRed*=.873f+.127f*ao;
   V fabric=base*satRed;
   // A late sun behind the shop lights the back of the thin cloth. The
   // darker, doubled selvedge and keeper admit almost none of this light.
   float trans=(thread?.08f:1.f)*(.135f+.195f*broad+.174f*back)*(1-.38f*damp)*(1-.56f*seam);
   fabric+=V{.261f,.041f,.016f}*trans;
   float coatSpec=p8(sat(dot(n,unit(sky+vd))));
   float lampSpec=p8(sat(dot(n,unit(shop+vd))));
   V glint=V{.40f,.551f,.583f}*(.058f*coatSpec+.109f*fourth(coatSpec))+
           V{.789f,.428f,.213f}*(.053f*lampSpec+.176f*sq(lampSpec));
   fabric+=glint*((.31f+.931f*damp)*(.911f+.35f*wrinkles))*(thread?.27f:1.f);
   if(!thread){
    // A few larger beads, stationary in material coordinates. A glancing
    // line of skylight on a bead is broken up by its lower, dark meniscus.
    P a{t*31.4f,r*43.6f};U id=hash2(floorf(a.x),floorf(a.y));
    if(h1(id+721)<.31f+.32f*damp){
     float dx=frac(a.x)-.16f-.68f*h1(id+7),dy=frac(a.y)-.15f-.69f*h1(id+55);
     float sz=.052f+.123f*h1(id+711);
     float q=(dx*dx+dy*dy*.694f)/sq(sz);
     if(q<1.52f){
      float coverage=ss(1.52f,.39f,q);
      fabric*=1-.217f*coverage;
      float bead=pulse((dy/sz+.32f)*2.4f)*pulse((dx/sz-.19f)*2.56f);
      fabric+=V{.464f,.576f,.597f}*((bead+.06f*rim)*coverage*(.57f+.36f*broad));
     }
    }
   }
   return fog(fabric*(.994f+.047f*grain),dep,ray.x,ray.y);
  }else if(kind==RUBBER&&person){
   float scuff=fb(uv.x*65,uv.y*14.f,3);
   float wet=ss(.67f,-.22f,N(uv.x*81.f,uv.y*37.f));
   base*=1+.198f*scuff;
   spec=offset==31?.145f+.081f*wet:offset==32?.053f:.094f;
   rough=.27f+.108f*scuff;
  }else if(kind==ROAD){
   float x=p.x,y=p.z;
   float a=fb(p.xz()*.771f,4),b=N(p.xz()*33),c=N(p.xz()*159);
   if(offset==78){
    float worn=ss(.22f,.81f,b*.513f+c*.41f+a*.492f);
    return fog(mix(base*(.62f+.165f*b+.101f*c),rgb(0x48463e),worn),dep,ray.x,ray.y);
   }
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
   if(m.id==41){
    float lip=pulse((uv.y-.088f)/.0028f)*pulse(uv.x/.02f);
    float socket=pulse((uv.y-.133f)/.012f)*pulse((abs(uv.x)-.032f)/.021f);
    base=mix(base,rgb(0x6e4844),.86f*lip);
    base*=1-.158f*socket;
   }
   base*=.984f+.037f*N(p*188);
   spec=.031f;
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
  V half=unit(vd+key);
  float gd=sat(dot(n,half));float glow=p8(gd);float glint=sq(sq(glow));
  V specular=src*spec*(glow*.548f+glint*(1.72f+rough));
  col+=specular*(.18f+.82f*direct);
  specular=src*(spec*.36f*sq(sat(reflect(-vd,n).y))*.81f*ao);
  col+=specular*(.319f+.681f*burn);
  if(past){
   col+=V{1,.655f,.226f}*(direct*burn*burn*(.063f+spec*.32f)*ao);
   if(kind==SHIRT||kind==CLOTH||kind==SKIN||kind==HAIR){
    float rim=ss(.611f,.028f,iv);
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
    if(kind==HAIR)col+=V{.066f,.071f,.068f}*(ss(-.193f,.991f,n.y)*ao);
    // Narrow warm storefront at the left and a cooler pharmacy across
    // the road put opposing wet sleeves and trouser cuffs in relief.
    if(kind==COAT||kind==CLOTH||kind==SKIN||kind==HAIR||kind==RUBBER){
     float left=sq(sat(dot(n,unit(V{-.871f,.156f,.197f}))));
     float right=sq(sat(dot(n,unit(V{.853f,.173f,.447f}))));
     float edge=ss(.721f,.183f,iv);
     float strength=kind==RUBBER?.681f:kind==HAIR?.493f:kind==COAT?.853f:1;
     col+=V{.231f,.119f,.041f}*(left*(.116f+.646f*edge)*strength);
     col+=V{.057f,.183f,.209f}*(right*(.117f+.554f*edge)*strength);
     col+=V{.011f,.037f,.043f}*(sat(n.y)*strength);
     if(person){
      // The pier-side shop provides a low, broad return under the canopy,
      // warm over the cheek and cooler where the wet wax catches the light.
      V shop=unit(V{-3.33f,1.65f,-3.78f}-p);
      float fill=sat(.15f+.85f*dot(n,shop)),sidelight=ss(.33f,1,n.z*.423f-n.x*.906f);
      float slick=p8(sat(dot(n,unit(vd+shop))));
      col+=base*V{.308f,.267f,.209f}*(fill*(.297f+.703f*ao));
      col+=V{.23f,.338f,.36f}*(strength*spec*(.62f*sq(slick)+.42f*slick)*ao);
      if(kind==COAT||kind==CLOTH){
       col+=V{.123f,.222f,.233f}*((.106f+.34f*sq(edge))*(.22f+.78f*ao)*(.46f+.54f*sidelight));
       col+=V{.138f,.092f,.044f}*(sq(left)*ss(.014f,.21f,p.y)*.392f*ao);
      }
      // A low return from the wet paving picks out the outer calf,
      // leaving the inner legs and the underside of each cuff in shade.
      if(kind==CLOTH&&offset>=21&&offset<=23){
       V water=unit(V{.61f,-.34f,-.72f});
       float low=sq(sat(dot(n,water)))*ss(.08f,.16f,p.y)*ss(.552f,.361f,p.y);
       float spill=sq(sat(dot(n,unit(V{-.91f,.26f,.27f}))));
       col+=(V{.022f,.041f,.049f}*low+V{.047f,.026f,.011f}*spill)*(.33f+.67f*ao);
      }
      if(kind==RUBBER&&(offset==31||offset==33)){
       float polish=offset==33?.73f:.48f+.39f*ss(.112f,.192f,uv.x)+.25f*ss(.089f,.022f,uv.x);
       float lamp=p8(sat(dot(n,unit(vd+unit(V{-.72f,.56f,.036f})))));
       float bay=p8(sat(dot(n,unit(vd+unit(V{.76f,.31f,.44f})))));
       col+=(V{.181f,.113f,.054f}*sq(lamp)+V{.064f,.124f,.152f}*bay)*polish*(.46f+.54f*ao);
      }
      if(kind==SKIN){
       col+=base*V{.072f,.062f,.062f}*((.45f+.55f*fill)*ao);
       col=mix(col,white*col.lum(),.126f);
      }
      if(kind==RUBBER)col+=V{.086f,.132f,.13f}*(sq(edge)*sat(.29f+n.y)*ao);
     }
    }
   }
  }
  if(person&&kind==METAL&&offset==34){
   float shop=sat(.42f+.58f*dot(n,unit(V{-.84f,.42f,-.22f})));
   col+=V{.308f,.183f,.077f}*(.27f+.73f*shop)*(.44f+.56f*ao);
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

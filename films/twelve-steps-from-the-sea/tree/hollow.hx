#pragma once
#include "banyan.hx"
#include "lacquer.hx"
struct TinFrame{
 V x=orient(X,-.142f),z=unit(orient(Z,-.142f)+Y*.069f),y=unit(cross(z,x));
 V o{.003f,.0056f,.011f};
 V operator()(float u,float v,float h)const{return o+(x*u-z*v+y*h)*.001f;}
 float height(float x,float y)const{
  float d=-Lacquer::sdrect(x,y,74.5f,46.04f,10.5f);
  float r=sqrtf(sq(x/29.8f)+sq(y/21.6f));
  float h=40.58f+.96f*ss(.3f,3.35f,d)+.65f*Lacquer::band(4,6.38,.95f,d)+.59f*ss(1.075f,1.01f,r);
  h+=.23f*Lacquer::noise(x*.067f+96,y*.072f)+.064f*Lacquer::noise(x*.25f,y*.25f)+.015f*Lacquer::noise(x*1.74f,y*1.7f)+.16f*cosf(x*.078f);
  h-=.68f*bell((x+39)/21)*bell((y-24)/13);
  // A dent at the shoulder of the lid where water collects above a split.
  h-=.89f*pulse((x-48.4f)/6.3f)*pulse((y-39.7f)/4.14f);
  h+=.27f*ss(11,.23f,d)*N(x*.78f,3.7f+y*.414f);
  return h+.37f*bell((x+19)/12)*bell((y-17)/11);
 }
 P turns(float u,float dr)const{
  float a=64,b=35.54f,r=10.5f+dr,c=1.57079634f*r;
  float l=frac(u)*(4*a+4*b+4*c);
  if(l<2*a)return {-a+l,-b-r};
  l-=2*a;if(l<c){float q=l/r;return {a+r*sinf(q),-b-r*cosf(q)};}
  l-=c;if(l<2*b)return {a+r,-b+l};
  l-=2*b;if(l<c){float q=l/r;return {a+r*cosf(q),b+r*sinf(q)};}
  l-=c;if(l<2*a)return {a-l,b+r};
  l-=2*a;if(l<c){float q=l/r;return {-a-r*sinf(q),b+r*cosf(q)};}
  l-=c;if(l<2*b)return {-a-r,b-l};
  l-=2*b;float q=l/r;return {-a-r*cosf(q),-b-r*sinf(q)};
 }
};
#include "hollow_sweep.hx"
struct Hollow {
 Geometry&g;
 TinFrame e;
 Rnd rd{144};
 void tin(){
  auto point=[&](float x,float y){return e(x,y,e.height(x,y));};
  const int W=171,H=93;
  vector<Vert> wave(W+1);
  for(int j=0;j<=H;j++){
   Vert a,b;
   for(int i=0;i<=W;i++){
    float x=(i/float(W)-.5f)*149,y=(j/float(H)-.5f)*92.08f;
    if(abs(x)>64){float h=abs(x)-64;y*=min(1.f,(35.54f+sqrtf(max(0.f,10.5f*10.5f-h*h)))/46.04f);}
    V n=unit(cross(point(x+.22f,y)-point(x-.22f,y),point(x,y+.22f)-point(x,y-.22f)));
    Vert c{point(x,y),n,{x,y}};
    if(i&&j)g.quad(a,wave[i],c,b,{LID,0x386e5c});
    a=wave[i];wave[i]=c;b=c;
   }
  }
  // Drawn steel walls and the hollow, curled rolled beads at both lips
  for(int j=0;j<2;j++){
   auto ring=[&](float u,float frac){
    float off=j?-.13f:-.958f;P p=e.turns(u,off);
    float low=j?31.87f:.04f,high=j?e.height(p.x,p.y):32.21f;
    P q=e.turns(u+.0002f,off),r=e.turns(u-.0002f,off);
    V d=unit(e(q.x,q.y,0)-e(r.x,r.y,0)),n=unit(cross(d,e.y));
    return Vert{e(p.x,p.y,mix(low,high,frac)),n,{u*458.1f,mix(low,high,frac)}};
   };
   for(int k=0;k<348;k++){
    float u=k/348.f,v=(k+1)/348.f;
    g.quad(ring(u,0),ring(v,0),ring(v,1),ring(u,1),Mat(ENAMEL,0x3d7462,j));
   }
  }
  for(int j=0;j<3;j++){
   auto rolled=[&](float u,float a){
    float w=(j?.714f:.853f)*(.91f+.114f*N(u*142.61f,a*.95f));
    P q=e.turns(u,(j?-.19f:-.941f)+w*cosf(a));
    float y=j==0?.994f:j==1?31.818f:e.height(q.x,q.y)-.21f;
    P r=e.turns(u,j?-.21f:-.93f);
    V n=unit(e(q.x,q.y,w*sinf(a))-e(r.x,r.y,0));
    return Vert{e(q.x,q.y,y+w*sinf(a)),n,{u*455.f,a+17*j}};
   };
   for(int i=0;i<348;i++)for(int m=0;m<11;m++){
    float u=i/348.f,v=(i+1)/348.f,a=TAU*m/11.f,b=TAU*(m+1)/11.f;
    g.quad(rolled(u,a),rolled(v,a),rolled(v,b),rolled(u,b),Mat(BRASS,0xd3a96b));
   }
  }
  Rnd rr(222);for(int i=0;i<263;i++){
   float x=rr.r(-72,72),y=rr.r(-42,42);float r=.11f+powf(rr.f(),5.f)*.993f;
   if(Lacquer::sdrect(x,y,74.2f,45.5f,10)>-1)continue;
   if(abs(x)<24&&abs(y)<17)r*=.343f;
   r*=.62f+.627f*ss(.43f,-.32f,N(x*.091f,y*.074f));
   g.ell(point(x,y)-e.y*(r*.00021f),{r*.001f,r*.00071f,r*.00112f},{DROP,0x577864},r>.72f?10:6,e.x,e.y,e.z);
  }
  // Distinctly convex rain beads beneath two drip lines in the roots.
  for(int j=0;j<46;j++){
   float x=(j%2?-32.f:39.f)+rr.pm()*15.3f;
   float y=(j%2?15.f:-12.f)+rr.pm()*19.f;
   float r=rr.r(.29f,1.27f);
   g.ell(point(x,y)-e.y*(r*.00021f),{r*.001f,r*.000933f,r*.00112f},
          {DROP,0x527467},11,e.x,e.y,e.z);
  }
  for(int j=0;j<71;j++){
   float x=rr.r(-32,32),y=rr.r(-22,27),r=.13f+.516f*sq(rr.f());
   g.ell(point(x,y)-e.y*(r*.00014f),{r*.001f,r*.00083f,r*.00112f},
          {DROP,0x627c70},8,e.x,e.y,e.z);
  }
  sediment();
 }
 // Loose organic remains on the sheltered side of the tin. These sit above
 // the enamel, cast shadows and drop away when it is lifted in the next cut.
 void sediment(){
  Rnd debris(81286);
  auto raised=[&](P p,float h){return e(p.x,p.y,e.height(p.x,p.y)+h);};
  for(int j=0;j<19;j++){
   P o=j==0?P{-64,-32}:j<13?P{debris.r(-71,-48),debris.r(-39,-23)}:
      P{debris.r(45,68),debris.r(-41,-32)};
   float ang=j?debris.r(-.76f,3.96f):.48f;
   float len=j?debris.r(4.2f,17.41f):36.94f;
   P along{cosf(ang)*len,sinf(ang)*len},across{-along.y,along.x};
   float width=debris.r(.115f,.213f),curl=debris.r(.031f,.219f),phase=debris.r(0,8);
   V tint=mix(rgb(0x3e2a1b),rgb(0x906035),debris.f());
   auto piece=[&](float u,float v){
    float lip=sin(PI*u);
    float rot=N(29.f*u+phase,v*3+8.67f);
    float w=width*powf(max(0.f,lip),.741f)*(.88f+.234f*rot+.139f*v);
    P q=o+along*u+across*(.049f*sin(4.14f*u)+v*w);
    float z=.14f+len*(.014f*lip+.047f*u*u*u+curl*sq(v)*lip*(.52f+.259f*rot));
    return raised(q,z+.02f*j);
   };
   Mat midrib(ROOT,tint*1.42f,float(17+j));
   for(int i=0;i<20;i++){
    float a=i/20.f,b=(i+1)/20.f;
    g.stick(piece(a,0),piece(b,0),len*.0000046f,midrib,4,len*.0000041f*(1-.7f*b));
    for(float sign:{-1.f,1.f}){
     Mat tissue(ROOT,tint*debris.r(.83f,1.14f),14+j);
     if(i>2&&i<18&&debris.test(.107f))continue;
     float end=debris.test(.254f)?.49f:1;
     g.quad(piece(a,0),piece(a,sign*end),piece(b,sign),piece(b,0),tissue);
     if(i%3==0&&i<17)
      g.stick(piece(a,0)+e.y*.00014f,piece(b+.071f,.79f*sign),.000081f,midrib,3,.000022f);
    }
   }
  }
  // Clustered windblown soil, fragments of bark and tiny beads of oxide.
  for(int i=0;i<1060;i++){
   int group=i%7;
   float cx[]={-62,-39,63,53,47,-59,25},cy[]={-26,-34,-21,-36,41,31,-38};
   P q{cx[group]+debris.pm()*debris.r(3,26),cy[group]+debris.pm()*debris.r(2,19)};
   if(Lacquer::sdrect(q.x,q.y,74.1f,46.f,10)>-.34f)continue;
   float r=(.073f+1.08f*fourth(debris.f()))*(group==4?.617f:1.f);
   V hue=group==4?mix(rgb(0x41271d),rgb(0x93502c),debris.f()):
                  mix(rgb(0x2b251a),rgb(0x826744),debris.f());
   g.ell(raised(q,.11f*r),V{r*.001f,r*.00054f,r*.00075f},
         Mat(GRANITE,hue,17.3f),5,e.x,e.y,e.z);
  }
  // One fine, partially detached root creeps over the seam at the back.
  for(int j=0;j<21;j++){
   P p{debris.r(-73,-39),debris.r(-44,-31)};
   P q=p+P{debris.r(-8,24),debris.r(4,23)};
   if(q.x< -71)q.x=-71;
   V a=raised(p,.267f),b=raised(q,.16f);
   g.curve(a,a+e.x*.004f+e.y*debris.r(.002f,.006f),b-e.x*.009f+e.y*.0022f,b,
      debris.r(.000066f,.00023f),.000039f,Mat(ROOT,0x805336,debris.r(14,30)),9,4,.16f);
  }
  // The lower lip is bedded in silt. Build it up against the wall, leaving
  // a shallow gap under the old snag where the grit has washed out.
  auto front=[&](float x,float dist){return Recess::siltHeight(x,dist);};
  auto mound=[&](float x,float y){
   float bank=ss(-43,-73,x)*ss(-10,-35,y);
   return e.height(x,y)+bank*(5.17f+2.17f*N(x*.23f,y*.24f));
  };
  auto mat=Mat(GRANITE,0x473523,Recess::dirtId+21);
  for(int j=0;j<2;j++){
   int cols=j?39:149,rows=j?39:38;
   auto pile=[&](float i,float k){
    float x=j?-78+i:-78+156*i/cols,y=j?-47+k:k-3;
    float h=j?mound(x,y)-.77f:front(x,y)-.66f;
    return e(x,j?y:46.12f+y,h);
   };
   for(int x=0;x<cols;x++)for(int y=0;y<rows;y++)
    g.quad(pile(x,y),pile(x+1,y),pile(x+1,y+1),pile(x,y+1),mat);
  }
  for(int j=0;j<1419;j++){
   float x=debris.r(-77,77),dist=debris.r(-.71f,32);
   float r=debris.r(.19f,2.29f)*(1-.49f*ss(0,29,dist));
   float high=front(x,dist)-.36f;
   V tint=mix(rgb(0x19160f),rgb(0x514029),debris.f());
   g.ell(e(x,46.17f+dist,high),V{.0013f,.00069f,.00112f}*r,
         Mat(GRANITE,tint,Recess::dirtId+31+j%19),5,e.x,e.y,e.z);
  }
  // Wet fibres and broken twigs lie partly buried. They describe the
  // hollow in the soil in front of the tin once the large leaves fall.
  for(int i=0;i<78;i++){
   float x=debris.r(-78,71),v=debris.r(0,22),dx=debris.r(5,28),dy=debris.r(-6.5f,9.7f);
   float phase=debris.r(0,TAU),curl=debris.r(.74f,2.8f);
   auto strand=[&](float u){
    float q=x+dx*u+tanhf(u*4)*.59f*cosf(9.f*u+phase);
    float d=max(-.3f,v+dy*u+curl*sinf(5.61f*u+phase));
    return e(q,46.19f+d,front(q,d)-.18f+.93f*sinf(u*PI)+.44f*cosf(7.3f*u+phase));
   };
   float rad=debris.r(.064f,.39f)*(i%8==0?3.1f:1.f);
   auto bark=Mat(GRANITE,mix(rgb(0x382419),rgb(0x906d46),debris.f()),Recess::dirtId+50+i);
   for(int j=0;j<10;j++){
    float r=rad*(1.f-.061f*j);
    g.stick(strand(j*.1f),strand((j+1)*.1f),r*.001f,bark,5,r*.00094f);
    if(j==6&&i%4==0){
     V p=strand(j*.1f);
     g.stick(p,p+e.y*.0013f+e.x*.0041f+e.z*.0023f,r*.0008f,bark,4,r*.00017f);
    }
   }
  }
  for(int i=0;i<31;i++){
   float x=debris.r(37,78),d=debris.r(-.1f,12.8f);
   if(i%3==0)x=debris.r(-71,-34);
   float h=front(x,d),size=debris.r(.6f,1.86f);
   for(int j=0;j<7;j++){
    float u=x+debris.pm()*2.51f,v=d+debris.pm()*1.6f;
    V p=e(u,46.4f+v,.39f*h+.61f*front(u,v));
    V moss=mix(rgb(0x2f3418),rgb(0x928543),debris.f());
    g.ell(p,V{.00074f,.00072f,.00066f}*size,{GRANITE,moss,Recess::dirtId+38+i},5,e.x,e.y,e.z);
    g.stick(p,p+e.x*debris.r(-.001f,.001f)+e.y*(.00167f*size),.000165f,
            {GRANITE,moss*1.24f,Recess::dirtId+38+i},3,.000073f);
   }
  }
  // A compacted mass built against the high, rear corner, shaped by the
  // root around it. It crosses part of the rim but stops short of the crest.
  for(int j=0;j<566;j++){
   float x=debris.r(-76,-42),y=debris.r(-49,-12);
   float bank=ss(-43,-73,x)*ss(-10,-35,y);
   if(bank<.088f)continue;
   float r=debris.r(.23f,2.18f)*(.671f+bank);
   float high=mound(x,y)-.44f;
   V tint=mix(rgb(0x211f16),rgb(0x725639),debris.f());
   g.ell(e(x,y,high),V{.0013f,.00091f,.00115f}*r,Mat(GRANITE,tint,13),6,e.x,e.y,e.z);
  }
  for(int j=0;j<7;j++){
   V a=e(-77+debris.pm()*5,-42+debris.pm()*5,50+debris.pm()*6);
   V b=e(-43+debris.pm()*12,-24+debris.pm()*7,42.63f);
   g.curve(a,a+e.x*.013f+e.y*.0024f,b-e.x*.011f+e.y*.0016f,b,
           debris.r(.00039f,.0012f),.000087f,Mat(ROOT,0x664430,17.3f+j),15,5,.14f);
  }
 }
 void rock(V cen,V size,V shade,float angle,int k=14,float rough=.16f,float tilt=0){
  float seed=rd.f()*1000;V x=orient(X,angle),y=rotate(Y,x,tilt),z=cross(x,y);
  Mat mat{GRANITE,shade,seed};float rseed=rd.r(0,100);
  auto at=[&](V dir){
   V f=dir;float a=powf(fourth(f.x)*sq(f.x)+fourth(f.y)*sq(f.y)+fourth(f.z)*sq(f.z),-1/6.f);
   V q=f*a;float e=fb(q.x*1.409f+q.z*.456f+seed,q.y*1.491f-.666f*q.z,4);
   float warp=fb(q.x*3.271f+q.z*2.183f,q.y*3.539f+seed,3),shave=max(0.f,.69f*q.x+.494f*q.y+.327f*q.z-.832f);
   q*=1+rough*e+.327f*rough*warp-.63f*shave;
   return cen+x*(q.x*size.x)+y*(q.y*size.y)+z*(q.z*size.z);
  };
  for(int side=0;side<6;side++){
   V up=side%3==0?X:side%3==1?Y:Z;up*=side>2?-1.f:1;
   V right=side%3==0?Y:side%3==1?Z:X;V crossd=cross(up,right);
   vector<Vert> band(k+1);
   for(int j=0;j<=k;j++){
    Vert a,b;
    for(int i=0;i<=k;i++){
     V q=up+right*(2*i/float(k)-1)+crossd*(2*j/float(k)-1);float delta=.43f/k;
     V n=unit(cross(at(q+right*delta)-at(q-right*delta),at(q+crossd*delta)-at(q-crossd*delta)));
     Vert v{at(q),n,{q.x,q.z}};
     if(i&&j)g.quad(a,band[i],v,b,mat);a=band[i];band[i]=v;b=v;
    }
   }
  }
 }
 void root(V a,V b,V c,V d,float w1,float w2,int count,int n,float shade=1){
  float seed=rd.r(1,60);vector<Geometry::Stem> stem;
  V col=mix(rgb(0x6a6053),rgb(0x49352b),rd.f())*shade;
  V z=unit(d-a),x=side(z),y=cross(z,x);
  for(int j=0;j<=count;j++){
   float v=j/float(count);
   V p=cubic(a,b,c,d,v);float r=mix(w1,w2,v);
   p+=x*(.23f*r*N(v*7.36f,seed))+y*(.227f*r*N(v*8.71f,seed+10));
   stem.push_back({p,r*(1+.152f*N(v*10,seed+12))});
  }
  g.tube(stem,{ROOT,col,seed},n,.137f);
  if(w1>.0081f){
   for(int f=0;f<9;f++){
    vector<Geometry::Stem> tangles;float phi=rd.f()*TAU;
    float width=rd.r(.027f,.139f);
    for(int j=0;j<stem.size();j++){
     auto p=stem[j];float t=j/float(count),a=phi+.41f*sin(7.36f*t+phi)+.19f*N(9.1f*t,seed);
     p.p+=(x*cosf(a)+y*sinf(a))*p.r*.978f;
     p.r*=width;tangles.push_back(p);
    }
    g.tube(tangles,Mat(ROOT,col*rd.r(.81f,1.27f),rd.f()*80),5,.124f);
   }
  }
 }
 void fern(V o,float height,float scale,float a,int leaves){
  V d=polar(a);V crossD=cross(Y,d);
  V end=o+d*height+Y*height*.36f;V mid=o+Y*(height*.671f)+d*(height*.442f);
  V b=o+Y*height*.47f;V c=mid+d*height*.36f;
  g.curve(o,b,c,end,.00044f,.000086f,Mat(FERN,0x626429),11,5,.035f,.019f);
  for(int j=0;j<leaves;j++){
   float v=.116f+.841f*j/leaves;
   float r=.15f+powf(sinf(PI*v),.8f);V p=cubic(o,b,c,end,v);
   V dir=unit((cubic(o,b,c,end,v+.03f)-p));float size=height*r*rd.r(.131f,.251f);
   for(float sign:{1.f,-1.f}){
    V delta=(crossD*sign+dir*(.334f+.33f*v)+Y*rd.r(-.23f,.33f))*size;
    V n=unit(cross(delta,dir));if(n.y<0)n=-n;
    V h=dir*(height/leaves*.44f);
    Mat tissue(LEAF,mix(rgb(0x34491f),rgb(0x889045),rd.f())*scale,2.2f*j+size*71);
    auto tip=[&](float t,float side){
     float arc=sinf(PI*t),k=arc*(1.34f-t*.66f)*(.89f+.119f*N(21*t,j*3+side));
     V q=p+delta*t+h*(k*side)+Y*(size*(.134f*arc-.045f*sq(t)-.042f*k*sq(side)));
     return Vert{q,unit(n+unit(h)*(.31f*side)+unit(delta)*(.471f*(t-.41f))),
                 {t,.5f+.5f*side},.017f*v+.0026f*t};
    };
    for(int k=0;k<6;k++)for(float side:{-1.f,1.f})
     g.quad(tip(k/6.f,0),tip(k/6.f,side),tip((k+1)/6.f,side),tip((k+1)/6.f,0),tissue);
   }
  }
 }
 void make(){
  tin();
  Rnd rr(22);
  rock({.018f,-.054f,-.036f},{.28f,.0538f,.177f},rgb(0x52504a),.054f,34,.061f);
  rock({-.171f,.088f,.155f},{.084f,.119f,.11f},rgb(0x5d5951),-.21f,23,.134f);
  rock({.192f,.061f,.066f},{.107f,.079f,.122f},rgb(0x73685b),.18f,18,.103f);
  rock({.021f,.092f,.163f},{.196f,.116f,.075f},rgb(0x37352b),.071f,23,.13f);
  rock({-.128f,.007f,-.099f},{.061f,.024f,.056f},rgb(0x736856),.218f,19,.16f,.117f);
  rock({.116f,.021f,-.076f},{.058f,.033f,.036f},rgb(0x6a6254),-.472f,23,.172f,-.276f);
  // roots climbing round the cavity; the largest follows the joint between
  // the cap stone and the second course. Fine capillaries shelter the lid.
  root({-.182f,.186f,.114f},{-.133f,.101f,.118f},{-.103f,.057f,.039f},{-.16f,-.049f,-.097f},.051f,.019f,34,25);
  root({-.184f,.126f,.074f},{-.068f,.151f,.044f},{.042f,.123f,.059f},{.16f,.215f,.046f},.042f,.032f,42,22);
  root({.171f,.159f,.011f},{.104f,.056f,-.006f},{.074f,.084f,-.062f},{.074f,-.011f,-.137f},.039f,.00781f,26,19);
  root({.136f,.191f,.087f},{.044f,.177f,.107f},{.166f,.123f,.013f},{.143f,.026f,-.032f},.021f,.00971f,18,17);
  root({-.174f,.013f,-.039f},{-.123f,.004f,.043f},{-.098f,.095f,.085f},{-.043f,.155f,.071f},.014f,.016f,32,18);
  root({-.131f,.118f,.073f},{-.058f,.029f,.13f},{-.019f,.089f,.054f},{.141f,.007f,.061f},.0172f,.007f,19,13,.74f);
  root({-.124f,.009f,-.003f},{-.065f,-.013f,-.029f},{-.111f,.026f,-.071f},{-.047f,-.007f,-.141f},.0164f,.0026f,23,15,.886f);
  root({-.149f,.183f,-.235f},{-.106f,.056f,-.221f},{-.132f,.042f,-.216f},{-.164f,-.061f,-.189f},.0201f,.006f,28,16,.813f);
  for(int i=0;i<63;i++){
   float sign=rr.pm()<0?-1.f:1.f;V d{rr.r(.077f,.143f)*sign,.11f+rr.pm()*.035f,rr.r(-.013f,.101f)};
   V a{rr.r(.069f,.124f)*sign,.0021f,rr.r(-.087f,-.011f)};
   // Fine roots on the left follow the back of the recess. The worn
   // passage through the near side remains clear for the wrist.
   V b=mix(a,d,.65f)+V{rr.pm()*.066f,.02f,rr.pm()*.052f};
   V c=mix(a,d,.42f)+V{rr.pm()*.062f,0,rr.pm()*.025f};
   if(sign<0){
    d.z+=.058f;d.x-=.015f;
    b.z+=.105f;b.x-=.036f;
    c.z+=.091f;c.x-=.047f;
    a.z+=.024f;
   }
   root(d,b,c,a,rr.r(.0006f,.0031f),.00026f,17,6);
  }
  // Flood-borne shells of grit, shreds of oakum, mottled green lichen.
  for(int i=0;i<517;i++){
   float k=rr.r(.00037f,.0049f)*powf(rr.r(.21f,1),1.63f);
   V p{rr.pm()*.211f,-.0001f,rr.r(-.146f,.091f)};
   if(abs(p.x)<.072f&&p.z>-.035f)continue;
   p.y+=k*.48f;V natural=mix(rgb(0x241f19),rgb(0x918268),rr.f());
   if(i%6==0)rock(p,{k,k*rr.r(.4f,.83f),k*rr.r(.4f,1.78f)},natural,rr.f()*3,4,.191f);
   else g.ell(p,{k,k*rr.r(.24f,.66f),k*rr.r(.73f,1.23f)},{GRANITE,natural},7);
  }
  for(int i=0;i<127;i++){
   float sign=rr.pm()<0?-1.f:1.f;
   V p{sign*rr.r(.051f,.139f),.001f,rr.r(-.102f,.041f)};
   V b=p+polar(rr.f()*TAU)*rr.r(.008f,.059f);
   V m=mix(p,b,.58f);V t=polar(rr.f()*TAU)*rr.f()*.012f;
   g.curve(p,m+Y*.01f,m+t,b,rr.r(.0001f,.00071f),.00012f,{ROOT,0x725146},6,4,.089f);
  }
  for(int j=0;j<16;j++){
   V p{j%2==0?-.117f:.136f,rr.r(.012f,.051f),rr.r(-.092f,-.045f)};
   if(p.x<0){p.x-=.009f;p.y=p.y*.21f+.002f;p.z-=.026f;}
   for(int i=0;i<rr.i(2,5);i++)fern(p,rr.r(.018f,.062f)*(p.x<0?.717f:1.f),rr.r(.71f,1.32f),rr.r(-3.14f,3.14f),rr.i(7,13));
  }
  for(int j=0;j<13;j++)fern({-.146f,.132f,.066f},rr.r(.043f,.086f),rr.r(.9f,1.25f),rr.r(-.94f,1.43f),rr.i(8,16));
 }
 void animate(float t,float sec){
  clearHollow(g,e,t*119.f);
  // One partly unseated fragment, its near edge falling quietly down the face.
  float u=ss(.367f,.526f,t);float v=.13f*ss(.432f,.539f,t)*sin(43*t);
  rock({-.069f-.004f*u,.004f-.002f*u,-.118f-.006f*u},{.059f,.026f,.039f},rgb(0x847763),-.189f-.025f*u,21,.137f,-.29f-.021f*u+.027f*v);
  for(int j=0;j<8;j++){
   float s=frac(sec*.36f+.238f*j);V p{-.056f+.00441f*j,.112f-.276f*sq(s),.049f+.00057f*j};
   if(p.y>.047f)g.ell(p,{.000371f,.00077f,.000398f},{DROP,0x45544b},9);
  }
 }
};

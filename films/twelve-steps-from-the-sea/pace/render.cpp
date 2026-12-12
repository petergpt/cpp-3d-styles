#include "step.h"
#include "optics.h"
#include <chrono>
using namespace std;
struct Expose: Frame{
 Set g;
 Foot left,right;
 float s,f,cam;bool mirror=false;
 Shutter shutter;
 vector<uint8_t> layer;
 V key=unit(V(.41f,.78f,.36f)),cool=unit(V(-.69f,.22f,.34f));
 // Contact, ambient occlusion and the water drawn up to the sole.
 // The heel block and the forepart approach the stone separately.
 V shadowfall(V point,const Foot&foot)const{
  V q=point-foot.c;
  if(abs(q.x)>.313f||abs(q.y)>.219f)return {};
  float x=dot(q,foot.flat),y=dot(q,foot.across);
  float a=max(0.f,abs(x-.017f)-.08f),b=max(0.f,abs(y+.016f)-.023f);
  float ambient=gauss(11.1f*sqrtf(a*a+b*b))*sm(.112f,.003f,foot.lift);
  if(abs(x)>.218f||abs(y)>.137f)return {0,ambient,0};
  float edge=0,dark=0;
  auto patch=[&](float dist,float height){
   float penumbra=.0066f+height*1.57f;
   float touch=gauss(max(0.f,dist)/penumbra)*sm(.074f,.0001f,height);
   dark=max(dark,touch*(.44f+.56f*sm(.028f,.001f,height)));
   edge=max(edge,gauss((dist-.00062f)*731.f)*sm(.0037f,.0001f,height));
  };
  float heel=sqrtf(sq(max(0.f,abs(x+.0826f)-.0102f))+sq(1.01f*y))-.0283f;
  patch(heel,foot.heelHeight+max(0.f,foot.pitch)*max(0.f,x+.114f));
  float lateral=y+.0027f*foot.side;
  float fore=sqrtf(sq(max(0.f,abs(x-.0511f)-.0241f))+sq(lateral))-.046f
              +.0068f*sm(.067f,.117f,x);
  patch(fore,foot.ballHeight+max(0.f,.0036f-.049f*x)*sm(.026f,-.027f,x));
  float bridge=gauss(max(0.f,abs(x+.008f)-.054f)*24.f)*gauss(max(0.f,abs(y)-.029f)*34.f);
  dark=max(dark,.45f*bridge*sm(.053f,.001f,foot.c.z));
  return {dark,ambient,edge*(.61f+.39f*foot.pressure)};
 }
 Expose(int w,int h,float frame,float jx,float jy,float exposure):Frame(w,h),
        left(frame,true),right(frame,false),shutter(w,h,frame,exposure),layer(w*h){
  f=frame;s=f/24.f;g.sec=s;
  cam=tracking(*this,w,h,frame,jx,jy);
  g.geom.reserve(93000);
  Balance balance(f);g.last(left,balance,f);g.last(right,balance,f);
 }
 V shader(Surface mat,V uv,V n,int x,int y,float depth) const {
  V I=unit(ray(x+.5f,y+.5f));V q=eye+ray(x+.5f,y+.5f)*depth;
  if(mirror){q.z=-q.z;I.z=-I.z;}
  float u=uv.x,v=uv.y,foot=uv.z<0?-1.f:1.f;
  bool cloth=mat==WOOL||mat==HOSE||mat==HOLE;
  bool brass=mat==BUCKLE;
  bool hard=mat==YARN||mat==STITCH||mat==PIPING||mat==VAMP||mat==EDGE;
  bool sole=mat==RUBBER||mat==SOLE;
  bool shin=mat==HOSE;
  bool hide=mat==CALFSKIN||mat==VAMP||mat==PANEL;
  float ori=sm(-.041f,.043f,q.y);float z=q.z;
  n=unit(n);if(dot(n,I)>.0f)n=-n;
  float grainU=u+foot*.273f;
  float pores=d2(grainU*619,v*294,192);
  float uneven=fb(grainU*47+v*12,v*9,72);
  float skin=fb(grainU*132+v*6,v*61,12);
  float ribs=0,wrinkle=0,polish=0,abraded=0;
  V slope=V(d2(grainU*146,v*66,3),pores,d2(grainU*162,v*93,5));
  if(hide){
   // Both the cut and the wear stay registered in the moving leather.
   float scuff=d2(grainU*30.f+v*9.f,v*191.f+grainU*63.f,611);
   float scar=sm(.332f,.522f,scuff+.39f*skin+.22f*uneven);
   abraded=.52f*scar+.33f*sm(.076f,.39f,uneven+.57f*skin+.26f*pores);
   if(mat==CALFSKIN){
    float xx=.5f-120.5f*cosf(u*pi),yy=cosf(v*pi)*39.f;
    float line=xx+.22f*yy+1.65f*sinf(yy*.153f+foot)+.87f*skin;
    wrinkle=gauss((line-31.f)*.81f)+.76f*gauss((line-40.6f)*.89f)+.63f*gauss((line-23.2f)*.87f);
    wrinkle*=sm(.02f,.22f,sinf(pi*v));
    polish=sm(31.f,88.f,xx)+sm(-67.f,-108.f,xx);
    abraded+=sm(.73f,.91f,abs(cosf(pi*v)))*(.17f+.26f*polish+.43f*scuff);
    abraded*=.62f+.62f*polish+.24f*sm(.03f,.011f,z);
   }
  }else if(cloth){
   float warp=sin(tau*(u*(shin?58.f:91.f)+.137f*sinf(17.f*v+foot)+.095f*uneven));
   float weft=sin(tau*(u*(shin?116.f:128.f)+v*(shin?.21f:277.f)+.6f*skin));
   ribs=warp+.41f*weft*sm(740.f,2540.f,W);
  }
  if(!cloth&&!sole){
   n=unit(n+slope*(hard?.059f:brass?.096f:.077f)+V(uneven*.094f,skin*.057f,pores*.025f));
  }else if(cloth)n=unit(n+V(.026f*ribs,.084f*pores,.119f*skin));
  float fr=1-max(.001f,-dot(n,I));
  V r=I-n*(2*dot(I,n));
  float rim=sq(fr)*(.52f+.48f*fr);
  float side=sm(-.72f,.947f,dot(n,key)),sky=sm(-.12f,.974f,n.z);
  float dist=sm(.008f,.057f,z);
  float shade=sm(-.024f,.067f,z);
  float bounce=(.85f+.15f*sm(-.18f,.29f,q.x))*(.34f+.66f*dist);
  float angle=atan2f(r.x,r.y);
  float e=.21f+.79f*powf(max(0.f,.5f+.5f*r.z),.79f);
  float a=clamp(dot(r,key),-1.f,1.f);
  float b=clamp(dot(r,cool),-1.f,1.f);
  float lantern=.75f*gauss((r.x-.24f)*3.8f)*sm(.11f,.85f,r.y);
  float skywin=gauss((r.z-.41f)*3.1f)*(.32f+.68f*sm(-.44f,.47f,sinf(7.35f*angle-.126f*cam)));
  float spot=powf(max(0.f,a),32.f)+.48f*powf(max(0.f,b),22.f);
  V env=V(.046,.083,.106)*e+V(.156,.235,.298)*(skywin+.22f*max(0.f,r.z));
  env+=V(.898,.546,.27)*lantern*(.29f+.62f*gauss((r.z-.37f)*2.55f));
  env+=V(.37,.687,.81)*powf(max(0.f,b),22.f);
  env+=V(.673,.861,.914)*(gauss((r.y+.436f)*4.83f)*sm(.0f,.67f,r.z)*(.28f+.22f*gauss((r.y+.45f)*12.f)));
  env+=V(.72,.357,.176)*(gauss((r.y-.807f)*12.f)*sm(.09f,.33f,r.x)*sm(-.18f,.66f,r.z));
  env+=V(1.48,.87,.386)*powf(max(0.f,a),62.f);
  env+=V(.591,.096,.035)*gauss((angle-.61f-.12f*cam)*22.f)*sm(-.12f,.18f,r.z);
  env+=V(.28,.462,.525)*gauss((angle+1.31f)*16.f)*sm(-.12f,.45f,r.z);
  float nearest=.21f+.57f*max(0.f,dot(n,cool));
  V light=V(.277,.341,.391)+V(.46,.48,.51)*sky+V(.376,.641,.721)*nearest+V(.98,.542,.24)*side;
  light+=V(.065f,.102f,.129f)*sm(.006f,.14f,z);
  V matte=V(.069,.067,.067);
  if(hide){
   matte+=V(.078,.063,.042)*abraded;
   matte*=.976f+.29f*uneven+.16f*skin-.29f*wrinkle;
   if(mat==PANEL)matte+=V(.032,.03,.026)*(.65f+.35f*v+.29f*skin+.43f*uneven);
  }
  if(mat==PIPING)matte=V(.086,.058,.047);
  if(mat==EDGE)matte=V(.079,.057,.046);
  if(mat==YARN||mat==STITCH)matte=(mat==STITCH?V(.194,.148,.109):V(.126,.097,.075))*(.96f+.33f*uneven);
  if(sole){
   float rub=sm(.08f,.41f,uneven+.63f*skin+.33f*pores);
   matte=V(.058,.056,.055)*(.81f+.31f*sm(.33f,.98f,v))*(.94f+.047f*cosf(17*pi*v));
   matte+=V(.063,.055,.039)*rub*(.38f+.62f*sm(.024f,.004f,z));
  }
  float damp=0;
  if(cloth){
   matte=shin?V(.192,.163,.14):V(.093,.121,.123);
   if(mat==HOLE)matte*=.295f;
   float nap=d2(grainU*152.f+v*69.f,v*357.f,203);
   matte*=.985f+.21f*skin+.047f*ribs+.17f*pores+.19f*uneven+.19f*nap;
   if(shin){
    matte*=.853f+.11f*ribs;
    matte*=.59f+.41f*sm(.006f,.04f,abs(z-.127f));
   }else{
    // Uneven capillary rise in the folded lower edge and the stitched turn.
    damp=sm(.069f,.013f,v+uneven*.088f+skin*.033f+.0045f*ribs);
    matte*=1-.36f*damp;
    matte*=1-.14f*gauss((v-.031f)*249.f);
   }
  }
  float patina=sm(-.146f,.32f,uneven+.61f*skin+.27f*pores);
  float sheen=brass?.73f:cloth?.038f+.017f*damp:sole?.061f:mat==VAMP?.396f:hard?.274f:mat==PANEL?.236f:.293f;
  sheen*=.871f+.33f*skin+.41f*uneven+.087f*pores;
  if(hide)sheen*=max(.31f,1+.16f*polish-.41f*abraded-.32f*wrinkle);
  V col=matte*light*(.64f+.36f*shade)*(1+.18f*pores+.13f*skin);
  if(cloth)col+=V(.53,.723,.768)*(.079f*rim+.041f*side*side+.022f*spot)*(1+.35f*pores+.139f*ribs);
  if(brass){
   col=mix(V(.156,.112,.062)+V(.244,.168,.083)*sky,V(.121,.112,.084),patina*.59f)*light;
   sheen*=1-.59f*patina;
  }
  col+=env*(sheen*(.59f+.69f*rim))*(brass?V(1.01,.813,.521):V(1));
  col+=V(.37,.193,.087)*(sq(side)*rim*(cloth?.27f:.395f));
  col+=V(.101,.24,.317)*(.23f*rim*nearest);
  if(mat==PANEL)col+=V(.037,.052,.061)*gauss((v-.706f+.041f*uneven)*3.68f)*(.36f+.42f*sky+.29f*skin);
  col*=.63f+.37f*dist;
  if(hide){
   // Highlights curve around individual beads held on the waxed hide.
   for(int k:{0,1}){
    float tx=(u+.32f*(foot+1))*(k?262:85),ty=v*(k?114:34);
    float g=chash((int)tx,(int)ty,k+4);
    if(g<(k?.846f:.894f))continue;
    float dx=fract(tx)-.27f-.46f*fract(113*g),dy=fract(ty)-.29f-.43f*fract(431*g);
    float rx=dx/(.053f+.136f*fract(2131*g)),ry=dy/(.074f+.158f*fract(2359*g));
    float rr=sq(rx)+sq(ry);
    if(rr<1.42f){
     float b=gauss((ry+.44f)*4.5f)*gauss((rx-.152f)*3.23f);
     col=col*(1-.31f*sm(1,.52f,rr))+V(.82,.95,1.05)*((.176f+.21f*rim+.43f*sky)*(b+.39f*gauss((rr-.73f)*4.9f)*sm(0,.91f,ry)));
    }
   }
  }
  if(ori>.51f)col*=.958f;
  if(!cloth && !sole){
   if(mat!=BUCKLE)col=col*1.12f+V(.005f,.007f,.009f);
   col+=V(.366f,.555f,.679f)*powf(max(0.f,dot(r,unit(V(-.14f,-.69f,.61f)))),25.f)*(.105f+.31f*rim)*shade;
   col+=V(.201f,.403f,.495f)*powf(max(0.f,dot(r,unit(V(-.87f,.15f,.22f)))),23.f)*(.33f+.12f*rim);
  }
  return col;
 }
 void projectShoes(bool reflect){
  mirror=reflect;
  auto vert=[&](Form v){
   V p=v.p;if(reflect)p.z=-p.z;return Vertex{project(p),v.n,v.uv};
  };
  for(const auto &t:g.geom){
   if(reflect&&min({t.a.p.z,t.b.p.z,t.c.p.z})>.32f)continue;
   auto a=vert(t.a),b=vert(t.b),c=vert(t.c);
   bool cloth=t.mat==WOOL||t.mat==HOSE||t.mat==HOLE;
   uint8_t id=(reflect?5:cloth?3:1)+(t.a.uv.z<0);
   tri(a,b,c,[&](V uv,V n,int x,int y,float d){
    layer[x+y*W]=id;
    return shader(t.mat,uv,n,x,y,d);
   });
  }
 }
 void cityFloor();
 void drizzle();
 void lens();
 void paint(){projectShoes(true);cityFloor();projectShoes(false);drizzle();lens();}
};
#include "wet.h"
int main(int argc,char**argv){
 if(argc!=7||string(argv[1])!="paces")return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]),total=atoi(argv[4]),start=atoi(argv[5]),count=atoi(argv[6]);
 int ns=max(1,getenv("PACE_SAMPLES")?atoi(getenv("PACE_SAMPLES")):(w>1600?3:1));
 for(int fr=start;fr<start+count;fr++){
  auto t=chrono::steady_clock::now();
  vector<V> sum(w*h);
  for(int i=0;i<ns;i++){
   constexpr float span=.413f;
   float sub=(i+.5f)/ns-.5f;float f=(fr+sub*span)*113.f/(total-1);
   float jx=ns==1?0:fract(.38f+.754878f*i)-.5f,jy=ns==1?0:fract(.754f+.56984f*i)-.5f;
   Expose pic(w,h,f,jx,jy,span/ns);pic.paint();
   for(int k=0;k<sum.size();k++)sum[k]+=pic.C[k];
  }
  for(int y=0;y<h;y++)reverse(sum.begin()+y*w,sum.begin()+(y+1)*w);
  writeFilm(sum,1.f/ns);
  if(count==1||fr%12==0)fprintf(stderr,"frame %d %.2fs\n",fr,chrono::duration<float>(chrono::steady_clock::now()-t).count());
 }
}

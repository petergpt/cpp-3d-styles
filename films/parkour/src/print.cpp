// The print camera. Each native unit renders a continuous, frame-locked pass.
// No input movie or source image is opened by this program.
#include "rig.h"
#include "shirt.h"
#include "jeans.h"
#include <memory>
#include "reflection.h"
namespace camera {
using namespace pk;
using Byte=unsigned char;
using Bytes=vector<Byte>;
using Q=float __attribute__((ext_vector_type(4)));
inline Q rgb(float x,float y,float z,float a=1){return Q{x,y,z,a};}
inline Q sample(const Byte* p){float a=p[3]*(1.f/255.f);return rgb(p[0]*a,p[1]*a,p[2]*a,a);}
inline Q over(Q below,Q above){return above+below*(1-above.w);}
inline Q lerp(Q a,Q b,float t){return a+(b-a)*t;}
inline Byte U(float v){return Byte(max(0.f,min(255.f,v+.5f)));}
int shot(int f){return f<107?0:f<257?1:f<335?2:f<465?3:4;}
constexpr const char* scene[]={"atrium","descent","crossing","return","stage"};
struct Pipe{
 FILE*stream=nullptr;Bytes data;std::string unit;
 Pipe()=default;Pipe(Pipe const&)=delete;
 void open(const char* who,int w,int h,int f,int n,int channels){
  unit=who;
  char cmd[300];snprintf(cmd,sizeof(cmd),"cd units/%s && exec ./render %d %d %d %d%s",who,w,h,f,n,channels==1?" cover":"");
  stream=popen(cmd,"r"); if(!stream){perror(cmd);exit(3);}
  data.resize(size_t(w)*h*channels);
 }
 void read(int f){if(!stream)return;
  if(fread(data.data(),1,data.size(),stream)!=data.size()){
   std::cerr<<unit<<" short frame "<<f<<'\n';exit(4);}
 }
 void close(){if(stream&&pclose(stream)!=0){std::cerr<<unit<<" renderer error\n";exit(5);}stream=nullptr;}
 ~Pipe(){close();}
};
struct Box{
 int l=1<<20,t=1<<20,r=0,b=0;
 void point(int x,int y){l=min(x,l);t=min(y,t);r=max(r,x+1);b=max(b,y+1);}
 void extend(int pad,int w,int h){l=max(0,l-pad);r=min(w,r+pad);t=max(0,t-pad);b=min(h,b+pad);}
};
struct Speed{
 // Shutter vectors in screen space interpolate rigid-bone velocities, with a
 // soft transition in the elbow, knee and wrist neighbourhoods.
 struct Edge{V a,d,v,dv;float inv,r;}; vector<Edge> edges;
 int W,H,step;float factor;vector<V> field;
 Speed(Motion&motion,int f,int w,int h):W(w),H(h){
   Pose& p=motion.M[f];
   auto before=motion.eval(f,-1),after=motion.eval(f,1);
   float duration=.49f;
   if(f<90)duration=.40f;
   if(f>=107&&f<257)duration=.53f;
   if(f>=117&&f<=121)duration=ramp(f,{{117,.27f},{118,.31f},{119,.39f},{121,.53f}});
   if(f>=257&&f<=334)duration=.50f;
   if(f>=403&&f<=483)duration=.56f;
   // Short exposures on the overhead catch and the low, backlit kick.
   // Keep the stronger whip in the close fly-by and the rail jump.
   if(f>=124&&f<257)duration=ramp(f,{{124,.51f},{135,.44f},{146,.44f},{154,.39f},{165,.35f},{181,.415f},{207,.39f},{229,.517f},{239,.39f},{254,.43f}});
   if(f>=257&&f<335)duration=ramp(f,{{257,.32f},{273,.34f},{281,.41f},{289,.42f},{298,.38f},{303,.61f},{313,.53f},{327,.51f},{334,.49f}});
   if(f>=335&&f<465)duration=ramp(f,{{335,.39f},{376,.33f},{389,.45f},{393,.56f},{405,.43f},{412,.46f},{421,.48f},{428,.49f},{437,.60f},{449,.56f},{464,.49f}});
   if(f>=465&&f<=483)duration=ramp(f,{{465,.34f},{471,.37f},{475,.385f},{480,.48f},{483,.37f}});
   if(f>=516)duration=.34f;
   if(const char* ev=getenv("PK_SHUTTER"))duration=atof(ev);
   float d=duration*float(w)/1600.f;
   if(f==0||f==553||shot(f)!=shot(f-1)||shot(f)!=shot(f+1)||!motion.M[max(0,f-1)].live()||!motion.M[min(553,f+1)].live())d*=2;
   auto add=[&](int i,int j,float r){
     V a=p[i].xy(),b=p[j].xy(),da=(after[i]-before[i]).xy()*(d*.5f),db=(after[j]-before[j]).xy()*(d*.5f);
     V v=b-a;
     float rr=std::max(4.f,r*p.size());
     edges.push_back({a,v,da,db-da,1.f/max(v.len2(),.01f),.23f*rr*rr+5.f});
   };
   add(head,neck,70);add(ls,rs,100);add(lhip,rhip,100);
   for(int i=0;i<=1;i++){
    add(ls+i,le+i,47);add(le+i,lw+i,37);add(lw+i,lh+i,31);add(ls+i,lhip+i,92);
    add(lhip+i,lk+i,66);add(lk+i,la+i,37);add(la+i,lt+i,35);
   }
   step=std::max(4,int(w/116.f));int nx=w/step+2,ny=h/step+2;
   field.resize(nx*ny);
   for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){
    V q=V(i*step+.5f,j*step+.5f)*(1600.f/w),sum{};float den=0;
    for(auto&e:edges){
     V x=q-e.a;float u=sat(dot(x,e.d)*e.inv);
     float t=1.f/((x-e.d*u).len2()+e.r);float k=t*t;
     den+=k;sum+=(e.v+e.dv*u)*k;
    }
    V v=sum/max(1.e-16f,den);v*=min(1.f,w*((f>=116&&f<=124)?.111f:.056f)/max(v.len(),.01f));
    if(f>414&&f<459){
      float blend=ss(414,423,f)*ss(459,449,f);
      V rel=(q-p[head].xy())/max(.32f,p.size());
      float whead=ss(172,69,rel.len())*blend;
      V cranial=(after[head]-before[head]).xy()*(d*.47f);
      cranial.x*=1.f-.24f*ss(419,432,f)*ss(444,439,f);
      v=mix(v,cranial,whead*.73f);
    }
    field[j*nx+i]=v;
   }
 }
 V at(int x,int y){
  int nx=W/step+2,i=x/step,j=y/step;float a=(x-i*step)/float(step),b=(y-j*step)/float(step);
  auto p=field.data()+j*nx+i;
  return mix(mix(p[0],p[1],a),mix(p[nx],p[nx+1],a),b);
 }
};
struct Camera{
 int w,h,N;float s;Motion motion;Pipe set,cover,headModel,fingerModel,stagePortrait;
 Bytes body,out,ids;vector<Q> layer,opt;
 Camera(int W,int H):w(W),h(H),N(w*h),s(w/1600.f),out(N*3),layer(N),opt(N){}
#ifdef PK_DIRECTOR
 study::MaterialEdit edit;
#endif
 void begin(int f,int count){
  int shotId=shot(f);
  set.open(scene[shotId],w,h,f,count,3);
  if(shotId>0&&shotId<4)cover.open(scene[shotId],w,h,f,count,1);
  headModel.open(shotId==0?"finale":"actionhead",w,h,f,count,4);
  if(shotId==4&&f+count>516)stagePortrait.open("finale",w,h,f,count,4);
  if(f<107||f+count>521)fingerModel.open("hands",w,h,f,count,4);
 }
 void darken(V p,float rx,float ry,float opacity,float slope=0){
  if(opacity<.004f)return;
  rx=max(1.3f,rx*s);ry=max(.85f,ry*s);p=p*s;
  const int l=max(0,int(p.x-2.4f*rx)),r=min(w,int(p.x+2.4f*rx+1)),top=max(0,int(p.y-2.4f*(ry+abs(slope)*rx))),bottom=min(h,int(p.y+2.4f*(ry+abs(slope)*rx)+1));
  for(int j=top;j<bottom;j++)for(int i=l;i<r;i++){
   float dx=(i-p.x)/rx,dy=(j-p.y-(i-p.x)*slope)/ry;
   float q=dx*dx+dy*dy;if(q>5.8f)continue;
   float a=opacity*expf(-q);
   Byte*pix=set.data.data()+3*(i+j*w);
   for(int k=0;k<3;k++)pix[k]=U(pix[k]*(1-a*(1.024f-.022f*k)));
  }
 }
 void footlights(int f,Pose &p){
  if(f<120||f>=465)return;
  float k=std::clamp(p.size(),.07f,1.4f);
  float run=ramp(f,{{120,0},{128,.65f},{146,1},{153,.3f},{156,0},{167,0},{191,0},{195,.37f},{200,.5f},{204,1},{215,.94f},{222,0},{250,0},{279,0},{284,.8f},{286,1},{301,1},{309,0},{319,0},{322,.72f},{329,.8f},{334,0},{340,.7f},{385,1},{394,0},{411,0},{416,.9f},{446,.86f},{453,0}});
  float pp=ramp(f,{{125,0},{150,0},{155,1},{163,.94f},{169,.88f},{174,.4f},{177,0},{238,0},{245,.45f},{255,0},{399,0},{406,.9f},{411,.86f},{417,0}});
  pp=max(pp,ramp(f,{{209,0},{213,.31f},{216,.79f},{223,.89f},{231,0},{234,.24f},{240,.78f},{246,.86f},{252,.77f},{256,.12f},{257,0}}));
  // The contact moves backwards across the knee as the stunt rolls on
  // to his hip. It is visible through the clear part of the left leaf.
  if(f>=151&&f<=176){
   float shade=ss(155,160,f)*ss(176,171,f);
   V hips=(p[lhip]+p[rhip])*.5f;
   V contact=p[lk];
   float seat=ss(161,166,f);
   float reach=ramp(f,{{151,65},{157,62},{161,49},{165,48},{169,53},{176,43}});
   V a=mix(contact+Y*reach*k,hips+Y*(78*k),seat);
   // Sample the projected cloth contour, so the thin occlusion lobe has
   // no separation from the moving surface, even through the pivot.
   float floor=a.y-86*k;
   for(int x=int((a.x-52*k)*s);x<=int((a.x+60*k)*s);x+=2){
    for(int y=int((a.y+74*k)*s);y>=int((a.y-84*k)*s);y--)if(x>=0&&y>=0&&x<w&&y<h&&ids[y*w+x]==1){
     floor=max(floor,(y+.5f)/s+.10f*((x+.5f)/s-a.x));break;
    }
   }
   a.y=std::clamp(floor,a.y-25*k,a.y+48*k);
   darken(a+V{-25*k,7*k},214*k,55*k,shade*.208f,-.13f);
   darken(a,125*k,18*k,shade*.285f,-.115f);
   darken(a,72*k,5.5f*k,shade*.221f,-.11f);
   if(f>=158&&f<=165){
    float fold=ss(157,161,f)*ss(166,163,f);
    darken(a+V{83*k,-8*k},97*k,15*k,.154f*fold,-.135f);
   }
   darken(mix(hips,a,.77f)+X*(42*k),175*k,70*k,shade*.095f,-.12f);
   for(int j=0;j<2;j++){
    float ff=ss(151,153,f)*ss(158,156,f)*(.055f+.84f*float(j==0));
    auto shoe=mix(p[la+j],p[lt+j],.73f);
    darken(shoe+Y*15*k,126*k,26*k,ff*.225f,-.2f);
    darken(p[lt+j]+Y*7*k,67*k,10*k,ff*.24f,-.23f);
   }
  }
  auto sole=[&](int j){V v=mix(p[la+j],p[lt+j],.6f);v.y=max(p[la+j].y+44*k*lowerLens(f),p[lt+j].y+6*k*lowerLens(f));return v;};
  for(int j=0;j<2;j++){
   V pt=sole(j);float m=ss(145,-20,(sole(1-j).y-pt.y)/k);float a=run*m;
   float slope=f<170?-.08f:f<257?-.2f:f<318?-.02f:f<390?.1f:-.105f;
   darken(pt,153*k,39*k,a*.165f,slope);
   darken(pt,54*k,10.5f*k,a*.33f,slope);
   if(f>=282&&f<=306){
    float t=ss(281,285,f)*ss(307,303,f);
    darken(pt+V{2*k,0},71*k,21*k,.212f*a*t,.01f);
    darken(pt,45*k,5.68f*k,.314f*a*t,.03f);
   }
   if(f>=318&&f<335){
    float t=ss(318,321,f)*ss(335,332,f);
    V heel=mix(p[la+j],p[lt+j],.23f);
    heel.y=pt.y+.8f;
    darken(heel+X*5*k,77*k,8.8f*k,.325f*t,.1f);
    darken(pt+X*6*k,42*k,4.3f*k,.39f*t,.105f);
   }
   V contact=p[lh+j];contact.y+=6*k;
   float hs=f>209&&f<256?-.4f:f>398?.015f:slope;
   darken(contact,62*k,14*k,.225f*pp,hs);darken(contact,31*k,5.45f*k,.297f*pp,hs);
  }
 }
 Q linear(float x,float y)const{
  x=min(w-1.001f,max(0.f,x));y=min(h-1.001f,max(0.f,y));int i=int(x),j=int(y);
  float a=x-i,b=y-j;auto p=layer.data()+j*w+i;
  return lerp(lerp(p[0],p[1],a),lerp(p[w],p[w+1],a),b);
 }
 // Project soft, unequal penumbrae from the head onto the neck and
 // from the fingers onto cotton. A window and the pale courtyard provide
 // two directions of light. Depth gates keep the shadow on the receiver.
 float coverage(const Bytes& plane,int x,int y,float radius,float dx,float dy)const{
   if(plane.empty())return 0;
   float light=0;
   for(int j=0;j<13;j++){
     constexpr float a[]={0,.23f,-.54f,.37f,-.095f,.77f,-.85f,.09f,-.38f,.86f,-.89f,.44f,-.25f};
     constexpr float b[]={0,-.28f,.05f,.42f,.62f,-.07f,-.29f,-.81f,-.61f,.47f,.41f,-.8f,.93f};
     int i=x+int(std::round(dx+radius*a[j])),r=y+int(std::round(dy+radius*b[j]));
     if(i>=0&&i<w&&r>=0&&r<h)light+=plane[(i+r*w)*4+3]*(1.f/(255.f*13));
   }
   return light;
 }
 void contactLight(int f, const Pose &actor,Box box){
   if(f<0||f>553||!actor.p[23].y)return;
   auto &portrait=(f>=516?stagePortrait:headModel).data;
   float k=std::clamp(actor.p[23].x,.1f,1.35f)*s;
   bool fingers=f<=106||f>=521;
   bool portraitSet=f<107||f>=516;
   V loc=actor.p[head]*s;
   for(int y=box.t;y<box.b;y++)for(int x=box.l;x<box.r;x++){
     int i=x+y*w;if(!ids[i])continue;
     auto& q=layer[i];if(q.w<.07f)continue;
     float weight=0;
     if(ids[i]<=3&&ids[i]>1&&abs(x-loc.x)<163*k&&y>=loc.y-17*k&&y<=loc.y+192*k){
       float shade=coverage(portrait,x,y,12.8f*k,(f>515?-3.7f:4.8f)*k,-10.8f*k);
       float near=coverage(portrait,x,y,6.2f*k,(f>515?-1.2f:2.1f)*k,-3.8f*k);
       float mask=portraitSet?1.f:1.f-portrait[i*4+3]*(1.f/255.f);
       float shadeFactor=(ids[i]==3 && q.x>q.z+10 && portraitSet)?.58f:1.f;
       weight+=(.074f*shade+.04f*near)*mask*shadeFactor;
     }
     if(fingers&&(ids[i]==1||ids[i]==2||ids[i]==3)&&fingerModel.data.size()>4*i+3){
       bool close=false;
       for(int v=0;v<2;++v){V t=actor.p[lw+v]*s;close|=(abs(x-t.x)<182*k+8*s&&abs(y-t.y)<175*k+8*s);}
       if(close){
         float d=(f<107?.63f:.89f),up=coverage(fingerModel.data,x,y,15*k,6*k,-12*k);
         float edge=coverage(fingerModel.data,x,y,5*k,1.8f*k,-3.5f*k);
         weight+=d*(.162f*up+.11f*edge);
       }
     }
     q.x*=1-weight*.94f;q.y*=1-weight;q.z*=1-weight*1.016f;
   }
 }
 void expose(int f,Box box){
  Speed flow(motion,f,w,h);
  int skirt=(f>=87&&f<520)?int(w*.028f+3):int(w*.009f+3);
  if(f>=116&&f<=124)skirt=int(w*.056f+12);
  box.extend(skirt,w,h);
  // Screen radius follows acquisition resolution. Composite in premultiplied colour.
  float sigma=max(.387f,s*(f<87?.511f:f>515?.47f:.71f));
  if(f>=345&&f<465)sigma=max(.423f,s*ramp(f,{{345,.83f},{388,.71f},{403,.72f},{420,1.08f},{430,1.23f},{443,1.34f},{452,1.06f},{464,1.18f}}));
  if(f>=257&&f<335)sigma=max(.47f,s*ramp(f,{{257,.74f},{277,.86f},{291,.99f},{307,.77f},{327,1.01f},{334,1.04f}}));
  if(f>=465&&f<484)sigma=max(.49f,s*ramp(f,{{465,.579f},{469,.71f},{475,.84f},{483,1.65f}}));
  if(f>=215&&f<257)sigma=max(.45f,s*1.02f);
  if(f>=116&&f<=125)sigma=s*ramp(f,{{116,5.1f},{119,6.2f},{121,6.5f},{123,4.75f},{125,1.08f}});
  if(f>414 && f<459)sigma+=s*ss(414,424,f)*ss(459,448,f)*(.16f+.26f*ss(436,442,f)*ss(452,448,f));
#ifdef PK_DIRECTOR
  // Keep the spatial frequencies of the sewn grid as it passes the glass.
  if(f>=107 && edit.active())sigma*=1.f-(f<257?.36f:.48f)*edit.clarity(f);
#endif
  int sz=min(23,int(ceilf(2.22f*sigma)));
  float fil[24];float total=0;for(int i=0;i<=sz;i++){fil[i]=expf(-.5f*sq(i/sigma));total+=(i?2:1)*fil[i];}
  for(int i=0;i<=sz;i++)fil[i]/=total;
  for(int y=box.t;y<box.b;y++)for(int x=box.l;x<box.r;x++){
   int j=y*w+x;V v=flow.at(x,y);
#ifdef PK_DIRECTOR
   if(f>=107 && edit.active())v=v*(1.f-(f<257?.53f:f<335?.84f:.62f)*edit.clarity(f));
#endif
   int steps=std::clamp(int(ceilf(v.len()*.72f)),1,37);
   if(steps==1){opt[j]=layer[j];continue;}
   Q q{};float a=1.f/steps;
   for(int i=0;i<steps;i++){float t=(i+.5f)*a-.5f;q+=linear(x+v.x*t,y+v.y*t);}
   opt[j]=q*a;
  }
  for(int y=box.t;y<box.b;y++)for(int x=box.l;x<box.r;x++){
   int i=y*w+x;Q q=opt[i]*fil[0];
   for(int j=1;j<=sz;++j)q+=(opt[i-min(x-box.l,j)]+opt[i+min(box.r-x-1,j)])*fil[j];
   layer[i]=q;
  }
  for(int y=box.t;y<box.b;y++)for(int x=box.l;x<box.r;x++){
   int i=y*w+x;Q q=layer[i]*fil[0];
   for(int j=1;j<=sz;++j)q+=(layer[i-min(y-box.t,j)*w]+layer[i+min(box.b-y-1,j)*w])*fil[j];
   opt[i]=q;
  }
  // The occipital shell overlaps the upper neck. Locate its actual
  // projected underside after both cameras have integrated the shutter.
  // Feather only where the two skin surfaces meet. In a three-quarter
  // view the chin itself must stay crisp against the air and the collar.
  vector<float> jaw(w,-1e6f);
  float mm=1, eyeLine=-1e6f, centre=0;
  bool seated=f<96||f>=516;
  if(seated){
   auto& portrait=(f>=516?stagePortrait:headModel).data;
   neckAct::performance::Pose view(f);
   mm=view.scale*s;eyeLine=view.y*s;centre=view.x*s;
   for(int x=max(box.l,int(centre-85*mm));x<min(box.r,int(centre+85*mm)+1);x++){
    int a=max(box.t,int(eyeLine+30*mm));
    int b=min(box.b-1,int(eyeLine+145*mm));
    for(int y=b;y>a;y--){
     int i=y*w+x;
     int v=portrait[i*4+3];
     if(v>=128){
      int t=(y<h-1)?portrait[(i+w)*4+3]:0;
      jaw[x]=y+sat((v-127.5f)/max(1.f,float(v-t)));
      break;
     }
    }
   }
  }
  // For separate hand and face cameras, respect their independently integrated shutters.
  for(int y=box.t;y<box.b;y++)for(int x=box.l;x<box.r;x++){
   int i=y*w+x;Q q=opt[i];
   if(f<107||f>=516){
     Q head=sample(&(f<107?headModel:stagePortrait).data[4*i]);
     if(seated&&ids[i]==3&&head.w>.002f&&q.w>.94f&&q.x>q.z+9.f&&y>eyeLine+44*mm){
       float d=(jaw[x]-y)/mm;
       float patch=ss(15.5f,-.6f,d)*ss(79.f,54.f,abs((x-centre)/mm))*ss(44,73,(y-eyeLine)/mm);
       // Across the join the balance of key and skylight changes smoothly.
       // Preserve a soft shadow where the jaw turns away from the key.
       // Ease the weight at the lateral edge of the underlying throat.
       // Without this the skin ID switches abruptly as he turns in profile.
       float coverage=1.f;
       if(patch>.001f){
        int reach=max(2,int(mm*5.1f)),left=0,right=0;
        while(left<reach && x-left>0 && ids[i-left]==3)++left;
        while(right<reach && x+right<w && ids[i+right]==3)++right;
        coverage=ss(.02f,1.f,float(min(left,right))/reach);
       }
       head*=1-.828f*patch*coverage;
     }
     q=over(q,head);
   }
   if(f<107||f>=521)q=over(q,sample(&fingerModel.data[4*i]));
#ifdef PK_DIRECTOR
   // Hands and portrait for this shot have shutters of their own.
   if(f<107)edit.shade(x,y,q);
#endif
   if(!cover.data.empty())q*=1.f-cover.data[i]*(1.f/255.f);
   Byte* bg=&set.data[3*i];
   Q a=over(rgb(bg[0],bg[1],bg[2]),q);
   for(int c=0;c<3;c++)bg[c]=U(a[c]);
  }
 }
 void print(int f){
  Pose pose=motion.M[f];
  if(pose.live()){
   Raster r(w,h);ids.assign(N,0);r.ids=ids.data();
   Body wardrobe(r,pose,f);wardrobe.render();r.rgba(body,pose.size(),.64f);
  }
  set.read(f);cover.read(f);headModel.read(f);fingerModel.read(f);stagePortrait.read(f);
  Box box;
#ifdef PK_DIRECTOR
  edit.set(f,w,h,set.data.data(),(pose[ls]+pose[rs]+pose[lhip]+pose[rhip])*.25f);
  edit.light(f,w,h);
#endif
  if(pose.live()){
   Reflection::bounce(f,pose,w,h,set.data.data());
   footlights(f,pose);
   bool behind=(f>=120&&f<=191)||(f>=212&&f<=238);
   for(int i=0;i<N;i++){
    auto p=&body[4*i],headpix=&(f>=516?stagePortrait:headModel).data[4*i];
    auto finger=fingerModel.data.empty()?nullptr:&fingerModel.data[4*i];
    bool face=headpix[3]!=0;
    if(!p[3]&&!face&&!(finger&&finger[3])){layer[i]={};continue;}
    int x=i%w,y=i/w;box.point(x,y);
    Q b=sample(p);
    if(f>=237&&f<=256&&ids[i]==1){
     // The near riser hides only the hanging lower body. Hands are on the cap.
     float edge=ramp(f,{{237,887},{242,884},{247,887},{249,891},{251,896},{253,904},{255,913},{256,917}});
     b*=1-ss(-.45f,.65f,(x+.63f*y)/s-edge)*ss(236,239,f);
    }
    if(f>=107&&f<516&&face){
     bool frontArm=ids[i]>=4&&((f>=257&&f<=261)||(f>=305&&f<=316)||(f>=390&&f<=395)||(f>=454&&f<=464));
     Q h=sample(headpix);
     if(f>=117&&f<=120)h*=0.f;
     b=(behind||frontArm)?over(h,b):over(b,h);
    }
    layer[i]=b;
   }
   if(box.r>box.l){
     contactLight(f,pose,box);
#ifdef PK_DIRECTOR
     if(f>=107 && edit.active()){
        for(int y=box.t;y<box.b;y++)for(int x=box.l;x<box.r;x++)
          edit.shade(x,y,layer[y*w+x]);
     }
#endif
     expose(f,box);
   }
  }
  // A small luminance-only grain floor avoids synthetic gradient banding.
  float amplitude=w<=1600?.92f:1.40f;
  for(int i=0;i<N;i++){
   unsigned hsh=hash(unsigned(i)+133167491u*unsigned(f+5));
   float noise=((int(hsh&255)+int((hsh>>8)&255))-255)*amplitude/186.f;
   auto b=&set.data[3*i];auto px=&out[3*i];
   for(int c=0;c<3;c++)px[c]=U(b[c]+noise);
  }
  if(fwrite(out.data(),1,out.size(),stdout)!=out.size())exit(7);
 }
};
}
int main(int argc,char**argv){
 if(argc!=5){std::cerr<<"bin/print WIDTH HEIGHT FIRST COUNT\n";return 2;}
 int w=atoi(argv[1]),h=atoi(argv[2]),f=atoi(argv[3]),n=atoi(argv[4]);
 if(w<32||w>7680||w*9!=h*16||n<=0||f<0||f+n>554||camera::shot(f)!=camera::shot(f+n-1))return 2;
 camera::Camera cam(w,h);cam.begin(f,n);for(int i=f;i<f+n;i++)cam.print(i);
}

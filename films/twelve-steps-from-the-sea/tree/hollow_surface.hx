#pragma once
#define HOLLOW_SURFACE 1

// Materials for the hand and the wet leaf litter. The two texture coordinates
// on a finger are distances in millimetres along the digit and around the nail.
// Neither the weave nor marks on the skin are projected from the camera.
namespace Recess {
constexpr int digitId=7300, palmId=7305, cuffId=7310, leafId=7500, ribId=7800, dirtId=7900;
inline float g(float x){return expf(-x*x);}
inline float disk(float x,float y){return expf(-x*x-y*y);}
// A waterline slopes towards the exit. At the right corner the fine
// mud has built up around a root. The centre channel is washed lower.
inline float siltHeight(float x,float dist){
 float wash=1.35f*fb(.067f*x,.11f*dist,3)+.61f*N(.64f*x,dist*.71f);
 float bank=5.38f+4.9f*g((x+36.f-.47f*dist)/16.2f)+7.9f*g((x-55.f+.51f*dist)/16.f)
            +3.47f*g((x-13.f+.21f*dist)/10.6f)+2.4f*g((x+64.f+.29f*dist)/9.8f);
 float foot=ss(34.f+3.74f*N(x*.16f,52.f),-4,dist);
 return -1.7f+.052f*dist+wash+bank*foot;
}
inline float oval(float a,float b,float r){
 return min(0.f,max(a,b)+r)+P{max(0.f,a+r),max(0.f,b+r)}.len()-r;
}
struct Nail {
 float s,q,sd,plate,clipped,side;
 Nail(float along,float across,int digit){
  float k=digit==4?1.16f:digit==3?.771f:digit==2?1.018f:digit==1?1.032f:.962f;
  s=along/k;
  q=(across+.028f*(s-4.7f)+.082f*sinf(.74f*s+.71f*digit))/k;
  float tooth=.076f*N(q*.93f+digit,s*1.26f)+.037f*N(q*3.f,s*2.2f+digit);
  float end=1.86f+.062f*sq(q)+.038f*q+tooth+.18f*g((q+2.14f-.43f*digit)/.38f);
  float root=12.94f-.061f*sq(q)+.031f*q+.047f*N(1.31f*q,11.f*digit);
  float half=4.68f+.166f*g((s-7)/3.1f)-.29f*ss(8.9f,13.1f,s)-.37f*ss(4.3f,2.f,s);
  sd=oval(max(end-s,s-root),abs(q)-half,mix(1.21f,1.82f,ss(7.f,11.f,s)))+.41f*tooth;
  plate=ss(.187f,-.239f,sd);
  clipped=ss(.18f,-.19f,s-2.76f-.059f*sq(q)-.038f*q-.071f*N(1.78f*q,2.7f*s));
  side=ss(2.f,5.38f,s);
 }
};
inline float wrinkles(float s,float q,float joint,float hash,float scale){
 float b=s-joint;if(abs(b)>5.84f)return 0;
 float d=.028f*sq(q)+.21f*sinf(q*.61f+hash)+.114f*N(.68f*q,hash)+.067f*N(q*2,hash);
 float a=b+d+.101f*q;
 float r=.65f*g((a+.96f)/(.126f*scale))*g((q-2.33f)/3.1f)+.52f*g((a-1.73f-.18f*q)/(.111f*scale))*g((q+1.1f)/4.2f);
 r+=.85f*g((a+.21f-.021f*sq(q))/.186f)*g((q+.5f)/5.87f);
 r+=.54f*g((a-1.7f+.46f*q)/.102f)*g((q-6.7f)/2.85f);
 return r*(.69f+.32f*N(.61f*q+.1f*s,hash));
}
inline V skin(const Mat&m,P uv,V n,V eye,V key,float ao,float direct){
 int i=int(m.id)-digitId;
 float s=uv.x,q=uv.y;
 bool palm=i==5;
 float seed=13.17f*i;
 float coarse=fb(s*.097f+seed,q*.129f,3),red=N(s*.356f+seed,q*.314f);
 float papilla=N(4.8f*s+seed,4.1f*q)+.53f*N(8.34f*s,q*8.51f);
 float crepe=N(.79f*s+.19f*q,q*.57f+seed)+.46f*N(s*1.81f,q*1.79f+seed);
 float line=N(.63f*s+.28f*q+.086f*crepe,.483f*q-.16f*s+seed);
 float fine=ss(.18f,.02f,abs(line))*(.54f+.37f*N(.35f*s,.27f*q+seed));
 float lentigo=ss(.47f,.76f,N(.56f*s+.28f*crepe,.611f*q+seed)+.21f*coarse+.099f*papilla)*ss(-.36f,.42f,coarse);
 float veinAxis=q-3.7f*sinf(s*.089f+seed)-2.74f*N(.083f*s,seed);
 float vein=(palm?g((veinAxis+16)/1.47f)+g((veinAxis-6)/1.56f):.49f*g((veinAxis-5.87f)/.86f))*ss(16,39,s);
 if(palm){
  float fork=veinAxis-6.f+.56f*(s-44.f)-.74f*sinf(.137f*s);
  vein+=.71f*g(fork/1.08f)*ss(43,54,s)*ss(84,68,s);
 }
 // Isolated lentigines under a thin, blotchy epidermis. The irregular
 // boundaries stay fixed relative to the same metacarpal as the hand flexes.
 float spots=0;
 auto spot=[&](float x,float y,float r,float aspect,float angle){
  float a=(s-x)*cosf(angle)+(q-y)*sinf(angle);
  float b=(q-y)*cosf(angle)-(s-x)*sinf(angle);
  float t=P{a/r,b/(r*aspect)}.len()+.137f*papilla+.105f*crepe;
  spots+=ss(1.32f,.56f,t);
 };
 if(palm){
  spot(44.8f,13.7f,2.16f,.79f,.68f);
  spot(58.3f,-13.2f,2.71f,.68f,-.24f);
  spot(37.2f,9.4f,.98f,.82f,.4f);
  spot(20.47f,-5.86f,2.3f,.74f,1.05f);
  spot(25.2f,-3.54f,1.13f,.81f,.7f);
  spot(17.72f,17.13f,1.84f,.67f,-.81f);
  spot(60.74f,8.35f,1.94f,.8f,.21f);
 }else{
  spot(31.3f+6.9f*sinf(seed+3.23f),2.1f+3.3f*cosf(seed+1.4f),1.46f+.36f*sinf(seed),.72f,.53f);
  spot(55.6f+4.6f*cosf(seed),4.68f*sinf(seed),.87f,.91f,.63f);
 }
 float bend=palm?0:wrinkles(s,q,m.a.y,seed+5,1)+wrinkles(s,q,m.a.z,seed+11,1.23f);
 float warm=palm?.29f:1.f-ss(4.1f,14.f,s)+.68f*g((s-m.a.y)/3.9f)+.64f*g((s-m.a.z)/4.11f);
 V base=mix(rgb(0xc09a85),rgb(0xa06454),sat(.097f+.33f*warm+.109f*red-.116f*coarse));
 base=mix(base,rgb(0x73452e),.205f*lentigo+.274f*spots);
 base=mix(base,rgb(0x646f64),.227f*vein);
 base*=.97f+.054f*papilla+.063f*coarse+.051f*crepe-.142f*fine-.264f*bend;
 float plate=0,stria=0,tip=0;
 if(!palm){
  Nail nail(s,q,i);
  tip=g((s-3.f)/6.13f);
  plate=nail.plate;stria=N(.174f*s,nail.q*4.71f+seed)+.34f*N(.6f*s,nail.q*8.17f);
  float lunula=ss(.72f,-.68f,P{(nail.s-14.3f)*1.56f,nail.q+.52f}.len()-3.93f);
  V bed=mix(rgb(0xae7b72),rgb(0x935d55),sat(.16f+.12f*red+.21f*ss(-1.7f,.1f,nail.sd)));
  bed=mix(bed,rgb(0xecd0af),.26f*lunula+.08f*m.a.x*tip);
  bed=mix(bed,rgb(0xdbc8a6),.64f*nail.clipped);
  bed*=1+.066f*stria+.023f*papilla;
  float fold=g((nail.sd-.13f)/.19f)*(.68f+.32f*N(s*1.22f,q*.81f));
  float touch=m.a.x*ss(10.f,2.f,s)*(.36f+.64f*ss(3.f,8.f,abs(q)));
  base=mix(base,rgb(0xefceb0),.22f*touch);
  base=mix(base,bed,plate)*(1-.151f*fold);
  plate*=ss(.02f,-.61f,nail.sd);
 }
 float upper=ss(-.57f,1.09f,n.y-.117f*n.x);
 float keyLight=ss(-.41f,.99f,dot(n,key));
 float skyOcclusion=.26f+.74f*ao;
 V diffuse=mix(V{.158f,.159f,.152f},V{.593f,.648f,.661f},upper)*skyOcclusion;
 diffuse+=V{.329f,.271f,.207f}*(keyLight*(.23f+.77f*direct)*(.49f+.51f*ao));
 diffuse+=V{.021f,.043f,.045f}*ss(.1f,-.71f,n.y);
 float rim=sq(1-sat(dot(n,eye)));
 V sheen=reflect(-eye,n);
 float skyshine=disk((sheen.x+.16f)/.36f,(sheen.z+.23f)/.41f)*ss(.09f,.79f,sheen.y);
 float wet=sq(p8(sat(dot(n,unit(key+eye)))));
 V col=base*diffuse;
 col+=V{.8f,.9f,1.f}*((.016f+.106f*plate+.011f*plate*stria)*skyshine+(.021f+.058f*plate)*wet*direct)*(.34f+.66f*ao);
 col+=V{.051f,.019f,.011f}*tip*(.41f+.65f*rim)*(1-.77f*plate)*(.4f+.6f*ao);
 return col;
}
inline V leaves(const Mat&m,P uv,V n,V eye,V key,float ao,float direct){
 const bool rib=m.id>=ribId;
 float u=uv.x,q=uv.y,seed=m.id-(rib?ribId:leafId),a=abs(q);
 float grain=N(u*121.f+seed,q*48.f+seed),meat=N(u*26+seed*1.32f,q*15.6f-11.f);
 float bleach=fb(4.39f*u+seed,3.52f*q-seed,4);
 float border=ss(.65f,.98f,a+.143f*meat);
 float islands=ss(.16f,.67f,meat*.62f+grain*.29f+bleach*.41f+.131f*border);
 float mold=ss(.31f,.78f,bleach+.36f*meat+.13f*grain-.17f*a);
 float split=ss(.36f,.77f,-bleach+.26f*meat+.19f*grain);
 float ribcurve=frac(u*10.1f-a*(1.28f+.28f*u)-.146f*q*q+.24f*sinf(u*8.22f+seed)+.031f*meat);
 float vein=ss(.12f,.006f,min(ribcurve,1-ribcurve))*ss(.99f,.54f,a);
 float web=ss(.115f,.018f,abs(N(45*u+2*q,23*q+seed)))*(.52f+.42f*meat);
 V base=m.a*(.872f+.123f*grain+.161f*bleach+.122f*meat);
 base=mix(base,V{.322f,.292f,.217f}*(.82f+.28f*bleach),.163f);
 base=mix(base,rgb(0x211915),sat(.84f*islands+.5f*split+.32f*border));
 base=mix(base,rgb(0x897752),sat(.32f*mold+.079f*web+.161f*vein));
 base*=1+.18f*g(q/.041f)+.13f*vein-.08f*border;
 if(rib)base=m.a*(.81f+.121f*grain+.155f*meat);
 float wet=ss(-.56f,.17f,.44f*meat-.18f*bleach+.84f*N(5.27f*u+seed,2.86f*q+14.f));
 float tide=N(u*8.53f+seed,.68f*sin(8.17f*u+seed)+3.01f*q)+.284f*grain;
 base=mix(base,rgb(0x211b12),(.42f+.18f*wet)*ss(.01f,.68f,tide));
 base*=1.f-.168f*wet;
 float lit=ss(-.23f,.91f,dot(n,key));
 float high=ss(-.6f,.99f,n.y);
 V light=mix(V{.16f,.195f,.206f},V{.385f,.465f,.498f},high)*(.23f+.77f*ao);
 light+=V{.44f,.394f,.337f}*(lit*(.19f+.81f*direct)*(.385f+.615f*ao));
 float wax=sq(p8(sat(dot(n,unit(eye+key)))));
 float glint=p8(sat(dot(n,unit(eye+V{-.38f,.89f,.37f}))));
 V col=base*light;
 col+=V{.124f,.147f,.159f}*(.19f+.81f*wet)*(wax*(.16f+.84f*direct)+.354f*glint)*ao;
 col+=V{.041f,.023f,.014f}*sq(1-sat(dot(n,eye)))*direct;
 return col;
}
}
inline bool hollowSurface(Mat m,P uv,V p,V n,V vd,V key,float ao,float direct,V&col){
 using namespace Recess;
 if(m.id<digitId||m.id>=dirtId+300)return false;
 if(m.k==SKIN){
  col=skin(m,uv,n,vd,key,ao,direct); return true;
 }
 if(m.k==LEAF){
  col=leaves(m,uv,n,vd,key,ao,direct);return true;
 }
 if(m.k==GRANITE){
  float crumb=.237f*N(uv.x*8.2f+m.id,uv.y*9.6f)+.14f*N(uv.x*27.6f,uv.y*24.4f);
  float turf=fb(p*369.f,3);
  crumb+=.19f*turf+.11f*N(p*2882.f);
  col=m.a*(.88f+crumb)*(.21f+.79f*ao)*
      (V{.21f,.234f,.241f}+V{.571f,.519f,.46f}*((.28f+.72f*direct)*ss(-.56f,.87f,dot(n,key))));
  float gloss=sq(p8(sat(dot(n,unit(vd+key)))))*ss(.23f,.63f,turf+.53f*crumb);
  col+=V{.127f,.147f,.166f}*(gloss*ao*direct);
  return true;
 }
 if(m.k==COAT||m.k==CLOTH){
  float u=uv.x,v=uv.y;
  float warp=.66f*N(u*1.93f,v*.69f)+.34f*N(u*4.17f,v*1.86f);
  float nap=.58f*N(u*.62f,v*.76f)+.42f*N(u*2.16f,v*3.41f);
  float fade=ss(10,0,v);
  V base=m.a*(.98f+.134f*warp+.12f*nap+.083f*fade);
  float keyside=ss(-.27f,.93f,dot(n,key)),sky=ss(-.69f,.92f,n.y);
  V illum=mix(V{.181f,.211f,.217f},V{.557f,.657f,.705f},sky)*(.33f+.67f*ao);
  illum+=V{.52f,.48f,.401f}*(keyside*(.25f+.75f*direct)*(.51f+.49f*ao));
  col=base*illum+V{.096f,.113f,.107f}*sq(1-sat(dot(n,vd)))*(.52f+.26f*nap+.17f*warp)*ao;
  return true;
 }
 return false;
}

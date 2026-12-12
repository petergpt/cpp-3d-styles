#include "banyan.hx"
#include "city.hx"
#include "people.hx"
#include "lacquer.hx"
#include "lighting.hx"
#include <memory>
#include <chrono>
using Clock=std::chrono::steady_clock;
struct Plate {
 int w,h;vector<V> rgb;vector<float> depth;
 Plate(int w,int h):w(w),h(h),rgb(w*h),depth(w*h){}
 V read(int x,int y)const{return rgb[std::clamp(x,0,w-1)+std::clamp(y,0,h-1)*w];}
 V sample(float x,float y)const{int i=floorf(x),j=floorf(y);return mix(mix(read(i,j),read(i+1,j),x-i),mix(read(i,j+1),read(i+1,j+1),x-i),y-j);}
};
Camera frameCam(View v,int w,int h,float t);
// Evaluate camera motion during a finite shutter exposure. Changes in
// position, direction and focal length all contribute to the displacement.
Camera shutterCamera(Camera cam,float t,float dt){
 Camera a=frameCam(FIND,cam.w,cam.h,t),b=frameCam(FIND,cam.w,cam.h,t+dt);
 cam.e+=b.e-a.e;
 cam.f=unit(cam.f+b.f-a.f);
 cam.r=unit(cross(Y,cam.f));cam.u=unit(cross(cam.f,cam.r));
 cam.fl*=b.fl/a.fl;
 return cam;
}
struct Scene {
 Geometry g,actor;View shot;bool past,wide,macro;int base=0;
 std::unique_ptr<Shadows> lights;
 Scene(View s,int W):shot(s),past(s==MEM),wide(s==FIND),macro(s==HOLLOW){
  g.faces.reserve(670000);
  Garden garden(g,past,wide);
  garden.sidewalk();garden.banyan();
  // Raise the sag of the outermost limbs by a few inches above the path.
  for(auto& tri:g.faces)if(tri.m.k==LEAF||tri.m.k==WOOD||tri.m.k==ROOT){
   for(auto*v:{&tri.a,&tri.b,&tri.c}){
    V q=v->p;
    // Guide the wall roots along the old mortar joint. The ends turn back
    // into the joint before reaching the stones used for the last two steps.
    if(tri.m.k==ROOT&&q.y<.66f&&q.z<-.11f){
     float path=ss(-.93f,-.52f,q.x)*ss(.66f,.11f,q.y);
     float intrusion=max(0.f,-.17f-q.z);
     v->p.z+=path*intrusion*.86f;
     v->p.x-=path*intrusion*.32f;
    }
    float open=ss(1.35f,.589f,abs(q.x+.345f))*ss(3.931f,.81f,q.z)*ss(1.117f,1.673f,q.y)*ss(3.41f,2.17f,q.y);
    v->p.y+=.721f*open;
    float offshoot=ss(1.41f,.71f,abs(q.x+.148f))*ss(.454f,-.561f,q.z)*ss(1.136f,1.58f,q.y);
    v->p.y+=max(0.f,2.486f-v->p.y)*.941f*offshoot;
   }
  }
  City{g,wide}.make();
  People::Pace origin(0);
  // The brass strip from the insert is already four full paces behind
  // the last near heel. It remains set into the paving as the camera goes by.
  g.rect(origin.at+origin.z*(-2.491f)+Y*.0008f,origin.x*.83f,origin.z*.0082f,{ROAD,0x9c7741,78});
  base=g.faces.size();auto start=Clock::now();
  V ctr=wide?V{-.789f,2.108f,.52f}:V{-.418f,1.404f,.419f};
  V source=past?Harbour::sun:unit(V{.58f,.85f,.283f});
  if(macro){ctr={0,.046f,.002f};source=unit(V{.43f,.71f,-.579f});}
  lights.reset(new Shadows(g,macro?1436:wide?1596:1492,ctr,macro?.375f:wide?15.f:9.f,source,macro?10:7));
  fprintf(stderr,"ready %d, %d triangles, shadows %.2fs\n",int(s),base,std::chrono::duration<float>(Clock::now()-start).count());
 }
 void animate(float t,float secs){
  g.faces.resize(base);
  actor.faces.clear();
  People people{actor,secs};
  people.walk(t*173.f);
  City{g,wide}.traffic(secs);
 }
 Plate render(Camera cam,float t,float sec);
};
#include "lens.hx"
#include "glaze.hx"
Plate Scene::render(Camera cam,float t,float sec){
 int outW=cam.w,outH=cam.h;
 float factor=cam.w>4100?1.f:cam.w>1300?1.5f:2.f;
 Camera baseCam=cam;cam.w=roundf(factor*cam.w);cam.h=roundf(factor*cam.h);cam.fl*=factor;
 int W=cam.w,H=cam.h;Plate out(W,H);
 animate(t,sec);
 Visible vis(cam);vis.draw(g,sec);Light light(shot,*lights,cam,sec);
 People::Pace pace(t*173.f);
 Shadows self(actor,368,pace.root+Y*1.041f,2.59f,lights->key,6);
 light.self=&self;
 Bay sky(cam,sec);
 for(int y=0,i=0;y<H;y++)for(int x=0;x<W;x++,i++){
  FaceRef ref=vis.hits[i];V dir=cam.ray(x+.5f,y+.5f);
  if(ref.k<0){
   if(past){
    if(dir.y/dir.z<-.0084f){
     out.rgb[i]=sky.water(x,dir,cam.e);out.depth[i]=-dir.y/(1.34f+cam.e.y);
    }else{out.rgb[i]=sky.sky(x,dir);out.depth[i]=.00033f;}
   }else{out.rgb[i]=mix(rgb(0x839797),rgb(0xb5bcc0),ss(.04f,.44f,dir.y));out.depth[i]=0;}
  }else{
   auto&tri=g.faces[ref.k];float d=1/ref.inv;V p=cam.e+dir*d;
   float u=ref.u*d,v=ref.v*d,w=1-u-v;
   V n=unit(tri.a.n*w+tri.b.n*u+tri.c.n*v);
   P uv=tri.a.uv*w+tri.b.uv*u+tri.c.uv*v;
   out.rgb[i]=light.shade(tri,p,n,uv,dir,d);out.depth[i]=ref.inv;
  }
 }
 WalkHair fibres(cam,pace);
 if(!past&&!macro)wet(out,cam,vis,g,sec,actor,light,pace,fibres);
 exposePerson(out,cam,actor,light,pace,t,fibres);
 Plate reduced(outW,outH);
 for(int y=0,k=0;y<outH;y++)for(int x=0;x<outW;x++,k++){
  int i=int(x*factor),j=int(y*factor),q=i+j*W;
  float wx=(factor==2?.5f:((x&1)?.6666667f:.3333333f)),wy=(factor==2?.5f:((y&1)?.6666667f:.3333333f));
  if(factor==1||q+W+1>=W*H){reduced.rgb[k]=out.rgb[q];reduced.depth[k]=out.depth[q];continue;}
  reduced.rgb[k]=mix(mix(out.rgb[q],out.rgb[q+1],wx),mix(out.rgb[q+W],out.rgb[q+1+W],wx),wy);
  reduced.depth[k]=max(max(out.depth[q],out.depth[q+1]),max(out.depth[q+W],out.depth[q+1+W]));
 }
 defocus(reduced,baseCam);
 return reduced;
}
Camera frameCam(View v,int w,int h,float t){
 if(v==FIND){
  float u=.675f*t+.325f*s(t);
  V eye=mix(V{-6.231f,1.231f,-10.683f},V{.919f,1.441f,-10.646f},u);eye.z-=1.224f*sinf(u*PI);
  V aim=mix(V{-.381f,1.576f,.018f},V{-.971f,1.904f,.461f},u);
  People::Pace pace(t*173.f);
  V subject=pace.at+pace.z*(pace.progress+.119f)+Y*1.16f;
  float focus=mix((aim-eye).len(),dot(subject-eye,unit(aim-eye)),.76f-.24f*ss(.68f,1,t));
  return {w,h,eye,aim,54.15f-1.837f*u,focus,7.62f};
 }
 return {w,h,{0,0,-1},{0,0,0},61.2f};
}
int main(int argc,char**argv){
 if(argc!=7)return 2;
 string name=argv[1];int w=atoi(argv[2]),h=atoi(argv[3]),total=atoi(argv[4]),first=atoi(argv[5]),count=atoi(argv[6]);
 if(name!="find")return 2;
 Scene scene(FIND,w);
 for(int i=first;i<first+count;i++){
  auto start=Clock::now();
  float t=i/float(max(1,total-1)),sec=7.25f*t;
  Camera c=frameCam(FIND,w,h,t);
  Plate out=scene.render(c,t,sec);
  atmosphere(out,c,FIND,sec,0);
  vector<uint8_t> bytes(w*h*3);
  for(int k=0;k<w*h;k++){
   V r=out.rgb[k];
   auto gain=[&](float x){x=x<.797f?x:.797f+.218f*(1-1/(1+(x-.797f)/.218f));return uint8_t(sat(x)*255+.5f);};
   bytes[k*3]=gain(r.x);bytes[k*3+1]=gain(r.y);bytes[k*3+2]=gain(r.z);
  }
  if(fwrite(bytes.data(),1,bytes.size(),stdout)!=bytes.size())return 3;
  if(count<9||i%24==0)fprintf(stderr,"%d / %d %.3fs\n",i+1,total,std::chrono::duration<float>(Clock::now()-start).count());
 }
}

#include "banyan.hx"
#include "city.hx"
#include "people.hx"
#include "hollow.hx"
#include "lighting.hx"
#include <memory>
#include <chrono>
#include "rail.hx"
#include "silver.hx"
#include "treasure.hx"
using Clock=std::chrono::steady_clock;
struct Plate {
 int w,h;vector<V> rgb;vector<float> depth;
 Plate(int w,int h):w(w),h(h),rgb(w*h),depth(w*h){}
 V read(int x,int y)const{return rgb[std::clamp(x,0,w-1)+std::clamp(y,0,h-1)*w];}
 V sample(float x,float y)const{int i=floorf(x),j=floorf(y);return mix(mix(read(i,j),read(i+1,j),x-i),mix(read(i,j+1),read(i+1,j+1),x-i),y-j);}
};
struct Scene {
 Geometry g;View shot;bool past,wide,macro;int base=0,headStart=0,headEnd=0;array<V,5> embrace{};
 std::unique_ptr<Shadows> lights;
 std::unique_ptr<Treasure> relic;
 Scene(View s,int W):shot(s),past(s==MEM),wide(s==FIND),macro(s==HOLLOW){
  g.faces.reserve(670000);
  Garden garden(g,past,wide);
  if(macro){Hollow{g}.make();}else{
   garden.sidewalk();garden.banyan();
   if(!past)City{g,wide}.make();
   else for(int j=0;j<7;j++)g.rect({0,-.006f,-.653f-1.6f*j},X*28.f,Z*.803f,{GRANITE,0x554c47});
  }
  base=g.faces.size();auto start=Clock::now();
  V ctr=wide?V{-.789f,2.108f,.52f}:V{-.418f,1.404f,.419f};
  V source=past?Harbour::sun:unit(V{.58f,.85f,.283f});
  if(macro){ctr={0,.046f,.002f};source=unit(V{.43f,.71f,-.579f});}
  lights.reset(new Shadows(g,macro?1436:wide?1596:1492,ctr,macro?.375f:wide?15.f:9.f,source,macro?10:7));
  fprintf(stderr,"ready %d, %d triangles, shadows %.2fs\n",int(s),base,std::chrono::duration<float>(Clock::now()-start).count());
 }
 void animate(float t,float secs,bool alone){
  g.faces.resize(base);
  if(macro){Hollow{g}.animate(t,secs);return;}
  People people{g,secs};
  if(wide)people.standing({-.149f,-.001f,-.494f},t);
  else if(past){if(alone)people.elder(t,false);else people.family(t);Harbour{g}.fleet(secs);}
  else people.elder(t);
  headStart=people.headStart;headEnd=people.headEnd;embrace=people.embrace;
  if(!past)City{g,wide}.traffic(secs);
 }
 Plate render(Camera cam,float t,float sec,bool alone);
};
#include "lens.hx"
#include "iris.hx"
#include "glaze.hx"
Plate Scene::render(Camera cam,float t,float sec,bool alone){
 int outW=cam.w,outH=cam.h;
 float factor=cam.w>4100?1.f:cam.w>1300?1.5f:2.f;
 Camera baseCam=cam;cam.w=roundf(factor*cam.w);cam.h=roundf(factor*cam.h);cam.fl*=factor;
 int W=cam.w,H=cam.h;Plate out(W,H);
 animate(t,sec,alone);
 bool close=shot==OLD&&sec>-3.42f&&sec<2.563f;
 Visible vis(cam);
 if(close){
  vis.draw(g,sec,0,headStart);vis.draw(g,sec,headEnd);
 }else vis.draw(g,sec);
 Light light(shot,*lights,cam,sec);
 std::unique_ptr<Shadows> contact,grip;
 Held hold(sec);
 bool lap=shot==OLD&&sec<3.92f;
 if(lap){
  if(!relic)relic=std::make_unique<Treasure>();
  relic->draw(vis,hold);
  grip=std::make_unique<Shadows>(g,823,hold.origin,.389f,unit(hold.vec(-.59f,-.51f,1)),6,base);
  light.grip=grip.get();
 }
 light.held=&hold;
 if(past&&!alone)light.embrace=&embrace;
 if(macro&&int(g.faces.size())>base){
  // The sweep crosses both the cool opening and the smaller sun gap.
  // Only moving surfaces are added here. The cavity remains in the atlas.
  contact=std::make_unique<Shadows>(g,940,V{0,.058f,-.012f},.387f,lights->key,7,base);
  light.personal=contact.get();
 }else if(!wide&&!macro){
  // The family, offered arm and umbrella move, so their contact occlusion
  // is updated independently of the much larger, static masonry atlas.
  if(past){
   contact=std::make_unique<Shadows>(g,897,V{.381f,1.058f,.959f},1.368f,lights->key,9,base);
  }else contact=std::make_unique<Shadows>(g,766,V{.551f,1.063f,.661f},2.47f,lights->key,6,base);
  // The hand shadows its own cuff. The sleeve partly closes the larger
  // source over the child's back. A second arc samples the open sky on
  // the camera side, beyond the shoulder silhouette.
  if(past&&!alone)for(int j=0;j<7;j++){
   float a=2.39996f*j+.761f,r=sqrtf((j+.324f)/7.f);
   V direction=unit(V{.827f*r*cosf(a),.42f+.719f*r*sinf(a),-.617f});
   contact->all.emplace_back(g,438,V{.334f,1.073f,1.025f},1.129f,direction,false,base);
  }
  light.personal=contact.get();
 }
 Bay sky(cam,sec,g,base,past);
 for(int y=0,i=0;y<H;y++)for(int x=0;x<W;x++,i++){
  FaceRef ref=vis.hits[i];V dir=cam.ray(x+.5f,y+.5f);
  if(ref.k<=-2){
   out.rgb[i]=relic->shade(ref,sec,hold,grip.get());out.depth[i]=ref.inv;
  }else if(ref.k<0){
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
 if(!close&&(shot==OLD||alone)){
  V centre=cam.project(hold.head.h);
  float radius=.203f*cam.fl/max(.072f,centre.z-.139f);
  if(centre.z>.039f&&centre.x+radius>0&&centre.x-radius<W&&centre.y+radius>0&&centre.y-radius<H){
   SeatedHair fibres(cam,hold);
   HairImage coiffure;coiffure.paint(fibres,cam,hold,W,H,0,0,vis.hits);
   for(int y=0,i=0;y<H;y++)for(int x=0;x<W;x++,i++){
    out.rgb[i]=coiffure.over(x,y,out.rgb[i],out.depth[i],out.depth[i]);
    if(alone&&x>=coiffure.x0&&y>=coiffure.y0&&x<coiffure.x0+coiffure.w&&y<coiffure.y0+coiffure.h){
     float alpha=coiffure.film[(y-coiffure.y0)*coiffure.w+(x-coiffure.x0)].alpha;
     out.rgb[i]=mix(out.rgb[i],out.rgb[i]*V{1.14f,1.011f,.841f}+V{.083f,.039f,.009f},alpha);
    }
   }
  }
 }
 if(!past&&!macro&&(wide||sec>-1.25f))wet(out,cam,vis,g,sec,wide?1.f:ss(-1.25f,.65f,sec));
 Plate reduced(outW,outH);
 for(int y=0,k=0;y<outH;y++)for(int x=0;x<outW;x++,k++){
  int i=int(x*factor),j=int(y*factor),q=i+j*W;
  float wx=(factor==2?.5f:((x&1)?.6666667f:.3333333f)),wy=(factor==2?.5f:((y&1)?.6666667f:.3333333f));
  if(factor==1||q+W+1>=W*H){reduced.rgb[k]=out.rgb[q];reduced.depth[k]=out.depth[q];continue;}
  reduced.rgb[k]=mix(mix(out.rgb[q],out.rgb[q+1],wx),mix(out.rgb[q+W],out.rgb[q+1+W],wx),wy);
  reduced.depth[k]=max(max(out.depth[q],out.depth[q+1]),max(out.depth[q+W],out.depth[q+1+W]));
 }
 defocus(reduced,baseCam);
 if(close){
  V centre=cam.project(hold.head.h);
  float radius=.207f*cam.fl/max(.067f,centre.z-.144f);
  if(centre.z>.035f&&centre.x+radius>0&&centre.x-radius<W&&centre.y+radius>0&&centre.y-radius<H){
   vis.draw(g,sec,headStart,headEnd);
   SeatedHair fibres(cam,hold);
   HairImage hair;hair.paint(fibres,cam,hold,W,H,0,0,vis.hits);
   NearField nearer(outW,outH);
   int x0=max(0,int((centre.x-radius)/factor)-1),x1=min(outW,int((centre.x+radius)/factor)+2);
   int y0=max(0,int((centre.y-radius)/factor)-1),y1=min(outH,int((centre.y+radius)/factor)+2);
   for(int y=y0;y<y1;y++)for(int x=x0;x<x1;x++){
    int u=int(x*factor),v=int(y*factor);
    float wx=factor==2?.5f:(x&1)?.6666667f:.3333333f,wy=factor==2?.5f:(y&1)?.6666667f:.3333333f;
    auto layer=[&](int a,int b,float weight){
     int i=a+b*W;FaceRef r=vis.hits[i];
     V colour;float alpha=0,inv=0;
     if(r.k>=headStart&&r.k<headEnd){
      const auto&tri=g.faces[r.k];float d=1/r.inv;V dir=cam.ray(a+.5f,b+.5f);
      float t=r.u*d,s=r.v*d,h=1-s-t;
      V n=unit(tri.a.n*h+tri.b.n*t+tri.c.n*s);
      P uv=tri.a.uv*h+tri.b.uv*t+tri.c.uv*s;
      colour=light.shade(tri,cam.e+dir*d,n,uv,dir,d);alpha=1;inv=r.inv;
     }
     int ix=a-hair.x0,iy=b-hair.y0;
     if(ix>=0&&iy>=0&&ix<hair.w&&iy<hair.h){
      auto&p=hair.film[iy*hair.w+ix];
      if(p.depth>r.inv&&p.alpha>.00001f){
       colour=p.c+colour*(1-p.alpha);
       inv=mix(inv,p.depth,alpha==0?1.f:p.alpha);
       alpha=p.alpha+alpha*(1-p.alpha);
      }
     }
     nearer.deposit(x,y,colour,alpha,inv,weight);
    };
    if(factor==1)layer(u,v,1);
    else {
     layer(u,v,(1-wx)*(1-wy));layer(u+1,v,wx*(1-wy));
     layer(u,v+1,(1-wx)*wy);layer(u+1,v+1,wx*wy);
    }
   }
   nearer.expose(reduced,baseCam);
  }
 }
 return reduced;
}
Camera frameCam(View v,int w,int h,float t){
 if(v==HOLLOW){
  float u=1-powf(1-t,1.58f);
  V eye=mix(V{-.222f,.124f,-.467f},V{.038f,.178f,-.302f},u);
  float gesture=ss(.05f,.32f,t)*ss(.92f,.59f,t);
  eye.y+=.037f*gesture;
  V aim=mix(V{-.021f,.052f,-.015f},V{.003f,.041f,.016f},u);
  float dist=(eye-aim).len();
  float focus=dist-.148f*(1-ss(.026f,.293f,t))-.013f*ss(.121f,.261f,t)*ss(.697f,.493f,t);
  return {w,h,eye,aim,38.31f,focus,27.8f-9.5f*gesture,.018f-.025f*u};
 }
 if(v==FIND){
  float u=.675f*t+.325f*s(t);
  V eye=mix(V{-6.231f,1.367f,-10.683f},V{.542f,1.735f,-13.981f},u);
  return {w,h,eye,mix(V{-.725f,1.826f,.018f},V{-1.161f,2.794f,.691f},u),61.2f,0,8.17f};
 }
 float u=1-powf(1-sat(t/.691f),1.71f);V eye=mix(V{1.381f,1.412f,-3.564f},V{.382f,1.413f,-7.197f},u);
 V at=mix(V{.041f,1.165f,.834f},V{.245f,1.307f,.739f},u);
 return {w,h,eye,at,55.1f,0,mix(8.535f,1.753f,ss(.25f,.543f,t))};
}
#ifndef INSPECT_ONLY
int main(int argc,char**argv){
 if(argc!=7)return 2;
 string name=argv[1];int w=atoi(argv[2]),h=atoi(argv[3]),total=atoi(argv[4]),first=atoi(argv[5]),count=atoi(argv[6]);
 View mode=name=="find"?FIND:name=="memory"?MEM:name=="hollow"?HOLLOW:OLD;
 bool journey=name=="journey",ret=name=="return"||journey;std::unique_ptr<Scene> old,mem;
 auto make=[&](View v,float t,float sec,const Camera&cam,bool alone=false){
  auto &ptr=v==MEM?mem:old;if(!ptr)ptr.reset(new Scene(v,w));
  return ptr->render(cam,t,sec,alone);
 };
 const char*which=journey?getenv("PROOF_FRAMES"):nullptr;
 for(int frame=first;frame<first+count;frame++){
  int i=frame;
  if(which&&*which){
   char*next=nullptr;i=int(strtol(which,&next,10));
   if(next==which)return 4;
   which=*next==','?next+1:next;
  }
  auto start=Clock::now();
  float t=i/float(max(1,total-1)),sec=(mode==FIND?7.25f:mode==HOLLOW?5.f:15.f)*t;
  bool ending=mode==OLD||mode==MEM;
  if(ending){
   int handoff=(name=="shells"||journey)?i-180:i;
   sec=handoff/24.f;t=sat(handoff/359.f);
  }
  Camera c=ending?closingCamera(w,h,sec):frameCam(mode,w,h,t);
  Plate out(w,h);float val=mode==MEM?1:0;
  // The shoreline is a separate exposure with the seated woman in it.
  // Light, water, then the younger girl and her father on the same stone.
  // The two releases of the score are 4.95 and 5.775 seconds into this view.
  if(ret)val=ss(3.29f,6.858f,sec);
  if(val<1)out=make(mode,t,sec,c);
  if(val>0){
   // Keep the older woman on the open water for a beat. Both exposures
   // have the same moving water, camera, wall and tree. Only the people
   // and their contact shadows change. The child's hair settles first,
   // followed by the weight of her father's arm and his silhouette.
   constexpr float arrive=5.215f,complete=7.34f;
   bool elder=ret&&sec<complete;
   Plate coast=make(MEM,t,sec,c,elder);
   if(elder&&sec>arrive){
    Plate family=make(MEM,t,sec,c,false);
    V head=c.project(Held(sec).head.h);
    float unit=c.fl/head.z;
    float child=ss(arrive,7.056f,sec),pair=ss(5.448f,complete,sec);
    for(int y=0,k=0;y<h;y++)for(int x=0;x<w;x++,k++){
     float dx=(x+.5f-head.x)/unit,dy=(y+.5f-head.y)/unit;
     float near=ss(.347f,.043f,dx)*ss(.414f,.098f,dy);
     float a=mix(pair,child,near);
     coast.rgb[k]=mix(coast.rgb[k],family.rgb[k],a);
     coast.depth[k]=mix(coast.depth[k],family.depth[k],a);
    }
   }
   if(val==1)out=std::move(coast);
   else combine(out,coast,c,sec);
  }
  atmosphere(out,c,mode,sec,val);
  vector<uint8_t> bytes(w*h*3);
  for(int k=0;k<w*h;k++){
   V r=out.rgb[k];
   auto gain=[&](float x){x=x<.797f?x:.797f+.218f*(1-1/(1+(x-.797f)/.218f));return uint8_t(sat(x)*255+.5f);};
   bytes[k*3]=gain(r.x);bytes[k*3+1]=gain(r.y);bytes[k*3+2]=gain(r.z);
  }
  if(fwrite(bytes.data(),1,bytes.size(),stdout)!=bytes.size())return 3;
  if(which||count<9||i%24==0)fprintf(stderr,"%d / %d %.3fs\n",i+1,total,std::chrono::duration<float>(Clock::now()-start).count());
 }
}

#endif

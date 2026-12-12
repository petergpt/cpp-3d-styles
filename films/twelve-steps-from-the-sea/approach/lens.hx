#pragma once
#include "fibres.hx"
// A reflected pinhole sees the soles and the underside of the hem. Rasterise
// only the patch occupied by the actor and only the geometry that moves.
struct ActorPatch {
 int x0,y0,w,h;
 vector<FaceRef> hits;
 vector<V> rgb;
 HairImage fibres;
 ActorPatch(Camera mirror,const Geometry&actor,const Light&light,const People::Pace&pace,bool reflection,const WalkHair&hair){
  if(reflection){
   mirror.e.y=2*People::Pace::ground-mirror.e.y;
   mirror.f.y=-mirror.f.y;mirror.r.y=-mirror.r.y;mirror.u.y=-mirror.u.y;
  }
  V centre=mirror.project(pace.at+pace.z*(pace.progress+.11f));
  float scale=mirror.fl/std::max(.1f,centre.z);
  x0=std::max(0,int(centre.x-scale*1.36f));
  y0=std::max(0,int(centre.y-(reflection?.24f:2.67f)*scale));
  w=max(0,min(int(mirror.w),int(centre.x+scale*1.36f+1))-x0);
  h=max(0,min(int(mirror.h),int(centre.y+scale*(reflection?2.67f:.24f)+1))-y0);
  if(!w||!h)return;
  hits.resize(w*h);rgb.resize(w*h);
  auto proj=[&](V p){V q=mirror.project(p);return V{q.x-x0-.5f,q.y-y0-.5f,1/q.z};};
  for(int k=0;k<actor.faces.size();k++){
   auto&t=actor.faces[k];if(reflection&&t.m.k==DROP)continue;
   V a=proj(t.a.p),b=proj(t.b.p),c=proj(t.c.p);
   paint(a,b,c,w,h,[&](int index,float u,float v){
    float d=a.z+(b.z-a.z)*u+(c.z-a.z)*v;
    if(d>hits[index].inv)hits[index]={d,u*b.z,v*c.z,k};
   });
  }
  for(int y=0,i=0;y<h;y++)for(int x=0;x<w;x++,i++){
   auto ref=hits[i];if(ref.k<0)continue;
   auto&tri=actor.faces[ref.k];
   float d=1/ref.inv,u=ref.u*d,v=ref.v*d,f=1-u-v;
   V ray=mirror.ray(x+x0+.5f,y+y0+.5f);
   V normal=unit(tri.a.n*f+tri.b.n*u+tri.c.n*v);
   P uv=tri.a.uv*f+tri.b.uv*u+tri.c.uv*v;
   rgb[i]=light.shade(tri,mirror.e+ray*d,normal,uv,ray,d,true);
  }
  fibres.paint(hair,mirror,pace,w,h,x0,y0,hits);
 }
 V read(int x,int y,V behind)const{
  int i=x-x0,j=y-y0;
  if(i<0||i>=w||j<0||j>=h)return behind;
  float depth=0;
  return fibres.over(x,y,hits[i+j*w].k<0?behind:rgb[i+j*w],0,depth);
 }
};
// Three Gaussian time samples across a 170-degree shutter. Sample the
// skinned silhouette against the unobstructed city, so the moving leading
// shoe, free hand and umbrella rim leave no cutout or blurred background.
void exposePerson(Plate&out,const Camera&cam,const Geometry&actor,const Light&light,
                  const People::Pace&pace,float t,const WalkHair&hair){
 auto sample=[&](float offset){
  float time=t+offset/173.f;
  People::Pace p(time*173.f);
  Geometry geometry;
  geometry.faces.reserve(actor.faces.size()+512);
  People{geometry,time*7.25f}.walk(p.frame);
  return ActorPatch(shutterCamera(cam,t,offset/173.f),geometry,light,p,false,hair);
 };
 ActorPatch centre(cam,actor,light,pace,false,hair),before=sample(-.183f),after=sample(.183f);
 int x0=min(centre.x0,min(before.x0,after.x0)),y0=min(centre.y0,min(before.y0,after.y0));
 int x1=max(centre.x0+centre.w,max(before.x0+before.w,after.x0+after.w));
 int y1=max(centre.y0+centre.h,max(before.y0+before.h,after.y0+after.h));
 for(int y=y0;y<y1;y++)for(int x=x0;x<x1;x++){
  int index=y*out.w+x;
  V background=out.rgb[index];float ref=out.depth[index],z=ref;
  auto read=[&](const ActorPatch&patch){
   int i=x-patch.x0,j=y-patch.y0;
   if(i<0||j<0||i>=patch.w||j>=patch.h)return background;
   int k=i+j*patch.w;
   V surface=patch.hits[k].inv>ref?patch.rgb[k]:background;
   z=max(z,patch.hits[k].inv);
   return patch.fibres.over(x,y,surface,ref,z);
  };
  V a=read(before),b=read(centre),c=read(after);
  out.rgb[index]=(a*5+b*8+c*5)/18;
  out.depth[index]=z;
 }
}
void wet(Plate&out,const Camera&cam,const Visible&vis,const Geometry&g,float sec,
         const Geometry&actor,const Light&light,const People::Pace&walk,const WalkHair&hair){
 int w=out.w,h=out.h;
 // The colour pass is immutable while it is sampled through the puddles.
 const auto original=out.rgb;
 auto read=[&](float x,float y){
  int i=std::clamp(int(x),0,w-1),j=std::clamp(int(y),0,h-1);
  return original[j*w+i];
 };
 auto left=walk.foot(-1),right=walk.foot(1);
 ActorPatch reflected(cam,actor,light,walk,true,hair);
 V base=walk.at+walk.z*(walk.progress+.077f);
 int m=walk.mark;float elapsed=(walk.frame-People::Pace::start[m])/24.f;
 V impact=(m%2?right:left).at(0,.0f,.017f);
 V place=cam.project(base);
 for(int y=0,i=0;y<h;y++)for(int x=0;x<w;x++,i++){
  int k=vis.hits[i].k;if(k<0||g.faces[k].m.k!=ROAD)continue;
  V ray=cam.ray(x+.5f,y+.5f),p=cam.e+ray/out.depth[i];
  float n=fb(p.xz()*.751f,4);
  float a=N(p.x*2.81f,p.z*12.3f+sec*.291f),b=N(p.x*7.51f,p.z*37.91f+sec*.79f);
  float c=N(p.x*47.01f,p.z*128.64f-sec*.73f);
  float shake=w*.0058f*(.7f*a+.8f*b+.62f*c);
  // The reflected ray meets the granite wall first. Where it clears the
  // coping, continue it to the luminous glass across the road.
  V reflectedRay=reflect(ray,Y);
  float dz=max(.095f,reflectedRay.z),pier=(-.024f-p.z)/dz;
  float onWall=ss(.718f,.587f,p.y+pier*reflectedRay.y);
  V wall=cam.project(p+reflectedRay*max(0.f,pier));
  V shop=cam.project(p+reflectedRay*max(0.f,(12.f-p.z)/dz));
  V source=mix(shop,wall,onWall);
  V light1=read(source.x+shake*.46f,source.y+shake*1.61f);
  V light2=read(source.x+shake*.26f+2,source.y+shake*2.93f);
  V light3=read(source.x+shake*.36f-2,source.y+shake*.82f);
  V sample=(light1+light2+light3)/3;
  if(source.y<0)sample=rgb(0x476261)*(.9f+.17f*b);
  float water=ss(-.758f,.291f,n+.115f*N(p.x*3.5f,p.z*2.8f));
  float amount=water*(.214f+.346f*sq(sat(1+ray.y)));
  // Ripples are pinned to the paving, staggered in space and time.
  float ripple=0;
  if(water>.09f&&p.z>-5.27f&&p.z<0){
   float u=p.x*4.96f,v=p.z*4.96f;U seed=hash2(floorf(u),floorf(v));
   float age=frac(sec*(.86f+.7f*h1(seed+546))+h1(seed+41));
   if(age<.473f){
    float dx=frac(u)-.324f-.35f*h1(seed+87),dy=frac(v)-.328f-.34f*h1(seed+741);
    float radius=sqrtf(dx*dx+dy*dy);
    float edge=radius-.029f-.599f*age;
    ripple=(pulse(edge/.036f)-.58f*pulse((edge+.063f)/.041f))*ss(.47f,.033f,age);
   }
  }
  sample*=1+.227f*ripple;
  V diffusion=V{.048f,.083f,.087f}*(ripple*water);
  float shade=0;
  if(abs(p.x)<2.48f&&p.z<.06f&&p.z>-4.23f){
   float mask=ss(2.47f,1.864f,abs(p.x))*ss(-4.23f,-3.13f,p.z)*ss(.06f,-.251f,p.z);
   float pool=bell((p.x-.48f+.091f*a)/1.428f)*bell((p.z+1.068f)/1.81f);
   diffusion+=V{.091f,.176f,.191f}*(mask*pool*(.694f+.236f*a+.135f*b+.117f*c));
   float warm=bell((p.x+.472f+.14f*b)/.48f)*bell((p.z+.89f)/1.48f);
   diffusion+=V{.107f,.056f,.022f}*(mask*warm*(.524f+.259f*b+.137f*c));
   // Pressed heel, rising heel and toe-off get independent contact shadows.
   for(const auto&foot:{left,right}){
    V disp=p-foot.heel;
    float dx=dot(disp,foot.x),dy=dot(disp,walk.z);
    if(abs(dx)>.39f||dy<-.45f||dy>.69f)continue;
    float heel=ss(.072f,.001f,foot.at(0,0,.013f).y-People::Pace::ground);
    float toe=ss(.062f,.001f,foot.at(0,0,.198f).y-People::Pace::ground);
    float spread=.047f+.195f*foot.lift;
    float contact=pulse(dx/spread)*(.59f*heel*pulse((dy-.034f)/.054f)+.54f*toe*pulse((dy-.17f)/.084f));
    shade+=.246f*pulse(dx/.106f)*pulse((dy-.102f)/.226f)+contact;
   }
   shade+=.139f*pulse(dot(p-base,walk.x)/.26f)*pulse((dot(p-base,walk.z)-.08f)/.428f);
   if(elapsed>0&&elapsed<.46f){
    float dx=p.x-impact.x,dz=p.z-impact.z;
    float radius=sqrtf(dx*dx+dz*dz);
    float behind=radius-(.016f+.393f*elapsed);
    float ring=pulse(behind/.009f)-.58f*pulse((behind+.014f)/.009f);
    float amp=ring*ss(.46f,.082f,elapsed)*ss(.008f,.066f,elapsed)*water;
    shake+=amp*w*.0012f;
    diffusion+=V{.114f,.205f,.211f}*(amp*.49f);
   }
  }
  if(x>=reflected.x0&&x<reflected.x0+reflected.w&&y>=reflected.y0&&y<reflected.y0+reflected.h){
   float height=max(0.f,(y-place.y)*place.z/cam.fl);
   float roughness=(.105f+.895f*ss(.01f,.68f,height))*(1-.27f*water);
   float off=roughness*shake;
   V below=sample+diffusion*1.19f;
   V r0=reflected.read(x+int(off*.172f),y+int(off*.961f),below);
   V r1=reflected.read(x-int(off*.298f),y+int(off*1.617f),below);
   V r2=reflected.read(x+int(off*.327f),y+int(off*2.239f),below);
   float clarity=(.41f+.514f*water)*(1-.5f*ss(.27f,1.19f,height));
   V combined=mix(below,(r0+r1+r2)/3,clarity);
   sample=combined-diffusion*1.19f;
  }
  out.rgb[i]=(mix(out.rgb[i],sample,amount)+diffusion)*(1-min(.887f,shade));
 }
}
void defocus(Plate&out,const Camera&cam){
 int w=out.w,h=out.h;
 Plate src=out;
 const int n=55;P taps[n];for(int j=0;j<n;j++){float a=2.4f*j,d=sqrtf((.5f+j)/n);taps[j]={cosf(a)*d,sinf(a)*d};}
 for(int i=0;i<int(out.rgb.size());i++){
  float z=src.depth[i];float r=min(27.f,cam.blur*w*.001f*abs(z*cam.focus-1));
  if(r<.41f)continue;
  int x=i%w,y=i/w;
  float weight=1;V col=src.rgb[i];
  for(int j=0;j<n;j++){
   int xx=x+int(roundf(taps[j].x*r)),yy=y+int(roundf(taps[j].y*r));if(xx<0||xx>=w||yy<0||yy>=h)continue;
   int k=xx+yy*w;
   if(src.depth[k]>z*1.22f+.0013f)continue;
   float l=src.rgb[k].lum(),boost=1+s(sat((l-.561f)*2))*1.126f;
   col+=src.rgb[k]*boost;weight+=boost;
  }
  out.rgb[i]=mix(src.rgb[i],col/weight,ss(.4f,.83f,r));
 }
}

#pragma once
// Unit-specific lens response: fog scattered by sodium and clear backlight.
struct Spread{
 int w,h;vector<V> c,tmp;
 Spread(const Plate&src,int q,float past):w(max(1,src.w/q)),h(max(1,src.h/q)),c(w*h),tmp(w*h){
  for(int j=0;j<h;j++)for(int i=0;i<w;i++){
   V sum{};
   for(int u=0;u<q;u++)for(int v=0;v<q;v++){
    V p=src.rgb[(j*q+u)*src.w+i*q+v];float l=max(p.x,max(p.y,p.z));
    float gate=ss(.36f+.21f*past,1.17f,l);
    sum+=p*((.26f+.744f*max(.05f,l))*gate);
   }
   c[j*w+i]=sum/float(q*q);
  }
 }
 void blur(int k,int hpass=1,int vpass=1){
  k=max(1,min(k,min(w,h)/2-1));
  float s=1.f/(2*k+1);
  for(int m=0;m<hpass;m++){
   for(int y=0;y<h;y++){
    const V*row=&c[y*w];V sum=row[0]*(k+1.f);for(int x=1;x<=k;x++)sum+=row[x];
    for(int x=0;x<w;x++){
     tmp[y*w+x]=sum*s;sum+=row[min(w-1,x+k+1)]-row[max(0,x-k)];
    }
   }
   c.swap(tmp);
  }
  for(int m=0;m<vpass;m++){
   for(int x=0;x<w;x++){
    V sum=c[x]*(k+1.f);for(int y=1;y<=k;y++)sum+=c[y*w+x];
    for(int y=0;y<h;y++){
     tmp[y*w+x]=sum*s;sum+=c[min(h-1,y+k+1)*w+x]-c[max(0,y-k)*w+x];
    }
   }
   c.swap(tmp);
  }
 }
 V get(float x,float y)const{
  x=std::clamp(x*w-.5f,0.f,float(w-1));y=std::clamp(y*h-.5f,0.f,float(h-1));
  int i=x,j=y,k=min(i+1,w-1),l=min(j+1,h-1);
  return mix(mix(c[j*w+i],c[j*w+k],x-i),mix(c[l*w+i],c[l*w+k],x-i),y-j);
 }
};
// Stable drops in world space. Both ends of the streak are projected
// through the moving camera over the exposure. The shadow of the hood
// intercepts the shower in 3D while nearer rain can cross the silhouette.
void rain(Plate&out,const Camera&cam,float sec,float power,bool wide){
 if(power<.0001f)return;
 int w=cam.w,h=cam.h;
 float shutter=1.f/53.f;
 float f=sec/7.25f;
 auto next=shutterCamera(cam,f,shutter/7.25f);
 People::Pace pace(f*173);People::Upper body(pace);
 int count=wide?67521:36423;
 float gust=.191f*sine(sec*1.72f)+.064f*sine(sec*3.1f+.71f);
 float nextGust=.191f*sine((sec+shutter)*1.72f)+.064f*sine((sec+shutter)*3.1f+.71f);
 for(int i=0;i<count;i++){
  Rnd rr(92519u+scramble(U(i)));
  float speed=rr.r(4.94f,8.93f),drift=rr.r(.152f,.597f);
  float y=frac(rr.f()-speed*sec/17.5f)*17.5f-.16f;
  if(y<0)continue;
  float x=rr.r(-18.23f,16.72f)+sec*drift+gust;
  float z=rr.r(-11.912f,14.66f)+.112f*sec+.107f*sine(.6f*x+sec);
  V drop{x,y,z};
  V q=cam.project(drop);
  if(q.z<.83f||q.x<-w*.06f||q.x>w*1.06f||q.y<-h*.17f||q.y>=h)continue;
  if(y<body.apex.y&&abs(x-body.apex.x)<.81f&&abs(z-body.apex.z)<.72f){
   V at=drop-body.apex;
   float fall=-dot(at,body.cane);
   V r=at+body.cane*fall-X*(drift*max(0.f,fall)/speed);
   if(fall>.04f&&r.len2()<sq(.488f)&&fall>.027f+.244f*sq(r.len()/.49f))continue;
  }
  V d=drop+V{drift*shutter+nextGust-gust,-speed*shutter,.115f*shutter};
  V end=next.project(d);
  float len=min(h*.132f,max(.5f,end.y-q.y)),slope=(end.x-q.x)/max(.5f,end.y-q.y);
  int y0=max(0,int(q.y)),y1=min(h-1,int(q.y+len+1));
  if(y0>y1)continue;
  float inv=1/q.z;
  float width=rr.r(.00023f,.00061f)*cam.fl*inv;
  float coc=min(4.16f,cam.blur*w*.00029f*abs(cam.focus*inv-1));
  width=std::clamp(width+.46f+.47f*coc,.51f,3.15f);
  float intensity=rr.r(.032f,.147f)/(1+.95f*coc);
  float amber=pulse((x-4.07f)*.34f)*pulse((z-5.56f)*.39f)+pulse((x+4.89f)*.31f)*pulse((z-3.42f)*.47f);
  float neon=bell((x-4.43f)*.31f)*bell((z-10.66f)*.331f);
  float spill=.74f+.49f*neon+.86f*amber;
  float falloff=ss(.83f,3.21f,q.z)*ss(25.f,16.f,q.z);
  V hue=mix(V{.627f,.797f,.844f},V{1.f,.703f,.381f},sat(1.62f*amber));
  V col=hue*(intensity*power*spill*falloff);
  int rad=int(width+1);
  for(int py=y0;py<=y1;py++){
   float h=py+.5f-q.y,t=h/len;
   float fade=sat(min(t*5.7f,(1-t)*4.6f));
   float fx=q.x+h*slope,depth=inv+(1/end.z-inv)*t;
   int ix=int(fx);
   for(int px=max(0,ix-rad);px<=min(w-1,ix+rad);px++){
    int k=py*w+px;
    if(depth<out.depth[k])continue;
    float ratio=ss(width+.34f,.083f,abs(px+.5f-fx));
    out.rgb[k]+=col*(ratio*fade);
   }
  }
 }
}
void atmosphere(Plate&o,const Camera&cam,View mode,float sec,float val){
 int W=cam.w,H=cam.h;
 bool wide=mode==FIND;
 V sun=cam.project(cam.e+Harbour::sun*1000);
 V lamp=cam.project({4.07f,4.281f,5.567f});
 V warm=cam.project({-4.889f,4.942f,3.426f});
 V sodium=cam.project({.672f,2.64f,10.221f});
 V blue=cam.project({5.136f,3.162f,14.276f});
 if(mode!=HOLLOW){
  for(int i=0;i<W*H;i++){
   float x=(i%W)+.5f,y=(i/W)+.5f,depth=o.depth[i];
   float fl=cam.fl;
   auto pool=[&](V p,float rad){
    float dx=(x-p.x)/(rad*fl),dy=(y-p.y)/(rad*fl);
    float cloud=bell(dx)*bell(dy)*(1+.083f*N(dx+1,dy-sec*.14f));
    float transit=depth<1/p.z?1.f:1.f-ss(.67f,1.1f,depth*p.z)*.71f;
    transit*=1-.94f*ss(2.01f,3.17f,depth*p.z);
    return cloud*transit;
   };
   V col=o.rgb[i];
   if(val<1){
    float lamp1=pool(lamp,.112f),lamp2=pool(warm,.137f);
    float mist=pool(sodium,.206f),fluoro=pool(blue,.137f);
    float yshade=ss(.461f,.944f,y/H);float cold=ss(.771f,.029f,x/W);
    col=col*mix(white,V{.965f,1.018f,1.04f},1-val);
    if(1-val>.025f){
     V boost=V{.621f,.304f,.091f}*(lamp1*.59f+lamp2*.395f)+V{.21f,.092f,.037f}*mist+V{.069f,.18f,.219f}*fluoro;
     float glint=pool(lamp,.021f)*ss(3.1f,1.3f,depth*lamp.z)+pool(warm,.016f)*ss(3.1f,1.3f,depth*warm.z);
     boost+=V{1,.652f,.221f}*glint*1.27f;
     col+=boost*(1-val);
     col+=V{.018f,.057f,.073f}*(cold*(1-val)*.519f);
     col*=1-yshade*(1-val)*.163f;
    }
   }
   if(val>.001f){
    float dust=val*.168f*bell((x-sun.x)/(fl*.14f))*bell((y-sun.y)/(fl*.16f));
    float warmth=ss(.672f,.117f,abs(x-sun.x)/W)*val;
    col+=V{1,.667f,.254f}*dust;
    col+=V{.063f,.028f,.008f}*(warmth*ss(.79f,.47f,y/H));
   }
   o.rgb[i]=col;
  }
  rain(o,cam,sec,1-val,wide);
 }
 // Diffusion halos at two radii and a slim horizontal streak.
 Spread hot(o,3,val),haze(o,8,val),streak(o,4,val);
 hot.blur(max(1,int(W*.0039f/3)),2,2);
 haze.blur(max(1,int(W*.0261f/8)),3,2);
 streak.blur(max(1,int(W*.016f/4)),2,0);
 float dim=mode==HOLLOW?.61f:1;
 for(int i=0;i<W*H;i++){
  float x=(i%W+.5f)/W,y=(i/W+.5f)/H;
  V bloom=hot.get(x,y)*.283f+haze.get(x,y)*.424f+streak.get(x,y)*V{.053f,.077f,.085f};
  V col=o.rgb[i]+bloom*(dim*(1-.679f*val));
  float lum=col.lum();
  float steel=(1-val)*(mode==HOLLOW?.18f:1);
  float falloff=1-.079f*ss(.21f,.61f,sq((x-.52f)*1.23f)+sq((y-.48f)*.82f));
  col*=V{1.f,.994f,1.008f};
  col*=falloff;
  col+=V{-.018f,-.009f,.001f}*(steel*ss(.42f,.16f,lum));
  o.rgb[i]=col;
 }
}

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
void rain(Plate&out,const Camera&cam,float sec,float power,bool wide){
 if(power<.0001f)return;
 Rnd rr(92519);int w=cam.w,h=cam.h;
 const int count=wide?13611:6578;
 for(int m=0;m<count;m++){
  float depth=rr.r(.586f,wide?25:17.2f);float dx=rr.r(-.12f,1.11f),dy=rr.r(0,1);
  float speed=rr.r(5.17f,7.91f);float shift=(speed*sec*.972f)/depth;
  // All per-drop draws precede clipping so that no other drop changes
  // trajectory when a neighbour leaves frame.
  float gust=sin(sec*1.21f+depth*.142f)*.031f+.037f;
  float slope=rr.r(-.024f,.012f)+gust;
  float alpha=rr.r(.024f,.133f),light=rr.r(.36f,1.096f);
  float v=frac(dy+shift*1.596f)*1.232f-.116f;
  float u=frac(dx+.5f*v*slope+sec*.098f/depth);
  float spread=cam.w*.00061f;
  float len=std::clamp(speed*cam.fl*.016f/depth,3.f,float(h*.14f));
  float width=std::clamp((.24f+1.f/depth)*spread,.53f,4.8f);
  int y0=int(v*h),yb=max(0,y0),y1=min(h-1,int(y0+len));if(yb>y1)continue;
  float inv=1/depth;
  float a=power*alpha*min(1.f,depth*.187f);
  V col=mix(V{.593f,.742f,.787f},V{1.f,.783f,.488f},.69f*pulse((u-.28f)*7.13f))*(a*light);
  int rad=int(width+.78f);
  for(int y=yb;y<y1;y++){
   float f=(y-y0)/len,fade=sat(min(f*5.f,(1-f)*4.f));
   float fx=u*w+(y-y0)*slope;int i=int(fx);
   for(int x=max(0,i-rad);x<=min(w-1,i+rad);x++){
    int k=y*w+x;
    if(inv<out.depth[k])continue;
    float ratio=ss(width+.5f,.076f,abs(x-fx));out.rgb[k]+=col*(ratio*fade);
   }
  }
 }
}
void atmosphere(Plate&o,const Camera&cam,View mode,float sec,float val){
 int W=cam.w,H=cam.h;
 bool wide=mode==FIND;
 float city=mode==OLD?ss(-.51f,2.37f,sec):1.f;
 V sun=cam.project(cam.e+Harbour::sun*1000);
 V lamp=cam.project({4.07f,4.281f,5.567f});
 V warm=cam.project({-4.889f,4.942f,3.426f});
 V sodium=cam.project({.672f,2.64f,10.221f});
 V blue=cam.project({5.136f,3.162f,14.276f});
 if(mode!=HOLLOW&&city>0){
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
    float dust=val*.077f*bell((x-sun.x)/(fl*.101f))*bell((y-sun.y)/(fl*.119f));
    float warmth=ss(.672f,.117f,abs(x-sun.x)/W)*val;
    col+=V{1,.667f,.254f}*dust;
    col+=V{.041f,.018f,.006f}*(warmth*ss(.79f,.47f,y/H));
   }
   o.rgb[i]=mix(o.rgb[i],col,city);
  }
  rain(o,cam,sec,city*(1-val),wide);
 }
 // Diffusion halos at two radii and a slim horizontal streak.
 Spread hot(o,3,val),haze(o,8,val),streak(o,4,val);
 hot.blur(max(1,int(W*.0039f/3)),2,2);
 haze.blur(max(1,int(W*.0261f/8)),3,2);
 streak.blur(max(1,int(W*.016f/4)),2,0);
 float dim=mode==HOLLOW?.61f:mix(.177f,1.f,city);
 for(int i=0;i<W*H;i++){
  float x=(i%W+.5f)/W,y=(i/W+.5f)/H;
  V bloom=hot.get(x,y)*.283f+haze.get(x,y)*.424f+streak.get(x,y)*V{.053f,.077f,.085f};
  float transition=4.f*val*(1-val);
  V col=o.rgb[i]+bloom*(dim*(1-.772f*val)*(1-.718f*transition));
  // As the aperture accommodates the harbour, hold colour in the
  // approaching sail and the lit air on either side of the solar disc.
  col*=1-.094f*transition*ss(.34f,1.15f,col.lum());
  float lum=col.lum();
  float steel=(1-val)*(mode==HOLLOW?.18f:city);
  float falloff=1-.079f*ss(.21f,.61f,sq((x-.52f)*1.23f)+sq((y-.48f)*.82f));
  col*=V{1.f,.994f,1.008f};
  if(mode==OLD){
   float edges=1.f-.21f*(sq((x-.5f)*1.65f)+sq((y-.5f)*1.56f));
   falloff=mix(edges,falloff,ss(-2.65f,1.71f,sec));
  }
  col*=falloff;
  col+=V{-.018f,-.009f,.001f}*(steel*ss(.42f,.16f,lum));
  o.rgb[i]=col;
 }
}

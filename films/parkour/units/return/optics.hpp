#pragma once
#include "canopy.hpp"
struct Optics:Atrium {
 using Atrium::Atrium;
 struct RGBA {
  C c;
  float a;
  RGBA operator+(RGBA v)const{return {c+v.c,a+v.a};}
  RGBA operator-(RGBA v)const{return {c-v.c,a-v.a};}
  RGBA operator*(float v)const{return {c*v,a*v};}
 };
 bool finish(bool mask){
  std::vector<uint8_t> bytes(w*h*(mask?1:3));uint8_t*dst=bytes.data();
  float exposure=curve(t,{{335,.49f},{378,.45f},{386,.58f},{398,.46f},{413,.36f},{430,.42f},{440,.48f},{450,.50f},{458,.455f},{464,.42f}});
  float sigma=curve(t,{{335,1.12f},{348,1.52f},{364,1.37f},{377,1.68f},{385,1.81f},{393,1.6f},{400,1.5f},{408,1.62f},{418,1.59f},{425,2.24f},{431,2.58f},{438,3.1f},{443,3.32f},{450,3.32f},{456,2.63f},{464,2.09f}});
  // Optical flow of the stationary set comes from reprojecting world points
  // at the shutter endpoints, with the gradient of the focus circle retained.
  std::vector<RGBA> a(w*h),b(w*h);

  auto grab=[&](int k){auto q=pix[k];return RGBA{q.c,q.cover};};
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int k=y*w+x;auto q=pix[k];
   if(mask&&q.cover==0&&x>=8&&x+8<w&&pix[k-8].cover==0&&pix[k+8].cover==0){a[k]={V{},0};continue;}
   V r=cam.ray(x,y);
   V p=cam.o+r*(1.f/max(q.z,.035f));
   V vel=(next.pixel(p)-prev.pixel(p))*exposure;
   if(t==335||t==464)vel=vel*2;
   float h0=vel.x,v0=vel.y;
   if(q.cover>=142&&q.cover<=222&&t>381){
    float shutter=mix(.48f,.63f,gate(390,422,t));
    h0*=shutter;v0*=shutter;
   }
   float len=hypotf(h0,v0);
   if(len>68*s){h0*=68*s/len;v0*=68*s/len;len=68*s;}
   int count=min(23,1+int(len*.93f));
   if(count<=1){a[k]=grab(k);continue;}
   RGBA acc{};
   for(int j=0;j<count;j++){
    float tm=(j+.5f)/count-.5f;
    float xx=med(x+h0*tm,0,w-1),yy=med(y+v0*tm,0,h-1);
    int sx=int(xx),sy=int(yy);
    int k0=sy*w+sx,k1=sy<h-1?k0+w:k0;
    int dx=sx<w-1;
    auto u=mix(grab(k0),grab(k0+dx),xx-sx);
    auto v=mix(grab(k1),grab(k1+dx),xx-sx);
    acc=acc+mix(u,v,yy-sy);
   }
   a[k]=acc*(1.f/count);
  }
  auto box=[&](int r,int stride){
   if(r<1)return;
   int m=stride==1?w:h,n=stride==1?h:w;r=min(r,m-1);
   float d=1.f/(2*r+1);
   for(int i=0;i<n;i++){
    int off=stride==1?i*w:i;
    auto row=a.data()+off,pr=b.data()+off;
    RGBA sum=row[0]*float(r+1);
    for(int j=1;j<=r;j++)sum=sum+row[j*stride];
    for(int j=0;j<m;j++){
     pr[j*stride]=sum*d;
     sum=sum+row[min(m-1,j+1+r)*stride]-row[max(0,j-r)*stride];
    }
   }
   a.swap(b);
  };
  float r=sigma*s;if(mask)r=min(r,1.22f*s);
  float variance=r*r;int nPass=r>.76f?3:1;
  for(int j=0;j<nPass;j++){
   int ri=max(0,int(.5f+.5f*(sqrtf(1+12*max(0.f,variance)/(nPass-j))-1)));
   if(!ri&&j==0)ri=1;
   variance-=ri*(ri+1)/3.f;
   box(ri,1);box(ri,w);
  }
  float warm=gate(418,446,t);
  float glassVisible=1-gate(418.1f,421.8f,t);
  auto ch=[](float f){return (uint8_t)med(f+.5f,0,255);};
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int k=y*w+x;
   if(mask){*dst++=ch(a[k].a*glassVisible);continue;}
   float u=(x+.5f)/w,v=(y+.5f)/h;
   float radial=sq(2*u-1)+.54f*sq(2*v-1);
   float stop=1-.024f*radial-.084f*sq(gate(1.04f,1.59f,radial));
   C c=a[k].c*stop;
   // The measured exposure drops as the overhead glazing fills the image.
   float shadow=gate(.40f,.75f,u)*gate(.17f,.52f,v)*warm;
   c=c-C{9,9,9}*shadow-C{12,13,15}*(shadow*gate(.43f,.72f,u)*gate(437,446,t)*(1-gate(454,461,t)));
   c=c-3*warm*gate(.56f,.18f,u)+C{0,1,2}*gate(.21f,.06f,u)*gate(420,428,t);
   *dst++=ch(c.x);*dst++=ch(c.y);*dst++=ch(c.z);
  }
  return fwrite(bytes.data(),1,bytes.size(),stdout)==bytes.size();
 }
};

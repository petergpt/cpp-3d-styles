#pragma once
#include "scene.hpp"
#include <random>
// Fixed camera. Compose the distant fixtures in the image plane and
// integrate their blur once. They do not take part in pose estimation.
Pixels room(){
 Pixels bg(W*H);
 std::mt19937 rnd(348);auto rand01=[&](){return double(rnd())/4294967296.;};
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  double u=double(x)/W,v=double(y)/H;
  double sun=ramp((u-.31+.21*v)*13)*ramp((.74-u-.21*v)*12);
  V c=mix({39,56,63},{122,139,139},sat(.3+.47*u-.29*v+.13*cos(8*u+v)));
  c=c+V{65,57,38}*sun;
  if(u<.16)c=V{24,40,56}+V{37,62,67}*(.48+.32*cos(154*u)+.12*cos(350*u+v));
  if(u>.755)c=V{31,71,81}+V{56,74,66}*(.52+.35*sin(118*u+1.54*v)+.09*sin(235*u+v));
  if(u>.864)c=V{194,210,214}+V{49,39,28}*sat(1.15-v+sin(u*34)*.19);
  bg[y*W+x]=rgb(c);
 }
 {
  Gdiplus::Bitmap bitmap(W,H,W*4,PixelFormat32bppRGB,(BYTE*)bg.data());
  Gdiplus::Graphics g(&bitmap);
  auto rect=[&](int x,int y,int w,int h,int c){Gdiplus::SolidBrush b(Gdiplus::Color(0xff000000|c));g.FillRectangle(&b,x,y,w,h);};
  auto dotAt=[&](int x,int y,int d,int c){Gdiplus::SolidBrush b(Gdiplus::Color(0xff000000|c));g.FillEllipse(&b,x-d/2,y-d/2,d,d);};
  rect(74,0,43,H,0x202e35);rect(114,0,9,H,0x788689);
  rect(303,0,32,H,0x38494e);rect(335,0,8,H,0x81959f);
  rect(339,736,1120,344,0x544038);
  for(int i=0;i<95;i++)rect(342,744+int(335*rand01()),1100,1+int(3*rand01()),i%2?0x664839:0x82573c);
  rect(330,726,1120,16,0xa38264);rect(330,742,1120,19,0x3e3029);
  rect(1446,0,26,H,0x24353a);
  rect(0,811,299,269,0x162933);
  // Headwall service rail and sockets.
  rect(340,310,1100,101,0x37474b);rect(340,312,1100,82,0x98a6a3);
  rect(340,313,1100,10,0xc6c9be);rect(340,367,1100,12,0x44555a);
  for(int i=0;i<4;i++){
   int x=1000+i*93;
   rect(x,318,69,69,0xddddcf);dotAt(x+34,350,43,0x33414b);
   dotAt(x+34,350,25,i==1?0xfbc477:i==2?0x5fa5a0:0x677071);
  }
  for(int i=0;i<17;i++){
   int x=1680+int(rand01()*260),y=int(rand01()*1120);
   dotAt(x,y,int(45+rand01()*80),i%3==0?0xfdfbf1:0xb8cfd7);
  }
  for(int i=0;i<11;i++)rect(1660,i*105-18,270,10,0x94adb7);
  rect(1806,0,34,H,0x70828b);rect(1806,0,10,H,0xe6e1d8);
  // Low contrast equipment left in the distance.
  rect(-32,475,244,211,0x607783);rect(-32,489,229,185,0x111f2b);
  for(int j=0;j<4;j++){
   for(int x=0;x<136;x++)rect(x,520+j*37+int(4*sin(x*.22)+13*bell((x%45-25)/2.)),2,3,0x4adbb7);
   rect(154,518+j*37,27,11,j==2?0xffbb73:0x69d8c6);
  }
  rect(58,684,33,120,0x364654);rect(8,792,147,12,0x75878c);
 }
 Pixels tmp(W*H);
 for(int pass=0;pass<6;pass++){
  int r=pass<4?12:8;
  int step=(pass&1)?W:1,len=(pass&1)?H:W;
  for(int k=0;k<(pass&1?W:H);k++){
   auto at=[&](int i){return ((pass&1)?k:k*W)+step*clamp(i,0,len-1);};
   V acc{};
   for(int j=-r;j<=r;j++)acc=acc+color(bg[at(j)]);
   for(int j=0;j<len;j++){
    tmp[at(j)]=rgb(acc*(1./(2*r+1)));
    acc=acc+color(bg[at(j+r+1)])-color(bg[at(j-r)]);
   }
  }
  tmp.swap(bg);
 }
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  int j=y*W+x;
  double u=x*1./W,v=y*1./H, glow=bell((u-.84)/.155)*bell((v-.23)/.57);
  V p=color(bg[j])*(.96-.2*v+.03*u)+V{31,39,42}*glow;
  bg[j]=rgb(p+V{1,1,1}*((rand01()-.5)*3));
 }
 return bg;
}

#pragma once
#include "optics.hpp"
namespace park {
// Small individually lit planes grouped at the tips of 3D forks. The back
// ring, the grove and the interior tree each have different sky exposure.
struct Grove {
 Buffer& filmback; Rng gen{74003};
 void spray(V a,float radius,C shade,C light,int count,float sun,float density=1.f){
  for(int i=0;i<count;i++){
   float x=gen.sym(),y=gen.sym(),z=gen.sym();
   float len=x*x+y*y+z*z;if(len>1)continue;
   V pos=a+V{x,y,z}*radius;
   float facing=.42f+.22f*(x*.64f-y*.80f-z*.31f)+.57f*gen.sym()+sun;
   C c=mix(shade,light,sat(facing));
   float size=(.44f+.95f*gen.unit())*(lens/pos.z)*.070f;
   if(i<count/5)size*=1.26f;
   if(gen.unit()>.935f)c=mix(c,C(0xfff2d3),.25f+.35f*gen.unit());
   filmback.leaf(film(pos),size*(.47f+.60f*gen.unit()),size,gen.sym(),c+gen.sym()*8,density*(.72f+.28f*gen.unit()));
  }
 }
 void branch(V base,V d,float thickness,float radius,C lo,C hi,int level,float sun) {
  V tip=base+d;
  float k=lens/base.z;
  C bark=mix(lo,C(0x776455),.36f);
  if(thickness*k>.3f)filmback.line(film(base),film(tip),thickness*k,bark,.8f,thickness*k*.64f);
  if(!level){
   spray(tip,radius,lo,hi,int(260*radius*radius+.5f)+40,sun);return;
  }
  for(int i=0;i<4;i++){
   V nd=d*(.51f+.14f*gen.unit())+V{gen.sym()*.96f,gen.sym()*.85f,gen.sym()*.73f}*sqrt(d.x*d.x+d.y*d.y+d.z*d.z)*.75f;
   branch(mix(base,tip,.65f+.35f*gen.unit()),nd,thickness*.58f,radius,lo,hi,level-1,sun+gen.sym()*.14f);
  }
 }
 void crown(float x,float y,float depth,float r,float h,C shade,C light,float density=1.f) {
  V center=survey({x,y},depth);float unit=depth/lens;
  int n=int(r*h*.04f)+14;
  for(int i=0;i<n;i++){
   float u=gen.sym(),v=gen.sym();if(u*u+v*v>1.f)continue;
   float w=gen.sym(),j=(4.7f+gen.unit()*10.f)*min(1.f,r/32.f);
   V p=center+V{u*r,v*h,w*r*.5f}*unit;
   float level=gen.sym()*.27f+.10f*u-.22f*v-.05f*w;
   filmback.leaf(film(p),j*.82f,j*.94f,.68f*gen.sym(),mix(shade,light,sat(.30f+level)),.4f*density);
   spray(p,j*unit,shade,light,int(j*j*1.40f),level,density);
  }
 }
 void grow() {
  auto& b=filmback;
  // The gateway seen between the buildings. Behind the silver blinds,
  // individual panes catch a pale (and weakly distorted) view of the garden.
  b.quad(garden,slab(0,0,1600,900),above(0xe5e5e2,0xdbdcc4));
  b.quad(garden,band(488,1130,316,310,343,343),above(0xe7e4e7,0xf1eeee));
  b.quad(garden,band(488,1130,342,336,354,346),above(0x908d96,0x494850));
  b.quad(garden,band(488,1130,351,346,365,361),above(0xbcb9bb,0xd8d5d7));
  for(int i=0;i<83;i++)b.line({490.f+8*i,350-i*.060f},{494.f+8*i,365-i*.060f},1.3f,0x726d72,.056f);
  b.quad(garden,band(488,1130,365,359,370,365),above(0x77767d,0x8e8a8d));
  b.quad(garden,band(488,1130,370,365,380,373),above(0xddd8da,0xe3dcd9));
  b.surface(garden,band(488,1130,380,373,448,445),[](UV p,C){
   float n=22.f*noise(p.x*.035f,p.y*.07f)+10.f*noise(p.x*.12f,p.y*.145f);
   float s=noise(.047f*p.x+noise(.15f*p.x,.22f*p.y)*.50f,.065f*p.y);
   if(p.v<.235f)return mix(C(0x7b777a),C(0xd0ccca),smooth(-.2f,.43f,s))+n*.58f;
   return mix(C(0x55575e),C(0x777972),smooth(-.15f,.2f,s))+n*.5f;
  });
  for(int i=-3;i<4;i++) b.line({804.f+i*59,376},{804.f+i*59,442},2.f,0xc8c4c3,.30f);
  b.quad(garden,band(480,1130,394,390,396,401),above(0xbdbccd,0x99a7b4));
  b.quad(garden,band(480,1130,417,412,420,424),above(0x939fac,0xbcc2cb));
  b.quad(garden,band(480,1130,442,437,462,462),above(0xb9bfce,0x858993));
  // Bright lawn, path and soft cast shadows on the approach.
  b.surface(deck(14.65f),slab(425,447,1255,900),[](UV p,C){
   float edge=(p.y-506.f)*.175f+2.f*noise(.05f*p.x,.080f*p.y);
   float dist=abs(p.x-(809.f+(p.y-620.f)*.024f));
   float n=noise(p.x*.048f,p.y*.059f)+noise(p.x*.145f,p.y*.182f)*.34f;
   C base=mix(C(0x879047),C(0xd0d873),sat(.67f+n*.36f-(p.y-565)*.0018f));
   C gravel=mix(C(0xd7c5b3),C(0xffe0d3),ramp(587,700,p.y))+2.f*n;
   float w=(p.x-805.f)+18.f*noise(.032f*p.x,.145f*p.y)+9.f*noise(.071f*p.x,.4f*p.y);
   float penumbra=curve(w*.037f)*sat(.09f+1.29f*noise(.032f*p.x,.096f*p.y)+.57f*noise(.11f*p.x,.32f*p.y)+.37f*noise(.54f*p.x,.74f*p.y));
   return mix(base,gravel,smooth(edge+1,edge-2,dist)*smooth(612,618,p.y))+(-76.f*penumbra*smooth(629,686,p.y)+4.f*noise(.24f*p.x,.27f*p.y));
  });
  for(int i=0;i<11;i++){
   float x=534.f+gen.unit()*533.f;
   float y=570.f+gen.unit()*42;
   branch(survey({x,y},70.f),V{gen.sym()*.40f,-1.60f,0},.135f,.56f,0x535d2a,0xbfbd70,3,.07f);
  }
  // Tree groups are placed on both sides of the pale path.
  crown(600,451,67,77,54,0x839372,0xe3e4be);
  crown(671,412,65,33,29,0x768166,0xf8edcd);
  crown(700,447,63,50,30,0x63774f,0xcad599);
  crown(960,456,66,94,52,0x687252,0xd4d3b5);
  crown(933,423,62,37,29,0x72784d,0xece6c5);
  crown(1090,453,62,87,43,0x656d44,0xc9cfa6);
  crown(614,557,56,86,86,0x464a24,0xd0bd83);
  crown(948,522,62,94,79,0x707c52,0xe2e2a2);
  crown(977,622,57,69,45,0x879a42,0xdde282);
  crown(757,506,63,72,60,0x727f45,0xe6d698);
  crown(808,513,59,63,70,0x73872e,0xe2e570);
  crown(706,543,56,58,78,0x69673d,0xf2e9ca);
  crown(671,596,52,54,52,0x636742,0xcfc9a5);
  crown(745,622,55,30,51,0x52633e,0xb2b799);
  crown(617,753,56,81,115,0x283416,0x9c9f65);
  crown(682,729,52,48,58,0x646c3e,0xdcdb9f);
  crown(977,743,53,107,94,0x2c300c,0x93964a);
  crown(933,744,52,63,56,0x242c0f,0x838638);
  crown(887,698,51,49,37,0x303510,0x979a4c);
  crown(1039,690,54,66,85,0x464b2d,0xcdd78d);
  // Sun catches the clipped grass verge and the filigree of young oaks.
  crown(736,712,55,29,38,0x80973e,0xcede75,.72f);
  crown(730,781,57,31,26,0x778e36,0xc0ca61,.72f);
  crown(770,571,62,22,43,0x89964a,0xd4d790,.76f);
  crown(860,545,69,22,46,0xa8a654,0xdce492,.77f);
  for(P foot:{P{856,605},P{813,616},P{696,590},P{943,584}}){
   V a=survey(foot,65.f);
   V d={gen.sym()*.20f,-2.05f,0};
   b.line(foot,film(a+d),2.3f,0x4d5029,.87f,1.36f);
   for(int j=0;j<15;j++){
    float t=gen.unit()*.64f+.36f;
    V start=a+d*t,end=start+V{gen.sym()*.65f,-gen.unit()*.62f,.22f*gen.sym()};
    b.line(film(start),film(end),.83f,0x4d5126,.84f,.43f);
    spray(end,.37f,0x68753c,0xc4cd76,74,.24f,.65f);
   }
  }
  for(int i=0;i<1300;i++){
   float x=630.f+gen.unit()*388.f,y=486.f+gen.unit()*141.f;
   if(x>770&&x<905&&y>582)continue;
   float size=.5f+gen.unit()*1.7f;
   C c=gen.unit()>.43f?C(0xfff8de):C(0x5d6546);
   b.leaf({x,y},size*.92f,size,gen.sym(),c,.73f);
  }
  // Cooler foliage in the openings between decks contrasts with the backlit grove.
  for(int i=0;i<5;i++){
   float x=582.f+gen.sym()*11.f;
   branch(survey({x,630.f},55),V{gen.sym()*.24f,-1.f,0},.03f,.22f,0x2a3424,0x8f9866,3,-.13f);
  }
  // Cast shadow on the rose-coloured gravel below the second crossing.
  for(int i=0;i<230;i++){
   float u=gen.sym(),v=gen.sym();
   if(u*u+v*v>1.f)continue;
   float x=839.f+u*35.f,y=759.f+v*12.f+u*4;
   b.leaf({x,y},gen.unit()*6.f+.6f,gen.unit()*2.3f+.6f,gen.sym(),0x684e47,.35f);
  }
  crown(873,744,59,14,32,0x4b4b15,0x8e903d,.72f);
  crown(927,726,58,24,13,0x616a24,0xb7bc69,.95f);
  crown(968,764,57,22,19,0x1e240d,0x4e5829,.67f);
  crown(666,786,49,18,22,0x3b200d,0x6b7b35,.62f);
  crown(691,715,52,41,19,0x76793b,0xdbd7a4,.78f);
  crown(894,512,62,19,30,0xa8ab5f,0xe7e59f,.63f);
  // Sky reflected in the upper panes of the ring.
  for(int i=0;i<124;i++){
   float x=645.f+gen.unit()*331.f;
   float y=379.8f+gen.unit()*10.5f;
   float size=.65f+gen.unit()*3.f;
   b.leaf({x,y},size*1.5f,size*.51f,gen.sym(),0xeae6e3,.38f);
  }
  b.sheet({{650,449},{665,435},{725,429},{726,455}},above(0xcadb96,0xede9a2));
  b.sheet({{650,449},{669,440},{724,438},{727,455}},above(0xffda71,0xf5eab1));
  b.sheet({{622,420},{729,405},{729,419},{630,422}},above(0xcac7ce,0xa8acb9),.43f);
  b.line({728,408},{728,445},1.4,0x546044,.38f);
 }
};
}

#include "eyes.h"
#include "nasal.h"
#include "cartilage.h"
#include "beret.h"
#include "coiffure.h"
#include "fringe.h"
#include "nape.h"
#include "groom.h"
#include "whisker.h"
#include "guard.h"
#include "overlap.h"
#include "sideburn.h"

#include "spectacles.h"

#include "camera.h"
#include "studio.h"
struct Production {
 Model head,body,frames,muzzle;
 Canvas image;

 int shutter;
 studio::LivePortrait actor;
 Production(int width,int quality=2,float light=1):image(width*(quality>=2?2:1)),shutter(quality>=3?3:1),actor(light){
  face::head(head);
  face::nasal(head);face::ear(head);
  face::brows(head);groom::beard(head);groom::silver(head);groom::chinLocks(head);groom::jawWires(head);groom::chinSpray(head);groom::sideburn(head);
  groom::moustache(muzzle);groom::lipSilver(muzzle);groom::overhang(muzzle);groom::lipLocks(muzzle);groom::lipWires(muzzle);groom::lipEdge(muzzle);groom::lipReturn(muzzle);
  size_t first=head.hairs.size();
  bonnet::hair(head);bonnet::guard(head);bonnet::recut(head,first);
  bonnet::feltCap(head);

  actor.bind(head,muzzle);
 }
 void instant(const Action&a,bool centerLit=false){
  image.reset();
  frames.sheets.clear();
  spectacles::build(frames,a);
  Model eyes;
  face::Eye(false,a).build(eyes);face::Eye(true,a).build(eyes);
  Model lip;
  face::oral(lip,a);
  actor.animate(a,head,muzzle,frames,eyes,lip,centerLit);

  image.paint(actor.actor,a,true);
  face::finishLip(lip,image,a);
  image.paint(lip,a,true);
  image.paint(actor.upper,a,true);
  image.paint(eyes,a,true);
  spectacles::lenses(image,a);
  spectacles::coating(image,frames,a);
 }

};
int main(int argc,char**argv){
 auto start=std::chrono::steady_clock::now();
 auto log=[&](int i){fprintf(stderr,"%d %.3fs\n",i,std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count());};
 const int W=768;
 Production shot(W,1);
 log(-1);
 auto& im=shot.image;
 for(int i=0;i<atoi(argv[1]);i++){
  Action a(396.f,(i%17-8)/8.f);
  a.blink=(i/17)/4.f;
  shot.instant(a,i!=0);
  vector<unsigned char> px(W*W*4);
  for(int j=0;j<W*W;j++){
   auto p=limit(im.rgb[j]);px[4*j]=(unsigned char)p.z;px[4*j+1]=(unsigned char)p.y;px[4*j+2]=(unsigned char)p.x;px[4*j+3]=(unsigned char)(255*im.alpha[j]+.5f);
  }
  char file[64];sprintf(file,"build/face%d.raw",i);
  FILE*out=fopen(file,"wb");fwrite(px.data(),4,W*W,out);fclose(out);
  log(i);
 }
}

// One continuous face from the chin to the crown. Shape the nose, lower
// lip and malar plane in the same surface so there are no cheek seams.
void profile(V neck,V x,V y,V z){
 struct Cross{float h,w,back,front;};
 const Cross form[]={{.039f,.011f,.048f,.076f},{.046f,.034f,.023f,.093f},{.054f,.043f,.007f,.101f},
  {.065f,.051f,-.018f,.105f},{.079f,.058f,-.034f,.102f},{.089f,.061f,-.044f,.104f},
  {.101f,.065f,-.056f,.102f},{.114f,.068f,-.064f,.102f},{.127f,.071f,-.072f,.101f},
  {.139f,.072f,-.077f,.101f},{.153f,.075f,-.079f,.104f},{.171f,.076f,-.076f,.101f},
  {.202f,.069f,-.068f,.09f},{.234f,.055f,-.047f,.071f},{.252f,.036f,-.024f,.046f},{.259f,.002f,.009f,.013f}};
 auto at=[&](float angle,float row){
  int j=std::clamp(int(row),0,14);
  float t=sat(row-j),c=cosf(angle),s=sinf(angle);
  auto&a=form[j];auto&b=form[j+1];float h=mix(a.h,b.h,t);
  float u=c*mix(a.w,b.w,t),v=mix(mix(a.back,b.back,t),mix(a.front,b.front,t),.5f+.5f*s);
  float front=ss(.36f,.89f,s);
  float nose=.0117f*pulse((h-.127f)/.026f)+.022f*pulse((h-.11f)/.0102f);
  float cheek=.0047f*pulse((h-.111f)/.017f)*pulse((abs(u)-.036f)/.019f);
  float eye=.0039f*pulse((h-.133f)/.011f)*pulse((abs(u)-.035f)/.018f);
  float lip=.0018f*pulse((h-.088f)/.0048f)*pulse(u/.019f);
  v+=front*(nose*pulse(u/.013f)+cheek-eye+lip);
  return Vert{neck+x*u+y*h+z*v,{},{u,h}};
 };
 vector<Vert> band(49);
 for(int i=0;i<=45;i++){
  float row=i/3.f;
  Vert old,left;
  for(int j=0;j<=48;j++){
   float a=TAU*j/48;
   Vert vertex=at(a,row);
   V vertical=at(a,row+.819f).p-at(a,row-.819f).p;
   V along=at(a+.059f,row).p-at(a-.059f,row).p;
   vertex.n=unit(cross(vertical,along));
   if(i&&j)g.quad(old,band[j],vertex,left,{SKIN,0xa67560,41});
   old=band[j];band[j]=vertex;left=vertex;
  }
 }
 auto p=[&](float a,float b,float c){return neck+x*a+y*b+z*c;};
 for(float dir:{-1.f,1.f}){
  g.curve(p(dir*.016f,.147f,.102f),p(dir*.028f,.151f,.098f),p(dir*.041f,.151f,.09f),
          p(dir*.055f,.144f,.073f),.0018f,.0007f,{HAIR,0x534942},9,4);
  g.curve(p(dir*.019f,.133f,.101f),p(dir*.03f,.131f,.095f),p(dir*.042f,.132f,.089f),
          p(dir*.051f,.134f,.077f),.0011f,.00061f,{HAIR,0x4b403c},8,4);
 }
}

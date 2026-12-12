#pragma once
// Recursively constructed, sunlit broadleaf trees. The same stand is seen in multiple glass surfaces.
struct Garden {
 static constexpr int W=2400,H=600;
 struct Leaf {uint8_t r,g,b;};
 std::vector<Leaf> img;
 unsigned seed=8765526;
 float r(){return rnd(++seed);}
 void ellipse(float x,float y,float a,float b,C k){
  int i0=max(0,int(x-a)),i1=min(W-1,int(x+a)),j0=max(0,int(y-b)),j1=min(H-1,int(y+b));
  if(i0>i1||j0>j1)return;
  Leaf c{(uint8_t)med(k.x,0,255),(uint8_t)med(k.y,0,255),(uint8_t)med(k.z,0,255)};
  for(int j=j0;j<=j1;j++){
   float a1=a*sqrtf(max(0.f,1-sq((j-y)/b)));
   for(int i=max(i0,int(x-a1));i<=min(i1,int(x+a1));i++)img[j*W+i]=c;
  }
 }
 void crown(float x,float y,float rad,C c,int level){
  if(level>0){
   ellipse(x,y,rad*.77f,rad*.86f,c*.89f);
   for(int i=0;i<6;i++){
    float a=PI*2*(i+r())/6,h=rad*(.29f+.37f*r());
    float sunlight=(.3f+.7f*max(0.f,-sinf(a)+.45f*cosf(a)))*r();
    crown(x+h*cosf(a),y+h*sinf(a),(.32f+.25f*r())*rad,c*(.72f+.36f*r())+C{45,42,18}*sunlight,level-1);
   }
  }else{
   ellipse(x,y,rad*.82f,rad,c);
   for(int i=0;i<7;i++){
    float a=PI*2*r(),l=rad*(.6f+.64f*r());
    ellipse(x+l*cosf(a),y+l*sinf(a),.7f+1.6f*r(),.7f+1.6f*r(),c*(.54f+.88f*r())+C{36,31,14}*r());
   }
  }
 }
 Garden():img(W*H){
  for(int j=0;j<H;j++)for(int i=0;i<W;i++)img[j*W+i]={uint8_t(108+j*.22f),uint8_t(154+j*.155f),uint8_t(219+j*.04f)};
  for(int layer=0;layer<3;layer++){
   for(float x=-100;x<=W+100;x+=65+110*r()){
    float h=84+97*r()+layer*49;
    float rad=72+58*r()+layer*5;
    float t=.65f+.6f*r()-.14f*layer;
    C c=mix(C{58,73,47},C{84,87,40},r())*t;
    for(int k=0;k<3;k++){
      float dx=(r()-.5f)*rad*1.4f;
      crown(x+dx,h+rad*.68f+k*rad*.72f,rad,c*(1.17f-k*.10f),3);
    }
   }
  }
 }
 C operator()(float x,float y)const{
  unsigned i=(int)(W*frac(x)),j=(int)med(y*H,0,H-1);
  auto c=img[min(W-1,int(i))+j*W];return C(c.r,c.g,c.b);
 }
};
const Garden& trees(){static Garden canopy;return canopy;}
struct Key { float t,v;};
inline float curve(float t,std::initializer_list<Key> ks){
 auto a=ks.begin();if(t<a->t)return a->v;
 for(auto b=a+1;b<ks.end();a++,b++)if(t<=b->t)return mix(a->v,b->v,(t-a->t)/(b->t-a->t));
 return a->v;
}

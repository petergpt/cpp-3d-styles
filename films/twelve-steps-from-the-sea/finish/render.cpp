// Whole-film finishing and the closing card. Input is full-range raw display RGB.
// Optical effects use the emulsion's local exposure instead of a global overlay.
#include "../street/cinema.h"
#ifdef __APPLE__
#include "type.h"
struct Title{
 Letterpress chinese{"離海十二步","Songti-TC-Regular",280,.268f};
 Letterpress english{"Twelve Steps from the Sea","Baskerville",213,.049f};
 void frame(int w,int h,float t){
  float mt=sm(.01f,.23f,t)*sm(.942f,.711f,t);
  float et=sm(.058f,.277f,t)*sm(.94f,.708f,t);
  vector<unsigned char>x(w*h*3);
  for(int j=0;j<h;j++)for(int i=0;i<w;i++){
   float u=(i+.5f)/w-.5f,v=(j+.5f)/h-.5f;
   float m=0,e=0;
   if(abs(u)<.25f&&abs(v)<.19f)
    for(int a=0;a<3;a++)for(int b=0;b<3;b++){
     float dx=u+(a-1)/float(3*w),dy=v+(b-1)/float(3*h);
     m+=chinese.mask(dx,(dy+.047f)*.50f,.237f)/9;
     e+=english.mask(dx,(dy-.077f)*.50f,.312f)/9;
    }
   float mist=.24f+.76f*gauss((v+.12f)*2.47f)*gauss((u-.045f)*2.43f);
   float base=sm(.0f,.18f,t)*sm(.987f,.70f,t);
   V bg=(V(.008,.018,.021)+V(.014,.021,.021)*mist)*base;
   V warm=V(.93,.85,.679);
   V pale=V(.927,.913,.851);
   V p=bg+warm*(mt*m)+pale*(et*e);
   float grit=1.1f*signedrnd(j*w+i+int(t*4001)*137);
   auto cast=[&](float q){return (unsigned char)clamp(int(q*255+.5f+grit*base),0,255);};
   int k=3*(i+j*w);x[k]=cast(p.x);x[k+1]=cast(p.y);x[k+2]=cast(p.z);
  }
  if(fwrite(x.data(),1,x.size(),stdout)!=x.size())exit(2);
 }
};
#endif
// 10b and 12b have different lenses, light and materials to 10 and 12.
constexpr int SLIVER=110, PACES=112;
struct Print {
 int w,h,n,sx,sy;vector<unsigned char> rgb;
 vector<uint16_t> full;
 vector<V> lt,buf,core,local;
 Print(int W,int H,bool deep):w(W),h(H),n(w*h),sx((w+3)/4),sy((h+3)/4),rgb(n*3),
    full(deep?n*3:0),lt(sx*sy),buf(sx*sy),core(sx*sy),local(sx*sy){}
 void pass(int radius,int step){
  int p=step?sx:1,O=step?sx:sy,I=step?sy:sx;
  for(int i=0;i<O;i++){
   int s=step?i:i*sx;
   auto pix=[&](int k){return lt[s+clamp(k,0,I-1)*p];};
   V a;for(int k=-radius;k<=radius;k++)a+=pix(k);
   float mul=1.f/(2*radius+1);
   for(int j=0;j<I;j++) {
    buf[s+j*p]=a*mul;
    a+=pix(j+1+radius)-pix(j-radius);
   }
  }
  lt.swap(buf);
 }
 void bloom(){
  fill(lt.begin(),lt.end(),V(0));
  fill(local.begin(),local.end(),V(0));
  for(int y=0;y<h;y++)for(int x=0;x<w;x++) {
   int i=3*(x+y*w);V c=V(rgb[i],rgb[i+1],rgb[i+2])/255.f;
   int k=(y/4)*sx+x/4;
   float m=max(c.x,max(c.y,c.z)),l=lum(c);
   // Ink, cloud and grey hair should carry surface detail. Only a bright
   // reflection, exposed sky or an actual lamp should throw much light back.
   float hot=sm(.535f,.97f,m)*sm(.24f,.87f,l*.74f+m*.26f);
   lt[k]+=(c*(V(.48f)+c*.52f))*(hot*(1.f/16.f));
   local[k]+=V(l,l*l,hot)*(1.f/16.f);
  }
  // Local luminance moments gate texture contrast. Suppress the adjustment
  // near high-contrast boundaries and areas already out of focus.
  local.swap(lt);
  int radius=max(1,int(roundf(w*.00071f)));
  for(int i=0;i<4;i++)pass(radius,i&1);
  local.swap(lt);
  for(int i=0;i<4;i++)pass(radius+(i%2==0),i&1);
  core=lt;
  for(int i=0;i<4;i++)pass(radius*(i%2?5:6),i&1);
  for(int i=0;i<sx*sy;i++)lt[i]=lt[i]*V(.039f,.032f,.028f)+core[i]*V(.066,.052,.041);
 }
 V sample(const vector<V>&plane,int x,int y){
  int xi=(x+2)/4,yi=(y+2)/4,a=clamp(xi-1,0,sx-1),b=clamp(xi,0,sx-1),c=clamp(yi-1,0,sy-1),d=clamp(yi,0,sy-1);
  float u=((x+2)%4)*.25f+.125f,v=((y+2)%4)*.25f+.125f;
  return mix(mix(plane[c*sx+a],plane[c*sx+b],u),mix(plane[d*sx+a],plane[d*sx+b],u),v);
 }
 void grade(int id,int f,int count) {
  if(fread(rgb.data(),1,rgb.size(),stdin)!=rgb.size()){fprintf(stderr,"Short RGB %d frame %d\n",id,f);exit(3);}
  bloom();
  float lift=1.f,chroma=1.f,light=.69f,cos4=.111f,temp=0;
  switch(id){
   case 1:lift=1.022f;chroma=1.015f;light=.44f;temp=-.08f;cos4=.094f;break;
   case 2:lift=1.065f;chroma=.952f;light=1.f;cos4=.038f;break;
   case 3:case 11:lift=1.024f;chroma=.988f;light=.53f;cos4=.128f;break;
   case 4:case 5:lift=1.005f;chroma=.946f;light=.44f;cos4=.077f;break;
   case 6:case 8:lift=1.016f;chroma=.959f;light=.79f;cos4=.094f;break;
   case 7:chroma=.953f;light=.86f;cos4=.12f;break;
   case 9:lift=1.041f;chroma=.93f;light=.73f;break;
   case 10:lift=1.024f;chroma=1.01f;light=.54f;break;
   case SLIVER:lift=1.029f;chroma=.985f;light=.39f;cos4=.087f;break;
   case 12:lift=1.02f;chroma=1.02f;light=.78f;break;
   case PACES:lift=1.032f;chroma=.961f;light=.49f;cos4=.084f;break;
   case 13:case 14:lift=1.035f;chroma=.978f;light=.7f;break;
   case 16:{
    float r=sm(count-72.f,count-5.f,f);
    lift=1.008f+.015f*r;chroma=.972f+.007f*r;light=.92f+.01f*r;cos4=.082f+.019f*r;
    break;
   }
   case 15:lift=1.008f;chroma=.972f;light=.92f;cos4=.082f;break;
   case 17:lift=1.023f;chroma=.979f;light=.93f;cos4=.101f;break;
  }
  // Start at full exposure, even on the first decoded frame.
  float fade=id==17?sm(count-1,count-30.f,f):1.f;
  const u32 phase=121711143u*f+1734325u*id;
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int kk=x+y*w,k=3*kk;
   V c=V(rgb[k],rgb[k+1],rgb[k+2])*(1.f/255);
   float a=lum(c);V g=sample(lt,x,y);
   V mean=sample(local,x,y);
   float var=max(0.f,mean.y-mean.x*mean.x);
   float texture=sm(.000014f,.00045f,var)*sm(.0135f,.0026f,var)*sm(.06f,.25f,a)*sm(.91f,.72f,a);
   float detail=clamp(a-mean.x,-.058f,.058f)*texture*(1.f-.88f*mean.z);
   float r2=sq((x+.5f)/w-.51f)*2.52f+sq((y+.5f)/h-.48f)*1.58f;
   float lens=1.f-cos4*(.62f*r2+.53f*r2*r2);
   // Let highlights tend toward the illuminant. In particular, warm metal
   // can catch a neutral glint while its less exposed side stays coloured.
   c=mix(V(a),c,chroma*(1.f-.098f*sm(.69f,.964f,a)));
   c+=V(detail*((id==15||id==16||id==3||id==11||id==2)?.172f:.108f));
   V halo=g*(V(1)-c*.80f)*light;
   // Soft shoulder and a cool silver toe shared by both eras.
   c*=lift*lens;
   float toe=sm(.349f,.011f,a);
   c=c*(1.029f-.063f*toe)+halo-V(.0125,.011,.0105)+V(.012,.021,.0245)*toe;
   c+=V(.012,.005,-.016)*temp*a;
   float fgrain=(rnd(kk+phase)+rnd((kk*19)^phase)-1.f)*(.0046f+.0056f*sm(.06f,.40f,a))*(1.f-.45f*sm(.72f,.96f,a));
   auto expose=[&](float q){
    float clipped=q<.886f?q:.886f+.114f*(1-expf(-(q-.886f)*8.75f));
    return sat((clipped+fgrain)*fade);
   };
   if(full.empty()){
    rgb[k]=uint8_t(expose(c.x)*255+.5f);rgb[k+1]=uint8_t(expose(c.y)*255+.5f);rgb[k+2]=uint8_t(expose(c.z)*255+.5f);
   }else{
    full[k]=uint16_t(expose(c.x)*65535+.5f);full[k+1]=uint16_t(expose(c.y)*65535+.5f);full[k+2]=uint16_t(expose(c.z)*65535+.5f);
   }
  }
  if(full.empty()){
   if(fwrite(rgb.data(),1,rgb.size(),stdout)!=rgb.size())exit(4);
  }else if(fwrite(full.data(),2,full.size(),stdout)!=full.size())exit(4);
 }
};
int main(int argc,char**argv){
 if(argc!=7 && !(argc==8 && string(argv[7])=="--rgb48"))return 64;
 string mode=argv[1];int w=atoi(argv[2]),h=atoi(argv[3]),n=atoi(argv[4]),first=atoi(argv[5]),total=atoi(argv[6]);
 if(mode=="title"){
#ifdef __APPLE__
  Title t;
  for(int i=first;i<first+total;i++)t.frame(w,h,i/float(max(1,n-1)));
#else
  fputs("The bilingual title requires macOS Core Text.\n",stderr);
  return 78;
#endif
 }else{
  int id=mode=="10b"?SLIVER:mode=="12b"?PACES:atoi(argv[1]);
  Print p(w,h,argc==8);
  for(int i=first;i<first+total;i++)p.grade(id,i,n);
 }
}

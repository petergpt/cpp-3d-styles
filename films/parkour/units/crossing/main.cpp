#include "chamber.hpp"
#include <charconv>

inline unsigned char to8(float v){return static_cast<unsigned char>(std::clamp(v+.5f,0.f,255.f));}
inline V sample(const std::vector<V> &im,int w,int h,float x,float y){
 x=std::clamp(x,0.f,w-1.001f);y=std::clamp(y,0.f,h-1.001f);
 int x0=int(x),y0=int(y),idx=y0*w+x0;
 return mix(mix(im[idx],im[idx+1],x-x0),mix(im[idx+w],im[idx+w+1],x-x0),y-y0);
}
bool printFrame(int w,int h,int f,bool cover){
 View v(f,w);float step=1600.f/w;
 if(cover){
  std::vector<unsigned char> pixels(w*h,0);
  for(int j=0;j<h;j++)for(int i=0;i<w;i++){
   float x=(i+.5f)*step,y=(j+.5f)*step;
   pixels[j*w+i]=to8(255.f*edge(roofDist(v.slab,x,y),1.8f));
  }
  return fwrite(pixels.data(),1,pixels.size(),stdout)==pixels.size();
 }
 Film film(w,h);
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  float x=(i+.5f)*step,y=(j+.5f)*step;
  Ray r{v.lens.eye,v.lens.direction(x,y)};
  int n=j*w+i;film.image[n]=room(v,r,x,y,film.z[n]);
 }
 stairs(film,v);
 // Optical low-pass, followed by directional integration of the measured
 // camera velocity. Blur varies across the frame as the camera passes the glass.
 Camera a(f-1),b(f+1);
 float deriv=(f==257||f==334)?1.f:.5f;
 std::vector<V> horizontal(w*h),softened(w*h);
 float leap=smooth(302,314,f);
 float aperture=max(.665f*step,mix(1.13f,1.48f,leap));
 float shutter=.405f+.063f*leap-.235f*smooth(315,332,f);
 int radius=max(1,(int)ceil(aperture*2.55f/step));
 std::vector<float> weights(2*radius+1);
 float sum=0;
 for(int k=-radius;k<=radius;k++)sum+=(weights[k+radius]=exp(-.5f*sq(k*step/aperture)));
 for(float &q:weights)q/=sum;
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  V c;
  for(int k=-radius;k<=radius;k++)c+=film.image[j*w+std::clamp(i+k,0,w-1)]*weights[k+radius];
  horizontal[j*w+i]=c;
 }
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  V c;
  for(int k=-radius;k<=radius;k++)c+=horizontal[std::clamp(j+k,0,h-1)*w+i]*weights[k+radius];
  softened[j*w+i]=c;
 }
 std::vector<unsigned char> output(w*h*3);
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  int n=j*w+i;float x=(i+.5f)*step,y=(j+.5f)*step;
  V world=v.lens.eye+v.lens.direction(x,y)*film.z[n];
  V delta=(b.screen(world)-a.screen(world))*(deriv*shutter/step);
  int taps=std::clamp(1+int(max(abs(delta.x),abs(delta.y))*.54f),2,19);
  V col;
  for(int t=0;t<taps;t++){
   float q=(t+.5f)/taps-.5f;
   col+=sample(softened,w,h,i+delta.x*q,j+delta.y*q);
  }
  col=col*(1.f/taps);
  if(film.z[n]>8.78f){
   // Two mildly separated returns from the parallel sheets of laminated glass.
   float frosted=(1.66f+leap*3.14f)/step;
   V cloud=(sample(softened,w,h,i-frosted,j)+sample(softened,w,h,i+frosted,j)
       +sample(softened,w,h,i,j+frosted)+sample(softened,w,h,i,j-frosted))*.25f;
   float bright=smooth(71,110,col.y);
   col=mix(col,cloud,(.32f+.21f*leap)*bright);
   col=mix(col,sample(softened,w,h,i-2.25f*frosted,j+.7f*frosted),.101f*bright);
   col+=V(1.6f,.9f,-.3f)*smooth(103,147,col.y);
  }
  if(leap>.01f&&x<760){
   float amount=leap*smooth(760,128,x);
   float blur=(3.25f+1.3f*smooth(320,331,f))/step;
   if(film.z[n]>6.7f||film.z[n]==3.15f){
    // Through the turn the lower window falls further behind the focus plane.
    V cloud=(sample(softened,w,h,i-blur,j+.35f*blur)+sample(softened,w,h,i+blur,j-.35f*blur)
       +sample(softened,w,h,i+.35f*blur,j+blur)+sample(softened,w,h,i-.35f*blur,j-blur))*.25f;
    col=mix(col,cloud,amount*.48f);
   }
  }
  float rho=sq((x-800)/800.f)+sq((y-450)/797.f);
  col-=V(22.f,19.f,14.f)*smooth(.9f,1.38f,rho);
  col-=V(6.f,4.f,2.f)*sq(rho);
  col-=V(7.5f,7.4f,6.4f)*leap*smooth(1080,1580,x)*smooth(390,825,y);
  col-=V(2.8f,2.3f,2.8f)*leap*smooth(1200,1590,x)*smooth(610,150,y);
  output[3*n]=to8(col.x);output[3*n+1]=to8(col.y);output[3*n+2]=to8(col.z);
 }
 return fwrite(output.data(),1,output.size(),stdout)==output.size();
}
int main(int argc,char**argv){
 if(argc!=5&&argc!=6)return 2;
 auto number=[](const char* s,int& value){
  auto end=s+std::strlen(s);
  auto parsed=std::from_chars(s,end,value);
  return parsed.ec==std::errc() && parsed.ptr==end;
 };
 int w,h,first,count;
 if(!number(argv[1],w)||!number(argv[2],h)||!number(argv[3],first)||!number(argv[4],count))return 2;
 if(w<32||w>7680||h<2||h>4320||w*9!=h*16||first<257||first>=335||count<1||count>335-first)return 2;
 const bool cover=argc==6;
 if(cover&&std::strcmp(argv[5],"cover"))return 2;
 for(int i=0;i<count;i++)if(!printFrame(w,h,first+i,cover))return 1;
 return std::fflush(stdout)==0?0:1;
}

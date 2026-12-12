#include "canopy.h"
#include "shore.h"
int main(int argc,char**argv){
 if(argc!=7)return 64;
 string shot=argv[1];int W=atoi(argv[2]),H=atoi(argv[3]),T=atoi(argv[4]),start=atoi(argv[5]),count=atoi(argv[6]);
 int m=getenv("SHUTTER")?max(1,atoi(getenv("SHUTTER"))):(W>=2000?3:1);
 for(int i=start;i<start+count;i++){
  vector<V> acc(W*H);
  for(int j=0;j<m;j++){
   float t=(i+.49f*((j+.5f)/m-.5f))/max(1,T-1);
   float jx=m==1?0:fract((j+.5f)*.754877666f)-.5f,jy=m==1?0:fract((j+.5f)*.569840290f)-.5f;
   if(shot=="passage"){
    Crossing f(W,H,t,m,jx,jy);f.paint();for(int k=0;k<W*H;k++)acc[k]+=f.C[k];
   }else if(shot=="shoreline"){
    static const Bronze B;
    Waterprint f(B,W,H,t,jx,jy);f.paint();for(int k=0;k<W*H;k++)acc[k]+=f.C[k];
   }else return 65;
  }
  writeFilm(acc,1.f/m);
 }
 return 0;
}

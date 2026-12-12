#include "rig.h"
#include "shirt.h"
#include "jeans.h"
using namespace pk;
int main(int argc,char**argv){
 if(argc<5)return 2;
 int W=atoi(argv[1]),H=atoi(argv[2]),f0=atoi(argv[3]),n=atoi(argv[4]);
 Motion motion;std::vector<unsigned char> out;
 for(int f=f0;f<f0+n;f++){
  Raster r(W,H); float turn=0;if(auto p=std::getenv("VIEW_OFFSET"))turn=atof(p);
  r.turn=turn*pi/180;
  Pose pose=motion.eval(f,0);
  Body body(r,pose,f);body.render();
  r.rgba(out,pose.size(),.73f);
  if(fwrite(out.data(),1,out.size(),stdout)!=out.size())return 4;
 }return 0;
}

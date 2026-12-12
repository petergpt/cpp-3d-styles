#include "raster.hpp"
#include "stair.hpp"
#include "optics.hpp"
#include <charconv>
#include <climits>

struct Set: Optics {
 using Optics::Optics;
 void draw(){
  shell();
  floor();
  treads();
  outsideWindow();
  rail(1);
  rail(-1);
  // As the hands reach the end of the rail they come around its near face.
  occ=255*(1-gate(396.4f,397.95f,t));
  rail(0);
  occ=0;
  overhead();
  corridor();
  glass();
  voids();
 }
};

static bool number(const char *arg,int &n){
 const char *end=arg+std::strlen(arg);
 auto r=std::from_chars(arg,end,n);
 return r.ec==std::errc()&&r.ptr==end;
}

int main(int argc,char **argv){
 if(argc!=5&&argc!=6)return 2;
 int w,h,f,count;
 if(!number(argv[1],w)||!number(argv[2],h)||!number(argv[3],f)||!number(argv[4],count))return 2;
 if(w<1||h<1||w>INT_MAX/h/3||f<335||f>464||count<0||count>465-f)return 2;
 bool mask=argc==6;
 if(mask&&std::strcmp(argv[5],"cover"))return 2;
 std::vector<uint8_t> clear;
 for(int i=0;i<count;i++){
  if(mask&&f+i>=422){
   if(clear.empty())clear.resize(std::size_t(w)*h);
   if(std::fwrite(clear.data(),1,clear.size(),stdout)!=clear.size())return 1;
   continue;
  }
  Set set(w,h,f+i);
  set.draw();
  if(!set.finish(mask))return 1;
 }
 return std::fflush(stdout)==0?0:1;
}

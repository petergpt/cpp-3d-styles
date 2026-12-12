#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <chrono>
#define pi rainfall_pi
#include "people.h"
using Seconds=std::chrono::duration<double>;
using Clock=std::chrono::steady_clock;
struct Light {
 id<MTLDevice> device;
 id<MTLComputePipelineState> primary,lens;
 id<MTLCommandQueue> queue;
 id<MTLBuffer> exposed,focus,rgb;
 int w,h;
 Light(int w,int h):w(w),h(h) {
  device=MTLCreateSystemDefaultDevice();
  if(!device||!device.supportsRaytracing){fprintf(stderr,"Metal ray tracing unavailable\n");exit(78);}
  NSError* error=nil;
  NSMutableString *str=[NSMutableString string];
  for(NSString* path in @[@"common.metal",@"cloth.metal",@"water.metal",@"photograph.metal"]){
   NSString *part=[NSString stringWithContentsOfFile:path encoding:NSUTF8StringEncoding error:&error];
   if(!part){fprintf(stderr,"%s\n",error.localizedDescription.UTF8String);exit(76);}
   [str appendFormat:@"\n#line 1 \"%@\"\n%@\n",path,part];
  }
  id<MTLLibrary> lib=[device newLibraryWithSource:str options:nil error:&error];
  if(!lib){fprintf(stderr,"%s\n",error.localizedDescription.UTF8String);exit(77);}
  primary=[device newComputePipelineStateWithFunction:[lib newFunctionWithName:@"crossing"] error:&error];
  if(!primary){fprintf(stderr,"%s\n",error.localizedDescription.UTF8String);exit(79);}
  lens=[device newComputePipelineStateWithFunction:[lib newFunctionWithName:@"expose"] error:&error];
  if(!lens){fprintf(stderr,"%s\n",error.localizedDescription.UTF8String);exit(80);}
  queue=[device newCommandQueue];
  size_t n=size_t(w)*h;
  exposed=[device newBufferWithLength:n*16 options:MTLResourceStorageModePrivate];
  focus=[device newBufferWithLength:n*16 options:MTLResourceStorageModePrivate];
  rgb=[device newBufferWithLength:n*3 options:MTLResourceStorageModeShared];
  if(!queue||!exposed||!focus||!rgb)exit(81);
 }
 template<class T> id<MTLBuffer> send(const vector<T>& data){
  if(data.empty())exit(82);
  id<MTLBuffer> item=[device newBufferWithBytes:data.data() length:data.size()*sizeof(T) options:MTLResourceStorageModeShared];
  if(!item)exit(83);
  return item;
 }
 void shoot(Passage& f){
  id<MTLBuffer> xyz=send(f.geo),triangles=send(f.ix),fabrics=send(f.cloth),kind=send(f.gore);
  id<MTLBuffer> people=send(f.tracks),cells=send(f.grid),rain=send(f.rain),first=send(f.first),list=send(f.list);
  MTLAccelerationStructureTriangleGeometryDescriptor* geom=[MTLAccelerationStructureTriangleGeometryDescriptor descriptor];
  geom.vertexBuffer=xyz;geom.vertexFormat=MTLAttributeFormatFloat3;geom.vertexStride=sizeof(Site);
  geom.indexBuffer=triangles;geom.indexType=MTLIndexTypeUInt32;
  geom.triangleCount=f.ix.size()/3;geom.opaque=YES;
  MTLPrimitiveAccelerationStructureDescriptor *info=[MTLPrimitiveAccelerationStructureDescriptor descriptor];
  info.geometryDescriptors=@[geom];
  info.usage=MTLAccelerationStructureUsagePreferFastBuild;
  auto dim=[device accelerationStructureSizesWithDescriptor:info];
  id<MTLAccelerationStructure> bvh=[device newAccelerationStructureWithSize:dim.accelerationStructureSize];
  id<MTLBuffer> scratch=[device newBufferWithLength:dim.buildScratchBufferSize options:MTLResourceStorageModePrivate];
  if(!bvh||!scratch)exit(84);
  id<MTLCommandBuffer> cmd=[queue commandBuffer];
  id<MTLAccelerationStructureCommandEncoder> accel=[cmd accelerationStructureCommandEncoder];
  [accel buildAccelerationStructure:bvh descriptor:info scratchBuffer:scratch scratchBufferOffset:0];
  [accel endEncoding];
  id<MTLComputeCommandEncoder> c=[cmd computeCommandEncoder];
  MTLSize extent=MTLSizeMake(w,h,1),block=MTLSizeMake(8,8,1);
  [c setComputePipelineState:primary];
  [c setBytes:&f.camera length:sizeof(Info) atIndex:0];
  [c setAccelerationStructure:bvh atBufferIndex:1];
  [c setBuffer:xyz offset:0 atIndex:2];[c setBuffer:triangles offset:0 atIndex:3];
  [c setBuffer:fabrics offset:0 atIndex:4];[c setBuffer:kind offset:0 atIndex:5];
  [c setBuffer:people offset:0 atIndex:6];[c setBuffer:cells offset:0 atIndex:7];
  [c setBuffer:focus offset:0 atIndex:8];
  [c dispatchThreads:extent threadsPerThreadgroup:block];
  [c endEncoding];
  c=[cmd computeCommandEncoder];[c setComputePipelineState:lens];
  [c setBytes:&f.camera length:sizeof(Info) atIndex:0];
  [c setBuffer:focus offset:0 atIndex:1];[c setBuffer:exposed offset:0 atIndex:2];
  [c setBuffer:rain offset:0 atIndex:3];[c setBuffer:first offset:0 atIndex:4];
  [c setBuffer:list offset:0 atIndex:5];[c setBuffer:rgb offset:0 atIndex:6];
  [c dispatchThreads:extent threadsPerThreadgroup:block];[c endEncoding];
  [cmd commit];[cmd waitUntilCompleted];
  if(cmd.status!=MTLCommandBufferStatusCompleted){
   fprintf(stderr,"Crossing pass failed %s\n",cmd.error.localizedDescription.UTF8String);exit(85);
  }
 }
 void write(){
  size_t bytes=size_t(w)*h*3;
  if(fwrite(rgb.contents,1,bytes,stdout)!=bytes)exit(1);
 }
};
int main(int argc,char**argv){@autoreleasepool{
 if(argc!=7||strcmp(argv[1],"passage"))return 64;
 int w=atoi(argv[2]),h=atoi(argv[3]),n=atoi(argv[4]),start=atoi(argv[5]),count=atoi(argv[6]);
 int samples=getenv("SHUTTER")?max(1,atoi(getenv("SHUTTER"))):(w>=2000?4:1);
 Light printer(w,h);
 for(int i=start;i<start+count;i++){
  auto begin=Clock::now();int triangles=0,drops=0;
  for(int j=0;j<samples;j++){@autoreleasepool{
   float t=(i+.49f*((j+.5f)/samples-.5f))/max(1,n-1);
   float x=samples==1?0.f:fract((j+.5f)*.754877666f)-.5f;
   float y=samples==1?0.f:fract((j+.5f)*.569840290f)-.5f;
   Passage f(w,h,t,samples,x,y,j);f.make();
   if(f.ix.size()!=f.gore.size()*3||f.ix.empty())return 86;
   triangles=f.ix.size()/3;drops=f.rain.size();
   printer.shoot(f);
  }}
  printer.write();
  if((i-start)%8==0||i==start+count-1)
   fprintf(stderr,"Crossing %d / %d, %d triangles, %d drops, %d samples in %.3f s\n",i+1,n,triangles,drops,samples,Seconds(Clock::now()-begin).count());
 }
 return 0;
}}

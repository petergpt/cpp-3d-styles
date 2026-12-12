#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <cstdio>
#include <string>
#include <algorithm>
#include <vector>
#define main original_scene
#define pi shell_pi
#include "../keepsakes/keepsakes.cpp"
#undef main
#undef pi
#include "pose.h"
struct Site { V p; float kind; V n; float spec; V col; float alpha; };
struct Transfer { V sky; float open; V sun; float visible; };
static_assert(sizeof(Site)==48 && sizeof(Transfer)==32);
struct Config { uint32_t start, queries, pass, seed; };
static void check(id<MTLCommandBuffer> cb) {
    [cb commit];[cb waitUntilCompleted];
    if(cb.status!=MTLCommandBufferStatusCompleted){
        fprintf(stderr,"Metal failed %s\n",cb.error.localizedDescription.UTF8String);exit(4);
    }
}
int main(int argc,char**argv) { @autoreleasepool{
  if(argc!=5){fprintf(stderr,"Usage trace transport.metal output key-rays gather-rays\n");return 1;}
  const int keys=atoi(argv[3]),gather=atoi(argv[4]);
  if(keys<1||keys>1024||gather<1||gather>1024)return 1;
  auto last=chrono::steady_clock::now();
  auto stamp=[&](){auto next=chrono::steady_clock::now();double t=chrono::duration<double>(next-last).count();last=next;return t;};
  id<MTLDevice> device=MTLCreateSystemDefaultDevice();
  if(!device||!device.supportsRaytracing){fprintf(stderr,"Metal ray tracing unavailable\n");return 78;}
  NSError *err=nil;
  NSString *source=[NSString stringWithContentsOfFile:[NSString stringWithUTF8String:argv[1]] encoding:NSUTF8StringEncoding error:&err];
  if(!source){fprintf(stderr,"Shader load %s\n",err.localizedDescription.UTF8String);return 2;}
  id<MTLLibrary> lib=[device newLibraryWithSource:source options:nil error:&err];
  if(!lib){fprintf(stderr,"Shader compile %s\n",err.localizedDescription.UTF8String);return 2;}
  id<MTLComputePipelineState> pipeline=[device newComputePipelineStateWithFunction:[lib newFunctionWithName:@"light"] error:&err];
  if(!pipeline){fprintf(stderr,"%s\n",err.localizedDescription.UTF8String);return 3;}
  fprintf(stderr,"%s RT pipeline ready %.2f s\n",device.name.UTF8String,stamp());
  id<MTLCommandQueue> queue=[device newCommandQueue];
  World world;world.buildTin();settleShells(world);
  size_t count=0, triangles=0;
  for(const auto&m:world.meshes){count+=m.v.size();triangles+=2*m.nx*m.ny;}
  auto buf=[&](size_t n){id<MTLBuffer> r=[device newBufferWithLength:n options:MTLResourceStorageModeShared];if(!r)exit(5);return r;};
  id<MTLBuffer> spots=buf(count*sizeof(Site)),indices=buf(triangles*3*sizeof(uint32_t));
  Site *data=(Site*)spots.contents;
  uint32_t *idx=(uint32_t*)indices.contents;
  uint32_t i=0,j=0;
  for(const auto&m:world.meshes) {
    uint32_t off=i;
    for(const auto&v:m.v) {
      V n=v.n.unit();
      if (n.dot(n)<.1f)n=V(0,0,1);
      if(m.mat==TIN && abs(n.z)<.65f) {if (n.xy().dot(v.p.xy())>0)n=-n;}
      else if(n.z+.24f*n.y<0)n=-n;
      data[i++]={v.p,float(m.mat),n,v.luster,v.color,v.ao};
    }
    for(int y=0;y<m.ny;y++)for(int x=0;x<m.nx;x++){
      uint32_t a=off+x+(m.nx+1)*y,b=a+m.nx+1;
      for(uint32_t k:{a,a+1,b,b,a+1,b+1})idx[j++]=k;
    }
  }
  if(i!=count||j!=triangles*3)return 6;
  world.meshes.clear();
  fprintf(stderr,"%zu points, %zu triangles %.2f s\n",count,triangles,stamp());
  auto *geom=[MTLAccelerationStructureTriangleGeometryDescriptor descriptor];
  geom.vertexBuffer=spots;geom.vertexFormat=MTLAttributeFormatFloat3;geom.vertexStride=sizeof(Site);
  geom.indexBuffer=indices;geom.indexType=MTLIndexTypeUInt32;geom.triangleCount=triangles;geom.opaque=YES;
  auto *desc=[MTLPrimitiveAccelerationStructureDescriptor descriptor];desc.geometryDescriptors=@[geom];
  MTLAccelerationStructureSizes sz=[device accelerationStructureSizesWithDescriptor:desc];
  id<MTLAccelerationStructure> accel=[device newAccelerationStructureWithSize:sz.accelerationStructureSize];
  if(!accel)return 7;
  @autoreleasepool {
   id<MTLBuffer> scratch=[device newBufferWithLength:sz.buildScratchBufferSize options:MTLResourceStorageModePrivate];
   id<MTLCommandBuffer> cb=[queue commandBuffer];
   id<MTLAccelerationStructureCommandEncoder> build=[cb accelerationStructureCommandEncoder];
   [build buildAccelerationStructure:accel descriptor:desc scratchBuffer:scratch scratchBufferOffset:0];
   [build endEncoding];check(cb);
  }
  fprintf(stderr,"BVH %.1f MiB %.2f s\n",double(sz.accelerationStructureSize)/(1<<20),stamp());
  id<MTLBuffer> prev=buf(count*sizeof(Transfer)),dest=buf(count*sizeof(Transfer));
  const uint32_t threads=128;
  double rays=0;
  for(uint32_t pass=0;pass<4;pass++){
    const uint32_t spp=pass==0?keys:pass==1?max(8,gather/3):pass==2?max(8,gather/2):gather;
    const uint32_t chunk=std::min(65536u,std::max(4096u,4194304u/spp));
    rays+=double(count)*spp;
    for(uint32_t k=0;k<count;k+=chunk) @autoreleasepool{
      uint32_t n=std::min((uint32_t)count-k,chunk);
      Config args{k,spp,pass,1093867};
      id<MTLCommandBuffer> cb=[queue commandBuffer];
      id<MTLComputeCommandEncoder> c=[cb computeCommandEncoder];
      [c setComputePipelineState:pipeline];
      [c setBuffer:spots offset:0 atIndex:0];[c setBuffer:indices offset:0 atIndex:1];
      [c setAccelerationStructure:accel atBufferIndex:2];[c setBuffer:prev offset:0 atIndex:3];
      [c setBuffer:dest offset:0 atIndex:4];[c setBytes:&args length:sizeof(args) atIndex:5];
      [c dispatchThreads:MTLSizeMake(n,1,1) threadsPerThreadgroup:MTLSizeMake(threads,1,1)];
      [c endEncoding];check(cb);
    }
    auto swapper=dest;dest=prev;prev=swapper;
    fprintf(stderr,"Pass %u, %u directions per point %.2f s\n",pass,spp,stamp());
  }
  Transfer *rt=(Transfer*)prev.contents;
  int ns[12]={};double direct[12]={},sky[12]={},red[12]={},green[12]={},blue[12]={},vis[12]={};
  for(uint32_t k=0;k<count;k++){
    int mat=(int)data[k].kind;
    float u=rt[k].visible*max(0.f,data[k].n.dot(world.keyDir));
    ns[mat]++;sky[mat]+=rt[k].sky.y;red[mat]+=rt[k].sun.x-u;green[mat]+=rt[k].sun.y-u;
    blue[mat]+=rt[k].sun.z-u;direct[mat]+=u;vis[mat]+=rt[k].visible;
    if(!std::isfinite(rt[k].sky.x+rt[k].sky.y+rt[k].sky.z+rt[k].sun.x+rt[k].sun.y+rt[k].sun.z))return 9;
  }
  for(int m=0;m<12;m++)if(ns[m]){
    double d=1./ns[m];
    fprintf(stderr,"material %2d  sites %7d  sky %.3f  visibility %.3f  direct %.3f  bounce %.4f %.4f %.4f\n",m,ns[m],sky[m]*d,vis[m]*d,direct[m]*d,red[m]*d,green[m]*d,blue[m]*d);
  }
  FILE *out=fopen(argv[2],"wb");if(!out||fwrite(rt,sizeof(Transfer),count,out)!=count||fclose(out)!=0)return 10;
  fprintf(stderr,"Wrote %zu bytes from at most %.1f M ray queries\n",count*sizeof(Transfer),rays/1e6);
  return 0;
}}

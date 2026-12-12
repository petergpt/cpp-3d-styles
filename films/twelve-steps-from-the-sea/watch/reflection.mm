#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
namespace CaseLight {
static void finish(id<MTLCommandBuffer> cb) {
    [cb commit];[cb waitUntilCompleted];
    if(cb.status!=MTLCommandBufferStatusCompleted){
        fprintf(stderr,"Reflection pass failed %s\n",cb.error.localizedDescription.UTF8String);exit(83);
    }
}
class Engine {
    id<MTLDevice> gpu;
    id<MTLComputePipelineState> pipeline, faces;
    id<MTLCommandQueue> queue;
public:
    Engine(){
        gpu=MTLCreateSystemDefaultDevice();
        if(!gpu||!gpu.supportsRaytracing){fprintf(stderr,"Metal ray tracing unavailable\n");exit(78);}
        NSError *error=nil;
        NSString *source=[NSString stringWithContentsOfFile:@"reflection.metal" encoding:NSUTF8StringEncoding error:&error];
        if(!source){fprintf(stderr,"%s\n",error.localizedDescription.UTF8String);exit(84);}
        id<MTLLibrary> lib=[gpu newLibraryWithSource:source options:nil error:&error];
        if(!lib){fprintf(stderr,"%s\n",error.localizedDescription.UTF8String);exit(84);}
        pipeline=[gpu newComputePipelineStateWithFunction:[lib newFunctionWithName:@"reflectWatch"] error:&error];
        if(!pipeline){fprintf(stderr,"%s\n",error.localizedDescription.UTF8String);exit(84);}
        faces=[gpu newComputePipelineStateWithFunction:[lib newFunctionWithName:@"dialSky"] error:&error];
        if(!faces){fprintf(stderr,"%s\n",error.localizedDescription.UTF8String);exit(84);}
        queue=[gpu newCommandQueue];
    }
    void run(const void*xyz,size_t triangles,const void*rays,size_t n,void*out,unsigned samples) {
        id<MTLBuffer> pts=[gpu newBufferWithBytes:xyz length:triangles*3*12 options:MTLResourceStorageModeShared];
        auto *geom=[MTLAccelerationStructureTriangleGeometryDescriptor descriptor];
        geom.vertexBuffer=pts;geom.vertexFormat=MTLAttributeFormatFloat3;geom.vertexStride=12;
        geom.triangleCount=triangles;geom.opaque=YES;
        auto *desc=[MTLPrimitiveAccelerationStructureDescriptor descriptor];desc.geometryDescriptors=@[geom];
        const auto sz=[gpu accelerationStructureSizesWithDescriptor:desc];
        id<MTLAccelerationStructure> accel=[gpu newAccelerationStructureWithSize:sz.accelerationStructureSize];
        id<MTLBuffer> scratch=[gpu newBufferWithLength:sz.buildScratchBufferSize options:MTLResourceStorageModePrivate];
        const size_t bytes=samples?n*16*samples:n*8;
        id<MTLBuffer> in=[gpu newBufferWithBytes:rays length:n*(samples?64:32) options:MTLResourceStorageModeShared];
        id<MTLBuffer> hits=[gpu newBufferWithLength:bytes options:MTLResourceStorageModeShared];
        if(!pts||!accel||!scratch||!in||!hits)exit(85);
        id<MTLCommandBuffer> cb=[queue commandBuffer];
        id<MTLAccelerationStructureCommandEncoder> build=[cb accelerationStructureCommandEncoder];
        [build buildAccelerationStructure:accel descriptor:desc scratchBuffer:scratch scratchBufferOffset:0];
        [build endEncoding];
        id<MTLComputeCommandEncoder> c=[cb computeCommandEncoder];
        [c setComputePipelineState:(samples?pipeline:faces)];
        [c setBuffer:in offset:0 atIndex:0];[c setBuffer:hits offset:0 atIndex:1];
        [c setAccelerationStructure:accel atBufferIndex:2];if(samples)[c setBytes:&samples length:sizeof(samples) atIndex:3];
        [c dispatchThreads:MTLSizeMake(n,1,1) threadsPerThreadgroup:MTLSizeMake(128,1,1)];
        [c endEncoding];finish(cb);
        std::memcpy(out,hits.contents,bytes);
    }
};
void trace(const void*xyz,size_t triangles,const void*beams,size_t count,void*hits,unsigned samples){
    @autoreleasepool {static Engine engine;engine.run(xyz,triangles,beams,count,hits,samples);}
}
}

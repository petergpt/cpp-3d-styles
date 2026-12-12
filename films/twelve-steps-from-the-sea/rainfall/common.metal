#include <metal_stdlib>
#include <metal_raytracing>
using namespace metal;
using namespace raytracing;
struct Site {float4 p,n,uv;};
struct Cut {float4 dye,side,across,marks,fit,wear,model;};
struct Shower {float4 p,stats,rgb;};
struct Downstep {float4 ground,left,right;};
struct Info {float4 eye,forward,right,up,clock,dim;};
constant float pi=3.141592653589793f,tau=6.283185307179586f;
constant uint plain=0xffffffffu;
inline float rnd(uint a){
 a^=a>>16;a*=0x7feb352du;a^=a>>15;a*=0x846ca68bu;a^=a>>16;
 return float(a>>8)*0x1.0p-24f;
}
inline float chash(int x,int y,int seed=0){return rnd(uint(x)*395711893u+uint(y)*1338793621u+uint(seed)*3471735113u);}
inline float sq(float a){return a*a;}
inline float sat(float a){return saturate(a);}
inline float ease(float a){a=sat(a);return a*a*(3.f-2.f*a);}
inline float sm(float a,float b,float v){return ease((v-a)/(b-a));}
inline float glow(float a){return 1.f/(1.f+a*a);}
inline float gauss(float a){return exp(-a*a);}
inline float n2(float x,float y,int s=0){
 int i=int(floor(x)),j=int(floor(y));
 float u=ease(fract(x)),v=ease(fract(y));
 return mix(mix(chash(i,j,s),chash(i+1,j,s),u),mix(chash(i,j+1,s),chash(i+1,j+1,s),u),v);
}
inline float d2(float x,float y,int seed=0){return n2(x,y,seed)-.5f;}
inline float fb(float x,float y,int s=0){
 return d2(x,y,s)*.55f+d2(y*1.74f+x*1.12f,x*1.74f-y*1.12f,s+2)*.29f+d2(4.51f*x,4.51f*y,s+6)*.16f;
}
inline float lum(float3 v){return dot(v,float3(.238f,.692f,.07f));}

#include <metal_stdlib>
#include <metal_raytracing>
using namespace metal;
using namespace raytracing;

// World dimensions in millimetres. Every surface vertex is a receiver.
// Caches store the response to two unit sources before film colour or exposure.
struct Site { float4 position; float4 normal; float4 albedo; };
struct Transfer { float4 sky; float4 sun; };
struct Config { uint start, queries, pass, seed; };
inline float crank(uint a) {
    a^=a>>16; a*=0x7feb352du; a^=a>>15; a*=0x846ca68bu; a^=a>>16;
    return float(a >> 8)*0x1.0p-24f;
}
inline float3 perpendicular(float3 n) {
    return normalize(cross(n, abs(n.z)<.917f?float3(0,0,1):float3(1,0,0)));
}
inline float3 directions(uint j, uint count, float2 shift, float3 n, float3 a, float3 b, bool sunlight) {
    float r2=(float(j)+shift.x)/float(count);
    float r=sqrt(r2), v=fract(float(reverse_bits(j))*0x1.0p-32f+shift.y)*6.283185307f;
    float3 xy=(cos(v)*a+sin(v)*b)*r;
    // A small bright core and light scattered through a damp canopy.
    if (sunlight) {
        // Part of the key still comes straight through the break. The rest
        // reaches the tin over the brighter, wider area of the thinning cloud.
        float width=(j%5u)==0u ? .044f : (.193f+.146f*r2);
        return normalize(n+xy*width);
    }
    return n*sqrt(max(0.f,1-r2))+xy;
}
kernel void light(uint tid [[thread_position_in_grid]],
                  device const Site *p [[buffer(0)]],
                  device const uint *ix [[buffer(1)]],
                  primitive_acceleration_structure scene [[buffer(2)]],
                  device const Transfer *previous [[buffer(3)]],
                  device Transfer *target [[buffer(4)]],
                  constant Config &cfg [[buffer(5)]]) {
    const uint i=tid+cfg.start;
    const bool direct=cfg.pass==0;
    const float3 pointing=normalize(float3(-.59f,-.51f,1.f));
    const float3 n=p[i].normal.xyz;
    const float3 origin=p[i].position.xyz + n*.016f;
    const float3 axis=direct?pointing:n;
    const float3 t=perpendicular(axis), b=cross(axis,t);
    uint h=(i*39862u)^(cfg.seed+cfg.pass*152833u);
    float2 scramble=float2(crank(h),crank(h+9916u));
    intersector<triangle_data> check;
    check.assume_geometry_type(geometry_type::triangle);
    if (direct) check.accept_any_intersection(true);
    float3 sky=0, sun=0;
    float unblocked=0, beam=0;
    const float inv=1.f/float(cfg.queries);
    for (uint j=0;j<cfg.queries;j++) {
        float3 dir=directions(j,cfg.queries,scramble,axis,t,b,direct);
        if (direct && dot(dir,n)<=0.f) continue;
        ray query(origin,dir,.004f,440.f);
        auto hit=check.intersect(query,scene);
        if (direct) {
            if (hit.type==intersection_type::none) {
                unblocked+=1;
                beam+=max(0.f,dot(dir,n));
            }
        } else if (hit.type==intersection_type::none) {
            // Calibrated to unity for an unobstructed horizontal sheet.
            sky+=float3(.943f,.906f,.864f)+float3(.086f,.141f,.204f)*max(dir.z,0.f);
            unblocked+=1;
        } else {
            uint k=3*hit.primitive_id;
            uint a=ix[k], c=ix[k+1], d=ix[k+2];
            float2 st=hit.triangle_barycentric_coord;
            float3 w=float3(1.f-st.x-st.y,st.x,st.y);
            float3 dye=p[a].albedo.xyz*w.x+p[c].albedo.xyz*w.y+p[d].albedo.xyz*w.z;
            float3 face=p[a].normal.xyz*w.x+p[c].normal.xyz*w.y+p[d].normal.xyz*w.z;
            float backed=smoothstep(-.22f,.02f,dot(-dir,face));
            // Only a small part of the outside illumination gets through the
            // thin shell valves and curled slips to their unpainted undersides.
            int mat=int(p[a].position.w+.5f);
            float through=mat==4?.132f:(mat==5||mat==3?.085f:.016f);
            float3 rho=clamp(dye,0.f,.94f)*mix(through,1.f,backed);
            // The pigment colours were calibrated as reflected light.
            // Its matte albedo excludes energy taken by the specular lobe.
            rho*=mat==4?.76f:mat==1||mat==2?.54f:.89f;
            float3 sp=previous[a].sky.xyz*w.x+previous[c].sky.xyz*w.y+previous[d].sky.xyz*w.z;
            float3 kp=previous[a].sun.xyz*w.x+previous[c].sun.xyz*w.y+previous[d].sun.xyz*w.z;
            sky+=rho*sp; sun+=rho*kp;
        }
    }
    Transfer dst;
    if (direct) {
        dst.sky=float4(0.f);
        dst.sun=float4(float3(beam*inv),unblocked*inv);
    } else {
        // The original direct irradiance is carried separately so it is only
        // added once per gather, even on the second and third reflections.
        float vis=previous[i].sun.w;
        float source=vis*max(0.f,dot(n,pointing));
        dst.sky=float4(sky*inv,unblocked*inv);
        dst.sun=float4(sun*inv+source,vis);
    }
    target[i]=dst;
}

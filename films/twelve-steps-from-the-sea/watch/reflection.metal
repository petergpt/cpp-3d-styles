#include <metal_stdlib>
#include <metal_raytracing>
using namespace metal;
using namespace raytracing;
struct Beam {float4 origin, direction, env, coefficient;};
struct Hit {uint primitive;float u,v,distance;};
// The cone follows the reflected eye ray on each frame. The sampling pattern
// remains fixed during the focus pull so the chain cannot glitter at random.
kernel void reflectWatch(uint i [[thread_position_in_grid]],
                         device const Beam *beam [[buffer(0)]],
                         device Hit *hits [[buffer(1)]],
                         primitive_acceleration_structure scene [[buffer(2)]],
                         constant uint &count [[buffer(3)]]) {
    float3 origin=beam[i].origin.xyz;
    float3 r=normalize(beam[i].direction.xyz);
    float3 a=normalize(cross(r,abs(r.y)<.985f?float3(0,1,0):float3(1,0,0)));
    float3 b=cross(r,a);
    float radius=beam[i].origin.w;
    intersector<triangle_data> check;
    check.assume_geometry_type(geometry_type::triangle);
    for(uint k=0;k<count;++k){
        float radial=radius*sqrt(float(k)/float(count));
        float angle=2.39996323f*float(k);
        float3 d=normalize(r+radial*(cos(angle)*a+sin(angle)*b));
        ray query(origin,d,.000017f,.63f);
        auto result=check.intersect(query,scene);
        Hit hit={0xffffffffu,0.f,0.f,0.f};
        if(result.type==intersection_type::triangle){
            float2 w=result.triangle_barycentric_coord;
            hit={result.primitive_id,w.x,w.y,result.distance};
        }
        hits[i*count+k]=hit;
    }
}
struct Dial {float4 point,normal;};
// The supports and the raised hands occlude a patch of bright sky and the
// diffuse fill by different amounts. Sample each footprint separately.
kernel void dialSky(uint i [[thread_position_in_grid]],
                    device const Dial *points [[buffer(0)]],
                    device float2 *visibility [[buffer(1)]],
                    primitive_acceleration_structure scene [[buffer(2)]]) {
    const float3 n=normalize(points[i].normal.xyz);
    const float3 origin=points[i].point.xyz+n*.000012f;
    const float3 sun=normalize(float3(-.82f,.51f,.79f));
    const float3 a=normalize(cross(sun,float3(0,1,0))), b=cross(sun,a);
    const float3 c=normalize(cross(n,abs(n.y)<.95f?float3(0,1,0):float3(1,0,0))),e=cross(n,c);
    intersector<triangle_data> q;
    q.assume_geometry_type(geometry_type::triangle);
    q.accept_any_intersection(true);
    float2 free=float2(0.f);
    constexpr uint count=96;
    for(uint k=0;k<count;++k){
        float y=(float(k)+.5f)/float(count);
        float angle=2.39996323f*float(k);
        float2 xy=sqrt(y)*float2(cos(angle),sin(angle));
        float3 source=normalize(sun+(a*xy.x+b*xy.y)*(.068f+.114f*y*y));
        float3 fill=c*xy.x+e*xy.y+n*sqrt(1.f-y);
        ray primary(origin,source,.000009f,.52f);
        ray ambient(origin,fill,.000009f,.028f);
        if(q.intersect(primary,scene).type==intersection_type::none)free.x+=1.f;
        if(q.intersect(ambient,scene).type==intersection_type::none)free.y+=1.f;
    }
    visibility[i]=free/float(count);
}

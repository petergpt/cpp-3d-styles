#pragma once
namespace CaseLight {
static vector<V> vertices;
static vector<int> materials;
void prepare(const Surface&image,const Set&stage,const Lens&cam){
    vertices.clear();
    materials.clear();
    for(size_t i=0;i<stage.ts.size();++i){
        const T&t=stage.ts[i];
        if(max({t.p.x,t.q.x,t.r.x})< -1.70f||min({t.p.x,t.q.x,t.r.x})>.22f||
           max({t.p.y,t.q.y,t.r.y})<.20f||min({t.p.y,t.q.y,t.r.y})>1.66f||
           max({t.p.z,t.q.z,t.r.z})<-.87f||min({t.p.z,t.q.z,t.r.z})>.48f)continue;
        vertices.insert(vertices.end(),{t.p,t.q,t.r});
        materials.push_back((int)i);
    }

    vector<Receiver> receivers;
    const int w=cam.w,h=cam.h;
    availability.assign(w*h,Terms{-1.f,0.f});
    for(int y=0,i=0;y<h;++y)for(int x=0;x<w;++x,++i){
        if(image.id[i]<0)continue;
        const T&t=stage.ts[image.id[i]];
        if(t.m.k!=DIAL)continue;
        V p=cam.p+cam.ray(x+.5f,y+.5f)/image.inv[i];
        if(p.y>1.02f||p.y<.701f||p.x>-.481f||p.x< -1.02f)continue;
        V n=t.np;
        if(dot(cam.p-p,n)<0)n=-n;
        receivers.push_back({p,i,n,0});
    }
    if(receivers.empty())exit(87);
    vector<Terms> result(receivers.size());
    trace(vertices.data(),materials.size(),receivers.data(),receivers.size(),result.data(),0);
    double vis=0,ao=0;
    for(size_t k=0;k<receivers.size();++k){
        auto val=result[k];
        availability[receivers[k].pixel]=val;
        vis+=val.sun;ao+=val.fill;
    }
    fprintf(stderr,"Dial %zu points, sun %.4f sky %.4f\n",receivers.size(),vis/receivers.size(),ao/receivers.size());
}
void illuminate(Frame&film,const Set&stage,const Grid&grid,const Sunlight&light){
    current=-1;
    if(rays.empty())return;
    vector<Hit> hits(rays.size()*samples);
    trace(vertices.data(),materials.size(),rays.data(),rays.size(),hits.data(),samples);
    size_t local=0;double response=0;double change=0;
    for(size_t i=0;i<rays.size();++i){
        const auto&beam=rays[i];
        V sum;
        for(unsigned j=0;j<samples;j++){
            const auto&h=hits[samples*i+j];
            if(h.primitive==0xffffffffu)continue;
            if(h.primitive>=materials.size())exit(81);
            const auto&t=stage.ts[materials[h.primitive]];
            const float a=1.f-h.u-h.v;
            V p=t.p*a+t.q*h.u+t.r*h.v;
            V n=unit(t.np*a+t.nq*h.u+t.nr*h.v);
            V e=unit(beam.origin-p);
            if(dot(n,e)<0)n=-n;
            // The second hit sees its own material and the same lights and
            // shadows as the primary view. No screen-space occlusion here.
            V c=shade({p,n,e,1.f,.5f},t.m,grid,light);
            float taper=ss(.63f,.34f,h.distance)*ss(.000025f,.00011f,h.distance);
            sum+=(c-beam.fallback)*taper;
            local++;
        }
        V v=film.col[beam.pixel];
        V delta=sum*beam.coefficient*(beam.strength/samples);
        film.col[beam.pixel]=pos(v+delta);
        response+=luma(v);change+=abs(luma(delta));
    }
    fprintf(stderr,"Watch %zu triangles, %zu metal samples, %zu / %zu reflected hits, mean luminance change %.4f\n",
            materials.size(),rays.size(),local,hits.size(),change/max(.001,response));
    rays.clear();
    vector<Terms>().swap(availability);
}
}

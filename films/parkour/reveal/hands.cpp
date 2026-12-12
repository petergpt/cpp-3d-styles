#include "model.hpp"
#include <memory>
#include <iterator>
#include <utility>
#include <initializer_list>
namespace palms {
#include "../units/hands/watch.hpp"
}
namespace study {
void gloves(Sculpt& s,float f){
    palms::Hand pair[2]={{0,f},{1,f}};
    std::unique_ptr<palms::Sculpt> fields[2];
    for(auto& hand:pair){
        if(hand.side&&fields[0])hand.pressThumb(*fields[0]);
        auto& field=fields[hand.side];
        field=std::make_unique<palms::Sculpt>(hand,1.06f);
        auto emit=[&](palms::Vertex v){
            auto p=hand.project(v.p),n=hand.vec(v.n);
            float z=s.cuff[hand.side].z-(p.z-hand.origin.z);
            s.points.push_back({{p.x,p.y,z},{n.x,n.y,-n.z}});
        };
        int base=int(s.points.size());
        auto m=field->mesh();
        for(auto& v:m.v)emit(v);
        for(auto& q:m.quad) s.quad(base+q[0],base+q[1],base+q[2],base+q[3],fingers);
        if(!hand.side)continue;
        palms::watch::draw(hand,[&](auto a,auto b,auto c,int material){
            int i=int(s.points.size());emit(a);emit(b);emit(c);s.faces.push_back({i,i+1,i+2,metal});
        });
        const auto& l=hand.links[6];auto center=palms::mix(l.a,l.b,palms::Hand::bandSeat);
        auto bitangent=palms::cross(l.t,l.n);
        base=int(s.points.size());
        for(int i=0;i<=48;i++)for(int j=0;j<=10;j++){
            float a=pk::tau*i/48,b=pk::tau*j/10;
            auto radial=l.n*cosf(a)+bitangent*sinf(a);
            auto p=center+l.t*(palms::Hand::bandHalfWidth*cosf(b))+radial*(palms::Hand::bandBore+.66f+.66f*sinf(b));
            auto n=palms::norm(l.t*(.29f*cosf(b))+radial*sinf(b));
            emit({p,n});
            if(i&&j){int k=base+11*i+j;s.quad(k-12,k-11,k,k-1,metal);}
        }
    }
}
}

// Transform the head and hair from the portrait and action rigs into
// the same depth units as the garment so the jaw occludes the neck.
#include "model.hpp"
#include "../units/actionhead/camera.hpp"
#include "../units/actionhead/hair.hpp"
namespace study {
static void addSurface(Sculpt& s,const Mesh& m,const Camera& c,const performance::Pose& p,float f,bool close) {
    int first=int(s.points.size());
    float scale=close?p.scale:c.h/232.f;
    auto e=Expression::at(f);
    F lift=2.9f*bell(f-278,6)-1.7f*bell(f-290,4)+2.25f*bell(f-308,6)
       +2.1f*bell(f-367,4)-2.8f*bell(f-393,3)+3.4f*bell(f-400,5)
       -1.6f*bell(f-410,4)+3.8f*bell(f-420,4)-1.7f*bell(f-426,3)
       +2.3f*bell(f-438,5)-2.2f*bell(f-445,3)+3.0f*bell(f-466,4);
    F drag=3.3f*e.air+1.5f*e.glance-2.8f*bell(f-294,8)-1.8f*bell(f-315,7);
    for(auto &v:m.v){
       ::V local=v.p;
       if(!close){
           if(v.flexibility>.5f){
              float spring=smooth(10,92,v.p.z)*smooth(-100,-50,v.p.y);
              float nape=smooth(-28,-89,v.p.z)*smooth(-42,44,v.p.y);
              local+=::V{drag*spring+1.5f*e.glance*nape,-lift*(spring+.36f*nape),
                     1.25f*e.air*spring-1.9f*e.air*nape};
           }else local=::mix(local,e.expression(local),.46f);
       }
       if(!close)local=runningProfile(f,local,v.flexibility>.5f);
       auto q=close?p.screen(local):c.project(local);
       auto n=close?p.rotate(v.n):c.rotate(v.n);
       float offset=close?0:.5f;
       s.points.push_back({{q.x+offset,q.y+offset,s.skull.z-scale*q.z},{n.x,n.y,-n.z}});
    }
    for(auto &patch:m.rows){
        if(patch.part==Hair||patch.U<40||patch.H<15)continue;
        int su=std::max(1,(patch.U+71)/72),sv=std::max(1,(patch.H+37)/38);
        for(int j=0;j<=patch.H;j++)for(int i=0;i<=patch.U;i++){
            auto& q=s.points[first+patch.start+j*(patch.U+1)+i];
            q.u=float(i)/su;q.v=float(j)/sv;
        }
    }
    for(auto &t:m.tri)s.faces.push_back({first+t.i,first+t.j,first+t.k,t.part+5});
}
void cranium(Sculpt&s,float f){
    bool close=f<107||f>=516;
    Camera cam=actionCamera(close?128:f);
    performance::Pose pose(close?f:0);
    Mesh model;
    modelling::Face face(close?f:0,close&&f<107);
    auto move=Expression::at(f);
    if(!close){
        auto& e=face.E;
        e.end=false;
        e.q=mouthDrop(f)+1.7f*breath(f)+.74f*move.effort;
        e.smile=-.11f*move.effort+.04f*move.air;
        e.round=.11f*move.effort+.3f*move.fall;
        e.wide=27.6f-3.f*move.fall-1.8f*move.brace;
        e.brow=.087f*move.brow-.16f*move.focus;
        e.clench=.64f*move.effort+.24f*move.focus+.13f;
        e.alert=move.alarm*.7f+.21f*move.air;
        e.eye=move.open*(6.07f+inBank(f)*2.2f);
        e.look=move.gazeX;e.up=move.gazeY-.21f+inBank(f)*2.58f;
        e.breath=breath(f);e.blink=0;e.teeth=.16f*move.air;
    }
    face.draw(model);
    if(!close)for(auto& q:model.v){
        auto& p=q.p;
        p.z-=1.58f*move.effort*spot(p.x,p.y-74,21,20);
        p.x*=1+.018f*move.effort*smooth(14,67,p.y);
    }
    addSurface(s,model,cam,pose,f,close);
    if(close){
        if(f<107){
            static const Mesh address=[](){Mesh g;silver(g);addressGroom(g);return g;}();
            addSurface(s,address,cam,pose,f,true);
        }else{
            static const Mesh stage=[](){Mesh g;silver(g);return g;}();
            addSurface(s,stage,cam,pose,f,true);
        }
    }else{
        static const Mesh head=sweptHair();
        addSurface(s,head,cam,pose,f,false);
    }
}
}

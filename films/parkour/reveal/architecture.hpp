#pragma once
#include "studio.hpp"
// The line pass uses the same camera path, window reveals and stair profiles
// as the colour shot. Keep each sheet of glass in its own projection.
namespace arcade {
#include "../units/crossing/chamber.hpp"
}
namespace study {
struct Drawing {
    int w=0,h=0;
    std::vector<pk::V> ink;
    explicit Drawing(int f,int width){
        if(f<257||f>=335)return;
        w=width;h=w*9/16;ink.resize(w*h);
        arcade::Film film(w,h);
        arcade::View view(f,w);
        float mm=1600.f/w;
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            float u=(x+.5f)*mm,v=(y+.5f)*mm;
            arcade::Ray ray{view.lens.eye,view.lens.direction(u,v)};
            film.image[y*w+x]=arcade::room(view,ray,u,v,film.z[y*w+x]);
        }
        arcade::stairs(film,view);
        auto value=[&](int i){
            const auto &c=film.image[i];return .32f*c.x+.53f*c.y+.15f*c.z;
        };
        int R=std::max(1,int(w/1830.f+.46f));
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            int i=y*w+x;
            float a=value(i),dep=film.z[i];
            int dx=(x<R||x>=w-R)?0:R,dy=(y<R||y>=h-R)?0:R*w;
            auto segment=[&](int j){
                float gap=abs(film.z[j]-dep),l=abs(value(j)-a);
                return pk::max(.98f*pk::ss(.034f,.32f,gap),
                               .79f*pk::ss(2.85f,26.f,l));
            };
            float rim=max(max(segment(i-dx),segment(i+dx)),max(segment(i-dy),segment(i+dy)));
            float u=(x+.5f)*mm,v=(y+.5f)*mm;
            float fog=ss(4.f,9.1f,dep);
            float elevation=std::clamp((a-68.f)/147.f,0.f,1.27f);
            float spread=sat(1.1f-sq((u-760.f)/1128)-sq((v-472.f)/738));
            arcade::Ray ray{view.lens.eye,view.lens.direction(u,v)};
            // Back wall, glass and plaster soffit have distinct junctions.
            // Lay the pitch of the actual concrete bays on those planes.
            auto p=ray.at(dep);
            bool window=dep==8.9f||dep==4.91f||dep==7.8f||dep==3.15f;
            bool roof=dep==3.05f;
            bool right=abs(p.x-3.91f)<.002f;
            bool behind=abs(p.z)<.001f;
            bool foot=abs(p.y-1.812f)<.0065f;
            if(window)p=ray.X(0.f);
            float fw=(window||right)?abs(ray.d.x):foot?abs(ray.d.y):abs(ray.d.z);
            float su=(window||right)?p.z:p.x,sv=foot?p.z:p.y;
            if(roof){
                // The two ruled edges of the soffit meet at a corner that
                // actually moves with a change of principal ray.
                auto &s=view.slab;
                su=(u-s.x-(v-s.y)*s.leftSlope)/max(400.f,s.right-s.x)*2.71f;
                sv=(s.y-v+s.tilt*(u-s.x)/(s.right-s.x))*.0038f;
            }
            float aa=std::clamp(mm*min(9.f,abs(dep))/(arcade::focal*max(.18f,fw)),.00072f,.071f);
            auto line=[&](float d,float pitch,float r){
                float g=abs(d-roundf(d/pitch)*pitch);
                return ss(r+.65f*aa,r-.65f*aa,g)*min(1.f,r*2.f/aa+.21f)*ss(.15f,.027f,aa/pitch);
            };
            float grid=.34f*line(su-.019f,.52f,.00236f)+.28f*line(sv,.52f,.00236f);
            if(window)grid*=.27f;
            if(!window&&!right&&!roof&&!foot&&!behind){
                // Sculpted stair caps carry closer-spaced transverse curves.
                grid=.36f*line(p.x+.12f,.245f,.00265f)+.34f*line(p.z-.031f,.245f,.00252f)
                    +.35f*line(p.y,.23f,.00265f);
            }
            V body=V{5,12,24}+V{71,101,128}*(elevation*elevation*.68f)+V{13,21,25}*spread;
            body+=V{6,16,19}*(.51f*sat((p.y+.17f)/1.32f));
            float trace=ss(.06f,.56f,rim);
            // Delicate blue-silver pen lines. The rail catches more of the
            // light than the reflected courtyard on the outer surface.
            body+=V{68,111,146}*(grid*(1.f-.54f*fog));
            body+=V{144,173,194}*((.78f*rim+.22f*trace)*(.96f-.54f*fog));
            ink[i]=clamp3(body);
        }
    }
};
} // namespace study

// Reopen the same stair model in the camera at the hand plant. Use its
// metre-scale contact point, surface tags, depth and perspective footprint
// to unwrap the finishes from the floor into a sectional plaster model.
#include "finish.hpp"
namespace stair {
#define main roomMain
#include "../units/descent/descent.cpp"
#undef main
}
namespace study {
using namespace pk;
void stairCut(int f,int w,int h,unsigned char* rgb){
    stair::Frame s(w,h,f);s.arch();
    if(f<=169||f>=250)return;
    const float open=mix(-.25f,10.25f,ss(169,202,f)),
                close=mix(-.58f,10.9f,ss(218,250,f));
    int tap=std::max(1,int(.68f*s.refScale+.6f));
    // Keep the architecture's visibility, glass and natural falloff. Draft the
    // principal joints against the horizontal and vertical datums, in metres.
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        const float rx=(x+.5f-w*.5f)/s.fd,ry=(y+.5f-h*.5f)/s.fd;
        float rr=rx*rx+ry*ry,k=1-rr*(stair::lensK1+stair::lensK2*rr);
        float u=rx*k,v=ry*k;
        int ix=std::clamp(int(s.midX+u*s.fd),tap,s.iw-1-tap);
        int iy=std::clamp(int(s.midY+v*s.fd),tap,s.ih-1-tap),i=iy*s.iw+ix;
        auto q=s.gb[i];auto m=q.m;
        auto dir=s.cam.ray(u,v);float z=1.f/max(.001f,q.iz);
        auto p=s.cam.o+dir*z;
        float d=std::min(9.5f,sqrtf(sq(p.x-.50f)+sq(p.z+.29f)+sq(p.y*.885f)));
        float a=open-d,b=d-close;
        float edge=min(a,b);
        if(edge<-.22f)continue;
        float t=ss(-.067f,.119f,edge);
        unsigned char *dst=rgb+3*(y*w+x);
        V before={float(dst[0]),float(dst[1]),float(dst[2])};
        float luminance=dot(before,{.30f,.58f,.12f});
        // q.u, q.v are the swept profile normal on the curved rail.
        bool rail=(m>=stair::Rail&&m<=stair::RailReturn);
        bool step=m==stair::Tread||m==stair::Tread2;
        bool rise=m==stair::Rise||m==stair::Rise2;
        bool flat=(m==stair::Floor||m==stair::Landing||step||m==stair::RailTop||m==stair::Sill);
        bool isX=m==stair::Right||m==stair::GalleryWall||m==stair::SideGallery||m==stair::Reveal;
        float dx=flat?p.x:isX?p.z:p.x,dy=flat?p.z:p.y;
        float facing=abs(flat?dir.y:isX?dir.x:dir.z);
        if(rail&&!flat){
            dx=(abs(q.u)>abs(q.v))?p.z:p.x;
            facing=abs(q.u*dir.x+q.v*dir.z);
        }
        float foot=std::clamp(z/(s.fd*max(.095f,facing)),.00021f,.12f);
        auto seam=[&](float r,float pitch,float width){
            float margin=width+.26f*foot;
            return ss(margin+.77f*foot,margin-.68f*foot,stair::dist(r,pitch))
                   *ss(.22f,.035f,foot/pitch)*min(1.f,width*2.7f/foot+.2f);
        };
        auto boundary=[&](int j){
            auto other=s.gb[j];
            float diff=abs(other.iz-q.iz)*z;
            return max(ss(.003f,.038f,diff),other.m!=m?.71f:0.f);
        };
        float line=.5f*(max(max(boundary(i-tap),boundary(i+tap)),
                               max(boundary(i-tap*s.iw),boundary(i+tap*s.iw)))+
                         max(max(boundary(i-1),boundary(i+1)),
                             max(boundary(i-s.iw),boundary(i+s.iw))));
        float off=flat?13.f:rise?-31.f:m==stair::RailCove?-24.f:
                  m==stair::ColumnBase?-14.f:m==stair::RailReturn?-7.f:
                  m==stair::Ceiling?-15.f:isX?-22.f:m==stair::Back?-2.f:0.f;
        if(rail&&!flat)off+=q.u*7.f+q.v*12.f;
        float illum=ss(53,221,luminance);
        float shadow=ss(2.6f,8.3f,d)*7.f;
        float stripe=0;
        if(rail){
            // Section rulings follow the round-over and return of each rail.
            stripe=.35f*seam(dx+.15f,.42f,.0019f)+.26f*seam(p.y+.076f,.24f,.0015f);
        }else if(m!=stair::Void){
            stripe=.39f*seam(dx-.038f,.72f,.00245f);
            if(!step&&!rise)stripe+=.39f*seam(dy+.067f,.72f,.00245f);
            if(flat&&!step)stripe+=.10f*(seam(dx-.038f,.18f,.001f)+seam(dy+.067f,.18f,.001f));
        }
        float light=std::clamp(154.f+.64f*(luminance-124.f)+48.f*illum+off-shadow,39.f,248.f);
        V surface={light+7.f,light+3.f,light-5.f};
        surface+=V{-25.f,-10.f,6.f}*ss(219,110,light);
        if(m==stair::Plinth||m==stair::Track||m==stair::RailCove)surface=surface*V{.71f,.78f,.81f};
        if(step)surface+=V{8,9,10}*ss(.059f,0.f,abs(p.z-q.v));
        // A warm model in white day light, with graphite-blue pencil joints.
        V drawn=mix(surface,V{29,53,74},sat(.83f*stripe+.83f*line));
        // Narrow travelling boundary travels over the saddle, around the
        // balustrade and down the risers. Nothing travels in image space.
        float lip=ss(.067f,.005f,abs(edge-.013f));
        V front=mix(before,drawn,t);
        front=mix(front,V{33,58,78}+V{86,104,122}*(.44f*illum+.59f*line),lip*(a<b?.59f:.29f));
        front+=V{53,58,63}*ss(.037f,.0f,abs(edge+.019f));
        for(int c=0;c<3;c++)dst[c]=(unsigned char)std::clamp((&front.x)[c]+.5f,0.f,255.f);
    }
    if(open>.1f&&close<9.1f)settle(rgb,w,h);
}
}

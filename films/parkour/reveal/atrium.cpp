#include "architecture.hpp"
#include "finish.hpp"
namespace study {
void flyCut(int f,int w,int h,unsigned char* rgb,V focus){
    if(f<=260||f>=332)return;
    Drawing room(f,w);
    arcade::View view(f,w);
    const float du=1600.f/w;
    const float start=mix(-.28f,1.56f,ss(260,289,f));
    const float end=mix(-.33f,1.6f,ss(315,332,f));
    // The sweep falls away from the hands, folding around the soffit and
    // the glass. A second plane opens upwards from the second landing.
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        float u=(x+.5f)*du,v=(y+.5f)*du;
        auto &s=view.slab;
        float U=(u-800.f)/1600.f,VV=v/900.f;
        float lean=(v-s.y)*s.leftSlope;
        float fold=(u-s.x-lean)/1600.f;
        float joint=(v-s.y-s.tilt*(u-s.x)/(s.right-s.x))/900.f;
        float r=VV+.52f*abs(U-.022f)+.22f*ss(-.033f,.20f,fold)*ss(.38f,-.05f,joint);
        float settleup=(1-VV)+.45f*abs(U-.08f)+.13f*max(-fold,0.f);
        float d=min(start-r,settleup-end);
        if(d<-.071f)continue;
        float t=ss(-.052f,.051f,d);
        int j=y*w+x;
        auto p=rgb+3*j;
        V base{float(p[0]),float(p[1]),float(p[2])};
        V ink=room.ink[j];
        // Flag the architectural light behind the shoulders of the runner.
        // The flag drifts with the actual centre of the rig through the jump.
        float low=ss(279,289,f)*ss(315,306,f);
        float dist=sq((u-focus.x)/262.f)+sq((v-focus.y)/304.f);
        float flag=ss(1.22f,.028f,dist)*low;
        ink=ink*(1.f-flag*(.18f+.32f*ss(78,147,ink.y)));
        // The physical outlines rise before the reflected light on glass
        // disappears. The sweep is brief, the airborne shape held in ink.
        float lead=ss(.065f,.0f,abs(d-.004f));
        V c=mix(base,ink,t);
        c+=V{41,55,60}*(lead*(.38f+.62f*ss(43,136,ink.y)));
        c+=V{47,57,59}*(ss(.007f,.0f,abs(d+.001f)));
        p[0]=(unsigned char)std::clamp(c.x+.5f,0.f,255.f);
        p[1]=(unsigned char)std::clamp(c.y+.5f,0.f,255.f);
        p[2]=(unsigned char)std::clamp(c.z+.5f,0.f,255.f);
    }
    if(start>0&&end<1.27f)settle(rgb,w,h);
}
}

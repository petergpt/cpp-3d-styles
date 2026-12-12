#pragma once
#include "base.h"
// An advected, vertically compressed field in metres. The sampling positions
// stay fixed in the harbour as the camera moves. Coarser integration for wet
// air, with full resolution for the ridge, buildings, ropes and antennae.
namespace Squall {
inline float field(V p,int seed){
    int j=(int)floorf(p.z);
    return mix(noise(p.x,p.y,j+seed),noise(p.x,p.y,j+1+seed),sm(p.z-j));
}
inline float body(V p){
    return field(p,431)*.56f+field(V(p.z*1.86f+p.y*.83f,p.y*1.86f-p.z*.83f,p.x*2.04f),971)*.278f
          +field(V(p.y*4.12f,p.x*3.73f+p.z*1.59f,p.z*3.73f-p.x*1.59f),151)*.162f;
}
struct Sample {
    V sky, air;
    float rain,veil;
    Sample operator+(const Sample&b)const{return {sky+b.sky,air+b.air,rain+b.rain,veil+b.veil};}
    Sample operator-(const Sample&b)const{return {sky-b.sky,air-b.air,rain-b.rain,veil-b.veil};}
    Sample operator*(float a)const{return {sky*a,air*a,rain*a,veil*a};}
};
inline Sample integrate(V eye,V r,float t){
    r=r/r.z;
    float a=r.x,b=r.y;
    // The light opening is behind the left ridge. The city throws a second,
    // warmer source onto the ragged lower surface of the cloud.
    float west=gaussian((a+.191f)*5.15f);
    float high=ss(.135f,.31f,b);
    V distant=mix(rgb(122,148,157),rgb(53,82,106),high);
    distant+=rgb(84,67,53)*(west*gaussian((b-.178f)*15.f));
    V town=rgb(51,31,17)*(.14f+.69f*gaussian((a+.049f)*7.7f)+.54f*gaussian((a-.217f)*12.9f));
    V sum=0;
    float through=1.f,downpour=0,veils=0;
    // Broad strokes and smaller wind-torn fragments share one extinction
    // integral. A second sample towards the light gives folds real self-shadow.
    for(int i=0;i<14;++i){
        float z=1210.f+262.f*i;
        V p=eye+r*z;
        float adv=4.2f+.0035f*p.y;
        float x=p.x+adv*t;
        float y=p.y+.29f*t;
        float bulk=noise(x*.00193f+p.z*.0004f,p.z*.00266f,147);
        float twist=noise(x*.00411f+p.z*.00184f,p.z*.00481f-y*.002f,516)-.5f;
        float base=418.f+245.f*(bulk-.5f)+81.f*twist+36.f*sinf(.00217f*x+.62f);
        float above=y-base;
        float bank=ss(-103.f,116.f,above)*ss(1330.f,718.f,y);
        if(bank>.003f){
            V q(x*.00234f+twist*.454f,y*.00511f+twist*.289f+bulk*.297f,p.z*.00217f+.12f*bulk);
            float f=body(q);
            float lint=field(q*9.91f+V(f*1.8f,twist*2.7f,bulk),4712);
            float lift=ss(-162,308,above);
            float dense=ss(.36f,.724f,f+.27f*(lint-.5f)+.146f*(lift-.53f));
            float optical=ss(.13f,.286f,b+.096f*(bulk-.52f)+.052f*twist);
            float weight=bank*(.021f+.872f*dense)*(.049f+.855f*optical+.063f*(1-west));
            weight*=1.f-.49f*west*ss(.53f,.831f,bulk+.37f*twist);
            if(weight>.004f){
                float lightPath=body(q+V(-.228f,.311f,.13f));
                float lit=ss(.67f,.226f,lightPath+.173f*(dense-.55f));
                float rim=ss(.91f,.09f,dense)*(.26f+.81f*west);
                float lower=ss(225.f,-61.f,above);
                V l=mix(rgb(20,37,56),rgb(77,109,131),lit*(.51f+.36f*rim));
                l+=rgb(74,95,104)*((.25f+.75f*lit)*rim*.71f);
                l+=town*(lower*(.39f+.77f*lit));
                l+=rgb(68,81,86)*(lower*(.38f+.79f*lit)*(.42f+.73f*west));
                float fissure=ss(.13f,.721f,f-lightPath+.218f);
                l+=rgb(87,103,109)*(fissure*(.263f+.77f*west)*(.31f+.71f*rim));
                l*=.809f+.349f*lint;
                float transmit=expf(-weight);
                sum+=l*(through*(1-transmit));
                through*=transmit;
                veils+=through*lower*weight;
            }
        }
        // Coherent blowing rain fans out below the cloud, with attenuated
        // view through each successive curtain. Wind increases with height.
        if(y<base+58.f&&i%2==0){
            float runoff=(x-y*.217f+twist*27.f);
            float stream=fb(runoff*.00537f,p.z*.0031f+y*.00094f,3211);
            float wisp=noise(runoff*.033f+bulk,p.z*.006f+y*.00361f,771);
            float wash=ss(.437f,.743f,stream+.117f*(wisp-.5f))*ss(base+58.f,base-55.f,y);
            downpour+=wash*(.13f+.096f*bulk);
        }
    }
    float rain=sat(downpour*1.39f),veil=sat(veils);
    V sky=sum+distant*through;
    V scatter=mix(rgb(66,101,124),rgb(99,129,142),sat(.19f+.49f*west+.27f*through));
    scatter+=town*(.18f+.73f*gaussian((b-.082f)*21.f));
    sky=mix(sky,scatter,(.028f+.34f*rain)*ss(.29f,.089f,b));
    return {sky,scatter,rain,veil};
}
struct Bank {
    Image<Sample> map;
    int left,step;
    Bank(const Camera&cam,float t,int xa,int xb){
        step=std::clamp(cam.w/760,2,5);
        left=max(0,xa-step);
        int right=min(cam.w,xb);
        int stride=2+(right-left)/step;
        int lines=2+min(cam.h,(int)(cam.cy+cam.h*.043f))/step;
        map=Image<Sample>(stride,lines);
        for(int y=0;y<lines;y++)for(int x=0;x<stride;x++)
            map(x,y)=integrate(cam.p,cam.ray(left+x*step+.5f,y*step+.5f),t);
    }
    inline Sample at(int x,int y)const{return map.sample(float(x-left)/step,float(y)/step);}
};
}

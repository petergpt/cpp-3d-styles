#pragma once
#include "lane_light.h"
namespace Lane{
inline void focus(Frame&out,const Camera&cam,float t){
    float d=mix(37.f,64.f,ss(.06f,.69f,t));float power=cam.w*.064f;
    Pic src=out.color;
    constexpr float xs[]={.123f,-.527f,.473f,-.24f,.825f,-.746f,.043f,.812f,-.827f,.222f,-.156f,-.526f,.56f,.005f,.937f,-.381f,.046f};
    constexpr float ys[]={.386f,.062f,-.283f,-.632f,.084f,-.046f,-.92f,-.49f,.398f,.843f,.721f,-.73f,.638f,.073f,.183f,.383f,-.428f};
    for(int y=0;y<out.h;y++)for(int x=0;x<out.w;x++){
        float z=out.z(x,y);
        float radius=clip(power*abs(1/max(.03f,z)-1/d),0,cam.w*.004f);
        if(radius<.236f)continue;
        V total=src(x,y)*.93f;float weight=.93f;
        float r=radius*.86f;
        for(int i=0;i<17;i++){
            float u=x+xs[i]*r,v=y+ys[i]*radius;
            int ix=std::clamp(int(u+.5f),0,out.w-1),iy=std::clamp(int(v+.5f),0,out.h-1);
            float zc=out.z(ix,iy);
            float w=zc<z-3.f?.16f:1.f;
            total+=src.sample(u,v)*w;weight+=w;
        }
        out.color(x,y)=mix(src(x,y),total/weight,ss(.236f,.92f,radius));
    }
}
inline void ledge(Frame&out,const Camera&cam,float t,float seconds){
    Stage g(cam,t,seconds);
    V origin(-13.641f,39.21f,-5.08f);
    V u=horizon(.12f),n=cross(u,Y);
    M skin(V(.083,.101,.092),TILES,118,.121f,.088f),edge(V(.114,.142,.156),PAINT);
    V a=origin-u*3.19f,b=origin+u*1.72f;
    g.block((a+b)*.5f-Y*.96f,b-a,Y*2.13f,n*.41f,skin);
    g.block((a+b)*.5f+Y*.151f,b-a+u*.133f,Y*.11f,n*.53f,edge);
    for(int j=0;j<7;j++){
        V p=a+u*(.46f+.691f*j)+Y*.206f;
        flowerpot(g,p,.65f+.254f*h(j,689),5819+j*33);
    }
    V corner=b+Y*.181f;
    g.cyl(corner-Y*2.31f,corner+Y*.61f,.047f,rail,8);
    g.cable(corner+Y*.54f,corner-u*5.4f+Y*.69f,.192f,.031f,iron,18);
    g.cable(corner+Y*.49f,corner-u*5.4f+Y*.625f,.24f,.017f,wire,18);
    for(int k=0;k<2;k++){
        V p=origin-u*(.67f+k*1.29f)+Y*.304f;
        pipe(g,p,p+Y*1.82f,.047f,drain);
        g.cable(p+Y*1.8f,p-u*2.73f+Y*1.78f,.14f,.014f,wire,14);
        for(int j=0;j<4;j++){
            V q=p+Y*(.49f+.28f*j)+u*(j*.046f-.041f);
            vine(g,q,.49f+.23f*h(j,k,257),846+j+24*k,11);
        }
    }
    if(g.surfaces.size()<2)return;
    g.light(origin-u*1.5f+Y*1.23f-n*.96f,V(.97,.418,.115),.97f,4.22f);
    g.light(origin+u*2.46f+Y*1.273f+n*.94f,V(.147,.67,.671),1.24f,4.2f);
    LightGrid grid(g);Layer plate(cam.w,cam.h);
    for(int y=0;y<cam.h;y++)for(int x=0;x<cam.w;x++){
        auto&hit=g.image(x,y);if(!hit.id)continue;
        float z=1/hit.iz;V ray=cam.ray(x+.5f,y+.5f),p=cam.p+ray*z;
        auto&s=g.surfaces[hit.id];
        V c=laneShade(g,s,p,un(-ray),hit.u*z,hit.v*z,.86f,grid);
        c*=.57f;
        float shine=ss(.953f,.99f,noise(p.x*98.21f,p.y*94.78f+seconds*.33f,842));
        plate.c(x,y)=c+V(.51,.72,.74)*shine;plate.a(x,y)=1;
        out.z(x,y)=z;
    }
    float r=cam.w*(.00234f+.00383f*ss(.11f,.81f,t));
    plate.iris(out.color,max(1.f,r));
}
}

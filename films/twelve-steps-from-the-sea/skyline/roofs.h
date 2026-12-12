#pragma once
#include "near.h"
namespace Lane{
inline Camera lens(int w,int h,float t){
    float s=t*5.54f;
    float ease=t*t*(3-2*t),d=.43f*ease+.57f*t;
    float yaw=.235f-.079f*d+.00146f*sinf(s*1.37f+.97f);
    float pitch=-.431f-.171f*d+.00121f*sinf(s*1.71f+.583f);
    float roll=-.0074f+.00216f*sinf(.86f*s)-.0014f*sinf(1.59f*s);
    V origin(-12.61f+d*4.39f,47.7f-3.17f*d+.035f*sinf(1.271f*s),-15.76f+d*5.26f);
    return Camera(w,h,origin,yaw,pitch,roll,.952f+d*.037f,.5f);
}
inline void layout(Stage&g,vector<Vehicle>&vehicles){
    roadway(g,vehicles);
    // Recessed cross streets, rear courtyards and irregular plot depths leave sight lines
    // into the shops and across the backs of the older walk-ups.
    house(g,-30.3f,-9.57f,6.42f,20.91f,4,774,3,true);
    house(g,-26.8f,-7.09f,24.9f,38.65f,9,817,0,true);
    house(g,-46.3f,-28.17f,24.38f,37.91f,16,1974,1);
    house(g,-45.9f,-31.47f,4.19f,20.03f,12,7481,1);
    house(g,-30.1f,-7.32f,51.02f,66.24f,14,3198,1);
    house(g,-28.61f,-6.97f,67.78f,79.21f,8,4319,3);
    house(g,-44.9f,-31.23f,52.41f,78.94f,21,483,2);
    house(g,7.21f,22.88f,4.4f,17.07f,8,1852,2);
    house(g,7.05f,23.1f,18.641f,38.76f,11,634,1);
    house(g,7.83f,20.02f,51.06f,62.49f,8,852,0);
    house(g,6.91f,24.81f,64.78f,79.30f,15,9341,2);
    house(g,26.11f,42.13f,18.31f,36.03f,17,514,2);
    house(g,25.71f,42.07f,51.21f,78.93f,19,1769,1);
    for(int j=0;j<7;j++){
        float z=91.3f+j*17.82f;
        house(g,-24.62f,-7.08f,z,z+16.67f,9+int(12*h(j,87)),1313+j*336,j%4);
        house(g,7.27f,25.3f,z+.24f,z+16.61f,10+int(9*h(j,918)),1855+j*643,(j+2)%4);
    }
    projectingSign(g,1,20.36f,18.16f,2.214f,10.01f,u"海景旅館",V(4.78,.192,.062),V(.024,.006,.003),0,451,.11f);
    projectingSign(g,1,29.37f,9.79f,1.32f,6.21f,u"永安藥房",V(.08,.082,.051),V(.398,1.03,.816),2,546,-.11f);
    projectingSign(g,1,36.41f,14.47f,1.46f,6.42f,u"明興電器",V(1.72,.87,.161),V(.011,.027,.029),1,34,.09f);

    projectingSign(g,1,64.91f,9.91f,1.374f,6.25f,u"東海餅家",V(1.49,.214,.081),V(.018,.009,.003),1,572);
    projectingSign(g,1,75.11f,14.6f,1.87f,8.34f,u"南記冰室",V(.69,1.94,2.89),V(.01,.031,.048),0,723);
    projectingSign(g,-1,29.11f,10.29f,1.57f,7.18f,u"新華理髮",V(.51,.409,.196),V(.016,.049,.038),1,962);
    projectingSign(g,-1,36.5f,15.37f,2.02f,8.61f,u"萬興茶樓",V(.109,2.81,1.331),V(.006,.016,.013),0,893,-.23f);
    projectingSign(g,-1,53.97f,12.41f,1.856f,8.63f,u"同福大廈",V(3.38,.107,.029),V(.021,.004,.003),0,821,.18f);
    projectingSign(g,-1,71.41f,9.11f,1.479f,6.257f,u"祥記茶餐廳",V(.987,.223,.071),V(.161,.123,.072),1,863);
    hongKongPawnbroker(g,{4.07f,13.7f,54.29f},1.598f);
    for(int i=0;i<4;i++)projectingSign(g,i%2?1:-1,97+17.23f*i,8.4f,1.66f,7.31f,i%2?u"永昌藥房":u"新興旅館",(i%3?scarlet:jadeLight)*.39f,V(.023,.012,.009),0,9648+i);
    RNG r(4172);
    for(float z:{18.74f,35.12f,52.41f,68.f}){
        int n=3+r.i(4);float h=r(8.1f,17.2f);
        for(int j=0;j<n;j++){
            V a(-7.91f,h+j*.172f,z+j*.47f),b(7.29f,h+r(-2.67f,1.1f)+j*.09f,z+r(-1.61f,3.83f));
            g.cable(a,b,r(.74f,2.84f),r(.023f,.059f),wire,19);
        }
    }
    for(int j=0;j<3;j++){
        V a(-30.4f,28.1f+j*.19f,18.53f+j*.41f),b(-6.68f,22.79f+j*.194f,27.69f+j*.31f);
        g.cable(a,b,1.87f+j*.21f,.038f+j*.013f,wire,19);
    }
}
inline void render(int w,int h,float t,int ssamp){
    Timer watch;Camera cam=lens(w,h,t);
    Camera mirror=cam;mirror.p.y=-mirror.p.y;mirror.f.y=-mirror.f.y;mirror.r.y=-mirror.r.y;mirror.u.y=-mirror.u.y;
    Stage g(cam.scaled(ssamp),t,t*5.54f),ground(mirror,t,t*5.54f);
    vector<Vehicle> vehicles;
    g.fixedType=true;g.mirror=&ground;layout(g,vehicles);g.mirror=nullptr;
    watch.mark("lane");
    auto reflection=mirrored(ground);watch.mark("reflection");ground.image.reset();ground.surfaces.clear();
    LightGrid lights(g);Frame out(w,h);
    float inv=1.f/sq(float(ssamp));
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        V c=0;float zmin=1e8f;
        for(int i=0;i<ssamp;i++)for(int j=0;j<ssamp;j++){
            int xx=x*ssamp+i,yy=y*ssamp+j;auto&hit=g.image(xx,yy);
            if(!hit.id){c+=rgb(42,71,84);continue;}
            float z=1/hit.iz;zmin=min(z,zmin);
            V ray=g.cam.ray(xx+.5f,yy+.5f),p=g.cam.p+ray*z,e=un(-ray);
            auto&s=g.surfaces[hit.id];V col;
            if(s.m.k==STREET){
                col=streetShade(p,e,g.s,(xx+.5f)/ssamp-.5f,(yy+.5f)/ssamp-.5f,reflection,lights,vehicles);
            }else{
                float occ=1;
                if(z<87&&s.m.k!=GLOW&&s.m.k!=ROOM&&s.m.k!=HAN&&s.m.k!=SIGNBOX)occ=ao(g,xx,yy,z,s.n,ray);
                col=laneShade(g,s,p,e,hit.u*z,hit.v*z,occ,lights);
            }
            c+=atmospheric(col,p,z,g.s);
        }
        out.color(x,y)=c*inv;out.z(x,y)=zmin;
    }
    g.image.reset();reflection.reset();
    drawSpots(out,g,cam);watch.mark("streetshade");
    focus(out,cam,t);ledge(out,cam,t,g.s);rain(out,cam,g.s,1.47f);glow(out.color,1.057f);watch.mark("lens");
    writeFrame(out.color);
    if(getenv("SKYTIME"))fprintf(stderr,"%zu surfaces, %zu lamps\n",g.surfaces.size(),g.lights.size());
}
}

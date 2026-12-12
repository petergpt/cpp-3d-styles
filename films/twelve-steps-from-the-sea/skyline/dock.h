#pragma once
#include "water.h"
// The camera passes under the edge of a rain-blackened wharf. This plane is exposed
// independently through the same lens so distant windows can be seen through the ropes.
struct Layer{
    Pic c;
    Mask a;
    Layer(int w,int h):c(w,h),a(w,h){}
    void iris(Pic&dst,float radius,float stretch=.86f){
        int w=c.w,h=c.h;
        int x0=w,x1=0,y0=h,y1=0;
        for(int y=0;y<h;y++)for(int x=0;x<w;x++)if(a(x,y)>0){
            x0=min(x0,x);x1=max(x1,x);y0=min(y0,y);y1=max(y1,y);
        }
        if(x0>x1)return;
        int r=int(ceilf(radius)),l=max(0,x0-r-2),right=min(w-1,x1+r+2),lo=max(0,y0-r-2),hi=min(h-1,y1+r+2);
        // Each facet of the iris is a horizontal prefix interval in the premultiplied plate.
        int span=right-l+1;
        Pic prefix(span+2,hi-lo+1);Mask alpha(span+2,hi-lo+1);
        for(int y=lo;y<=hi;y++){
            V cs=0;float as=0;
            for(int x=l;x<=right;x++){
                cs+=c(x,y);as+=a(x,y);
                prefix(x-l+1,y-lo)=cs;alpha(x-l+1,y-lo)=as;
            }
        }
        vector<int> chord;float total=0;
        for(int i=-r;i<=r;i++){
            float d=radius*radius-i*i;
            int m=d<0?-1:int(sqrtf(d)*stretch+.45f);
            chord.push_back(m);if(m>=0)total+=2*m+1;
        }
        float inv=1/max(1.f,total);
        for(int y=lo;y<=hi;y++)for(int x=l;x<=right;x++){
            float as=0;V c0=0;
            for(int j=-r;j<=r;j++){
                int m=chord[j+r];if(m<0)continue;
                int yy=std::clamp(y+j,lo,hi)-lo;
                int u=max(x-l-m,0),v=min(span,x-l+m+1);
                c0+=prefix(v,yy)-prefix(u,yy);as+=alpha(v,yy)-alpha(u,yy);
            }
            if(as>.0001f)dst(x,y)=dst(x,y)*(1-sat(as*inv))+c0*inv;
        }
    }
};
inline void pierForeground(Frame&out,const Camera&cam,float t,float seconds){
    if(t>.48f)return;
    Stage g(cam,t,seconds);
    V p={-9.89f,0,14.18f};V u=horizon(-.34f),v=cross(u,Y);
    M iron(rgb(5,14,18),PAINT),green(rgb(10,32,32),PAINT),edge(rgb(26,47,48),PAINT);
    M cable(rgb(5,11,13),PAINT),rope(rgb(47,49,40),CLOTH),brass(rgb(73,51,24),PAINT);
    auto block=[&](V p,float w,float h,float d,M m){g.block(p,u*w,Y*h,v*d,m);};
    // Web, flanges and mismatched plates of a bolted stanchion.
    block(p+Y*9.8f,.31f,12.94f,.51f,green);
    for(float side:{-1.f,1.f}){
        block(p+Y*9.8f+v*.313f*side,.61f,12.94f,.129f,iron);
        block(p+Y*9.8f+v*.359f*side+u*.321f,.043f,12.94f,.074f,edge);
        for(int k=0;k<17;k++){
            V a=p+Y*(6.21f+.566f*k)+v*.416f*side;
            for(int j:{-1,1})g.cyl(a+u*(.204f*j),a+u*(.204f*j)+v*(.067f*side),.058f,edge,6);
        }
    }
    for(float y:{8.32f,9.14f,11.96f,12.73f,14.1f}){
        block(p+Y*y,.839f,.18f,.89f,iron);
        block(p+Y*(y+.091f),.836f,.022f,.92f,edge);
    }
    V eye=p+Y*14.21f;
    g.wire(eye,eye-u*7.84f-Y*6.78f,.53f,green);
    g.wire(eye-u*6,eye+u*3.21f+Y*2.31f,.46f,iron);
    for(int k=0;k<3;k++){
        V a=p+Y*(12.56f+.22f*k)-v*.24f;
        g.cable(a,a-u*7.31f-Y*(1.67f+.481f*k),.83f,.043f+k*.032f,cable,17);
    }
    for(int k=0;k<2;k++){
        V a=eye+u*(.23f+k*.08f)+v*(.44f*k);
        g.cable(a,a+u*5.91f+Y*3.21f,.66f+.14f*k,.033f+k*.012f,cable,14);
    }
    g.cable(eye-v*.42f,eye+u*1.79f-v*.42f-Y*8.4f,.93f,.048f,rope,20);
    g.cable(eye-v*.38f,eye+u*1.69f-v*.38f-Y*8.4f,.91f,.023f,cable,20);
    g.cable(p+Y*9.66f+u*.17f,p+Y*6.71f-u*3.6f,.27f,.095f,rope,21);
    // Salt-stained, caged wharf light under a folded metal shade.
    V lamp=p+Y*12.62f+u*.829f-v*.47f;
    g.cyl(lamp+Y*.43f,lamp+Y*.43f-u*1.04f,.052f,iron,8);
    g.cyl(lamp+Y*.42f,lamp+Y*.19f,.056f,iron,8);
    g.cyl(lamp+Y*.21f,lamp+Y*.094f,.134f,green,16,.284f);
    g.cyl(lamp+Y*.085f,lamp-Y*.28f,.119f,M(V(4.39,1.31,.172),GLOW),16,.101f);
    g.ell(lamp-Y*.261f,{.099,.093,.099},M(V(4.71,1.71,.34),GLOW),10);
    for(int k=0;k<8;k++){
        V a=lamp+horizon(TAU*k/8)*.153f;g.wire(a+Y*.092f,a-Y*.32f,.013f,iron);
        g.wire(a-Y*.32f,lamp-Y*.387f,.016f,iron);
    }
    for(float h:{-.235f,-.036f,.067f})g.rim(lamp+Y*h,X,Z,.154f,.014f,iron,18);
    g.cyl(p+Y*5.84f+u*.46f+v*.21f,p+Y*14.84f+u*.46f+v*.21f,.072f,iron,8);
    if(g.surfaces.size()==1)return;
    Layer layer(cam.w,cam.h);
    for(int j=0;j<cam.h;j++)for(int i=0;i<cam.w;i++){
        auto&a=g.image(i,j);if(!a.id)continue;
        float d=1/a.iz;V dir=cam.ray(i+.5f,j+.5f),P=cam.p+dir*d;
        const auto&s=g.surfaces[a.id];
        V c=marineShade(s,P,un(-dir),a.u*d,a.v*d,d,d/cam.F,seconds);
        if(s.m.k!=GLOW){
            float rust=noise(P.y*8,P.x*25,317),grain=noise(P.y*71,P.x*89,519),run=noise(P.x*17.39f,P.y*.69f,863);
            c*=.31f+.39f*rust+.22f*grain;
            float q=len2(P-lamp);
            float leak=.148f*sat(.21f+dot(s.n,un(lamp-P)))/(.092f+q);
            c+=V(.813,.213,.034)*(leak*(.21f+.47f*grain+.37f*run));
            c+=rgb(54,84,91)*ss(.72f,.94f,run*.6f+grain*.4f)*(.26f+.48f*ss(.06f,.62f,s.n.y));
        }
        layer.c(i,j)=c;layer.a(i,j)=1;
        out.z(i,j)=d;
    }
    layer.iris(out.color,cam.w*.00416f+.5f);
}

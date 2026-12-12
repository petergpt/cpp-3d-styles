#pragma once
#include "base.hpp"
enum Material:uint8_t{EMPTY,WOOL,COLLAR,BINDING,LINING,THREAD,SKIN,EAR,UNDER,BRASS,TORTOISE,GLASS,WATER};
struct Surface{V p,n;float u,v;};
struct Fragment{V n;float u,v;Material m=EMPTY;};
struct ZBuffer{
    const Shot& s;
    vector<float>depth;
    vector<Fragment>pix;
    ZBuffer(const Shot&s):s(s),depth(s.rw*s.h,-1e3f),pix(s.rw*s.h){}
    void triangle(Surface a,Surface b,Surface c,Material m){
        V u=b.p-a.p,v=c.p-a.p;
        float area=u.x*v.y-u.y*v.x;if(abs(area)<1e-6f)return;
        int x0=max(0,(int)ceilf(min({a.p.x,b.p.x,c.p.x}))),x1=min(s.rw-1,(int)floorf(max({a.p.x,b.p.x,c.p.x})));
        int y0=max(0,(int)ceilf(min({a.p.y,b.p.y,c.p.y}))),y1=min(s.h-1,(int)floorf(max({a.p.y,b.p.y,c.p.y})));
        if(x0>x1||y0>y1)return;
        float inv=1.f/area;
        for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
            float tx=x-a.p.x,ty=y-a.p.y,k=(v.y*tx-v.x*ty)*inv,l=(u.x*ty-u.y*tx)*inv;
            if(k<-.000001f||l<-.000001f||k+l>1.000001f)continue;
            int i=y*s.rw+x;float z=a.p.z+u.z*k+v.z*l;
            if(z<=depth[i])continue;
            depth[i]=z;
            V n=uni(a.n+(b.n-a.n)*k+(c.n-a.n)*l);
            if(n.z<0)n=-n;
            pix[i]={n,a.u+(b.u-a.u)*k+(c.u-a.u)*l,a.v+(b.v-a.v)*k+(c.v-a.v)*l,m};
        }
    }
    template<class F>void grid(Material m,F f,int nx,int ny){
        int stride=nx+1;
        vector<Surface> g(stride*(ny+1));
        for(int y=0,i=0;y<=ny;y++)for(int x=0;x<=nx;x++,i++){
            float u=x/(float)nx,v=y/(float)ny;
            g[i]={f(u,v),{},u,v};
        }
        for(int y=0,i=0;y<=ny;y++)for(int x=0;x<=nx;x++,i++){
            V a=g[i+(x<nx)].p-g[i-(x>0)].p,b=g[i+(y<ny)*stride].p-g[i-(y>0)*stride].p;
            g[i].n=uni(cross(a,b));
        }
        for(auto &q:g)q.p=s.project(q.p);
        for(int y=0;y<ny;y++)for(int x=0;x<nx;x++){
            int i=y*stride+x;
            triangle(g[i],g[i+1],g[i+stride],m);
            triangle(g[i+1],g[i+stride+1],g[i+stride],m);
        }
    }
    template<class F>void tube(Material m,F fn,V axis,float width,float height,int nx=44,int ny=12){
        grid(m,[&](float u,float v){
            V p=fn(u),t=uni(fn(min(1.f,u+.001f))-fn(max(0.f,u-.001f)));
            V a=uni(cross(axis,t)),b=cross(t,a);
            return p+a*(width*cosf(two*v))+b*(height*sinf(two*v));
        },nx,ny);
    }
    void ball(Material m,V p,V ax,V ay,V az,int n=32){
        grid(m,[&](float u,float v){float a=u*two,b=(v-.5f)*pi;return p+(ax*cosf(a)+az*sinf(a))*cosf(b)+ay*sinf(b);},n,n/2);
    }
};
void figure(ZBuffer&g){
    auto&s=g.s;auto&head=s.head;auto&coat=s.coat;
    // Worn double-layer mac, with a standing collar doubled back on itself.
    auto coatAt=[&](float a,float u){
        static constexpr V loft[]={{51,-95,42},{84,-112,64},{136,-124,83},{176,-137,96},{197,-153,108},{208,-183,119},{213,-242,126},{211,-323,128}};
        V q=spline(loft,u);float x=sinf(a),z=cosf(a),w=abs(x);
        float drape=ss(.09f,.68f,u),back=ss(-.31f,.6f,z);
        float roll=wave(a*8.1f+.84f*wave(11*u)+u*7.24f)+.54f*wave(15.2f*a-u*6.5f+1.48f*wave(5.9f*u))+.38f*wave(22*a+5.6f*u);
        float seam=a-.971f+.42f*(u-.437f)+.024f*wave(8*u);
        float crease1=bell(seam+.028f,.043f)-1.8f*bell(seam,.018f)+.58f*bell(seam-.033f,.032f);
        float creases=0;
        for(int i=0;i<5;i++){
            float f=(a+.89f-.389f*i)-u*(.18f-.283f*wave(6.81f*i+2.1f))+.071f*wave(6*u+i*5.71f);
            creases+=(bell(f+.052f,.056f)-1.22f*bell(f,.031f))*bell(u-.49f,.294f);
        }
        // Cloth is drawn forward around the right shoulder where she is
        // leaning into the window. The upper fold bunches under the collar.
        float yoke=bell(a-.668f,.51f)*bell(u-.446f,.301f);
        float fold=u-.36f-.29f*(a-.46f)-.027f*wave(8.4f*a)+.012f*s.breath;
        float pinch=(2.44f*bell(fold-.044f,.042f)-3.61f*bell(fold,.023f)+1.99f*bell(fold+.042f,.031f))*yoke;
        float crumple=(1.3f*wave(21.6f*a+11.2f*u)+.58f*wave(39.f*a-8.6f*u+2.4f*wave(4.51f*a)))*yoke;
        float rad=(roll*2.33f+3.93f*creases+1.98f*crease1+pinch+crumple)*(drape+.24f)*back;
        float y=q.y-7.23f*w+7.2f*z+1.84f*roll+1.31f*crease1+1.81f*wave(4.31f*a-.41f)+1.58f*x*s.breath;
        y+=(.82f*pinch+.46f*crumple)+(-4.16f+2.71f*s.brace-1.82f*s.release)*x*drape;
        float sag=(4.f+1.91f*wave(6.61f*u))*bell(a-1.234f,.195f);
        return coat({(q.x+rad)*x,y-sag,(q.z+rad)*z+3*back-2.5f*s.breath*drape});
    };
    g.grid(WOOL,[&](float a,float v){return coatAt((a-.5f)*two,v);},344,155);
    auto collarAt=[&](float a,float v,float bias=0.f){
        float x=sinf(a),z=cosf(a),back=ss(-.41f,.42f,z),side=abs(x);
        float curl=wave(a*4.4f+v*2.9f+1.6f)+.48f*wave(a*9.3f-v*3.1f)+.26f*wave(a*17.1f+v*4.02f);
        float h=-78.2f-6.87f*side-8.9f*ss(-.34f,-.99f,z)+2.36f*wave(a*2.63f+1.16f)+1.5f*curl;
        h+=4.9f*bell(a-1.31f,.38f)-3.1f*bell(a-.531f,.376f);
        h-=bell(a-.296f,.338f)*(2.3f+1.75f*s.up);
        float rib=.8f*bell(v-.922f,.039f)-.68f*bell(v-.89f,.024f);
        float rim=1.51f*bell(v-.033f,.05f)-.85f*bell(v-.083f,.025f);
        float w=bell(v-.43f-.14f*wave(3.17f*a),.121f)-1.21f*bell(v-.63f-.17f*wave(3.17f*a),.069f);
        float biasfold=.7f*bell(v-.63f-.106f*wave(3.61f*a+.275f),.051f)-.46f*bell(v-.67f-.104f*wave(3.61f*a+.275f),.046f);
        float tension=bell(a-.927f-.188f*v,.071f)-.853f*bell(a-.991f-.18f*v,.05f);
        float r=1.77f*curl+1.35f*wave(5.9f*v-1.8f*a)+rib+rim+1.87f*w+bias+.93f*biasfold+1.29f*tension;
        float ridge=a-.72f-.27f*v+.082f*wave(3.6f*v)+.023f*s.follow;
        float pleat=(bell(ridge+.079f,.079f)-1.34f*bell(ridge,.053f)+.72f*bell(ridge-.095f,.071f))*bell(v-.491f,.466f);
        float crinkle=wave(34.f*a+6.f*v+.53f*wave(57.f*a))*(bell(v-.09f,.061f)+.65f*bell(v-.912f,.071f));
        r+=2.5f*pleat+.44f*crinkle+1.6f*bell(a+.28f,.23f)*bell(v-.63f,.111f);
        float y=mix(h,-134.2f+8.4f*side+4.1f*wave(2.1f*a+.55f),v)+1.06f*curl;
        y+=1.66f*pleat+.27f*crinkle+2.5f*v*wave(4.7f*a+1.67f)*back;
        float rx=77.2f+51.6f*v-10.4f*wave(v*pi)+r+4.1f*bell(a-1.37f,.25f);
        float rz=60.8f+47.6f*v-1.3f*wave(pi*v)+r+5.14f*back;
        return coat({rx*x+3.2f*v,y,rz*z+3.9f});
    };
    g.grid(COLLAR,[&](float u,float v){return collarAt((u-.5f)*two,v);},321,94);
    g.grid(LINING,[&](float u,float v){return collarAt((u-.5f)*two,v,-3.7f);},196,14);
    for(int side=0;side<2;side++){
        g.tube(BINDING,[&](float u){return collarAt((u-.5f)*two,float(side),-1.54f);},Y,2.13f,1.51f,306,12);
        g.tube(THREAD,[&](float u){return collarAt((u-.5f)*two,side?.922f:.083f,.091f);},Y,.222f,.235f,593,6);
    }
    g.tube(BINDING,[&](float v){return coatAt(.971f-.42f*(v-.437f)-.024f*wave(8*v)+.007f,v);},X,.91f,.718f,127,9);
    // Rain retained in the waxed twill after boarding.
    Random rain{2251611};
    for(int i=0;i<527;i++){
        float a=rain(-1.31f,1.83f),u=rain(.245f,.728f),v=rain(.019f,.946f);
        float d=.14f+.23f*rain()+.63f*spow(rain(),6.69f);
        bool stand=i%4==0;
        if(i>370){stand=i%3!=1;a=rain(.11f,1.27f);v=i%2?rain(.816f,.979f):rain(.054f,.441f);}
        auto point=[&](float a,float v){return stand?collarAt(a,v):coatAt(a,v);};
        float z=stand?v:u;
        V p=point(a,z),t=uni(point(a+.001f,z)-point(a-.001f,z));
        V b=uni(point(a,z+.001f)-point(a,z-.001f)),n=uni(cross(t,b));
        if(n.y+n.z<0)n=-n;
        g.ball(WATER,p+n*(d*.083f),t*d,b*(d*rain(.819f,1.39f)),n*(d*.638f),9);
    }
    // Neck and swept nape meet at a flexible pivot.
    g.grid(SKIN,[&](float u,float v){
        float a=(u-.5f)*two,x=sinf(a),z=cosf(a);
        float r=38.8f+5.5f*v+2.2f*wave(4*a+.81f*v)+1.45f*wave(8.2f*a+v*3.21f);
        float y=-30-v*111;
        float stretch=x-.436f-.334f*v+.053f*s.turn;
        r+=1.8f*bell(stretch,.167f)-1.11f*bell(stretch-.151f,.084f);
        float line=wave(.837f*y+2.1f*x+2.23f*z+.09f*wave(y*.488f))*.163f;
        float fold=y+75.f-7.82f*x+2.71f*z+1.6f*wave(5.f*a+3.f*v)+1.8f*s.up;
        line+=(.56f*bell(fold-2.1f,2.3f)-.83f*bell(fold,.971f)+.43f*bell(fold+1.87f,1.54f)
              -.411f*bell(fold+9.2f+.76f*wave(4.f*a),1.171f))*ss(-.42f,.28f,z);
        V p={x*(r+line),y,z*(r*1.071f+line)+16+5*v};
        return mix(head(p),coat(p-V(0,0,13)),ss(.01f,.88f,v));
    },173,132);
    static constexpr V skull[]={{18,-97,-50},{39,-86,-30},{50,-73,-18},{57,-57,-9},{62,-38,-2},{66,-18,1},{69,2,2},{71,24,3},{70,44,4},{65,64,7},{55,82,8},{40,96,11},{18,104,13},{.1f,106,13}};
    static constexpr float depth[]={11,38,52,62,70,78,83,87,84,76,65,51,26,1};
    g.grid(SKIN,[&](float u,float v){
        V q=spline(skull,v);float a=(u-.5f)*two;
        float x=sinf(a),z=cosf(a),f=ss(-.17f,-.65f,z);
        float d=3.21f*bell(q.y+28,16)*f-2.63f*bell(q.y+53,13)*f;
        float jowl=q.y+52.f+12.f*z-1.f*wave(a*9.1f);
        d+=ss(-.17f,-.73f,z)*(.96f*bell(jowl,6.f)-.65f*bell(jowl-4.45f,1.56f)+.27f*wave(1.51f*q.y+17.3f*z));
        return head({x*(q.x+d),q.y,q.z+z*spline(depth,v)});
    },189,132);
    for(int side:{-1,1}){
        // The helix curls in toward the concha and widens to a soft lobe.
        auto ear=[&](float angle,float r){
            float k=cosf(angle)*r,l=sinf(angle)*r;
            float y=-22.14f+26.93f*l+1.47f*k+.51f*wave(l*6.7f+1.07f)-1.47f*bell(l+.82f,.235f);
            float z=3.27f+(13.64f+2.87f*l+1.58f*wave(l*4.8f))*k+5.36f*l+.79f*wave(l*6.7f);
            float cartilage=1.68f*bell(r-.864f,.186f)+1.28f*bell(r-.52f-.071f*wave(l*4.1f),.149f)*ss(-.69f,.05f,l);
            cartilage+=1.33f*bell(k-.216f,.24f)*bell(l-.4f,.489f)-1.69f*bell(k+.42f,.36f)*bell(l+.06f,.21f);
            cartilage+=.37f*wave(6.3f*l+2.53f*k)-.62f*bell(l+.49f+.17f*k,.066f);
            float lobe=2.45f*bell(l+.759f,.331f);
            float x=71.14f+2.67f*k+1.61f*l+cartilage+lobe-1.41f*bell(r,.51f);
            return head({side*x,y,z});
        };
        g.grid(EAR,[&](float u,float v){return ear(two*u,v);},112,36);
        g.grid(EAR,[&](float u,float v){return mix(ear(two*u,1),head({61.f*side,-20,5}),v);},112,10);
        g.tube(EAR,[&](float u){return ear(two*u,.881f);},head.x,1.11f,1.27f,109,10);
        // Old acetate temples fade from brown to almost black at the ends.
        const V temple[]={{69.19f,-13.2f,20.5f},{71.1f,1.69f,16.44f},{71.5f,6.43f,9.12f},{72.9f,8.75f,-3.51f},{72.57f,9.38f,-20.25f},{71.32f,8.94f,-39.16f},{69.31f,8.25f,-58.29f},{66.81f,7.71f,-67.21f}};
        auto arm=[&](float u){return head(spline(temple,u)*V(side,1,1));};
        g.tube(TORTOISE,arm,head.x,1.344f,.91f,72,12);
        g.tube(BRASS,[&](float u){return arm(.84f+.046f*u);},head.x,1.511f,1.06f,6,12);
        auto rim=[&](float u){
            float a=u*two;
            return head({side*(41.27f+25.65f*cosf(a)*(1.12f-.12f*sq(cosf(a)))),1.23f+15.11f*sinf(a)*(1.24f-.24f*sq(sinf(a))),-72.41f+4.97f*cosf(a)+1.15f*sinf(a)});
        };
        g.tube(TORTOISE,rim,head.z,.864f,1.07f,107,10);
        if(side==1){
            g.grid(GLASS,[&](float u,float v){return mix(head({41.27f,1.23f,-74.76f}),rim(u),v);},108,8);
        }
        g.ball(BRASS,head({side*74.27f,-44.26f,.61f}),head.x*1.84f,head.y*2.21f,head.z*2.16f,22);
    }
}

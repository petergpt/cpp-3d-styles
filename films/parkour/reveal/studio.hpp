#pragma once
#include "model.hpp"
namespace study {
using namespace pk;
struct Lens {
    V pivot{},frame{800,450,0}; float zoom=1,yaw=0,pitch=0,key=0;
    V right,up,ahead;
    void aim(){
        float a=yaw*pi/180,b=pitch*pi/180;
        right={cosf(a),0,sinf(a)};
        up={sinf(a)*sinf(b),cosf(b),-cosf(a)*sinf(b)};
        ahead=cross(right,up);
    }
    V direction(V v)const{return {dot(v,right),dot(v,up),dot(v,ahead)};}
    V gate(V p)const{return frame+direction(p-pivot)*zoom;}
};
struct Fragment {
    V n;
    float z=1.e7f,wire=0;
    int id=0;
};
struct Studio {
    int w,h,res;
    float mag,mm,pitch,ink;
    V light,lx,ly,halfA,halfB,spoke;
    std::vector<Fragment> buf;
    std::vector<float> depth;
    std::vector<Point> camera;
    std::vector<V> lamps;
    int x0,y0,x1,y1;
    struct Tap{int x,y;float r,inv;};
    Tap ao[36];
    V shadowOrigin;
    Lens lens;
    Studio(int w,int h):w(w),h(h),res(w>1900?2048:1200),mag(w/1600.f),buf(w*h),
       depth(res*res,1.e7f),x0(w),y0(h),x1(0),y1(0){}
    V intoLight(V u)const{
        return V{dot(u,lx),dot(u,ly),-dot(u,light)}*pitch+shadowOrigin;
    }
    // An area light is sampled through a depth atlas generated from the live mesh.
    template<bool isLamp> void triangle(int a,int b,int c,int id){
        int W=isLamp?res:w,H=isLamp?res:h;
        V A=isLamp?lamps[a]:camera[a].p;
        V B=isLamp?lamps[b]:camera[b].p;
        V C=isLamp?lamps[c]:camera[c].p;
        int l=max(0,int(ceilf(min(A.x,min(B.x,C.x)))));
        int r=min(W-1,int(floorf(max(A.x,max(B.x,C.x)))));
        if(r<l)return;
        int t=max(0,int(ceilf(min(A.y,min(B.y,C.y)))));
        int bot=min(H-1,int(floorf(max(A.y,max(B.y,C.y)))));
        if(bot<t)return;
        V b0=B-A,c0=C-A;
        float area=b0.x*c0.y-b0.y*c0.x;
        if(abs(area)<.000008f)return;
        float den=1.f/area;
        float ix=c0.y*den,iy=-c0.x*den,jx=-b0.y*den,jy=b0.x*den;
        float au=0,av=0,bu=0,bv=0,cu=0,cv=0,ud=0,vd=0,wu=0,wv=0;
        if constexpr(!isLamp){
            x0=min(x0,l);y0=min(y0,t);x1=max(x1,r);y1=max(y1,bot);
            au=camera[a].u;av=camera[a].v;
            bu=camera[b].u-au;bv=camera[b].v-av;
            cu=camera[c].u-au;cv=camera[c].v-av;
            float hu=sq(ix*bu+jx*cu)+sq(iy*bu+jy*cu);
            float hv=sq(ix*bv+jx*cv)+sq(iy*bv+jy*cv);
            ud=hu<1.e-12f?0:1.f/sqrtf(hu);
            vd=hv<1.e-12f?0:1.f/sqrtf(hv);
            wu=ss(1.87f*mag,5.5f*mag,ud);
            wv=ss(1.87f*mag,5.5f*mag,vd);
        }
        for(int y=t;y<=bot;y++){
            float i=ix*(l-A.x)+iy*(y-A.y),j=jx*(l-A.x)+jy*(y-A.y);
            int idx=y*W+l;
            for(int x=l;x<=r;x++,idx++,i+=ix,j+=jx){
                if(i<-.00001f||j<-.00001f||i+j>1.00001f)continue;
                float z=A.z+i*b0.z+j*c0.z;
                if constexpr(isLamp){
                    depth[idx]=min(depth[idx],z);
                }else{
                    auto& g=buf[idx];
                    if(z>=g.z)continue;
                    V n=unit(camera[a].n*(1-i-j)+camera[b].n*i+camera[c].n*j,F);
                    if(n.z>0)n=-n;
                    float u=au+i*bu+j*cu,v=av+i*bv+j*cv;
                    float du=ud*abs(u-roundf(u)),dv=vd*abs(v-roundf(v));
                    float lineU=wu*ss(ink+.56f,ink-.42f,du);
                    float lineV=wv*ss(ink+.56f,ink-.42f,dv);
                    g={n,z,max(lineU,lineV),id};
                }
            }
        }
    }
    void expose(const Sculpt& s,Lens view){
        view.aim();lens=view;ink=.50f*mag+.105f;
        mm=mag*s.size*view.zoom;
        light=unit({-.74f+.39f*view.key,-.76f,-.61f-.29f*view.key});
        spoke=unit({.94f,-.35f,+.51f});
        lx=unit(cross(light,Y));ly=cross(lx,light);
        halfA=unit(light+F);halfB=unit(spoke+F);
        pitch=res/(1475.f*mm);
        V pivot=(view.gate(s.chest)+view.gate(s.seat))*(.5f*mag)-V{.5f,.5f,0};
        shadowOrigin={res*.5f,res*.5f,0};
        shadowOrigin-=V{dot(pivot,lx),dot(pivot,ly),-dot(pivot,light)}*pitch;
        camera.reserve(s.points.size());lamps.reserve(s.points.size());
        for(auto&v:s.points){
            auto q=view.gate(v.p)*mag-V{.5f,.5f,0};
            camera.push_back({q,view.direction(v.n),v.u,v.v});
            lamps.push_back(intoLight(q));
        }
        for(auto& t:s.faces)triangle<true>(t.a,t.b,t.c,t.material);
        for(auto& t:s.faces)triangle<false>(t.a,t.b,t.c,t.material);
        for(int i=0;i<36;i++){
            float r=max(1.45f,mm*(1.64f+63.f*sq((i+.45f)/36.f)));
            float a=2.3999632f*i;
            int dx=lroundf(cosf(a)*r),dy=lroundf(sinf(a)*r);
            float d=sqrtf(float(dx*dx+dy*dy));
            ao[i]={dx,dy,d,1.f/d};
        }
    }
    float obscurance(int x,int y,const Fragment&g)const{
        float acc=0;
        for(auto&t:ao){
            int u=x+t.x,v=y+t.y;
            if(unsigned(u)>=unsigned(w)||unsigned(v)>=unsigned(h))continue;
            float dz=buf[v*w+u].z-g.z;
            if(abs(dz)>t.r*9.2f)continue;
            float lambert=(g.n.x*t.x+g.n.y*t.y+g.n.z*dz)/(sqrtf(t.r*t.r+dz*dz)+.15f);
            acc+=pos(lambert-.068f)*ss(9.2f,2.8f,abs(dz)*t.inv);
        }
        return std::clamp(1.f-.063f*acc,.23f,1.f);
    }
    float lightFactor(V p,float ndl)const{
        if(ndl<.01f)return 0;
        V q=intoLight(p);
        float bias=(.95f+1.42f*(1-ndl))*mm*pitch;
        float shadow=0;
        constexpr int S=16;
        static const auto disk=[]{
            std::array<V,S> a;
            for(int i=0;i<S;i++){
                float r=sqrtf((i+.55f)/S),t=i*2.3999632f;
                a[i]=V{r*cosf(t),r*sinf(t),0};
            }
            return a;
        }();
        for(auto& v:disk){
            int x=int(q.x+v.x*5.5f+.5f),y=int(q.y+v.y*5.5f+.5f);
            if(unsigned(x)>=unsigned(res)||unsigned(y)>=unsigned(res))continue;
            float blocker=q.z-depth[y*res+x];
            shadow+=ss(bias,bias+3.2f,blocker);
        }
        return 1.f-.80f*shadow/S;
    }
    // Cavity shading, large key, cool edge light and floor bounce. A grey
    // untextured model and the loop view share the very same depth sample.
    V illuminate(int x,int y,const Fragment&g,float wire)const{
        V n=g.n;
        float ao=obscurance(x,y,g),a=dot(n,light);
        float vis=lightFactor({float(x),float(y),g.z},a);
        float fres=sq(sat(1+n.z));
        float gloss=powf(pos(dot(n,halfA)),g.id==metal?81.f:19.f)*vis;
        float side=pos(dot(n,spoke));
        float edge=powf(pos(dot(n,halfB)),11.f)*(.33f+.67f*fres);
        float back=ss(.82f,.02f,-n.z)*ss(-.35f,.65f,n.x-.28f*n.y);
        float lit=ao*(.36f-.10f*n.y+.068f*pos(n.y))+.629f*pos(a)*vis*(.44f+.56f*ao);
        float sparkle=(g.id==metal?.37f:.104f)*gloss+.336f*side+.161f*back+.28f*edge;
        float albedo=g.id==hair?.84f:g.id==eye?.76f:g.id==metal?.79f:1.f;
        bool detail=g.id==skull||g.id==ear||g.id==eye||g.id==fingers;
        // Raking light reveals the garment. A large frontal card is closer
        // to the face, softening cast shadows under the mouth and eyes.
        float wrap=ss(-.46f,.81f,-n.z-.21f*n.y);
        float rebound=(.50f+.50f*ao)*(.60f+.40f*wrap);
        float clay=detail?.718f*lit+.184f*rebound+.071f:.89f*lit+.083f*rebound+.017f;
        V ivory=V{222,217,208}*(albedo*clay)+V{165,190,217}*(sparkle*ao*(detail?.54f:.83f))+V{13,15,18};
        V tech=V{32,47,64}*(lit+.07f)+V{109,157,193}*(sparkle+.26f*gloss+.12f*fres)+V{8,10,13};
        if(detail||g.id==hair){
            tech+=V{49,56,61}*((g.id==fingers?.63f:.43f)+.45f*lit+.21f*wrap+.26f*fres);
            if(g.id==hair)tech+=V{10,13,14}*(.42f+.65f*fres);
        }
        float w=g.wire*std::clamp(.32f+.67f*ao+.11f*lit,0.f,1.f);
        V line=mix(V{139,180,206},V{245,248,244},ss(0.f,.85f,lit));
        tech=mix(tech,line,.97f*w);
        return clamp3(mix(ivory,tech,wire));
    }
};
}

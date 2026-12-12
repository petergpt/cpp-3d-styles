#include "lighting.hpp"
namespace {
using Clock=chrono::steady_clock;
struct Time{
    Clock::time_point last=Clock::now();
    void report(const char*what){
        auto now=Clock::now();
        if(getenv("PROFILE"))fprintf(stderr," %-13s  %7.1f ms\n",what,chrono::duration<double,milli>(now-last).count());
        last=now;
    }
};
struct Vertex{V p,c;float d;};
struct Segment{int a,next;};
struct Negative{
    const Shot&s;
    ZBuffer&z;
    const Expose&light;
    vector<Sample> image;
    Negative(const Shot&s,ZBuffer&z,const Expose&light):s(s),z(z),light(light),image(s.rw*s.h){}
    void groom(const hair::Groom&g){
        constexpr int bins=1171;
        array<int,bins> first;first.fill(-1);
        vector<Vertex> v(g.fibres.size());
        vector<Segment> seg;seg.reserve(v.size());
        for(auto run:g.locks){
            const auto*f=g.fibres.data()+run.first;
            for(int j=0;j<run.n;j++){
                V p=f[j].p;
                float loose=ss(1.8f,6.f,f[j].frizz),amp=sq(f[j].tip)*(.241f+.051f*f[j].frizz);
                float contact=ss(-45.f,-83.f,p.y)*ss(16.f,64.f,p.z);
                float inertia=(1+.58f*f[j].damp)*s.drag-.49f*s.brace;
                p.x+=amp*(inertia*(1.74f+loose*2.17f)+s.wind*(.212f+.52f*loose)*wave(2.31f*f[j].phase+2.6f*s.sec));
                p.y+=amp*(.624f*s.drag+.311f*loose*s.wind*wave(1.442f*s.sec+f[j].phase));
                p.z+=amp*inertia*1.13f;
                p+=V(1.84f*s.follow,.93f*s.breath-1.49f*s.up,-2.51f*s.follow)*contact;
                V world=s.head(p),screen=s.project(world);
                Vertex&q=v[run.first+j];
                q.p=screen;
                q.d=f[j].width*s.scale/(1-world.z*.000861f);
                if(screen.x<-27.f||screen.y<-27.f||screen.y>s.h+27.f)continue;
                V tan=s.head.vec(uni(f[min(run.n-1,j+1)].p-f[max(0,j-1)].p));
                V n=s.head.vec(uni((p-V(-1.41f,15.36f,8.4f))*V(1.12f,.928f,1.f)));
                q.c=light.hairColor(f[j],tan,p,n);
                if(j==0)continue;
                auto&before=v[run.first+j-1];
                int bucket=clamp(int((screen.z+before.p.z)*1.94f+558),0,bins-1);
                seg.push_back({run.first+j-1,first[bucket]});first[bucket]=int(seg.size()-1);
            }
        }
        for(int k=bins-1;k>=0;k--)for(int i=first[k];i>=0;i=seg[i].next){
            const Vertex&p=v[seg[i].a],&q=v[seg[i].a+1];
            V a=p.p,b=q.p,d=b-a;
            bool horizontal=abs(d.x)>=abs(d.y);
            if(horizontal)line<true>(p,q);else line<false>(p,q);
        }
    }
    inline void lay(int i,float a,float depth,V c){
        auto&v=image[i];
        if(v.a>.998f||depth<z.depth[i])return;
        float w=min(.977f,a)*(1-v.a);
        v.a+=w;v.c+=c*w;
    }
    template<bool horizontal>inline void line(const Vertex&p,const Vertex&q){
        float x0=horizontal?p.p.x:p.p.y,y0=horizontal?p.p.y:p.p.x;
        float x1=horizontal?q.p.x:q.p.y,y1=horizontal?q.p.y:q.p.x;
        float dx=x1-x0,dy=y1-y0;
        if(abs(dx)<.0001f)return;
        int width=horizontal?s.rw:s.h,height=horizontal?s.h:s.rw;
        float inv=1/dx,sl=dy*inv,norm=sqrtf(1+sl*sl);
        float u=min(x0,x1),v=max(x0,x1);
        int lo=max(0,(int)floorf(u+.5f)),hi=min(width-1,(int)floorf(v+.5f));
        for(int x=lo;x<=hi;x++){
            float left=max(u,x-.5f),right=min(v,x+.5f);
            float t=(.5f*(left+right)-x0)*inv,y=mix(y0,y1,t);
            int j=int(floorf(y));if(unsigned(j)>=unsigned(height-1))continue;
            float f=y-j;
            V c=mix(p.c,q.c,t);float dep=mix(p.p.z,q.p.z,t);
            float a=norm*mix(p.d,q.d,t)*(right-left);
            int i=horizontal?x+j*s.rw:x*s.rw+j;
            lay(i,a*(1-f),dep,c);
            lay(i+(horizontal?s.rw:1),a*f,dep,c);
        }
    }
    void expose(){
        for(int y=0,k=0;y<s.h;y++)for(int x=0;x<s.rw;x++,k++){
            auto&v=image[k];
            if(z.pix[k].m!=EMPTY&&v.a<.9999f){
                float f=(1-z.depth[k]*.000861f)/s.scale;
                V p={(x+.5f-s.cx)*f,(s.cy-y-.5f)*f,z.depth[k]};
                float amount=(z.pix[k].m==GLASS)?.108f+.178f*ss(.74f,1.f,z.pix[k].v):1.f;
                v.c+=light.body(p,z.pix[k])*((1-v.a)*amount);v.a+=(1-v.a)*amount;
            }
            if(v.a>.00001f)v.c=develop(v.c/v.a)*v.a;
        }
    }
    void blur(float radius,vector<Sample>&src,vector<Sample>&tmp){
        int m=max(1,int(ceilf(radius*2.62f)));
        vector<float> coeff(m+1);float f=0;
        for(int i=0;i<=m;i++){coeff[i]=ga(i/(radius*1.414214f));f+=coeff[i]*(i?2:1);}
        for(auto &q:coeff)q/=f;
        for(int y=0,k=0;y<s.h;y++)for(int x=0;x<s.rw;x++,k++){
            Sample v=src[k]*coeff[0];
            for(int i=1;i<=m;i++)v+=(src[k-min(i,x)]+src[k+min(i,s.rw-1-x)])*coeff[i];
            tmp[k]=v;
        }
        for(int y=0,k=0;y<s.h;y++)for(int x=0;x<s.rw;x++,k++){
            Sample v=tmp[k]*coeff[0];
            for(int i=1;i<=m;i++)v+=(tmp[k-min(i,y)*s.rw]+tmp[k+min(i,s.h-1-y)*s.rw])*coeff[i];
            src[k]=v;
        }
    }
    void finish(Bytes&plate){
        vector<Sample> temp(image.size());float sc=s.h/1080.f;
        blur(sqrtf(.155f+.402f*sc*sc),image,temp);
        auto defocus=image;
        blur(.54f+1.62f*sc,defocus,temp);
        for(int y=0,k=0;y<s.h;y++)for(int x=0;x<s.rw;x++,k++){
            float u=x/(float)s.w,v=y/(float)s.h;
            float softness=.07f+.649f*ss(.742f,1.064f,v)+.431f*ss(.16f,-.09f,u);
            auto a=mix(image[k],defocus[k],sat(softness));
            if(a.a<.00009f)continue;
            int i=(y*s.w+x)*3;
            V bg=V(plate[i],plate[i+1],plate[i+2])/255;
            V c=a.c+bg*(1-a.a);
            plate[i]=int(sat(c.x)*255+.5f);plate[i+1]=int(sat(c.y)*255+.5f);plate[i+2]=int(sat(c.z)*255+.5f);
        }
    }
};
void render(Shot s,const hair::Groom&g,Bytes&bg){
    Time timer;
    ZBuffer z(s);figure(z);timer.report("wardrobe");
    hair::LightField field(s,g);timer.report("scatter");
    Expose ex(s,field);
    Negative film(s,z,ex);film.groom(g);timer.report("fibres");
    film.expose();film.finish(bg);timer.report("photograph");
}
}
int main(int argc,char**argv){
    signal(SIGPIPE,SIG_DFL);
    if(argc!=7||(strcmp(argv[1],"seat")&&strcmp(argv[1],"proof"))){
        fprintf(stderr,"usage: ./render seat|proof W H TOTAL FIRST COUNT\n");return 2;
    }
    bool proof=!strcmp(argv[1],"proof");
    int w=atoi(argv[2]),h=atoi(argv[3]),total=atoi(argv[4]),first=atoi(argv[5]),count=atoi(argv[6]);
    if(w<48||h<24||first<0||total<1||count<0||count>total-first)return 2;
    Time timer;
    hair::Groom g;timer.report("construction");
    if(getenv("PROFILE"))fprintf(stderr," %zu fibres, %zu vertices\n",g.locks.size(),g.fibres.size());
    Bytes b(size_t(w)*h*3);
    for(int i=first;i<first+count;i++){
        if(!proof){
            if(fread(b.data(),1,b.size(),stdin)!=b.size()){
                fprintf(stderr,"no complete RGB plate for passenger frame %d\n",i);return 3;
            }
        }else{
            for(int y=0,k=0;y<h;y++)for(int x=0;x<w;x++){
                float v=(x*1.33f-y*.44f)/w;
                float a=sinf(v*6.32f)*.33f+.48f;
                b[k++]=26+int(a*43);b[k++]=42+int(a*72);b[k++]=47+int(a*77);
            }
        }
        render(Shot(w,h,i/float(max(1,total-1))),g,b);
        if(fwrite(b.data(),1,b.size(),stdout)!=b.size())return 4;
    }
    return 0;
}

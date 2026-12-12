#include "sequence.h"
#include "finish.h"
namespace {
inline float ga(float x){return expf(-x*x);}
inline float imageScale(){return W/1800.f;}
inline int blurRadius(float px,int level){return max(1,int(px*imageScale()/(1<<level)+.5f));}
inline float paneX(){return seatedView?.087f:.069f;}
inline float centreY(){return seatedView?3.647f:3.742f;}
inline float paneZ(){return 11.718f;}
void velocity(Frame&b,const Lens&l,const Lens&future,RGB&sharp){
    RGB out(W*H);
    constexpr float dx[]={.36f,-.73f,.19f,.59f,-.87f,.0f,.86f,-.38f,.31f,-.51f,.79f,.197f,-.345f,.618f,-.26f,.934f,-.469f};
    constexpr float dy[]={-.86f,.29f,.43f,-.29f,-.28f,.03f,.34f,.83f,-.52f,-.53f,.64f,-.388f,.637f,.276f,-.453f,.163f,.545f};
    float scale=imageScale();
    // Integrate the fast opposing car and high-resolution exterior as contiguous strips of shutter time.
    // Sparse taps along a 120-pixel path would split every thin window upright.
    RGB sums;
    bool moving=W>=1280||tramFirst>=0||vehicleStart>=0;
    if(moving){
        sums.resize((W+1)*H);
        for(int y=0;y<H;y++){
            int j=y*(W+1);
            for(int x=0;x<W;x++)sums[j+x+1]=sums[j+x]+b.col[y*W+x];
        }
    }
    auto drift=[](float mask){return mask<.5f?0.f:mask>1.5f?6.712f:4.2f;};
    // A shutter interval straddling a rider and the far window must not
    // suddenly halve at the rider's outline. Filter inverse depth and
    // projected speed over that footprint. The actual street, passengers
    // and occlusion buffer remain untouched.
    RGB motion;
    int mw=(W+3)/4,mh=(H+3)/4;
    if(tramFirst>=0){
        motion.resize(mw*mh);
        for(int y=0;y<mh;y++)for(int x=0;x<mw;x++){
            V sum;
            for(int j=0;j<4;j++){
                int row=min(4*y+j,H-1)*W;
                for(int i=0;i<4;i++){
                    int k=row+min(4*x+i,W-1);
                    float iz=1.f/b.z[k],a=b.alpha[k];
                    sum+=V(iz,iz*drift(a),a>.5f&&a<1.5f?1.f:0.f);
                }
            }
            motion[y*mw+x]=sum*.0625f;
        }
        for(int i=0;i<2;i++)boxblur(motion,mw,mh,blurRadius(8.2f,2));
    }
    auto integral=[&](float x,float y)->V{
        float u=clamp(x,0.f,W-.001f),v=clamp(y,0.f,H-1.001f);
        int i=int(u)+int(v)*(W+1);
        float t=fract(u),g=fract(v);
        V c=mix(mix(sums[i],sums[i+1],t),mix(sums[i+W+1],sums[i+W+2],t),g);
        if(x<0||x>=W)c+=mix(b.col[int(v)*W+(x<0?0:W-1)],b.col[int(v)*W+(x<0?0:W-1)+W],g)*(x-u);
        return c;
    };
    for(int y=0,k=0;y<H;y++){
        V ro=l.ray(.5f,y+.5f);
        for(int x=0;x<W;x++,k++){
            float z=b.z[k],actor=drift(b.alpha[k]);
            if(!motion.empty()){
                V m=bilerp(motion,mw,mh,(x+.5f)*.25f-.5f,(y+.5f)*.25f-.5f);
                if(m.z>.001f){
                    float a=ss(.001f,.26f,m.z);
                    float iz=mix(1.f/z,m.x,a);
                    actor=mix(actor/z,m.y,a)/iz;
                    z=1.f/iz;
                }
            }
            V p=l.p+(ro+l.r*(x/l.F))*z;
            p.x-=actor*(future.p.x-l.p.x)/speed;
            V q=future.proj(p);
            float mx=(q.x-x-.5f)*.303f,my=(q.y-y-.5f)*.303f;
            float warp=sq(2*x/float(W)-1)+.79f*sq(2*y/float(H)-1);
            float disk=(.494f+.32f*warp+.863f*ss(24,52,z)+2.051f*ss(32,83,z)+2.763f*ss(4.6,1.4,z))*scale;
            if(moving&&fabsf(mx)>7.15f&&(b.alpha[k]>.5f||W>=1280)){
                int groups=clamp(2+int(abs(my)*.74f),2,8);
                V value=0;
                for(int j=0;j<groups;j++){
                    float t=(j+.5f)/groups-.5f;
                    float a=x+.5f+mx*t-.5f*abs(mx)/groups,b=a+abs(mx)/groups;
                    float h=y+my*t,r=disk*.747f;
                    value+=.50f*(integral(b,h)-integral(a,h))+.25f*(integral(b,h+r)-integral(a,h+r)+integral(b,h-r)-integral(a,h-r));
                }
                out[k]=pos(value/abs(mx));continue;
            }
            int n=abs(mx)>22?17:abs(mx)>8?11:7;
            V c=0;
            for(int j=0;j<n;j++){
                float t=(j+.5f)/n-.5f;
                c+=bilerp(b.col,W,H,x+mx*t+disk*dx[j],y+my*t+disk*dy[j]);
            }
            out[k]=c/float(n);
        }
    }
    b.col.swap(out);
    if(closeup){
        sharp=b.col;
        float rack=.357f+.643f*ss(.353,1.92,timeS)-.326f*ss(3.08,4.14,timeS);
        Blur a(b.col,W,H,2,blurRadius(12*rack,2));Blur d(b.col,W,H,2,blurRadius(29*rack,2));
        for(int y=0,k=0;y<H;y++)for(int x=0;x<W;x++,k++)b.col[k]=mix(b.col[k],mix(a.at(x,y),d.at(x,y),.526f),.817f+.178f*rack);
    }
}
// Wind-carried rain in the street. Every streak has a depth and a projected
// shutter traverse, so the nearer passing car actually hides the shower.
void rain(Frame&b,const Lens&l,const Lens&future,const vector<Luminaire>&sources){
    if(past||closeup)return;
    vector<Luminaire> lamps;
    for(const auto& light:sources)
        if(light.a.y>2.23f&&light.a.z>1.46f&&light.a.z<8.1f&&light.c.maxc()>.28f)
            lamps.push_back(light);
    Rnd g(372931);
    float dt=(future.p.x-l.p.x)/speed;
    float k=imageScale();
    for(int j=0;j<16497;j++){
        float x=g(-44.f,42.f),z=g(.76f,10.642f),v=g(5.631f,9.71f);
        float y=fract(g()-v*routeTime(timeS)/14.71f)*14.71f-.32f;
        V velocity{-.916f+.269f*sinf(z*1.72f),-v,.273f};
        V p{x+routeTime(timeS)*velocity.x,y,z+routeTime(timeS)*velocity.z};
        float shine=g(.17f,1.27f);if(p.z>11.3f)continue;
        V a=l.proj(p);
        if(a.z<1.11f||a.x<0||a.x>W+52*k||a.y<-74*k||a.y>H)continue;
        V d=(future.proj(p+velocity*dt)-a)*.314f;
        float length=sqrtf(d.x*d.x+d.y*d.y);
        if(length<.1f)continue;
        float energy=.093f*shine*min(1.f,k*1.676f)*(1.f-.46f*ss(13,52,length));
        int count=max(1,int(length+.8f));
        V advance=d/float(count),a0=a-d*.445f;
        // Free-falling drops flare in the actual lamp and shopfront pools.
        // The same point source changes both their hue and their intensity.
        V c{.045f,.081f,.104f};
        for(const auto&light:lamps){
            V delta=light.a-p;
            float d2=dot(delta,delta);
            if(d2>=sq(light.maxD))continue;
            float fall=sq(1-d2/sq(light.maxD))/(sq(light.r)+d2+.101f);
            float direction=light.a.z>4.1f?ss(-.27f,.61f,delta.y):ss(-.17f,.87f,-delta.z);
            c+=light.c*(fall*direction*.126f);
        }
        c*=energy;
        for(int j=0;j<count;j++){
            float x=a0.x+advance.x*j,y=a0.y+advance.y*j;
            if(x<0||x>=W-1||y<0||y>=H-1)continue;
            int o=(int)y*W+(int)x;
            if(b.z[o]<a.z)continue;
            float u=fract(x),v=fract(y);
            V light=(c+b.col[o]*(.21f*energy))*(.419f+.581f*sin(PI*(j+.5f)/count));
            b.col[o]+=light*((1-u)*(1-v));b.col[o+1]+=light*(u*(1-v));
            b.col[o+W]+=light*((1-u)*v);b.col[o+W+1]+=light*(u*v);
        }
    }
}
void glow(Frame&b){
    Blur near(b.col,W,H,1,blurRadius(3.75f,1)),mid(b.col,W,H,2,blurRadius(12.1f,2)),wide(b.col,W,H,3,blurRadius(43.7f,3)),air(b.col,W,H,4,blurRadius(106,4));
    for(int y=0,k=0;y<H;y++)for(int x=0;x<W;x++,k++){
        V a=b.col[k],f=near.at(x,y),g=mid.at(x,y),h=wide.at(x,y),d=air.at(x,y);
        V c=a*.82f+f*.101f+g*.044f+h*.037f+d*.029f;
        float night=1.f-transition;
        c+=pos(f-.314f)*mix(V(.05,.035,.022),V(.125,.079,.051),night)+pos(g-.179f)*mix(V(.042,.027,.018),V(.174,.089,.057),night);
        c+=pos(h-.063f)*V(.121,.043,.033)*(.27f+night*.73f);
        c+=pos(d-.029f)*V(.056,.041,.023)*night;
        b.col[k]=c;
    }
}
#include "glass.h"
struct Drops {
    Layer plate;
    Lens lens;
    Blur soft;
    const RGB& original;
    float scale,energy;
    Drops(const Lens& l,const RGB&dry):lens(l),soft(dry,W,H,2,blurRadius(closeup?4:10,2)),original(dry),scale(imageScale()),energy(1-transition*.93f){}
    void blob(float x,float y,float r,float aspect,float lean,float seed){
        V origin={cameraX+x,centreY()+y,paneZ()};
        V centre=lens.proj(origin);
        if(centre.z<.064f||centre.x<-126*scale||centre.x>W+126*scale||centre.y<-103*scale||centre.y>H+103*scale)return;
        V u=lens.proj(origin+X*r)-centre,v=lens.proj(origin+V(lean*r*aspect,r*aspect,0))-centre;
        int w=ceilf((abs(u.x)+abs(v.x))*1.32f),h=ceilf((abs(u.y)+abs(v.y))*1.24f);
        if(w+h<2||w>105*scale||h>240*scale)return;
        int l0=max(0,int(centre.x)-w),l1=min(W-1,int(centre.x)+w);
        int j0=max(0,int(centre.y)-h),j1=min(H-1,int(centre.y)+h);
        float det=u.x*v.y-u.y*v.x;
        if(abs(det)<.048f)return;
        float inv=1/det;
        float cover=ss(.038f,.876f,abs(det));
        V back=soft.at(centre.x,centre.y);
        V source=soft.at(centre.x+(.44f-seed)*108*scale,centre.y+63*scale);
        V crown=soft.at(centre.x+(.18f-.62f*seed)*141*scale,centre.y-118*scale);
        for(int j=j0;j<=j1;j++)for(int i=l0;i<=l1;i++){
            float dx=i+.5f-centre.x,dy=j+.5f-centre.y;
            float a=(dx*v.y-dy*v.x)*inv,b=(dy*u.x-dx*u.y)*inv;
            a*=1+.153f*b+.119f*sinf(4.41f*b+seed*55);
            float q=a*a+b*b;if(q>=1)continue;
            float z=sqrtf(1-q*.938f);
            V N=unit(V(a*.974f,.86f*b,z));
            float k=1.333f*N.z-sqrtf(max(0.f,1.f-1.777f*(1-sq(N.z))));
            float bend=(closeup?772.f+348.f*seed:209.f+188.f*seed)*scale;
            V refract=soft.at(centre.x-a*bend*k,centre.y+b*bend*k);
            float edge=ss(.44,.946,q),wick=ga((b+.489f)*4.35f)*ga((a-.196f)*1.779f);
            float glint=ga((a-.112f+seed*.46f)*4.13f)*ga((b-.687f)*6.14f);
            V c=mix(refract,back,.205f)*(.918f-.781f*edge);
            // Each bead images a different part of the street, including
            // the inverted pool of sodium or neon light at its lower lip.
            c+=(V(.048,.081,.091)+source*.78f+refract*.43f)*wick;
            c+=(V(.157,.213,.24)+crown*1.48f+back*.59f)*glint;
            c+=(V(.041,.074,.086)+source*.46f)*ss(.924,.999,q)*(.65f+.34f*b);
            float alpha=(.776f+.212f*edge)*energy*cover;
            plate.over(j*W+i,c*alpha,alpha);
        }
    }
    // Project a continuous water ribbon onto scanlines. Both shoulders of
    // the film refract the scene. Its much thinner centre stays transparent.
    // A pinned droplet ahead of the front is absorbed when they meet.
    void runner(float x,float start,float width,float drift,float seed,float age,float distance){
        auto path=[&](float y){
            return x+drift*(y-start)+.0023f*sinf(49*y+seed*11)
                +.00082f*sinf(104*y+5.13f*seed)+.00031f*sinf(233*y+8.21f*seed);
        };
        float shift=age-.52f;
        float slide=ss(-.29f,.52f,shift),slide2=ss(1.37f,2.73f,shift);
        float depth=distance*(.0151f*age+.097f*slide+.146f*slide2);
        float y=start-depth,tail=min(start+.057f,y+.133f+.143f*seed);
        if(y>.751f||tail<-.562f)return;
        auto project=[&](float v){return lens.proj({cameraX+path(v),centreY()+v,paneZ()});};
        V A=project(y),B=project(tail);
        if(min(A.z,B.z)<.01f||min(A.x,B.x)>W+51*scale||max(A.x,B.x)<-51*scale)return;
        float run=max(0.f,tail-y);
        int segments=max(1,int(run*372.f));
        float flow=ga((shift-.17f)*2.71f)+ga((shift-2.07f)*1.92f);
        float gain=1-transition*.98f;
        if(run>.002f){
            for(int j=1;j<=segments;j++){
                float pos=y+run*j/segments;
                B=project(pos);
                float widthPx=abs(lens.proj({cameraX+path(pos)+width,centreY()+pos,paneZ()}).x-B.x);
                int r0=max(0,int(ceilf(B.y-.5f))),r1=min(H,int(ceilf(A.y-.5f)));
                for(int r=r0;r<r1;r++){
                    float s=(A.y-r-.5f)/max(.00001f,A.y-B.y);
                    float along=(j-1+s)/segments,h=y+along*run;
                    float pulse=.58f+.42f*noise(51*h+seed*23,seed*71)+.16f*sinf(152*h+seed);
                    float width=widthPx*pulse*(1.27f-.47f*along+.145f*flow);
                    float cx=mix(A.x,B.x,s);
                    float support=max(.61f,width+.24f);
                    float wet=ss(1.f,.61f,along)*gain*sat(width*1.6f)
                             *(.69f+.31f*noise(83*h+2,seed*63.f));
                    V grazing=soft.at(cx-103*scale,r+47*scale);
                    int i0=max(0,int(cx-support)),i1=min(W,int(cx+support+1));
                    for(int i=i0;i<i1;i++){
                        float q=(i+.5f-cx)/support,d=abs(q);
                        if(d>=1.f)continue;
                        float offset=q*(5.4f+18.7f*d)*scale;
                        V raw=bilerp(original,W,H,i+offset,r+offset*(drift+.041f));
                        V broad=soft.at(i-offset*2.58f,r+(.19f*offset+3.4f*scale));
                        V c=mix(raw,broad,.36f+.29f*d);
                        c*=1.17f-.93f*ss(.41f,1.f,d);
                        c+=(broad*.31f+grazing*.232f+V(.032,.056,.061))*ga((q+.56f)*4.24f);
                        float a=wet*(.31f+.609f*ss(0,.64f,d))*ss(1.f,.83f,d);
                        plate.over(r*W+i,c*a,a);
                    }
                }
                A=B;
            }
        }
        float r=width*2.78f;
        for(float fraction:{.053f,.226f}){
            float v=start-fraction*distance;
            float held=ss(.001f,.009f,y-v);
            if(held>.08f)blob(path(v)+width*.81f,v,r*.72f*held,1.22f,drift,seed);
            r*=1+.171f*(1-held);
        }
        blob(path(y),y,r,1.16f+.67f*flow,drift,seed);
    }
    void water(){
        // Route time is continuous through the cut from the seated camera.
        float t=routeTime(timeS);
        runner(.451f,.218f,.00193f,.114f,.29f,t+3.46f,.84f);
        runner(.829f,.194f,.00181f,.218f,.61f,t+1.73f,.97f);
        runner(.718f,.298f,.00213f,.172f,.38f,t-.193f,.909f);
        runner(.353f,.264f,.00171f,.073f,.71f,t-2.21f,1.077f);
        runner(1.027f,.107f,.00139f,.11f,.238f,t-.912f,.58f);
        Rnd g(35416);
        for(int i=0;i<54;i++){
            float x=g(-.56f,2.16f),y=g(-.243f,.648f),width=g(.00071f,.00146f);
            float drift=g(.024f,.269f),seed=g(),age=t+g(-4.63f,6.43f),distance=g(.37f,1.21f);
            if(age<0)age=.125f*age;
            runner(x,y,width,drift,seed,age,distance);
        }
    }
    void draw(){
        Rnd rng(29116);
        for(int j=0;j<(closeup?26353:17962);j++){
            float x=rng(-.65f,2.8f),y=rng(-1.4f,1.42f),s=rng(),u=rng();
            float r=.00042f+.00159f*u*u+.00273f*powf(u,13);
            if(closeup)r*=1.53f;
            float wet=noise(5*x,7*y)*.514f+.215f+.31f*ss(.13,.8,abs(x-.543f));
            wet*=.69f+.31f*ss(.11,.69,abs(x-.53f)+abs(y-.074f));
            if(s>wet)continue;
            float angle=rng(-.29,.285),h=rng(.837,1.57f);
            blob(x,y,r,h,angle,s);
        }
        Rnd tracks(66704);
        for(int j=0;j<(closeup?457:226);j++){
            float x=tracks(-.71,2.7),y=tracks(-.85,1.46),len=tracks(.011,.137),phase=tracks(0,11);
            float v=tracks()<.56?tracks(.012,.084):0.f,r=tracks(.00183,.00537);
            if(closeup)r*=1.49f;
            float initial=y;
            auto path=[&](float t){return .217f*(t-initial)+.00166f*sinf(t*92+phase)+.00054f*sinf(t*242+phase);};
            float t=routeTime(timeS);
            y-=v*(t+.081f*sinf(t*4.787f+phase)+.313f*sinf(t*1.398f+phase));
            blob(x+path(y),y,r,1.726f,.156f,.83);
            for(int k=0;k<32;k++){
                float f=k/32.f,b=y+len*f;
                float radius=r*tracks(.158f,.397f)*(.857f-.736f*f);
                if(k%7==1)radius*=1.67f;
                blob(x+path(b),b,radius,tracks(1.63f,4.14f),.161f,.313f);
            }
        }
        if(!closeup)water();
        if(closeup){
            // Two pinned beads touch the moving meniscus, swell it and release.
            float y=.213f-.018f*timeS-.121f*ss(.764f,1.781f,timeS)-.127f*ss(2.483f,4.13f,timeS);
            auto runnel=[](float v){return .407f+.164f*(v-.20f)+.00136f*sinf(103*v+.173f)+.00112f*sinf(71*v);};
            float r=.00621f+.00257f*ss(.984f,1.288f,timeS)+.00174f*ss(2.691f,3.02f,timeS);
            float flow=.5f+.5f*sinf(2.578f*timeS-.14f);
            for(int j=0;j<74;j++){
                float v=j/73.f,b=y+v*.138f;
                if(b>.243f)continue;
                float a=.00173f*(1-.823f*v)*(.76f+.318f*sinf(183*b)+.262f*cosf(538*b));
                blob(runnel(b),b,a,2.923f,.144f,.438f);
            }
            for(float z:{.163f,.023f}){
                float size=.00435f*ss(.003f,.021f,z*-1+y);
                if(size>.0001f)blob(runnel(z)-.002f,z,size,1.24f,.094f,.12f);
            }
            blob(runnel(y),y,r,1.286f+.587f*flow,.17f,.36f);
        }
        float focus=seatedView?1.018f:1.479f-.358f*ss(.23f,1.94f,timeS)+.46f*ss(3.31f,4.74f,timeS);
        float radius=max(.686f,scale*(closeup?.69f:focus));
        for(int j=0;j<(closeup?1:2);j++){lensBlur(plate.c,W,H,radius);lensBlur(plate.a,W,H,radius);}
    }
};
void cabin(Frame&b,const Lens&l,Bytes&dst,const RGB&sharp){
    static const Sash pane;
    Drops drops(l,closeup?sharp:b.col);drops.draw();
    const auto&glass=drops.plate;
    Blur ghost(b.col,W,H,2,blurRadius(8,2)),spill(b.col,W,H,3,blurRadius(34,3));
    float scale=imageScale(),t=timeS;
    float eyeDist=l.p.z-paneZ(),eyeX=l.p.x-cameraX,eyeY=l.p.y-centreY();
    for(int y=0,k=0;y<H;y++){
        V ro=l.ray(.5f,y+.5f);
        for(int x=0;x<W;x++,k++){
            V r=ro+l.r*(x/l.F);
            float inv=1.f/max(.117f,-r.z);
            float u=r.x*inv,v=r.y*inv;
            float U=u*eyeDist+eyeX,Vv=v*eyeDist+eyeY;
            float post=U-paneX()+.009f*Vv;
            V wear=pane.deposits(post,Vv);
            float night=1-transition,moist=.26f+.74f*night;
            float frost=wear.x*moist,trace=wear.y*(.36f+.64f*night);
            float n=noise(U*4.17f,Vv*2.38f);
            float film=.5f+.5f*noise(U*16.11f,Vv*9.32f);
            float incidence=ss(.37f,2.215f,abs(u));
            float f=.961f-.183f*incidence;
            float sheen=(1.f-transition)*(.074f+.416f*ss(.09f,.42f,abs(Vv))+.231f*ss(.93f,1.86f,abs(U)));
            float rip=(noise(U*52.53f,Vv*9.11f)-.5f)*sheen+wear.z*moist*.83f;
            V bent=bilerp(b.col,W,H,x+scale*(rip*4.14f+sheen*(n-.5f)),y+scale*(rip*1.564f+sheen*(film-.5f)));
            V c=bent*f*(1-glass.a[k])+glass.c[k];
            V street=spill.at(x,y),back=ghost.at(x+(16+9*n)*scale,y-(6+4*n)*scale);
            // The two air/glass interfaces give a displaced return from
            // strong signs. Abraded arcs scatter that return into shadows.
            V inside=pos(back-.046f)*(.035f+.038f*incidence);
            V diffuse=street*.69f+back*.31f;
            c*=V(1)-V(1.12f,1.03f,.968f)*(frost*.768f+trace*.416f);
            c+=diffuse*(frost*.937f+trace*.856f);
            c+=(V(.026,.044,.047)+V(.091,.073,.041)*incidence)*(frost*.51f+trace*.69f);
            float warp=.0063f*(noise(10*U,9*Vv)-.5f);
            float a=u+warp+eyeX*.374f,h=v-warp+eyeY*.4f;
            float bead=ss(.006f,.76f,glass.a[k]);
            float light=h-.269f+.0621f*a+.009f*(bead+wear.z);
            float range=ss(-.3f,.021f,a)*ss(1.96,1.46,a)*(.77f-.39f*ss(2.61f,4.478f,t));
            float gl=ga(light*74)*.353f+ga(light*27)*.143f+ga(light*6.29f)*.044f;
            float bulb=1-.369f*ga((a-.595f)*19)-.38f*ga((a-1.194f)*27);
            float strip=gl*range*(1-transition*.811f)*bulb*(.78f+.22f*n)*(1-.69f*bead);
            inside+=V(.115,.203,.192)*strip*(.91f+frost*1.8f+trace*2.4f);
            inside+=V(.046,.088,.091)*ga((light-.0126f)*83)*range*bulb*(.132f+.49f*frost+.467f*bead)*night;
            float band=ga((h+.18f+.024f*a)*41)*.067f+ga((h+.191f+.031f*a)*116)*.036f;
            inside+=V(.109,.184,.182)*band*ss(-.331f,.29f,a)*ss(1.07f,.779f,a);
            float rail=a-.183f-.051f*h+.164f*eyeX;
            inside+=V(.226,.126,.043)*(.077f*ga(rail*55)+.038f*ga((rail-.021f)*101))*(.72f+.28f*cosf(9.34f*h+t*.879f));
            float g=ga((a-1.132f+.17f*h+.57f*sinf(1.67f*t))*5.76f);
            inside+=V(.022,.009,.004)*g*(.63f+.73f*ga((h-.16f)*17))*night;
            inside+=street*(.011f+.032f*n*film);
            float ring=a-.951f+.081f*h-.013f*sinf(3.01f*t);
            float down=h-.106f-.029f*a;
            float enamel=ga((sqrtf(ring*ring+.93f*down*down)-.0427f)*104.f);
            inside+=V(.074,.046,.021)*(.107f*enamel+.051f*ga(117*ring)*ss(.108f,.051f,abs(down-.116f)))*night;
            float baffle=h-.2974f+.061f*a;
            inside+=V(.034,.066,.069)*(.061f*ga(baffle*173.f)+.029f*ga((baffle+.023f)*151.f))*range;
            // Condensate scatters the moving pools of light on the outer edges.
            inside+=street*sheen*(.086f+.121f*noise(U*7.09f,Vv*5.11f));
            float contrast=ss(.046f,.412f,luma(street));
            c+=inside*((.867f+.265f*incidence)*(1-.261f*contrast)+.49f*frost);
            // The glass runs in a bronze extrusion. The stiles are set on the
            // moving car, not the horizon, with the gasket in front of the rain.
            float pitch=pane.pitch;
            float j=post-pitch*floorf(post/pitch+.5f);
            float inset=abs(j),width=seatedView?.052f:.036f;
            float blur=seatedView?.0074f:closeup?.003f:.0107f;
            float mask=ss(width+blur,width-blur,inset);
            float seam=ga((j-width+.009f)/(blur*.524f+.001f));
            float rim=ga((j+width-.009f)/(blur*.87f+.002f));
            V trim=V(.003,.005,.005)+V(.091,.047,.014)*(.29f*seam+.14f*rim+.072f*ga((j+.0073f)*126));
            trim+=street*(.057f*seam+.089f*rim+.016f*ga(j*73))*(.721f+.29f*n);
            trim+=V(.012,.018,.016)*ga((j-.0087f)*147);
            float fixing=fract(Vv/.352f+.273f)-.5f;
            float bolt=ga((j-.002f)*102.f)*ga(fixing*30.76f);
            trim+=V(.018,.014,.008)*(bolt*(.67f+1.114f*n));
            trim*=.938f+.083f*noise(43.f*j+U,11.3f*Vv);
            float edge=min(Vv-pane.sill,pane.head-Vv);
            float clearance=min(inset-width,edge);
            if(clearance<.069f){
                float grit=noise(108.f*U+27.f,79.f*Vv);
                float scuff=ss(.438f,.871f,.48f*n+.22f*grit+.39f*noise(239*j,36*Vv));
                float wearLine=ga((inset-width+.0159f+.00097f*(grit-.47f))/(blur*.54f));
                float recess=ga((inset-width+.0247f)/(blur*.653f));
                trim*=1-.37f*recess;
                trim+=(V(.038,.021,.006)+street*V(.308,.208,.111))*wearLine*(.26f+.88f*scuff);
                trim+=V(.016,.009,.003)*(grit*scuff*ga(j*49));
                // Light catches the damp rolled edge of the black gasket.
                float lip=ga((clearance-.0036f)/(blur*.77f+.001f));
                float line=ga((clearance-.0079f)/(blur*.59f+.00071f));
                c=mix(c,V(.0023,.0034,.0037)+street*.018f,lip*.49f);
                c+=(V(.013,.017,.016)+street*.22f)*line*(.22f+.46f*grit+.24f*n);
            }
            float top=ss(blur,-blur,edge);
            V wall=V(.004,.009,.009)+V(.058,.037,.013)*ga((edge+.022f)*62)+street*.063f*ga((edge+.019f)*32);
            wall+=V(.021,.039,.031)*ss(-.061f,-.258f,edge);
            trim=mix(trim,wall,top);mask=max(mask,top);
            c=mix(c,trim,mask);
            float exposure=mix(1.117f,.997f,transition);
            V value=curve(pos(c*mix(V(1.058,1.046,1.071),V(1.04,1.02,.998),transition))*exposure);
            float Ylum=luma(value);
            value=mix(V(Ylum),value,1.048f-.107f*ss(.27f,.84f,Ylum));
            value+=mix(V(.001,.015,.021),V(.011,.005,-.004),ss(.02,.72,Ylum));
            for(int j=0;j<3;j++)dst[3*k+j]=to8(value[j]);
        }
    }
}
}
void optics(Frame& b,const Lens&l,const Lens&future,Bytes&dst,const vector<Luminaire>&sources){
    RGB sharp;velocity(b,l,future,sharp);rain(b,l,future,sources);glow(b);cabin(b,l,dst,sharp);
}

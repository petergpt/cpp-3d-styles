#pragma once
#include "base.hpp"
namespace hair {
// Local distances in millimetres. Parameter v follows the comb from the
// asymmetrical crown over the occiput, then under the loose ends at the nape.
struct Fibre{V p;float width,white,tip,frizz,phase,damp;};
struct Strand{int first,n;};
struct Groom{
    vector<Fibre> fibres;
    vector<Strand> locks;
    Groom(){
        Random r{0xc0891b};
        fibres.reserve(1550000);locks.reserve(44000);
        constexpr int n=758;
        for(int c=0;c<n;c++){
            float a=two*((c+r())/n-.5f);
            float side=abs(a),sign=a<0?-1.f:1.f;
            float layer=r(),root=.018f+.58f*powf(layer,1.63f);
            if(c%5==0)root=r(.0f,.117f);
            // Adjacent follicles share a bent lock. A lock in contact with
            // the rain holds together, while the drier layers spring out.
            float track=noise(a*3.86f+5.7f,layer*2.31f+.19f);
            float damp=ss(.22f,.84f,track+.18f*layer-.06f);
            float bendLock=noise(a*6.26f+1.7f,layer*1.8f)-.5f;
            float cut=noise(8.3f*a,2.8f*layer);
            float end=.677f+.261f*powf(layer,.731f)+.042f*wave(6*a+1.17f)+.033f*r.n()+.084f*(cut-.5f);
            end-=.026f*bell(a-.56f,.47f)+.036f*bell(a+.61f,.32f);
            float earward=ss(1.37f,2.23f,side);
            float temple=ss(1.84f,2.69f,side);
            end=mix(end,.759f+.042f*r.n(),earward);
            end=mix(end,.453f+.051f*r.n(),temple);
            if(side>2.25f)root*=.48f;
            root=min(root,end-.231f);
            end=min(1.039f,end);
            float lift=r(-4.9f,2.17f)+3.43f*wave(5.18f*a+layer*3.97f)+1.92f*wave(13.4f*a+2.26f*layer)+5.8f*bendLock-2.5f*damp;
            float wig=r(.71f,1.27f),swish=r(-.127f,.127f)+.19f*bendLock;
            float phase=2.41f*a+4.3f*layer+.21f*r.n(),p2=r(-pi,pi);
            float width=r(.032f,.172f)*(1-.41f*damp);
            float silver=ss(.36f,.77f,noise(7.41f*a+2.96f,1.82f*layer));
            float pigment=sat(.68f+.267f*silver+.195f*wave(4.1f*a+.45f)+.15f*wave(11.86f*a+1.72f*layer)+.136f*r.n()-.115f*damp);
            float arch=r(-3.2f,3.6f),orientation=r(-.31f,.31f);
            bool stray=(c%23==0);
            int count=side>2.42f?21:side<1.81f?58:48;
            if(stray)count=16;
            for(int k=0;k<count;k++){
                bool loose=r()<(stray?.38f:.048f)*(1-.46f*damp);
                float fly=loose?r(3.1f,15.6f):r(-.11f,1.15f);
                float alpha=a+width*r.n()*.414f;
                float start=max(.001f,root+.027f*r.n()),finish=end+.0251f*r.n()+(loose?r(-.089f,.083f):0.f);
                float scatter=r.n(),curve=r.n(),curl=r.n();
                float size=loose?r(.043f,.096f):r(.067f,.127f);
                float white=sat(pigment+.216f*r.n()-.108f*layer);
                if(r()<.101f)white=r(.035f,.225f);
                if(r()<.142f)white=r(.88f,1.f);
                float fine=r(-pi,pi),f2=r(-pi,pi),micro=r(.45f,1.34f);
                int samples=max(13,int(10+(finish-start)*45.f));
                locks.push_back({int(fibres.size()),samples});
                for(int i=0;i<samples;i++){
                    float u=i/float(samples-1),v=mix(start,finish,u);
                    V q=profile(v);
                    float span=sinf(u*pi),bend=ss(.353f,.797f,v);
                    // Sweep the side part across the top, brush back behind
                    // the pinna, and allow the shorter pieces to spring free.
                    float cling=damp*ss(.21f,.86f,u)*(loose?.13f:1.f);
                    float b=mix(alpha,a,.68f*cling)+.541f*ga(v*3.13f)-.246f*wave(5.77f*v-1.47f)*bell(v-.41f,.285f);
                    b+=.147f*wave(8.61f*v+1.17f*a-.87f)+swish*span+.051f*curve*ss(.41f,1,u)*(1-.67f*cling);
                    // The swirl opens on one side of the crown. It resolves
                    // into overlapping comb paths instead of radiating evenly.
                    float part=a-.544f+.84f*v+.092f*wave(13.f*v);
                    float crownPart=bell(part,.29f)*ss(.502f,.12f,v);
                    b+=(.27f*part*bell(part,.76f)-.203f*bell(a+.39f,.473f))*ss(.531f,.127f,v);
                    b+=.117f*wave(9.2f*v+4.8f*a+layer*2.9f)*ss(.046f,.32f,v);
                    float pull=ss(.292f,.737f,v)*ss(.94f,2.21f,side);
                    b-=sign*pull*(.669f+.117f*wave(4.2f*layer+a));
                    b+=.042f*wave(16.4f*v+phase)+.018f*wave(25*v+p2);
                    b+=(.017f*micro*wave(22*v+fine)+.011f*wave(35*v+f2))*(1-.78f*cling);
                    b+=.144f*wave(10.13f*v+phase*.64f+1.32f)*bend;
                    b+=.052f*wave(v*18.29f+3.57f*layer+5.1f*a)*ss(.29f,.67f,v);
                    // Scissored short over the ear, combed under on either side of the nape.
                    float cap=2.289f-1.125f*ss(.315f,.705f,v)+.059f*wave(15.71f*v+phase)+.037f*curve+.013f*fly;
                    cap+=.143f*ss(.72f,.9f,v)+.049f*wave(5.72f*layer+4.21f*v);
                    if(side>1.071f){
                        float a1=b*sign;
                        float w=ss(.93f,1.71f,side);
                        float soft=.124f;
                        float low=.5f*(a1+cap-sqrtf(sq(a1-cap)+sq(soft)));
                        b=sign*mix(a1,low,w);
                    }
                    float cb=cosf(b),sb=sinf(b);
                    float radial=3.39f*wave(v*14.61f+phase)*wig+1.61f*wave(v*24.83f+p2);
                    radial+=(lift+arch*span)*(.511f+.49f*ss(.17f,.428f,v))-10.37f*ga(u*5.81f)-4.31f*ss(.74f,.999f,u);
                    radial+=(1.63f*scatter+1.27f*curl*wave(11.67f*v+fine)+.56f*micro*wave(33.72f*v+f2))*(1-.68f*cling);
                    radial+=fly*(.81f*span+.53f*ss(.58f,.91f,u))+.283f*wave(51.f*v+fine);
                    radial-=2.3f*crownPart+3.9f*bell(a-1.81f,.64f)*bell(v-.37f,.198f);
                    radial+=2.5f*wave(7.5f*a+13.3f*v+layer*1.61f)*ss(.069f,.38f,v)+4.4f*bendLock*span;
                    radial-=ss(5.f,14.f,radial)*ss(.375f,.16f,v)*3.6f;
                    float crown=ss(.47f,.018f,v);
                    float toward=ss(1.29f,2.f,side)*ss(.23f,.591f,v);
                    float hip=ss(.61f,.946f,v);
                    V n=uni({sb*ss(.01f,.44f,v),crown-.772f*hip,cb*ss(.01f,.44f,v)});
                    float xo=-19.1f*ga(v*3.78f)+1.31f*wave(6.32f*v+1.93f*a)+2.61f*wave(v*10.48f);
                    float zo=9.14f+6.71f*ga(v*4.7f)+.94f*wave(a+phase);
                    float y=q.y-4.32f*wave(2.72f*a+.72f)*ss(.14f,.73f,v)+2.1f*wave(v*9.61f+phase);
                    y+=orientation*5+(1.05f*curve+1.14f*wave(6.42f*u+fine))*(1-.59f*cling);
                    y+=15.7f*ss(1.17f,2.01f,side)*ss(.62f,.94f,v);
                    y-=4.9f*cling*ss(.79f,1.f,u);
                    y+=4.7f*ss(.615f,.936f,v)*wave(9.4f*a+1.91f*layer);
                    V p={xo+sb*(q.x-11.27f*toward),y,zo+cb*q.z};
                    p+=n*radial;
                    V bin={cb,0,-sb};
                    p+=bin*((wave(16.7f*v+fine)*.84f+1.93f*curl*u*u)*(1-.72f*cling)+fly*(.37f*wave(v*11.4f+fine)+.427f*curve*u));
                    // Brushed back above the glasses, flattened where the
                    // nape has been rubbing on the turned-up collar.
                    p.x-=4.39f*bell(p.y-34.f,33.f)*ss(47.f,85.f,p.x)*ss(54.f,-22.f,p.z);
                    float templeEdge=ss(15.f,-52.f,p.z)*ss(20.f,61.f,p.x);
                    p.z+=templeEdge*(10.1f*bell(p.y-33.f,26.f)+1.7f*bell(p.y-79.f,28.f));
                    p.y-=templeEdge*ss(35.f,76.f,p.y)*(4.5f+2.f*wave(phase));
                    p.y-=ss(110.f,128.f,p.y)*6.31f;
                    p+=bin*(2.42f*wave(.127f*p.y+.066f*p.x+phase*.47f)*ss(.021f,.23f,v));
                    float press=ss(-49.f,-88.f,p.y)*ss(23.f,68.f,p.z);
                    p.z-=press*(5.6f+3.3f*wave(a*6.32f));
                    p.x+=press*(2.8f+2.2f*wave(a*9.42f));
                    float w=size*(.78f+.22f*ss(0.f,.16f,u))*(1-.91f*ss(.797f,1,u));
                    fibres.push_back({p,w,white,u,fly,fine,damp*(.47f+.53f*ss(.11f,.78f,u))});
                }
            }
        }
        lifted(r);
        undercut(r);
    }
    void undercut(Random&r){
        // A separate, shorter growth direction at the back of the neck.
        // This layer stays on the skin while the bob moves over it.
        for(int family=0;family<105;++family){
            float phi=r(-1.55f,1.64f),bend=r(-.166f,.19f),lean=r(-.18f,.17f);
            float end=r(.669f,.961f)+.07f*wave(phi*7.74f),grey=r(.16f,.73f);
            float pressure=r(-1.4f,4.9f);
            for(int j=0;j<23;++j){
                float a=phi+.049f*r.n(),f=r(0,two),cut=min(1.f,end+.065f*r.n());
                float fly=j==1?r(4.f,8.f):r(.75f,2.f),w=r(.048f,.114f),pale=sat(grey+.19f*r.n());
                float flick=r.n(),thick=pressure+.84f*r.n();
                locks.push_back({int(fibres.size()),20});
                for(int k=0;k<20;++k){
                    float u=k/19.f,v=cut*u;
                    static constexpr V arc[]={{76,-7,85},{73,-29,83},{66,-45,76},{58,-61,69},{53,-72,67},{49,-85,62},{46,-98,58}};
                    V q=spline(arc,v);
                    float ang=a+lean*v+bend*wave(v*4.8f)+.022f*wave(v*8.3f+f)+flick*.046f*u*u;
                    float arcRise=(fly+thick)*wave(v*2.4f)+wave(8.f*v+f)+1.5f*sq(v)*wave(13*phi);
                    V p={(q.x+arcRise)*sinf(ang),q.y+2.7f*wave(v*5.1f+a*6.f)+4.2f*abs(a)*v,
                         (q.z+arcRise)*cosf(ang)+7.2f*sq(sinf(a))};
                    fibres.push_back({p,w*(1-.93f*ss(.59f,1.f,u)),pale,u,fly,f,.65f});
                }
            }
        }
        // The loose ends fan out over the arm, in front of the darker
        // underlayer. Not all of them made it under the comb that morning.
        for(int j=0;j<93;++j){
            float t=r(),a=r.n(),swirl=r.n(),lag=r(-.3f,.88f),f=r(0,two);
            const V line[]={{39+3*a,81,-25+9*t},{60+4*a,57+8*lag,-48+18*t},{70+3*a,37+7*lag,-42+14*t},
                    {75+2.8f*a,16+8*lag,-21+19*t},{81+3*a,-2+4*lag,-12+28*t},{75+3*a,-20+7*lag,-11+36*t},
                    {74+4*a,-42+8*lag,2+33*t},{70+3*a,-53+8*lag,13+18*t}};
            float w=r(.039f,.098f),tone=r(.33f,1.f),stop=r(.51f,1.f);
            locks.push_back({int(fibres.size()),29});
            for(int k=0;k<29;++k){
                float u=k/28.f,v=stop*u;
                V p=spline(line,v)+V(.96f*wave(8*v+f),.97f*wave(14*v+f),2.46f*wave(11*v+f)+swirl*4.4f*sq(v));
                fibres.push_back({p,w*(1-.91f*ss(.58f,1.f,u)),tone,u,4.3f,f,.31f});
            }
        }
        // Soft regrowth pushed back over the ear by the spectacle arm.
        for(int i=0;i<34;++i){
            float line=r(-1.f,1.f),curl=r(-1.f,1.f),tone=r(.21f,.93f),layer=r(.66f,1.f);
            for(int j=0;j<21;++j){
                float a=line+.113f*r.n(),x=1.7f*r.n()+1.2f*curl,f=r(0,two),finish=min(1.f,layer+.072f*r.n());
                float w=r(.046f,.103f),white=sat(tone+.186f*r.n()),spring=r(.5f,2.2f);
                const V hair[]={{36+x,77+3*a,-37+8*a},{56+x,66+7*a,-48+7*a},{65+x,50+6*a,-48+8*a},
                            {68+x,35+7*a,-43+9*a},{73+x,21+6*a,-31+11*a},{74+x,10+5*a,-17+10*a},
                            {76+x,5+2*a,-7+9*a},{73+x,-5+6*a,10+5*a},{71+x,-20+8*a,13+5*a}};
                locks.push_back({int(fibres.size()),25});
                for(int k=0;k<25;++k){
                    float u=k/24.f,v=u*finish;
                    V p=spline(hair,v)+V(1.09f*wave(v*10.f+f),wave(v*8.78f+f),1.61f*wave(v*7.9f+f));
                    p.z+=7.1f*wave(pi*v)+4.4f*bell(v-.467f,.20f);
                    p.x-=3.23f*bell(v-.416f,.215f);
                    p.x+=spring*wave(v*pi)+curl*2.f*wave(v*5.f);
                    fibres.push_back({p,w*(1-.96f*ss(.64f,1.f,u)),white,u,spring,f,.73f});
                }
            }
        }
    }
    // The silver fibres that have escaped the set. These are short offshoots
    // of the actual comb guides and rise again after crossing another lock.
    void lifted(Random&r){
        int count=int(locks.size());
        for(int i=0;i<count;i++){
            if(r()>.0387f)continue;
            Strand parent=locks[i];
            int start=int(r(.031f,.477f)*parent.n),n=min(parent.n-start,int(r(.48f,.998f)*parent.n));
            if(n<6)continue;
            float phase=r(-pi,pi),height=r(1.3f,9.43f),carry=r(-11.41f,11.41f);
            float curl=r(.49f,1.174f),x0=r(-pi,pi),white=r()<.17f?r(.19f,.42f):r(.71f,.995f);
            float diameter=r(.049f,.093f);
            locks.push_back({int(fibres.size()),n});
            for(int j=0;j<n;j++){
                auto p=fibres[parent.first+start+j].p;
                float u=j/float(n-1);
                V normal=uni(p-V(0,9.1f,8.1f));
                V side=uni(cross(normal,Y+.062f*X));
                float w=wave(pi*u);
                float lift=w*(height+.34f*height*wave(u*9.6f+phase))+.47f*height*sq(u);
                float arc=carry*w*wave(u*6.17f*curl+x0)+1.21f*wave(13.61f*u+phase);
                p+=normal*lift+side*(arc+.67f*carry*u)-Y*(3.71f*sq(u));
                fibres.push_back({p,diameter*(.21f+.79f*ss(0,.12f,u))*(1-.87f*ss(.734f,.99f,u)),white,u,5.4f+height*.62f,x0,.17f});
            }
        }
        // The fine baby hairs at the temple sit over and behind the arm.
        for(int i=0;i<224;i++){
            float dx=r.n()*1.7f,dz=r.n()*3.f,h=r.n(),curl=r.n()*1.9f;
            float phi=r(0,two),diam=r(.046f,.084f),tone=r(.21f,.97f),over=r();
            const V q[]={{64+dx,56+8*h,-45+dz},{74+dx,41+3*h,-40+dz},{78.4f+dx,26+h,-27+dz},
                {78.2f+dx,16+h,-14+dz+curl},{76.3f+dx,9+2*h,-4.f+dz+curl},{73.4f+dx,4.f+3*h,4.f+dz},
                {70+dx,-7.f+4*h,12.f+dz},{67.4f+dx,-18.f+6*h,17.f+dz}};
            int n=24;
            locks.push_back({int(fibres.size()),n});
            for(int j=0;j<n;j++){
                float u=j/float(n-1),v=u*(.629f+.371f*over);
                V p=spline(q,v)+V(wave(9*v+phi)*.81f,wave(7*v+phi)*.471f,wave(11*v+phi)*.92f);
                fibres.push_back({p,diam*(1-.93f*ss(.627f,1.f,u)),tone,u,.624f,phi,.58f});
            }
        }
    }
    static V profile(float t){
        static constexpr V q[]={{.1f,107,.1f},{27,111,26},{51,103,50},{68,88,69},{80,67,84},{85,40,95},{85,8,97},{81,-23,90},{72,-52,80},{61,-73,65},{50,-92,49},{38,-102,40}};
        return spline(q,t*(10.f/11.f));
    }
};
// A deep optical-depth map. A long strand contributes the area of its cylinder
// in each cell, integrated toward a broad illuminant instead of a hard shell.
struct Deep{
    static constexpr int N=154,S=N*N;
    static constexpr float res=.512f;
    Matrix space;
    vector<float>d;
    Deep(V toward){
        V x=uni(cross(Y,toward)),y=cross(toward,x);
        space={x*res,y*res,toward*res};d.assign(N*N*N,0);
    }
    V uv(V p)const{return space.inv(p)+V(N*.5f);}
    void put(V q,float v){
        int x=int(floorf(q.x)),y=int(floorf(q.y)),z=int(floorf(q.z));
        if(unsigned(x)>=N-1||unsigned(y)>=N-1||unsigned(z)>=N-1)return;
        float a=q.x-x,b=q.y-y,c=q.z-z;
        int i=x+N*y+S*z;
        float g0=v*(1-c),g1=v*c;
        d[i]+=g0*(1-b)*(1-a);d[i+1]+=g0*(1-b)*a;
        d[i+N]+=g0*b*(1-a);d[i+N+1]+=g0*b*a;
        d[i+S]+=g1*(1-b)*(1-a);d[i+S+1]+=g1*(1-b)*a;
        d[i+S+N]+=g1*b*(1-a);d[i+S+N+1]+=g1*b*a;
    }
    void integrate(){
        // Diffuse the more distant light-field samples. An individual fine
        // strand casts a narrow shadow on its neighbours and a wide one below.
        for(int z=N-2;z>=0;--z)for(int y=1;y<N-1;y++){
            int i=z*S+y*N+1;
            for(int x=1;x<N-1;++x,++i){
                const float*q=d.data()+i+S;
                d[i]+=.719f*q[0]+.07f*(q[-1]+q[1]+q[-N]+q[N]);
            }
        }
    }
    float sample(V q)const{
        int x=int(floorf(q.x)),y=int(floorf(q.y)),z=int(floorf(q.z));
        if(unsigned(x)>=N-1||unsigned(y)>=N-1||unsigned(z)>=N-1)return 0;
        float a=q.x-x,b=q.y-y,c=q.z-z;
        const float*v=d.data()+x+y*N+z*S;
        return mix(mix(mix(v[0],v[1],a),mix(v[N],v[N+1],a),b),
                   mix(mix(v[S],v[S+1],a),mix(v[S+N],v[S+N+1],a),b),c);
    }
    float at(V p)const{return sample(uv(p)+Z*.716f);}
};
struct LightField{
    Deep rim,sky;
    LightField(const Shot&s,const Groom&g):rim(s.head.inv(s.key)),sky(s.head.inv(s.sky)){
        for(auto run:g.locks){
            auto*f=g.fibres.data()+run.first;
            for(int j=0;j<run.n;j++){
                float len=length(f[min(run.n-1,j+1)].p-f[max(0,j-1)].p)*.5f;
                float val=f[j].width*len*sq(Deep::res)*.832f;
                rim.put(rim.uv(f[j].p),val);sky.put(sky.uv(f[j].p),val);
            }
        }
        rim.integrate();sky.integrate();
    }
};
}

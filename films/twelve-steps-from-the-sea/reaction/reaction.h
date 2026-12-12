// The signal has changed, and she is still here. Motion is accounted in
// source frames so the edit before the half-second of waiting is untouched.
#include <csignal>
namespace Passenger {
#include "../passenger/lighting.hpp"
}
namespace Mei {
float at(){return 311.f*beat;}
float drift(){return ss(224.f,297.f,at());}
float rack(){return ss(240.f,289.f,at());}
inline float bump(float d,float span){return expf(-sq(d/span));}
struct Action{
    float frame=at();
    float loose=ss(223.f,251.5f,frame);
    // The pedestrian light has changed. Weight goes into the free foot,
    // stops, then the chin goes down. The hand keeps the umbrella up.
    float check=bump(frame-255.1f,7.9f);
    float hold=bump(frame-270.3f,8.8f);
    float fall=ss(252.f,288.f,frame);
    float breathe=ss(291.f,311.f,frame);
    float exhale=ss(274.f,300.f,frame);
    float bow=.149f*loose+.407f*fall+.536f*exhale-.063f*breathe-.043f*check-.067f*hold;
    float give=ss(229.f,263.f,frame)-.196f*ss(261.f,283.f,frame)+.074f*ss(285.f,307.f,frame);
    float drop=.009f*loose+.013f*fall+.034f*exhale-.004f*breathe-.002f*check;
    float shoulder=ss(230.f,257.f,frame)-.53f*ss(259.f,278.f,frame)+.34f*ss(280.f,302.f,frame);
    float drag=bump(frame-289.f,8.6f)-.43f*bump(frame-302.7f,6.4f)+.22f*check;
    float gust=bump(frame-252.f,8.6f)-.46f*bump(frame-260.f,5.6f)+.46f*bump(frame-285.f,9.3f);
    float side=drift();
    float t=seconds;
    float spin=.23f+.053f*sinf(t*.97f)+.115f*ss(8.86f,10.28f,t)+.073f*give+.011f*gust;
    V R,F,U=Y,p,r,f,up,head,neck,capA,N;
    Action(const Lens&l){
        float move=ss(-.25f,1.2f,beat),settle=ss(8.86f,10.28f,t);
        R=l.r;F=unit(cross(Y,R));
        float z=1.553f-.111f*move-.450f*side;
        // A quiet sideways creep of the camera reveals her shoulder. The
        // subject keeps her position on the kerb throughout the green light.
        p=l.p+F*z+R*(.737f-.037f*move-.051f*settle+.008f*sinf(t*1.072f)+.195f-.391f*side)-Y*l.p.y;
        float look=.133f+.054f*sinf(.721f*t)+.16f*settle-.096f*bow+.174f*exhale-.044f*check+.021f*hold;
        float pitch=.323f*bow;
        r=rot(R,Y,look);
        V fr=rot(F,Y,look);
        up=unit((Y*cosf(pitch)+fr*sinf(pitch))-r*(.049f*bow+.071f*exhale+.029f*check-.016f*hold));r=unit(r-up*dot(r,up));f=unit(cross(up,r));
        float rest=1.393f-.016f*ss(8.94f,9.62f,t)+.008f*sinf(t*1.67f)*(1.f-.78f*ss(232.f,266.f,frame));
        float ribs=.0034f*check-.0046f*ss(266.f,294.f,frame)+.0014f*breathe;
        neck=p+Y*(1.207f-.008f*loose-.009f*fall-.017f*ss(282.f,305.f,frame)+ribs)
              +R*(.006f*fall-.009f*shoulder)+F*(.018f*fall+.005f*check);
        head=p+Y*(rest-.145f-drop)+up*.144f+f*(.019f*bow+.006f*check)-R*(.008f*give+.009f*exhale+.003f*check);
        float tremor=.025f*expf(-.107f*max(0.f,frame-246.f))*sinf((frame-246.f)*.43f)*ss(242.f,251.f,frame);
        // The grip is held forward of the sternum. Keep the rigid shaft
        // clear of her coat all the way to the hand below the crop.
        N=unit(Y+R*(.245f+.069f*settle+.041f*sinf(.862f*t)-.054f*give+tremor+.012f*gust)+F*(.067f+.043f*sinf(.54f*t)-.022f*give-.011f*drag));
        capA=p+R*(.249f+.019f*sinf(1.32f*t)-.032f*give+.11f*tremor+.0057f*gust)+Y*(1.934f-.026f*settle+.009f*sinf(t*.832f)-.031f*give-.002f*fall-.009f*exhale+.0037f*drag)+F*(.209f+.029f*fall);
    }
};
// Use the passenger's exact comb paths, pigment, wetness and shadow maps.
// The stage renderer uses metres, a moving camera and a different depth
// convention, so the fine fibres are exposed directly onto its near plane.
void bob(Set&s,const Action&a){
    V h=a.head,r=a.r,u=a.up,f=a.f;
    M under(V(.101,.112,.116),HAIR,.39f,-.3f);
    s.oval(h+u*.011f-f*.004f,r*.074f,u*.101f,f*.086f,under,42);
    s.oval(h-u*.032f+f*.013f,r*.064f,u*.062f,f*.068f,M(V(.138,.071,.044),FLESH),37);
    for(int j:{-1,1}){
        V p=h+r*(.074f*j)-u*.023f-f*.004f;
        auto ear=[&](float angle,float v){
            float x=cosf(angle*PI*2)*v,y=sinf(angle*PI*2)*v;
            float edge=.0026f*bump(v-.84f,.147f)+.0017f*bump(v-.531f,.163f)*ss(-.55f,.19f,y);
            float lobe=.0023f*bump(y+.718f,.27f);
            return p+r*(j*(.0021f+.002f*x+edge+lobe))+
                   u*(.0278f*y+.00161f*x-.49f*lobe)-f*(.0134f*x+.00586f*y+.0017f*x*y);
        };
        s.grid(ear,46,18,M(V(.183,.08,.057),FLESH));
        s.oval(p-u*.021f+r*(.0054f*j),r*.0017f,u*.0021f,f*.0021f,brass,9);
        // A glimpse of the same worn acetate arm as the head inclines.
        auto head=[&](float x,float y,float z){return h+(r*(x*j)+u*y-f*z)*.001056f;};
        auto rim=[&](float q){
            float co=cosf(2*PI*q),si=sinf(2*PI*q);
            return head(41.27f+25.65f*co*(1.12f-.12f*sq(co)),1.23f+15.11f*si*(1.24f-.24f*sq(si)),-72.41f+4.97f*co+1.15f*si);
        };
        M acetate(V(.071,.029,.011),PLASTIC);
        for(int k=0;k<38;k++)s.line(rim(k/38.f),rim((k+1)/38.f),.00104f,acetate,6);
        s.curve(head(70,-11,19),head(72,11,21),head(76,10,-25),head(69,8,-58),.00124f,acetate,17,6);
        s.line(head(69,8,-58),rim(.065f),.00118f,acetate,7);
        s.ell(head(69,8,-58),{.0014f,.0015f,.0017f},brass,7);
    }
    auto nape=[&](float q,float v){
        float A=2*PI*q,x=cosf(A),z=sinf(A);
        float crease=v-.485f+.089f*x+.036f*sinf(4*A)+.036f*a.bow;
        float skin=.00081f*bump(crease-.04f,.033f)-.00114f*bump(crease,.021f);
        float rad=.044f+.009f*sq(1.f-v)+.0035f*sinf(3*A+v*1.38f)+skin;
        V base=a.neck+Y*.017f-a.F*.007f;
        return mix(base,h-u*.049f-f*.008f,v)+r*(x*rad)+f*(z*rad*1.11f);
    };
    s.grid(nape,66,34,M(V(.148,.067,.042),FLESH));
}
void comb(const Action&a,const Lens&lens,const Surface&b,RGB&c,vector<float>&alpha){
    using P=Passenger::V;
    static const Passenger::hair::Groom g;
    V viewZ=unit(lens.p-a.head),viewX=unit(cross(Y,viewZ)),viewY=cross(viewZ,viewX);
    auto local=[&](V d){return P(dot(viewX,d),dot(viewY,d),dot(viewZ,d));};
    Passenger::Shot light(32,16,0.f);
    light.sec=a.t;
    light.head={local(a.r),local(a.up),local(-a.f)};
    light.key=local(unit(-a.R*.91f+Y*.63f+a.F*.387f));
    light.sky=local(unit(Y*.78f-a.R*.21f-a.F*.54f));
    light.edge=local(unit(a.R*.54f+Y*.29f+a.F*.484f));
    light.keyColor=P(.61f,.889f,.99f);
    light.skyColor=P(.166f,.213f,.254f);
    light.edgeColor=P(.218f,.082f,.036f);
    Passenger::hair::LightField field(light,g);
    Passenger::Expose expose(light,field);
    V centre=lens.proj(a.head);
    float radius=lens.F*.171f/max(.61f,centre.z-.184f);
    int x0=max(0,int(centre.x-radius)),y0=max(0,int(centre.y-radius));
    int w=min(lens.w,int(centre.x+radius+2))-x0,h=min(lens.h,int(centre.y+radius+2))-y0;
    if(w<=0||h<=0)return;
    constexpr int N=992;
    struct Sample{V c;float coverage=0;};
    struct Vertex{V q,c;float d;};
    struct Segment{int v,next;};
    vector<Sample> film(w*h);
    vector<Vertex> path(g.fibres.size());
    vector<Segment> runs;runs.reserve(path.size());
    array<int,N> first;first.fill(-1);
    float lift=.55f+.45f*ss(227.f,274.f,a.frame);
    // Fixed strand identities and area coverage keep the tips stable in
    // the focus pull, where a single fibre can be a fraction of a pixel.
    for(auto run:g.locks){
        const auto* f=g.fibres.data()+run.first;
        for(int j=0;j<run.n;++j){
            P p=f[j].p;
            float tip=sq(f[j].tip),loose=ss(1.4f,7.4f,f[j].frizz),low=ss(-24.f,-76.f,p.y);
            float contact=low*ss(17.f,61.f,p.z);
            // Rain has pressed down the lock outside the umbrella's left
            // edge. The shorter pieces are caught behind the spectacle arm.
            float temple=ss(-36.f,-76.f,p.x)*ss(29.f,-33.f,p.z)*bump(p.y-38.f,43.f);
            p.x+=8.71f*temple;
            p.z+=11.61f*temple;
            p.y-=4.31f*temple;
            p.x+=tip*(.52f+loose)*(1.62f*a.drag+.96f*a.gust+.47f*sinf(f[j].phase+2.1f*a.t))+.84f*contact*a.exhale;
            p.z+=tip*(.58f+.51f*f[j].damp)*(1.17f*a.drag-.73f*a.gust)-2.83f*contact*a.bow;
            p.y-=low*(3.84f+tip*1.61f*f[j].damp);
            const float mm=.001056f;
            V world=a.head+(a.r*p.x+a.up*p.y-a.f*p.z)*mm;
            V q=lens.proj(world)-V(x0+.5f,y0+.5f,0);
            Vertex&out=path[run.first+j];
            out.q=q;
            out.d=f[j].width*mm*lens.F/q.z;
            if(q.x<-17.f||q.x>w+17.f||q.y<-17.f||q.y>h+17.f)continue;
            P tangent=light.head.vec(Passenger::uni(f[min(run.n-1,j+1)].p-f[max(0,j-1)].p));
            P normal=light.head.vec(Passenger::uni((p-P(-1.41f,15.36f,8.4f))*P(1.12f,.928f,1.f)));
            P rgb=expose.hairColor(f[j],tangent,p,normal);
            float red=ss(.33f,.91f,normal.y)*(.038f+.09f*f[j].white);
            out.c=(V(rgb.x,rgb.y,rgb.z)*V(.863f,.951f,.987f)+V(.19f,.079f,.062f)*red)*lift;
            if(j==0)continue;
            int index=run.first+j-1;
            float z=.5f*(q.z+path[index].q.z);
            int bin=clamp(int(N*.5f+(z-centre.z)*2900.f),0,N-1);
            runs.push_back({index,first[bin]});first[bin]=int(runs.size()-1);
        }
    }
    auto lay=[&](int x,int y,float depth,V colour,float weight){
        if(unsigned(x)>=unsigned(w)||unsigned(y)>=unsigned(h))return;
        Sample&q=film[x+y*w];
        if(q.coverage>.998f||b.inv[x+x0+(y+y0)*lens.w]*depth>1.00001f)return;
        float cover=min(.976f,weight)*(1-q.coverage);
        q.coverage+=cover;q.c+=colour*cover;
    };
    for(int bin=0;bin<N;++bin)for(int k=first[bin];k>=0;k=runs[k].next){
        int index=runs[k].v;
        const Vertex&p=path[index],&q=path[index+1];
        V d=q.q-p.q;
        bool hor=abs(d.x)>=abs(d.y);
        float x=hor?p.q.x:p.q.y,y=hor?p.q.y:p.q.x,dx=hor?d.x:d.y;
        if(abs(dx)<.0001f)continue;
        float slope=(hor?d.y:d.x)/dx,norm=sqrtf(1+slope*slope);
        float u=min(x,x+dx),v=max(x,x+dx);
        int i0=max(0,int(floorf(u+.5f))),i1=min((hor?w:h)-1,int(floorf(v+.5f)));
        for(int i=i0;i<=i1;++i){
            float l=max(u,i-.5f),r=min(v,i+.5f);
            float t=(.5f*(l+r)-x)/dx,b=y+t*(hor?d.y:d.x);
            int j=int(floorf(b));float g=b-j;
            float weight=norm*mix(p.d,q.d,t)*(r-l);
            V col=mix(p.c,q.c,t);float z=mix(p.q.z,q.q.z,t);
            if(hor){lay(i,j,z,col,weight*(1-g));lay(i,j+1,z,col,weight*g);}
            else{lay(j,i,z,col,weight*(1-g));lay(j+1,i,z,col,weight*g);}
        }
    }
    for(int y=0;y<h;++y)for(int x=0;x<w;++x){
        const Sample&q=film[x+y*w];if(q.coverage<.00001f)continue;
        int i=x+x0+(y+y0)*lens.w;
        c[i]=q.c+c[i]*(1-q.coverage);
        alpha[i]=q.coverage+alpha[i]*(1-q.coverage);
    }
}
void mac(Set&s,const Action&a){
    V p=a.neck,r=rot(a.R,Y,.108f+.03f*a.shoulder),f=rot(a.F,Y,.108f+.03f*a.shoulder);
    M teal(V(.027,.094,.097),FABRIC),lapel(V(.039,.128,.13),FABRIC),seam(V(.082,.165,.173),FABRIC);
    auto body=[&](float u,float v){
        float A=2*PI*u;
        float w=cosf(A),b=sinf(A),back=ss(.19f,-.67f,b);
        float width=.225f-.149f*powf(v,11.5f)+.004f*cosf(6*A+v);
        float depth=.142f-.081f*powf(v,8.f);
        float pull=A-4.02f-.63f*(v-.81f)-.047f*sinf(v*17.2f)+.018f*a.shoulder;
        float fold=(.0051f*bump(pull+.083f,.052f)-.0047f*bump(pull,.035f)+.0027f*bump(pull-.084f,.056f))*bump(v-.856f,.136f);
        float pleat=.0036f*sinf(11*A+v*3.42f)+.0019f*sinf(23*A+v*5.f+.611f*sinf(8.36f*v));
        pleat+=fold+.0023f*sinf(29*A-11.3f*v)*back*bump(v-.88f,.168f);
        float x=(width+pleat)*cosf(A);
        float z=(depth+pleat)*sinf(A)-.012f;
        float y=-.388f+.454f*v-.017f*sq(w)*v-.009f*a.shoulder*max(0.f,-w)*v;
        // The raised arm holds the shaft, the free shoulder gives first.
        y+=.003f*sinf(13*A+v*5)*v+.0037f*w*v+.009f*w*ss(.61f,.93f,v)+.64f*fold;
        z-=back*(.0051f*a.exhale+.002f*a.hold)*bump(v-.81f,.188f);
        return p+r*x+f*z+Y*y;
    };
    s.grid(body,142,57,teal);
    M binding{V(.017,.057,.058),FABRIC};
    auto seamAt=[&](float x,float y){
        float u=.495f+.493f*x;
        float v=.876f+.039f*sq(2*x-1)+.006f*sinf(7*x)+y;
        return body(u,v)+unit(r*cosf(u*PI*2)+f*sinf(u*PI*2))*.0021f+Y*.00068f;
    };
    for(int i=0;i<128;i++){
        float t=i/128.f,t1=(i+1)/128.f;
        s.line(seamAt(t,0),seamAt(t1,0),.0021f,binding,5);
        s.line(seamAt(t,.007f),seamAt(t1,.007f),.00131f,lapel,5);
        if(i%2==0)s.line(seamAt(t,.014f),seamAt(t1,.014f),.00056f,seam,4);
    }
    Rnd rain(1720);
    for(int i=0;i<490;i++){
        float u=rain(.456f,.985f),v=rain(.763f,.978f);
        V q=body(u,v);
        float rr=(.00037f+.0012f*sq(rain()))*(.54f+.46f*ss(.67f,.98f,v));
        s.ell(q+Y*(rr*.14f),{rr,rr*.58f,rr*1.21f},M(V(.229,.351,.372),WATER,rain()*.26f,.3f),5);
    }
    for(int j:{-1,1}){
        V c=p+r*(j*.168f)-Y*(.023f+(j<0?.008f*a.shoulder:-.006f*a.give))+f*(j>0?.009f*a.give:0.f);
        s.grid([&](float u,float v){
            float A=u*PI*2,b=v*PI*.5f;
            float crease=v-.593f+.126f*cosf(A+.41f*j);
            float k=(.075f+.004f*sinf(A*7+v*3.f)+.0026f*sinf(16*A+v*6)
                     +.0046f*bump(crease+.067f,.061f)-.0043f*bump(crease,.04f))*cosf(b);
            return c+r*(j*(.036f-.044f*v)+cosf(A)*k)+f*(sinf(A)*k*1.29f)+Y*(-.269f+.31f*sinf(b));
        },49,26,teal);
    }
    auto collar=[&](float u,float v){
        float A=u*2*PI;
        float w=.132f+.003f*sinf(6*A)+.003f*cosf(9*A+1.3f);
        float d=.113f+.002f*sinf(7*A+.36f);
        float pinch=A-5.26f+.257f*v+.036f*sinf(5.9f*v)-.01f*a.bow;
        float fold=(.006f*bump(pinch+.085f,.087f)-.003f*bump(pinch,.049f))*bump(v-.34f,.561f);
        float stand=.0027f*bump(v-.08f,.042f)-.0016f*bump(v-.12f,.037f)+.0019f*bump(v-.957f,.049f);
        float k=1-.33f*v+.025f*sinf(3*A+v*4.6f)-.052f*sinf(PI*v);
        float z=(d*k+stand+fold)*sinf(A)-.014f+.003f*a.exhale*v;
        float y=.012f+.063f*v+.0045f*cosf(3*A)+.002f*sinf(8*A)+.69f*fold+.007f*cosf(A);
        y-=v*(.0096f+.004f*a.bow)*bump(A-4.872f,.533f);
        return p+r*((w*k+stand+fold)*cosf(A))+f*z+Y*y;
    };
    s.grid(collar,128,32,lapel);
    for(float j:{.024f,.903f,.994f}){
        V prev=collar(0,j);
        for(int i=1;i<=101;i++){
            V q=collar(i/101.f,j);
            s.line(prev,q,j<.1f?.0018f:.00123f,j>.97f?teal:(j<.1f?binding:seam),5);prev=q;
        }
    }
    auto yoke=[&](float x){
        return p+r*x-f*(.146f-.042f*sq(x/.18f))-Y*(.046f+.040f*sq(x/.18f)) + Y*(.004f*sinf(41*x));
    };
    for(int i=0;i<48;i++){
        V q=yoke(-.179f+.358f*i/48.f),q1=yoke(-.179f+.358f*(i+1)/48.f);
        s.line(q,q1,.0015f,lapel,5);
        s.line(q-Y*.004f,q1-Y*.004f,.00054f,seam,4);
    }
}
void wetSilk(Set&s,const Action&a){
    V apex=a.capA,N=a.N;
    V v0=unit(cross(N,a.F)),v1=cross(v0,N);
    float yaw=a.spin;
    // A blackened-steel pole. The narrow wet return from the bank
    // separates it from the dark glass between canopy and shoulder.
    s.cyl(apex-N*.93f,apex+N*.023f,.0058f,M(iron.c,METAL,73.f),24);
    V hub=apex-N*.30f;
    s.cyl(hub-N*.014f,hub+N*.013f,.0116f,iron,12);
    s.cyl(hub-N*.0155f,hub-N*.013f,.0121f,lead,12);
    s.cyl(hub+N*.0119f,hub+N*.016f,.0111f,lead,12);
    Rnd rng(836);
    for(int i=0;i<8;i++){
        auto panel=[&](float u,float v){
            float phi=yaw+(i+u)*PI*.25f;
            float k=sinf(PI*u)*v;
            // The same displaced tip anchors both neighbouring gores.
            // A permanent crease from closing the umbrella runs between ribs.
            float bent=mix(hsh(i,19),hsh((i+1)%8,19),u)-.5f;
            float slack=hsh(i,79)-.5f;
            float bias=u-.502f+.046f*sinf(4.2f*v+i)+.062f*slack;
            float ridge=.0058f*bump(bias,.041f)-.0029f*bump(bias-.069f,.053f);
            float fan=(.00231f*sinf(27.f*u-3.36f*v+3.71f*i)+.00116f*sinf(48.3f*u+3.7f*v+i))*ss(.427f,.93f,v);
            float wrinkle=.00114f*sinf(v*59.f+6.9f*u+1.81f*i)*ss(.38f,.89f,v);
            float crease=bump(v-.75f-.062f*sinf(PI*u+.9f*i),.035f);
            float fold=(ridge+fan+wrinkle+.00151f*crease)*(.46f+.54f*v);
            float rr=.52f*v*(1-(.067f+.016f*slack)*sq(v)*k)+.006f*bent*v*v;
            rr+=.00153f*sinf(31.1f*u+.72f*i)*k*ss(.84f,.996f,v);
            float edge=.013f*bent*v*v+.0068f*k*(slack+.4f*a.gust)*v;
            return apex+(v0*cosf(phi)+v1*sinf(phi))*rr-N*(.224f*v*v+.053f*v-.022f*k+fold*k+edge);
        };
        M silk(V(.412,.024,.012)*(.762f+.38f*hsh(i,85)),SHADE_RED,i,0);
        M binding(V(.273,.024,.012),SHADE_RED,i,1);
        s.grid(panel,45,33,silk);
        for(int j=0;j<40;j++){
            float k=j/40.f,l=(j+1)/40.f;
            V u=panel(0,k),v=panel(0,l);
            s.line(u-N*.0037f,v-N*.0037f,.00164f,iron);
            s.line(u+N*.001f,v+N*.001f,.002f,binding);
            u=panel(k,1);v=panel(l,1);
            s.line(u,v,.00224f,binding,6);
            s.line(panel(k,.989f),panel(l,.989f),.0008f,binding,5);
            if(j%2==0)s.line(panel(k,.984f)-N*.00071f,panel(k+.012f,.984f)-N*.00071f,.00049f,binding,4);
        }
        V end=panel(0,.62f);
        s.line(hub,end,.00154f,lead);
        s.ell(end,{.004,.005,.004},lead,9);
        for(int j=0;j<6;j++){
            float t=.538f+.073f*j;
            V u=panel(0,t)-N*.0031f,v=panel(0,t+.011f)-N*.0031f;
            s.cyl(u,v,.0031f,binding,7);
        }
        V tip=panel(0,1);
        float phase=fract((a.frame+13.f*i-272.f)/54.f);
        float drop=ss(0.f,.837f,phase),k=.00136f+.0019f*drop;
        s.ell(tip-Y*(.011f+.0036f*drop),{k*.77f,k*1.33f,k*.77f},M(V(.217,.351,.38),WATER,.917f,.42f),9);
        if(phase>.837f){
            float dt=(phase-.837f)*2.25f;
            V o=tip-Y*(.0145f+4.902f*dt*dt)+a.R*(.035f*dt);
            s.ell(o,{.00192f,.003f+.034f*dt,.0017f},M(V(.216,.35,.38),WATER,.74f,.7f),8);
        }
        V bow=panel(0,.899f);
        s.cyl(bow-N*.004f,bow+N*.002f,.0031f,steel,7);
        s.ell(panel(0,1)-N*.001f,{.0049f,.0087f,.0052f},lead,9);
        float pool=rng(.127f,.863f);
        for(int j=0;j<27;j++){
            float u=j<8?sat(pool+.044f*rng.bell()):rng(),r=.00049f+.00191f*sq(rng()),ph=rng();
            V q=panel(u,1)-Y*(.0014f+r*.91f);
            M drop(V(.31,.541,.575),WATER,rng(),ph);
            s.ell(q,{r,r*(1.36f+.21f*sinf(5*a.t+ph*4.f)),r},drop,6);
            if(j%7==0){
                float t=fract(a.t*(.79f+ph*.79f)+ph*13.f);
                if(t<.34f){
                    V g=q-Y*(4.901f*t*t)+a.R*(t*.034f);
                    s.ell(g,{r*.73f,r*(1.31f+14.f*t),r*.77f},drop,7);
                }
            }
        }
    }
}
}
namespace Mei {
V light(const Action&a,const T&t,V p,V n,V eye){
    V R=a.R,F=a.F;
    V cool=unit(-R*.91f+Y*.63f+F*.387f),warm=unit(R*.54f+Y*.29f+F*.484f);
    float nv=sat(dot(n,eye)),rim=sq(1-nv);
    float sky=sat(n.y*.735f+.329f),key=sat(dot(n,cool)),edge=sat(dot(n,warm));
    V m=t.m.c;
    if(t.m.k==METAL&&t.m.a==73.f){
        V origin=p-a.capA;
        float h=-dot(origin,a.N),v=dot(origin,a.R);
        V light=cool-a.N*dot(cool,a.N),out=eye-a.N*dot(eye,a.N);
        float rim=powf(sat(dot(n,unit(unit(light)+unit(out)))),19.f);
        float wear=.48f+.31f*noise(h*58.f,v*241.f)+.23f*noise(h*11.7f,v*197.f);
        float ring=ss(.008f,.001f,abs(h-.472f));
        float wet=ss(.283f,.371f,h)*(1.f-.48f*ss(.412f,.749f,h));
        return V(.0049f,.0069f,.0073f)*(.71f+.39f*key)
            +V(.045f,.075f,.085f)*((.225f+.77f*wet)*wear*rim+.104f*edge+.081f*ring);
    }
    if(t.m.k==HAIR)return m*(.052f+.046f*sky+.031f*key);
    if(t.m.k==PLASTIC||t.m.k==BRASS){
        V d=p-a.head;
        float age=noise(dot(d,a.f)*471.f,dot(d,a.up)*431.f);
        float glint=powf(sat(dot(n,unit(cool+eye))),41.f);
        float lamp=powf(sat(dot(n,unit(warm+eye))),31.f);
        bool gold=t.m.k==BRASS;
        V tint=gold?V(.752,.423,.106):m*(.86f+.84f*age);
        return tint*(.047f+.212f*key+.116f*edge+.062f*sky)
               +V(.516,.734,.746)*glint*(gold?.76f:.31f)+V(.711,.31,.093)*lamp*.52f;
    }
    if(t.m.k==SHADE_RED){
        V rel=p-a.capA;
        // Use the rotating frame of the cloth for every mark, including
        // the dampness darkening the folded selvage and the little crease.
        V e0=unit(cross(a.N,F)),e1=cross(e0,a.N);
        float x=dot(rel,e0),y=dot(rel,e1);
        float u=fract((atan2f(y,x)-a.spin)*(4.f/PI));
        float length=sqrtf(x*x+y*y)/.52f;
        int panel=int(t.m.a+.5f);
        float slack=hsh(panel,79)-.5f;
        float factor=(.067f+.016f*slack)*sinf(PI*u);
        float v=length/(1-.983f*factor*length*length*length);
        v=length/(1-factor*v*v*v);
        float fibers=noise(u*148-v*13.f,v*254);
        float texture=noise(u*39+panel*11,v*53);
        float clouds=fb(u*7.76f+5.f*panel,v*9.8f+.3f*texture);
        float wet=ss(.448f,.74f,clouds+.127f*ss(.698f,.973f,v)+.081f*texture-.031f);
        float veil=ss(.823f,.987f,v)*ss(.29f,.881f,noise(u*37.f+panel,v*11.7f));
        float seam=ss(.046f,.005f,min(u,1-u));
        float selvedge=ss(.967f,.993f,v);
        float bias=u-.502f+.046f*sinf(4.2f*v+panel)+.062f*slack;
        float crush=bump(bias,.023f)-.418f*bump(bias+.041f,.038f);
        float fade=ss(.36f,.833f,fb(u*5.4f+panel*9,v*4.3f))*(.41f+.59f*v);
        float rear=dot(n,F);
        float transmission=.245f+.418f*sat(dot(-n,cool))+.189f*sat(n.y)+.173f*ss(.318f,.032f,abs(dot(rel,R)+.156f*dot(rel,F)+.23f));
        V col=m*V(.492,.467,.432)*transmission*(.777f+.147f*fibers+.139f*texture+.11f*clouds);
        col+=V(.447,.034,.014)*(.032f+.087f*ss(-.41f,.65f,rear)+.097f*rim);
        col*=1-.263f*wet-.167f*veil-.143f*crush;
        col+=V(.023,.011,.008f)*fade*(.34f+.87f*texture);
        col*=1-.248f*seam-.221f*selvedge;
        float scatter=powf(sat(dot(n,unit(eye+cool))),22.f);
        col+=V(.046,.059,.061)*(.267f*rim+.231f*wet*scatter)*(.69f+.48f*fibers);
        if(t.m.b>.9f)col*=.522f+.15f*texture;
        return col;
    }
    if(t.m.k==WATER){
        float reflected=powf(sat(dot(n,unit(cool+eye))),17.f);
        float lamp=powf(sat(dot(n,unit(warm+eye))),23.f);
        float pool=ss(.26f,.81f,t.m.a);
        V water=V(.01,.024,.028)+V(.14,.213,.22)*(key*.25f+sq(rim)*.46f);
        water+=V(.764,.983,1.13)*(reflected*(.55f+.62f*pool)+.18f*pool*sq(rim));
        water+=V(.793,.267,.107)*(.48f*lamp+.051f*pool*edge);
        return water*(.63f+.79f*t.m.a);
    }
    if(t.m.k==FABRIC){
        V q=p-a.neck;
        float x=dot(q,R),y=q.y;
        float w=fb(x*38,y*19),fiber=noise(x*532+y*107,y*617);
        float k=sq(sat(dot(n,unit(-R*.47f+Y*.79f-F*.48f))));
        float grazing=sq(1-nv);
        float damp=ss(.552f,.811f,noise(64*x,87*y)*.73f+.39f*w);
        float nap=noise(172*x+48*y,96*y);
        V col=m*(V(.127,.186,.197)*(.36f+.68f*sky)+V(.208,.337,.348)*key);
        col+=V(.057,.094,.104)*(k*(.141f+.262f*w)+.197f*rim);
        col+=V(.126,.148,.122)*key*sat(grazing+.021f)*.46f;
        col=col*(1-.291f*damp)+V(.073,.113,.126)*k*sq(damp)*.283f;
        float shade=ss(.055f,.148f,abs(x-.001f)+.66f*abs(y-.087f));
        return col*(.593f+.331f*w+.233f*fiber+.082f*nap)*(.61f+.39f*shade);
    }
    if(t.m.k==FLESH){
        V rel=p-a.neck;float q=dot(rel,a.r);
        float tone=.81f+.27f*noise(q*126,rel.y*171)+.131f*noise(q*436,rel.y*503);
        float folds=1-.19f*bump(rel.y-.047f-.019f*q+.001f*sinf(96.f*q),.0016f);
        return V(.064,.041,.029)*(.37f+.52f*key+.17f*sky)*tone*folds;
    }
    return m*(V(.083,.099,.127)*(.36f+.72f*sky)+V(.091,.122,.142)*rim);
}
// Constant-cost fractional blur avoids radius steps during the focus pull.
template<class T> void box(vector<T>&plane,int w,int h,float radius){
    if(radius<.001f)return;
    vector<T> buf(w*h);
    int r=int(radius);
    float e=radius-r,Q=1/(2*radius+1);
    auto line=[&](const T*src,T*dst,int n,int step){
        T sum=src[0]*float(r+1);
        for(int i=1;i<=r;i++)sum+=src[min(n-1,i)*step];
        for(int i=0;i<n;i++){
            T left=src[max(0,i-r-1)*step],right=src[min(n-1,i+r+1)*step];
            dst[i*step]=(sum+(left+right)*e)*Q;
            sum+=right-src[max(0,i-r)*step];
        }
    };
    for(int j=0;j<h;j++)line(plane.data()+j*w,buf.data()+j*w,w,1);
    for(int i=0;i<w;i++)line(buf.data()+i,plane.data()+i,h,w);
}
void portrait(Frame&dst,Lens lens){
    // One near subject for the full take. Mei stays in the present even
    // when she sees the watchmaker in daylight across the road.
    float focus=rack();
    Action a(lens);
    int offset=dst.w*44/100;
    lens.cx-=offset;lens.w-=offset;
    int w=lens.w,h=lens.h;
    Set s;s.ts.reserve(146000);
    bob(s,a);mac(s,a);wetSilk(s,a);
    Surface b(w,h);b.raster(s,lens);
    RGB c(w*h);vector<float> alpha(w*h);
    for(int i=0;i<w*h;i++){
        if(b.id[i]<0)continue;
        auto&t=s.ts[b.id[i]];
        V d=lens.ray(i%w+.5f,i/w+.5f),eye=unit(-d);
        V p=lens.p+d/b.inv[i],n=normAt(t,p);
        if(dot(n,eye)<0)n=-n;
        c[i]=light(a,t,p,n,eye);
        alpha[i]=1;
    }
    comb(a,lens,b,c,alpha);
    float fr=dst.w*(.00639f*(1-focus)+.000172f*focus);
    for(int j=0;j<3;j++){box(alpha,w,h,fr);box(c,w,h,fr);}
    if(focus>0){
        float radius=.00585f*dst.w*focus;
        for(int j=0;j<3;j++)box(dst.col,dst.w,dst.h,radius);
    }
    if(focus>.074f){
        Lens sky=lens;sky.w=dst.w;sky.cx+=offset;
        Rnd drip(276905);
        for(int i=0;i<405;i++){
            float depth=drip(1.671f,4.153f),sx=drip(-.631f,.606f)*depth;
            float speed=drip(3.31f,6.341f),wind=drip(.13f,.52f);
            float phase=fract(drip()+a.t*speed/3.61f);
            V p=sky.p+sky.f*depth+sky.r*(sx+wind*(a.t-11.f))+Y*(1.81f-3.61f*phase);
            V q=p+(sky.r*wind-Y*speed)*.013f;
            float k=focus*(.0024f+.028f*quad(drip()))*(.4f+.7f*ss(4.17f,1.67f,depth));
            streak(dst,sky.proj(p),sky.proj(q),max(.506f,dst.w*drip(.00022f,.00066f)),V(.52,.781,.869)*k);
        }
    }
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        int i=y*dst.w+x+offset,j=y*w+x;
        // As the warm shop light dies the grey daylight returns to the silk.
        V spill=mix(V(1.34f,1.079f,.831f),V(1),ss(190.f,233.f,a.frame));
        V v=c[j]*spill+dst.col[i]*(1-sat(alpha[j]));
        dst.col[i]=v;
    }
}
}

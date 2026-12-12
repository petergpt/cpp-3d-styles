#pragma once
#include "radiance.h"
struct Sea{
    struct Wave{float x,z,omega,amplitude,slopex,slopez,phase;};
    static const int N=19;
    Wave waves[N];
    Camera cam;float time;
    BoatPose boat;
    V eye,normal;
    Sea(Camera c,float s,const BoatPose& boat):cam(c),time(s),boat(boat){
        RNG r(870281);
        for(int j=0;j<N;j++){
            float angle=r(-1.18f,1.07f)+(j%7==3?PI:0.f);
            float wavelength=17.41f*powf(.799f,j);
            float k=TAU/wavelength;
            float x=sinf(angle)*k,z=cosf(angle)*k,omega=sqrtf(9.81f*k);
            float steep=r(.014f,.036f)*(j<3?.71f:1.f);
            float a=steep/k;
            waves[j]={x,z,omega,a,a*x,a*z,r(0,TAU)-omega*s};
        }
        eye=cam.p;normal=un(V(boat.v.x,0,boat.v.z));
    }
    inline float horizon(float x)const{
        float yy=(cam.f.y+cam.r.y*(x-cam.cx)/cam.F)/cam.u.y;
        return cam.cy+yy*cam.F;
    }
    inline V skyReflect(const Pic& base,float x,float y,float horizon,float dark)const{
        V low=rgb(14,35,44);
        if(y>horizon)return low*(.5f+.5f*dark);
        if(y<0)return mix(rgb(44,74,98),base.sample(x,0),ss(-cam.h*.25f,0,y));
        return base.sample(x,y);
    }
    // Expanding rings on a water plane. Footprint integration removes subpixel
    // circles at grazing angles. No frame-indexed randomness or texture in lens space.
    inline float drop(V p,float dx,float dz,float&sx,float&sz)const{
        if(dz>.58f)return 0;
        float a=p.x*1.84f,b=p.z*1.84f;
        int i=(int)floorf(a),j=(int)floorf(b);
        float k=time*1.74f+h(i,j,161),life=fr(k);
        int n=(int)floorf(k);
        float x=fr(a)-.27f-.46f*h(i,j,432+n),z=fr(b)-.27f-.46f*h(i,j,41-n);
        float r=sqrtf(sq(x)+sq(z)+.00001f);
        float width=.029f+.97f*dx+.084f*dz;
        float d=(r-.014f-.264f*life)/width;
        float weight=ss(.58f,.126f,dz)*ss(0,.075f,life)*sq(1-life);
        float ring=gaussian(d)*weight;
        float slope=.061f*d*ring/r;
        sx+=x*slope;sz+=z*slope;
        return ring;
    }
    inline V shade(const Frame&fr,const Waterfront&front,float x,float y,float jit,float&depth)const{
        const Pic&base=fr.color;
        V ray=cam.ray(x,y);
        float dw=eye.y/max(.0001f,-ray.y);depth=dw;
        float proj=dw/cam.F,dz=proj*dw/eye.y;
        V p=eye+ray*dw;
        float sx=0,sz=0,height=0;
        float sweep=noise(p.x*.089f+time*.12f,p.z*.165f-time*.037f,749);
        float drift=noise(p.x*.271f+time*.211f,p.z*.037f+time*.067f,727);
        float xw=p.x+.68f*sweep+.246f*drift,zw=p.z+.52f*sweep-.17f*drift;
        for(int k=0;k<N;k++){
            const auto&a=waves[k];
            float damp=sq(a.z*dz)+sq(a.x*proj);
            float amp=.009f+.991f/(1+.147f*damp);
            float q=a.x*xw+a.z*zw+a.phase,c=cosf(q)*amp;
            if(k<6)height+=a.amplitude*sinf(q);
            sx+=a.slopex*c;sz+=a.slopez*c;
        }
        V d=p-boat.p;float along=dot(d,boat.u),across=dot(d,boat.v),za=abs(across);
        float port=across<0?-1.f:1.f;
        float wake=0,foam=0,white=0,shipShade=0,lace=0,chop=0,trough=0;
        if(along<20&&along>-99&&za<40){
            float rear=max(0.f,-along-11.65f),bow=max(0.f,16.8f-along);
            float side=clip(4.41f*sqrtf(max(0.f,1.f-q4(along/16.75f))),0.f,4.42f);
            // The ferry displaces a changing crest. Swirl the old propeller race
            // in the current while the pressure wave stays attached to the bow.
            float eddy=fb(p.x*.164f+.133f*time,p.z*.313f-.147f*time,588);
            float displaced=across+(eddy-.5f)*(1.54f+.148f*rear)+.56f*sinf(.312f*along-1.23f*time+.7f*port);
            float race=abs(displaced);
            float eb=za-(2.48f+.199f*bow+1.17f*ss(2,11,bow))+.92f*(eddy-.5f);

            float es=race-(2.41f+.226f*rear);
            float swirl=fb(p.x*.72f-time*.61f,p.z*1.1f+time*.51f,296);
            float fine=noise(p.x*6.3f+time*.91f,p.z*7.85f-time*1.42f,815);
            float ruffles=.68f*swirl+.32f*fine;
            float wa=gaussian(eb/(1.41f+bow*.147f))*ss(-2,5,bow)*ss(78,2,bow);
            float origin=ss(-10,-20,along)*ss(-93,-18,along);
            float wb=gaussian(es/(1.53f+.13f*rear))*origin;
            float trail=gaussian(race/(2.13f+rear*.136f))*origin;
            float cell=fb(p.x*.56f+2.44f*eddy-time*.372f,p.z*.68f-.21f*rear+time*.139f,178);
            lace=ss(.312f,.708f,.59f*cell+.29f*swirl+.121f*fine);
            float contact=gaussian((za-side)*1.23f)*ss(17.44f,13.86f,abs(along));
            float front=gaussian((along-14.8f)*.47f)*gaussian((za-2.71f)*.52f);
            wake=wa+.87f*wb+trail+contact*.62f;
            float steep=sinf(eb*(4.87f-.033f*bow)+swirl*5.7f+.94f*time);
            sz+=port*(.066f*(wa+.4f*wb)*steep+.17f*wake*(fine-.5f));
            sx+=.053f*(wb+.27f*wa)*cosf(eb*4.21f+swirl*3.81f-time*2.3f);
            float prop=sinf(es*3.6f+cell*5.3f-time*2.93f);
            chop=sat(.67f*(wa+wb)+.54f*trail);
            sz+=port*.061f*prop*chop;
            sx+=.095f*chop*(eddy+fine-1.f);
            float broken=.136f+.93f*lace+.326f*ss(.057f,.912f,prop);
            float old=ss(4.f,26.f,rear);
            float shear=noise(p.x*.186f+.13f*time,p.z*.126f+.59f*eddy,1193);
            float wear=ss(.273f,.689f,.74f*shear+.19f*eddy+.07f*cell);
            float core=gaussian(race/(.91f+.087f*rear))*old;
            float gaps=1-old*(.865f-.747f*wear);
            foam=(.283f*wa+.611f*wb*gaps+.721f*trail*gaps*(1-.71f*core))*broken+.52f*contact+.78f*front;
            white=ss(.407f,.695f,ruffles+.243f*steep+.112f*trail+.134f*(cell-.5f));
            float opening=5.13f+.166f*rear;
            float slot=gaussian((race-.37f*opening)/(.77f*opening));
            trough=slot*ss(18,9,along)*ss(-77,-14,along)*(.54f+.34f*eddy+.18f*prop);
            shipShade=gaussian(za*.119f)*ss(21,13,abs(along));
        }
        float wind=fb(xw*1.28f+time*.61f,zw*2.47f+time*.78f,461);
        float ripple=noise(p.x*4.97f-time*1.08f,p.z*8.66f+time*.72f,721);
        float far=ss(151,562,dw);
        float visibleRipple=(1-.94f*far)*(.19f+.81f*ss(1.21f,.093f,dz));
        // Band-limit the fine waves with distance. Main reflected streaks
        // advect in the harbour, with their angular span shrinking offshore.
        float invZ=1.f/max(24.f,p.z),bearing=p.x*invZ,down=10.83f*invZ;
        float surge=noise(bearing*43.6f+.087f*time,down*211.f-.62f*time,881);
        float waveLace=noise(bearing*154.f+time*.497f+.65f*surge,down*854.f-time*2.61f+.781f*surge,481);
        float waveSmall=noise(bearing*508.f-time*.918f,down*2193.f-time*4.76f,884);
        float streaks=.653f*waveLace+.273f*waveSmall+.074f*surge-.5f;
        float gust=.559f+.647f*sweep+.193f*drift;
        float micro=drop(p,proj,dz,sx,sz);
        sx=gust*sx+.026f*(ripple-.5f)*visibleRipple+.008f*(jit-.5f)+.067f*far*streaks;
        sz=gust*sz+(.058f*(wind-.5f)+.048f*(ripple-.5f))*visibleRipple+.007f*(jit-.5f)+.092f*far*streaks;
        float horizonY=horizon(x),screen=y-horizonY,shore=horizonY+cam.F*eye.y/1531.f;
        float effective=sz*.411f+sx*ray.x*.43f;
        float dir=sat(-ray.y+sz+sx*ray.x);
        float glancing=sat(.046f+.91f*q4(1-dir)*(1-dir));
        float colOffset=clip(sx*(screen+.27f*cam.F*sz)*1.71f+cam.F*(.0019f*(jit-.5f)+.0036f*streaks),-.036f*cam.F,.036f*cam.F);
        float bend=2*cam.F*effective;
        float rx=x-.5f+colOffset;
        float ry=2*horizonY-y-.5f+bend;
        V ref=skyReflect(front.blur,rx,ry,shore,sweep);
        float integrate=ss(167.f,511.f,dw);
        if(integrate>0){
            float kx=float(front.rough.w)/cam.w,ky=float(front.rough.h)/cam.h;
            V area=skyReflect(front.rough,(rx+.5f)*kx-.5f,(ry+.5f)*ky-.5f,shore*ky,sweep);
            ref=mix(ref,area,.852f*integrate);
        }
        float compress=.55f+.45f*ss(35,312,dw);
        float sky=ss(.021f,.143f,-ray.y-sz);
        V bglow=rgb(29,59,72)*(.21f+.32f*sky+.17f*wind);
        float zship=dot(boat.p-eye,normal)/max(.26f,dot(ray,normal));
        float line=horizonY+cam.F*eye.y/zship;
        int hullX=std::clamp(int(x),0,cam.w-1);
        bool inHull=fr.hull[hullX]>0;
        if(inHull)line=fr.hull[hullX];
        bool below=y>line-7*cam.w/2160.f;
        V reflected=ref;
        if(below&&abs(along)<86){
            float f=ss(0,162*cam.w/2160.f,y-line);
            float xs=x+colOffset*(.28f+.97f*f);
            float local=fr.hull[std::clamp(int(xs),0,cam.w-1)];
            if(local<0)local=line;
            float ys=2*local-y+bend*(.053f+.43f*f)+height*cam.F/zship-.5f;
            int i=int(xs),j=int(ys);
            if((unsigned)i<base.w&&(unsigned)j<base.h&&fr.z(i,j)>0&&fr.z(i,j)<258.f&&fr.coverage(i,j)>.25f){
                reflected=mix(ref,base.sample(xs,ys)*(1.36f-.34f*f),.954f-.24f*f);
            }
        }
        float crest=.72f+.31f*wind+.17f*sweep+.44f*height;
        V c=reflected*V(.913f,.951f,.989f)*(glancing*crest*.79f*compress);
        float glint=streaks*.916f+sz*.73f+.32f*(ripple-.5f)*visibleRipple+.15f*(jit-.5f);
        glint+=.132f*(surge-.5f)+.19f*micro;
        float cover=inHull?ss(line+cam.h*.021f,line+cam.h*.209f,y):1;
        int channelX=std::clamp(int(x+colOffset*.48f),0,cam.w-1);
        int keelline=fr.channel[channelX];
        if(keelline>0){
            float offset=y-keelline+cam.F*.0014f*streaks;
            float weight=ss(-1.f,1.f,offset)*ss(.012f*cam.F,.0011f*cam.F,offset);
            int cy=std::clamp(int(keelline-offset+bend*.033f),0,cam.h-1);
            V caught=rgb(13,28,36);
            if(fr.coverage(channelX,cy)>.75f&&fr.z(channelX,cy)>310&&fr.z(channelX,cy)<1350)
                caught+=base(channelX,cy)*.29f;
            c=mix(c,caught,weight*.61f);cover*=1-weight*.913f;
        }
        c+=front.radiance(rx,y,horizonY,bend,cam.F,glint,dw)*(cover*(1-.67f*chop));
        if(below&&abs(along)<86){
            float dist=(y-line)*zship/cam.F;
            float fall=ss(.12f,2.14f,dist)*ss(12.9f,4.33f,dist);
            float angle=ss(-.127f,.23f,glint+sz+.36f*streaks);
            float bx=x+colOffset*.89f+cam.F*.0039f*(wind-.5f);
            float bands=gaussian((dist-3.04f-8.6f*sz)*.76f)+.9f*gaussian((dist-5.81f-13.1f*sz)*.49f);
            V saloon=front.saloon(bx)+.32f*front.saloon(2*x-bx);
            c+=saloon*((.024f+.226f*sq(angle))*fall*(.19f+.81f*bands));
        }
        c+=bglow*(.23f+.52f*sky+.41f*ss(-.051f,.046f,sz));
        // Broad skylight reaches selected sloping facets between the tracks
        // of reflected practicals. Sample the gap before city occlusion.
        float lobe=ss(.067f,.169f,-ray.y-.58f*sz-.23f*sx*ray.x);
        float tilt=ss(-.037f,.071f,-sz+.14f*streaks);
        int ix=std::clamp(int(rx),0,cam.w-1);
        V sheen=fr.breakLight[ix];
        float spill=ss(.114f,.29f,luma(sheen));
        c+=sheen*(lobe*(.061f+.184f*spill)*(.28f+.78f*tilt)*(.51f+.85f*surge));
        c*=1-.697f*shipShade;
        c*=1-.567f*trough;
        c+=rgb(13,31,36)*(.21f+.31f*wind);
        c+=rgb(89,120,131)*(micro*(.078f+.37f*ss(.16f,.47f,glint)));
        if(foam>0){
            V bubbles=mix(rgb(82,123,131),rgb(179,195,188),sat(.134f+.646f*white+.24f*lace));
            bubbles*=.581f+.42f*ripple+.193f*surge;
            bubbles+=reflected*(.087f+.266f*(1-white));
            c=mix(c,bubbles,sat(foam*(.182f+white*1.239f)));
        }
        float haze=ss(381,1730,dw);
        c=mix(c,rgb(42,68,81),.29f*haze);
        return c;
    }
    void fill(Frame&fr)const{
        // Read only already-exposed city and ferry pixels. A separate plate prevents reflected
        // rays from ever sampling the water currently being shaded.
        Pic water(cam.w,cam.h); Waterfront front(cam,fr);
        for(int y=max(0,int(cam.cy-.055f*cam.h));y<cam.h;y++){
            for(int x=0;x<cam.w;x++){
                if(fr.coverage(x,y)>.999f)continue;
                V c=0;float z=0;
                for(int k=0;k<3;k++){
                    float dx=(k+.5f)/3,dy=std::array<float,3>{.54f,.126f,.883f}[k];
                    c+=shade(fr,front,x+dx,y+dy,h(x,y,k),z);
                }
                water(x,y)=c*(1.f/3);
                if(fr.z(x,y)<=0)fr.z(x,y)=z;
            }
        }
        for(int y=max(0,int(cam.cy-.055f*cam.h));y<cam.h;y++){
            for(int x=0;x<cam.w;x++){
                float gap=1-fr.coverage(x,y);if(gap<=.0001f)continue;
                V c=water(x,y);
                float filter=ss(184.f,627.f,fr.z(x,y));
                if(filter>0&&x>1&&x<cam.w-2){
                    // Across the water, average only water samples. This keeps
                    // the aerials, small hulls and the quay sharply separated.
                    V sum=c;float w=1;
                    for(int j:{-2,-1,1,2}){
                        float arm=(abs(j)==1?.71f:.31f)*(1-fr.coverage(x+j,y));
                        sum+=water(x+j,y)*arm;w+=arm;
                    }
                    c=mix(c,sum/w,.776f*filter);
                }
                fr.color(x,y)+=c*gap;
            }
        }
    }
};

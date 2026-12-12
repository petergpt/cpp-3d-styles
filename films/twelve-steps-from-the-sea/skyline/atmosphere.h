#pragma once
#include "ferry.h"
#include "squall.h"
struct Weather{
    V color,scatter;
    float mist,air,rain;
};
struct Sky{
    int w,h;Image<Weather> storm;
    Sky(const Camera&cam,float time,int xa=0,int xb=INT_MAX):w(cam.w),h(cam.h),storm(w,h){
        Squall::Bank deck(cam,time,xa,xb);
        // Wind shears the high cloud and the low stratus in different directions.
        // Ridge distances and individual wavelets are fixed to the island.
        for(int x=xa;x<min(xb,w);x++){
            V rd=cam.ray(x+.5f,cam.cy);
            float az=rd.x/rd.z;
            float ridge[3];
            for(int i=0;i<3;i++){
                float a=az+cam.p.x/(4520+2200*i);
                float hills=.025f*sinf(a*11.3f+i*2.01f+.68f)+.017f*cosf(a*18+i*.47f);
                float base=.127f+i*.026f+hills*.83f;
                float r=.042f*(fb(a*10.5f,2.48f,i*232)-.5f)+.016f*(fb(a*46.3f,6.93f,18+i*8)-.5f);
                r+=.0051f*(fb(a*213.7f,1.13f,912+i)-.5f)+.0013f*(noise(a*1033.1f,67.3f,i)-.5f);
                ridge[i]=.8f*(base+r);
            }
            for(int y=0;y<h;y++){
                V ray=cam.ray(x+.5f,y+.5f);float a=ray.x/ray.z,b=ray.y/ray.z;
                if(b<-.032f)continue;
                Squall::Sample vol=deck.at(x,y);
                float e=a+.00137f*time+.00028f*cam.p.x,f=b-.000117f*time;
                float curl=fb(e*6.32f+2.7f,f*8.61f,317)-.5f;
                float lace=fb(e*23.7f+curl*1.49f,f*36.6f+curl*3.7f,735);
                float abrasion=noise(e*127.3f+curl*3.13f,f*172.4f+curl*6.7f,135);
                V cloud=vol.sky*(.957f+.074f*lace+.023f*(abrasion-.5f));
                float loose=fb(e*10.41f+1.34f*curl,f*52.2f-3.83f*curl+1.17f*lace,850);
                float wisp=.53f*loose+.29f*lace+.18f*vol.rain;
                float roll=ss(.48f,.768f,wisp+.14f*gaussian((b-.107f)*24.6f));
                float mist=ss(.508f,.773f,.71f*wisp+.18f*abrasion+.11f*vol.rain+.17f*gaussian((b-.099f)*22.f));
                V c=cloud;
                for(int i=2;i>=0;i--){
                    float height=ridge[i]-b;
                    if(height<-.00091f)continue;
                    float slope=fb((a+.011f*i)*36.61f+b*9.86f,b*24.76f,3921+i);
                    float scar=fb(a*82.4f+slope*1.81f,b*31.8f+.41f*lace,i+741);
                    float forest=noise(a*544,b*482,i+785);
                    float valley=ss(.013f,.098f,height);
                    V hill=mix(rgb(13,34,46),rgb(47,81,106),.31f*i+.10f);
                    hill*=.32f+.75f*slope+.43f*scar+.163f*forest+.133f*valley;
                    V moisture=mix(vol.air,cloud,.15f+.087f*i);
                    float spill=ss(.399f,.715f,.52f*loose+.36f*vol.rain+.12f*lace);
                    float fog=clip(.044f+i*.116f+valley*.106f+roll*.31f+.021f*lace
                                   +.171f*vol.rain+.18f*spill+.069f*vol.veil,0,.86f);
                    float cover=ss(-.71f/cam.F,.71f/cam.F,height);
                    c=mix(c,mix(hill,moisture,fog),cover);
                }
                c=mix(c,cloud,.226f*ss(.104f,.181f,b)*roll);
                storm(x,y)={c,vol.air,mist*.57f+roll*.38f,ss(.038f,.278f,b)+.19f*(lace-.47f),vol.rain};
            }
        }
    }
};
inline V applyMist(V c,const Weather& weather,float dep,float alt){
    float bank=weather.mist;
    float air=max(0.f,weather.air);
    float low=ss(11.f,88.f,alt);
    float behind=ss(1900.f,3550.f,dep);
    float k=.006f*ss(20,840,dep)+.011f*ss(1050,1640,dep)+.067f*ss(1510,2510,dep)+.46f*behind;
    k+=(.48f*bank+.056f*air)*ss(1410,2530,dep)*(.06f+.94f*low);
    k+=(.43f*bank+.057f*air)*ss(1490,1910,dep)*ss(150,386,alt);
    // A first, light curtain lies between the ferry and the waterfront.
    // The denser shafts obscure the inland rows and cross the tower crowns.
    k+=(.006f+.068f*weather.rain)*ss(310,2070,dep)*(.64f+.37f*low);
    k+=(.083f*weather.rain+.029f*bank)*ss(1750,3380,dep);
    k=k<.49f?k:.49f+.304f*(1-expf(-2.8f*(k-.49f)));
    k*=1.f-.12f*behind;
    V haze=mix(rgb(57,96,118),rgb(75,123,147),sat(.17f+air*.61f+.26f*bank));
    haze=mix(haze,weather.scatter,.2f+.51f*weather.rain);
    haze=mix(haze,weather.color,.65f*behind);
    float excess=ss(.17f,1.82f,peak(c))*.113f;
    float curtain=ss(.39f,.953f,.59f*weather.rain+.73f*bank);
    c*=1-.44f*curtain*ss(1300,2410,dep)*ss(32,128,alt);
    return c*(1-k*(1-excess))+haze*k;
}
inline V windowShade(const Surface&s,V p,float u,float v,float dep,float t,float footprint,const Weather*atmos){
    const M&m=s.m;V n=s.n;
    float H=m.a,W=m.b;int seed=m.seed;
    bool residence=m.k==WINDOWS,holes=m.k==JARDINE;
    int mode=int(m.e.y);float occupancy=m.e.x;
    float xx=u/W,yy=v/H;int bay=floorf(xx),floor=floorf(yy);
    float x=fr(xx),y=fr(yy),bx=abs(x-.5f),by=abs(y-.52f);
    float a=h(bay,floor,seed),b=h(bay+191,floor,seed),d=h(bay-757,floor,seed),flt=h(seed,floor,191);
    float sky=ss(21,283,p.y),side=.62f+.38f*sat(.38f*n.x-.94f*n.z);
    float cluster=h(int(floorf(xx*.2f)),floor,seed+23);
    // Service cores, adjoining rented suites and common blinds are shared
    // across several bays, then broken by choices made inside each room.
    int stack=(bay+int(h(seed,71)*6.f))/4;
    float wing=noise(.091f*xx+.19f*flt,.267f*yy,seed+441);
    float tenant=h(stack,(floor+int(h(seed,99)*3.f))/3,seed-81);
    float trim=.31f+.69f*ss(.114f,.648f,wing+.23f*(tenant-.5f));
    float damp=.87f+.29f*noise(u*.197f,v*.043f,seed);
    V c=m.c*((.68f+.48f*sky)*side*damp);
    float f=clip(.54f*footprint/W,.029f,.32f);
    if(residence||holes){
        float rough=.64f+.34f*noise(u*1.47f,v*.193f,seed)+.21f*a;
        c*=rough*(.7f+.41f*ss(0,.26f,y));
        float cover;
        if(holes){
            float r=sqrtf(sq((x-.5f)*.94f)+sq(y-.51f));cover=ss(.318f+f,.308f-f,r);c*=.91f+.13f*a;
        }else{
            float xw=.353f+.053f*h(seed,bay),yh=.243f+.085f*m.e.y;
            cover=ss(xw+f*.55f,xw-f*.55f,bx)*ss(yh+f*.58f,yh-f*.58f,by);
            float fin=(bay%4==2&&bx>.341f)?.54f:1;
            c*=fin*(y<.074f?.76f:1);
        }
        V pane=rgb(8,21,27)*(.31f+.82f*a+.53f*sky);
        float on=a<occupancy+.18f*(wing-.5f)+.066f*(tenant-.5f)?1:0;
        float warm=h(bay-351,floor+542,seed);
        float lamp=.071f+2.13f*q4(b)+.09f*cluster;
        V lit=tableLight(warm)*(lamp*(.59f+.62f*trim));
        // Different depths and heights of furniture and pulled curtains.
        float lip=ss(.04f,-.053f,y-(.18f+.29f*h(seed-16,bay,floor)));
        float occl=ss(.077f+f,.028f,abs(x-.21f-.54f*h(bay,31+floor,seed)));
        lit*=1-.58f*lip-.27f*occl;
        if(d>.68f&&b>.61f){
            float bulb=gaussian((x-.22f-.54f*warm)*4.21f)*gaussian((y-.611f)*5.23f);
            lit+=V(1,.473f,.146f)*(bulb*(.41f+.87f*d));
        }
        float blinds=(x<.14f+d*.32f&&b<.57f)?.39f:1.f;
        float shadow=(y<.41f&&d>.38f)?.44f:1.f;
        float slat=1-.74f*ss(.039f+f*.31f,.004f,bx);
        if(holes)slat=1;
        pane+=lit*(on*blinds*shadow*slat*(.45f+.55f*y));
        c=mix(c,pane,cover);
        if(!holes&&d<.35f&&y<.229f&&x>.57f&&x<.9f)c=m.c*(.56f+.61f*b);
        return c;
    }
    // Each office has a common colour temperature and local blinds. Each slab has its own occupancy.
    float floorBias=(flt-.45f)*.73f,open=cluster*.40f+a*.24f+h(bay/3,floor,seed+811)*.36f;
    float trust=(wing-.5f)*.46f+(tenant-.5f)*.179f;
    float on=ss(.097f,-.054f,open-(occupancy+.043f+floorBias*.52f+trust));
    float core=h((bay+1)/3,seed,532);
    if(core<.126f&&mode!=7)on*=.132f;
    on*=.239f+.778f*trim;
    float sharing=h(bay/5,floor+41,seed-53),filt=h(seed-386,floor,72);
    V lit=tableLight(fr(sharing*.55f+filt*.61f+h(seed,79)*.68f));
    if(mode==6)lit=mix(lit,V(.689,.918,.939),.56f);
    if(mode==7)lit=mix(lit,V(.424,.726,.846),.56f);
    float strength=(.044f+.51f*sq(flt)+.46f*sq(sharing)+.31f*d)*(.27f+.87f*b);
    strength*=.86f+.52f*ss(.19f,.83f,tenant);
    if(mode==6)strength*=1.13f;
    float blind=(b<.39f?ss(.34f,.47f,y+.09f*a):1.f);
    float edge=mode==2?.104f:mode==5?.196f:.139f;
    float vertical=ss(.5f+f*.52f,.449f-f*.59f,bx),horizontal=ss(.5f-edge+f*.55f,.5f-edge-f*.69f,by);
    float glaze=.22f+.68f*noise((p.x+p.z*.23f)*.032f+.5f*b,p.y*.024f+a*.12f,seed+83);
    float ripple=.17f+.81f*ss(.19f,.81f,glaze+.22f*sky+.23f*n.x);
    V reflect=mix(rgb(7,17,24),rgb(39,74,89),ripple*(.34f+.69f*sky));
    reflect*=.73f+(.12f*cluster+.17f*b+.21f*d);
    if(atmos){
        // A broad wash across the wet glass follows the actual cloud field.
        float wave=ss(.22f,.84f,noise(p.x*.019f+p.z*.013f,p.y*.016f+.062f*b,seed+271));
        float drizzle=ss(.48f,.88f,noise(u*.74f,v*.067f,seed+513));
        reflect*=.62f+.612f*wave;
        reflect+=atmos->scatter*((.023f+.089f*wave+.046f*drizzle)*sky*(.48f+abs(n.x)));
    }
    V pane=reflect*side;
    float ceiling=ss(.2f+f*.28f,.01f,abs(y-.71f-.09f*a));
    float ceilingLight=(a<.61f&&b>.21f)?.61f:0;
    float shelf=ss(.376f+f*.31f,.256f-f*.19f,y)*ss(.61f,.23f,bx);
    float shade=ss(.049f+f*.33f,-.027f,abs(x-.146f-.661f*d));
    float slat=h(stack,floor,seed+316);
    if(slat<.37f)blind*=.37f+.63f*ss(.75f-slat,.83f-slat,y);
    float fixtures=ceiling*ceilingLight*ss(.58f,.29f,bx+.19f*shade);
    pane+=lit*(on*strength*(.51f+.38f*y+fixtures)*(.218f+.82f*blind)*(1-.29f*shelf-.238f*shade));
    if(mode==1||mode==4)c*=.48f+.44f*flt;
    if(mode==3||mode==6)c*=1.2f+(.48f*sky);
    if(mode==7)c*=.68f;
    c=mix(c,pane,vertical*horizontal);
    if((mode==2||mode==4||mode==6)&&bay%5==1)c*=.73f;
    if(mode==5&&floor%8==3)c*=.29f;
    if(mode==6&&floor%20==0)c*=.21f;
    if(mode==3&&by>.41f)c=mix(c,m.c*1.76f,.43f);
    return c;
}
inline V letterShade(const Surface&s,float u,float v){
    const M&m=s.m;const Glyph& mask=glyphs[m.seed];
    float a=u/s.w,b=1-v/s.h;
    float ink=mask.at(a,b),texture=.9f+.179f*noise(a*7.34f,b*6.5f,m.b>0?int(m.b):m.seed);
    if(m.a==1){
        float rim=min(min(mask.at(a-.016f,b),mask.at(a+.016f,b)),min(mask.at(a,b+.016f),mask.at(a,b-.016f)));
        ink*=1-.77f*rim;
    }
    if(m.a==2)ink*=.77f+.23f*ss(.47f,.36f,max(tooth(u*17.8f),tooth(v*17.8f)));
    return mix(m.e,m.c,ink)*texture;
}
inline V deckShade(const Surface&s,float u,float v,V p,V eye){
    const M&m=s.m;float x=u/s.w,y=v/s.h;
    float f=noise(u*2.13f,v*1.64f,m.seed),g=noise(u*8.17f,v*.81f,m.seed);
    V c=m.c*(.62f+.27f*f+.31f*g);
    float sides=ss(0,.192f,x)*ss(1,.763f,x)*ss(.0f,.171f,y)*ss(1,.83f,y);
    c*=.43f+.57f*sides;
    c*=.52f+.88f*y; if(m.a<2)c*=1.37f;
    if(m.a==2)c+=rgb(56,76,79)*(.24f+.76f*ss(.14,.68f,f));
    if(m.a<2&&g<.32f&&y<.38f)c*=.46f;
    if(m.a<2&&h(m.seed)<.44f&&x<.35f)c*=.34f+.41f*ss(.02f,.157f,x);
    float tint=ss(.273f,.761f,noise(u*3.71f,v*1.27f,m.seed+63));
    float rivulet=ss(.59f,.81f,noise(u*31.17f,v*1.91f,m.seed-19));
    float view=q4(1.f-sat(dot(eye,s.n)));
    c*=.77f+.232f*tint+.114f*g;
    c+=rgb(44,84,88)*(.122f+.44f*view+.238f*rivulet+.23f*(1-sides));
    if(m.a<2){
        float shade=gaussian((.884f-y)*8.13f)*ss(.381f,.72f,f);
        c+=m.c*(shade*(1.18f+.591f*h(m.seed,-81)));
    }
    return c;
}
inline V marineShade(const Surface&s,V p,V eye,float u,float v,float dep,float footprint,float seconds,const BoatPose*boat=nullptr,const Weather*atmos=nullptr){
    const M&m=s.m;V n=s.n;V c=m.c;
    if(m.k==GLASS||m.k==JARDINE||m.k==WINDOWS)return windowShade(s,p,u,v,dep,seconds,footprint,atmos);
    if(m.k==GLOW)return c*(.92f+.138f*noise(u*1.19f,v*1.73f,m.seed));
    if(m.k==HAN)return letterShade(s,u,v);
    if(m.k==DECK)return deckShade(s,u,v,p,eye);
    if(m.k==FOAM){
        float air=noise(u*3.83f-seconds*11.49f,v*6.13f,m.seed)*.63f+.37f*noise(u*13.74f-seconds*31.6f,v*17.93f,m.seed+31);
        float lip=ss(.58f,.01f,abs(v-.5f));
        return m.c*(.18f+.91f*ss(.24f,.67f,air)+.26f*lip);
    }
    V local=p;
    if(boat){
        V q=p-boat->p;
        local=V(dot(q,boat->u),dot(q,boat->y),dot(q,boat->v));
    }
    float f=abs(n.x)>.71f?local.z:local.x,k=abs(n.y)>.7f?local.z:local.y;
    float age=noise(4.26f*f,1.78f*k,m.seed),brush=noise(f*12.2f,k*13.9f,m.seed);
    float up=ss(-.75f,1.f,n.y),sun=sat(dot(n,un(V(.61f,.633f,-.21f))));
    float mv=sat(dot(n,eye)),frs=q4(1-mv);
    float light=.43f+.61f*up+.36f*sun;
    if(m.k==SERVICE)light*=.45f+.53f*ss(.04f,.68f,fr(v*1.87f))+.22f*brush;
    if(m.k==HULL){
        float scar=ss(.61f,.796f,.73f*age+.27f*brush);
        light*=.75f+.35f*age;
        c=mix(c,rgb(59,42,26),scar*.67f);
        float scale=noise(local.x*2.36f+local.z*.83f,local.y*13.9f,267);
        float drain=ss(.596f,.811f,noise(local.x*7.33f+local.z*1.7f,local.y*.82f,477));
        float waterline=ss(.11f,.043f,abs(local.y-.393f-.107f*(scale-.5f)));
        float seam=ss(.018f,.004f,abs(fr((local.x+1.47f)*.493f)-.5f));
        c=mix(c,rgb(106,56,24),(.11f+.63f*age)*drain*ss(1.27f,.638f,local.y));
        c*=.73f+.416f*scale+.122f*brush-.31f*seam;
        c*=.37f+.67f*ss(.057f,1.41f,p.y);
        c+=rgb(52,79,69)*(.179f+.53f*brush)*waterline;
        if(boat){
            float wash=noise(p.x*1.26f+seconds*.87f,p.z*.442f+seconds*.93f,486);
            c+=rgb(37,65,71)*(.209f+.81f*wash)*ss(1.36f,.02f,p.y);
        }
    }
    if(m.k==PAINT||m.k==HULL||m.k==ROOF||m.k==FRESNEL){
        c*=.74f+.28f*age+.16f*brush;
        V r=n*(2*mv)-eye;
        float environmental=ss(-.15f,.39f,r.y);
        float spec=(.12f+.88f*frs)*(.27f+.73f*environmental);
        if(m.k==FRESNEL)spec*=3.12f;
        if(m.k==HULL)spec*=.52f;
        if(dep>400)spec*=.16f;
        c+=rgb(42,74,87)*(spec*(.34f+.74f*age));
        if(dep<300&&p.y>2.34f&&p.y<6.51f){
            float band=ss(.6f,.05f,abs(p.y-3.81f))+ss(.8f,0.f,abs(p.y-6.13f));
            c+=rgb(58,38,18)*(.179f+.591f*band)*(.58f+.54f*age);
        }
    }
    if(m.k==CLOTH)light*=.71f+.21f*age+.19f*brush;
    return c*light;
}

#pragma once
#include "base.hpp"
#include "geometry.hpp"
#include "groom.hpp"
inline V develop(V c){
    auto f=[](float a){a=max(0.f,a);return sqrtf((a*(1.78f*a+.132f))/(a*(1.78f*a+.88f)+.145f));};
    V q={f(c.x),f(c.y),f(c.z)};
    return q+V(.001f,.012f,.018f)*(1.f-q.y);
}
struct Sample{
    V c;float a=0;
    Sample operator+(Sample b)const{return{c+b.c,a+b.a};}
    Sample operator-(Sample b)const{return{c-b.c,a-b.a};}
    Sample operator*(float k)const{return{c*k,a*k};}
    Sample&operator+=(Sample b){c+=b.c;a+=b.a;return*this;}
    Sample&operator-=(Sample b){c-=b.c;a-=b.a;return*this;}
};
struct Expose{
    const Shot&s;
    const hair::LightField&field;
    V hRim,hSky,hEdge;
    Expose(const Shot&s,const hair::LightField&f):s(s),field(f),hRim(uni(s.key+Z)),hSky(uni(s.sky+Z)),hEdge(uni(s.edge+Z)){}
    V body(V p,Fragment m)const{
        V n=m.n;
        V local=s.head.inv(p-s.head.p),cloth=s.coat.inv(p-s.coat.p);
        float k=ss(-.19f,.98f,dot(n,s.key)),a=ss(-.23f,1.f,dot(n,s.sky)),e=ss(-.15f,1.f,dot(n,s.edge));
        float rim=field.rim.at(local),sky=field.sky.at(local);
        // Shadow of the skull reaches past the last hair into the collar.
        auto cheek=[&](V d){
            V q=(local-V(0,17,8))*V(1/72.f,1/89.f,1/86.f);
            V r=uni(s.head.inv(d)*V(1/72.f,1/89.f,1/86.f));
            float t=max(0.f,-dot(q,r));return mix(1.f,.04f,ss(1.15f,.76f,length(q+r*t))*ss(0.f,.39f,t));
        };
        float lit=(.068f+.932f*expf(-1.71f*rim))*cheek(s.key);
        float fill=(.051f+.949f*expf(-1.16f*sky))*cheek(s.sky);
        float sh=sqrtf(lit);
        float fres=spow(1-n.z,3.5f);
        V ambient=V(.009f,.016f,.021f);
        float specr=spow(dot(hRim,n),25.f),specs=spow(dot(hSky,n),22.f),spece=spow(dot(hEdge,n),26.f);
        V col;
        if(m.m==SKIN||m.m==EAR){
            float age=noise(local.z*.83f+local.x*.41f,local.y*.729f);
            float patches=noise(local.z*.143f+local.x*.033f,local.y*.193f);
            float pock=ss(.668f,.828f,patches);
            float lower=ss(-40,-99,local.y);
            float fine=wave(3.64f*local.y+.17f*local.z+2.73f*patches)*lower;
            float mottled=noise(local.z*.51f+local.x*.07f,local.y*.417f);
            float spot=.43f*ss(.731f,.88f,mottled)*ss(.37f,.83f,patches);
            float fold=bell(local.y+44.5f-.731f*local.z+.77f*patches,1.43f);
            float loose=local.y+46.f-.32f*local.z+.052f*local.x-1.2f*patches;
            float pleat=bell(loose,1.1f)-.62f*bell(loose+1.31f,1.32f)+.61f*bell(loose-6.2f,1.01f);
            float ageHue=.181f*(mottled-.5f)+.16f*(patches-.5f)-spot-.15f*fold-.179f*pleat;
            V base=V(.583f,.294f,.155f)*(1.f+.191f*(age-.5f)-.213f*pock+.066f*fine+ageHue);
            if(m.m==EAR)base=base*V(1.04f,.793f,.744f);
            else base=base*V(.91f,.928f,.97f);
            V key=s.keyColor*(.71f*lit)*(.11f+.89f*k);
            V blanch=s.edgeColor*(.56f*sh)*(.166f+.834f*e);
            V fl=s.skyColor*(.625f*fill)*(.25f+.75f*a);
            col=base*(ambient*.52f+key+blanch+fl);
            col+=V(.138f,.032f,.009f)*(fres+.13f)*(.51f*lit+.158f*sh);
            col+=s.keyColor*(.059f*specr+.071f*spece)*lit+s.skyColor*(.056f*specs)*fill;
            if(m.m==EAR)col+=V(.042f,.007f,.002f)*lit;
            float earShadow=1-.41f*bell(local.z-2.6f,17.4f)*bell(local.y+22.6f,26.f);
            float under=ss(-20,30,local.y)*ss(-30,22,local.z);
            col*=.486f*(1-.39f*lower)*(1-.62f*under)*(m.m==EAR?1.18f:earShadow);
            col+=V(.0023f,.0017f,.0019f)*(.73f+.49f*age);
            col+=V(.009f,.0051f,.0033f)*lower*ss(.19f,.93f,n.z)*(.67f+.46f*patches);
            if(m.m==EAR)col+=V(.057f,.017f,.0042f)*fres*ss(-.46f,.93f,dot(n,s.edge));
        }else if(m.m==GLASS){
            float g=wave((m.u*two+.07f)*2.1f+.6f*s.sec)*.51f+.5f;
            float x=local.x,v=local.y;
            float h=bell(v-6.3f-(x-61.4f)*.127f-2.7f*wave(s.sec),1.14f);
            float bounce=bell(x-64.f,4.2f)*bell(v-1.4f,11.2f);
            float haze=noise(.51f*x+.216f*v,.122f*v);
            float scratch=bell(v+.46f*x-22.71f+.43f*haze,.171f)*bell(x-61.f,2.11f);
            float salt=ss(.66f,.892f,noise(x*1.53f,v*1.31f))*ss(.72f,.981f,m.v);
            col=V(.024f,.051f,.053f)*(.69f+g*.41f+.32f*haze)+V(.131f,.241f,.24f)*h+V(.216f,.049f,.032f)*(bounce*s.neon);
            col+=s.keyColor*(.13f*scratch+.19f*salt+.066f*h*haze);
        }else if(m.m==TORTOISE||m.m==BRASS){
            float f=noise(62.21f*m.u,4.34f*m.v+noise(m.u*30,4*m.v)*2.18f);
            float g=ss(.52f,.8f,f);
            bool gold=m.m==BRASS;
            V base=gold?V(.79f,.458f,.113f):mix(V(.034f,.013f,.005f),V(.417f,.122f,.018f),g);
            col=base*(ambient*1.82f+s.keyColor*(.581f*lit*k)+s.edgeColor*(.71f*e*sh)+s.skyColor*(.8f*a*fill));
            float reflect=spow(dot(n,hRim),76.f)*lit+spow(dot(n,hEdge),78.f)*sh+spow(dot(n,hSky),72.f)*fill;
            float worn=noise(130.7f*m.u+2.f*m.v,13.3f*m.v);
            col+=(gold?V(1,.674f,.282f):V(.672f,.71f,.7f))*(reflect*(gold?1.17f:.219f)*(.7f+.58f*worn)+.059f*fres*sh);
            col+=s.skyColor*(.031f*ss(.71f,.913f,worn)*sh*e);
        }else{
            float u=cloth.x+.46f*cloth.z,v=cloth.y+.27f*cloth.z;
            float wool=noise(u*2.38f,v*2.95f)-.5f,fuzz=noise(u*.49f,v*.69f)-.5f;
            float dye=noise(u*.051f,v*.063f)-.5f;
            float weave=wave(8.41f*u+4.3f*v+.391f*wave(3.72f*v))*wave(10.2f*v+3.1f*u);
            float warp=noise(2.17f*u+v*.47f,v*.681f)-.5f;
            float wet=noise(.144f*u-.009f*v,.041f*v+.018f*u)-.5f;
            float fleck=wool*.661f+fuzz*.168f+weave*.187f+dye*.23f+warp*.158f-.32f*wet;
            float soak=ss(.498f,.768f,.54f*noise(u*.073f,v*.049f+1.74f*dye)+.46f*noise(.203f*u,.113f*v));
            float rubbed=ss(.87f,.99f,m.v)*ss(.3f,.69f,noise(u*.127f,.173f*v));
            V base=.84f*V(.044f,.156f,.157f)*(1+fleck)*(1-.312f*soak);
            if(m.m==LINING)base*=.31f;
            if(m.m==THREAD)base*=mix(.64f,1.54f,ss(.18f,.29f,frac(m.u*144)));
            if(m.m==BINDING)base*=.739f+.274f*ss(.39f,.904f,noise(190.f*m.u,m.v*5.1f));
            float creases=1;
            if(m.m==WOOL){
                float seam=(m.u-.5f)*two-.971f+.42f*(m.v-.437f)+.024f*wave(8*m.v);
                creases*=1-.57f*bell(seam,.022f);
                creases*=.228f+.772f*ss(.183f,.46f,m.v);
                float folded=bell(cloth.y+134.f+.093f*cloth.x-1.5f*wave(.057f*cloth.x),7.17f)*ss(152,88,abs(cloth.x));
                creases*=1-.62f*folded;
            }
            if(m.m==COLLAR){
                creases*=1-.459f*bell(m.v-.086f,.0174f)-.451f*bell(m.v-.914f,.0166f);
                float stitch=ss(.21f,.29f,frac(m.u*156))*(bell(m.v-.087f,.006f)+bell(m.v-.91f,.006f));
                base*=1+.41f*stitch+.189f*rubbed;
                base+=V(.019f,.031f,.028f)*rubbed;
                creases*=.62f+.38f*ss(.014f,.35f,m.v);
            }
            V flash=s.keyColor*(.47f*k*lit)+s.skyColor*(.96f*a*fill)+s.edgeColor*(.83f*e*sh);
            col=base*(ambient*.77f+flash);
            float rough=.0146f*(1+.697f*wool+fuzz*.431f+.64f*wet+.83f*soak);
            col+=(s.keyColor*lit*(.82f*specr+.5f*fres*k)+s.skyColor*fill*(specs+.34f*fres*a)+s.edgeColor*sh*(spece+.941f*fres*e))*rough;
            col+=V(.00036f,.00091f,.00118f)*(1+.31f*wool);
            col*=creases;
            if(m.m==WATER){
                float spec=spow(dot(n,hRim),104.f)*lit+spow(dot(n,hEdge),41.f)*sh;
                float cool=spow(dot(n,hSky),64.f)*fill;
                col=V(.002f,.0064f,.0068f)*(1.13f+fuzz*.21f)+V(.75f,.38f,.18f)*spec+V(.41f,.604f,.626f)*cool;
                col+=V(.025f,.068f,.068f)*(fres*.7f+.19f)*(.17f+.73f*sh);
            }
        }
        return col;
    }
    V hairColor(const hair::Fibre& f,V T,V p,V n)const{
        float k=field.rim.at(f.p),a=field.sky.at(f.p);
        float l=expf(-1.64f*k),amb=expf(-1.19f*a),deep=1.f/(1.f+2.1f*k+1.3f*a);
        float nd=dot(n,Z),diff=ss(-.39f,.812f,dot(n,s.key)),top=ss(-.42f,.97f,dot(n,s.sky)),side=ss(-.43f,.87f,dot(n,s.edge));
        float edge=sq(1-sat(nd));
        float tone=.05f+.95f*f.white*f.white;
        float wet=f.damp;
        float ends=ss(.63f,1.f,f.tip);
        tone*=1.f-.24f*wet;
        V pigment=mix(V(.58f,.461f,.412f),V(.94f,.957f,.935f),f.white)*tone;
        float alpha=.061f+.036f*wave(f.phase*8.53f);
        float ir=dot(T,hRim)-alpha,ia=dot(T,hSky)-alpha,ie=dot(T,hEdge)-alpha;
        float flash=ga(ir*(5.31f+2.24f*wet)),sheen=ga(ia*(4.4f+1.91f*wet)),cool=ga(ie*5.5f);
        float glint=ga((ir+.027f)*15.6f)*(1+.58f*wave(24.71f*f.phase+f.tip*9.13f));
        float specWeight=(.172f+.77f*f.white)*(1+.23f*wet);
        float tr=sqrtf(sat(1-sq(dot(T,s.key)))),ts=sqrtf(sat(1-sq(dot(T,s.sky))));
        float ambient=.27f+.73f*ss(-1.21f,.88f,n.y);
        V c=pigment*V(.043f,.055f,.061f)*ambient*(.55f+.45f*deep);
        c+=s.skyColor*(pigment*(ts*(.327f*amb+.188f*deep)*(.29f+.71f*top))+V(specWeight*sheen*amb*(.131f+.306f*top)));
        c+=s.keyColor*(pigment*(tr*(.44f*l+.083f*deep)*(.072f+.928f*diff))+
             V(specWeight*l*(.103f+diff*.681f+edge*.118f)*(.43f*flash+.271f*glint)));
        c+=s.edgeColor*(pigment*(.326f*sqrtf(l)*(.168f+.832f*side))+
             V(specWeight*.278f*cool*sqrtf(l)*(.073f+.927f*side)));
        c+=s.keyColor*(specWeight*(.019f+.374f*edge)*l*(.16f+.84f*diff));
        // A long blue skylight over the aisle, broken into bands by the ribs of the car.
        float rib=.77f+.23f*wave(.032f*p.x+.021f*p.y+1.08f*s.sec);
        float door=ss(-.47f,.83f,n.y+n.z*.49f+.22f*n.x);
        float lengthwise=ga((dot(T,uni(V(-.21f,.491f,1.f)))-alpha)*4.5f);
        c+=V(.115f,.141f,.154f)*(rib*door)*(.416f*pigment+.77f*specWeight*lengthwise)*(.291f+.709f*amb);
        float free=ss(2.94f,9.48f,f.frizz);
        c+=s.keyColor*(free*l*specWeight*(.036f+.364f*edge)*(.251f+.749f*diff)*(.44f+flash*1.61f));
        // Let the low layers fall off into the shadow of the collar.
        float shade=ss(-58.f,62.f,p.y+17.41f*n.x+5.7f*wave(.041f*p.x+.021f*p.z));
        c*=.449f+.551f*max(shade,ss(.25f,.857f,n.x)*(.33f+.67f*l));
        // Narrow reflected stripes from the window break where the fibres
        // cease to be wet. The small menisci stay fixed on the strand.
        float capillary=ss(.43f,.89f,wet)*ends*ss(.53f,.905f,wave(4.68f*f.phase));
        c+=s.keyColor*((.28f*glint+.19f*flash)*l*capillary*(.18f+.82f*diff));
        c+=s.skyColor*(amb*ga(ia*11.6f)*(.048f*wet+.127f*capillary));
        c+=V(.027f,.036f,.043f)*pigment*(.3f+.7f*amb)*ss(.08f,.76f,nd)*ss(.38f,-.52f,n.y);
        return c;
    }
};

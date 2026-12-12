#include "sun.h"
V skies(V d){
    if(past){
        // A humid bank of cumulus over the ridge. Sample on the celestial
        // sphere so the breaks between the clouds stay put across the pan.
        float a=atan2f(d.x,-d.z),h=d.y;
        float u=a*3.88f+17.4f,v=h*7.24f+2.59f;
        float plumes=fb(u,v),edge=fb(u*3.15f+4,v*2.46f-1);
        float humid=ss(.119f,.264f,h)*ss(.677f,.348f,h);
        float cloud=ss(.446f,.677f,plumes+.243f*(edge-.423f)+.018f*humid)*humid*.94f;
        float fringe=ss(.24f,.372f,plumes)*ss(.645f,.494f,plumes);
        float day=ss(.013f,.511f,h);
        V sky=mix(V(1.04,1.054,.951),V(.101,.343,.568),day);
        float rim=ss(.419f,.666f,fb(u+.153f,v+.194f));
        V vapour=mix(V(.474,.602,.719),V(1.617,1.493,1.197),.191f+.44f*edge+.31f*(1-rim));
        vapour+=V(.323,.217,.112)*fringe;
        float sun=ss(.52f,1.13f,d.x)*ss(.76f,.109f,h);
        return mix(sky,vapour,cloud)+V(.337,.244,.119)*sun;
    }
    float a=.23f+.73f*ss(.95f,.04f,d.y);
    float x=d.x/(d.y+.25f),y=d.z/(d.y+.25f);
    float cloud=fb(2.6f*x,2.6f*y);
    return (V(.032,.091,.126)*a+V(.014,.032,.050))*(.66f+cloud*.7f)
        +V(.073,.047,.017)*ss(.5f,.025f,d.y)*(.9f+cloud*.5f);
}
struct Grid{
    static constexpr int NX=76,NY=26;
    vector<Luminaire> cell[NX*NY];vector<Luminaire> none;
    Grid(const Set&s){
        for(auto a:s.lights){
            for(int i=max(0,int((a.a.x-a.maxD)*.5+24));i<=min(NX-1,int((a.a.x+a.maxD)*.5+24));i++)
            for(int j=max(0,int((a.a.y-a.maxD)*.5+4));j<=min(NY-1,int((a.a.y+a.maxD)*.5+4));j++)
                cell[i+NX*j].push_back(a);
        }
    }
    inline const vector<Luminaire>& at(V p)const{
        int a=int(p.x*.5f+24),b=int(p.y*.5f+4);
        if((unsigned)a>=NX||(unsigned)b>=NY)return none;
        return cell[a+b*NX];
    }
};
inline float dirt(float x,float y){
    return fb(1.52f*x,1.52f*y)*.62f+.25f*noise(14*x,17*y)+.13f*noise(72*x,62*y);
}
inline float joint(float u){return abs(fract(u)-.5f);}
inline float quad(float a){return sq(sq(a));}
inline V env(V r,V p,float smooth){
    float sky=ss(-.1,.62,r.y),u=4*r.x+.058f*p.x,v=4*r.y+.1f*p.y;
    float l=noise(u*2,v*1.2),b=ss(.76f-.19f*smooth,.91f,l);
    V c=V(.042,.124,.16)*sky+V(.016,.034,.046);
    c+=V(.61,.40,.17)*b*(.35f+.65f*smooth)*ss(.6f,.05f,abs(r.y-.05f));
    c+=V(.42,.92,.91)*ss(.43,.79,l)*ss(.14,.03,abs(r.y+.15f+.09f*r.x));
    return c;
}
struct RaySurface{
    V p,n,eye;
    float ao;
    float seed;
};
inline V shade(const RaySurface&i,const M&m,const Grid&g,bool carriage=false){
    V p=i.p,n=i.n,e=i.eye;
    float nv=sat(dot(n,e)),ao=i.ao;
    float x=(abs(n.x)>.64f?p.z*1.0047f:p.x)+.0125f,y=(abs(n.y)>.64f?p.z:p.y)+.0034f;
    float d=noise(x*44,y*44),grain=i.seed;
    float phase=fract((p.y-F1)/LEVEL);
    V al=m.c,em=0;
    float spec=.015f,gloss=0,bounce=0;
    float mott=.91f+.1f*d+.08f*grain;
    bool soil=p.y>.1f&&p.y<3.95f;
    switch(m.k){
    case HILLSIDE:{
        float k=fb(.162f*p.x+.341f*p.z,.239f*p.y);
        float slope=noise(.32f*p.x+.59f*p.z,.24f*p.y);
        float crown=ss(3.f,10.f+4.1f*m.a,p.y);
        V colour=m.c*(.44f+.74f*k+.39f*slope+.19f*crown)+V(.067,.079,.064)*(.74f-.39f*crown);
        float haze=.206f+.141f*m.a+.104f*(1-crown);
        return mix(colour,V(.696,.701,.598),haze);
    }
    case PAN_TILE:{
        float course=(m.a-p.z)*4.26f+.115f*noise(24*p.x,m.b);
        float lip=ss(.781f,.987f,fract(course));
        float stain=noise(9.f*p.x+m.b,1.49f*p.z);
        float patina=noise(19.74f*p.x+m.b,18.81f*p.z);
        al*=.594f+.432f*stain+.263f*patina-.246f*lip;
        al=mix(al,V(.117,.109,.053),.527f*ss(.592f,.815f,stain+.069f*d));
        spec=.043f+.038f*patina;gloss=.42f;break;
    }
    case CURTAINWALL:{
        if(m.b<0){
            // Trace furniture and ceiling lights back to the front skin,
            // where street reflections and deposits sit at a nearer depth.
            V at=p+e*((m.a-p.z)/max(.123f,e.z));
            float veil=noise(at.x*29.f,at.y*1.46f);
            float reflected=at.x-e.x*18.7f/max(.24f,e.z);
            float band=ss(.125f,.019f,abs(fract((reflected+.367f)*.141f)-.5f));
            float rough=.027f+.012f*veil+.011f*sq(1-abs(e.z));
            float lighting=m.b< -1.5f?1.f:.741f+.21f*n.y+.166f*sat(dot(n,unit(V(.36f,.61f,.87f))));
            V inside=m.c*(lighting*(.561f+.439f*ao)*(.934f+.098f*d));
            V returnLight=V(.282,.674,1.f)*rough+V(.021,.046,.061)*band;
            return inside*V(.826,.971,.992)+returnLight;
        }
        bool end=abs(n.x)>.64f;
        float s=end?p.z:p.x,shift=s-m.a;
        float incident=end?e.x:e.z,crossed=end?e.z:e.x;
        float depth=.929f/max(.27f,abs(incident));
        float rear=s-crossed*depth,h=p.y-m.b;
        int row=int(floorf(m.b*4.331f)),bay=int(floorf(m.a*1.772f));
        float use=hsh(row,bay);
        float rough=noise(s*19.5f,p.y*.83f);
        float slat=.65f+.35f*ss(.172f,.582f,fract(p.y*12.87f+.034f*s));
        float privacy=use<.392f?mix(1.f,.51f*slat,ss(-.473f,.052f,h+1.18f*use)):1.f;
        float wall=ss(.16f,.048f,abs(fract((rear+m.b)*.241f)-.5f));
        float ceiling=ss(.169f,.569f,h-.68f*e.y);
        float level=.38f+.376f*ceiling+.166f*noise(2.17f*rear+row,.711f*p.y);
        float glow=ss(.128f,.045f,abs(h-.68f-.279f*e.y))*
                   ss(.474f,.382f,abs(fract((rear+m.b)*.292f)-.5f));
        V room=m.c*((level+.702f*glow)*(1-.495f*wall)*privacy);
        // The double skin catches a moving, slightly bowed reflection of
        // the opposite street. The brighter offices show through the glass.
        float bow=.074f*shift+.046f*(rough-.5f);
        float rx=s-crossed*(19.2f*depth)+bow,ry=p.y-e.y*(19.2f*depth);
        int bank=int(floorf(rx*.071f));
        float block=ss(14.f,17.f,ry-15.f*hsh(bank,39));
        float mullion=ss(.495f,.421f,abs(fract(.553f*rx)-.5f));
        float office=ss(.436f,.254f,abs(fract(.281f*ry)-.5f))*mullion;
        float lit=ss(.637f,.824f,hsh(int(floorf(.553f*rx)),int(floorf(.281f*ry)),47));
        V reflected=V(.011,.029,.043)+V(.043,.082,.128)*block;
        reflected+=V(.101,.124,.117)*office*lit*(1-block);
        reflected+=V(.153,.032,.009)*ss(.103f,.037f,abs(fract(rx*.054f)-.5f))*ss(12.f,5.1f,ry);
        float fresnel=.38f+.52f*sq(1-abs(incident));
        return (room+reflected*fresnel)*(.898f+.051f*d+.073f*rough+.038f*grain);
    }
    case GLYPH:{
        float glow=0; V c=readSign(int(m.a),p,glow);
        if(glow>.0001f){
            float K=.83f+.13f*noise(x*2.96f,y*.83f)+.062f*d+.042f*grain;
            if(panels[int(m.a)].powered)return c*K;
            em=c*(K*sat(glow*1.16f));
        }
        al=c*(.78f+.32f*noise(3*x,.77f*y)+.046f*grain);
        spec=.18f;gloss=.58f;break;
    }
    case TRAMGLASS:{
        // Dirt and the far window frames ride with the opposing tram. Only
        // the illuminated street transmitted through them moves separately.
        float local=p.x-(headX(5.5f)+.58f-4.2f*(timeS-5.5f));
        float a=fb(local*5.1f,y*1.36f),st=noise(local*94,y*11);
        if(p.z<9.57f){
            V back=p-e*(5.86f/max(.16f,e.z));
            float far=fb(.234f*back.x,back.y*.579f),vein=noise(back.x*1.11f,back.y*.119f);
            float strip=ss(.127f,.883f,vein);
            float shimmer=.39f+.36f*far+.415f*strip+.126f*st;
            V shade=m.c*(.68f+.33f*a)*shimmer;
            shade+=mix(V(.013,.056,.081),V(.349,.217,.068),transition)*ss(.38,.827f,far);
            shade+=V(.419,.153,.018)*(ss(.66,.894f,vein)*ss(.67,.928f,far));
            return shade;
        }
        return m.c*(.78f+.44f*a+.106f*st);
    }
    case WOOD:case BARK:{
        float t=fb(4.6f*x,1.18f*y),k=noise(x*48.f,y*3.25f);
        al*=.38f+.56f*t+.63f*k+.147f*grain;
        if(m.k==BARK)al*=.54f+.79f*noise(x*87.f,y*19.1f);
        spec=.063f;gloss=.21f;break;
    }
    case PLASTER:case PAINTED:{
        float t=dirt(x,y),dark=noise(x*7.23f,y*.84f),g=fb(x*16.8f,y*3.41f);
        float peel=sat((t+.34f*d+.18f*grain+.29f*g-1.087f)*6.2f);
        float stain=ss(.48,.89f,.44f*dark+.33f*g+.31f*noise(x*39.3f,y*.984f));
        al=mix(al,V(.262,.159,.083),peel*.78f)*(.81f+.28f*t+.19f*d-.35f*stain);
        if(m.a>0.f){
            // The drip edge darkens first. Short run-offs lengthen under
            // a chipped section, leaving rain shadows beneath each lip.
            float below=m.b-p.y,channel=noise(31.17f*x,5.6f*y);
            float streak=ss(.532f,.768f,.46f*channel+.34f*noise(71*x,1.41f*y)+.27f*dark);
            float run=ss(.094f+.312f*channel,-.027f,below);
            float damp=sat(.308f*streak+.19f*run+.36f*stain+.27f*peel);
            al=mix(al,V(.145,.113,.066),m.a*damp);
            float deposit=ss(.64f,.826f,noise(42.f*x,37.67f*y)+.15f*g-.063f*grain);
            al*=1-.149f*deposit-.071f*run;
        }
        al*=.92f+.16f*grain;spec=.024f;gloss=.115f;break;
    }
    case LOUVRE:{
        float v=fract(y*17.5f+.001f*x),k=fb(17.2f*x,1.27f*y);
        al*=.36f+.36f*k+.64f*ss(.15f,.89f,v);
        n=unit(n+Y*(v<.82f?.42f:-1.f));spec=.074f;gloss=.3f;break;
    }
    case LEAF:case CLOTH:{
        float q=noise(38*x,41*y);
        al*=.725f+.37f*d+.18f*q+.059f*grain;
        al*=1+.23f*sq(1-nv);
        spec=m.k==LEAF?.156f:.026f;gloss=.29f;break;
    }
    case GLOW: return m.c*(.91f+d*.16f);
    case GLINT: return m.c*(.25f+.75f*nv);
    case DISTANT:{
        float u=p.x-m.a,v=p.y-m.b;
        int r=int(floorf(m.a*9.133f)),s=int(floorf(m.b*.817f));
        float opening=hsh(r,s),offset=1.37f*hsh(r,s,3)-.63f;
        float rear=u-.47f*e.x/max(.25f,e.z);
        float source=ss(1.83f,.035f,sq(rear-offset)+sq(1.54f*(v-.297f)));
        float light=(.29f+.72f*source)*(.87f+.08f*d+.19f*noise(7.f*x,.9f*y));
        if(opening<.31f){
            float curtain=ss(offset-.035f,offset+.022f,u+.041f*v);
            light*=.32f+.68f*curtain+.093f*noise(27.f*u+m.a,1.7f*y);
        }else if(opening<.63f){
            float blind=ss(.172f,.28f,v-offset*.42f);
            light*=1-blind*(.34f+.31f*ss(.36f,.84f,fract(y*11.f)));
        }else if(opening>.82f){
            float tube=ss(.52f,.389f,abs(rear-offset))*ss(.083f,.031f,abs(v-.419f));
            light+=tube*.87f;
        }
        return m.c*(light*(.47f+.53f*ss(-.71f,-.29f,v)))*(.84f+.16f*ao);
    }
    case LAMP:
        return m.c*(.71f+.24f*noise(.96f*x,2.03f*y)+.13f*d+.04f*grain)*(.56f+.44f*ao);
    case WINDOW:{
        float a=noise(x*2.3f,y*.25f),b=noise(x*10,y*.5);
        return m.c*(.32f+.48f*a+.14f*b+.11f*d)*(.8f+.2f*ao);
    }
    case LIGHTBOX:{
        float streak=fb(x*4,y*.89f),g=fb(x*.85f,y*2);
        return m.c*(.39f+.51f*g+.19f*streak+.052f*d+.072f*grain)
                   *(.42f+.58f*ao)*(.70f+.3f*ss(.03f,.35f,m.a-abs(p.y-m.b)));
    }
    case TILE:case TILE2:case RENDER:case DARKTILE:case STONE:case TRIM:case CEIL:{
        float k=dirt(x,y),st=noise(17.4f*x,1.9f*y),a=fb(4.4f*x,.46f*y);
        float foot=ss(.23f,.02f,phase)+ss(.69f,.992f,phase)*.63f;
        if(m.k==TRIM) foot=.12f+ss(.12f,.0f,abs(phase-.96f))*.63f;
        if(p.y<3.6f)foot=.92f*ss(1.25f,.06f,p.y)+.18f;
        float mold=ss(.19,.65,k*.72f+a*.50f+.22f*st+foot*.23f-.365f);
        float chip=ss(.612,.697,k*.73f+.13f*grain+.16f*st+.092f*foot);
        float b=.42f+k*.81f+.17f*d+.13f*st;
        b*=1-.49f*mold;
        b*=1-(ss(.51,.83,a*.5+.5*st)*(.3f+.27f*foot));
        al=mix(al,V(.112,.085,.055),chip*.75f)*b;
        if(m.k==TILE||m.k==TILE2||m.k==DARKTILE||m.k==STONE){
            float w=m.k==TILE?.098f:m.k==TILE2?.204f:m.k==STONE?.64f:.12f;
            float h=m.k==TILE?.052f:m.k==STONE?.335f:m.k==DARKTILE?.12f:.103f;
            float a0=x/w,a1=y/h;
            if(m.k==TILE2)a0+=.5f*(int(floorf(a1))&1);
            float edge=max(joint(a0),joint(a1));
            float col=hsh(int(floorf(a0)),int(floorf(a1)),17);
            al*=.79f+.44f*col;
            al=mix(al,V(.070,.064,.055)*(.36f+k),.64f*ss(.421,.50,edge));
            spec=.05f+.14f*col;gloss=.34f*col;
            if(m.k==DARKTILE)spec+=.19f;
        }
        if(m.k==TRIM||m.k==RENDER){
            al*=.74f+.4f*grain+.17f*st;
            float rust=ss(.77,.9,.72*st+.19*a+.14*k+.11*foot);
            al=mix(al,V(.103,.044,.013),rust*.85f);
        }
        break;
    }
    case RIB:{
        float u=fract(y*12.58f+.02f*noise(x*3,y*4));
        float k=fb(x*5,y*.4f);
        n=unit(n+Y*((u<.78f?.15f:-.98f)+.12f*grain));
        al*=ss(.01,.19,u)*.66f+.33f; al*=.32f+.6f*k+.29f*d;
        al*=.62f+.38f*ss(.15,.7,p.y);
        spec=.32f;gloss=.3f;break;
    }
    case GRILLE:case AC:{
        float u=m.k==GRILLE?x:y;
        float v=fract(u*m.a);
        float a=ss(.38,.5,abs(v-.52f));
        al*=.42f+a*.5f+.19f*d;
        spec=.18f+.25f*a;gloss=.46f;break;
    }
    case BLIND:{
        float u=fract(y*17.4f+.012f*x);
        al*=.1f;
        em=m.c*(.22f+.78f*ss(.06f,.94f,u))*(.54f+.46f*noise(1.5f*x,y));
        spec=.08f;break;
    }
    case SIGN:case PAINT:case STEEL:case METAL:case BRASS:case ENAMEL:case PLASTIC:{
        float k=noise(x*15,y*6),q=noise(4*x,.7f*y),ch=noise(71*x,47*y);
        float b=ss(.66,.825,k*.46f+.23f*d+.18f*ch+.22f*q+.09f*grain);
        if(m.k==METAL||m.k==PAINT||m.k==SIGN){
            al=mix(al,V(.114,.051,.018),b*.83f)*(.65f+.6f*q+.12f*grain);
            gloss=.32f;spec=m.k==METAL?.22f:.095f;
            if(m.k==SIGN)em=m.c*(.08f+.07f*k+.045f*d);
        }else{
            al*=.84f+.18f*q+.1f*grain;
            spec=m.k==STEEL?.71f:m.k==BRASS?.53f:m.k==PLASTIC?.115f:.27f;
            gloss=m.k==STEEL?.82f:.58f;
            if(!soil)al*=1-.35f*b;
        }
        spec*=1-.58f*b;
        break;
    }
    case PANE:case MIRROR:case DRUM:case GLASS:{
        float a=fb(x*3.3f,y*.93f),st=noise(x*24,y*3);
        n=unit(n+V((a-.5f)*.051f,(st-.5f)*.023f,.0f));
        al*=.042f;
        if(m.k==PANE){
            float cur=ss(.33f,.59f,noise(x*.91f,y*.2f));
            em=m.c*((.26f+.89f*a+.11f*st)*(.52f+.48f*cur)*(.60f+.40f*ao));
            if(m.b>3.5f){
                float ux=p.x-m.a,uy=p.y-m.b;
                float q=noise(m.a*2.47f,m.b*1.847f);
                // The pool on the wall is behind the dark painted sash.
                // Its apparent position changes as the camera goes by.
                float parallax=.61f/max(abs(e.z),.33f);
                float backX=ux-parallax*e.x,backY=uy-parallax*e.y;
                float pool=ss(1.97f,0.f,sq((backX-1.92f*q+.94f)*.91f)+sq((backY-1.941f)*1.23f));
                float hem=ss(.029f,.174f,abs(ux+.052f*st)-1.376f*q);
                float fold=.51f+.49f*noise(14.31f*ux+q+.12f*uy,uy*.51f);
                float fall=ss(.62f,1.79f,uy);
                em*=(.524f+.258f*fall+.53f*pool)*mix(1.f,fold,.52f*hem);
                em+=m.c*(.184f*pool)*mix(V(.92,.93,1),V(1.12,.91,.76),q);
            }
        }
        if(m.k==DRUM) em=m.c*(.38f+.44f*noise(x*9,y*8)+.11f*d);
        spec=m.k==PANE?.21f:m.k==DRUM?.42f:.53f;gloss=.97f;
        break;
    }
    case SHEER:{
        em=m.c*(.25f+.17f*noise(x*4,y*.9f)+.12f*d+.58f*nv*nv)*(.61f+.39f*ao);
        al*=.15f;break;
    }
    case FLESH:spec=.067f;gloss=.34f;bounce=.14f;break;
    case VELVET:{
        float edge=sq(1-nv)*ss(-.56f,.55f,n.y);
        em=V(.071,.041,.018)*(m.a*edge*(.6f+.4f*transition));
        bounce=.036f;spec=.013f;break;
    }
    case FABRIC:case SHADE:case STRIPE:{
        float a=fb(9*x,8*y);
        if(m.k==STRIPE)al*=fract(x*3.1f)<.38?V(.25,.63,.74):V(1.0);
        al*=.75f+.48f*a+.13f*grain;
        al*=1+.36f*sq(1-nv);
        spec=m.k==SHADE?.21f:.012f;gloss=.3f;bounce=.037f;
        if(m.k==SHADE&&m.a>0){
            // Water gathers in the cloth valleys and breaks up the specular
            // return. Most of the nylon remains a dark diffuse surface.
            float wet=ss(.286f,.791f,.59f*a+.41f*noise(x*31.f,y*27.f));
            spec=.033f+.14f*wet;gloss=.33f+.41f*wet;
            al*=.83f+.14f*(1-wet);bounce=.081f;
        }
        break;
    }
    case GREEN:al*=.66f+.47f*d+.21f*grain;spec=.16f;gloss=.26f;bounce=.13f;break;
    case HAIR:spec=.079f;gloss=.75f;break;
    case POSTER:al*=.34f+.79f*noise(5*x,5*y)+.18f*d;break;
    case WALK:{
        float w=(fract(y*.25f)<.58f?.51f:.44f);
        float u=x/w+.5f*(int(floorf(y/.36f))&1),v=y/.36f;
        float q=ss(.439,.50,max(joint(u),joint(v))),b=dirt(x,y);
        al*=.19f+.62f*b+.35f*hsh(int(floorf(u)),int(floorf(v)))+.16f*d;
        al*=1-.61f*q;
        gloss=.41f*b;spec=.071f+.28f*ss(.41,.7,b);break;
    }
    case WIRE:case BLK:spec=m.k==WIRE?.031f:.075f;gloss=.43;break;
    default:break;
    }
    al*=mott;
    float st=ss(-.42f,1.f,n.y);
    // Grazing harbour light, weak sodium spill and diffuse returns from the street.
    V amb=(V(.039,.092,.111)*(.34f+.9f*st)+V(.021,.017,.013)*(1-.7f*st));
    float street=ss(11.5f,0.f,p.y);
    amb+=V(.041,.027,.011)*(street*(1-st)*.85f);
    amb*=.55f+.5f*ss(-1.31f,1.0f,p.z)+.18f*ss(14,36,p.y);
    if(p.z<.48f&&p.y>3.7f){
        amb*=.27f+.56f*ss(.11,.92,1-phase);
    }
    amb+=V(.056,.105,.126)*sat(dot(n,V(.683,.48,.547)))*ss(-.14f,.87f,p.z)*(.35f+.65f*ss(0,21,p.y));
    float warm=carriage?transition:(past?1.f:0.f);
    if(warm>.0001f){
        V night=amb;float sky=.37f+.65f*st;
        float bounce=.38f+.67f*ss(-1.9f,1.5f,p.z);
        amb=(V(.183,.282,.361)*sky+V(.135,.088,.033)*(1-.55f*st))*bounce;
        if(p.z<-.36f&&p.y>3.28f)amb*=.78f;amb=mix(night,amb,warm);
    }
    V refl=n*(2*dot(n,e))-e;
    V spl=0;
    V diff=amb*ao;
    if(spec>.029f){
        float fr=.15f+.75f*quad(1-nv);
        V tint=(m.k==STEEL||m.k==BRASS||m.k==METAL)?al*1.43f:V(.74f,.84f,.85f);
        spl=env(refl,p,gloss)*tint*(fr*spec);
    }
    if(warm>.0001f){
        float incidence=dot(sunDir,n);
        bool thin=m.k==CLOTH||m.k==LEAF||m.k==GREEN||m.k==FABRIC||m.k==SHEER;
        if(incidence>0||thin){
            float light=carriage?.382f*warm:sunFactor(p,n);
            float k=thin?.29f+.72f*abs(incidence):.038f+.97f*max(0.f,incidence);
            if(m.k==CLOTH)k*=1.34f;
            diff+=V(2.63,1.839,.878)*(light*k*(.69f+.31f*ao));
            float b=sat(dot(sunDir,refl));b=quad(quad(b));
            spl+=V(1.83f,1.543f,1.08f)*(spec*light*(b+.57f*sq(sq(b))));
        }
    }
    for(auto &l:g.at(p)){
        if(carriage&&l.a.z<7.4f)continue;V v=l.a-p;float d2=dot(v,v);
        if(d2>=sq(l.maxD))continue;
        float w=sq(1-d2/sq(l.maxD))/(sq(l.r)+d2);
        v=v*(1/sqrtf(.0001f+d2));
        float f=dot(v,n);
        float shadow=.4f+.6f*ao;
        if(p.y>3.8f&&p.z<1.18f&&l.a.z<1.2f&&int((p.y-F1+.05f)/LEVEL)!=int((l.a.y-F1+.05f)/LEVEL))shadow*=.14f;
        if(p.y>3.6f&&l.a.y<3.6f&&p.z<1.65f)shadow*=.09f;
        float val=.066f+bounce+sat(.104f+f*.896f);
        diff+=l.c*(val*w*shadow);
        if(spec>.021f){
            float a=sat(dot(v,refl)),b=sq(quad(a));
            float k=mix(b,sq(sq(b))*3,gloss); if(m.k==PANE) k*=.052f;
            spl+=l.c*(spec*k*shadow*w*1.42f);
        }
    }
    return al*diff*(.44f+.56f*ao)+spl*ao+em;
}
inline float ambient(const Surface&b,int x,int y,float z,V n,float F,float grain){
    int w=b.w,h=b.h;
    constexpr float dx[]={1.f,-.72f,.11f,.83f,-.92f,.41f,.08f,-.63f,.96f,-.53f};
    constexpr float dy[]={.045f,.64f,-.95f,.53f,-.26f,-.89f,.99f,-.75f,.33f,.80f};
    float R=min(125.f,.75f*F/z);
    float sign=grain>.5f?-1:1;
    float occ=0;
    for(int i=0;i<10;i++){
        float r=(.022f+.014f*i*i)*R*(.71f+grain*.52f)+1.53f;
        int X=int(x+sign*(dx[i]*r)+.5f),Y=int(y+dy[i]*r+.5f);
        if((unsigned)X>=w||(unsigned)Y>=h)continue;
        float iz=b.inv[Y*w+X];
        if(iz<=0)continue;
        float dz=1/iz-z;
        float s=z/F;
        V v{(X-x)*s+(x-w*.5f)*dz/F,(y-Y)*s+(h*.5f-y)*dz/F,dz};
        float d=dot(v,v);
        float a=dot(n,v)/sqrtf(d+.00001f);
        occ+=sat(a-.075f)*sat(1-d*1.36f);
    }
    return max(.12f,1-.171f*occ);
}
inline V street(V p,V d,V q,V n,const M&m,float grain,int x,int y,const Frame&mirror,int scale){
    float a=p.x,b=p.z;
    float cracks=noise(a*1.71f,b*1.32f),rock=noise(21*a,27*b),dust=noise(92*a,82*b);
    float pool=fb(a*.56f+.7f,b*.6f)*.67f+.23f*cracks+.10f*rock;
    float grit=.42f*rock+.29f*grain+.29f*dust;
    float pavement=ss(.316f,.57f,pool+.05f*dust);
    float rip=(fb(10*a,19*b)-.5f)*1.18f+(noise(a*33,b*34)-.5f)*.91f;
    float scatter=(1-pavement*.86f)*(.23f+.74f*grit);
    float U=(x+.5f)/scale-.5f,Vv=(y+.5f)/scale-.5f;
    float h=mirror.h*.15f;
    float u=U+h*((grit-.5f)*.49f*scatter+.08f*(rock-.5f)+.043f*rip);
    float v=Vv+h*((grain-.5f)*1.4f*scatter+rip*(scatter+.25f)+.095f*(cracks-.5f));
    V r=bilerp(mirror.col,mirror.w,mirror.h,u,v);
    for(int i=1;i<=3;i++){
        float k=h*(.18f+scatter);
        float du=hsh(x,y,i)-.5f,dv=hsh(x+451,y,i)-.5f;
        r+=bilerp(mirror.col,mirror.w,mirror.h,u+du*.24f*k,v+dv*k)*.61f;
    }
    r*=.354f;
    float f=.061f+.94f*quad(1-abs(d.y));
    V al=m.c;
    float wear=fb(5*a,6*b)*.81f+.19f*dust;
    if((abs(b-3.01f)<.052f||abs(b-3.22f)<.052f)&& wear>.40)al=V(.58,.34,.067)*(.22f+grit);
    if(b>5.98f&&b<6.11f&&fract((a+1)*.19f)<.51f&&wear>.445)al=V(.42f,.41f,.34f);
    float highlights=ss(.55f,.96f,grit);
    float reflect=f*(.095f+.14f*grit+.57f*pavement+.72f*highlights)*(.46f+.69f*ss(.18,.65,grit));
    return r*V(.72f,.85f,.9f)*reflect+al*(.25f+.89f*grit+.3f*cracks)*V(.094,.158,.173);
}
namespace {
inline V fog(V c,V ray,V pos,float d){
    if(past){
        float haze=.016f*ss(2,19,d)+.129f*ss(13,46,d)+.72f*ss(25,126,d);
        V colour=mix(V(.735,.536,.289),V(.805,.791,.683),ss(3,28,pos.y));
        return c*(1-haze*.82f)+colour*(haze*(.51f+.49f*ss(5,23,pos.y)));
    }
    float haze=.014f*ss(2,15,d)+.179f*ss(9,46,d)+.83f*ss(18,100,d);
    V mist=mix(V(.032,.101,.133),V(.062,.146,.21),ss(3.,23.,pos.y));
    return c*(1-haze*.86f)+mist*(haze*(.56f+.44f*ss(4,23,pos.y)));
}
}
void shoot(Set&s,const Lens&l,const Lens&future,vector<unsigned char>&dst){
    Grid grid(s);
    if(past)shadows.raster(s);
    Frame out(W,H),refl;
    if(!past){
        Lens rev=l; rev.w=(W+1)/2;rev.h=(H+1)/2;rev.F*=.5f;rev.cx*=.5f;rev.cy*=.5f;
        rev.f.y*=-1;rev.u.y*=-1;rev.r.y*=-1;rev.p.y=-.24f-l.p.y;
        Surface b(rev.w,rev.h);b.raster(s,rev,true);
        refl=Frame(rev.w,rev.h);
        for(int y=rev.h*55/100;y<rev.h;y++)for(int x=0;x<rev.w;x++){
            int k=y*rev.w+x;V ray=rev.ray(x+.5f,y+.5f),e=unit(-ray);
            if(b.id[k]<0){refl.col[k]=skies(-e);continue;}
            auto&t=s.ts[b.id[k]];V p=rev.p+ray/b.inv[k],n=normAt(t,p);
            if(dot(n,e)<0)n=-n;
            refl.col[k]=shade({p,n,e,.84f,hsh(x,y)},t.m,grid);
        }
    }
    Lens hi=l;
    int factor=2;
    hi.w*=factor;hi.h*=factor;hi.F*=factor;hi.cx*=factor;hi.cy*=factor;
    Surface buf(hi.w,hi.h);buf.raster(s,hi);
    for(int y=0;y<H;y++){
        V o=l.ray(.5f,y+.5f);
        for(int x=0;x<W;x++){
            int k=y*W+x,b=y*factor*hi.w+x*factor;
            int ids[4]={buf.id[b],buf.id[b+1],buf.id[b+hi.w],buf.id[b+hi.w+1]};
            int offs[4]={0,1,hi.w,hi.w+1};
            int samples=ids[0]==ids[1]&&ids[0]==ids[2]&&ids[0]==ids[3]?1:4;
            float grain=hsh(x,y,91);
            V all=0;float minz=1000;
            for(int j=0;j<samples;j++){
                int id=ids[j];
                V ray=o+l.r*(x/l.F);if(samples>1)ray+=(l.r*float((j&1)*2-1)-l.u*float((j>>1)*2-1))*(.25f/l.F);
                if(id<0){all+=skies(unit(ray));continue;}
                const auto&t=s.ts[id];
                float iz=samples>1?buf.inv[b+offs[j]]:.5f*(buf.inv[b]+buf.inv[b+hi.w+1]);
                float z=1.f/iz;minz=min(z,minz);
                V p=l.p+ray*z,e=unit(-ray),n=normAt(t,p);
                if(dot(n,e)<0)n=-n;
                V c;
                if(t.m.k==ROAD&&!past)c=street(p,e,ray,n,t.m,grain,x,y,refl,2);
                else {
                    float ao=.94f;
                    if(z<43&&t.m.k!=GLOW&&t.m.k!=DISTANT&&t.m.k!=GLYPH){
                        V normal(dot(n,l.r),dot(n,l.u),dot(n,l.f));
                        ao=ambient(buf,x*2+(j&1),y*2+(j>>1),z,normal,hi.F,grain);
                    }
                    c=shade({p,n,e,ao,grain},t.m,grid,tramFirst>=0&&id>=tramFirst);
                    if(t.m.k==WALK){
                        if(p.z<2.45f)c*=.62f+.38f*ss(.6f,2.5f,p.z);
                        if(p.z>.86f&&n.y>.61f){
                            float contact=0;
                            for(V shoe:s.shoes){
                                float u=p.x-shoe.x;
                                if(abs(u)>.66f)continue;
                                float v=p.z-shoe.z,d=sq(u*3.8f)+sq(v*6.8f);
                                contact=max(contact,(.52f*ss(1.28f,0,d)+.192f*ss(5.83f,.47f,d))
                                                     *ss(.244f,.073f,shoe.y));
                            }
                            c*=1-contact;
                        }
                    }
                }
                if(id>=vehicleStart&&id<vehicleEnd)out.alpha[k]=2;
                if(tramFirst>=0&&id>=tramFirst){
                    out.alpha[k]=1;
                    c=c*V(.8f,.861f,.876f);
                }else if(t.m.k!=HILLSIDE)c=fog(c,ray,p,len(p-l.p));
                all+=c;
            }
            out.col[k]=all/float(samples);out.z[k]=minz;
        }
    }
    if(tramFirst>=0&&getenv("PROFILE")){
        int hit=count_if(out.alpha.begin(),out.alpha.end(),[](float a){return a==1;});
        fprintf(stderr,"vehicle coverage %d / %d   ",hit,W*H);
    }
    buf.id=vector<int>();buf.inv=vector<float>();refl=Frame();
    optics(out,l,future,dst,s.lights);
}

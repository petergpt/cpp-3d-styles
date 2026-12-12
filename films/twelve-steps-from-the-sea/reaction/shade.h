V environment(V d,V p,float gl){
    float sky=ss(-.075f,.58f,d.y);
    float u=atan2f(d.x,d.z)*2.36f,v=d.y*4.2f;
    float a=noise(u*1.2f+.05f*p.x,v*.8f+.1f*p.y);
    float b=noise(3*u,2*v);
    V c=mix(V(.043,.037,.027),V(.83,1.057,1.124),sky)*(.41f+.63f*a);
    c+=V(1,.666,.31)*ss(.63f,.861f,a*.66f+b*.48f)*ss(.493f,.019f,abs(d.y))*(.39f+gl);
    c+=V(.98f,.879f,.611f)*ss(.083f,.009f,abs(d.y+.216f+.116f*d.x))*ss(.335f,.812f,b)*1.7f;
    if(present)c*=V(.24,.38,.43);
    return c;
}
struct RaySurface{
    V p,n,eye;
    float ao;
    float seed;
};
inline V shade(const RaySurface&i,const M&m,const Grid&g,const Sunlight&light){
    V p=i.p,n=i.n,e=i.eye;
    float nv=sat(dot(n,e)),ao=i.ao;
    if(m.k==CURTAINWALL||m.k==RAINSCREEN)return Terrace::facade(p,n,e,m,ao,i.seed);
    if(m.k==PANROLL)return Terrace::tiles(p,n,e,m,ao,i.seed,light);
    if(m.k==OVERHEAD)return Terrace::foliage(p,n,e,m,ao,i.seed);
    float x=(abs(n.x)>.64f?p.z*1.0047f:p.x)+.0125f,y=(abs(n.y)>.64f?p.z:p.y)+.0034f;
    float d=noise(x*44,y*44),grain=i.seed;
    float phase=fract((p.y-F1)/LEVEL);
    V al=m.c,em=0;
    float spec=.015f,gloss=0,bounce=0;
    float mott=.91f+.1f*d+.08f*grain;
    bool soil=p.y>.1f&&p.y<3.95f;
    switch(m.k){
    case GLOW: return m.c*(.91f+d*.16f);
    case GLINT: return m.c*(.25f+.75f*nv);
    case DISTANT:{
        float u=fract(x*.41f),v=fract(y*.345f);
        float q=noise(x*.72f,y*.6f)*.74f+.26f*d;
        return m.c*(.42f+q)*(.74f+.30f*ss(.01f,.16f,u))*ss(-.12f,.16f,v)*(.76f+.24f*ao);
    }
    case LAMP:
        return m.c*(.71f+.24f*noise(.96f*x,2.03f*y)+.13f*d+.04f*grain)*(.56f+.44f*ao);
    case WINDOW:{
        float a=noise(x*2.3f,y*.25f),b=noise(x*10,y*.5);
        if(!present&&p.z< -3.88f){
            // Distant awning, a rail and the soft shadows of leaves in the
            // ground glass at the back of the room.
            float mottled=fb(3.71f*x+1.21f*y+.051f*sinf(seconds*.64f),5.11f*y-.37f*x);
            float leaves=ss(.477f,.79f,mottled)*ss(.874f,.062f,x);
            float railing=ss(.063f,.018f,abs(y-.741f*x-1.081f));
            float shade=ss(1.72f,2.33f,y-.36f*x);
            float grime=ss(1.54f,.77f,y)*noise(19.f*x,4.f*y);
            V light=mix(V(.923,.649,.347),V(.528,.601,.547),.586f*shade+.39f*leaves);
            return light*(.73f+.29f*a+.16f*b+.09f*d)*(.86f-.43f*leaves-.24f*railing-.172f*grime-.219f*shade)*(.81f+.19f*ao);
        }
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
    case BOARD:al=signs[int(m.a)].paint(n,p,d,grain,spec,em);gloss=.72f;break;
    case DIAL:al=clockPaint(m,p,spec,em);break;
    case SIGNAL:al=signalPaint(m,p,spec,em);break;
    case WOOD:{
        float g=fb(x*21+noise(x*.6f,y*2)*3,y*2),k=fb(x*117+g*4,y*5.2f);
        float wear=noise(x*17,y*73);
        al*=.34f+.73f*k+.55f*g+.12f*grain;
        al=mix(al,V(.536,.326,.15),.48f*ss(.846f,.951f,wear*.65f+k*.39f));
        spec=.121f+.095f*k;gloss=.38f;
        if(!present&&p.z>.087f&&p.y<.76f){
            float tide=ss(.28f,.018f,p.y+.09f*(k-.47f));
            float scratch=ss(.744f,.87f,noise(123.f*x+2.f*g,16.f*y)*.65f+.35f*wear);
            al=mix(al,V(.274f,.159f,.079f)*(.64f+.71f*d),(.35f+.48f*tide)*scratch);
            al*=1.f-.49f*tide;
            spec*=1.f-.76f*tide;
        }
        break;
    }
    case PAPER:al*=.81f+.25f*d+.09f*grain;break;
    case MARBLE:{
        float stone=fb(11.4f*x+1.081f*y,8.7f*y);
        float g=noise(x*92.f+stone,y*78.f);
        float drain=ss(.552f,.87f,.69f*noise(43.f*x,.8f*y)+.31f*stone);
        float stain=ss(.84f,.064f,p.y+.12f*g);
        al*=.688f+.247f*stone+.226f*g+.128f*d-.183f*drain-.224f*stain;
        al=mix(al,V(.48,.474,.431),.27f*ss(.859f,.96f,g*.69f+d*.394f));
        spec=.079f+.068f*drain+.047f*stain;gloss=.54f;
        n=unit(n+V(.024f*(g-.5f),.016f*(d-.5f),0));
        break;
    }
    case ROLLER:case RIB:{
        y-=m.a;
        float u=fract(y*12.58f+.02f*noise(x*3,y*4));
        float k=fb(x*5,y*.4f);
        float ridge=ss(.717f,.93f,u)-ss(.935f,1.f,u);
        n=unit(n+Y*(.13f-1.17f*ridge+.05f*grain-.16f*u)+X*((k-.47f)*.11f));
        al*=ss(.01,.19,u)*.66f+.33f; al*=.32f+.6f*k+.29f*d;
        al*=.62f+.38f*ss(.15,.7,p.y);
        spec=.31f;gloss=.3f;
        if(m.k==ROLLER){
            float slat=floorf(y*12.58f);
            float flakes=noise(x*47.f,y*52.f);
            float seam=ss(.31f,.02f,u)+ss(.71f,.99f,u);
            float rail=ss(1.81f,2.23f,abs(x));
            float scoring=noise(x*99.f,y*2.91f);
            float runoff=ss(.655f,.875f,.53f*noise(x*31.f,y*.61f)+.38f*scoring+.17f*k);
            float old=ss(.657f,.886f,.31f*flakes+.281f*scoring+.226f*d+.152f*seam+.176f*rail+.14f*runoff+.19f*ss(.31f,0.f,y));
            al*=.91f+.136f*hsh(int(slat),409)-.20f*runoff-.104f*rail;
            al=mix(al,V(.127f,.058f,.022f)*(.45f+.95f*flakes),old);
            spec*=1.f-.68f*old-.105f*runoff;
        }
        break;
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
        if(present&&p.y<2.42f&&p.z>.13f){
            // Brushed panels have a duller film around the keys. The
            // exposed front edges catch a narrower, wetter reflection.
            float brush=noise(9.7f*x,174.f*y+1.51f*q);
            float trail=ss(.61f,.876f,.63f*noise(58.f*x,2.f*y)+.32f*k+.174f*ch);
            float worn=ss(.216f,.071f,min(abs(x+1.567f),abs(x+.56f)))*ss(.281f,.131f,abs(y-1.151f));
            float wash=ss(.81f,.07f,p.y)*(.16f+.71f*trail);
            al*=.927f+.129f*brush-.174f*wash-.094f*trail;
            spec*=1.f+.16f*trail-.416f*worn;
            if(m.k==STEEL)n=unit(n+Y*(.035f*(brush-.5f))+X*(.012f*(q-.5f)));
        }
        break;
    }
    case PANE:case MIRROR:case DRUM:case GLASS:{
        float a=fb(x*3.3f,y*.93f),st=noise(x*24,y*3);
        n=unit(n+V((a-.5f)*.051f,(st-.5f)*.023f,.0f));
        al*=.042f;
        if(m.k==PANE){
            float cur=ss(.33f,.59f,noise(x*.91f,y*.2f));
            em=m.c*((.26f+.89f*a+.11f*st)*(.52f+.48f*cur)*(.60f+.40f*ao));
        }
        if(m.k==DRUM) em=m.c*(.38f+.44f*noise(x*9,y*8)+.11f*d);
        spec=m.k==PANE?.21f:m.k==DRUM?.42f:.53f;gloss=.97f;
        break;
    }
    case SHEER:{
        em=m.c*(.25f+.17f*noise(x*4,y*.9f)+.12f*d+.58f*nv*nv)*(.61f+.39f*ao);
        al*=.15f;break;
    }
    case FLESH:{
        float a=noise(84.f*x,70.f*y);
        al*=.87f+.106f*d+.094f*a;
        al=mix(al,al*V(1.087f,.873f,.842f),ss(.66f,.97f,1.f-nv)*.64f);
        spec=.043f;gloss=.28f;bounce=.11f;break;
    }
    case FABRIC:case SHADE:case STRIPE:{
        float a=fb(9*x,8*y);
        if(m.k==STRIPE)al*=fract(x*3.1f)<.38?V(.25,.63,.74):V(1.0);
        al*=.737f+.47f*a+.119f*grain;
        al*=1+.36f*sq(1-nv);
        if(m.k==FABRIC&&m.b>.4f&&!present){
            float u=p.x-m.a,v=p.y-m.b;
            float thread=noise(171.f*u+8.f*a,122.f*v);
            float shoulder=ss(.093f,.01f,abs(v-.443f)+abs(u)*.205f);
            float spine=ss(.134f,.017f,abs(u))*ss(.09f,.36f,v)*ss(.55f,.38f,v);
            float aged=ss(.319f,.855f,.51f*a+.39f*thread+.46f*spine+.136f*shoulder);
            al*=V(1.004f,.996f,.952f)*(.924f+.14f*thread-.157f*aged);
        }
        spec=m.k==SHADE?.21f:.012f;gloss=.3f;bounce=.037f;
        break;
    }
    case GREEN:al*=.66f+.47f*d+.21f*grain;spec=.16f;gloss=.26f;bounce=.13f;break;
    case HAIR:spec=.079f;gloss=.75f;
        if(!present&&p.z<.92f&&p.x>.12f&&p.x<1.55f){
            al*=.63f+.74f*noise(293.f*p.x,39.f*p.y);
            spec=.112f;
        }
        break;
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
    float sky=ss(-.46f,.88f,n.y);
    float exterior=ss(-1.69f,.45f,p.z);
    float outside=.086f+.914f*exterior;
    V ambient=present?V(.065,.138,.164):V(.153,.221,.291);
    V fill=present?V(.036,.066,.073):V(.136,.112,.083);
    V amb=(ambient*(.292f+.748f*sky)+fill*(1.038f-.801f*sky))*(outside*(.58f+.42f*ss(.0f,.72f,p.z))*(.47f+.53f*ao));
    if(!present)amb+=V(.114f,.071f,.024f)*ss(.7f,-1.52f,p.z)*(.63f+.37f*sky);
    V refl=n*(2*dot(n,e))-e;
    V spl=0,diff=amb*ao;
    if(spec>.029f){
        float fr=.19f+.81f*quad(1-nv);
        V tint=(m.k==STEEL||m.k==BRASS||m.k==METAL)?al*1.43f:V(.74f,.84f,.85f);
        spl=environment(refl,p,gloss)*tint*(fr*spec*(.15f+.85f*outside));
    }
    if(!present){
        float nl=dot(n,lowSun);
        if(nl>-.05f){
            float a=light.visibility(p,nl);
            float dx=p.x+1.6f*p.y,dx2=p.x+p.z;
            float branch=p.y-.646f*p.z;
            float wind=.059f*sinf(seconds*1.174f+.624f*dx2)+.016f*sinf(2.919f*seconds+branch*1.45f);
            float tree=fb(dx2*2.61f+wind+seconds*.012f,branch*3.21f+.46f*wind);
            float sun=ss(-3.16f,-2.945f,dx-.35f*p.z)*ss(6.12f,5.83f,dx+1.78f*p.z);
            sun*=.27f+.73f*ss(.23f,.423f,tree);
            if(!insert&&p.z<2.2f){
                float sprays=fb(dx2*6.7f+.24f*wind,branch*7.5f+wind);
                float occlusion=ss(.21f,.691f,.73f*(1.f-tree)+.42f*sprays-.35f);
                sun*=1.f-.741f*occlusion;
                float line=branch-2.922f+.145f*dx2-.023f*sq(dx2);
                sun*=1.f-.38f*ss(.062f,.013f,abs(line))-.219f*ss(.036f,.012f,abs(line+.126f));
            }
            if(p.z>2.35f)sun=max(sun,.64f);
            float alley=ss(1.704f,1.554f,p.x+.79f*p.y-.35f*p.z);
            if(p.z<.83f&&p.y<2.36f&&p.x>.148f&&p.x<1.526f&&m.k!=ROLLER&&m.k!=METAL)sun*=.031f+.969f*alley;
            float direct=sun*a*(.68f+.32f*ao);

            V rad=V(1.64f,1.03f,.523f)*direct;
            diff+=rad*sat(nl+.019f);
            float k=sat(dot(refl,lowSun));k=quad(quad(k));
            spl+=rad*(spec*(.42f*k+2.19f*sq(sq(k))));
        }
    }
    for(auto &l:g.at(p)){
        V v=l.a-p;float d2=dot(v,v);
        if(d2>=sq(l.maxD))continue;
        float w=sq(1-d2/sq(l.maxD))/(sq(l.r)+d2);
        v=v*(1/sqrtf(.0001f+d2));
        float f=dot(v,n);
        float shadow=.22f+.78f*ao;
        if(l.a.z<-.5f&&p.z>.17f)shadow*=.21f;
        if(l.a.y<2.43f&&p.y>2.55f)shadow*=.13f;
        float val=.047f+bounce+sat(.052f+f*.948f);
        diff+=l.c*(val*w*shadow);
        if(spec>.021f){
            float a=sat(dot(v,refl)),b=sq(quad(a));
            float k=mix(b,sq(sq(b))*3,gloss);
            spl+=l.c*(spec*k*shadow*w*1.42f);
        }
    }
    if(!present&&p.y<.075f&&p.y>.054f&&p.x>.025f&&p.x<1.581f&&p.z>-.49f&&p.z<.866f){
        for(auto& foot:soles){
            V a=p-foot.sole;
            float along=dot(a,foot.forward),across=dot(a,foot.right);
            float gap=max(0.f,foot.sole.y-p.y-.012f-along*sinf(foot.pitch));
            float contact=expf(-sq(across/.081f)-sq(along/.151f)-gap*25.f);
            float soft=expf(-sq((across-.021f)/.152f)-sq((along+.019f)/.184f)-foot.lift*8.f);
            diff*=(1-.8f*contact)*(1-.38f*soft);spl*=1-.914f*contact;
        }
    }
    if(insert&&(m.k==BRASS||m.k==STEEL))return burnished(p,n,e,m.c,al*diff,spl,ao,grain,m.k==STEEL);
    if(insert&&m.k==DIAL){
        auto&b=dials[int(m.a)];
        float dx=dot(p-b.c,b.u)/b.r,dy=dot(p-b.c,b.v)/b.r;
        float r=sqrtf(dx*dx+dy*dy);
        // Edge blackening and a small crescent of oxidised enamel under the bezel.
        float age=fb(dx*49.3f+19.2f,dy*52.6f);
        float oxide=ss(.636f,.803f,age*.61f+.202f*grain+.247f*ss(.47f,.99f,r));
        al*=.725f+.074f*d+.094f*grain+.084f*age;
        al=mix(al,al*V(.396,.254,.116),oxide*.629f);
        if(b.style==5){
            float slit=ss(-.341f,-.174f,(dx*.55f+dy)+.31f*(.6f-beat));
            V daylight=V(.417f,.516f,.644f);
            diff*=mix(daylight,V(1.015f,.973f,.981f),slit*.72f+.28f);
        }
    }
    return al*diff*(.37f+.63f*ao)+spl*ao+em;
}

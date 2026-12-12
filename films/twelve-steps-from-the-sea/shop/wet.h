// Specular returns in the front windows and puddles. Traffic is only
// seen as a reflection in the new doors, never as a transition wipe.
float band(float x,float c,float w,float feather=.05f){return ss(w+feather,w-feather,abs(x-c));}
float blob(float x,float y,float sx,float sy){return expf(-sq(x/sx)-sq(y/sy));}
#include "verandah.h"
V taxi(V p,V d){
    if(!present)return V(0);
    float n=(4.65f-p.z)/(-d.z);
    float x=p.x+n*d.x-(seconds-10.63f)*5.05f;
    float y=p.y+n*d.y;
    if(abs(x)>3.25f||y>2.58f||y<-.44f)return 0;
    V c;
    float roof=1.31f-.41f*ss(.873f,1.764f,abs(x+.16f));
    float shell=band(x,0,2.154,.096)*ss(.17f,.295f,y)*ss(roof+.052f,roof-.057f,y);
    c+=V(.148,.006,.002)*(shell*band(y,.651,.277));
    c+=V(.112,.159,.163)*band(y,roof-.058f,.063f)*shell;
    c+=V(.041,.079,.094)*shell*band(y,1.044,.169);
    c+=V(.273,.264,.181)*band(x,-.113,.264,.078)*band(y,1.422,.073,.047);
    c+=V(.984,.061,.014)*(blob(x+1.993f,y-.697f,.175,.103)+.21f*blob(x+1.919f,y-.70f,.247,.292));
    c+=V(1.981,1.544,.881)*(blob(x-1.989f,y-.633f,.218,.133)+.20f*blob(x-1.867f,y-.631f,.37,.229));
    c+=V(.351,.112,.016)*shell*band(y,.591,.017,.037);
    return c;
}
V reflectedStreet(V d,V p){
    float u=p.x-d.x*12.f/d.z,v=p.y-d.y*12.f/d.z;
    float h=hsh(int(floorf(u/1.5f)),int(floorf(v/2)));
    float c=noise(u*.29f,v*.21f);
    V sky=present?V(.096,.21,.242):V(.473,.632,.71);
    V shade=present?V(.027,.053,.072):V(.082,.131,.147);
    float i=fract(u/1.5f),j=fract(v*.5f);
    if(v>2.f&&i>.18f&&i<.85f&&j>.19f&&j<.76f){
        shade*=.14f+.91f*h;
        if(h>.76f)shade+=V(.482,.279,.102)*band(i,.53f,.21f)*band(j,.484f,.209f);
    }
    if(v<.9f)shade*=.27f;
    if(present){
        float glow=blob(u+4.77f,v-1.826f,.714f,.315f);
        shade+=V(.73f,.241f,.062f)*glow;
        shade+=V(.67,.163,.037)*band(v,2.86,.064)*band(u,-3.47,2.34f);
        shade+=V(.022,.331,.431)*band(v,2.435,.105)*band(u,-.003f,2.111f);
        shade+=V(.035,.416,.174)*blob(u+3.601f,v-1.982f,.093f,.188f);
    }
    if(abs(i-.43f)<.006f)shade*=.23f;
    return mix(shade,sky,ss(.58f,.76f,c))*(.176f+.85f*noise(.21f*u,.42f*v));
}
V glaze(V c,V p,V d,const M&m){
    V incident=d;
    if(m.k==CLOCKGLASS){
        auto&b=dials[int(m.b)];
        float x=dot(p-b.c,b.u)/b.r,y=dot(p-b.c,b.v)/b.r;
        float r=sqrtf(x*x+y*y);
        V eye=unit(-d),n0=cross(b.u,b.v);
        float edge=ss(.944f,1.015f,r);
        V n=unit(n0+(b.u*x+b.v*y)*(.125f+.143f*edge));
        V refl=n*(2*dot(n,eye))-eye;
        float u=dot(refl,b.u),v=dot(refl,b.v);
        // Reflection of the upper shop transom and the lamp over the shelf.
        // The image follows the reflected eye ray over the crown of the glass.
        float lintel=v+.24f*u-.082f*sq(u);
        float opening=ss(-.158f,-.273f,u)*band(lintel,.127f,.105f,.021f);
        float bar=band(u-.13f*v,-.461f,.013f,.008f);
        float glint=band(lintel,.243f,.005f,.005f)*ss(-.27f,-.43f,u);
        float lamp=band(v-.18f*u,-.215f,.016f,.011f)*ss(-.213f,.112f,u);
        float ledge=ss(.684f,.99f,r);
        float haze=fb(x*8+1.17f,y*9);
        float oil=ss(.48f,.76f,haze)*ss(.55f,.89f,r);
        float fr=.036f+.65f*quad(1.f-sat(dot(n,eye)))+.022f*edge;
        V sky=V(.64,.851,1.f)*(opening*(3.91f-3.24f*bar)+1.7f*glint);
        sky+=V(1,.694,.31)*(2.72f*lamp+.81f*edge*ss(-.27f,.24f,u));
        if(b.style==3){
            float sidePane=band(v+.34f*u,.164f,.112f,.027f)*ss(-.13f,-.197f,u);
            sky+=V(.493,.719,.826)*(sidePane*(1.13f-.83f*band(u-v*.15f,-.288f,.014f,.01f)));
        }
        sky+=V(.41,.51,.64)*(.22f+.36f*ledge+.41f*oil);
        // A few localised scuffs where the crystal has been wiped. Polishing
        // arcs are very fine, and scatter light only as the transom passes.
        float a=y+.51f*x-.117f*x*x;
        float arc=y-.217f*x-.34f*x*x;
        float score=band(a,-.594f,.0014f,.0016f)*band(x,-.43f,.20f,.104f)
                   +band(a,-.582f,.0009f,.0014f)*band(x,-.36f,.101f,.037f)
                   +band(arc,.524f,.0016f,.0013f)*band(x,.23f,.159f,.083f)
                   +band(x+.34f*y-.05f*y*y,.732f,.0014f,.0019f)*band(y,-.117f,.107f,.064f);
        float scuff=noise(18*x,318*a+21*x*x);
        float graze=ss(.77f,.96f,scuff)*ss(.48f,.77f,haze)*ledge;
        float dirt=noise(x*143.f+47,y*137.f);
        float grit=ss(.913f,.989f,dirt)*(.18f+.82f*ledge)*ss(.09f,.62f,haze);
        c*=V(.993,.995,.978)*(1.f-fr-.082f*oil-.53f*grit);
        return c+sky*fr+V(.96,.88,.714)*((score+.37f*graze)*(.079f+.181f*opening+.061f*ledge)+grit*(.109f+.28f*opening));
    }
    float noise0=fb(p.x*4,p.y*4),streak=noise(p.x*82,p.y*5);
    d.x+=(noise0-.5f)*.023f;
    d.y+=(streak-.5f)*.007f;
    float st=0,drop=0;
    if(present){
        float u=116*p.x,v=p.y*32;
        float k=hsh(floorf(u),812);
        float phase=fract(v+seconds*(.147f+.39f*k)+k*7);
        float dx=fract(u+.066f*noise(u*.27f,v)*.23f)-.5f;
        drop=ss(.20f,.057f,sqrtf(dx*dx+sq((phase-.59f)*2.46f)))*ss(.436f,.759f,hsh(floorf(u),floorf(v+seconds*(.147f+.39f*k)+k*7)));
        st=ss(.073f,.006f,abs(dx))*ss(.644f,.91f,k)*ss(.3f,.8f,phase);
        d.x+=(drop+.51f*st)*.009f;d.y+=drop*.018f;
    }
    V r=reflectedStreet(d,p);
    if(!present&&!insert&&m.b==0&&p.z>.091f){
        // Dry plate glass. The reflected sash, awning, dusty perimeter and
        // old wipe marks all stay on their own side of the movement.
        float u=p.x-8.1f*d.x/d.z,v=p.y-8.1f*d.y/d.z;
        float mullion=band(fract(u*.413f+.071f),.44f,.026f,.018f);
        float sash=band(v+.016f*u,2.777f,.071f,.044f)+band(v-.017f*u,1.041f,.03f,.029f);
        float lintel=ss(2.815f,2.476f,v+.096f*u);
        float dirt=fb(17.f*p.x,14.f*p.y);
        float dx=p.x>1.45f?min(p.x-1.513f,2.12f-p.x):min(.076f-p.x,p.x+2.094f);
        if(p.x<.11f)dx=min(dx,abs(p.x+1.035f));
        float edge=ss(.122f,.005f,min(dx,abs(p.y-.686f))+.046f*(dirt-.5f));
        float old=ss(.578f,.86f,.39f*dirt+.39f*streak+.31f*noise(49.f*p.x,38.f*p.y));
        float arc=abs(sq((p.y-1.001f)*.77f)+sq(p.x+.637f)-.43f);
        float drag=ss(.065f,.0f,arc)*(.57f+.41f*noise(214.f*arc,1.2f*p.y));
        r*=.902f-.46f*mullion-.36f*sash-.206f*lintel;
        r+=V(.051,.069,.08)*(.18f+lintel)*(.92f-.74f*mullion);
        r+=V(.226,.217,.172)*(.27f*old+.41f*edge+.142f*drag);
        c*=1.f-.103f*old-.172f*edge-.029f*drag;
        r=verandah(p,mix(incident,d,.28f),r);
    }
    if(m.b==1&&p.y>.73f&&p.y<1.38f)r+=V(.021,.048,.057);
    V thru=c*V(.904,.946,.919);
    if(present){
        thru*=.858f;
        r+=taxi(p,d)*.682f;
        r+=V(.116,.163,.169)*(drop+.72f*st);
    }
    return thru+r*((insert?.232f:1.f)*m.a*(.57f+.44f*noise0+.21f*streak));
}
V groundGlints(V p,float grit,float wet){
    float u=p.x,v=p.z;
    float u0=u+.264f*(grit-.5f)+.294f*(noise(u*2.1f,v*15.1f)-.5f);
    V gl;
    auto returnLight=[&](float x,float r,V col,float spread){
        float d=u0-x+.192f*v;
        float k=expf(-sq(d/(r*(.71f+1.12f*wet))));
        float a=ss(.853f,.974f,grit*.55f+wet*.72f);
        return col*(k*(.025f+.24f*a)+.046f*expf(-sq(d/spread)));
    };
    gl+=returnLight(-1.62f,.131f,V(.092,.541,.622),.42f);
    gl+=returnLight(-.49f,.17f,V(.122,.467,.531),.43f);
    gl+=returnLight(1.199f,.152f,V(.178,.376,.449),.71f);
    gl+=returnLight(-2.43f,.087f,V(.023,.478,.163),.34f);
    gl+=returnLight(3.1f,.146f,V(.72,.081,.022),.494f);
    gl+=returnLight(-3.788f,.196f,V(.983,.354,.071),.51f);
    float x=(seconds-10.66f)*5.05f;
    gl+=returnLight(x+1.64f,.179f,V(.471,.385,.227),.799f)*.743f;
    gl+=returnLight(x-1.99f,.138f,V(.51,.042,.011),.557f)*.69f;
    return gl*(.67f+.7f*wet)*ss(.13f,.69f,v);
}
V sidewalk(V p,V eye,V col,float grain,int x,int y,Frame&r){
    float f=fb(p.x*3.f,p.z*6.1f),rock=noise(p.x*44,p.z*62);
    float wet=ss(.21f,.629f,.65f*f+.21f*grain+.18f*rock);
    float x0=x*.5f+r.w*(.005f*(rock-.5f)+.008f*(grain-.5f));
    float y0=y*.5f+r.w*.0245f+r.h*((grain-.5f)*.082f+(rock-.5f)*.053f+(f-.49f)*.082f);
    V a=bilerp(r.col,r.w,r.h,x0,y0);
    float high=ss(.73f,.98f,grain);
    float fres=.16f+.58f*quad(1-eye.y);
    float shine=fres*(.073f+.57f*wet+.33f*high);
    return col*(.68f+.29f*wet)+a*V(.79,.94,.94)*shine+groundGlints(p,grain,wet)*.49f;
}
V road(V p,V eye,V c,float grain,int x,int y,Frame&r){
    float a=p.x,b=p.z;
    float crack=noise(a*1.78f,b*1.23f),rock=noise(32*a,27*b),dust=noise(92*a,82*b);
    float pool=fb(a*.56f+.7f,b*.6f)*.67f+.23f*crack+.10f*rock;
    float grit=.42f*rock+.29f*grain+.29f*dust;
    float pavement=ss(.306f,.58f,pool+.04f*dust);
    V al=V(.113,.114,.117)*(.29f+.89f*grit+.28f*crack);
    float wear=fb(5*a,6*b)*.73f+.19f*dust+.08f*rock;
    float scrape=.023f*(dust-.44f)+.018f*(rock-.51f);
    float edge=min(abs(b-2.64f),abs(b-2.81f))-.057f;
    if(abs(a-.07f)<2.37f)edge=min(edge,max(3.122f-b,abs(fract((a+.21f)/.844f)-.275f)*.844f-.232f));
    float track=ss(.417f,.058f,abs(b-3.335f-.09f*noise(a*.57f,82)));
    float chipped=ss(.405f,.33f,wear-.09f*track-.063f*ss(.054f,0.f,abs(edge)));
    float paint=ss(.005f,-.005f,edge+scrape)*(1.f-chipped);
    al=mix(al,V(.735,.448,.047)*(.231f+grit-.074f*track),paint);
    if(!present)return al*V(.557,.487,.318)*(.29f+.71f*ss(.22f,.58f,pool));
    float rip=(fb(9*a,19*b)-.5f)*1.18f+(noise(a*33,b*34+seconds*.37f)-.5f)*.91f;
    float scatter=(1-pavement*.86f)*(.23f+.74f*grit);
    float h=r.h*.14f;
    float u=(x+.5f)*.5f-.5f+h*((grit-.5f)*.49f*scatter+.08f*(rock-.5f)+.043f*rip);
    float v=(y+.5f)*.5f-.5f+h*((grain-.5f)*1.4f*scatter+rip*(scatter+.25f)+.095f*(crack-.5f));
    V refl=bilerp(r.col,r.w,r.h,u,v);
    for(int i=1;i<4;i++){
        float k=h*(.18f+scatter);
        refl+=bilerp(r.col,r.w,r.h,u+(hsh(x,y,i)-.5f)*.24f*k,v+(hsh(x+451,y,i)-.5f)*k)*.61f;
    }
    float f=.063f+.94f*quad(1-abs(eye.y));
    return refl*V(.72f,.86f,.94f)*(.47f*f*(.36f+.23f*grit+.947f*pavement))+al*V(.068,.119,.13)+groundGlints(p,grain,pavement);
}
// Exposure streaks from projected rain trajectories, clipped against the set.
void streak(Frame&f,V a,V b,float width,V glow){
    int w=f.w,h=f.h;
    float length=max(abs(a.x-b.x),abs(a.y-b.y));
    if(length<.35f||max(a.x,b.x)<0||min(a.x,b.x)>w||max(a.y,b.y)<0||min(a.y,b.y)>h)return;
    int r=int(ceilf(width));
    float q=1/(width*width+.001f);
    bool vertical=abs(a.y-b.y)>abs(a.x-b.x);
    if((vertical&&a.y>b.y)||(!vertical&&a.x>b.x))swap(a,b);
    int start=vertical?int(ceilf(a.y)):int(ceilf(a.x));int stop=vertical?int(b.y):int(b.x);
    for(int j=start;j<=stop;j++){
        float k=(j-(vertical?a.y:a.x))/length;
        V p=mix(a,b,k);
        int c=vertical?int(p.x):int(p.y);
        for(int i=c-r;i<=c+r;i++){
            int x=vertical?i:j,y=vertical?j:i;
            if((unsigned)x>=w||(unsigned)y>=h)continue;
            int idx=y*w+x;
            if(f.z[idx]+.01f<p.z)continue;
            float d=i-(vertical?p.x:p.y);
            float v=expf(-q*d*d*1.42f)*(.25f+.75f*ss(0,.22f,k)*ss(1,.69f,k));
            f.col[idx]+=glow*v;
        }
    }
}
void rain(Frame&f,const Lens&l){
    Rnd r(8451);
    float scale=l.w/1200.f;
    for(int i=0;i<16400;i++){
        float z=r(1.38f,10.081f);
        float x=r(-.618f,.618f)*z;
        float d=r(3.68f,7.81f);
        float wind=.349f+.133f*sinf(z*1.83f+seconds*.79f)+r(-.075f,.103f);
        float phase=r()+seconds*d/6.3f;
        float y=4.86f-6.30f*fract(phase);
        V p=l.p+l.f*z+l.r*(x+wind*(seconds-11.f))+Y*(y-l.p.y);
        if(p.y<-.146f||p.z<.472f)continue;
        float coc=sat((4.4f-z)*.27f);
        V a=l.proj(p),b=l.proj(p+(l.r*wind-Y*d)*.021f);
        float width=(r(.271f,.57f)+1.727f*sq(coc))*scale;
        float bright=.0098f+.041f*quad(r())+.066f*ss(.93f,1.f,r());
        float hot=.322f+.81f*ss(4.85f,.42f,p.z);
        V light=V(.618,.881,.977);
        if(p.x>2.54f)light+=V(.728,.062,.016)*ss(5.f,.4f,p.z);
        streak(f,a,b,max(.42f,width),light*(hot*bright/(1+1.64f*coc)));
    }
    for(int i=0;i<1194;i++){
        float z=r(1.43f,4.352f),x=r(-5.1f,5.18f);
        float life=fract(r()+seconds*r(2.7f,5.6f)),h=life*(1-life);
        float y=z>2.322f?-.124f:.012f;
        float amount=r(.016f,.122f);
        V q=V(x,y,z);
        V a=l.proj(q+V(-.046f*life,.084f*h,0)),b=l.proj(q+V(.046f*life,.064f*h,0));
        streak(f,a,b,.517f*scale,V(.541,.829,.89)*(amount*(1-life)));
        if(i%2==0){
            V p=q+V(.035f*life,.142f*h,0);
            streak(f,l.proj(p),l.proj(p+V(.008,.013,0)),.42f*scale,V(.59,.812,.864)*(amount*2));
        }
    }
}

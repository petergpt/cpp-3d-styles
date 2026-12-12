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
    float roof=1.315f-.438f*ss(.683f,1.679f,abs(x+.176f));
    float shell=band(x,0,2.154,.088)*ss(.137f,.213f,y)*ss(roof+.043f,roof-.041f,y);
    float wells=sqrtf(sq(abs(x)-1.319f)+sq(y-.207f));
    float body=shell*ss(.328f,.414f,wells);
    float chrome=band(y+.022f*x,.842f,.021f,.018f);
    float post=band(x-.041f*y,-.17f,.044f,.023f)+band(x+.24f*y,-1.047f,.032f,.023f);
    c+=V(.232,.012,.004)*(body*band(y,.582f,.277f,.067f));
    c+=V(.128,.179,.196)*band(y,roof-.047f,.049f,.028f)*shell;
    c+=V(.047,.098,.122)*shell*band(y,1.044,.169)*(.88f-.76f*post);
    c+=V(.126,.181,.174)*shell*chrome;
    c+=V(.295,.277,.183)*band(x,-.113,.247,.042)*band(y,1.414,.069,.032);
    c+=V(.104,.101,.091)*ss(.166f,.111f,wells);
    c+=V(1.08,.064,.014)*(blob(x+1.993f,y-.697f,.129,.084)+.24f*blob(x+1.919f,y-.70f,.266,.228));
    c+=V(2.032,1.631,.979)*(blob(x-1.989f,y-.633f,.155,.094)+.23f*blob(x-1.867f,y-.631f,.382,.206));
    c+=V(.321,.122,.026)*body*band(y,.591,.011,.026);
    c+=V(.216,.118,.058)*blob(x-2.061f,y-.412f,.413f,.071f);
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
        // Two strips of lit flats and a dark fire escape across the road.
        float a=fract((u+.181f)*.786f),b=fract((v+.237f)*.47f);
        float block=band(u,-1.343f,3.097f,.34f)*ss(.952f,1.223f,v);
        float rail=band(b,.171f,.038f,.016f)+band(a,.613f,.024f,.012f);
        float open=band(a,.392f,.331f,.057f)*band(b,.47f,.283f,.038f);
        shade+=V(.281,.181,.087)*block*open*(.06f+.67f*quad(h));
        shade*=1.f-.294f*rail*block;
    }
    if(abs(i-.43f)<.006f)shade*=.23f;
    return mix(shade,sky,ss(.58f,.76f,c))*(.176f+.85f*noise(.21f*u,.42f*v));
}
// Opposite the new bank, the corners of glass office blocks extend past
// the transom. They are seen in the door, offset a little at its centre join.
V officesAcross(V p,V d){
    float x=2.879f-9.54f*d.x/d.z+(p.x>1.035f?.014f:0.f);
    float y=1.541f-9.54f*d.y/d.z;
    float mist=ss(1.272f,2.396f,y);
    V out=V(.219f,.342f,.403f)*(.638f+.41f*mist+.139f*noise(x*3.7f,y*3.1f));
    auto block=[&](float corner,float width,float side,float roof,float step,int id){
        float q=(x-corner)*(1.f+.047f*(y-1.51f))-.026f*(y-1.41f);
        float v=y+(q<0?.067f:-.174f)*q;
        float mask=ss(-width-.008f,-width+.01f,q)*ss(side+.009f,side-.008f,q)*ss(roof+.009f,roof-.008f,v);
        if(id==171||id==86){
            float plant=band(q,-width*.323f,width*.247f,.004f)*band(v,roof+.018f,.029f,.006f);
            float aerial=band(q,-width*.364f,.0052f,.0048f)*band(v,roof+.074f,.087f,.006f);
            mask=max(mask,max(plant,aerial));
        }
        if(mask<.001f)return;
        float axis=q<0?width:side;
        float cell=q/axis*(q<0?5.f:3.f);
        float floor=(roof-v)/step;
        int col=int(floorf(cell)),row=int(floorf(floor));
        float reveal=ss(.013f,-.007f,q);
        float mullion=band(fract(cell),.5f,.428f,.091f);
        float pane=band(fract(floor),.526f,.318f,.088f)*mullion;
        float beam=band(fract(floor),.852f,.029f,.046f);
        float occupied=ss(.69f,.941f,.673f*hsh(col,row,id)+.522f*hsh(row,id));
        float tint=hsh(col+127,row,5+id);
        V lit=mix(V(.149f,.263f,.306f),V(.39f,.328f,.212f),ss(.718f,.965f,tint));
        V face=mix(V(.009f,.026f,.043f),V(.042f,.102f,.143f),reveal);
        float glass=.53f+.433f*hsh(col,id)+.207f*hsh(row,col+33,id);
        V tower=face*(glass*(.478f+.57f*pane)+beam*.207f);
        tower+=lit*(occupied*pane*(.55f+.382f*reveal));
        bool late=(id==86&&((row==2&&(col==-3||col==-4))||(row==5&&col==1)||(row==8&&col==-2)))
               ||(id==171&&((row==3&&(col==-4||col==-3))||(row==6&&col==-1)));
        if(late)tower+=V(.507,.337,.171)*pane;
        tower+=V(.141,.254,.293)*band(q,-.009f,.0053f,.0061f);
        tower+=V(.097,.165,.203)*band(q,-width+.008f,.006f,.006f);
        tower*=.774f+.213f*ss(1.24f,2.217f,y);
        if(v>roof)tower=V(.018f,.043f,.057f);
        out=mix(out,tower,mask);
    };
    block(.194f,.264f,.121f,1.846f,.081f,376);
    block(1.828f,.358f,.213f,2.201f,.072f,34);
    block(1.313f,.19f,.128f,1.858f,.073f,171);
    block(.679f,.336f,.146f,2.174f,.085f,86);
    return out;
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
    float st=0,drop=0,meniscus=0,rainDust=0,oil=0;
    if(present){
        // A bead is pinned for part of each cycle, accelerates, and leaves
        // a narrowing trail. These live in door space even as the lens moves.
        float u=p.x*38.f;
        int lane=int(floorf(u));
        float k=hsh(lane,812);
        float t=(seconds-8.8f)*(.17f+.481f*k)+k*13.f;
        float travel=floorf(t)+.11f*fract(t)+.89f*ss(.233f,.971f,fract(t));
        float v=p.y*3.33f+travel+4.26f*hsh(lane,55);
        float dy=fract(v+.5f)-.5f;
        float dx=fract(u)-.5f-.17f*(noise(k*14.33f,p.y*8.1f)-.5f)-.29f*(hsh(lane,12)-.5f);
        float available=ss(.393f,.678f,hsh(lane,int(floorf(v+.5f)),17))*(.473f+.521f*k);
        float rad=.057f+.097f*hsh(lane,21);
        float dist=sqrtf(sq(dx)+sq(dy*7.3f));
        drop=ss(rad+.031f,rad*.37f,dist)*available;
        st=ss(.069f,.008f,abs(dx))*ss(.012f,.047f,dy)*ss(.51f,.133f,dy)*available;
        meniscus=ss(.046f,.004f,abs(dist-rad))*available*(.372f+.71f*ss(-.005f,.011f,dy));
        // Static droplets catch the light at the lower, road-facing edge.
        float bx=p.x*54.f,by=p.y*51.f;
        int ix=int(floorf(bx)),iy=int(floorf(by));
        float rx=fract(bx)-.5f-.56f*(hsh(ix,iy,71)-.5f);
        float ry=fract(by)-.5f-.56f*(hsh(ix,iy,73)-.5f);
        float density=ss(.41f,.841f,hsh(ix,iy,141))*(.471f+.53f*ss(1.274f,.136f,p.y));
        float spot=ss(.164f,.032f,sqrtf(rx*rx+sq(ry*.816f)))*density;
        meniscus+=spot*ss(-.018f,.075f,ry);
        drop+=spot;
        d.x+=.019f*(dx*drop*7.f+st*.39f+.58f*spot*rx);
        d.y+=.026f*(dy*drop*68.f+spot*ry*3.4f);
        float edge=min(abs(p.x-1.035f),min(abs(p.x),abs(2.03f-p.x)));
        float film=fb(39.f*p.x,22.f*p.y);
        rainDust=ss(.318f,.053f,p.y)*(.34f+.67f*streak)+ss(.087f,.006f,edge)*ss(.411f,.778f,film);
        float thumb=blob(p.x-.882f,p.y-1.232f,.183f,.244f)+blob(p.x-1.184f,p.y-1.168f,.158f,.292f);
        oil=thumb*(.283f+.58f*film+.24f*noise(p.x*33.f+p.y*2.6f,p.y*146.f));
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
        thru*=.844f-.233f*drop-.061f*st-.093f*rainDust-.058f*oil;
        if(m.b==1&&p.x>0.f&&p.y>1.04f){
            float height=ss(1.04f,1.379f,p.y);
            float amount=height*(.961f-.416f*ss(1.24f,1.52f,p.x))*(1.f-.44f*ss(.21f,.52f,luma(thru)));
            V city=officesAcross(p,mix(incident,d,.116f));
            r=mix(r,city,amount);
            thru*=1.f-(.111f+.206f*ss(.169f,.061f,luma(city)))*amount;
        }
        V traffic=taxi(p,d);
        // Slight offset in the return from the second surface of the glass.
        traffic=traffic*.832f+taxi(p+V(.017f,.004f,0),d)*.115f;
        r+=traffic*(.806f-.109f*oil);
        V catchLight=V(.231,.353,.416)+traffic*.612f;
        r+=catchLight*(.38f*meniscus+.11f*drop+.121f*st);
        r+=V(.084,.109,.111)*(.41f*rainDust+.22f*oil);
        if(m.b==3){
            float border=max(abs(p.x-3.294f)/.45f,abs(p.y-1.322f)/1.192f);
            thru*=1.109f-.188f*ss(.841f,1.f,border)-.079f*streak;
            r+=V(.492f,.183f,.099f)*(.19f*meniscus+.064f*st);
        }else if(p.x< -2.69f&&p.y<1.741f){
            float sweat=ss(1.79f,.395f,p.y)*ss(.31f,.87f,.59f*noise0+.482f*streak);
            thru=mix(thru,V(.102,.154,.147),.198f*sweat);
        }
    }
    float grazing=present?.92f+.26f*ss(.12f,.57f,abs(d.x)):1.f;
    return thru+r*((insert?.232f:1.f)*grazing*m.a*(.57f+.44f*noise0+.21f*streak));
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
    if(seconds>=8.8f)gl+=returnLight(-2.43f,.087f,V(.023,.478,.163),.34f)*(.87f+.13f*cosf((seconds-8.8f)*PI*3.13f));
    else gl+=returnLight(-2.43f,.087f,V(.642,.025,.011),.34f)*.86f;
    gl+=returnLight(3.1f,.146f,V(.72,.081,.022),.494f);
    gl+=returnLight(-3.788f,.196f,V(.983,.354,.071),.51f);
    float x=(seconds-10.63f)*5.05f;
    gl+=returnLight(x+1.907f,.183f,V(.683,.543,.338),.717f)*.871f;
    gl+=returnLight(x-1.99f,.138f,V(.58,.037,.009),.549f)*.76f;
    return gl*(.67f+.7f*wet)*ss(.13f,.69f,v);
}
// World-space impacts drive both the ripples in the reflected scene and the
// brief spray above them. Each patch has an individual phase and repeat time.
struct Impact{
    float x,z,age,period,size;
    Impact(int a,int b,int layer){
        size=layer?.259f:.37f;
        float shift=layer?.432f:0.f;
        x=(a+.5f-shift+.241f*(hsh(a,b,316+layer)-.5f))*size;
        z=(b+.5f-shift+.25f*(hsh(a,b,487+layer)-.5f))*size;
        period=.414f+.432f*hsh(a,b,893+layer);
        age=fract(seconds/period+hsh(a,b,882+layer));
    }
};
inline V rippleSlope(V p){
    V result=0;
    for(int layer=0;layer<2;layer++){
        float scale=layer?.259f:.37f,shift=layer?.432f:0.f;
        Impact q(floorf(p.x/scale+shift),floorf(p.z/scale+shift),layer);
        if(q.age>.85f)continue;
        float dx=p.x-q.x,dz=p.z-q.z;
        float r2=dx*dx+dz*dz;
        if(r2>sq(scale*.387f))continue;
        float r=sqrtf(r2+.000001f);
        float radius=scale*q.age*.392f;
        float distance=(r-radius)/(.0053f+.008f*q.age);
        if(distance>2.6f||distance< -4.8f)continue;
        float envelope=ss(.834f,.136f,q.age)*ss(.014f,.037f,q.age);
        float slope=(distance*expf(-sq(distance))-.42f*(distance+2.13f)*expf(-sq(distance+2.13f)))*envelope;
        result+=V(dx/r,dz/r,.34f)*slope;
    }
    return result;
}
V sidewalk(V p,V eye,V col,float grain,int x,int y,Frame&r){
    float f=fb(p.x*3.f,p.z*6.1f),rock=noise(p.x*44,p.z*62);
    float sand=noise(84.f*p.x+2.64f*f,28.f*p.z);
    grain=.76f*sand+.24f*grain;
    float wet=ss(.278f,.639f,.71f*f+.132f*grain+.176f*rock+.092f*ss(1.68f,2.14f,p.z));
    V wave=wet>.39f&&p.z>.653f?rippleSlope(p)*wet:V(0);
    float broken=.51f+.56f*(1.f-wet);
    float x0=x*.5f+r.w*(.005f*(rock-.5f)+.008f*(grain-.5f)*broken+.019f*wave.x);
    float y0=y*.5f+r.w*.0245f+r.h*((grain-.5f)*.082f*broken+(rock-.5f)*.053f+(f-.49f)*.082f+.101f*wave.y);
    V a=bilerp(r.col,r.w,r.h,x0,y0);
    float high=ss(.681f,.919f,grain);
    float fres=.16f+.58f*quad(1-eye.y);
    float shine=fres*(.068f+.681f*wet+.231f*high);
    float sz=p.z+.0034f,tile=fract(sz*.25f)<.58f?.51f:.44f;
    float mortar=1.f-.134f*ss(.448f,.491f,max(joint((p.x+.0125f)/tile+.5f*(int(floorf(sz/.36f))&1)),joint(sz/.36f)));
    return (col*(.723f+.089f*wet)+a*V(.79,.94,.94)*shine+groundGlints(p+V(.128f*wave.x,0,.119f*wave.y),grain,wet)*.43f)*mortar+V(.118,.183,.201)*abs(wave.z);
}
V road(V p,V eye,V c,float grain,int x,int y,Frame&r){
    float a=p.x,b=p.z;
    float crack=noise(a*1.78f,b*1.23f),rock=noise(32*a,27*b),dust=noise(92*a,82*b);
    if(present)grain=.37f*grain+.63f*noise(a*113.f+crack,b*31.f);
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
    V wave=rippleSlope(p)*(.273f+.727f*pavement);
    float h=r.h*.14f;
    float u=(x+.5f)*.5f-.5f+h*((grit-.5f)*.41f*scatter+.068f*(rock-.5f)+.04f*rip+.30f*wave.x);
    float v=(y+.5f)*.5f-.5f+h*((grain-.5f)*1.19f*scatter+rip*(scatter+.20f)+.095f*(crack-.5f)+1.12f*wave.y);
    V refl=bilerp(r.col,r.w,r.h,u,v);
    for(int i=1;i<4;i++){
        float k=h*(.18f+scatter);
        refl+=bilerp(r.col,r.w,r.h,u+(hsh(x,y,i)-.5f)*.24f*k,v+(hsh(x+451,y,i)-.5f)*k)*.61f;
    }
    float f=.063f+.94f*quad(1-abs(eye.y));
    return refl*V(.72f,.86f,.94f)*(.47f*f*(.36f+.23f*grit+.947f*pavement))+al*V(.068,.119,.13)
          +groundGlints(p+V(.136f*wave.x,0,.407f*wave.y),grain,pavement)+V(.111,.164,.185)*abs(wave.z);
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
V rainLight(V p){
    float side=ss(5.f,.238f,p.z),sign=ss(2.267f,3.246f,p.x);
    float green=blob(p.x+2.119f,p.z-2.191f,.644f,.916f)*ss(.31f,1.794f,p.y);
    float door=blob(p.x-.17f,p.y-1.17f,2.43f,1.423f)*ss(3.59f,.73f,p.z);
    float car=(seconds-10.63f)*5.05f;
    float head=blob(p.x-car-1.992f,p.y-.63f,.627f,.494f)*ss(1.604f,3.83f,p.z);
    float tail=blob(p.x-car+1.98f,p.y-.691f,.425f,.261f)*ss(1.897f,3.582f,p.z);
    V blue=V(.51,.716,.814)*(.551f+.282f*side)+V(.238,.461,.533)*door;
    return blue+V(1.44,.169,.041)*(sign*side)+V(.039,1.305,.453)*green
          +V(1.903,1.526,.841)*head+V(.951,.076,.017)*tail;
}
void rain(Frame&f,const Lens&l){
    float scale=l.w/1200.f;
    const V forward=unit(V(-2.6f,0,-10.03f)),right=unit(cross(forward,Y));
    const V origin(2.889f,0,9.787f);
    // The drops occupy a fixed volume. Culling one can no longer change the
    // trajectory of every following drop when the camera eases to the right.
    for(int i=0;i<31700;i++){
        Rnd r(8451+i*18503);
        float z=r(1.52f,10.271f);
        float diameter=r(),speed=3.67f+3.93f*diameter;
        float phase=r()+seconds*speed/9.31f;
        int fall=int(floorf(phase));
        float y=7.926f-9.31f*fract(phase);
        if(y<-.135f)continue;
        float x=(hsh(i,fall,714)-.5f)*1.846f*z;
        float gust=sinf(1.36f*seconds+.33f*x+.7f*z);
        float wind=.491f+.311f*gust+r(-.091f,.093f);
        V velocity=right*wind-Y*speed+forward*r(-.129f,.231f);
        V p=origin+forward*z+right*(x+wind*(fract(phase)-.5f)*9.31f/speed)+Y*y;
        if(p.z<.591f||p.y<(p.z<2.31f?.011f:-.128f))continue;
        float coc=sat((4.18f-z)*.334f);
        V a=l.proj(p),b=l.proj(p+velocity*.0197f);
        float width=(.215f+.309f*diameter+1.672f*sq(coc))*scale;
        float bright=.013f+.065f*quad(diameter)+.095f*ss(.946f,1.f,r());
        float hot=.326f+.838f*ss(5.61f,.591f,p.z);
        float patch=.733f+.486f*noise(p.x*.714f-seconds*.44f,p.z*.57f);
        streak(f,a,b,max(.41f,width),rainLight(p)*(hot*bright*patch/(1+1.94f*coc)));
    }
    for(int layer=0;layer<2;layer++){
        float size=layer?.259f:.37f;
        for(int ix=-int(5.6f/size);ix<=int(6.16f/size);ix++)
        for(int iz=2;iz<4.28f/size;iz++){
            Impact hit(ix,iz,layer);
            float time=hit.age*hit.period;
            if(time>.132f||hit.z<.73f)continue;
            float y=hit.z>2.312f?-.124f:.005f;
            V q(hit.x,y,hit.z),lit=rainLight(q);
            Rnd rng(8877+ix*33+iz*1021+layer*8111);
            float amount=rng(.041f,.185f);
            // Short parabolic jets just outside the dimple of the impact.
            for(int j=0;j<3;j++){
                V h=rot(X,Y,rng(0,2*PI))*rng(.131f,.471f)+Y*rng(.281f,.732f);
                V drop=q+h*time-Y*(4.905f*time*time);
                if(drop.y<y)continue;
                V v=h-Y*(9.81f*time);
                V tip=drop+v*.014f;tip.y=max(y,tip.y);
                streak(f,l.proj(drop),l.proj(tip),max(.45f,.501f*scale),lit*(amount*(1.f-time/.14f)));
            }
        }
    }
}

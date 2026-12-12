#include "sequence.h"
namespace {
const M divider{V(.33,.355,.294),TILE2}, darkFrame{V(.056,.076,.071),PAINT}, covered{V(.057,.169,.15),DARKTILE};
struct Facade {
    float l,r,z;
    int n,h,seed;
};
const Facade row[]={
    {-39.96,-26.86,-.924,4,8,0},
    {-26.86,-13.46,-.14,4,7,1},
    {-13.46,-6.12,-10.76,2,7,2},
    {-6.12,8.69,.37,4,7,3},
    {8.69,20.37,-1.57,3,7,4},
    {20.37,29.28,-.087,3,6,5},
    {29.28,44.26,-6.46,4,7,6},
    {44.26,65.36,-1.92,5,7,7},
    {-53.96,-39.96,.294,4,7,8}
};
V homes(int seed,int k,int floor){
    int j=int(hsh(seed+7,k,floor)*14.99f);
    V vals[]={V(.004,.008,.012),V(.012,.021,.019),V(.004,.013,.019),V(.019,.019,.011),V(.004,.008,.017),V(.004,.008,.017),V(.012,.029,.028),V(.022,.075,.105),V(.069,.214,.189),V(.06,.223,.24),V(.19,.298,.247),V(.558,.214,.053),V(1.15,.47,.107),V(.461,.63,.484),V(.395,.105,.026)};
    if(seed==0&&floor==0)j=(int[]){1,11,8,1}[k];
    if(seed==0&&floor==1)j=(int[]){8,2,11,13}[k];
    if(seed==1&&floor==0)j=(int[]){11,0,9,13}[k];
    if(seed==1&&floor==1)j=(int[]){1,13,0,11}[k];
    if(seed==3&&floor==0)j=(int[]){9,1,12,8}[k];
    return vals[j]*(.72f+.48f*hsh(seed,floor,k));
}
void apartment(Set&s,Facade f,int k,int level){
    float w=(f.r-f.l)/f.n,l=f.l+w*k,r=l+w,x=l+.5f*w;
    int seed=f.seed*1872+k*137+level*53;Rnd g(2291+seed);
    bool anchor=f.seed==3&&k==2&&level==0;
    bool veranda=anchor||(f.seed==0&&k>0)||(f.seed==1&&k!=0)||(f.seed==3&&k<2&&level!=2)||(f.seed==5&&level%2==0);
    float z=f.z+(veranda?-.76f:.116f),y=3.69f+level*2.93f;
    V col=homes(f.seed,k,level);if(anchor)col=past?V(.048,.045,.026):V(.677,.272,.056);
    bool lit=col.maxc()>.17f;
    bool fine=level<4&&f.seed<5;bool open=anchor||(lit&&g()<.53f);
    M wall{f.seed==1?V(.387,.36,.265):f.seed==3?V(.407,.475,.434):f.seed==4?V(.144,.235,.217):V(.291,.296,.268),f.seed%2?TILE2:TILE};
    M windows{g()<.56f?V(.085,.107,.101):V(.462,.487,.424),PAINT};
    if(anchor){windows=M(V(.037,.132,.094),PAINT);wall=M(V(.562,.489,.322),PLASTER);}
    auto box=[&](float u,float v,float d,float a,float b,float c,M m){s.box({x+u,y+v,z+d},{a,b,c},m);};
    float bottom=veranda?.226f:g(.614f,.915f),top=2.51f;
    box(0,.5f*bottom,-.07f,w,bottom,.31,wall);
    box(0,2.726f,-.07f,w,.423f,.31,wall);
    box(0,bottom,.096,w,.071,.38,divider);
    for(float side:{-1.f,1.f}){
        box(side*(w*.5f-.082f),1.49f,-.413,.171,2.83,.996,wall);
        box(side*(w*.5f-.018f),1.49f,-1.33,.136,2.83,2.72,wall);
        box(side*(w*.5f-.087f),1.49f,.108,.084,2.83,.092,covered);
    }
    box(0,1.47,-2.42,w,2.94,.13,M(col*.75f,PANE,x,y));
    box(0,2.74,-1.24,w,.129,2.59,divider);
    // Each home has its own practical. Preserve the position and colour of
    // the particular hanging light that cues the return to the older street.
    Rnd life(seed+31842);
    if(lit&&fine){
        float length=g(.43,1.35);
        float px=anchor?-.59f:life(-.87f,.79f),py=anchor?1.94f:life(1.58f,2.217f);
        float away=anchor?-.92f:life(-1.76f,-.643f);
        V bulb=col*(anchor?1.39f:life(1.012f,1.498f));
        s.light({x+px,y+py,z+away},bulb*2.1,.69f,3.18f);
        s.light({x+.25f+(anchor?0:px*.231f),y+1.73f,z+.36f},col*(anchor?.95f:life(.56f,1.137f)),.81f,2.82f);
        if(!anchor&&open&&(col.x>col.z||seed%3==1)){
            V lamp{x+px,y+py+.082f,z+away};
            s.line(lamp,{lamp.x,y+2.66f,lamp.z},.0087f,wire);
            s.cyl(lamp, lamp+Y*.118f,.181f,darkFrame,14,.046f);
            s.cyl(lamp-Y*.026f,lamp,.167f,M(bulb*3.13f,GLOW),14);
            s.ell(lamp-Y*.031f,{.049,.072,.049},M(bulb*4.91f,GLOW),10);
        }else box(anchor?-.29f:px,2.347f,anchor?-1.627f:away,length,.052,.163,M(col*3.63f,LAMP));
    }
    int nc=f.seed==4?5:4;float d=(w-.324f)/nc;
    float high=2.093f;
    bool blind=g()<.27f;
    for(int a=0;a<=nc;a++){
        float u=-w*.5f+.162f+a*d;
        box(u,(bottom+top)*.5f,.077,.041,top-bottom,.127,windows);
        if(a==nc)continue;
        float q=u+.5f*d;
        box(q,(high+top)*.5f,-.026,d,top-high,.032,M(col*g(.402,.712),PANE,x,y));
        if(!open||a==0||a==nc-1){
            box(q,(high+bottom)*.5f,-.049,d,high-bottom,.027,M(col*g(.52,.894),blind?BLIND:PANE,x,y));
            if(fine&&g()<.49)box(q,(high+bottom)*.5f,.105,d,.027,.037,windows);
            if(fine&&g()<.37)box(q,high-.145,.157,.096,.022,.035,steel);
        }else if(a==1){
            V o={x+u,y+bottom,z+.017f};
            V v=V(.508f,0,-.875f)*d;float h=high-bottom;
            s.box(o+v*.5+Y*(h*.5f),v,Y*h,X*.02,M(col*.211f,PANE));
            s.box(o+v+Y*(h*.5f),{.059,h,.05},windows);
            for(float j:{0.f,h})s.beam(o+Y*j,o+Y*j+v,.041,.049,windows,Y);
        }
    }
    for(float b:{bottom,high,top})box(0,b,.081,w-.18,.055,.105,windows);
    if(fine&&open&&!anchor){
        shadecloth(s,{l+.185f,y+2.37f,z+.056f},g(.57,1.03),2.01f,col*.666f,seed);
        box(.16,.94,-.957,1.72,.067,.45,wood);
        if((seed%3)==0)person(s,{x+.21f,y,z-.433f},-2.766f,.953f,2,seed, M(V(.102,.081,.072),FABRIC));
        else if(g()<.65f)pot(s,{x+.42f,y+.964f,z-.838f},.32,seed);
        float shelf=life(1.18f,1.52f);
        box(.368f,shelf,-2.107f,1.94f,.037f,.284f,wood);
        int count=life.i(4)+3;
        for(int n=0;n<count;n++){
            float h=life(.094f,.267f),r=life(.038f,.073f);
            V jar{x+life(-.418f,1.18f),y+shelf+.019f,z-2.07f};
            s.cyl(jar,jar+Y*h,r,n%2?lead:jade,7,r*.84f);
            s.cyl(jar+Y*h,jar+Y*(h+.019f),r*.81f,tar,7);
        }
        if(seed%3==1){
            float coverage=life(.263f,.572f);
            shadecloth(s,{x+w*.5f-.195f-w*coverage,y+2.446f,z-.156f},w*coverage,
                       2.11f,col*life(.117f,.372f),seed+112);
        }
    }else if(fine&&lit&&!open&&(seed%4==0||seed%5==2)){
        // Cane slats lowered to different heights cast a scalloped line on
        // one side of the room. Let a little light escape above the cord.
        float width=w*life(.327f,.559f),side=seed%2?-1.f:1.f;
        float start=side*(w*.5f-.172f-.5f*width);
        int n=8+life.i(17);
        M split{col*life(.113f,.49f),SHEER};
        for(int j=0;j<n;j++){
            float bar=high-.068f-.043f*j;
            box(start,bar,.012f,width,.032f,.027f,split);
        }
        box(start,high-.048f-.043f*n,.023f,width,.043f,.038f,wood);
        for(float j:{-.39f,.39f})box(start+j*width,high-.023f*n,.037f,.011f,.046f*n,.018f,wire);
    }
    float fore=f.z+.93f;
    if(veranda){
        s.box({x,y-.076f,f.z-.525f},{w+.009f,.237,3.119},divider);
        s.box({x,y-.131f,fore+.176f},{w+.009f,.082,.135},covered);
        s.box({x,y+1.057f,fore},{w,.067,.081},darkFrame);
        s.box({x,y+.173f,fore},{w,.045,.038},darkFrame);
        s.box({x,y+.801f,fore},{w,.037,.035},darkFrame);
        int n=int(w*6.42f);
        for(int j=0;j<=n;j++){
            float dx=(j+.028f)*w/n;
            s.box({l+dx,y+.602f,fore},{j%5?.022f:.047f,.896,.028},darkFrame);
        }
        s.box({l+.034f,y+1.411f,fore-.146f},{.211,2.91,.341},wall);
        if(!anchor&&fine&&(g()<.39f||seed%4==2)){
            int n=2+g.i(4);float h=g(.31,.58);
            for(int j=0;j<n;j++)pot(s,{l+.426f+.412f*j,y+.057f,fore-.321f},g(.268,h+.12),seed+j);
        }
        if(!anchor&&fine&&seed%5==1){
            washing(s,{x+.31f,y+1.103f,fore+.087f},g(.69f,1.114f),g(.51f,.913f),M(seed%2?V(.55,.47,.38):V(.153,.207,.194),FABRIC),seed,0);
        }
        if(!anchor&&fine&&seed%5==4){
            V anchor{l+.112f,y+2.363f,fore-.322f},end=anchor+X*(w-.252f);
            lampWire(s,anchor,end,.126f,.01,wire,14);
            for(int j=0;j<3;j++){
                float f=.22f+j*.217f;V c=mix(anchor,end,f)-Y*(.504f*f*(1-f));
                washing(s,c,.65,g(.69,1.01),M(g()<.49?V(.583,.533,.469):V(.051,.128,.149),FABRIC),seed+j,j==1?2:1);
            }
        }
    }else{
        s.box({x,y-.044f,f.z-.43f},{w,.21f,2.19f},divider);
        s.box({x,y+bottom-.053f,f.z+.391f},{w-.131f,.092,.63},divider);
        bool bars=(seed%4==2||level==0||f.seed==3);
        if(bars&&fine){
            for(int j=0;j<14;j++)box((j-6.5f)*((w-.413f)/13),1.584,.278,.013,1.591,.023,iron);
            for(float b:{bottom+.32f,1.835f,2.35f})box(0,b,.275,w-.395f,.021,.031,iron);
        }
    }
    if(anchor){
        V a{x,y,fore};
        s.box(a-Y*.089,{w+.019f,.142,.339},cream);
        for(float side:{-1.f,1.f}){
            V b=a+X*(side*(w*.5f-.191f));
            s.box(b+Y*1.42,{.189,2.807,.245},wall);
            s.box(b+Y*2.622,{.282,.118,.369},cream);
            s.box(b+Y*.175,{.295,.23,.311},cream);
        }
        s.box(a+Y*2.541,{w,.082,.152},cream);
        for(int j=-2;j<=2;j++){
            V c=a+Y*2.313+X*(j*.573f);
            s.hoop(c,X,Y,.18,.019,windows,23);
            s.line(c-Y*.201,c+Y*.201,.016,windows);
            s.line(c-X*.19,c+X*.19,.015,windows);
        }
        s.box(a+Y*2.11,{w,.037,.072},windows);
        V q=a+X*1.02+Y*.07-Z*.277;
        pot(s,q,.714f,451,true);
        s.box(a+X*1.034+Y*1.046-Z*.128,{1.12,.073,.361},wood);
        for(int j=0;j<3;j++)pot(s,a+X*(.686f+.31f*j)+Y*1.083-Z*.12,.218f+j*.061f,63+j);
        shadecloth(s,{l+.217f,y+2.388f,z+.107f},.83f,2.169f,past?V(.143,.123,.075):V(.643,.283,.056),seed);
        V lamp{x+.173f,y+2.025f,z-.358f};
        s.line(lamp,lamp+Y*.643,.009,wire);
        s.cyl(lamp-Y*.068,lamp+Y*.072,.213,windows,20,.035f);
        s.ell(lamp-Y*.082,{.058,.105,.058},past?white:M(V(3.411,1.293,.182),GLOW),12);
        if(!past)s.light(lamp-Y*.132,V(.765,.266,.048),.273,2.037);
        else washingLine(s,a+V(.035f,2.027f,.734f),3.06f,1205,3);
    }
    if(!anchor&&g()<(veranda?.47f:.91f)){
        V a={(k%2==1?r-.625f:l+.82f),y+(veranda?2.168f:.441f),veranda?f.z+.44f:f.z+.549f};
        if(fine)compressor(s,a,g(.726,.961),seed);
        else s.box(a,{.83,.546,.42},M(V(.387,.393,.342),AC,37));
    }
    if(fine&&(level+k)%3==0){
        V v{r-.099f,y+2.61f,fore-.035f};
        s.cable(v,v-X*1.85-Y*g(.55,1.31),v-X*(w-.23),.015f,wire,14);
        s.cable(v,v-X*.329-Y*1.247,v-X*.46f-Z*.633,.018,lead,11);
    }
}
void side(Set&s,Facade f,bool right){
    float x=right?f.r:f.l,k=right?1:-1;
    s.box({x,10.79f,f.z-7.33f},{.22,21.65,14.8},divider);
    for(int i=0;i<6;i++){
        float y=3.69f+2.93f*i;
        Rnd g(int(x*31)+79*i);
        for(int j=0;j<4;j++){
            float z=f.z-1.982f-3.26f*j;
            V p{x+k*.135f,y+1.52f,z};
            V col=homes(f.seed,i%3,j);
            s.surf(p,Z*.94,Y*.757,M(col*.56f,PANE));
            for(int b=-1;b<=1;b++)s.box(p+Z*(b*.472f)+X*(k*.024f),{.068,1.502,.041},darkFrame);
            s.box(p-Y*.77+X*(k*.12),{.396,.089,2.15},divider);
            if(g()<.48)s.box(p-Y*1.153+X*(k*.243),{.452,.502,.727},M(V(.27,.26,.24),AC,42));
        }
    }
}
void highrise(Set&s,float x,float z,float width,int rows,int seed,bool near){
    Rnd r(seed+63);
    float high=rows*3.04f,inc=width/int(width/r(2.32,3.61)),k=inc*.352f;
    M wall{r()<.31f?V(.081,.143,.151):V(.164,.184,.177),RENDER};
    s.box({x,high*.5f,z-5.36f},{width,high,10.53},wall);
    const V lamps[]={V(.146,.345,.358),V(.529,.243,.064),V(.586,.711,.568),V(.232,.541,.602),V(.344,.333,.235),V(.154,.237,.203)};
    for(int j=0;j<rows;j++){
        float y=1.53f+3.04f*j;
        if(near)s.box({x,y-1.42f,z},{width+.063f,.166,.452},wall);
        for(int i=0;i<int(width/inc+.5f);i++){
            V c{x-width*.5f+inc*(i+.5f),y,z+.036f};
            V light=lamps[r.i(6)]*(r()<.435f?r(.13,1.18):r(.003,.035));
            s.surf(c,X*k,Y*.74,M(light,DISTANT,c.x,c.y));
            if(near){
                s.box(c+Z*.074,{.064,1.52,.086},iron);
                s.box(c+Y*.373+Z*.065,{inc*.74f,.045,.084},iron);
                s.box(c-Y*.816+Z*.13,{inc*.811f,.128,.49},divider);
                if(r()<.53)s.box(c-Y*1.127+Z*.212,{.759,.418,.371},M(V(.238,.279,.247),AC,29));
            }
        }
    }
    for(int i=0;i<=width/inc;i++)s.box({x-width*.5f+inc*i,high*.5f,z},{.136,high,.693},wall);
    s.box({x,high+.93f,z-2.14f},{width*.61f,2.25,4.18},wall);
}
}
void sameWindow(Set&s){apartment(s,row[3],2,0);}
void towers(Set&s){
    for(int i=-3;i<=8;i++)highrise(s,i*16.86f,-46.5f+6.8f*hsh(i,77),16.32f,16,i*123+86,false);
    for(int i=-2;i<=5;i++)highrise(s,i*18.2f-5,-21.52f-9*hsh(i,5),16.63f,11,i*285+16,true);
    highrise(s,3.27f,-16.627f,11.22f,10,316,true);
    highrise(s,-9.163f,-23.251f,10.963f,12,91,true);
}
void doubleSign(Set&s,V O,float w,float h,int seed,const char* str,const char* english,V col,int type){
    Rnd r(seed*17+937);
    V casing=type==1?V(.204,.176,.105):type==2?V(.25,.047,.016):V(.067,.096,.087);
    M enamel{casing,PAINT};float T=.305f;
    s.bevel(O,{T,h,w},.031,enamel);
    for(int side:{-1,1}){
        s.box(O+Z*(w*.497f*side),{T+.076f,h+.038f,.067},darkFrame);
        s.box(O+Y*(h*.498f*side),{T+.06f,.073,w+.055f},darkFrame);
        s.box(O+Z*(w*.472f*side),{T+.093f,h-.038f,.027},lead);
    }
    auto mounting=[&](float y){
        // The sign is retained when the storefront is refitted. Carry the
        // bracket through the old building line to the steel mullion.
        if(seed==4)return -.319f;
        if(seed==7)return -2.219f;
        if(seed==14)return -.871f;
        if(seed==11||seed==17)return y>6.66f?-1.724f:-.831f;
        return -.26f;
    };
    for(int j=0;j<=3;j++){
        V a=O+Y*((j/3.f-.5f)*(h-.369f));
        s.box(a,{.394,.066,w+.024f},darkFrame);
        V heel{a.x,a.y,mounting(a.y)};
        s.beam(a-Z*(w*.459f),heel,.078,.087,iron,X);
        s.box(heel,{.184,.236,.266},iron);
        if(j<3){
            V gusset{a.x,a.y+.682f,mounting(a.y+.682f)};
            s.beam(a-Z*(w*.56f),gusset,.061,.063,iron,X);
            s.box(gusset,{.142,.166,.237},iron);
        }
        for(int i=-1;i<=1;i++)s.box(a+Z*(.5f*w+.039f)+Y*(i*.133f),{.084,.034,.033},brass);
    }
    for(int side:{-1,1}){
        V U=Z*float(-side),c=O+X*(side*(T*.5f+.048f));
        float foot=english[0]?.588f:.041f;
        bool litbox=type==1;
        V base=litbox?V(.767f,1.147f,1.003f):V(.064f,.046f,.031f);
        V tube=litbox?V(.024f,.107f,.081f):col;
        V area=c+Y*(foot*.5f);
        sign(s,area,U*(w*.821f),-Y*(h-.56f-foot),str,base,tube,litbox?0:2,litbox);
        if(foot>.1f)text3(s,english,c-U*(w*.373f)-Y*(h*.5f-.586f),U*(w*.746f),-Y*.296,.042f,M(litbox?V(.211,.593,.388):V(1.29f,2.33f,2.33f),GLOW),.56f);
        for(float j:{-1.f,1.f}){
            V start=c+U*(w*.431f*j)-Y*(h*.5f-.146f);
            s.line(start,start+Y*(h-.296f),.016,M(col*(litbox?.094f:.516f),GLOW),6);
            s.line(c+Y*((h*.5f-.169f)*j)-U*(w*.431f),c+Y*((h*.5f-.169f)*j)+U*(w*.431f),.013,M(col*.375f,GLOW),6);
        }
    }
    for(int i=0;i<3;i++){
        V p=O+Y*((i-1)*h*.294f);
        V c=type==1?V(.169,.689,.527):col*.098f;
        s.light(p-X*.495,c,.77,3.95);s.light(p+X*.51,c*.81,.81,3.74);
    }
    V a=O+Y*(h*.51f)+Z*(w*.44f);
    s.line(a,{a.x,a.y+1.246f,mounting(a.y+1.246f)},.016,iron);
    s.cable(a-Z*.44,a-X*.319-Y*.79-Z*1.243,{a.x-.25f,a.y+.356f,mounting(a.y+.356f)},.019,wire,14);
}
void shopScreen(Set&s,V p,float w,float h,int id,bool bright){
    Rnd g(id+3191);int n=max(2,int(w/1.32f));
    V col=id%3==1?V(.819,.385,.107):id%3==0?V(.279,.578,.542):V(.638,.688,.415);
    s.box(p-Z*3.587f+Y*(h*.47f),{w,h,.253},M(col*.46f,PANE));
    s.box(p-Z*1.646f+Y*.065f,{w,.135,3.49},M(V(.471,.427,.324),TILE2));
    s.box(p-Z*1.41f+Y*h,{w,.15,4.293},divider);
    for(float j:{-1.f,1.f})s.box(p+X*(w*.5f*j)+Y*(h*.5f)-Z*1.72,{.22,h,3.61},M(V(.42,.416,.357),TILE2));
    for(int j=0;j<=n;j++){
        float x=-w*.5f+j*w/n;
        V v=p+X*x;
        s.box(v+Y*(h*.5f),{.058,h,.073},darkFrame);
        if(j==n)continue;
        v+=X*(w/(2*n));
        s.box(v+Y*(h-.216f),{w/n-.056f,.357,.063},M(col*.36f,PANE));
        if(j!=n/2&&id!=74&&id!=211){
            s.box(v+Y*.412,{w/n-.048f,.677,.623},M(g()<.42f?V(.132,.22,.174):V(.35,.068,.022),TILE2));
            s.box(v+Y*.788+Z*.061,{w/n,.062,.866},steel);
            for(float b:{.855f,1.24f,1.67f}){
                s.box(v+Y*b-Z*.388,{w/n,.042,.574},lead);
                for(int k=0;k<6;k++){
                    V Q=v-Z*g(.178,.463)+Y*(b+.116f)+X*((k-2.55f)*w/n*.142f);
                    V paint[]={V(.61,.121,.026),V(.757,.62,.389),V(.073,.251,.164),V(.817,.437,.122),V(.156,.101,.034)};
                    float H=g(.122,.297f);
                    s.cyl(Q-Y*.089,Q+Y*(H-.089f),g(.044,.072),M(paint[g.i(5)],ENAMEL),7);
                    s.cyl(Q+Y*(H-.089f),Q+Y*(H-.051f),.046,white,7);
                }
            }
        }
        V a=v+Y*(h-.249f)-Z*1.66;
        s.box(a,{w/n*.77f,.057,.118},M(col*5.14f,GLOW));
        s.light(a-Y*.13,col*1.847f,.67,3.63f);
        if(j%2==0)s.light(v+Y*1.511+Z*.04,col*1.208f,.624,3.4f);
    }
    furnish(s,p,w,id);
    s.box(p+Y*(h-.394f),{w,.051,.072},darkFrame);
    if(bright){
        V a=p+Y*(h-.21f)+Z*.646;
        s.box(a,{w,.085,1.32},lead);
        s.box(a-Y*.118+Z*.47,{w*.88f,.042,.084},M(col*2.31f,GLOW));
    }
}
void trade(Set&s,float l,float r,float z,int seed,int kind){
    Rnd g(seed*79+887);
    float w=r-l,x=(l+r)*.5f;
    V p{x,0,z};
    const char* names[]={"和記五金","明珠冰室","南華行","德安大藥房","萬昌押","新都茶餐廳","永興電器","金星旅館","廣發辦館","美心餅家","南洋茶莊","福成藥行"};
    const char* english[]={"WO KEE","PEARL CAFE","NAM WAH","TAK ON","MAN CHEONG","SUN TO","WING HING","GOLD STAR","KWONG FAT","CAKES","NANYANG","FUK SHING"};
    const V sides[]={V(.091,.204,.167),V(.577,.058,.016),V(.107,.186,.184),V(.017,.226,.149),V(.328,.046,.019),V(.62,.193,.044),V(.087,.182,.224),V(.484,.156,.033),V(.18,.153,.086),V(.503,.128,.041),V(.013,.128,.122),V(.291,.087,.045)};
    V enamel=sides[kind],ink=kind==4?V(.66,.39,.109):V(1.954,.834,.234);
    bool light=(kind==1||kind==3||kind==6||kind==9);
    V lamp=kind==1?V(2.91f,2.341f,1.45f):kind==6?V(.316f,.781f,1.116f):V(1.225f,1.971f,1.626f);
    if(kind==3)lamp=V(.019,.122,.092);V base=light?lamp:enamel;
    if(light)ink=kind==1?V(.365f,.023f,.007f):kind==3?V(.796f,1.12f,.857f):V(.13,.057,.019);
    if(kind==4||kind==0||kind==8){
        s.box(p+Y*1.349-Z*.108,{w-.118f,2.8,.231},M(V(.147,.176,.154),RIB));
        for(int n=0;n<7;n++){
            V a=p+X*g(-w*.41f,w*.41f)+Y*g(.414,1.893)+Z*(.021f+n*.002f);
            s.surf(a,X*g(.071,.19),Y*g(.116,.253),M(g()<.5f?V(.486,.389,.265):V(.495,.072,.011),POSTER));
        }
    }else shopScreen(s,p,w,2.718,seed,light);
    for(float u:{-1.f,1.f}){
        s.box(p+X*(u*(w*.5f-.059f))+Y*1.8,{.202,3.62,.751},divider);
        s.box(p+X*(u*(w*.5f-.059f))+Y*1.31+Z*.382,{.177,2.622,.055},covered);
    }
    V c=p+Y*3.104+Z*.877;
    s.box(c,{w,.944,1.812},M(enamel,SIGN));
    V face=c+Z*.922;
    s.surf(face,X*(w*.492f),Y*.412,M(base,light?LIGHTBOX:SIGN,.41,face.y));
    sign(s,face+Z*.009-X*(w*.115f),X*(w*.65f),-Y*.765f,names[kind],base,ink,kind==4?1:0,light);
    text3(s,english[kind],face+X*(w*.227f)+Y*.128+Z*.034,X*(w*.235f),-Y*.237,.036,M(light?ink:V(1.21,.644,.179),light?SIGN:GLOW),.41f);
    for(float k:{-1.f,1.f}){
        s.box(face+Y*(k*.435f),{w-.05f,.037,.093},lead);
        s.box(face+X*(k*w*.489f),{.064,.86,.082},lead);
    }
    if(light)s.light(face+Y*.099+Z*.261,lamp*.998f,.79f,4.71f);
    if(!light||kind==9){
        float d=g(.97,1.77),h=g(.277,.49);
        V a=p+Y*2.634+Z*.461;
        s.grid([=](float u,float v){return a+X*((u-.5f)*(w-.113f))+Z*(d*v)-Y*(h*v+.048f*sinf(PI*u)+.018f*sinf(54*u+3*v));},36,4,M(enamel,SHADE));
        s.box(a+Z*d-Y*(h+.118f),{w-.107f,.22,.023},M(enamel,SHADE));
        for(float q:{-.477f,.477f})s.line(a+X*(w*q)+Z*d-Y*h,a+X*(w*q)-Y*.83,.021,steel);
    }
}
// This two-bay cornice, its central roundel and the ringed balcony beneath
// it occupy the same survey points on both sides of the tram wipe.
void survivingCornice(Set&s){
    constexpr float a=1.285f,b=8.69f,w=b-a,x=(a+b)*.5f,y=6.709f,z=1.587f;
    M lime{past?V(.624,.543,.368):V(.448,.411,.307),PLASTER,past?.61f:.88f,y+.46f};
    M cap{past?V(.69,.635,.491):V(.51,.47,.362),PLASTER,past?.52f:.741f,y+.51f};
    M glazed{past?V(.041,.186,.139):V(.028,.103,.081),PAINT};
    V c{x,y,z};
    s.box(c-Z*3.466f,{w+.047f,.274,7.116},lime);
    s.box(c+Y*.194f,{w,.46,.227},lime);
    s.box(c+Y*.452f,{w+.147f,.082,.379},cap);
    s.box(c+Y*.029f+Z*.096f,{w+.089f,.106,.352},cap);
    s.box(c+Y*.388f+Z*.098f,{w+.036f,.036,.132},lime);
    s.box(c-Y*.051f+Z*.128f,{w,.043,.242},glazed);
    s.box(c+Y*.329f+Z*.132f,{w-.112f,.051,.045},glazed);
    for(float side:{-1.f,1.f}){
        V pillar=c+X*(side*(w*.5f-.191f));
        s.box(pillar+Y*.372f,{.351,.813,.321},lime);
        s.box(pillar+Y*.768f,{.436,.092,.426},cap);
        s.box(pillar+Y*.846f,{.312,.104,.312},lime);
        s.box(pillar-Z*2.516f+Y*.231f,{.177,.512,5.05},lime);
        for(int k=0;k<2;k++){
            V q=c+X*(side*(1.147f-.432f*k))+Y*(.562f+.167f*k);
            s.box(q,{.593f,.32f+.16f*k,.233f},lime);
            s.box(q+Y*(.16f+.08f*k),{.626,.071,.334},cap);
        }
    }
    s.box(c+Y*.649f,{1.271,.927,.291},lime);
    s.cyl(c+Y*.926f-Z*.143f,c+Y*.926f+Z*.142f,.623f,lime,37);
    s.hoop(c+Y*.926f+Z*.147f,X,Y,.573f,.051f,cap,41,6);
    s.cyl(c+Y*.927f+Z*.146f,c+Y*.927f+Z*.176f,.406f,glazed,37);
    s.hoop(c+Y*.927f+Z*.181f,X,Y,.319f,.024f,cream,33,5);
    for(int k=0;k<8;k++){
        V a=c+Y*.927f+Z*.184f,axis=rot(X,Z,k*PI*.25f);
        s.line(a+axis*.11f,a+axis*.31f,.019f,cream,5);
    }
    s.ell(c+Y*.927f+Z*.184f,{.126,.126,.028},cream,15);
    for(int j=0;j<20;j++){
        V p=c+X*((j-9.5f)*.341f)-Y*.092f+Z*.147f;
        s.box(p,{.121f,.134f+.031f*hsh(j,731),.187f},lime);
        s.box(p-Y*.053f-Z*.096f,{.143,.111,.146},cap);
    }
    // Low parapet return and sealed drip flashings above the bay window.
    s.box(c-Y*.163f-Z*.462f,{w-.072f,.119f,1.339f},lime);
    for(int j=0;j<8;j++){
        float u=(j-3.5f)*w/8.f;
        V slab=c+X*u+Y*.502f-Z*.047f;
        s.box(slab,{w/8.f-.012f,.041,.368},cap);
    }
    if(!past){
        // Unsympathetic later plumbing and a discrete shopfront uplight.
        compressor(s,c+X*2.224f+Y*.694f-Z*.812f,.88f,3471);
        s.cable(c+X*2.39f+Y*.699f-Z*.832f,c+X*3.57f+Y*.297f+Z*.659f,
                c+X*3.444f-Y*.281f+Z*.202f,.019f,lead,13);
        s.light(c+Z*.767f+X*.423f+Y*.178f,V(1.127,.493,.147),.632f,3.27f);
        s.light(c+Z*.691f-X*2.271f-Y*.451f,V(.184,.466,.447),.429f,2.76f);
    }
}
namespace {
void officeFloor(Set&s,float left,float width,float face,float level,float height,int kind,int row,int seed){
    // A whole room sits behind the curtain wall. Keep furniture away from
    // the street side so its parallax is distinct from that of the fins.
    auto mat=[&](V c,bool lit=false){return M(c,CURTAINWALL,face,lit?-2.f:-1.f);};
    V O{left,level,face};
    Rnd g(321569u+seed*152u+row*39u);
    float depth=2.66f;
    V pale{.198,.279,.284},dark{.015,.027,.029},felt{.026,.051,.056};
    V light=row%3==0?V(.673,1.02,1.053):V(.817,.917,.803);
    V centre=O+X*(width*.5f)-Z*(depth*.5f);
    s.box(centre+Y*.072f,{width,.137f,depth},mat(felt));
    s.box(centre+Y*(height-.099f),{width,.168f,depth},mat(pale*.677f));
    for(float k:{.163f,.427f,.726f}){
        V shade=O+X*(width*k)+Y*(height-.277f)-Z*g(.537f,1.89f);
        float len=min(1.471f,width*.227f);
        s.box(shade,{len,.117,.187},mat(pale));
        s.box(shade-Y*.051f,{len-.052f,.053f,.195f},mat(light*g(.76f,1.51f),true));
    }
    int bays=max(3,int(width/1.931f));
    for(int i=0;i<bays;i++){
        float dx=(i+.5f)*width/bays;
        V desk=O+X*dx-Z*g(.816f,1.187f);
        if(i>0&&((i+seed+row)%4==0||i==2)){
            V wall=O+X*(dx-width/(2*bays))-Z*1.61f;
            s.box(wall+Y*(height*.5f),{.127f,height-.144f,2.09f},mat(pale*.51f));
            s.box(wall+Y*.923f+Z*1.051f,{.188f,1.639f,.086f},mat(felt));
        }
        if((row+2*i+kind)%4==3){
            V shelf=desk-Z*.829f;
            for(int n=0;n<4;n++){
                V plank=shelf+Y*(.436f+.409f*n);
                s.box(plank,{1.549,.047,.419},mat(dark));
                int count=g.i(7)+4;float h=g(.231f,.32f);
                for(int k=0;k<count;k++){
                    V file=plank+X*(-.599f+.084f*k)+Y*(h*.5f+.025f);
                    s.box(file,{.077f,h*g(.933f,1.032f),.254f},mat(k%4?felt*g(.51f,1.341f):pale*.77f));
                    s.box(file+Y*.053f+Z*.131f,{.047,.081,.014},mat(pale));
                }
            }
            for(float side:{-1.f,1.f})s.box(shelf+X*(side*.791f)+Y*.984f,{.071,1.867,.381},mat(dark));
        }else{
            s.box(desk+Y*.864f,{1.647,.071,.789},mat(pale*.41f));
            for(float dir:{-1.f,1.f})s.box(desk+X*(dir*.692f)+Y*.478f,{.069,.751,.496},mat(dark));
            V pc=desk+X*g(-.37f,.179f)+Y*1.217f;
            V along=rot(X,Y,g(-.313f,.411f)),front=cross(along,Y);
            s.box(pc,along*.572f,Y*.373f,front*.073f,mat(dark));
            s.box(pc-Y*.189f,{.051,.342,.086},mat(felt*.67f));
            s.box(pc-Y*.304f,{.297,.053,.168},mat(dark));
            if((i+row)%3==1)s.box(pc+front*.038f,along*.543f,Y*.342f,front*.009f,mat(V(.046,.157,.193),true));
            V seat=desk-Z*.756f+X*.179f;
            s.box(seat+Y*.951f-Z*.179f,{.471,.527,.113},mat(felt));
            s.box(seat+Y*.593f,{.493,.114,.496},mat(dark));
            if(i==1&&kind==0&&row<2){
                size_t mark=s.ts.size();
                person(s,seat-X*.065f-Y*.022f,row?-.43f:.231f,.94f,1,394+row,M(V(.104,.13,.14),FABRIC));
                for(size_t t=mark;t<s.ts.size();t++){
                    M &m=s.ts[t].m;
                    m=mat(m.k==FLESH?V(.149,.087,.064):m.k==HAIR?V(.011,.011,.014):V(.042,.076,.083));
                }
            }
            if((i+row)%2==0){
                V files=desk+X*.493f+Y*.918f;
                for(int k=0;k<4;k++)s.box(files+Y*(k*.033f)+X*g(-.043f,.039f),{.246,.029,.337},mat(k==2?dark:pale*.61f));
            }
        }
        if((i+2*row+kind)%3==0){
            V planter=O+X*(dx+.573f)-Z*.362f+Y*.456f;
            s.cyl(planter,planter+Y*.392f,.149f,mat(felt),7,.234f);
            for(int j=0;j<13;j++){
                V stem=planter+Y*.39f,b=stem+Y*g(.226f,1.083f)+X*g(-.312f,.404f)+Z*g(-.151f,.097f);
                s.line(stem,b,.013f,mat(dark),4);
                s.oval(b,unit(b-stem)*.137f,X*.063f,Z*.059f,mat(V(.023,.074,.058)),7);
            }
        }
    }
    // Roller shades stop at different heights over the glazing.
    float step=width/max(3,int(width/1.373f+.49f));
    for(int i=0;i<int(width/step+.3f);i++){
        if(hsh(seed,i,row)<.457f)continue;
        float drop=.228f+.829f*hsh(i,seed,row+176);
        V q=O+X*((i+.5f)*step)+Y*(height-.091f-drop*.5f)-Z*.163f;
        s.box(q,{step-.063f,drop,.031f},mat(mix(felt,pale,g(.318f,.927f))));
        s.box(q-Y*(drop*.5f),{step-.043f,.046f,.043f},mat(felt));
    }
}
// Recessed glazing, projecting aluminium blades, floor plates and lit
// office bays continue around the corners. No part of the skyline follows
// the camera or a screen-space mask.
void office(Set&s,float left,float right,float face,float depth,float base,int rows,int kind){
    float w=right-left,cx=.5f*(left+right),riser=kind==3?3.04f:kind==2?3.327f:3.652f;
    int seed=int(left*83+face*49)+kind*627;
    M aluminium{kind%2?V(.138,.165,.183):V(.347,.405,.413),METAL};
    M fascia{kind==2?V(.073,.101,.127):V(.103,.156,.176),PAINT};
    M mullion{V(.026,.056,.069),METAL};
    float height=rows*riser;
    bool near=kind<2;
    float setback=near?2.729f:.0f;
    s.box({cx,base+.5f*height,face-.5f*(depth+setback)},
          {w-.25f,height,depth-setback-.311f},fascia);
    V cells[]={V(.157,.342,.417),V(.322,.469,.479),V(.52,.652,.61),
               V(.267,.482,.653),V(.431,.373,.229),V(.781,.461,.186)};
    auto elevation=[&](V O,V u,V n,float span,int side){
        int count=max(3,int(span/(kind==3?1.074f:1.373f)+.49f));
        float step=span/count;
        auto block=[&](V c,float a,float b,float d,M m){s.box(c,u*a,Y*b,n*d,m);};
        for(int j=0;j<rows;j++){
            V start=O+Y*(j*riser);
            V mid=start+u*(.5f*span);
            float deck=kind==3?.301f:kind==1?.474f:.608f;
            bool interior=near&&side==0&&(j==0||j==1||(kind==0&&j==2));
            if(interior)officeFloor(s,left,w,face,base+j*riser,riser,kind,j,seed);
            float shift=hsh(j,seed,side);
            float daylight=shift<.18f?.27f:shift>.76f?.81f:.512f;
            int palette=int(4.65f*hsh(seed,721,j));
            // Above the camera's sightline the shaded bands remain real
            // geometry, with a lighter mullion treatment in deep distance.
            bool fine=base+j*riser<27.f&&face>-19.1f;
            block(mid+Y*(deck*.5f),span+.088f,deck,.157f,fascia);
            if(fine){
                block(mid+n*.084f+Y*(deck-.064f),span+.139f,.074f,.176f,aluminium);
                block(mid+n*.074f+Y*.073f,span+.156f,.086f,.284f,mullion);
                if((kind==1||kind==3)&&shift>.27f)
                    block(mid+n*.132f+Y*.153f,span-.037f,.029f,.033f,M(V(.214,.459,.568)*(.47f+shift),LAMP));
            }
            for(int k=0;k<count;k++){
                V centre=start+u*((k+.5f)*step)+Y*((riser+deck)*.5f);
                float group=hsh(seed+j*29,k/3,side);
                float occupied=.673f*group+.244f*hsh(j,k,seed)+.084f*shift;
                V light=V(.011,.027,.038)*(.331f+group);
                if(occupied<daylight){
                    if(group<.164f)light=cells[(palette+1)%6]*.92f;
                    else light=cells[palette]*(.263f+.588f*hsh(j,k/2,side+seed));
                    light*=.73f+.366f*hsh(seed+j,k,17);
                }
                M glass{light,CURTAINWALL,side==0?centre.x:centre.z,centre.y};
                s.surf(centre-n*(interior?2.619f:0),u*(step*.502f),Y*((riser-deck)*.504f),glass);
                if(!fine)continue;
                block(centre-u*(step*.5f)+n*.047f,.047f,riser-deck+.032f,.148f,mullion);
                if(kind==0||kind==2){
                    float projected=(k%3==0?.327f:.135f);
                    block(centre-u*(step*.5f)+n*(projected*.5f),k%3==0?.095f:.044f,
                          riser-(k%3==0?0:deck),projected,aluminium);
                }
                if(!interior&&k%3==1&&occupied<daylight&&j<4){
                    V tube=centre+Y*((riser-deck)*.343f)+n*.016f;
                    block(tube,step*.801f,.036f,.032f,M(light*2.93f,LAMP));
                }
                if((j+seed)%5==0&&k%4!=0){
                    for(int h=0;h<4;h++)block(centre+Y*(.279f+h*.143f)+n*.048f,step-.063f,.077f,.083f,aluminium);
                }
            }
            if(fine&&kind==2&&j%2==0){
                for(int k=0;k<count-1;k+=4){
                    V a=start+u*(step*k)+n*.243f,b=a+u*(step*min(4,count-k));
                    s.beam(a,b+Y*(2*riser),.184f,.141f,aluminium,n);
                    s.beam(b,a+Y*(2*riser),.184f,.141f,aluminium,n);
                }
            }
        }
        for(float end:{0.f,span})block(O+u*end+Y*(height*.5f)+n*.049f,.139f,height,.207f,aluminium);
    };
    elevation({left,base,face},X,Z,w,0);
    elevation({left,base,face-depth},Z,-X,depth,1);
    elevation({right,base,face-depth},Z,X,depth,2);
    s.box({cx,base+.088f,face+.093f},{w+.094f,.212,.439},aluminium);
    s.box({cx,base+.009f,face+.241f},{w-.312f,.058,.071},M(V(.256,.51,.583),LAMP));
}
void walkway(Set&s){
    // Enclosed pedestrian link above the side street. The upper and lower
    // skins leave glimpses into the lit landing behind the truss.
    float left=-13.64f,right=-5.971f,z=-3.79f,y=8.026f,w=right-left;
    M steelBlue{V(.264,.332,.356),METAL};
    V O{left,y,z};
    for(float h:{0.f,2.661f}){
        s.box(O+X*(w*.5f)+Y*h-Z*1.19f,{w+.24f,.267,2.79},steelBlue);
        s.box(O+X*(w*.5f)+Y*(h+.106f)+Z*.223f,{w+.214f,.041,.062},M(V(.39,.707,.752),LAMP));
    }
    s.box(O+X*(w*.5f)+Y*1.36f-Z*2.251f,{w,2.598,.087},M(V(.149,.299,.338),WINDOW));
    for(float h:{.267f,1.091f,1.19f,2.553f})s.box(O+X*(w*.5f)+Y*h,{w,.058,.062},steelBlue);
    for(int i=0;i<=8;i++){
        V p=O+X*(w*i/8.f);
        s.box(p+Y*1.349f,{.051,2.611,.079},steelBlue);
        if(i%2==0&&i<8){
            V offset=X*(w*.25f);
            s.beam(p+Y*(i%4?.11f:2.611f),p+offset+Y*(i%4?2.611f:.11f),.143f,.17f,steelBlue);
            s.box(p+offset*.5f+Y*2.437f-Z*.74f,{1.41,.054,.194},M(V(.77,1.334,1.319),LAMP));
        }
    }
    for(int i=0;i<23;i++)s.box(O+X*((i+.5f)*w/23)+Y*.687f+Z*.035f,{.019,.847,.023},steelBlue);
}
}
void streetScene(Set&s){
    towers(s);taxi(s);
    office(s,-15.763f,-6.22f,-13.776f,8.488f,.11f,12,2);
    office(s,-3.28f,9.94f,-14.283f,6.6f,.19f,11,3);
    walkway(s);
    for(auto f:row){
        if(f.r<cameraX-7.2f||f.l>cameraX+67)continue;
        if(f.seed==2){
            s.box({-9.796f,1.77f,-12.93f},{7.162f,3.524f,4.714f},divider);
            s.box({-9.796f,3.532f,-11.746f},{7.462f,.227f,4.02f},divider);
            for(int j=0;j<3;j++){
                V a{-12.66f+j*2.06f,3.697f,-10.57f};
                s.box(a+Y*.44,{1.369,.83,.931},M(V(.282,.287,.247),AC,22));
                s.box(a+Y*.874,{1.409,.053,1.004},lead);
                s.cyl(a+X*.546,a+X*.546+Y*(1.275f+.414f*j),.039,lead,7);
            }
            continue;
        }
        bool replaced=f.seed==1||f.seed==3||f.seed==4;
        if(f.seed==3){
            office(s,f.l,1.285f,-.426f,10.433f,3.582f,12,0);
            apartment(s,f,2,0);apartment(s,f,3,0);
            survivingCornice(s);
            s.box({4.9875f,5.129f,-4.237f},{7.395,3.033,2.467},divider);
            for(float edge:{1.285f,8.69f})s.box({edge,5.079f,-2.231f},{.124,3.219,6.427},plaster);
        }
        if(f.seed==4)office(s,f.l,f.r,f.z-.761f,10.82f,3.664f,13,1);
        if(f.seed==1){
            for(int j=0;j<f.n;j++)apartment(s,f,j,0);
            s.box({(f.l+f.r)*.5f,6.617f,f.z-.682f},{f.r-f.l,.288,3.82},divider);
            office(s,f.l+.193f,f.r,-1.824f,10.92f,6.74f,11,1);
        }
        if(!replaced){
            s.box({(f.l+f.r)*.5f,11.297f,f.z-6.41f},{f.r-f.l,22.592,6.73},divider);
            side(s,f,false);side(s,f,true);
        }
        for(int j=0;!replaced&&j<f.n;j++){
            for(int f0=0;f0<f.h;f0++)apartment(s,f,j,f0);
            if(j%2==0){
                float x=f.l+(f.r-f.l)*j/f.n+.09f,z=f.z+1.252f;
                for(int k=0;k<2;k++){
                    V a{x+.13f*k,3.496f,z-.14f*k};
                    s.cyl(a,a+Y*18.2,k?.027:.058,k?iron:lead,9);
                    for(int m=0;m<6;m++){
                        V p=a+Y*(m*2.93f+.557f);
                        s.cyl(p,p+Y*.08,k?.035:.073,rust,8);
                        if(!k)s.box(p-Z*.391,{.05,.042,.775},iron);
                    }
                }
            }
        }
        int count=f.n>2?2:1;
        int shops[][2]={{8,9},{0,1},{2,8},{3,4},{5,6},{7,9},{10,11},{8,6},{10,11}};
        for(int j=0;j<count;j++){
            float h=(f.r-f.l)/count;if(f.seed==0&&j==1)cinema(s,{f.l+(j+.5f)*h,0,f.z},h);
            else trade(s,f.l+j*h,f.l+(j+1)*h,f.z,f.seed*73+j,shops[f.seed][j]);
        }
    }
    if(cameraX<-20.7f){
        V p{-26.791f,6.693f,2.821f};
        doubleSign(s,p,2.148f,6.734f,17,"星輝戲院","CINEMA",V(8.49,.253,.041),0);
        for(float x:{-.233f,.233f}){
            V mid=p+V(x,3.634f,0);
            auto star=[=](int k){float a=2*PI*k/10.f;return mid+(Z*sinf(a)+Y*cosf(a))*(k%2?.274f:.553f);};
            for(int k=0;k<10;k++)s.line(star(k),star(k+1),.023f,M(V(.974f,3.296f,2.797f),GLOW),6);
        }
        for(int i=0;i<16;i++){
            V a=p+V(0,-3.04f+i*.411f,1.117f);
            s.ell(a,{.026,.042,.025},M(V(1.091,.39,.071),GLOW),7);
        }
    }
    if(cameraX<-27)doubleSign(s,{-36.23f,6.876f,2.39f},1.616f,5.82f,14,"廣發辦館","KWONG FAT",V(.121,1.593,1.428),1);
    if(cameraX<-10.1)doubleSign(s,{-23.781f,6.43f,2.389f},1.67,5.214,11,"和記五金","WO KEE",V(.557,2.416,2.139),1);
    doubleSign(s,{-15.14f,6.693f,2.821f},2.192f,6.734f,4,"明珠冰室","PEARL",V(8.31,.251,.045),0);
    doubleSign(s,{-4.683f,6.812f,2.945f},1.825f,6.348f,5,"德安大藥房","TAK ON",V(.144,1.98,1.337),1);

    doubleSign(s,{13.91f,6.86f,1.944f},1.831f,5.886f,7,"新都茶餐廳","SUN TO",V(7.44,.226,.046),0);
    doubleSign(s,{23.42f,7.264f,2.66f},1.931f,6.861f,9,"金星旅館","HOTEL",V(.34,3.73,3.4),0);
    for(int k=0;k<8;k++){
        Rnd g(k*31+778);float y=g(4.47f,9.81f);
        V a{-13.59f,y,g(-7.4f,.17f)},b{-6.01f,y+g(-.677,.886),g(-7.4f,1.17f)};
        lampWire(s,a,b,g(.24,1.38),g(.008,.031),wire,19);
    }
    V fan{-9.47f,3.018f,-8.919f};
    shopScreen(s,{-9.572f,0,-9.239f},5.88f,2.647f,211,true);
    for(float x:{-12.825f,-6.731f}){
        V d{x,0,-5.114f};
        s.box(d+Y*1.08,{.786,2.167,1.778},M(V(.206,.317,.283),RIB));
        for(int j=0;j<5;j++)crate(s,d+Y*(.269f*j)+X*(x< -9?.664:-.664),j+74);
        s.light(d+Y*2.33,V(.069,.241,.233),.514f,4.31f);
    }
    s.box(fan,{4.477,.93,.241},iron);
    sign(s,fan+Z*.132,X*4.26,-Y*.76,"金龍海鮮",V(.079,.157,.121),V(3.44,.614,.071),3,false);
    s.light(fan+Z*.23,V(1.74,.611,.177),.86,5.22);
    s.box({5,-.16f,5.88f},{158,.08,31},M(V(.091,.099,.109),ROAD));
    s.box({7,-.083f,-5.478f},{151,.166,16.977},M(V(.224,.253,.223),WALK));
    Rnd road(461);
    for(int i=-38;i<=51;i++){
        float x=i*.892f;
        s.bevel({x,-.052f,3.041f},{.882,.126,.194},.012,M(V(.331,.316,.268)*road(.64,1.1),RENDER));
        if(i%6==0){
            s.box({x,-.109f,3.422f},{.506,.013,.291},iron);
            for(int j=-5;j<=5;j++)s.box({x+j*.042f,-.1f,3.422f},{.025,.006,.23},tar);
        }
    }
    for(int j=0;j<19;j++){
        Rnd g(719+j*151);float a=g(-27,31),x=a+(j%2?-.867f:.942f)*s.t;
        if(x<cameraX-8||x>cameraX+42)continue;
        V shade[]={V(.121,.21,.208),V(.083,.061,.065),V(.194,.098,.044),V(.184,.139,.096),V(.079,.104,.131)};
        person(s,{x,0,g(1.52,2.762)},j%2?-1.55f:1.47f,g(.893,1.068),3,19+j,M(shade[g.i(5)],FABRIC),j%2?-.867f:.942f);
    }
    if(cameraX<-21.7f){
        for(int j=0;j<8;j++){
            Rnd g(1891+j*71);
            V colour[]={V(.131,.117,.093),V(.032,.098,.104),V(.052,.039,.041)};
            float x=-42.31f+j*2.16f+(j%3==0?.917f:-.996f)*s.t;
            person(s,{x,0,g(1.38f,2.671f)},j%3==0?1.519f:-1.518f,g(.872f,1.058f),3,69+j,M(colour[j%3],FABRIC),j%3==0?.917f:-.996f);
        }
    }
    for(float x:{-39.33f,-35.26f,-31.751f,-21.662f,-14.73f,-5.532f,-4.11f,4.949f,10.759f,21.46f}){
        scooter(s,{x,0,2.517f},x>0?.38:2.91,int(x*113));
        pot(s,{x-.61f,0,1.287f},.661f,int(x*19));
    }
    for(int j=0;j<3;j++)crate(s,{-13.628f,.289f*j,1.119f},18+j);
}
// Utility poles, insulators, transverse spans and rail-return brackets are
// real foreground geometry. Their velocity is resolved at their own depth.
void catenary(Set&s){
    for(int i=-3;i<7;i++){
        float x=(past?-.823f:-.937f)+i*10.679f;
        if(x<cameraX-6||x>cameraX+40)continue;
        float z=(i%2==0?4.78f:3.107f);
        V base{x,0,z};float height=(i%2==0?6.643f:7.124f);
        M shell=past?M(V(.101,.108,.071),PAINT):M(V(.17,.192,.172),METAL);
        s.cyl(base,base+Y*height,.093f,shell,14,.056f);
        for(float y:{.024f,.61f,2.51f,3.909f,5.784f,height-.058f})s.cyl(base+Y*y,base+Y*(y+.063f),.114f,iron,12,.102f);
        s.cyl(base,base+Y*.656,.178f,shell,14,.137f);
        s.cyl(base+Y*.626,base+Y*.781,.143f,shell,14,.094f);
        V arm=base+Y*(height-.594f),head=arm+X*1.323+Z*1.872;
        if(i!=0){
        s.line(arm-Y*.345,head,.039,shell,8);
        s.line(arm+Y*.307,head,.029,shell,7);
        s.box(arm-Y*.741,{.261,.463,.249},shell);
        s.oval(head,X*.388,Y*.127,Z*.229,iron,16);
        if(past){
            s.cyl(head-Y*.105,head+Y*.07,.269f,shell,16,.116f);
            s.ell(head-Y*.167,{.137,.183,.137},M(V(.643,.689,.593),GLASS),12);
        }else{
            s.oval(head-Y*.1,X*.312,Y*.069,Z*.193,M(V(10.84,4.24,1.24),GLOW),16);
            s.light(head-Y*.184,V(6.182,2.449,.659),.889,8.576);
        }
        }
        V v=base+Y*(height-.14f),across=v+V(.259f,-.33f,10.99f);
        lampWire(s,v,across,.364,.014,wire,22);
        if(past){
            // With the upper storeys gone the cross spans terminate on real
            // parapet anchors or a separate mast beside the low shop.
            float anchors[]={1.481f,12.874f,20.912f,29.316f,41.932f};
            float x0=i>=0&&i<5?anchors[i]:x+1.14f;
            bool balcony=i==0||i==1||i==3||i==4;
            float start=balcony?6.561f:0.f;
            V foot{x0,start,i==4?-.637f:i==1?2.044f:balcony?1.476f:2.114f};
            V head{x0,max(7.309f,v.y+.534f),foot.z};
            s.cyl(foot,head+Y*.092f,balcony?.039f:.067f,iron,9,.037f);
            s.cyl(head-Y*.092f,head-Y*.021f,.063f,white,7);
            s.box(foot+Y*.148f,{.214,.189,.188},iron);
            lampWire(s,v,head,.083f,.014f,wire,9);
        }else s.line(v,v-Z*(z+1.12f)+X*1.14+Y*.537,.017,wire,6);
        for(int j=0;j<3;j++){
            V a=v+Z*(.27f+j*.133f)-Y*.044;
            s.cyl(a,a+Z*.063,.044,white,7);
        }
        if(i%2==1)lampWire(s,v,v+X*10.679+Z*1.673-Y*.489,.257,.012,wire,17);
        if(!past){
            s.box(base+Y*2.322+Z*.11,{.156,.619,.085},M(V(.349,.322,.267),PAINT));
            for(int j=0;j<4;j++)s.box(base+Y*(2.196f+.075f*j)+Z*.158,{.113,.025,.018},jade);
        }
    }
    for(float z:{8.948f,11.953f}){
        s.line({-39.28f,5.621f,z},{82.49f,5.621f,z},.013,wire);
        s.line({-39.28f,5.692f,z+.05f},{82.49f,5.692f,z+.05f},.009,iron);
    }
}
void otherTram(Set&s){
    tramFirst=(int)s.ts.size();
    constexpr float L=8.884f,D=1.984f;
    float q=timeS-5.5f;
    // Narrow the camera-side clearance by 23.5 cm for the wider lens.
    // The oncoming car covers the era change on the same beat and follows
    // the same longitudinal path, speed and carriage clock.
    V base{headX(5.5f)+.58f-4.2f*q,.009f*sinf(timeS*8.373f),10.056f};
    M green{V(.023,.115,.086),PAINT}, edge{V(.093,.16,.132),PAINT},roof{V(.101,.115,.094),METAL};
    auto box=[&](float x,float y,float z,float a,float b,float c,M m){s.box(base+V(x,y,z),{a,b,c},m);};
    box(0,2.097,0,L,2.273,D,green);
    box(0,4.667,0,L,.436,D,green);
    box(0,4.923,0,L+.143,.127,D+.148,roof);
    box(0,4.984,0,L-.134,.089,D-.163,roof);
    box(0,4.526,1.002,L+.052,.069,.054,brass);
    box(0,4.729,1.003,L+.014,.032,.037,cream);
    box(0,3.182,1.018,L+.035,.131,.068,wood);
    box(0,3.042,1.016,L+.034,.052,.057,brass);
    box(0,2.849,1.011,L+.014,.263,.032,cream);
    box(0,2.577,1.005,L+.04,.034,.059,iron);
    box(0,3.843,-.924,L,1.381,.114,M(mix(V(.047,.092,.113),V(.763,.554,.256),transition),TRAMGLASS));
    box(0,4.445,-.217,L,.037,1.764,M(V(.514,.362,.169),TRAMGLASS));
    for(int j=0;j<3;j++){
        V a=base+X*((j-1)*2.6f)+Y*4.402-Z*.16;
        s.cyl(a-X*.864,a+X*.864,.034,M(V(1.936,1.182,.428),GLOW),8);
        s.light(a-Y*.126,V(1.549,.836,.297),.612,2.943);
    }
    for(float side:{-1.f,1.f}){
        float x=L*.5f*side;
        for(float z:{-.892f,.889f})box(x,3.825,z,.164,1.368,.217,green);
        box(x,3.863,0,.073,1.263,.064,green);
        box(x,3.899,0,.042,1.196,1.752,M(V(.025,.042,.048),PANE));
        box(x,4.452,0,.17,.14,D+.008,green);
        box(x+side*.094f,4.663,0,.053,.318,1.554,tar);
        V c=base+V(x+side*.134f,4.669f,0);
        sign(s,c,-Z*(side*1.319f),-Y*.291,"上環",V(.031,.038,.026),V(1.951,1.184,.337),0,true);
        V beam=base+V(x+side*.087f,3.061f,.769f);
        s.cyl(beam,beam+X*(side*.067f),.083,steel,14);
        s.cyl(beam+X*(side*.069f),beam+X*(side*.078f),.066,M(V(6.229,2.083,.274),GLOW),14);
        s.line(beam+Y*1.196,beam+X*(side*.303f)+Y*1.149+Z*.275,.017,steel);
        s.ell(beam+X*(side*.293f)+Y*1.039+Z*.271,{.061,.149,.112},tar,11);
    }
    for(float depth:{-.491f,.367f}){
        s.cyl(base+V(-4.261,4.282f,depth),base+V(4.261,4.282f,depth),.017,brass,8);
        for(int i=0;i<12;i++){
            V a=base+V((i-5.5f)*.646f,4.282f,depth);
            V h=a+V(.026f*sinf(5.832f*timeS+.75f*i),-.157f,.013f*cosf(4.161f*timeS+.31f*i));
            s.line(a,h,.011,wood);
            s.hoop(h-Y*.069,X,Y,.066,.011,brass,15,5);
        }
    }
    int n=9;float w=(L-.264f)/n;
    for(int i=0;i<=n;i++){
        float x=(i-n*.5f)*w;
        box(x,3.847,.891,.119,1.363,.214,green);
        box(x,3.847,.998,.057,1.318,.037,edge);
        box(x,3.847,-.771,.111,1.262,.129,green);
        box(x,3.841,-.055,.031,1.25,.032,brass);
        for(float j:{3.354f,4.136f,4.407f})s.ell(base+V(x,j,1.023f),{.011,.011,.006},brass,6);
        if(i==n)continue;
        V c=base+V(x+.5f*w,3.854f,.978f);
        box(x+w*.5f,4.208,.963,w,.062,.047,wood);
        box(x+w*.5f,4.32,.918,w,.184,.026,M(V(.173,.13,.058),TRAMGLASS));
        box(x+w*.5f,3.22,.977,w,.071,.046,brass);
        for(float side:{-1.f,1.f})s.box(c+X*((.5f*w-.086f)*side)-Z*.028,{.042,1.197,.052},wood);
        for(int j=0;j<2;j++)s.box(c-Y*(.259f+j*.117f)+Z*.039,{w,.021,.024},brass);
        V k=c-Z*.926;
        for(int j=0;j<2;j++){
            V seat=k+Z*(j?.441f:-.472f);
            V back=seat+V(.224f,-.491f,0);
            s.bevel(back,{.069,.413,.473},.025,M(V(.094,.042,.012),WOOD));
            for(float h:{.138f,.191f})s.line(back+Y*h-Z*.232,back+Y*h+Z*.231,.016,brass,7);
            for(float d:{-.216f,.216f})s.line(back-Y*.16+Z*d,back+Y*.189+Z*d,.017,brass,7);
            if((i*7+j*3)%5<=1)continue;
            int mark=s.ts.size();
            float sc=.864f+.172f*hsh(i,j,60);
            V origin=seat+V(.065f,-1.202f+.053f*hsh(i,j),0);
            person(s,origin,-1.924f-.46f*hsh(i,j+24),sc,1,5*i+j+50,M(V(.038,.074,.065),FABRIC));
            V jackets[]={V(.013,.029,.036),V(.049,.036,.021),V(.021,.029,.025),
                         V(.033,.024,.024),V(.045,.057,.053),V(.027,.029,.043)};
            V coat=jackets[(i*3+j*2+i/3)%6];
            float tint=.87f+.316f*hsh(i,126,j);
            for(int m=mark;m<s.ts.size();m++){
                auto &q=s.ts[m].m;
                if(q.k==FLESH)q=M(V(.095,.047,.024)*tint,VELVET,.75f);
                else if(q.k==FABRIC)q=M(coat,VELVET,.46f);
                else if(q.k==HAIR)q=M(V(.009,.007,.005)*tint,VELVET,.85f);
            }
        }
        if(i==4||i==7){
            V frame=c-X*.291+Y*.176+Z*.026;
            s.box(frame,{.116,.119,.011},cream);
            s.cyl(frame+Z*.007,frame+Z*.015,.041,M(V(.472,.048,.011),PAINT),14);
            s.box(frame+Z*.017,{.057,.016,.008},white);
        }
        V far=c-Z*1.82;
        s.surf(far,X*(w*.429f),Y*.44f,M(mix(V(.036,.075,.084),V(.791,.553,.229),transition)*(.53f+.45f*hsh(i,6)),TRAMGLASS));
        V farHalf=c-Z*1.65;
        for(int j:{-1,1})s.line(farHalf+X*(w*j*.27f)-Y*.543,farHalf+X*(w*j*.27f)+Y*.526,.017f,brass,6);
    }
    for(float x:{-3.62f,3.62f})text3(s,"108",base+V(x-.241f,2.966f,1.037f),X*.472,-Y*.201,.025,green,.38);
}

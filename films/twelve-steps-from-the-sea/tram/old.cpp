#include "sequence.h"
namespace {
const M cane{V(.539,.361,.128),WOOD},tobacco{V(.139,.059,.022),WOOD},darkTeak{V(.078,.037,.016),WOOD},fern{V(.032,.127,.096),PAINT},wrought{V(.048,.065,.052),METAL},tileM{V(.157,.287,.264),DARKTILE},limeM{V(.656,.587,.459),PLASTER};
struct Tong {float L,R,z;int bays,style;V finish,slat;};
const Tong blocks[]={
    {-14.5f,1.285f,.036f,4,0,V(.678,.616,.441),V(.062,.183,.121)},
    {1.285f,8.69f,.37f,2,1,V(.562,.489,.322),V(.037,.132,.094)},
    {8.69f,20.85f,.835f,3,2,V(.597,.624,.522),V(.031,.183,.141)},
    {20.85f,33.72f,.161f,3,3,V(.739,.676,.569),V(.127,.208,.183)},
    {33.72f,42.368f,-12.27f,2,4,V(.708,.539,.318),V(.148,.077,.028)},
    {42.368f,57.44f,-.32f,4,5,V(.476,.532,.416),V(.079,.141,.101)},
};
void bamboo(Set&s,V a,V b,float radius){
    V d=b-a,v=unit(d);
    int n=max(3,int(len(d)*3.46f));
    s.cyl(a,b,radius,cane,8,radius*.68f);
    for(int i=1;i<n;i++){
        float f=(i+.032f*sinf(i*2.87f))/n;
        V q=a+d*f;
        s.cyl(q,q+v*.024,radius*(1.21f-.31f*f),M(V(.319,.193,.048),WOOD),8);
    }
}
// A garment is pinned at two points. Displacement grows below the pegs.
// Wind phase travels over the line; the two trouser legs have separate hems.
void clothing(Set&s,V p,float w,float h,M m,int seed,int style){
    Rnd g(seed+71);float phi=g(0,6.28f),skew=g(-.12f,.085f);
    float wind=.57f+.29f*sinf(.81f*s.t+p.x*.237f)+.136f*sinf(1.91f*s.t-.19f*p.x);
    float phase=2.936f*s.t+phi+p.x*.706f;
    auto pt=[=](float u,float y,int leg=0){
        float a=u-.5f,g=sin(PI*y*.887f);
        float b=style==1?(1.f-.352f*ss(.249f,.332f,y)):style==3?(.413f+.711f*y*y):1.f;
        float shoulder=style==1?.087f*ss(.153f,.485f,abs(a))*ss(.365f,.0f,y):0.f;
        float waist=style==2?1-.14f*y:1;
        float wv=17.f*u+1.237f*y+phi+.438f*sinf(phase-y*5.24f+u*2.452f);
        float fold=.048f*sinf(wv)+.019f*sinf(2.32f*wv+.75f*y)+.013f*cosf(4.736f*wv-y*2.5f);
        float flutter=sinf(phase-5.134f*y+4.527f*u)+.34f*sinf(phase*1.73f-8.21f*y+3.35f*u);
        float billow=(.084f+.109f*wind)*g+.103f*y*y*flutter*wind;
        float bell=.052f*sinf(8*u+phi+y*2.84f)*y+.018f*sinf(u*14.3f+phase)*y*y;
        float spread=leg*.062f*ss(.273f,.956f,y);
        float dx=w*a*b*waist+spread+skew*y+.087f*y*wind*(1+.77f*sinf(phase*.73f+y*3.7f));
        float dy=h*y+shoulder+.021f*sinf(u*PI)-.079f*y*y*wind*(1+.56f*flutter)+bell;
        float dz=.021f+.022f*ss(0,.07f,y)+fold*(.34f+.82f*y)+billow+.061f*leg*y*sinf(phase+.83f*y);
        return p+V(dx,-dy,dz);
    };
    if(style==2){
        for(int k:{-1,1}){
            auto leg=[=](float u,float y){return pt((k<0?0.f:.5f)+.5f*u,y,k);};
            s.grid(leg,12,19,m);
            s.grid([=](float u,float y){return leg(u,.961f+y*.019f)+Z*.003;},12,1,M(m.c*.728f,CLOTH));
        }
    }else {
        auto cloth=[=](float u,float y){return pt(u,y);};
        s.grid(cloth,25,19,m);
        s.grid([=](float u,float y){return pt(u,.953f+y*.033f)+Z*.003;},24,1,M(m.c*.641f,CLOTH));
        if(style==1){
            s.grid([=](float u,float y){return pt(.488f+u*.024f,.059f+.89f*y)+Z*.006;},2,18,M(m.c*.72f,CLOTH));
            for(float j:{.201f,.377f,.553f,.732f})s.ell(pt(.501f,j)+Z*.015,{.008,.008,.005},cream,6);
            for(float j:{-1.f,1.f}){
                V a=pt(.5f+j*.117f,.022f)+Z*.021,b=pt(.5f+j*.044f,.167f)+Z*.011,c=pt(.5f,.063f)+Z*.044;
                s.tri(a,b,c,M(m.c*.813f,CLOTH));
            }
        }else if(style==3){
            for(float j:{-1.f,1.f})s.grid([=](float u,float y){return pt(.51f+j*(.01f+.4f*u),.357f+.048f*y)+Z*.005;},13,1,M(V(.793,.031,.012),CLOTH));
        }else if(style==0&&seed%3==0){
            for(float j:{.044f,.092f,.899f})s.grid([=](float u,float y){return pt(u,j+.021f*y)+Z*.005;},24,1,M(V(.064,.171,.241),CLOTH));
        }
    }
    float clip=style==3?.31f:.128f;
    for(float u:{clip,1-clip}){
        V q=pt(u,.019f);
        s.box(q+Y*.043,{.019,.094,.033},cane);
        s.box(q+Z*.017+Y*.043,{.022,.012,.009},iron);
    }
}
void cage(Set&s,V hook,float drop,float radius,int seed){
    M bamboo{V(.409,.226,.061),WOOD};
    V cap=hook-Y*drop,bottom=cap-Y*(radius*2.01f);
    s.line(hook,cap,.009,wrought);
    s.hoop(cap+Y*.086,X,Y,.055,.008,brass,18,4);
    s.cyl(cap,cap+Y*.071,radius*.14f,brass,10,.022);
    s.cyl(bottom-Y*.037,bottom,radius*1.076f,bamboo,20);
    for(float f:{0.f,.086f,.711f,.938f})s.hoop(bottom+Y*(f*radius*1.641f),X,Z,radius,.012f,bamboo,24,4);
    for(int i=0;i<23;i++){
        V a=rot(X,Y,i*2*PI/23)*radius;
        V x=bottom+a,y=x+Y*(radius*1.567f);
        s.line(x,y,.0038,bamboo,4);s.cable(y,y+Y*(radius*.436f),cap,.0038,bamboo,5,3);
    }
    s.line(bottom+Y*(radius*.756f)-X*.93*radius,bottom+Y*(radius*.756f)+X*.93*radius,.009,wood);
    V p=bottom+Y*(radius*1.051f);
    s.oval(p,X*.071,Y*.039,Z*.042,M(V(.117,.124,.049),GREEN),9);
    s.ell(p+X*.046+Y*.043,{.034,.037,.035},tar,9);
    s.cyl(p+X*.063+Y*.044,p+X*.097+Y*.042,.012,brass,6,.002);
    s.cyl(p-X*.018,p-X*.128-Y*.037,.022,tar,6,.006);
}
void shutters(Set&s,V hinge,float width,float h,float angle,M frame,bool right){
    V U=rot(X,Y,angle)*(right?-1.f:1.f),D=unit(cross(U,Y));
    M slats{frame.c,LOUVRE};
    s.box(hinge+U*(width*.5f)+Y*(h*.5f),U*width,Y*h,D*.054,slats);
    for(float k:{0.f,1.f})s.box(hinge+U*(width*k)+Y*(h*.5f),U*.058,Y*h,D*.086,frame);
    for(float k:{.01f,.37f,.96f})s.box(hinge+U*(width*.5f)+Y*(k*h),U*width,Y*.082,D*.079,frame);
    for(float k:{.167f,.803f})s.cyl(hinge+Y*(k*h),hinge+Y*(k*h+.088f),.018,brass,7);
}
void room(Set&s,Tong block,int i,int f){
    float w=(block.R-block.L)/block.bays,x=block.L+(i+.5f)*w,l=x-w*.5f,r=x+w*.5f;
    int id=block.style*62+i*53+f*199+823;
    Rnd g(id);
    float z=block.z-.662f,y=3.69f+f*3.063f,face=block.z+1.142f;
    M wall{block.finish*g(.939f,1.061f),PLASTER},frame{block.slat*g(.833f,1.135f),PAINT};
    auto box=[&](float u,float v,float d,float a,float b,float c,M m){s.box({x+u,y+v,z+d},{a,b,c},m);};
    float side=.372f+g(.02,.221),opening=w-2*side,door=opening*.278f;
    for(float j:{-1.f,1.f}){
        box(j*(w-side)*.5f,1.469f,-.099f,side,2.94,.31,wall);
        box(j*opening*.5f,1.331,.093,.099,2.667,.131,frame);
        box(j*(w-.1f)*.5f,1.445,-1.416,.111,2.919,3.09,wall);
    }
    box(0,2.796,-.047,w,.354,.376,wall);
    box(0,1.461,-2.937,w,2.917,.241,M(V(.168,.149,.124),RENDER));
    box(0,2.797,-1.472,w,.147,3.12,wall);
    for(float v:{.082f,2.064f,2.595f})box(0,v,.093,opening+.097f,.083,.125,frame);
    int fan=block.style%2?5:7;
    for(int j=0;j<fan;j++){
        float d=opening/fan,u=-opening*.5f+d*(j+.5f);
        box(u,2.333f,.022,d,.449,.042,M(V(.047,.061,.046)*g(.365f,1.132f),PANE));
        box(u-d*.5f,2.335f,.067,.038,.509,.093,frame);
        if(block.style%2==0){
            V a{x+u,y+2.335f,z+.138f};
            s.beam(a-X*(d*.479f)-Y*.223,a+X*(d*.479f)+Y*.223,.022,.032,frame);
            s.beam(a-X*(d*.479f)+Y*.223,a+X*(d*.479f)-Y*.223,.022,.032,frame);
        }
    }
    for(int j:{-1,1}){
        V a{x+j*(opening*.5f-.039f),y+.124f,z+.152f};
        float degree=g(.054,2.06);
        if((id+(j>0))%4==0)degree=.018f;
        shutters(s,a,door,1.879f,degree*j,frame,j>0);
        V b=a-X*(door*j)*cosf(degree)+Z*(door*sinf(degree));
        shutters(s,b,door*.791f,1.879f,-j*g(.031,1.287),frame,j>0);
    }
    if(id%3==1||f==0){
        M shade{V(.507,.43,.264),CLOTH};
        float q=g(.557f,.938f);
        s.grid([=,&s](float u,float v){
            float sway=.079f*v*v*sinf(2.24f*s.t+u*3.01f+id*.563f);
            return V(x-opening*.449f+u*q+sway,y+2.031f-v*1.956f+.024f*sinf(u*11+.56f*id),z-.144f+.045f*sinf(u*38+v*1.22f)+sway);
        },27,8,shade);
    }
    box(-.077f,1.011f,-.804,1.421,.067,.687,darkTeak);
    for(float c:{-.661f,.539f})box(c,.555f,-.587,.064,.94,.064,darkTeak);
    if(f==0&&id%2)pot(s,{x+.244f,y+1.059f,z-.72f},.458f,id);
    box(0,-.076,.342,w+.029f,.241,3.044,wall);
    box(0,-.105f,face-z+.017f,w+.022f,.183,.268,wall);
    box(0,-.206f,face-z+.08f,w+.061f,.041,.241,cream);
    box(0,.041f,face-z+.052f,w+.059f,.062,.299,cream);
    box(0,.075f,.844,w-.11f,.011,1.561,M(V(.269,.16,.074),STONE));
    for(float sideSign:{-1.f,1.f}){
        V p{x+sideSign*(w-.13f)*.5f,y,face-.083f};
        s.box(p+Y*1.48,{.146,2.969,.271},wall);
        s.box(p+Y*.239,{.221,.409,.339},wall);
        s.box(p+Y*.462,{.239,.064,.376},cream);
        s.box(p+Y*2.749,{.241,.198,.387},wall);
        s.box(p+Y*2.636,{.296,.069,.424},cream);
        s.beam(p+Y*2.151-Z*.082,p+Y*2.838-Z*.766,.119,.104,darkTeak,X);
        if(block.style==2||block.style==3){
            V a=p+Y*2.041;
            s.grid([=,&s](float u,float v){
                float t=u*PI*.5f,rad=.736f+v*.129f;
                return a+X*(sideSign*(rad*cosf(t)-.738f))+Y*(rad*sinf(t))+Z*.124;
            },19,1,wall);
            s.box(p+Y*2.814+Z*.098-X*(sideSign*.394f),{.855,.133,.112},wall);
        }
    }
    V rail{x,y,face+.017f};
    bool pillars=block.style==0||block.style==3||block.style==5;
    M upper=pillars?wall:frame;
    s.box(rail+Y*1.033,{w-.197f,pillars?.103f:.072f,pillars?.187f:.079f},upper);
    s.box(rail+Y*.173,{w-.197f,pillars?.144f:.041f,pillars?.183f:.052f},upper);
    if(pillars){
        int n=13;
        for(int j=0;j<n;j++){
            V a=rail+X*((j-(n-1)*.5f)*(w-.577f)/(n-1));
            V p=a+Y*.251;
            s.cyl(p,p+Y*.091,.077,upper,7,.052);
            s.cyl(p+Y*.091,p+Y*.349,.052,upper,8,.084);
            s.cyl(p+Y*.349,p+Y*.568,.084,upper,8,.038);
            s.cyl(p+Y*.568,p+Y*.671,.038,upper,8,.066);
            s.box(p+Y*.689,{.136,.096,.135},upper);
        }
    }else{
        int n=18;
        for(int j=0;j<=n;j++){
            V c=rail+X*((j-n*.5f)*(w-.414f)/n);
            s.box(c+Y*.601,{.023,.858,.032},frame);
            if(j<n&&block.style==2)s.hoop(c+X*((w-.414f)/(n*2))+Y*.812,X,Y,.085,.011,frame,12,4);
        }
        s.box(rail+Y*.661,{w-.218f,.037,.041},frame);
        s.box(rail+Y*.911,{w-.214f,.032,.044},frame);
    }
    if(f<2){
        if((id%3!=0||f==0)){
            int num=2+g.i(3);float side=g()<.5?-1.f:1.f;
            for(int p=0;p<num;p++)pot(s,rail+X*(side*(w*.5f-.48f-.312f*p))+Y*.084-Z*.315,g(.317,.675),id+p,p==0&&id%3==1);
        }
        if(id%4==1||i==0&&f==0)cage(s,rail+V(w*.281f,2.798f,-.207f),g(.31,.613),.177f,id);
        if(id%5==2||f==0&&i==1){
            V a=rail+X*(.431f*w)-Z*.215;
            s.cyl(a+Y*.096,a+Y*.744,.21,M(V(.224,.108,.037),WOOD),16,.237);
            for(float u:{.172f,.519f,.728f})s.cyl(a+Y*u,a+Y*(u+.034),.242,iron,16);
        }
    }
    bool line=f==0?(block.style==2?i!=1:block.style==3?i==1:i%2==0):(id%4==2||id%5==3);
    if(line&&f<3){
        V p=rail+V(g(-.119,.127),g(1.941,2.359),g(.544f,1.588f));if(block.style==3&&i==1&&f==0)p=rail+V(.077f,2.471f,.704f);
        int type=(block.style==3&&f==0&&i==1)?4:(id%3);
        washingLine(s,p,w-.531f,id,type);
    }else if(f<2&&id%3==0){
        V p=rail+V(.42,1.079,.068);
        washing(s,p,.916f,1.01f,M(V(.571,.546,.393),FABRIC),id,0);
    }
    if(f==0&&((block.style==2&&i==1)||(block.style==3&&i==1))){
        float move=.101f*sinf(s.t*1.543f);
        bool last=block.style==3;
        V a=rail+V(.069f,1.791f,-.141f);
        person(s,rail+V(-.48f+move,.072f,last?-.313f:-.45f),last?1.827f:2.181f,.951f,last?5:2,id|1,M(last?V(.158,.279,.248):V(.309,.263,.151),FABRIC),0,a);
        if(last){
            V tip=a+V(.147f,.534f,.834f);
            s.line(a-Y*.449,a-Y*.106,.016,cane,6);
            s.line(a-Y*.106,tip,.014,cane,7);
            s.hoop(tip,X,Y,.044,.009,brass,14);
            s.line(tip+Y*.033f,tip+Y*.117f,.008,wrought,5);
        }
    }
}
}
void washingLine(Set&s,V p,float width,int seed,int type){
    Rnd g(seed*639+117);
    V a=p-X*(width*.5f)+Y*.08,b=p+X*(width*.5f)+Y*.105+Z*g(-.168,.174);
    for(V j:{a,b}){
        V q=j-Z*2.556f-Y*.274;
        bamboo(s,q,j+Z*.157,.026f);
        s.line(q+Z*.837-Y*.462,j-Z*.157,.009,cane,5);
        s.line(q+Y*.649+Z*.556,j+Z*.021,.007,wrought,4);
    }
    float sag=.081f+g(.071,.116);
    lampWire(s,a,b,sag,.008f,cane,23);
    if(type==4){
        // The second household is at work. Leave a gap for the raised
        // bamboo pole, with a small striped towel above the woman's hand.
        // Reserve the vermilion shirt for the balcony beneath the roundel.
        auto peg=[&](float t){return mix(a,b,t)-Y*(4*t*(1-t)*sag)+Z*.012f;};
        clothing(s,peg(.149f),width*.235f,.598f,M(V(.591,.341,.109),CLOTH),seed+71,1);
        clothing(s,peg(.538f),width*.166f,.477f,M(V(.754,.712,.532),CLOTH),1473,0);
        clothing(s,peg(.823f),width*.222f,1.076f,M(V(.109,.219,.353),CLOTH),seed+173,2);
        return;
    }
    int n=type==3?4:g()<.35f?3:4;
    const V cotton[]={V(.733,.674,.536),V(.89,.823,.671),V(.597,.497,.298),V(.234,.388,.375),V(.391,.448,.354),V(.149,.213,.203),V(.777,.804,.691),V(.863,.693,.427)};
    for(int i=0;i<n;i++){
        float t=(i+.52f+.041f*sinf(i*1.94f))/n;
        V head=mix(a,b,t)-Y*(4*t*(1-t)*sag)+Z*.009;
        int style=i==0&&type==1?2:i==1&&type==3?3:i==2&&type!=2?1:g.i(3);
        float w=width*g(.801f,.978f)/n,h=style==2?g(.793,1.013):style==1?g(.552,.798):g(.613,1.13);
        V col=type==3&&i==1?V(.87,.738,.496):cotton[g.i(8)];
        if(type==3&&i==2)col=V(.753,.031,.009);
        if(seed==1205&&i==0)col=V(.981,.901,.717);
        if(style==3){h=.724f;w*=.763f;}
        clothing(s,head,w,h,M(col,CLOTH),seed+i*59,style);
    }
}
namespace {
void lantern(Set&s,V p,float r){
    M scarlet{V(.668,.034,.008),CLOTH};
    for(int j=0;j<2;j++){
        V a=p+Y*(j?1.127f*r:-1.127f*r);
        s.cyl(a-Y*.057,a+Y*.039,r*.462f,brass,14);
    }
    s.line(p+Y*r,p+Y*(r+.396f),.012,wrought);
    s.grid([=,&s](float u,float v){
        float a=u*PI*2,b=(v-.5f)*2.356f,k=r*(.981f+.019f*cosf(PI*46*v));
        return p+(X*cosf(a)+Z*sinf(a))*k*cosf(b)+Y*(r*1.249f*sinf(b));
    },26,51,scarlet);
    for(int j=0;j<14;j++){
        V a=p-Y*(1.2f*r)+X*(.045f*sinf(j*11.75f));
        s.line(a,a-Y*(.66f*r)+X*(.026f*sinf(1.31f*s.t+j*.313f)),.0048,scarlet,4);
    }
}
void baskets(Set&s,V p,int seed){
    Rnd g(seed);int n=1+g.i(5);
    for(int k=0;k<n;k++){
        V a=p+Y*(k*.142f);
        M mat{V(.478,.314,.121)*g(.79f,1.17f),WOOD};
        s.cyl(a,a+Y*.143,.246,mat,19,.254f);
        s.cyl(a+Y*.123,a+Y*.143,.257,cane,19);
        for(int j=0;j<5;j++){
            V v=rot(Z,Y,j*PI*.4f+seed*.101f);
            s.line(a+v*.253+Y*.018,a+v*.257+Y*.116,.007,tobacco,4);
        }
    }
}
void bicycle(Set&s,V p,float angle){
    V u=rot(X,Y,angle),v=cross(u,Y);
    auto at=[&](float x,float y,float z=0){return p+u*x+Y*y+v*z;};
    for(float k:{-.542f,.542f}){
        V a=at(k,.351);
        s.hoop(a,u,Y,.321,.027,tar,30,7);
        s.hoop(a,u,Y,.297,.01,steel,30,5);
        for(int i=0;i<23;i++){
            float t=i*(PI*2/23);
            s.line(a+v*(i%2?.026:-.026),a+u*(.29f*cosf(t))+Y*(.29f*sinf(t)),.0027f,steel,3);
        }
        s.cyl(a-v*.084,a+v*.093,.025,steel,9);
    }
    V front=at(.542,.351),back=at(-.542,.351),seat=at(-.207,.811),crank=at(-.013,.309),fork=at(.346,.807);
    for(auto pair:vector<pair<V,V>>{{front,fork},{fork,seat},{seat,back},{back,crank},{crank,seat},{crank,fork},{fork,at(.292,1.051)},{seat,at(-.226,.929)}})
        s.line(pair.first,pair.second,.021,wrought);
    s.oval(at(-.254,.929),u*.129,Y*.042,v*.083,darkTeak,11);
    s.line(at(.292,1.051,-.237),at(.292,1.051,.237),.016,steel);
    for(float j:{-1.f,1.f})s.line(at(.292,1.051,j*.237),at(.123,1.041,j*.249),.021,tar);
    s.hoop(crank+v*.049,u,Y,.094,.013,steel,17);
    s.box(at(-.513,.752),u*.468,Y*.026,v*.207,wrought);
    s.line(at(-.666,.753),back,.012,wrought);
    s.line(crank,at(-.089,.0,.217),.012,iron);
}
void oldShop(Set&s,Tong block,int i){
    float w=(block.R-block.L)/block.bays,x=block.L+w*(i+.5f),z=block.z+.271f;
    int id=block.style*13+i;
    Rnd g(id+14332);
    V q{x,0,z};float aw=(i%3==1?1.294f:1.05f);
    const char*names[]={"記和源","莊茶華南","莊緞綢興永","行米順昌","舖紙泰永","行藥昌德","莊布安永","家餅香蓮","行油生廣","號染記陳","行貨雜源廣","號茶福萬"};
    int panelMap[][4]={{10,7,6,5},{3,4,1,0},{1,2,8,5},{9,7,11,0},{10,3,4,1},{6,9,1,8}};
    int choice=panelMap[block.style][i];
    M wall{block.finish,PLASTER};
    V lettering=id%2?V(.841,.584,.191):V(.119,.061,.019);
    V panel=id%2?V(.129,.048,.016):V(.743,.677,.524);
    if(id%4==2){panel=V(.054,.12,.102);lettering=V(.878,.704,.347);}
    s.box(q+V(0,1.501f,-3.334f),{w,3.09,.198},M(V(.094,.057,.031),WOOD));
    s.box(q+V(0,3.311f,-1.213f),{w,.503,4.211},wall);
    for(float side:{-1.f,1.f}){
        V a=q+X*(side*(w*.5f-.109f))+Z*.662;
        s.box(a+Y*1.803,{.239,3.613,.416},wall);
        s.box(a+Y*.491,{.268,.984,.443},tileM);
        s.box(a+Y*1.029,{.277,.091,.449},cream);
        s.box(a+Y*2.934,{.327,.318,.491},wall);
        s.box(a+Y*2.739,{.334,.067,.497},cream);
        s.box(a+Y*1.481-Z*2.513,{.212,2.965,3.568},wall);
        if(side>0&&id%3==1)sign(s,a+Y*1.89+Z*.217,X*.223,-Y*1.188,"貨真價實",block.finish,V(.128,.078,.029),1,false);
    }
    V beam=q+Y*3.126+Z*aw;
    if(choice==2){panel=V(.088,.102,.061);lettering=V(.775,.59,.234);}
    if(choice==7){panel=V(.449,.094,.013);lettering=V(.942,.733,.419);}
    s.box(beam,{w-.068f,.717,.184},darkTeak);
    s.box(beam+Z*.101,{w-.139f,.612,.047},M(panel,WOOD));
    float boardW=(w-.538f)*g(.874,.999);
    sign(s,beam+Z*.137,X*boardW,-Y*(choice==7?.607f:.546f),names[choice],panel,lettering,1,false);
    if(choice==2||choice==7||choice==1){
        for(float j:{-1.f,1.f})s.hoop(beam+X*(j*(w*.5f-.267f))+Z*.136,X,Y,.116f,.012f,brass,18,3);
    }
    for(float k:{-.294f,.294f})s.box(beam+Y*k+Z*.144,{w-.148f,.019,.019},brass);
    s.box(beam+Y*.391+Z*.087,{w+.013f,.081,.451},wall);
    if(id%4==0||id%5==2){
        V start=q+Y*2.768+Z*.892;
        M canvas{id%2?V(.651,.493,.257):V(.067,.219,.169),CLOTH};
        float depth=g(1.026f,1.53f),drop=g(.283f,.494f);
        auto cloth=[=,&s](float u,float v){
            float z=(u-.5f)*(w-.139f);
            float q=.038f*sinf(36*u+1.47f*v)+.048f*sinf(u*PI);
            return start+X*z+Z*(v*depth)-Y*(drop*v+q*ss(0,.8,v));
        };
        s.grid(cloth,35,4,canvas);
        s.grid([=](float u,float v){return cloth(u,1)-Y*(v*(.172f+.028f*sinf(u*17*PI)));},44,3,canvas);
        for(float j:{.029f,.971f})s.line(cloth(j,1),cloth(j,0)-Y*.91,.019,iron);
    }
    if(id%4==3){
        for(int j=0;j<13;j++){
            float w0=(w-.344f)/13;V a=q+X*((j-6)*w0)-Z*.36;
            s.box(a+Y*1.32,{w0-.013f,2.611,.166},M(V(.116,.071,.028)*g(.68,1.41),WOOD));
            if(j%4==1)s.box(a+Y*1.23+Z*.086,{.107,.335,.013},M(V(.555,.083,.024),PAINTED));
        }
    }else{
        for(float k:{-.41f,.412f})s.box(q+X*(w*k)+Y*1.378-Z*.31,{.124,2.721,.173},darkTeak);
        V desk=q-X*(w*.129f)+Y*.7-Z*.289;
        s.box(desk,{w*.595f,1.295,.691},tobacco);
        s.box(desk+Y*.689,{w*.639f,.067,.79},wood);
        for(int j=0;j<5;j++)s.box(desk+X*((j-2)*w*.109f)+Z*.354,{.041,1.19,.027},darkTeak);
        for(int j=0;j<3;j++){
            V a=desk+Y*.728+X*((j-1)*.599f);
            if(id%2==0)baskets(s,a,id*37+j);
            else {
                s.cyl(a,a+Y*.442,.139,M(V(.488,.457,.361),ENAMEL),14,.196);
                s.cyl(a+Y*.442,a+Y*.528,.197,wood,14,.147);
            }
        }
        for(int j=0;j<4;j++)s.box(q+Y*(.647f+j*.471f)-Z*2.54,{w-.395f,.057,.475},wood);
        if(id%5==1)person(s,q+V(-.199f,0,-1.124f),-1.838f,.977f,4,id,M(V(.271,.245,.193),FABRIC));
    }
    if(id%5==1||id%4==0)lantern(s,q+V(w*.324f,2.323f,1.053f),.188f);
    if(id%3==0)bicycle(s,q+V(-.508f,.018f,2.217f),g(-.361f,.443f));
    if(id%4==1)for(int j=0;j<4;j++)pot(s,q+V(w*.317f,.073f,1.57f-.43f*j),g(.428,.67),id+j);
}
}
void planeTree(Set&s,V foot,float radius,int seed){
    Rnd g(seed);
    M bark{V(.156,.108,.062),BARK};
    float tilt=seed%2?-.497f:.366f;
    V lean=V(tilt,.54f,.21f);
    V p=foot+V(tilt,3.693f+(radius-2.8f)*1.17f,.147f);
    V joint=foot+V(tilt*.29f,1.53f,.143f);
    s.cyl(foot,joint,.197,bark,13,.154);
    s.cyl(joint,p,.156,bark,13,.128);
    for(int j=0;j<8;j++){
        V d=rot(Z,Y,j*.785f);
        s.cyl(foot+d*.143f,joint+d*.091f,g(.047,.086),bark,6,.037);
        s.cyl(foot+d*.322f,foot+d*.168f+Y*.793,.128,bark,6,.031);
    }
    for(int i=0;i<8;i++){
        float h=i*2.399f+g(-.374f,.462f);
        V dir=rot(X,Y,h);
        V start=mix(joint,p,g(.376f,1.101f));
        V elbow=p+dir*g(.325f,.881f)+Y*g(.127f,1.918f)+lean*.64;
        V b=elbow+dir*g(.341f,radius*.629f)+Y*g(.707,2.193)+lean*.577;
        V curve=mix(start,elbow,.541f)+V(g(-.118f,.118f),.09f,g(-.173f,.173f));
        s.cyl(start,curve,.087,bark,9,.068);
        s.cyl(curve,elbow,.07,bark,8,.057);
        s.cyl(elbow,b,.061,bark,7,.018);
        for(int j=0;j<7;j++){
            V d=rot(dir,Y,g(-1.34f,1.34f));
            V a=mix(elbow,b,g(.38,1.016)),c=a+d*g(.443,1.231)+Y*g(-.44,.714);
            s.cyl(a,c,.024,bark,6,.008);
            for(int q=0;q<6;q++){
                V twig=mix(a,c,g(.457,1.091f)),end=twig+V(g(-.47,.47),g(-.239,.531),g(-.437,.449));
                s.line(twig,end,.006,bark,4);
                V centre=end;
                for(int k=0;k<11;k++){
                    float z=g(0,PI*2),f=g(.014f,.252f);
                    V e=rot(X,Y,z),u=cross(e,Y);
                    V a=centre+e*f+Y*g(-.227,.264);
                    s.line(centre,a,.0027f,bark,3);
                    float L=g(.087,.226),w=L*g(.154,.298),sway=.028f*sinf(2.176f*s.t+.77f*a.x+1.6f*a.z);
                    V b=a+e*L+Y*(g(-.139,.102)+sway);
                    V mid=(a+b)*.5f+Y*(.027f+.019f*sinf(z*7.23f));
                    M leaf{V(g(.053,.161),g(.137,.288),g(.017,.059)),LEAF};
                    V edge=u*w+Y*(g(-.016f,.027f));
                    V left=mid-edge-Y*.014f,right=mid+edge-Y*.008f;
                    s.tri(a,left,mid,leaf);s.tri(left,b,mid,leaf);s.tri(a,mid,right,leaf);s.tri(b,right,mid,leaf);
                }
            }
        }
    }
}
void bird(Set&s,V p,float sc,float phase){
    float fl=sinf(16.17f*s.t+phase);
    V f=unit(V(-.96f,.063f,.25f)),r=cross(f,Y);
    M top{V(.116,.139,.144),FABRIC},wings{V(.172,.193,.193),CLOTH};
    s.oval(p,f*(.166f*sc),Y*(.061f*sc),r*(.063f*sc),top,11);
    s.ell(p+f*(.136f*sc)+Y*(.042f*sc),V(.044f,.046f,.04f)*sc,top,9);
    s.cyl(p+f*(.14f*sc)+Y*(.04f*sc),p+f*(.229f*sc)+Y*(.032f*sc),.022,brass,7,.004f);
    for(float j:{-1.f,1.f}){
        V a=p+r*(j*.047f*sc),b=p+r*(j*.223f*sc)+Y*(fl*.173f*sc);
        V tip=b+r*(j*.243f*sc)-f*.211*sc+Y*(.237f*sinf(16.17f*s.t+phase-1.164f)*sc);
        s.quad(a-f*.11,a+f*.086,b+f*.124,b-f*.078,wings);
        s.tri(b+f*.124,tip,b-f*.109,wings);
        for(int k=0;k<5;k++){
            V q=mix(tip,b-f*.109,k*.17f);
            s.tri(b+f*.071,q-f*.058,q+r*(j*.029f),top);
        }
    }
    s.tri(p-f*.093,p-f*.256+r*.062,p-f*.256-r*.062,top);
}
namespace {
// A shop can occupy one lot by itself or support a family veranda. Leave
// several complete runs of low pitched roofs between the residential bays.
int dwellings(int block,int bay){
    static constexpr int levels[6][4]={{1,0,0,1},{1,1},{0,1,0},{0,1,0},{0,0},{1,0,1,0}};
    return levels[block][bay];
}
void hills(Set&s){
    // Successive, overlapping ridges beyond the back lanes. Their spans
    // are fixed in the world so distant valleys stay put as the car moves.
    for(int level=0;level<3;level++){
        float depth=48.f+level*40.7f;
        V foliage[]={V(.066,.132,.105),V(.082,.179,.174),V(.172,.264,.292)};
        s.grid([=](float u,float v){
            float x=u*(depth*5.8f)+4.8f-depth*1.81f;
            float f=(x-19.f)/depth;
            float swell=.52f+.20f*cosf(f*5.37f+level*3.31f)+.13f*sinf(f*11.83f+level*2.117f);
            float ridge=fb(f*6.73f+level*14.3f,74.318f+level*11);
            float rise=depth*(.041f+.053f*level+.141f*swell+.143f*ridge);
            float z=-depth+depth*(1-v)*(.186f+.041f*sinf(f*12.31f+level));
            return V(x,mix(-3.f,2.74f+rise,v),z);
        },573,6,M(foliage[level],HILLSIDE,level));
    }
    // Small cross-street houses, with white party walls catching daylight.
    Rnd g(799513);
    for(int j=-5;j<22;j++){
        float x=j*5.24f+g(-.46f,.64f),y=g(3.73f,6.96f),z=g(-35.f,-20.f),w=g(3.79f,6.273f);
        M wall{V(.399,.383,.281)*g(.679f,1.21f),PLASTER};
        s.box({x,y*.5f,z},{w,y,6.77},wall);
        s.box({x,y,z},{w+.3f,.22,7.1},cream);
        for(int i=0;i<3;i++){
            V p{x+(i-1)*w*.296f,y-1.239f,z+3.462f};
            s.box(p,{w*.192f,1.158,.16},fern);
            s.box(p+Y*.666f,{w*.209f,.141,.23},cream);
        }
    }
}
// Clay half-rounds lie on a timber pitch. The white brick party walls rise
// above the tile ends, casting a different shadow at every change of height.
void tiledShop(Set&s,Tong block,int i,float l,float r){
    float x=(l+r)*.5f,w=r-l,front=block.z+1.687f;
    int seed=701*block.style+i*57+916;
    Rnd g(seed);
    float base=g(3.698f,3.947f),pitch=g(.311f,.481f),depth=g(2.85f,3.72f),rise=depth*pitch;
    float ridge=front-depth,y=base+rise;
    M wall{block.finish,PLASTER,.88f,base},tile{V(.125,.132,.119)*g(.69f,1.21f),PAN_TILE,front,float(seed)};
    if(seed%3==0||(block.style==2&&i==2))tile.c=V(.237,.121,.074)*g(.657f,1.011f);
    V left{l,base,front},right{r,base,front};
    V up{0,rise,-depth},far{0,0,-depth*2};
    s.box({x,.5f*(base+3.381f),front-.48f},{w,base-3.331f,.691f},wall);
    s.box({x,base-.036f,front-.044f},{w+.067f,.113,.178},darkTeak);
    s.box({x,base-.097f,front-.072f},{w,.046,.229},tobacco);
    s.box({x,3.543f,front-.023f},{w,.057,.18},wall);
    s.line(left-Y*.117f+Z*.056f,right-Y*.117f+Z*.056f,.042f,lead,8);
    s.quad(left,right,right+up,left+up,tile);
    s.quad(left+up,right+up,right+far,left+far,tile);
    s.line({l-.028f,y+.063f,ridge},{r+.028f,y+.063f,ridge},.106f,lead,9);
    int spans=max(8,int(w/.213f));
    for(int j=0;j<spans;j++){
        V a=left+X*(w*(j+.5f)/spans)+Y*g(.016f,.036f)+Z*g(-.011f,.053f);
        M ridgeTile=tile;
        ridgeTile.c*=g(.701f,1.282f);
        s.cyl(a,a+up,.049f,ridgeTile,7,.041f);
        s.ell(a+Z*.009f,{.051,.043,.026},ridgeTile,7);
        for(int k=1;k<9;k++){
            float f=(k+g(-.084f,.096f))/9.f;
            V joint=a+up*f;
            s.cyl(joint,joint+up*.013f,.056f-.009f*f,ridgeTile,6,.049f-.008f*f,false);
        }
        if(j%3==1){
            s.box(a-Y*.115f-Z*.178f,{.089,.139,.378},darkTeak);
            s.line(a-Y*.163f+Z*.033f,a-Y*.064f-Z*.219f,.014f,wrought,5);
        }
    }
    for(float dir:{-1.f,1.f}){
        V a{dir<0?l:r,base,front-.219f};
        V b=a+up+Z*.219f,c=a+far;
        s.tri(a,b,c,wall);
        s.quad(a-Y*.166f,a+Y*.362f,b+Y*.362f,b-Y*.166f,wall);
        s.quad(b-Y*.166f,b+Y*.362f,c+Y*.362f,c-Y*.166f,wall);
        s.beam(a+Y*.292f,b+Y*.292f,.188f,.22f,wall,X);
        s.beam(b+Y*.292f,c+Y*.292f,.188f,.22f,wall,X);
        s.box(b+Y*.329f,{.223,.312,.352},wall);
        s.box(b+Y*.49f,{.263,.079,.421},wall);
        s.box(a+Y*.117f,{.198,.537,.183},wall);
    }
    if(seed%2){
        V stack{x+g(-.98f,.98f),y-.11f,ridge-.452f};
        s.box(stack+Y*.315f,{.348,.93,.351},wall);
        s.box(stack+Y*.806f,{.442,.106,.447},lead);
        s.box(stack+Y*.912f,{.249,.127,.257},tobacco);
    }
}
void flatRoof(Set&s,Tong block,int bay,float l,float r,float top){
    float x=(l+r)*.5f,w=r-l,z=block.z+1.042f;
    M wall{block.finish,PLASTER};
    s.box({x,top,z-3.52f},{w+.018f,.278,7.68},wall);
    s.box({x,top+.046f,z+.223f},{w+.067f,.103,.354},cream);
    s.box({x,top-.088f,z+.203f},{w+.036f,.078,.283},wall);
    if(block.style==1)return;
    float cap=block.style==2?.391f:.519f;
    for(float dir:{-1.f,1.f}){
        V p{x+dir*(w*.5f-.115f),top,z+.116f};
        s.box(p+Y*(cap*.61f),{.245f,cap*1.18f,.264f},wall);
        s.box(p+Y*(cap*1.214f),{.313,.085,.34},cream);
        s.box(p-Z*2.944f+Y*.211f,{.164,.433,6.09},wall);
    }
    s.box({x,top+.172f,z+.116f},{w-.132f,.217,.194},wall);
    s.box({x,top+cap,z+.116f},{w-.129f,.103,.242},cream);
    for(int j=-6;j<=6;j++)s.box({x+(w-.511f)*j/12,top+cap*.671f,z+.116f},
                               {.083f,cap*.53f,.149f},wall);
    if(block.style==2||block.style==5){
        // A small rooftop storeroom and a riveted header tank, set well
        // behind the parapet. The wash on the balcony remains the hero.
        V q{x-.51f,top+.139f,z-3.751f};
        s.box(q+Y*.643f,{1.617,1.283,1.84},wall);
        s.box(q+Y*1.294f+Z*.041f,{1.722,.134,2.08},lead);
        s.box(q+Y*.736f+Z*.931f,{.827,.521,.065},fern);
        V tank=q+X*1.54f+Z*1.492f;
        for(float a:{-.29f,.29f})s.box(tank+X*a+Y*.177f,{.076,.367,.586},wrought);
        s.cyl(tank+Y*.317f,tank+Y*1.063f,.429f,lead,15,.416f);
        for(float h:{.352f,.725f,1.029f})s.cyl(tank+Y*h,tank+Y*(h+.025f),.438f,wrought,15);
        s.cyl(tank+Y*1.069f,tank+Y*1.217f,.451f,lead,15,.084f);
    }
}
}
void era(Set&s){
    hills(s);
    for(auto b:blocks){
        if(b.R<cameraX-13.75||b.L>cameraX+48.f)continue;
        float w=(b.R-b.L)/b.bays;
        for(int i=0;i<b.bays;i++){
            oldShop(s,b,i);
            int n=dwellings(b.style,i);
            for(int f=0;f<n;f++){
                if(b.style==1&&i==0&&f==0)sameWindow(s);
                else room(s,b,i,f);
            }
            float l=b.L+w*i,r=l+w,top=3.681f+3.061f*n;
            if(n)flatRoof(s,b,i,l,r,top);
            else tiledShop(s,b,i,l,r);
            for(float edge:{l,r})s.box({edge,top*.5f,b.z-4.811f},{.128f,top,10.491f},M(b.finish,PLASTER));
            V pipe{l+.127f,0,b.z+1.484f};
            s.cyl(pipe,pipe+Y*top,.047,lead,10);
            for(int j=0;j<2+n*2;j++){
                V a=pipe+Y*(j*1.713f+.392f);
                s.cyl(a,a+Y*.086,.061,iron,8);
                s.box(a-Z*.17,{.037,.04,.343},wrought);
            }
        }
        if(b.style==1)survivingCornice(s);
    }
    // Turn the corner into a shaded lane. Shutters, grilles, and a drain
    // return down its west-facing wall.
    for(int j=0;j<2;j++)for(int k=0;k<3;k++){
        V a{42.229f,1.672f+j*3.047f,-2.289f-k*3.142f};
        s.box(a,{.179,1.831,1.817},fern);
        s.box(a-X*.102,{.068,1.687,1.65},M(V(.047,.061,.042),PANE));
        for(int i=-2;i<=2;i++)s.box(a-X*.177+Z*(.362f*i),{.065,1.661,.034},darkTeak);
        s.box(a-X*.177+Y*.321,{.055,.031,1.652},darkTeak);
        s.box(a-X*.214-Y*.983,{.468,.112,2.039},limeM);
        s.box(a-X*.158+Y*.976,{.41,.131,2.01},limeM);
        if((k+j)%2==0){
            s.box(a+Z*1.266-X*.054,{.066,1.717,.732},M(V(.034,.152,.113),LOUVRE));
            s.box(a-Z*1.266-X*.054,{.066,1.717,.732},M(V(.034,.152,.113),LOUVRE));
        }
    }
    s.cyl({41.932f,0,-.637f},{41.932f,6.77f,-.637f},.076,iron,9);
    s.box({26,-.156f,6.284f},{130,.087,43.64},M(V(.264,.231,.176),RENDER));
    s.box({22,-.085f,-5.432f},{129,.17,16.39},M(V(.323,.315,.251),WALK));
    for(int i=-9;i<55;i++)s.box({i*.923f,-.058f,2.761f},{.911,.131,.197},M(V(.333,.306,.249),STONE));
    V ties[]={{4.37,6.829,1.723},{14.247,6.875,2.082},{26.61,6.773,1.44},{41.932,6.59,-.637}};
    for(int j=0;j<3;j++)lampWire(s,ties[j],ties[j+1],.653f+.23f*j,.011f,wire,23);
    planeTree(s,{12.42f,0,5.518f},2.45f,281);
    planeTree(s,{23.32f,0,4.467f},3.2f,410);
    planeTree(s,{35.26f,0,5.212f},2.96f,2813);
    for(int i=0;i<3;i++){
        float f=timeS-8.731f+.161f*i;
        V p{21.86f-f*5.47f,5.94f+.342f*i+.469f*sinf(f*2.013f+i*2.497f),3.311f+1.731f*f+.786f*i};
        if(p.z<10.21f)bird(s,p,.73f+.117f*i,1.99f*i);
    }
}

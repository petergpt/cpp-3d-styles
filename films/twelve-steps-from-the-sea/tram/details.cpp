#include "sequence.h"
namespace {
const M ivory{V(.721,.654,.507),ENAMEL},twine{V(.427,.255,.094),WOOD},pewter{V(.188,.209,.196),METAL};
void stool(Set&s,V p){
    s.cyl(p+Y*.436,p+Y*.511,.167,M(V(.531,.038,.012),ENAMEL),14,.162);
    for(int j=0;j<4;j++){
        V a=rot(X,Y,j*PI*.5f+.47f);
        s.line(p+a*.194,p+a*.095+Y*.436,.017,steel,6);
    }
    s.hoop(p+Y*.202,X,Z,.142,.012,steel,14);
}
void cup(Set&s,V p,float h,int seed){
    M c=seed%3?ivory:M(V(.167,.315,.289),ENAMEL);
    s.cyl(p,p+Y*h,.34*h,c,13,.528*h);
    s.cyl(p+Y*h,p+Y*(1.024f*h),.457*h,M(V(.137,.052,.019),GLASS),12);
    s.hoop(p+X*(.53f*h)+Y*(h*.575f),X,Y,h*.245f,.009,c,12,4);
    s.cyl(p-Y*.022,p,.849*h,ivory,12,.947*h);
}
void riceLight(Set&s,V p,int id){
    V c=id%2?V(2.634,1.23,.398):V(2.841,1.634,.713);
    s.line(p,p+Y*.485,.008,iron,5);
    s.cyl(p+Y*.156,p+Y*.223,.034,tar,8);
    s.cyl(p,p+Y*.165,.203,M(V(.263,.056,.019),ENAMEL),18,.035);
    s.cyl(p-Y*.014,p,.208,ivory,18);
    s.ell(p-Y*.035,{.069,.088,.069},M(c*2.7,GLOW),13);
    s.light(p-Y*.087,c*.54f,.32,2.27);
}
void cafe(Set&s,V p,float w){
    Rnd g(67891);
    M dark{V(.042,.131,.113),DARKTILE},red{V(.444,.052,.022),PAINT},wall{V(.463,.563,.457),TILE2};
    s.box(p+Y*1.393-Z*2.806,{w-.265f,2.79,.129},wall);
    s.box(p+Y*.48-Z*2.69,{w-.262f,.963,.175},dark);
    for(int j=0;j<3;j++){
        V a=p+X*((j-1)*1.718f)-Z*1.236;
        s.cyl(a,a+Y*.736,.044,steel,11);
        s.cyl(a+Y*.717,a+Y*.781,.417,M(V(.647,.63,.493),ENAMEL),24);
        for(int k:{-1,1})stool(s,a+X*(k*.513f));
        cup(s,a+X*.172+Y*.785,.106f,14+j);
        s.cyl(a-X*.023+Y*.783-Z*.137,a-X*.023+Y*.983-Z*.137,.044,M(V(.476,.018,.008),PLASTIC),9,.041);
        s.box(a-X*.139+Y*.834-Z*.163,{.113,.098,.084},ivory);
        riceLight(s,a+Y*2.203,j);
    }
    V counter=p-X*(w*.287f)-Z*.215;
    s.box(counter+Y*.497,{2.337,.979,.638},dark);
    s.box(counter+Y*1.041,{2.405,.094,.739},steel);
    s.box(counter+Y*.882+Z*.341,{2.3,.148,.071},red);
    for(int j=0;j<4;j++){
        float dx=-.856f+j*.559f;
        s.cyl(counter+V(dx,1.093,0),counter+V(dx,1.283,0),.155,steel,14,.151f);
        s.cyl(counter+V(dx,1.283,0),counter+V(dx,1.342,0),.154,steel,14,.036f);
        s.ell(counter+V(dx,1.359,0),{.037,.029,.037},tar,7);
    }
    V bar=counter+Y*2.021+Z*.163;
    s.line(bar-X*1.062,bar+X*1.034,.018,steel,7);
    for(int j=0;j<5;j++){
        V a=bar+X*((j-2)*.36f),b=a-Y*g(.25,.376);
        s.cable(a,a+Y*.074+Z*.069,a-Y*.126,.007,steel,7,4);
        M glaze{V(.465,.091,.017)*g(.726,1.152),ENAMEL};
        s.oval(b,X*.117,Y*.198,Z*.128,glaze,13);
        s.line(a-Y*.121,b+Y*.117,.027,glaze,7);
        for(int k:{-1,1}){
            V e=b+X*(k*.077f)-Y*.067;
            s.oval(e,X*.064,Y*.091,Z*.079,glaze,9);
            s.cyl(e,e-Y*.16+X*(k*.018f),.041,glaze,7,.018);
        }
    }
    for(int j=0;j<5;j++){
        V doc=p+V(.974f+.41f*j,1.864f,-2.692f);
        s.surf(doc,X*.168f,Y*.442f,M(V(.629,.561,.371),POSTER));
        const char* item[]={"奶茶","咖啡","多士","蛋撻","牛油"};
        sign(s,doc+Z*.005,X*.278f,-Y*.653f,item[j],V(.63,.567,.39),V(.38,.031,.006),1);
    }
    V signboard=p+V(w*.282f,1.57f,.293f);
    s.box(signboard,{1.39,.761,.125},M(V(.235,.024,.006),PAINT));
    sign(s,signboard+Z*.069,X*1.301,-Y*.473,"絲襪奶茶",V(.531,.059,.017),V(1.934,1.162,.418),0,true);
    s.light(signboard+Z*.168,V(.611,.066,.01),.431,2.446);
    person(s,counter+V(.312f,.07f,-.684f),1.928f,.984f,4,57,M(V(.442,.438,.358),FABRIC));
    stool(s,p+V(-1.944,.02,.665));stool(s,p+V(-1.059,.02,.676));
}
void dispensary(Set&s,V p,float w){
    M chest{V(.146,.078,.034),WOOD};Rnd g(7191);
    V shelf=p+V(.044,1.274,-2.191);
    s.box(shelf,{w-.36f,2.576,.39},chest);
    for(int j=0;j<8;j++)for(int i=0;i<18;i++){
        V d=shelf+V((i-8.5f)*(w-.413f)/18,.127f+(j-4)*.273f,.221);
        s.box(d,{(w-.592f)/18,.241,.047},M(V(.209,.091,.028)*g(.68,1.21),WOOD));
        s.box(d+Y*.041+Z*.027,{.151,.057,.013},M(V(.662,.577,.373),POSTER));
        s.ell(d-Y*.041+Z*.04,{.022,.018,.015},brass,7);
    }
    V c=p+X*.28-Y*.042-Z*1.353;
    s.box(c+Y*.536,{3.861,1.118,.606},M(V(.169,.201,.136),PAINT));
    s.box(c+Y*1.143,{3.974,.065,.698},steel);
    for(int j=0;j<7;j++){
        V a=c+X*((j-3)*.474f)+Y*1.179;
        s.cyl(a,a+Y*.292,.113,ivory,16);
        s.cyl(a+Y*.292,a+Y*.357,.116,j%3?jade:brass,15,.095);
        s.box(a+Y*.17+Z*.113,{.072,.1,.013},M(V(.472,.081,.013),PAINTED));
    }
    person(s,c+Z*.522+X*.484+Y*.065,2.47f,.966f,2,86,M(V(.383,.453,.417),FABRIC));
    // Pharmacy cross and painted metal rim at the entrance.
    V c0=p+V(-w*.329f,2.119f,.354f);
    s.cyl(c0-Z*.142,c0,.318,iron,20);
    s.cyl(c0,c0+Z*.016,.293,M(V(.217,.336,.258),LAMP),20);
    s.box(c0+Z*.026,{.38,.136,.018},M(V(.084,2.186,.763),GLOW));
    s.box(c0+Z*.026,{.136,.38,.018},M(V(.084,2.186,.763),GLOW));
    s.light(c0+Z*.191,V(.068,.625,.287),.317,1.79);
}
void seafood(Set&s,V p,float w){
    Rnd g(8436);
    for(int j=0;j<3;j++){
        V a=p+X*((j-1)*1.725f)-Z*.112;
        s.box(a+Y*.307,{1.649,.614,.709},jade);
        for(int i=0;i<2;i++){
            V b=a+Y*(.914f+i*.69f);
            s.box(b,{1.572,.632,.669},M(V(.034,.319,.304),PANE));
            for(float k:{-.314f,.314f})s.box(b+Y*k+Z*.343,{1.623,.049,.072},steel);
            for(float k:{-.784f,.784f})s.box(b+X*k+Z*.333,{.043,.639,.049},iron);
            for(int k=0;k<5;k++){
                V f=b+V(g(-.664,.633),g(-.247,.242),.341f);
                s.ell(f,{.121,.039,.014},M(V(.178,.22,.16),PAINT),8);
                s.tri(f+X*.092,f+X*.172+Y*.06,f+X*.174-Y*.067,lead);
            }
            s.line(b+V(-.663,.25,.346),b+V(.659,.25,.346),.011,M(V(.466,1.766,1.438),GLOW));
        }
        riceLight(s,a+Y*2.421,j+1);
    }
}
}
void furnish(Set&s,V p,float width,int id){
    if(id==74)cafe(s,p,width);
    else if(id==219)dispensary(s,p,width);
    else if(id==211)seafood(s,p,width);
}
void taxi(Set&s){
    float t=s.t;
    V p{-6.612f-6.712f*t,-.067f,4.976f};
    if(p.x<cameraX-9||p.x>cameraX+38)return;
    vehicleStart=s.ts.size();
    M paintRed{V(.483,.022,.009),ENAMEL},shell{V(.624,.642,.599),ENAMEL},glass{V(.012,.028,.032),GLASS};
    auto box=[&](float x,float y,float z,float a,float b,float d,M m){s.box(p+V(x,y,z),{a,b,d},m);};
    s.bevel(p+Y*.66,{4.596,.614,1.694},.134,paintRed);
    s.bevel(p+Y*.412,{4.647,.197,1.72},.067,lead);
    s.bevel(p+V(-1.573,.956,0),{1.384,.128,1.638},.038,paintRed);
    s.bevel(p+V(1.789,.973,0),{1.026,.112,1.641},.041,paintRed);
    s.bevel(p+V(.218,1.522,0),{2.003,.096,1.423},.041,shell);
    V a=p-X*1.274+Y*.981,b=p-X*.776+Y*1.507,c=p+X*1.181+Y*1.503,d=p+X*1.677+Y*1.012;
    s.quad(a-Z*.804,a+Z*.804,b+Z*.675,b-Z*.675,glass);
    s.quad(c-Z*.676,c+Z*.676,d+Z*.797,d-Z*.797,glass);
    for(int side:{-1,1}){
        V w=Z*float(side);
        V A=a+w*.802,B=b+w*.678,C=c+w*.685,D=d+w*.802;
        s.quad(A,B,C,D,glass);
        for(auto v:vector<pair<V,V>>{{A,B},{B,C},{C,D},{A,D},{mix(A,D,.501f),mix(B,C,.449f)}})s.beam(v.first,v.second,.041,.045,steel);
        for(float x:{-1.5f,1.5f}){
            V q=p+X*x+Y*.304+w*.786;
            s.cyl(q-w*.103,q+w*.103,.317,tar,23);
            s.cyl(q+w*.104,q+w*.121,.213,steel,19);
            s.hoop(q+w*.123,X,Y,.172,.022,iron,19);
            for(int j=0;j<6;j++){
                V r=rot(X,Z,j*PI/3.f+timeS*18.63f);
                s.line(q+w*.139,q+w*.14+r*.155,.022,lead,5);
            }
        }
        box(.128,.595,side*.852,3.043,.052,.054,black);
        for(float x:{.043f,1.266f})box(x,.914,side*.855,.192,.037,.038,steel);
        s.ell(A+Y*.094+w*.143,{.118,.061,.125},shell,11);
        V door=p+V(-.441,.776,side*.864f);
        sign(s,door,X*(side*.422f),-Y*.204,"的士",V(.417,.017,.004),V(1.417,1.118,.862),0,false);
        box(-2.292,.789,side*.592,.063,.148,.374,M(V(2.217,2.596,1.917),GLOW));
        box(2.303,.832,side*.624,.049,.186,.354,M(V(4.813,.067,.017),GLOW));
        s.light(p+V(-2.401,.74,side*.591),V(1.652,1.785,1.314),.295,3.46);
    }
    box(.07,1.584,0,.622,.052,.273,iron);
    s.bevel(p+V(.076,1.703,0),{.566,.218,.221},.034,M(V(1.436,1.11,.717),LAMP));
    text3(s,"TAXI",p+V(-.153,1.758,.118),X*.448,-Y*.116,.019,M(V(.357,.053,.012),PAINT),.447);
    s.light(p+V(.1,1.86,.096),V(.681,.429,.142),.294,1.371);
    vehicleEnd=s.ts.size();
}
void cinema(Set&s,V p,float w){
    M wine{V(.188,.024,.018),PAINT},green{V(.059,.186,.154),TILE},creamTile{V(.55,.457,.296),TILE2};
    auto box=[&](float x,float y,float z,float a,float b,float c,M mat){s.box(p+V(x,y,z),{a,b,c},mat);};
    box(0,1.726,-2.321,w,3.533,.158,tar);
    box(0,.041,-.392,w,.083,4.413,M(V(.46,.43,.327),STONE));
    box(0,2.613,-.327,w,.158,4.132,creamTile);
    for(float k:{-1.f,1.f}){
        box(k*(w*.5f-.182f),1.782,-.613,.373,3.622,2.57,green);
        box(k*(w*.5f-.182f),1.358,.721,.281,2.727,.082,brass);
        box(k*(w*.5f-.182f),1.33,.776,.082,2.461,.066,M(V(1.519,.627,.157),GLOW));
        V a=p+V(k*1.677f,1.331f,-1.863f);
        s.box(a,{2.268,2.614,.132},wine);
        for(int i=-1;i<=1;i++){
            V r=a+X*(i*.797f);
            s.surf(r+Z*.069,X*.36,Y*.819,M(V(.114,.062,.039),PANE));
            s.box(r+Z*.163+Y*.002,{.034,1.932,.047},brass);
        }
        s.box(a+Y*1.039+Z*.081,{2.107,.058,.054},brass);
        s.light(a+Y*.863+Z*.754,V(1.416,.426,.08),.532,3.642);
        for(int i=0;i<2;i++){
            V q=p+V(k*(1.51f+i*.617f),.018,.691);
            s.cyl(q,q+Y*.896,.023,brass,9);
            s.cyl(q,q+Y*.047,.142,brass,14,.059);
            s.ell(q+Y*.919,V(.059),brass,10);
            if(i==0)s.cable(q+Y*.867,q+Y*.497+X*(k*.31f),q+Y*.867+X*(k*.617f),.035,wine,13);
        }
    }
    box(0,1.213,.265,1.366,2.423,1.443,green);
    box(0,1.602,1.012,1.197,.935,.052,M(V(.124,.066,.027),PANE));
    box(0,1.043,1.173,1.457,.091,.482,brass);
    box(0,2.202,1.032,1.395,.369,.086,wine);
    sign(s,p+V(0,2.187f,1.086f),X*1.092,-Y*.298f,"售票處",V(.218,.026,.011),V(1.629,.869,.221),0,true);
    s.light(p+V(.225f,2.178f,1.311f),V(1.245,.464,.137),.367,2.43);
    for(float x:{-.066f,.061f}){
        box(x,1.613,1.051,.019,.941,.028,brass);
    }
    for(float side:{-1.f,1.f}){
        V a=p+V(2.373f*side,1.491f,.438f);
        s.box(a,{.919,1.887,.106},brass);
        V bg=side<0?V(.153,.051,.028):V(.034,.104,.104);
        s.surf(a+Z*.059,X*.417,Y*.906,M(bg,SIGN));
        V sun=a+Z*.087+Y*.186;
        s.cyl(sun,sun+Z*.016,.296,M(side<0?V(.969,.419,.133):V(.649,.468,.238),LAMP),27);
        V m=a-Y*.307+Z*.109;
        for(int i=0;i<7;i++){
            float h=.122f+.483f*hsh(i,37);
            s.box(m+X*((i-3)*.114f)+Y*(h*.5f),{.104,h,.036},tar);
        }
        sign(s,a-Y*.571+Z*.089,X*.752,-Y*.277,side<0?"紅日":"海角",bg,V(1.036,.637,.261),1,true);
        s.light(a+Z*.231,V(.639,.363,.103),.283,1.349);
    }
    box(0,3.087,.913,w-.033f,.919,2.084,wine);
    V face=p+V(0,3.114f,1.969f);
    s.surf(face,X*(w*.491f),Y*.393,M(V(1.684,1.263,.67),LIGHTBOX,.396,face.y));
    sign(s,face+Z*.011-X*.819,X*3.946,-Y*.693,"星輝戲院",V(1.519,1.286,.774),V(.306,.044,.014),1,true);
    text3(s,"CINEMA",face+V(1.409,.144,.019),X*1.334,-Y*.281,.034,wine,.307);
    for(int i=0;i<23;i++){
        V q=p+V((i-11)*.267f,2.567,1.846);
        s.ell(q,V(.046,.058,.046),M(V(3.686,1.289,.296),GLOW),8);
        if(i%4==1)s.light(q-Y*.062,V(.426,.183,.052),.432,2.01);
    }
    s.light(face+Z*.191,V(1.284,.677,.213),.857,3.618);
}

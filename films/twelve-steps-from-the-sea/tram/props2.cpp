#include "set.h"
#include "letters.h"

void scooter(Set&s,V p,float a,int id){
    Rnd r(834+id);
    V D=rot(X,Y,a),R=rot(Z,Y,a),u=unit(Y+R*r(-.071,-.033));
    M body{id==1?V(.266,.037,.012):id==2?V(.349,.372,.289):V(.052,.088,.089),ENAMEL};
    auto q=[&](float x,float y,float z=0){return p+D*x+u*y+R*z;};
    auto box=[&](float x,float y,float z,float w,float h,float d,M m){s.box(q(x,y,z),D*w,u*h,R*d,m);};
    for(float j:{-.584f,.591f}){
        V c=q(j,.235);
        s.cyl(c-R*.056,c+R*.056,.153,lead,20);
        s.hoop(c,D,u,.18,.055,tar,23,8);
        s.hoop(c,D,u,.137,.013,steel,20);
        for(int k=0;k<8;k++){
            float th=k*PI*.25;
            s.line(c+R*.064,c+R*.064+(D*cosf(th)+u*sinf(th))*.14,.013,iron);
        }
        s.cyl(c+R*.061,c+R*.081,.048,steel);
        s.grid([=](float v,float y){
            float t=-.81f+2.01f*v,f=-1.f+2*y;
            return c+(u*cosf(t)+D*sinf(t))*(.284f-.047f*f*f)+R*(.087f*f);
        },13,7,body);
    }
    box(-.133,.292,0,1.005,.067,.338,iron);
    s.oval(q(-.454,.507),D*.479,u*.229,R*.236,body,20);
    s.oval(q(-.41,.724),D*.448,u*.123,R*.222,M(V(.033,.026,.023),PLASTIC),18);
    s.oval(q(-.537,.313,.165),D*.282,u*.101,R*.077,iron,12);
    s.oval(q(-.764,.277,.175),D*.211,u*.068,R*.064,steel,11);
    s.cyl(q(-.32,.32,.174),q(-.966,.346,.174),.0485,steel,11,.064);
    s.oval(q(-.871,.594),D*.038,u*.061,R*.166,M(V(.51,.014,.004),PLASTIC),13);
    box(-.867,.458,0,.028,.13,.236,M(V(.64,.59,.359),ENAMEL));
    for(int j:{-1,1}){
        s.line(q(.581,.251,j*.071),q(.433,.77,j*.071),.036,steel);
        s.line(q(-.579,.26,j*.104),q(-.423,.64,j*.104),.036,steel);
    }
    V c=q(.42,.68);
    s.oval(c,u*.407-D*.146,D*.084+u*.026,R*.258,body,16,14);
    s.oval(c+D*.048,u*.233-D*.082,D*.072+u*.031,R*.163,body,13);
    s.oval(q(.371,.981),D*.134,u*.134,R*.225,body,15);
    s.cyl(q(.451,.976),q(.494,.976),.107,steel,16,.088);
    s.cyl(q(.497,.976),q(.506,.976),.081,M(V(.481,.517,.408),GLASS),14);
    s.cyl(q(.312,1.014,-.365),q(.312,1.014,.365),.026,iron);
    for(int j:{-1,1}){
        V t=q(.33,1.267,.369*j);
        s.line(q(.308,1.045,.208*j),t,.009,steel);
        s.oval(t,u*.057,R*.084,D*.023,j<0?steel:tar,9);
        s.oval(q(.412,.933,.226*j),D*.036,R*.052,u*.032,M(V(.532,.132,.016),PLASTIC),9);
    }
    s.line(q(-.159,.067,.219),q(-.113,.328,.064),.026,iron);
    if(id!=1){
        s.oval(q(-.536,.876),D*.177,u*.162,R*.162,M(V(.44,.431,.331),ENAMEL),16);
        s.oval(q(-.427,.866),D*.1,u*.107,R*.133,iron,13);
    }
}
void crate(Set&s,V p,int seed){
    Rnd r(466+seed);
    M m{r()<.5?V(.48,.265,.043):V(.034,.131,.11),PLASTIC};
    s.box(p+Y*.034,{.576,.064,.397},m);
    for(int j:{-1,1}){
        for(int i=0;i<=7;i++){
            s.box(p+X*(.078f*i-.273f)+Y*.153+Z*.207*j,{.017,.285,.018},m);
            if(i<5)s.box(p+Z*(.093f*i-.186f)+Y*.152+X*.28*j,{.018,.283,.018},m);
        }
        for(float y:{.121f,.228f,.281f}){
            s.box(p+Z*.203*j+Y*y,{.581,.025,.02},m);s.box(p+X*.28*j+Y*y,{.026,.025,.427},m);
        }
    }
}

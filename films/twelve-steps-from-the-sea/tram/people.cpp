#include "set.h"
// Street and room extras. The Y rings follow gravity; joint lofts have a local frame.
namespace {
// Solve a hinge in the anatomical bend plane. Its end can be a planted
// ankle, a hand on the laundry hook, or a commuter resting on her knuckles.
V hinge(V a,V b,V pole,float first,float second){
    float span=max(.001f,len(b-a));
    V d=(b-a)/span;
    float u=min(first,(sq(first)-sq(second)+sq(span))/(2*span));
    V perp=unit(pole-d*dot(d,pole));
    return a+d*u+perp*sqrtf(max(0.f,sq(first)-sq(u)));
}
void limb(Set&s,V a,V b,float r,float R,M m,int seed,bool folds=false){
    V dir=unit(b-a),u=ortho(dir),v=cross(dir,u);
    s.grid([=](float i,float j){
        float x=i*2*PI;
        float f=sinf(PI*j);
        float taper=mix(r,R,j)*(1+f*.133f);
        if(folds)taper*=1+.069f*sinf(j*16+cosf(x)*3+seed)+.045f*sinf(j*37+x*3+.5*seed);
        return mix(a,b,j)+(u*cosf(x)+v*(sinf(x)*.92))*taper;
    },10,folds?9:4,m);
}
void umbrella(Set&s,V p,float a,int id){
    V u=rot(X,Y,a),w=rot(Z,Y,a);
    float gust=.024f*sinf(2.53f*s.t+p.x*.41f)+.013f*sinf(6.51f*s.t+id*.91f);
    V n=unit(Y+w*(.013f+.175f*hsh(id,81))+u*(.21f*(hsh(id,27)-.57f)+gust)-X*(.079f+gust));
    V xaxis=unit(cross(n,w)),zaxis=cross(xaxis,n);
    V top=p+n*(.632f+.071f*hsh(id,346));
    const V umbrellas[]={V(.018,.039,.064),V(.026,.071,.047),V(.177,.126,.117),V(.041,.038,.031),V(.156,.212,.227),V(.029,.027,.023),V(.109,.036,.027)};
    M co{umbrellas[id%7],SHADE,1};
    s.cyl(top-n*.928,top+n*.051,.0087,steel);
    s.cyl(top-n*1.012,top-n*.828,.023,tar);
    float ra=.48f+.175f*hsh(id,771),crown=.183f+.076f*hsh(id,523);
    int gores=id%4==0?10:8;
    float rot0=hsh(id,133)*2*PI+.024f*sinf(3.59f*s.t+id);
    for(int k=0;k<gores;k++){
        float slack=.022f+.039f*hsh(id,k,72);
        float tip0=hsh(id,k,87),tip1=hsh(id,(k+1)%gores,87);
        auto cap=[=](float u,float t){
            float b=rot0+(k+u)*2*PI/gores;
            V d=xaxis*cosf(b)+zaxis*sinf(b);
            float valley=sinf(u*PI),hem=t*t*t*t,tip=mix(tip0,tip1,u)-.5f;
            float wrinkle=valley*(.0063f*sinf(16*u+3*t+k)+.0048f*sinf(t*23+u*3));
            float wet=slack*valley*t*(.32f+.44f*hem);
            return top+d*ra*t*(1-.069f*hem*valley+.023f*tip*hem)
                   -n*(crown*t*t+.041f*t+wet+(.033f*tip+wrinkle)*hem);
        };
        M m=co;m.c*=.83f+.24f*hsh(k,id);
        s.grid(cap,8,8,m);
        V tip=cap(0,1),last=top;
        for(int j=1;j<=7;j++){
            V q=cap(0,j/7.f)-n*.0038f;
            s.line(last,q,.0036,iron,4);last=q;
        }
        s.grid([&](float u,float v){return cap(u,.98f+.02f*v)+n*.0012f;},7,1,M(m.c*.61f,FABRIC));
        s.ell(tip,{.008,.009,.009},silver,6);
        s.line(top-n*.279,cap(.0f,.55f),.003,lead,4);
        if(tip.y<top.y-.31f&&tip0>.31f){
            float f=fract(2.17f*s.t+tip0);
            V drop=tip-Y*(.018f+.416f*f*f)-X*(.079f*f);
            s.line(drop,drop-Y*(.008f+.027f*f),.0023f,M(V(.092,.136,.146),GLINT),4);
        }
    }
    s.cyl(top,top+n*.048,.014,iron,7);
}
}
void person(Set&s,V p,float a,float sc,int pose,int id,M robe,float velocity,V grip){
    Rnd r(id*7591+343);
    bool seated=pose==1,walk=pose==3,window=pose==2,stoop=pose==4,reach=pose==5;
    float lift=reach?ss(9.478f,10.483f,s.t)-.43f*ss(10.769f,11.456f,s.t):0.f;
    // Stance covers 60% of a stride. In that interval the foot exactly
    // cancels the figure's street translation, including through the cut.
    float stride=(1.016f+.183f*hsh(id,3))*sc;
    float cycle=walk?fract(s.t*abs(velocity)/stride+hsh(id,133)):0;
    float phase=cycle*2*PI,step=walk?cosf(phase+.03f):0;
    float side=walk?.024f*sinf(phase-.11f):0;
    float slouch=hsh(id,182),mood=hsh(id,12);
    bool doze=seated&&mood<.273f,watch=seated&&mood>.648f;
    float sway=seated?.012f*sinf(5.3f*s.t+.81f*id):0;
    bool longhair=(id%2==1);
    V right=rot(X,Y,a),front=rot(Z,Y,a),R=right*sc,U=Y*sc,D=front*sc;
    auto local=[&](float x,float y,float z){return p+R*x+U*y+D*z;};
    float hipY=seated?.547f:walk?.914f-.019f*cosf(2*phase-.24f):.93f;
    float bend=reach?.214f-.04f*lift:seated?(doze?.41f:watch?.042f:.181f)+.121f*slouch+sway
               :stoop?.72f:walk?.077f+.102f*mood+.024f*cosf(2*phase):.048f;
    V hip=local(side,hipY,0);
    V spine=U*cosf(bend)+D*sinf(bend)+R*(seated?sway+(doze?.136f:-.036f):-.49f*side);
    V normal=D*cosf(bend)-U*sinf(bend);
    V chest=hip+spine*.472f;
    V neck=chest+spine*.079f;
    V face=front;
    if(window)face=rot(front,Y,-.47f-.24f*ss(.19f,1.9f,s.t));
    if(seated)face=rot(face,Y,(watch?.992f:-.21f)+.37f*(slouch-.5f)+1.8f*sway);
    if(walk)face=rot(face,Y,.33f*(slouch-.57f)+.055f*sinf(s.t*2.17f+id));
    float pitch=reach?.235f-.476f*lift:seated?(doze?.736f:watch?-.095f:.243f)+.22f*slouch+sway
                :window?.11f:walk?.086f+.251f*slouch+.033f*cosf(phase+.24f):stoop?.579f:.24f;
    face=face*cosf(pitch)-Y*sinf(pitch); V ear=unit(cross(Y,face)),up=cross(face,ear);
    V head=neck+U*(doze?.086f:.122f)+D*(seated?.042f+.094f*bend:stoop?.096f:.029f);
    M skin{V(.498,.239,.121)*r(.64f,1.16f),FLESH},hair{V(.027,.016,.012),HAIR};
    M pants{walk?V(.061,.059,.053):V(.045,.059,.068),FABRIC};
    M shoes{id%3==0?V(.298,.273,.212):V(.024,.018,.017),BLK};
    s.oval(hip,R*.171,U*.125,D*.12,pants,13);
    for(int j:{-1,1}){
        V k=local(.108f*j,seated?.543f:.509f,seated?.413f:.047f);
        V toe=local(.118f*j,.085f,seated?.422f+.098f*j:.082f*j);
        V joint=hip+R*(j*.087f)+D*(.021f*j*step);
        float flex=0;
        if(walk){
            float q=fract(cycle+(j<0?.5f:0));
            float swing=sat((q-.60f)/.40f);
            float advance=stride*(.30f-q+fade(swing));
            flex=.17f*(1-ss(0,.113f,q)+ss(.82f,1,q))
                 -.414f*ss(.467f,.622f,q)*(1-ss(.651f,.881f,q));
            float lift=.072f*sq(sinf(PI*swing))+.196f*max(0.f,-sinf(flex))+.084f*max(0.f,sinf(flex));
            toe=p+R*(j*(.089f+.014f*sinf(PI*swing)))+U*(.086f+lift)+X*copysignf(1,velocity)*advance;
            k=hinge(joint,toe,front+right*(.068f*j),sc*.453f,sc*.439f);
            s.shoes.push_back(toe+D*.053f);
        }
        limb(s,joint,k,.108f*sc,.081f*sc,pants,j*12+id,true);
        s.oval(k,R*.079,U*.087,D*.087,pants,8);
        limb(s,k,toe,.084*sc,.073*sc,pants,50+j+id,true);
        V axis=rot(D,Y,j*.103f);
        V d=axis*cosf(flex)+U*sinf(flex),sole=U*cosf(flex)-axis*sinf(flex);
        s.oval(toe+d*.059f-sole*.018f,R*.063,sole*.064,d*.143,shoes,12);
        s.oval(toe+d*.061f-sole*.061f,R*.066,sole*.026,d*.149,tar,10);
    }
    s.grid([=](float u,float t){
        u*=2*PI;
        float w=(.185f+.041f*ss(.4,.92,t)-.093f*ss(.93,1,t)-.021f*sinf(t*PI))*(.909f+.161f*slouch);
        float b=.123f+.018f*ss(.376,.762,t)-.063f*ss(.83,1,t);
        float q=1+.036f*cosf(12*u+6*t)+.044f*sinf(t*28+3*cosf(u)+.4f*sin(4*u));
        return hip+spine*(t*.626f-.106f+.017f*sinf(u*4)*(1-t))+(R*(cosf(u)*w)+normal*(sinf(u)*b))*q;
    },24,21,robe);
    limb(s,neck-spine*.111,head-U*.058,.066*sc,.062*sc,skin,5);
    s.oval(neck-spine*.063,R*.096,spine*.049,normal*.092,robe,12);
    s.oval(head,ear*(.085f*sc),up*(.113f*sc),face*(.096f*sc),skin,16);
    s.oval(head-up*(.062f*sc)+face*(.023f*sc),ear*(.063f*sc),up*(.064f*sc),face*(.077f*sc),skin,13);
    s.oval(head+face*(.095f*sc)-up*(.028f*sc),ear*(.015f*sc),up*(.033f*sc),face*(.026f*sc),skin,9);
    float crown=seated?(.061f+.046f*hsh(id,25)):.089f;
    s.oval(head+up*(.05f*sc)-face*(.014f*sc),ear*(.096f*sc),up*(crown*sc),face*(.11f*sc),hair,15);
    s.oval(head-face*(.055f*sc),ear*(.087f*sc),up*(.096f*sc),face*(.062f*sc),hair,12);
    if(longhair){
        V h=head-face*(.106f*sc)+Y*(.033f*sc);
        s.oval(h,ear*(.069f*sc),up*(.074f*sc),face*(.059f*sc),hair,11);
        for(int k=0;k<13;k++){
            V v=head+ear*(r(-.075,.075)*sc)-face*.033;
            s.cable(h,v+Y*r(.02,.12),v-Y*r(.038,.198),.008,hair,5,4);
        }
    }else if(seated&&slouch>.56f){
        V cap=head+up*(.089f*sc);
        M wool{V(.071,.052,.043),FABRIC};
        s.oval(cap,ear*(.105f*sc),up*(.058f*sc),face*(.121f*sc),wool,13);
        s.oval(cap+face*(.095f*sc)-up*(.021f*sc),ear*(.088f*sc),up*(.011f*sc),face*(.093f*sc),wool,11);
    }
    V hand;
    for(int j:{-1,1}){
        s.ell(head+ear*(j*.082f*sc)-up*.025,V(.017,.029,.018)*sc,skin,7);
        V eye=head+ear*(j*.036f*sc)+face*(.087f*sc);
        s.line(eye+ear*.012,eye-ear*.012,.006,hair);
        V shoulder=chest+R*(j*.184f)-D*(j*step*.034f)+U*(j*(seated?.026f*(mood-.5f):.007f*step));
        V elbow=shoulder-U*.284+R*(.031*j)+D*(.02f-.13f*step*j);
        V palm=hip-U*.108+R*(j*.23f)+D*(.037f-.226f*step*j);
        if(seated){
            palm=hip+R*(j*.081)+D*(.359f+.063f*slouch)+U*.086f;
            if(doze&&j==1)palm=head+face*(.042f*sc)-up*(.061f*sc)+ear*(.081f*sc);
            if(watch&&j==-1)palm=hip+D*.311f-R*.21f+U*.187f;
            elbow=hinge(shoulder,palm,-Y+right*(.456f*j)+front*.14f,.306f*sc,.278f*sc);
        }
        if(stoop){elbow=chest-U*.246+R*(j*.192f);palm=elbow+D*.224f-U*.188f-R*(j*.118f);}
        if(window&&j<0){
            elbow=chest+R*(j*.35f)-Y*.085f+D*.191;
            palm=elbow+Y*(.318f-.367f*ss(.25f,1.51f,s.t))+D*.227f;
        }
        if(reach&&j<0){
            float approach=ss(9.16f,9.91f,s.t);
            V onHook=grip-Y*(.387f-.239f*lift);
            palm=mix(shoulder+D*.305f-U*.252f-R*.045f,onHook,approach);
            elbow=hinge(shoulder,palm,-Y-right*.365f,.318f*sc,.287f*sc);
        }
        if(reach&&j>0){elbow=shoulder-U*.231+D*.149;palm=elbow+D*.212-R*.172+U*.083;}
        if(walk&&j>0){
            palm=chest+R*(.053f+.053f*slouch)+D*(.237f+.048f*mood)
                 -U*(.074f+.013f*cosf(phase*2+.44f));
            elbow=hinge(shoulder,palm,-Y+right*.176f,.294f*sc,.254f*sc);
            hand=palm;
        }
        s.oval(shoulder,R*.087,U*.087,D*.091,robe,10);
        limb(s,shoulder,elbow,.087*sc,.066*sc,robe,j+id,true);
        s.oval(elbow,R*.066,U*.064,D*.061,robe,9);
        limb(s,elbow,palm,.057*sc,.037*sc,(id%4==2||seated)?skin:robe,id,true);
        V u=unit(palm-elbow);
        V across=unit(cross(u,abs(dot(u,right))<.87f?right:Y));
        V span=unit(cross(across,u));
        s.oval(palm+u*.021f,span*(.038f*sc),u*(.057f*sc),across*(.025f*sc),skin,9);
        if((walk&&j>0)||(reach&&j<0)){
            for(int k=0;k<4;k++){
                V v=palm+U*((k-1.48f)*.0143f);
                s.cable(v-D*.018f,v+R*(.037f*j)+D*.046f,v-R*(.011f*j)+D*.026f,.0083f,skin,4,4);
            }
        }
        if(walk&&j<0&&id%3==0){
            V h=palm-U*.396;
            M bag{id%2?V(.413,.352,.317):V(.063,.123,.091),PLASTIC};
            for(int side:{-1,1})s.cable(h+D*.141,palm+R*.031*side+Y*.36,h-D*.141,.014,bag,10);
            s.oval(h, R*.101,U*.154,D*.163,bag,13);
        }
    }
    if(walk)umbrella(s,hand,a,id);
}

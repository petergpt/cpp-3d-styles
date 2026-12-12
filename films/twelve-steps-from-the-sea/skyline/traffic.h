#pragma once
#include "blocks.h"
namespace Lane{
struct Vehicle{
    V p;float length,width;
};
inline void taxi(Stage&g,V p,int heading,int seed,int type,float angle=0){
    // Values are the actual paint reflectances before street illumination.
    RNG r(seed);
    float yaw=angle+r(-.016f,.016f);V U=horizon(yaw)*heading,F=cross(U,Y);
    bool cab=type==0;
    V colors[]={V(.061,.084,.093),V(.42,.403,.36),V(.024,.084,.073),V(.111,.142,.149),V(.036,.049,.053)};
    M paint(cab?V(.723,.017,.009):colors[r.i(5)],PAINT,seed);
    M gloss(V(.015,.044,.052),FRESNEL,seed),rim(V(.171,.179,.176),PAINT);
    auto at=[&](float x,float y,float z){return p+U*x+Y*y+F*z;};
    auto block=[&](V q,float w,float h,float l,M m){g.block(q,U*w,Y*h,F*l,m);};
    auto outline=[&](float w,float l,float cut,float z){
        auto a=bevel(U,F,w,l,cut);for(V&v:a)v+=F*z;return a;
    };
    auto section=[&](const vector<V>&a,const vector<V>&b,float low,float high,M m){
        for(int i=0;i<8;i++)g.quad(p+a[i]+Y*low,p+a[(i+1)%8]+Y*low,p+b[(i+1)%8]+Y*high,p+b[i]+Y*high,m);
    };
    auto a=outline(1.73f,4.39f,.21f,0),b=outline(1.847f,4.65f,.192f,.03f),c=outline(1.731f,4.59f,.224f,.04f);
    section(a,b,.193f,.513f,paint);section(b,c,.513f,.874f,paint);
    for(int i=0;i<8;i++)g.tri(p+c[i]+Y*.876f,p+c[(i+1)%8]+Y*.876f,p+Y*.882f,paint);
    auto d=outline(1.639f,2.88f,.176f,-.211f),e=outline(1.409f,1.832f,.19f,-.261f);
    section(d,e,.88f,1.484f,gloss);
    for(int i=0;i<8;i++){
        g.wire(p+d[i]+Y*.88f,p+e[i]+Y*1.491f,.059f,paint);
        g.tri(p+e[i]+Y*1.489f,p+e[(i+1)%8]+Y*1.489f,p+Y*1.556f,cab?ivory:paint);
    }
    for(int k:{-1,1}){
        g.wire(at(k*.835f,.88f,-.21f),at(k*.716f,1.495f,-.21f),.097f,iron);
        g.wire(at(k*.921f,.566f,-2.03f),at(k*.921f,.566f,2.08f),.041f,rim);
        block(at(k*.962f,.973f,.741f),.185f,.113f,.207f,paint);
        for(float z:{-1.53f,1.51f}){
           g.cyl(at(.703f*k,.319f,z),at(.931f*k,.319f,z),.323f,rubber,11);
           g.cyl(at(.934f*k,.319f,z),at(.946f*k,.319f,z),.182f,rim,10);
        }
        V head=at(k*.586f,.666f,2.368f),tail=at(k*.621f,.642f,-2.321f);
        block(head,.421f,.144f,.05f,M(V(3.71,3.68,2.98),GLOW));
        block(tail,.444f,.181f,.068f,M(V(3.46,.053,.017),GLOW));
        g.spot(head+F*.058f,V(7.6,7.21,5.92),.114f,.351f);g.spot(tail-F*.055f,scarlet*2.13f,.105f,.21f);
        g.light(head+F*.63f,V(4.31,4.64,3.69),.37f,5.79f);
        g.light(tail-F*.33f,V(2.103,.069,.029),.41f,3.42f);
    }
    block(at(0,.513f,2.378f),.76f,.24f,.044f,iron);
    block(at(0,.482f,-2.347f),.54f,.128f,.019f,M(V(.826,.473,.028),PAINT));
    if(cab){
        V q=at(0,1.641f,-.16f);
        block(q,.552f,.214f,.291f,M(V(1.81,1.39,.782),GLOW));
        for(int j:{-1,1})g.label(q+F*(.156f*j),U*(j>0?-.489f:.489f),Y*.147f,u"TAXI",rgb(112,26,19),V(.94,.72,.367));
    }
}
inline void bus(Stage&g,V p,int heading,int seed,bool doubleDeck){
    V u=X*heading,f=Z*heading;RNG r(seed);
    int decks=doubleDeck?2:1;float h=doubleDeck?4.39f:3.13f,length=doubleDeck?10.32f:6.78f;
    float w=doubleDeck?2.446f:2.187f;
    M paint(V(.537,.482,.327),PAINT,seed),trim(doubleDeck?V(.026,.193,.126):V(.471,.029,.014),PAINT);
    auto at=[&](float x,float y,float z){return p+u*x+Y*y+f*z;};
    g.block(at(0,h*.5f+.112f,0),u*w,Y*(h-.223f),f*length,paint);
    g.block(at(0,.581f,0),u*(w+.082f),Y*.524f,f*(length+.097f),trim);
    g.block(at(0,h-.128f,0),u*(w+.096f),Y*.237f,f*(length+.127f),trim);
    for(int j:{-1,1}){
        for(float z:{-length*.326f,length*.327f})g.cyl(at(w*.409f*j,.397f,z),at((w*.5f+.058f)*j,.397f,z),.395f,rubber,10);
        for(int level=0;level<decks;level++){
            float y=1.627f+1.714f*level;
            int n=doubleDeck?8:5;
            for(int k=0;k<n;k++){
                float t=(k+.5f)/n-.5f;
                V q=at((w*.5f+.028f)*j,y,length*t);
                g.face(q,f*(length/n-.09f),Y*1.163f,M(V(.23,.372,.29)*r(.5f,1.44f),ROOM,seed+k*67+level,2,1,f));
                g.face(q+u*(.024f*j)+Y*.26f,f*(length/n-.093f),Y*.051f,iron);
                if(r.test(.77f)){
                    V s=q+u*(.046f*j)-Y*.17f+f*r(-.33f,.33f);
                    g.ell(s,V(.143,.174,.124),wire,7);
                }
            }
            V q=at(0,y,j*(length*.5f+.062f));
            g.face(q,u*(w-.17f),Y*1.19f,M(V(.069,.111,.108),FRESNEL,seed));
            g.face(q+f*(j*.042f),u*.075f,Y*1.17f,iron);
        }
        V a=at(.736f*j,.694f,length*.5f+.106f);
        V b=at(.813f*j,.67f,-length*.5f-.084f);
        g.spot(a,tube*4.2f,.154f,.23f);g.spot(b,scarlet*2,.137f,.23f);
        g.light(a+f*.57f,tube*1.1f,.421f,5.33f);g.light(b-f*.247f,scarlet*.429f,.371f,3.14f);
    }
    V sign=at(0,h-.448f,length*.5f+.112f);
    g.face(sign,u*(w*.73f),Y*.45f,M(V(.023,.018,.012),PAINT));
    g.label(sign+f*.026f,-u*(w*.701f),Y*.39f,doubleDeck?u"6 中環":u"3 九龍",V(1.79,.514,.074),V(.013,.009,.004),2);
    g.block(at(0,h+.13f,-1.14f),u*1.73f,Y*.23f,f*2.53f,zinc);
    g.face(at(0,h+.267f,-1.14f),u*1.47f,f*2.16f,M(V(.149,.163,.131),GRILLE,seed));
}
inline void brolly(Stage&g,V p,int seed,float size,V tint,V forward,float travel){
    RNG r(seed);int sides=8;
    V strideDir=un(forward),lateral=cross(strideDir,Y);
    float stride=size*(1.097f+.101f*h(seed,72));
    float cycle=travel/stride+h(seed,419);
    float sway=.028f*sinf(TAU*cycle);
    float shift=.019f*cosf(2*TAU*(cycle-.163f));
    V hip=p+(Y*(.887f+shift)+lateral*sway)*size;
    V shoulder=hip+(Y*.486f+strideDir*.047f-lateral*(.73f*sway))*size;
    float breath=.019f*sinf(g.s*1.63f+.389f*seed);
    V handle=shoulder+(Y*(.411f+breath)+strideDir*.094f+lateral*.053f)*size;
    V turn=un(Y+X*(r(-.19f,.147f)+.027f*sinf(1.43f*g.s+seed))+Z*(r(-.15f,.187f)+breath)
                 +strideDir*.043f);
    V u=ortho(turn),v=cross(turn,u);
    float a0=r(0,TAU)+.027f*sinf(g.s*1.37f+seed);
    auto canopy=[&](float rad,float theta){
        float a=theta+a0;
        float rib=cosf(theta*sides),edge=sin(.5f*theta*sides);
        float kink=sinf(theta*3.f+.81f*seed)*.022f+.008f*cosf(theta*13.f);
        float sag=.067f*sq(edge)*rad*(1.34f-.55f*rad);
        float shake=.009f*sq(rad)*sinf(5.26f*g.s+theta*4.f+seed);
        float l=rad*size*.618f*(.962f+.038f*rib+kink);
        return handle+(u*cosf(a)+v*sinf(a))*l+turn*(size*(.341f-.337f*rad*rad-.023f*rad*rib
               -sag+rad*kink+shake));
    };
    int sections=4;
    for(int j=0;j<sides*sections;j++){
        int panel=j/sections;
        float a=TAU*j/(sides*sections),b=TAU*(j+1)/(sides*sections);
        M paint(tint*(.824f+.274f*h(seed,panel,442)),CLOTH,seed+panel,3);
        for(int k=0;k<4;k++){
            float x=k*.25f,y=x+.25f;
            g.quadUV(canopy(x,a),canopy(y,a),canopy(y,b),canopy(x,b),paint,x,(j%sections)*.25f,.25f,.25f);
            if(j%sections==0)g.wire(canopy(x,a),canopy(y,a),.009f,iron);
        }
        g.wire(canopy(1,a),canopy(1,b),.013f,M(tint*.58f,CLOTH,seed));
    }
    V top=handle+turn*.341f*size;g.wire(top,top+turn*.064f,.029f,iron);
    V hand=handle-turn*(.581f*size);
    g.wire(top,hand-turn*.11f,.016f,rail);
    M coat(mix(V(.027,.05,.054),V(.157,.117,.086),r()),CLOTH,seed);
    g.oval(shoulder+Y*(.179f*size)+strideDir*.044f,lateral*(.106f*size),Y*(.141f*size),strideDir*(.121f*size),rubber,8,5);
    g.cyl(hip-Y*(.074f*size),shoulder,.174f*size,coat,8,.198f*size);
    g.oval(shoulder-Y*.048f,lateral*(.238f*size),Y*(.133f*size),strideDir*(.143f*size),coat,8,5);
    for(int j:{-1,1}){
        // In stance, ankle translation cancels the body's displacement. In
        // swing the knee folds ahead of the boot and the heel comes up first.
        float phase=fr(cycle+(j>0?.5f:0.f)),swing=sat((phase-.602f)/.398f);
        float off=(.301f-phase+sm(swing))*stride;
        float lift=.114f*sinf(PI*swing)*size;
        V a=hip+lateral*(.091f*size*j);
        V b=p+lateral*(.109f*size*j)+strideDir*off+Y*(.079f*size+lift);
        V leg=b-a;
        float bend=sqrtf(max(.000391f,sq(.449f*size)-.25f*len2(leg)));
        V knee=(a+b)*.5f+un(cross(lateral,leg))*bend;
        g.cyl(a,knee,.082f*size,rubber,6,.063f*size);
        g.cyl(knee,b,.066f*size,rubber,6,.044f*size);
        g.oval(b+strideDir*(.057f*size)-Y*(.031f*size),lateral*(.054f*size),Y*(.049f*size),
               strideDir*(.133f*size),rubber,7,4);
        V socket=shoulder+lateral*(j*.167f*size);
        V elbow=socket-Y*(.243f*size)+strideDir*(j>0?.083f*size:-.36f*off);
        V wrist=j>0?hand:elbow-Y*.218f+strideDir*(.06f-.23f*off);
        g.wire(socket,elbow,.133f*size,coat);g.wire(elbow,wrist,.103f*size,coat);
    }
}
inline void roadway(Stage&g,vector<Vehicle>&vehicles){
    for(int i=0;i<12;i++)for(int j=-3;j<=3;j++){
        V q{float(j)*17.f,0.f,6.f+i*18};
        g.face(q,X*17.001f,Z*18.001f,M(V(.082,.091,.089),STREET));
    }
    RNG r(73549);
    for(int side:{-1,1}){
        for(auto [lo,hi]:vector<pair<float,float>>{{-8,39},{50,80},{91,214}}){
            float len=hi-lo;
            g.box({side*5.79f,.069f,(lo+hi)*.5f},{2.73f,.14f,len},M(V(.174,.193,.181),TILES,357,.54f,.37f));
            g.box({side*4.518f,.126f,(lo+hi)*.5f},{.144f,.207f,len},M(V(.336,.32,.241),TILES,391,.44f,.26f));
            for(float z=lo+.6f;z<hi-1;z+=1.83f){
                V a{side*4.61f,.176f,z};pipe(g,a,a+Y*.946f,.061f,rail);
                for(float y:{.39f,.93f})g.wire(a+Y*y,a+Y*y+Z*1.81f,.052f,rail);
            }
        }
        for(float z=9;z<165;z+=r(18,25)){
            V base(side*5.39f,.13f,z);if(z>39&&z<50)continue;
            V top=base+Y*8.16f;
            g.cyl(base,top,.122f,rail,7,.079f);
            V arm=top-X*(side*1.94f)+Y*.464f;
            pipe(g,top,arm,.091f,rail);
            g.box(arm,{1.08f,.179f,.394f},iron);
            g.face(arm-Y*.096f,X*.902f,Z*.329f,M(bulb*1.74f,GLOW));
            g.spot(arm-Y*.079f,bulb*4.16f,.189f,.394f);
            g.light(arm-Y*.37f,bulb*5.41f,1.27f,12.89f);
            for(int j=0;j<2;j++){
                V q=base+Y*(2.58f+1.14f*j)+X*(side*.091f);
                g.box(q,{.61f,.923f,.043f},M(V(.176,.197,.159),POSTER,365+j));
            }
        }
        for(int i=0;i<41;i++){
            // Keep the population, storefronts and street lamps fixed as
            // people approach the kerb. Only their positions depend on time.
            float start=r(13,159),speed=r(.41f,1.11f);
            if(start>39&&start<50)continue;
            float span=side>0&&start<39?39.f-start:side<0&&start>50?start-50.f:180.f;
            float d=g.s*speed;
            float slow=min(.87f,span);
            if(d>span-slow)d=span-slow*expf(-(d-span+slow)/max(.001f,slow));
            V p(side*r(4.97f,5.93f),.16f,start+side*d);
            V colors[]={V(.037,.055,.076),V(.14,.164,.146),V(.22,.197,.129),V(.071,.133,.159),V(.126,.024,.017),V(.033,.052,.047)};
            brolly(g,p,6583+i+(side<0?273:0),r(.87f,1.13f),colors[r.i(6)],Z*side,d);
        }
    }
    brolly(g,{4.01f-g.t*7.37f,.063f,44.25f+g.t*1.43f},117,1.07f,V(1.08,.028,.009),V(-7.37f,0,1.43f),g.t*7.507f);
    brolly(g,{2.12f-g.t*6.08f,.063f,45.62f+.481f*g.t},357,.93f,V(.047,.126,.182),V(-6.08f,0,.481f),g.t*6.099f);
    brolly(g,{-3.8f+g.t*6.41f,.063f,43.98f},831,.89f,V(.431,.449,.361),X,g.t*6.41f);
    for(int j=0;j<2;j++){
        V p=V(j?4.24f:-4.3f,.16f,j?48.73f:39.4f);
        pipe(g,p,p+Y*3.66f,.094f,iron);g.box(p+Y*3.19f,V(.436f,1.139f,.261f),rubber);
        for(int k=0;k<3;k++){
            V a=p+Y*(3.54f-.345f*k)-Z*.163f;
            V c=k==0?V(6,.047,.009):k==2?V(.031,.23,.11):V(.147,.097,.018);
            g.ell(a,{.129,.137,.076},M(c,GLOW),9);
            if(k==0){g.spot(a-Z*.079f,c,.151f,.218f);g.light(a-Z*.167f,c*.26f,.32f,3.682f);}
        }
    }
    V crossCab(16.2f-5.53f*g.s,.021f,42.37f);
    taxi(g,crossCab,1,193,0,PI*.5f);vehicles.push_back({crossCab,1.96f,4.73f});
    V lampA(-2.43f,8.91f,46.34f),lampB(3.56f,8.68f,41.47f);
    g.light(lampA,V(6.91,13.21,14.35),1.67f,16.83f);
    g.light(lampB,V(16.37,8.94,4.91),1.92f,16.41f);
    g.light({-.713f,4.33f,44.16f},V(2.97,2.83,2.73),1.77f,8.44f);
    auto car=[&](float x,float z,int dir,int id,int type){
        V p{x,0,z};
        if(type<2)taxi(g,p,dir,id,type);else bus(g,p,dir,id,type==3);
        vehicles.push_back({p,type==3?10.71f:type==2?7.34f:4.84f,type>1?2.56f:1.95f});
    };
    car(-2.03f,16.3f+g.s*2.49f,1,847,0);
    car(-2.076f,29.61f+g.s*1.19f,1,36,1);
    car(-2.23f,52+g.s*3.97f,1,71,0);
    car(-2.11f,66.91f+g.s*4.27f,1,28,3);
    car(-2.14f,83.6f+g.s*3.71f,1,127,1);
    car(2.11f,37.41f-g.s*3.58f,-1,392,0);
    car(2.16f,58.41f-g.s*1.13f,-1,191,0);
    car(2.04f,68.28f-g.s*1.45f,-1,98,2);
    car(2.14f,79.66f-g.s*1.91f,-1,894,1);
    car(2.25f,101.76f-g.s*2.61f,-1,18,0);
    for(int j=0;j<9;j++)car((j%2?2.f:-2.f)+r(-.21f,.17f),113.7f+13.6f*j+g.s*(j%2?-3.f:3.68f),j%2?-1:1,390+j,r.i(3));
}
}

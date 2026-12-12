#pragma once
#include "raster.h"

static const V redBeacon=V(3.7,.078,.019), warmPier=V(2.91,.939,.243), quartz=V(1.582,2.32,2.87);
static const M darkSteel(rgb(11,22,27),PAINT),coolMetal(rgb(31,49,54),PAINT),tarnish(rgb(34,45,44),PAINT);
inline V officeTone(float f){
    V a[]={rgb(13,27,33),rgb(19,35,42),rgb(20,40,46),rgb(19,41,51),rgb(22,41,47),rgb(10,21,30),rgb(23,33,37),rgb(31,44,48)};
    return a[min(7,int(8*f))];
}
inline M office(int seed,int type=1,float occupancy=.47f,float story=3.86f,float bay=1.72f,V tone=-1){
   if(tone.x<0)tone=officeTone(h(seed,752));
   return M(tone,GLASS,seed,story,bay,{occupancy,float(type),0});
}
inline M home(int seed,float tall=3.12f,float bay=3.35f,float occupancy=.27f){
   return M(mix(rgb(16,30,35),rgb(42,54,56),h(seed,79)),WINDOWS,seed,tall,bay,{occupancy,h(seed,713),0});
}
inline void warning(Stage&g,V p,int seed,float power=1){
    V c=redBeacon*((.10f+.9f*blink(g.s,.48f,h(seed),.22f))*power);
    g.spot(p,c,.53f,1.6f);
}
inline void aerial(Stage&g,V p,float length,int seed,float d=.33f){
    g.wire(p,p+Y*length,d,darkSteel);RNG r(seed);
    for(int j=0;j<4;j++){
        V q=p+Y*(r(.38f,.99f)*length);float w=r(.6f,1.9f);
        g.wire(q-X*w,q+X*w,.12f,darkSteel);
        if(j%2==1)g.wire(q+X*w,q+X*w+Y*2,.23f,coolMetal);
    }
    if(length>8)warning(g,p+Y*length,seed,.61f);
}
inline void oblock(Stage&g,V base,V u,V v,float width,float depth,float height,M m){
    g.block(base+Y*(height*.5f),u*width,Y*height,v*depth,m);
}
inline void roofGear(Stage&g,V p,V u,V v,float w,float d,int seed,int count){
    RNG r(seed);
    for(int j=0;j<count;j++){
        V q=p+u*(r(-.4f,.4f)*w)+v*(r(-.36f,.36f)*d);
        float y=r(1.2f,5.3f);
        if(!j&&w>23)oblock(g,q,u,v,min(w*.37f,12.f),d*.29f,y*1.7f,M(rgb(19,31,36),SERVICE,seed));
        else if(j%4==2)g.cyl(q,q+Y*y,r(.87f,2.5f),coolMetal,7);
        else oblock(g,q,u,v,r(1.1f,4.3f),r(2.2f,5.6f),y,M(rgb(26,40,44),SERVICE,j+seed));
        if(j==1||r.test(.21f))aerial(g,q,r(4.2f,17),seed+j);
    }
}
// Floor plates are specified as individual profiles. The curtain wall retains world-scale bays.
inline void shell(Stage&g,V p,const vector<V>& outline,const vector<V>& top,M m,float height0,float height1,bool lid=true,int shift=0){
    int n=outline.size();float offset=0;
    for(int j=0;j<n;++j){
        int k=(j+1)%n;V a=p+outline[j]+Y*height0,b=p+outline[k]+Y*height0,c=p+top[k]+Y*height1,d=p+top[j]+Y*height1;
        float l=(len(b-a)+len(c-d))*.5f;
        if(dot(un(cross(b-a,Y)),g.cam.p-a)<0)g.quadUV(a,b,c,d,m,offset+shift,height0,l,height1-height0);
        if(lid)g.tri(p+Y*height1,d,c,M(m.c*.87f,ROOF,m.seed));
        offset+=l;
    }
}
inline vector<V> bevel(V u,V v,float x,float z,float cut){
    x*=.5f;z*=.5f;cut=min(min(x*.9f,z*.9f),cut);
    return {-u*(x-cut)-v*z,u*(x-cut)-v*z,u*x-v*(z-cut),u*x+v*(z-cut),u*(x-cut)+v*z,-u*(x-cut)+v*z,-u*x+v*(z-cut),-u*x-v*(z-cut)};
}
inline void cityTower(Stage&g,V p,float w,float d,float height,float ang,int seed,int type=-1){
    if(!g.visible(p+Y*height*.5f, .53f*sqrtf(w*w+height*height+d*d)))return;
    RNG r(seed);V u=horizon(ang),v=cross(u,Y);
    if(type<0)type=r.i(10);
    M m;
    if(type<4)m=home(seed,r(2.85f,3.39f),r(2.69f,3.68f),r(.15f,.45f));
    else m=office(seed,r.i(6),r(.16f,.62f),r(3.47f,4.21f),r(1.17f,2.35f));
    float cut=type==4?w*.18f:1.3f;
    int levels=(type==6||type==7||type==9)?(2+r.i(3)):1;
    float y=0;
    for(int i=0;i<levels;i++){
        float f=i==levels-1?height:height*(1-(levels-i-1)*.092f);
        auto a=bevel(u,v,w,d,cut);
        shell(g,p,a,a,m,y,f);
        if(type==7||type==9){
           for(float sign:{-1.f,1.f}){
                V q=p+u*(sign*(w*.5f-cut*.56f))-v*(d*.5f-cut*.32f);
                g.wire(q+Y*y,q+Y*f,.62f, M(rgb(48,65,74),PAINT));
           }
        }
        if((i!=levels-1||type==5)&&r.test(.61f)){
            V col=r.test(.73f)?V(.163,.322,.407):V(.541,.228,.11);
            g.face(p+Y*(f-.67f)-v*(d*.5f+.12f),u*(w-cut*2),Y*.58f,M(col,GLOW,seed));
        }
        w*=.87f;d*=.91f;y=f;
    }
    if(type==2||type==3){
        for(int j:{-1,1}){
            V q=p+u*(w*.34f*j)-v*(d*.49f);float l=height*r(.90f,1.f);
            oblock(g,q,u,v,w*r(.11f,.26f),3.83f,l,home(seed+51+j,3.1f,3.21f));
        }
    }
    roofGear(g,p+Y*height,u,v,w,d,seed,2+r.i(4));
    if(height>120&&r.test(.53f))warning(g,p+Y*(height+3)-v*(d*.5f),seed);
}
inline void towerIFC(Stage&g,V p){
    // 2 IFC: rounded corners, ribbed glass shafts, stepped luminous fingers at the summit.
    V u=horizon(-.18f),v=cross(u,Y);
    auto plate=[&](float w,float d){
        vector<V> a;
        for(int j=0;j<32;j++){
            float f=TAU*j/32;
            auto squircle=[](float x){return copysignf(powf(abs(x),.644f),x);};
            a.push_back(u*(squircle(cosf(f))*w)+v*(squircle(sinf(f))*d));
        }return a;
    };
    int seed=709;
    float y0=0,w0=41.6f,d0=36;
    for(int k=0;k<7;k++){
        float y1=std::array<float,7>{82,164,247,329,370,387,401}[k];
        float w1=w0-(k<4?1.57f:k==4?2.31f:3.4f),d1=d0-(k<4?.8f:2.51f);
        auto a=plate(w0,d0),b=plate(w1,d1);
        M m=office(seed,6,.51f,4.08f,1.68f,rgb(14,32,44));
        shell(g,p,a,b,m,y0,y1);
        for(int j=0;j<32;j++){
            if(dot(a[j],g.cam.p-p)<-8000)continue;
            V n=un(a[j]);V q=p+a[j]+n*.17f+Y*y0,t=p+b[j]+n*.17f+Y*y1;
            if(j%2==1||j<3||j>=30){
                g.wire(q,t,j%2?.96f:.58f,M(rgb(69,95,104),PAINT));
                g.wire(q+n*.18f,t+n*.18f,.26f,M(V(.231,.504,.658)*(k>3?1.f:.47f),GLOW,j));
            }
            int n2=(j+1)%32;
            V end=p+b[n2]+un(b[n2])*.29f+Y*y1;
            g.wire(t-Y*.61f,end-Y*.61f,k<4?1.8f:1.21f,coolMetal);
            g.wire(t,end,.37f,M(V(.214,.424,.452),GLOW));
        }
        y0=y1;w0=w1;d0=d1;
    }
    auto b=plate(w0,d0);
    g.cyl(p+Y*397,p+Y*404,19,M(rgb(22,47,55),SERVICE),22,16);
    for(int j=0;j<32;++j){
        V q=p+b[j]+Y*395;
        float dy=9.5f+7.5f*sq(sinf(PI*(j+.5f)/8))+1.62f*cosf(j*PI);
        V a=q+Y*dy+un(b[j])*2.41f;
        g.wire(q,a,2.73f,M(rgb(67,94,98),PAINT));
        g.wire(q+un(b[j])*.93f,a+un(b[j])*1.04f,1.17f,M(V(1.06,1.77,1.84),GLOW));
        if(j%8==4)warning(g,a,842,1.72f);
    }
}
inline void towerBOC(Stage&g,V p){
    // The four triangular shafts rise independently around a central core.
    V u=horizon(-.32f)*31.7f,v=cross(u,Y);
    V c[4]={-u-v,u-v,u+v,-u+v};
    float e[]={217,281,319,246};
    for(int j=0;j<4;j++){
        int k=(j+1)%4;
        V a=p+c[j],b=p+c[k],o=p;
        float bottom=min(e[j],e[k]);
        M m=office(1957+j,7,.27f,3.91f,1.55f,rgb(10,25,35));
        g.quadUV(a,b,b+Y*e[k],a+Y*e[j],m,0,0,len(b-a),bottom);
        g.quad(a,o,o+Y*318,a+Y*e[j],m);
        g.tri(a+Y*e[j],b+Y*e[k],o+Y*318,M(rgb(32,52,64),GLASS,385,3.92f,1.56f,{.04f,5,0}));
        auto edge=[&](V x,V y,bool hot=true){
             V dir=un(g.cam.p-(x+y)*.5f);g.wire(x+dir*.53f,y+dir*.53f,2.03f,M(rgb(67,85,89),PAINT));
             if(hot)g.wire(x+dir*.96f,y+dir*.96f,.79f,M(V(1.52,1.62,1.554),GLOW));
        };
        if(dot(un(cross(b-a,Y)),g.cam.p-a)<0){
            edge(a,a+Y*e[j]);edge(b,b+Y*e[k]);edge(a+Y*e[j],b+Y*e[k]);
            int segs=4;float span=bottom/segs;
            for(int n=0;n<segs;n++){
                float y=span*n;
                edge(a+Y*y,b+Y*(y+span),true);edge(b+Y*y,a+Y*(y+span),true);
                if(n%2==0)edge(a+Y*y,b+Y*y,false);
            }
        }
        edge(a+Y*e[j],o+Y*318);edge(o+Y*318,b+Y*e[k]);
    }
    for(int k:{-1,1}){
        V q=p+Y*314+u*(.13f*k)+v*.46f;
        g.cyl(q,q+Y*52,1.09f,coolMetal,6,.55f);
        g.wire(q+Y*4,q+Y*47,.4f,M(V(.93,.94,.78),GLOW));
        warning(g,q+Y*52,119,1.7f);
    }
}
inline void hongkongBank(Stage&g,V p){
    V u=horizon(.11f),v=cross(u,Y);
    oblock(g,p,u,v,67,44,176,office(607,3,.43f,3.74f,2.36f));
    for(int i=0;i<4;i++){
        V q=p+u*(20.2f*(i-1.5f))-v*23.4f;
        for(float j:{-1,1}){
            V a=q+u*(j*1.7f);
            g.cyl(a,a+Y*181,1.51f,M(rgb(56,72,73),PAINT),6);
            g.wire(a-v*1.6f,a+Y*181-v*1.6f,.38f,M(V(.26,.36,.397),GLOW));
        }
        for(int k=1;k<=5;k++){
            V a=q+Y*(k*33);
            if(i!=3){
                g.wire(a,a+u*20.2f,2.8f,coolMetal);
                g.wire(a,a+u*10.1f-Y*11,1.43f,M(rgb(65,79,82),PAINT));
                g.wire(a+u*20.2f,a+u*10.1f-Y*11,1.43f,M(rgb(65,79,82),PAINT));
            }
        }
    }
    g.label(p+Y*164-v*23,u*19,Y*5,u"HSBC",V(1.6,1.34,1.15),rgb(19,25,28));
}
inline void wheel(Stage&g,V p){
    V u=horizon(-.22f),v=cross(u,Y),o=p+Y*32;
    M strut(rgb(48,57,59),PAINT);
    for(float side:{-1.f,1.f}){
        for(float j:{-1.f,1.f})g.wire(o+v*(side*5),p+v*(side*8)+u*(j*12),1.7f,strut);
        g.rim(o+v*(side*1.7f),u,Y,28.5f,.84f,strut,72);
        g.rim(o+v*(side*1.7f),u,Y,27.3f,.41f,M(V(.99,.205,.101),GLOW),72);
    }
    g.rim(o-v*2,u,Y,28.62f,.83f,M(V(2.07,.075,.033),GLOW),72);
    g.cyl(o-v*6,o+v*6,3.14f,strut,16);g.spot(o-v*6.1f,V(3.64,.091,.015),1.27f);
    for(int j=0;j<42;j++){
        float a=TAU*j/42+.024f*g.s;V n=u*cosf(a)+Y*sinf(a);
        V q=o+n*28.5f;
        g.wire(o-v*3.4f,q-v*1.7f,.105f,M(rgb(92,79,69),PAINT));
        g.wire(o+v*3,q+v*1.7f,.103f,coolMetal);
        g.wire(q,q-Y*1.8f,.22f,strut);
        g.block(q-Y*1.27f,u*2.74f,Y*2.07f,v*3.3f,M(rgb(39,28,28),PAINT));
        g.face(q-Y*1.06f-v*1.71f,u*1.89f,Y*.96f,M(tableLight(h(j,412))*(.13f+h(j)*.53f),GLOW));
        g.spot(q-v*1.8f,V(1.17,.082,.031),.45f,.67f);
    }
}
inline void crane(Stage&g,V p,float h,float a,int seed){
    V u=horizon(a),o=p+Y*h;
    M steel(rgb(25,35,36),PAINT);
    for(int k:{-1,1})g.wire(p+X*(1.12f*k),o+X*(1.12f*k),.53f,steel);
    g.box(o+Y*1.2f,{6,3.4,2.9},steel);
    g.wire(o,o+Y*10,.62f,steel);
    V end=o+u*42;
    g.wire(o-u*13,end,.96f,steel);g.wire(o+Y*10,end,.33f,steel);g.wire(o+Y*10,o-u*13,.22f,steel);
    g.wire(end-u*6,end-u*6-Y*16,.18f,steel);
    warning(g,end,seed);warning(g,o+Y*10,seed);
}
inline void terminal(Stage&g,V p,float w,float d,float angle,int seed){
    RNG r(seed);V u=horizon(angle),v=cross(u,Y);
    oblock(g,p,u,v,w,d,2.7f,darkSteel);
    V front=p-v*(d*.5f+.11f);
    for(int k=0;k<2;k++){
        V q=p+Y*(2.75f+4.3f*k);
        oblock(g,q,u,v,w-1,d-2,3.76f,M(rgb(17,27,34),GLASS,seed+k,3.76,2.86,{.65f,3,0}));
        oblock(g,q+Y*3.79f,u,v,w+1.2f,d+1,.66f,M(rgb(49,57,54),PAINT));
        for(float x=2.3f;x<w-1;x+=4.6f){
            V a=front+u*(x-w*.5f)+Y*(2.86f+4.3f*k);
            g.wire(a,a+Y*4.1f,.51f,coolMetal);
            if(r.test(.48f))g.spot(a+Y*3.5f-v*.76f,tableLight(r())*r(3.12f,6.2f),.68f,1.5f);
        }
    }
    for(float i=-.5f;i<.49f;i+=.25f){
        V a=p+Y*11.33f+u*w*i,b=a+u*w*.25f;
        V t=(a+b)*.5f+Y*3.7f;
        for(float j:{-.5f,.5f})g.tri(a+v*d*j,b+v*d*j,t+v*d*j,M(rgb(38,54,60),PAINT));
        g.face((a+t)*.5f,v*d,t-a,M(rgb(34,51,52),ROOF));
        g.face((t+b)*.5f,v*d,t-b,M(rgb(29,46,47),ROOF));
    }
    for(int i:{-1,1}){
        V a=front+u*(w*.44f*i);
        g.cyl(a-Y*1.4f,a+Y*6,.98f,darkSteel,6);g.wire(a+Y*5,a+Y*11,.45f,coolMetal);g.spot(a+Y*11,warmPier*2,.62f,1);
    }
}
inline void quay(Stage&g){
    RNG r(7913);
    g.box({0,.85f,1580},{2300,3.8f,100},M(rgb(15,23,25),PAINT));
    g.box({0,2.96f,1563},{2300,.71f,70},M(rgb(39,48,49),PAINT));
    for(float x=-1010;x<1020;x+=r(4.9f,14)){
        float z=r(1534,1556);float y=r(4.4f,12);
        if(r.test(.28f)){
            g.cyl({x,3,z},{x,y,z},.26f,darkSteel,5);
            V p(x,y,z);V c=r.test(.72f)?warmPier:quartz;
            g.spot(p,c*r(3.7f,13.f),r(.71f,1.24f),.72f);
        }else{
            float w=r(3.2f,8.f);
            g.box({x,4.43f,z},{w,2.31f,3.86f},M(rgb(25,35,39),SERVICE));
            if(r.test(.72f)){
                g.face({x,5.18f,z-2},X*(w*.79f),Y*.73f,M(tableLight(r())*r(.12f,1.57f),GLOW));
            }
        }
        if(r.test(.65f)){
            V a={x,0,1528};g.wire(a,a+Y*4.1f,.79f,darkSteel);
        }
    }
    for(int j=0;j<2;j++){
        float z=1570+15*j,y=10+j*3;
        g.box({0,y,z},{2150,1.43f,11.5f},M(rgb(41,49,51),PAINT));
        g.box({0,y+1.1f,z-5.7f},{2150,.47f,.32f},coolMetal);
        for(int i=-27;i<28;i++)g.box({i*39.f,y*.5f,z},{2.74f,y,2.82f},coolMetal);
        for(int i=0;i<86;i++){
            float x0=r(-1080,1080),x=x0+(j?-1:1)*g.s*r(6,14),l=r.test(.24f)?10.31f:4.28f;
            V a{x,y+1.73f,z};
            g.box(a,{l,l>6?2.67f:1.34f,2.32f},M(r.test(.42f)?rgb(76,24,17):rgb(47,56,54),PAINT));
            g.spot(a+X*(l*.53f)-Z*1.29f,(j?redBeacon:quartz)*r(.4f,1.8f),.44f,.8f);
        }
    }
    terminal(g,{-529,0,1504},91,92,-.22f,938);
    terminal(g,{-403,0,1492},76,97,-.12f,752);
    terminal(g,{-298,0,1489},68,93,-.06f,392);
    terminal(g,{-208,0,1495},88,83,-.07f,511);
    terminal(g,{260,0,1506},73,73,.22f,281);
    wheel(g,{-77,2.74f,1543});
    for(int j=0;j<36;j++){
        V a={r(-980,980),3.14f,r(1564,1610)};
        float tall=r(9,27),w=r(14,44);
        cityTower(g,a,w,r(21,36),tall,r(-.36f,.36f),r.i(471293),4+r.i(5));
    }
}
inline void city(Stage&g){
    RNG r(984521);
    // The island rises in successive residential districts behind the waterfront.
    for(int k=0;k<8;k++){
        float z=2420+k*162;
        for(float x=-z*.62f;x<z*.62f;){
            float w=r(13,32),q=x+w*.5f;float d=r(16,33),dep=z+r(-52,52);
            float slope=ss(2340,3680,dep);
            float district=fb(q*.00341f,dep*.002f,153);
            float ridge=.31f+.69f*ss(.27f,.69f,district);
            float y=slope*(85+188*ridge)+35*ss(2600,3320,dep)*sinf(q*.0057f+.23f);
            float tall=r(57,165)*(1.19f-.37f*slope);
            cityTower(g,{q,2.3f,dep},w,d,tall+y,r(-.63f,.57f),r.i(143512),r.i(5));x+=w+r(1.17f,14);
        }
    }
    for(int k=0;k<6;k++){
        float z=1654+k*124;
        for(float x=-z*.58f;x<z*.58f;){
            float w=r(22,58),q=x+w*.5f,d=r(22,53),dep=z+r(-31,31);
            float tall=r(32,92)+k*r(9,25);
            float dir=q/dep;
            if(abs(dir+.224f)<.037f||abs(dir-.21f)<.03f)tall*=.65f;
            if(abs(dir)<.111f&&k<2)tall*=.59f;
            if(k==0)tall*=.65f;
            int id=r.i(945455);
            cityTower(g,{q,2.5f,dep},w,d,tall,r(-.52f,.48f),id,1+r.i(9));
            if(r.test(.036f))crane(g,{q,tall,dep},r(18,45),r(-.51f,.62f),id);
            x+=w+r(6,19);
        }
    }
    towerIFC(g,{-416,3,1861});
    towerBOC(g,{438,1,2099});
    hongkongBank(g,{179,3,1960});
    auto iconic=[&](float x,float z,float height,float w,float depth,float ang,M m,int label,V c){
        V u=horizon(ang),v=cross(u,Y);
        V p={x,2.91f,z};auto a=bevel(u,v,w,depth,3.1f);
        shell(g,p,a,a,m,0,height);
        roofGear(g,p+Y*height,u,v,w,depth,1045+int(x),7);
        V top=p+Y*height;
        g.block(top,u*(w+1.45f),Y*1.92f,v*(depth+1.5f),coolMetal);
        if(label==1){
            g.label(top-v*(depth*.5f+.62f)-Y*6.7f,u*(w*.68f),Y*6.85f,u"怡和大廈",c,rgb(25,39,43));
        }else if(label==2){
            g.label(top-v*(depth*.5f+.71f)-Y*6.6f,u*(w*.68f),Y*6.63f,u"太古",c,rgb(21,31,38));
        }
        if(label==3){
            for(int k:{-1,1}){
                V q=p+u*(k*(w*.5f-2.03f))-v*(depth*.5f-1.1f);
                g.wire(q,q+Y*height,.88f,M(V(.247,.43,.523),GLOW));
                warning(g,q+Y*(height+1),389);
            }
            g.face(top-v*(depth*.5f+.52f)-Y*1.8f,u*(w-5.f),Y*1.67f,M(V(.64,.85,.93),GLOW));
        }
    };
    iconic(-115,1837,178,54,44,-.223f,M(rgb(46,57,57),JARDINE,11574,3.53,3.28,{.34,2,0}),1,V(1,.721,.426));
    iconic(292,2016,280,62,55,.28f,office(630,2,.38f,4.26f,1.56f),3,quartz);
    iconic(-274,1818,188,47,51,.324f,office(491,3,.53f),0,quartz);
    iconic(-216,1841,175,42,48,.274f,office(492,3,.39f),0,quartz);
    iconic(-342,1833,158,43,44,.21f,office(493,3,.34f),0,quartz);
    iconic(-735,1898,208,54,54,-.14f,office(849,1,.42f),2,V(2.4,.297,.089));
    iconic(745,1924,221,59,64,.025f,office(632,3,.31f),0,quartz);
    for(int j=0;j<2;j++){
        V a{557+j*56.f,2.8f,1961.f+j*43};float y=168+j*14.f;
        cityTower(g,a,46,47,y,.39f,989+j,4);
        for(int k=0;k<4;k++){
            V u=horizon(.39f),v=cross(u,Y);
            auto b=bevel(u,v,52,52,12);
            shell(g,a,b,b,office(991+j,1,.29f,3.95f,1.45f,rgb(14,36,50)),y*.12f+k*33,y*.12f+k*33+22);
        }
    }
    quay(g);
}

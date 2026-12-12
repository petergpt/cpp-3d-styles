#pragma once
#include "central.h"
struct BoatPose{
    V p,u,y,v;
    float length,beam,scale;int key;
    BoatPose(V p,float a,float roll,float pitch,float sc=1,int seed=1):p(p),length(33.4f*sc),beam(8.74f*sc),scale(sc),key(seed){
        V first=horizon(a);u=un(first+Y*pitch);v=un(cross(first,Y)+Y*roll);y=un(cross(v,u));v=un(cross(u,y));
    }
    V operator()(float x,float h,float z)const{return p+scale*(u*x+y*h+v*z);}
};
inline BoatPose heroPose(Stage&g){
    float t=g.t,s=g.s;
    return BoatPose({-30.2f+44.7f*t,.042f+.123f*sinf(1.51f*s)+.044f*sinf(2.88f*s+.61f),152.f-t*23.1f},-.485f+.026f*sinf(.51f*s),
                    sinf(1.72f*s+2)*.0125f+.0035f*sinf(3.68f*s),.0032f+.0056f*sinf(1.53f*s+.98f),1,4);
}
inline void passenger(Stage&g,V p,V u,V y,V v,float tall,int seed,float sec){
    RNG r(seed);float lean=r(-.071f,.076f);
    float turn=.78f*(h(seed,425)-.5f)+.061f*sinf(.67f*sec+.14f*seed);
    V axis=u*cosf(turn)+v*sinf(turn),depth=v*cosf(turn)-u*sinf(turn);
    bool seated=tall<1.408f;
    float reach=(h(seed,418)-.5f)*.18f;
    V top=p+y*tall+u*(lean+reach)+depth*(seated?-.167f:-.046f);
    top+=u*(.019f*sinf(.97f*sec+seed)) + y*(.008f*sinf(2.11f*sec+.782f*seed));
    V skin=rgb(51,37,29)*r(.72f,1.64f),hair=rgb(8,11,12);
    V colors[]={rgb(11,21,29),rgb(62,68,61),rgb(80,30,18),rgb(17,39,40),rgb(27,31,32),rgb(19,23,26),rgb(92,82,63)};
    V coat=colors[r.i(7)]*r(.34f,1.16f);
    float w=r(.161f,.252f);V xx=axis*(1+.15f*sinf(seed)),xx2=depth*1.12f;
    V head=top-y*.124f+u*(.026f*sinf(sec*.83f+seed*3.35f));
    g.oval(head,xx*.103f,y*.13f,xx2*.11f,M(skin,PAINT),7,5);
    g.oval(head+y*.056f+v*.021f,xx*.112f,y*.091f,v*.13f,M(hair,CLOTH),7,4);
    if(r.test(.4f))g.oval(head+v*.074f-y*.06f,xx*.125f,y*.181f,v*.072f,M(hair,CLOTH),7,5);
    if(h(seed,77)<.17f){
        g.oval(head+y*.082f+depth*.122f,xx*.066f,y*.061f,depth*.068f,M(hair,CLOTH),7,5);
    }else if(h(seed,773)<.15f){
        g.oval(head+y*.071f,xx*.171f,y*.028f,depth*.169f,M(coat,CLOTH),8,4);
    }
    g.cyl(head-y*.11f,top-y*.336f,.065f,M(skin),6);
    g.oval(top-y*.57f,xx*w,y*.352f,v*.151f,M(coat,CLOTH),8,5);
    g.cyl(top-y*.47f,top-y*.937f,w*.83f,M(coat,CLOTH),7,w*.92f);
    for(float j:{-1.f,1.f}){
        V a=top+axis*(j*w*.82f)-y*.354f;
        V elbow=a+axis*(.074f*j)-y*.31f-depth*(seated?.124f:.041f);
        V wrist=elbow-axis*(j*.11f)-y*.17f-depth*.188f;
        if(h(seed,17)<.26f&&j>0){
            elbow-=depth*.11f;
            wrist=head-axis*.019f-y*(.153f+.031f*sinf(sec*1.27f+seed))-depth*.078f;
        }else if(seated)wrist+=y*.109f;
        g.wire(a,elbow,.123f,M(coat,CLOTH));
        g.wire(elbow,wrist,.09f,M(coat*.76f,CLOTH));
        g.oval(wrist,axis*.046f,y*.053f,depth*.047f,M(skin,PAINT),7,4);
        V hip=top+axis*(j*.079f)-y*.834f;
        V knee=seated?hip-depth*.356f+axis*.047f*j:mix(hip,p,.49f)-depth*.071f+axis*.051f*j;
        M legs(rgb(12,19,23),CLOTH);
        g.wire(hip,knee,.149f,legs);
        g.wire(knee,p+axis*(j*.127f)-depth*(seated?.344f:.044f),.119f,legs);
    }
    if(h(seed,417)>.614f&&!seated){
        V bag=top-axis*.191f-y*.804f-depth*.137f;
        M leather(rgb(45,32,23),CLOTH);
        g.oval(bag,axis*.114f,y*.162f,depth*.083f,leather,8,6);
        g.wire(top+axis*.134f-y*.32f-depth*.151f,bag,.034f,leather);
    }
}
inline void pennant(Stage&g,V anchor,V dir,V up,V ort,float width,float height,float s,float phase,int mode){
    int nx=28,ny=17;
    auto p=[&](float u,float v){
        float a=u*8.5f-s*9.3f+phase+v*1.3f,b=u*14.f+v*2.6f-s*15.8f;
        return anchor+dir*(width*u*(.962f+.033f*sinf(a)))+up*(height*(-v-.22f*u+.11f*u*sinf(a*1.2f+.5f*v)))
             +ort*(width*u*(.15f*sinf(a)+.064f*sinf(b)));
    };
    for(int i=0;i<nx;i++)for(int j=0;j<ny;j++){
        float u=i/float(nx),v=j/float(ny),du=1.f/nx,dv=1.f/ny;
        V col=mode==0?rgb(171,26,17):rgb(18,85,92);
        float radius=sqrtf(sq(u-.5f)+sq((v-.5f)*.68f));
        float angle=atan2f(v-.5f,u-.5f);
        if(radius<.092f+.052f*sinf(5*angle+radius*15)&&mode==0)col=rgb(207,197,173);
        g.quad(p(u,v),p(u+du,v),p(u+du,v+dv),p(u,v+dv),M(col,CLOTH,184));
    }
}
inline void ferry(Stage&g,const BoatPose& b,bool detail=true){
    RNG r(b.key*81917);
    V u=b.u*b.scale,v=b.v*b.scale,y=b.y*b.scale;
    auto line=[&](V a,V d,float w,M c){g.wire(a,d,w*b.scale,c);};
    auto block=[&](V p,float width,float ht,float depth,M m){g.block(p,u*width,y*ht,v*depth,m);};
    V enamel=rgb(94,116,119),deckIvory=rgb(121,139,138),wood=rgb(53,36,25);
    M cream(enamel,PAINT),pearl(deckIvory,PAINT),white(rgb(160,179,173),PAINT);
    M paleEdge(rgb(176,182,161),PAINT),jade(rgb(8,52,41),PAINT),jade2(rgb(10,71,50),PAINT);
    M black(rgb(7,15,17),PAINT),tire(rgb(6,10,12),PAINT),cedar(wood,PAINT);
    M vermilion(rgb(170,48,21),PAINT);
    M brass(rgb(111,82,45),PAINT),lead(rgb(58,74,77),PAINT);
    const int N=72;
    auto XY=[](float a)->pair<float,float>{
        float q=cosf(a),r=sinf(a);
        return {copysignf(powf(abs(q),.747f),q),copysignf(powf(abs(r),.531f),r)};
    };
    auto hull=[&](float a,float ht,float lng,float wd){
        auto [x,z]=XY(a);
        return b(lng*x,ht+.412f*q4(x),wd*z);
    };
    struct Band{float h,w,d;M m;};
    Band bands[]={
        {-1.51f,14.15f,3.26f,black},{-.14f,15.61f,3.77f,M(rgb(63,24,16),HULL)},
        {.06f,15.93f,3.88f,M(rgb(94,33,19),HULL)},{.67f,16.51f,4.14f,M(rgb(11,42,38),HULL)},
        {1.38f,16.67f,4.24f,M(rgb(10,66,49),HULL)},{1.42f,16.76f,4.37f,tire},
        {1.67f,16.77f,4.37f,black},{1.76f,16.69f,4.21f,jade2},{1.98f,16.54f,4.16f,jade},
        {2.01f,16.54f,4.18f,cream}
    };
    for(int i=0;i<N;i++){
        float a=TAU*i/N,an=TAU*(i+1)/N;V p=0,q=0;
        for(int j=0;j<(int)std::size(bands);j++){
            auto &k=bands[j];V A=hull(a,k.h,k.w,k.d),B=hull(an,k.h,k.w,k.d);
            if(j)g.quad(p,q,B,A,k.m);
            p=A;q=B;
        }
        g.tri(p,q,b(0,1.97f,0),cedar);
        // Stanchions and rounded guard rails follow the sheer at the two open ends.
        if(abs(cosf(a))>.65f){
            V t=hull(a,2.81f,16.41f,4.14f),t1=hull(an,2.81f,16.41f,4.14f);
            line(t,t1,.062f,pearl);line(mix(t,p,.5f),mix(t1,q,.5f),.039f,jade2);
            if(i%2==0)line(t,p,.054f,pearl);
        }
    }
    // Saloon below the promenade. Luminous end bulkheads sit several metres behind the passengers.
    // Recess the bulkhead so seated travellers and their bent knees fit
    // completely inside the lower saloon, behind the green weatherboard.
    block(b(0,2.93f,0),23.86f,2.26f,5.39f,black);
    for(int side:{-1,1}){
        V outside=v*side;
        for(int j=0;j<15;++j){
            float x=(j-7)*1.5f;
            float c=r(.17f,.81f);V glow=mix(V(.41,.92,.89),V(1,.614,.293),r());
            V q=b(x,3.09f,side*3.366f);
            g.face(q-outside*.619f,u*1.37f,y*1.51f,M(glow*c,DECK,872+j+side,0,0));
            if(side<0&&j%4==1)g.face(q+outside*.037f+y*.137f,u*1.337f,y*.088f,lead);
            if(side<0&&j%3==2)g.face(q+outside*.018f+u*.304f,u*.041f,y*1.41f,cedar);
            g.face(q+y*.63f+outside*.021f,u*1.18f,y*.056f,M(glow*2.3f,GLOW));
            g.face(q-y*.527f+outside*.022f,u*1.39f,y*.116f,cedar);
            if(detail&&side<0&&r.test(.87f))passenger(g,q-y*1.16f-outside*.231f+u*r(-.43f,.42f),u,y,v,r(1.27f,1.59f),173+j,g.s);
            line(q-u*.697f-y*.97f+outside*.39f,q-u*.697f+y*.89f+outside*.39f,.127f,cream);
        }
        V q=b(0,2.22f,side*3.885f);
        g.face(q,u*23.7f,y*.782f,jade2);
        g.face(q+y*.365f+outside*.041f,u*23.83f,y*.092f,cream);
        g.face(q-y*.34f+outside*.061f,u*23.83f,y*.126f,black);
        for(float x=-11.74f;x<=11.8f;x+=2.86f)line(b(x,1.67f,side*4.16f),b(x,3.99f,side*4.16f),.124f,jade2);
        for(int k:{-1,1}){
            V p=b(k*12.9f,2.79f,side*2.64f);
            g.face(p,u*1.52f,y*1.61f,M(rgb(89,92,76),PAINT));
            g.face(p+outside*.043f+y*.26f,u*.88f,y*.76f,M(V(.513,.298,.105),DECK,811+k));
            line(p-u*.68f-y*.81f,p-u*.68f+y*1.22f,.121f,cream);
            for(int i=0;i<3;i++){
                V a=b(k*(13.35f+i*.61f),2.05f,side*(2.56f-.43f*i));
                g.cyl(a,a+y*.43f,.135f,black,7);g.cyl(a+y*.39f,a+y*.46f,.186f,lead,7);
            }
        }
    }
    // Deep, rounded promenade eaves and rain gutter.
    auto slab=[&](float z,float w,float d,float ht,M body,M trim){
        V center=b(0,z+.5f*ht,0);
        for(int i=0;i<N;i++){
            float a=TAU*i/N,an=TAU*(i+1)/N;
            auto f=[&](float f){auto [x,y]=XY(f);return b(x*w,z+.054f*q4(x),y*d);};
            V A=f(a),B=f(an);
            g.quad(A,B,B+y*ht,A+y*ht,body);line(A+y*ht,B+y*ht,.057f,trim);
            g.tri(A+y*ht,B+y*ht,center+y*(ht*.5f),body);
        }
    };
    slab(3.94f,15.3f,4.36f,.245f,pearl,jade);
    slab(6.26f,15.17f,4.42f,.23f,pearl,jade2);
    // Promenade ceiling has small pools of fluorescents and darker seams between them.
    block(b(0,6.245f,0),24.51f,.13f,7.6f,M(rgb(125,116,83),PAINT));
    for(int j=0;j<13;++j){
        float x=(j-6)*1.78f;
        V glow=mix(V(1,.583,.223),V(.826,.985,.738),r(.0f,.51f));
        V q=b(x,5.29f,1.81f);
        g.face(q,u*1.76f,y*1.95f,M(glow*r(.19f,.97f),DECK,751+j,1,0));
        if(j%3==2)g.face(q-v*.07f-u*.328f+y*.12f,u*.54f,y*.57f,M(rgb(79,52,29),PAINT));
        if(j%4==1)block(q-v*.18f+y*.152f,.089f,1.6f,.17f,cedar);
        g.face(q-y*.62f-v*.041f,u*1.64f,y*.38f,cedar);
        g.face(q-u*.85f-v*.042f,u*.11f,y*1.95f,cedar);
        if(j%2==0)block(b(x,6.12f,-2.14f),1.43f,.083f,.134f,M(glow*3.61f,GLOW));
        if(j%3==0)block(b(x,5.27f,.41f),.135f,2.09f,1.05f,M(rgb(86,63,38),PAINT));
    }
    for(int j=0;j<24;j++){
        float x=(j-11.5f)*.865f;
        V a=b(x,4.53f,-1.04f);
        block(a, .073f,.696f,2.47f,M(rgb(49,33,21),PAINT));
        line(a-v*1.23f+y*.348f,a+v*1.23f+y*.348f,.056f,brass);
        if(!detail)continue;
        if(r.test(.66f))passenger(g,b(x+r(-.31f,.22f),4.21f,r(-2.49f,-.36f)),u,y,v,r(1.18f,1.45f),1485+j,g.s);
        if(r.test(.39f))passenger(g,b(x+r(-.31f,.22f),4.21f,r(-3.63f,-2.73f)),u,y,v,r(1.43f,1.79f),1672+j,g.s);
    }
    for(int side:{-1,1}){
        V outside=v*side;
        for(int j=-6;j<=6;++j){
            float x=j*1.91f;
            V a=b(x,4.12f,side*3.91f);
            line(a,a+y*2.19f,.112f,cream);
            line(a+y*1.81f,a+y*2.18f+u*.32f,.054f,cream);
            line(a+y*1.81f,a+y*2.18f-u*.32f,.054f,cream);
            if(j<6&&detail){
                V q=a+y*1.056f;
                for(int k=1;k<7;k++)line(q+u*(k*.272f),q+u*(k*.272f)-y*.951f,.027f,lead);
                if((j+1)%3==0){
                    g.face(a+y*.611f+u*.961f+outside*.05f,u*1.76f,y*.865f,M(rgb(27,79,65),CLOTH));
                }
            }
        }
        V edge=b(0,4.31f,side*3.982f);
        for(float h:{0.f,.394f,.826f}){
            line(edge-u*11.8f+y*h,edge+u*11.8f+y*h,h>.812f?.09f:.043f,h>.8f?cedar:cream);
        }
        // Side name boards and circular cork floats.
        V q=edge+outside*.106f+y*.326f;
        g.face(q,u*4.185f,y*.77f,M(rgb(137,158,147),PAINT));
        g.label(q+y*.058f+outside*.04f,u*3.79f,y*.59f,u"天星小輪",rgb(14,44,36),rgb(147,164,149));
        for(float x:{-10.36f,-6.89f,5.89f,9.92f}){
            V c=edge+u*x+outside*.174f+y*.61f;
            g.rim(c,u,y,.337f,.13f,vermilion,19);
            for(int k=0;k<4;k++){
                float a=k*PI*.5f+.271f;
                V d=u*cosf(a)+y*sinf(a);line(c+d*.271f+outside*.051f,c+d*.409f+outside*.051f,.133f,pearl);
            }
            if(detail){g.cable(c+u*.31f+y*.22f,c-u*.342f+y*.136f,.69f,.026f,brass);}
        }
        for(float x:{-12.8f,-9.74f,-3.76f,3.37f,9.64f,12.69f}){
            float z=side*(4.47f-1.08f*q4(x/13.f));
            V a=b(x,1.45f,z);
            line(a-u*.143f-y*.42f,a+u*.19f+y*.64f,.045f,brass);
            g.rim(a,u,y,.337f,.207f,tire,14);
            g.rim(a+outside*.048f,u,y,.427f,.022f,lead,14);
        }
        for(int k:{-1,1}){
            V q=b(k*12.54f,5.24f,side*2.69f);
            g.face(q,u*2.21f,y*2.09f,cream);
            for(int j:{-1,1})
                g.face(q+y*.37f+u*(j*.517f)+outside*.077f,u*.87f,y*.929f,M(rgb(24,43,42),DECK,931+j,2,0));
            line(q+y*.965f+outside*.161f-u*1.21f,q+y*.965f+outside*.161f+u*1.21f,.089f,jade);
            g.face(q-y*.347f+outside*.065f,u*1.85f,y*.103f,jade);
        }
    }
    // Twin wheelhouses, sloping windshields, green roofs, bell and navigation lights.
    for(int k:{-1,1}){
        V origin=b(k*11.86f,6.49f,0);
        block(origin+y*.511f,2.94f,1.038f,3.37f,cream);
        block(origin+y*1.24f,2.91f,.93f,3.2f,M(rgb(23,44,46),FRESNEL));
        block(origin+y*1.889f,3.46f,.185f,3.91f,jade2);
        block(origin+y*1.998f,3.18f,.068f,3.67f,cream);
        for(int i=0;i<3;i++){
            V a=origin+u*(i-1)*.946f+y*1.29f-v*1.64f;
            g.face(a,u*.85f,y*.863f,M((i==1?rgb(28,42,44):rgb(43,71,77)),DECK,917+k+i,2));
            if(i==1){g.face(a-v*.028f+y*.265f,u*.81f,y*.043f,M(rgb(69,102,103),PAINT));}
            if(i==2&&k==1)g.face(a-v*.032f-y*.34f,u*.38f,y*.128f,M(V(.46,.139,.036),GLOW));
            line(a-u*.465f-y*.51f,a-u*.465f+y*.51f,.083f,white);
            g.face(origin+u*(k*1.49f)+y*1.31f+v*(i-1)*1.04f,v*.91f,y*.83f,M(rgb(40,60,59),FRESNEL));
        }
        V a=origin+u*(k*1.39f)-v*1.59f;
        line(a+y*.722f,a+y*1.89f,.097f,white);
        g.spot(a+y*1.815f-v*.15f,k==1?V(.19,3.7,1.55):V(4.14,.217,.068),.062f,.35f);
        V nav=origin+y*2.04f;
        line(nav,nav+y*.46f,.06f,lead);g.spot(nav+y*.48f,V(1.63,1.56,1.12),.058f,.18f);
        if(k>0){
            line(nav-u,nav-u+y*2.39f,.069f,lead);line(nav-u+y*1.81f-v*.71f,nav-u+y*1.81f+v*.71f,.052f,white);
            line(nav-u+y*2.04f,nav+u*1.43f,.023f,lead);
        }
    }
    // Black stack with the white five-pointed star and two mushroom vents.
    V funnel=b(.53f,6.55f,0);V top=funnel+y*3.28f-u*.34f;
    g.cyl(funnel,top,1.06f,black,24,.92f);
    g.cyl(top-y*.26f,top+y*.016f,.96f,lead,22,.98f);
    g.cyl(top+y*.016f,top+y*.087f,.87f,tire,18);
    V logo=mix(funnel,top,.57f)-v*1.042f;
    for(int j=0;j<10;j++){
        auto star=[&](int j){float a=j*PI/5;return logo+(u*sinf(a)+y*cosf(a))*(j%2?.272f:.684f);};
        g.tri(logo,star(j),star(j+1),white);
    }
    for(float x:{-2.38f,2.79f,-6.43f,6.28f}){
        V a=b(x,6.51f,-.28f);float tall=abs(x)<4?1.67f:.68f;
        g.cyl(a,a+y*tall,.226f,cream,9,.317f);
        g.cyl(a+y*tall,a+y*(tall+.18f),.47f,jade2,9,.413f);
        g.oval(a+y*(tall+.16f),u*.439f,y*.173f,v*.439f,pearl,9,4);
    }
    for(float x:{-7.82f,-5.79f,4.84f,7.27f}){
        V a=b(x,6.72f,-2.29f);block(a,1.84f,.41f,.994f,cream);block(a+y*.218f,1.94f,.071f,1.08f,jade2);
        for(int k:{-1,1})line(a+u*k*.6f-v*.51f-y*.16f,a+u*k*.6f-v*.51f+y*.22f,.071f,lead);
    }
    V mast=b(-4.39f,6.5f,.06f);
    line(mast,mast+y*5.71f,.103f,lead);line(mast+y*4.17f-u*1.41f,mast+y*4.17f+u*1.37f,.084f,cream);
    line(mast+y*5.31f,b(-9.8f,6.73f,-2.8f),.016f,tire);line(mast+y*4.09f,b(8.2f,6.63f,2.79f),.017f,tire);
    g.spot(mast+y*5.73f,V(2.81,2.14,.93),.062f,.23f);
    pennant(g,mast+y*5.47f,-u,y,v,1.83f,1.01f,g.s,1,0);
    V stern=b(-16.18f,2.36f,0);
    line(stern,stern+y*3.95f-u*.48f,.077f,cream);
    pennant(g,stern+y*3.92f-u*.48f,-u,y,v,1.53f,.813f,g.s,.12f,1);
    for(float x:{-15.78f,15.78f}){
        V bow=b(x,2.51f,0);
        line(bow-v*1.27f,bow+v*1.27f,.1f,cream);
        g.spot(bow+y*.41f,V(2.71,1.68,.82),.072f,1.05f);
    }
}
inline void lighter(Stage&g,V p,float yaw,float scale,int seed){
    V u=horizon(yaw)*scale,v=cross(u,Y),y=Y*scale;RNG r(seed);
    auto block=[&](V p,float a,float b,float c,M m){g.block(p,u*a,y*b,v*c,m);};
    M white(rgb(126,145,143),PAINT),oxide(rgb(76,36,19),HULL),black(rgb(10,17,21),PAINT);
    // Rounded bilge and flared freeboard on the distant lighters, with a
    // broken sheer at either end instead of a rectangular waterline.
    for(int i=0;i<32;i++){
        auto side=[&](int j,float ht,float beam,float reach){
            float a=TAU*j/32.f,x=cosf(a),z=sinf(a);
            x=copysignf(powf(abs(x),.545f),x);
            z=copysignf(powf(abs(z),.54f),z);
            return p+u*(x*reach)+v*(z*beam)+y*(ht+.611f*q8(x));
        };
        V a=side(i,-.49f,2.74f,13.4f),b=side(i+1,-.49f,2.74f,13.4f);
        V c=side(i,2.26f,3.74f,15.84f),d=side(i+1,2.26f,3.74f,15.84f);
        V e=side(i,2.66f,3.91f,16.08f),f=side(i+1,2.66f,3.91f,16.08f);
        g.quad(a,b,d,c,M(rgb(12,25,28),HULL,seed));
        g.quad(c,d,f,e,oxide);
        g.tri(e,f,p+y*2.65f,black);
    }
    for(int i=0;i<10;i++){
        V at=p+u*(-12.94f+i*2.67f)+y*1.84f-v*3.81f;
        g.wire(at,at+y*.69f,.13f,white);
        if(i%3==1)g.oval(at,u*.301f,y*.32f,v*.12f,black,7,5);
    }
    for(int i=0;i<5;i++){
        V q=p+u*(5.6f*(i-1.98f))+y*3.23f;
        block(q,5.36f,1.14f,6.65f,M(rgb(47,38,30),SERVICE,i));
    }
    V q=p+u*10.24f+y*3.79f;block(q,7.32f,3.86f,6.31f,white);block(q+y*2.82f,6.59f,2.77f,5.17f,black);
    g.face(q+y*3.15f-v*2.63f,u*5.74f,y*1.12f,M(V(.43,.29,.13),DECK,seed));
    block(q+y*4.41f,7.11f,.28f,6.04f,white);
    g.wire(q+y*4.52f,q+y*9.32f,.24f,white);g.wire(q+y*8.33f-u*2.76f,q+y*8.33f+u*2.76f,.11f,white);
    g.spot(q+y*9.4f,V(1.19,.84,.41),.149f);
    g.spot(q+y*4.21f-v*3.19f,V(.12,2.04,1.04),.142f);
    for(int j:{-1,1}){
        V a=p+u*(15.4f*j)+y*2.82f;
        g.wire(a,a+y*2.23f,.22f,white);g.spot(a+y*2.21f,warmPier,.19f,.38f);
    }
}
// Narrow, more distant vessels have their own phase and encounter direction.
// The broken crest occupies a real strip of water around the tapered hull.
inline void channelWash(Stage&g,V p,float yaw,float scale,int dir,int seed,float strength){
    V u=horizon(yaw)*(scale*dir),v=cross(u,Y);
    for(int side:{-1,1})for(int lane=0;lane<2;lane++){
        int id=seed+lane*261+side*37;
        auto crest=[&](float d,float t){
            float x=16.96f-d;
            float broad=noise(d*.36f-g.s*1.47f,.24f*side,id);
            float fine=noise(d*1.19f-g.s*2.33f,t+.53f*side,id+1);
            float w=ss(0,2.91f,d),aft=ss(26,43,d);
            float z=(.43f+3.39f*w+.143f*d*(.25f+.75f*lane))*(1-.273f*aft);
            z+=t*(.47f+.059f*d)+.46f*broad+.31f*fine;
            float high=(.06f+.37f*gaussian((d-2.7f)*.39f)+.18f*aft)
                      *(.38f+.8f*fine+.41f*broad)*ss(69,34,d);
            return p+u*x+v*(side*z)+Y*(.022f+high*(1-.85f*sq(t)));
        };
        for(int j=0;j<107;j++){
            float d=.66f*j;
            float k=ss(0,2.3f,d)*ss(69,31,d)*(.13f+.847f*noise(d*.419f-g.s*.81f,.31f,id));
            M foam(rgb(137,168,172),FOAM,id,strength*k,5);
            g.quadUV(crest(d,-1),crest(d+.66f,-1),crest(d+.66f,1),crest(d,1),
                     foam,d,0,.66f,1);
        }
    }
}
// Broken Kelvin crests, a churned propeller race and separate parcels of spray.
// The crest is a travelling surface in the ferry's frame, not part of the water texture.
inline void wash(Stage&g,const BoatPose& b){
    float t=g.s;
    for(int side:{-1,1})for(int band=0;band<5;band++){
        int seed=184+band*37+side*79;
        bool bow=band<2,middle=band==2;
        float l=bow?42.f:middle?34.f:48.f;
        float step=bow?.075f:.117f;
        auto crest=[&](float d,float q){
            float x=(bow?16.78f:middle?15.7f:-12.41f)-d;
            float w=ss(0,2.62f,d),fade=ss(l,l*.37f,d);
            float f=noise(d*.84f-t*3.86f,q*1.39f,seed);
            float f2=noise(d*3.29f-t*8.15f,q*3.17f,seed+6);
            float j=.63f*f+.37f*f2;
            float eddy=noise(d*.186f-t*.681f,q*.56f+side,seed+45);
            float z=0,ht=0,width=0;
            if(bow){
                z=.78f+(3.21f+.34f*band)*ss(-.53f,4.7f,d)+d*(.144f+.087f*band);
                width=.76f+.037f*d+.49f*band;
                ht=(.176f+.682f*gaussian((d-2.31f)*.49f)+.234f*gaussian((d-6.8f)*.38f))*fade;
                float spill=noise(d*4.01f-t*12.7f,q*4.89f,seed+211);
                ht*=.612f+.689f*spill;
                z+=.206f*spill;
                if(band==1)ht*=.41f;
            }else if(middle){
                z=4.19f+.22f*ss(0,5,d)+.08f*sinf(.94f*d-t*4.27f);
                width=.47f+.17f*j;
                ht=(.25f+.14f*cosf(d*.51f-t*2.34f)+.34f*gaussian((d-27.6f)*.59f))*fade;
            }else{
                z=band==3?3.34f+.282f*d:1.27f+.121f*d;
                z+=(eddy-.5f)*(.76f+.161f*d);
                width=(1.32f+.118f*d)*(.326f+.91f*eddy);
                ht=(.39f+.26f*gaussian((d-4.2f)*.39f))*fade*(band==4?.77f:1);
                ht*=.23f+.81f*ss(.23f,.711f,eddy);
            }
            float stripe=.5f+.5f*sinf(2.46f*d-9.1f*t+f*3.46f+q);
            float lift=ht*(.22f+.81f*j+.45f*stripe)*w;
            z+=width*q+.53f*(j-.5f)+.33f*sinf(d*.84f-t*2.18f+side)*w;
            if(bow)z+=lift*(.29f+.22f*j);
            float elevation=lift*(1-q*q)+.147f*(j-.5f)-.011f;
            V p=b(x,elevation,side*z);
            return p;
        };
        constexpr int slices=8;array<V,slices+1> prev{},next{};
        for(int k=0;k<=slices;k++)prev[k]=crest(.05f,-1+2.f*k/slices);
        for(float d=step;d<=l;d+=step){
            for(int k=0;k<=slices;k++)next[k]=crest(d,-1+2.f*k/slices);
            for(int k=0;k<slices;k++){
                float amount=(middle?.85f:1.f)*ss(l,l*.31f,d)*ss(0,1.47f,d);
                float power=(.42f+.461f*noise(d*1.24f-t*4.3f,k*.61f,seed));
                float broken=noise(d*.231f-t*.767f,k*.21f,seed+45);
                if(band>=3){
                    amount*=.061f+.683f*ss(.276f,.716f,broken);
                    power*=.65f+.351f*broken;
                }else if(band<2)amount*=.43f+.61f*ss(.16f,.69f,broken);
                M m(rgb(161,190,186)*power,FOAM,seed,amount,float(band));
                g.quadUV(prev[k],next[k],next[k+1],prev[k+1],m,d-step,float(k)/slices,step,1.f/slices);
            }
            prev=next;
        }
    }
    RNG r(41717);
    for(int i=0;i<2170;i++){
        bool bow=i<1430;int side=r.test(.72f)?-1:1;
        float v=r(.39f,.88f),age=fr(t/v+r());
        float x=bow?r(12.63f,16.02f):r(-17,-13.6f),d=age*v;
        float z=bow?.81f+3.33f*ss(-.58f,4.7f,16.78f-x):r(1.83f,4.09f);
        float launch=bow?r(.73f,4.33f):r(.57f,3.16f);
        float up=(bow?.18f:.11f)+launch*d-4.91f*d*d;
        V a=b(x-d*r(2.13f,4.67f),up,side*(z+r(.3f,3.16f)*d));
        float radius=(.0076f+.033f*sq(r()))*(bow?1.f:.781f),power=r(.21f,.87f)*ss(1,.74f,age);
        if(up>0)g.spot(a,V(.431f,.566f,.57f)*power,radius,.053f);
    }
}

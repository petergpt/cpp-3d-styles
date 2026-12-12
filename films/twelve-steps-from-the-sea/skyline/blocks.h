#pragma once
#include "homes.h"
namespace Lane{
inline void blade(Stage&g,V center,V horizontal,V outward,float width,float height,std::u16string letters,V light,V board,int style,int seed){
    RNG r(seed);V u=un(horizontal),v=un(outward);
    if(dot(g.cam.p-center,v)<0)v=-v;
    if(dot(u,g.cam.r)<0)u=-u;
    float d=width*.169f;
    V U=u*width,H=Y*height;
    g.block(center,U,H,v*d,M(V(.134,.151,.141),PAINT,seed));
    V q=center+v*(.5f*d+.013f);
    g.face(q,U*.97f,H*.99f,M(board,SIGNBOX,seed));
    V neon=style==0?light:style==1?V(1.64,.559,.126):board;
    for(int k:{-1,1}){
        V a=q+U*(.483f*k);
        pipe(g,a-H*.491f,a+H*.491f,.058f,iron);
        V b=q+H*(.49f*k);
        pipe(g,b-U*.483f,b+U*.483f,.059f,iron);
    }
    for(int k:{-1,1}){
        V a=q+U*(.427f*k)+v*.044f;
        V b=q+H*(.47f*k)+v*.044f;
        bool inner=style==0||style==3;
        if(inner){
            g.wire(a-H*.468f,a+H*.468f,.03f*width,M(neon*.73f,GLOW));
            g.wire(b-U*.424f,b+U*.424f,.029f*width,M(neon*.64f,GLOW));
        }
    }
    float inkheight=min(height*.874f,width*.911f*letters.size());
    V centerGlyph=q+v*.049f;
    g.label(centerGlyph,U*.811f,Y*inkheight,letters,light,board,style==0?1:0,true);
    if(style==0){
        float off=inkheight*.5f;int j=0;
        for(char16_t ch:letters){
            float y=off-inkheight*(j+.5f)/letters.size();
            V p=centerGlyph+Y*y;
            for(int side:{-1,1}){
                V a=p+u*(side*width*.37f)-v*.051f;
                g.wire(a-Y*(width*.26f),a+Y*(width*.26f),width*.012f,drain);
            }
            ++j;
        }
        for(int side:{-1,1}){
            V p=q+u*(side*width*.323f);
            for(int i=0;i<3;i++){
                V a=p+Y*(height*(.447f-.026f*i))+v*.069f;
                g.wire(a-u*.071f,a+u*.071f,.021f,M(gold,GLOW));
            }
        }
    }
    for(int i=0;i<int(letters.size());i++){
        V p=q+Y*(height*(.41f-.82f*(i+.5f)/letters.size()));
        V c=style==2?board:light;
        g.light(p+v*.12f,c*(style==0?1.13f:.77f),width*.66f,width*4.5f);
        if(style==0)g.light(p-u*(width*.48f),c*.71f,width*.58f,width*3.24f);
    }
}
inline void projectingSign(Stage&g,int side,float z,float y,float width,float height,const std::u16string&text,V c,V backing,int style,int seed,float angle=0){
    V base(side*6.46f,y,z);
    V u=horizon(angle),v=cross(Y,u);
    V q=base-u*(side*(width*.59f+1.05f));
    for(int s:{-1,1}){
        V a=base+Y*(height*.394f*s);
        V b=q+Y*(height*.394f*s)+u*(width*.384f*side);
        g.wire(a+X*(side*.36f),b,.117f,iron);
        g.wire(a+Y*(s*.73f),b,.062f,rail);
        g.wire(a+Z*.45f,b+Z*.17f,.064f,rail);
        g.cable(a-Y*.11f,b,.287f,.031f,wire,8);
    }
    g.cable(base+Y*(height*.58f),q+Y*(height*.44f),.314f,.037f,wire,10);
    blade(g,q,u,v,width,height,text,c,backing,style,seed);
}
inline void hongKongPawnbroker(Stage&g,V center,float scale){
    V u=horizon(.19f)*scale,v=cross(Y,u),up=Y*scale;
    g.block(center,u*1.53f,up*2.71f,v*.213f,M(V(.118,.021,.01),PAINT));
    for(int k:{-1,1}){
        V q=center+up*(k*.97f);g.wire(q+u*.72f,q+u*2.04f,.114f,rail);
        g.wire(q+u*.72f,q+u*2.04f+up*.55f,.079f,iron);
    }
    g.label(center+v*.13f,u*1.38f,up*1.51f,u"押",V(3.12,.466,.062),V(.031,.003,.001),1);
    V border=V(.213,2.34,1.151);V a=center-up*1.23f+v*.18f;
    for(int k:{-1,1}){
        V p=a;
        for(auto offset:vector<V>{V(k*.56f,-.91f,0),V(k*.72f,-.53f,0),V(k*.72f,.81f,0),V(k*.91f,1.09f,0),V(k*.53f,1.47f,0),V(k*.32f,1.29f,0),V(.0f,.98f,0)}){
            V b=center+u*offset.x+up*offset.y+v*.18f;
            g.wire(p,b,.038f*scale,M(border,GLOW));p=b;
        }
    }
    g.light(center+v*.21f,V(2.26,.43,.11),1.31f,5.9f);
}
inline void shopfront(const Wall&w,float x,float span,float base,int idx,int seed){
    Stage&g=w.g;RNG r(seed);float ww=span-.23f;
    V colors[]={rgb(16,52,44),rgb(71,24,16),rgb(24,48,64),rgb(58,34,22),rgb(19,44,43)};
    V bg=colors[r.i(5)];
    V light=r.test(.46f)?bulb:tube;float f=r(.12f,.67f);
    bool closed=r.test(.22f);
    float awn=1.19f+r()*.69f;
    w.block(x-span*.5f,base*.46f,.26f,.29f,base,.68f,dirty);
    if(closed){
        w.panel(x,base*.394f,.07f,ww,base*.74f,M(V(.113,.16,.166)*r(.63f,1.41f),SHUTTER,seed,1));
        w.block(x,.137f,.384f,span,.198f,.83f,dirty);
        for(int i=0;i<3;i++){
            V p=w.at(x+r(-.31f,.31f)*span,r(.86f,1.79f),.094f+i*.017f);
            g.face(p,w.u*r(.18f,.42f),Y*r(.21f,.44f),M(V(.22,.18,.132),POSTER,seed+i));
        }
    }else{
        w.panel(x,base*.41f,.062f,ww,base*.76f,M(light*f,ROOM,seed,r.i(8),1,w.u));
        for(int j=-2;j<=2;j++)w.block(x+ww*.242f*j,1.51f,.155f,.057f,2.92f,.134f,iron);
        w.panel(x,.618f,.245f,ww,.89f,M(V(.131,.091,.051),TILES,seed));
        w.panel(x,2.71f,.215f,ww,.114f,M(light*.92f,GLOW));
        for(int j=0;j<3;j++){
            float u=x+span*r(-.39f,.39f);
            w.block(u,r(.28f,.46f),.64f,r(.46f,.98f),r(.43f,.82f),.55f,(j==1?timber:drain));
        }
        g.light(w.at(x,1.87f,.83f),light*(.87f+f),1.149f,6.52f);
        g.spot(w.at(x,2.77f,.451f),light*.71f,.063f);
    }
    float H=base-.569f;
    w.block(x,H,.39f,span-.054f,.941f,.62f,M(V(.122,.163,.147),PAINT,seed));
    std::u16string names[]={u"美華茶餐廳",u"永安藥房",u"南記冰室",u"新記燒臘",u"明興電器",u"利源五金",u"上海理髮",u"海記士多",u"永昌餅家",u"金華酒家"};
    V col=r.test(.28f)?scarlet:r.test(.54f)?gold:tube;
    bool rev=r.test(.36f);
    V board=rev?V(.47f,.51f,.38f)*r(.44f,1.27f):bg;
    V ink=rev?rgb(128,25,18):col*r(.51f,1.39f);
    if(closed){board=bg*.31f;ink=rgb(104,84,51);}
    w.panel(x,H,.71f,ww,.86f,M(board,SIGNBOX,seed));
    g.label(w.at(x,H,.73f),w.u*(ww*.91f),Y*.69f,names[(idx+r.i(10))%10],ink,board);
    if(r.test(.73f))awning(w,x,H-.543f,.45f,span-.14f,awn,seed,true);
    if(!closed)g.light(w.at(x,H,1.13f),(rev?board:ink)*.714f,.96f,4.53f);
}
inline void tank(Stage&g,V p,float r,float h,int seed){
    M steel(V(.324,.351,.327),PAINT,seed),aged(V(.112,.141,.127),PAINT,seed);
    g.cyl(p,p+Y*h,r,steel,22);
    for(int i=0;i<=9;i++){V q=p+Y*(h*i/9.f);g.cyl(q,q+Y*.041f,r+.037f,i%3==0?aged:steel,22);}
    g.cyl(p+Y*h,p+Y*(h+.216f),r*.97f,steel,22,r*.4f);
    g.cyl(p+Y*(h+.213f),p+Y*(h+.288f),r*.326f,aged,14);
    V q=p+X*r*.83f+Z*r*.57f;
    pipe(g,q,q+Y*(h+.53f),.087f,drain);pipe(g,q+Y*(h+.53f),q-X*.56f+Y*(h+.53f),.081f,drain);
    g.wire(q+Y*(h+.42f),q+Y*.16f,.04f,iron);
}
inline void antenna(Stage&g,V p,float height,float a,int seed){
    RNG r(seed);V u=horizon(a),v=cross(u,Y);
    M mat=r.test(.5f)?iron:zinc;
    pipe(g,p,p+Y*height,.043f,mat);
    for(int k=0;k<2;k++){
        V q=p+Y*(height-.37f-1.13f*k);float l=r(1.14f,2.29f);
        g.wire(q-u*l*.5f,q+u*l*.5f,.031f,mat);
        for(int i=0;i<9;i++){
            V a=q+u*((i/8.f-.5f)*l);float w=.49f-.023f*i;
            g.wire(a-v*w,a+v*w,.021f,mat);
        }
    }
    g.cable(p+Y*(height-.412f),p-u*1.37f+Y*.07f,.232f,.014f,wire);
    g.wire(p+Y*(height*.73f),p+u*2.36f,.013f,iron);
}
inline void roof(Stage&g,V p,float w,float d,int seed,bool hero){
    RNG r(seed);
    if(!g.visible(p,.67f*(w+d)))return;
    M curb(V(.267,.249,.214),BRICK,seed);
    M tar(V(.099,.114,.122),ROOF,seed);
    g.face(p+Y*.014f,X*w,Z*d,tar);
    for(int j:{-1,1}){
        V a=p+X*(j*(w*.5f-.094f))+Y*.287f,b=p+Z*(j*(d*.5f-.094f))+Y*.287f;
        g.box(a,V(.188f,.574f,d),curb);g.box(b,V(w,.574f,.188f),curb);
        g.box(a+Y*.329f,V(.234f,.082f,d+.11f),zinc);g.box(b+Y*.329f,V(w+.11f,.082f,.234f),zinc);
    }
    float sw=min(w*.46f,5.71f),sd=min(d*.39f,5.34f),rise=r(2.47f,3.71f);
    V a=p+X*(r(-.19f,.16f)*w)+Z*(d*.129f);
    g.box(a+Y*(rise*.5f),V(sw,rise,sd),M(V(.171,.184,.17),BRICK,seed));
    g.box(a+Y*(rise+.09f),V(sw+.27f,.178f,sd+.25f),curb);
    g.face(a-Z*(sd*.5f+.074f)+Y*1.098f,X*.961f,Y*2.19f,M(V(.042,.106,.098),PAINT,seed));
    g.face(a-Z*(sd*.5f+.086f)+Y*1.58f,X*.63f,Y*.53f,M(r.test(.57f)?V(.481,.283,.082):rgb(8,17,22),ROOM,seed,2,1,X));
    for(int i=0;i<2;i++)g.box(a+X*(sw*.13f)+Y*(2.21f+i*.079f)-Z*(sd*.5f+.18f),V(1.77f,.056f,.49f),iron);
    if(r.test(.63f)||hero){
        V p0=a-Z*(sd*.5f+.39f)+Y*2.29f;
        g.spot(p0,bulb,.081f);g.light(p0,bulb*.47f,.56f,4.74f);
    }
    float rr=min(sw*.26f,1.06f);
    tank(g,a+Y*(rise+.21f)-X*(sw*.16f),rr,r(1.26f,2.28f),seed);
    if(r.test(.68f)&&sw>3.65f)tank(g,a+Y*(rise+.21f)+X*(sw*.291f),rr*.79f,r(.91f,1.51f),seed+2);
    for(int k:{-1,1}){
        V L=a+X*(sw*.468f)+Z*(sd*.5f+.17f)+X*(k*.271f);
        pipe(g,L+Y*.27f,L+Y*(rise+1.03f),.052f,zinc);
    }
    for(float y=.31f;y<rise+.96f;y+=.29f){
        V q=a+X*(sw*.468f)+Z*(sd*.5f+.17f)+Y*y;g.wire(q-X*.29f,q+X*.29f,.051f,zinc);
    }
    for(int j=0;j<7;j++){
        float x=r(-.418f,.416f)*w,z=r(-.39f,.38f)*d;
        V q=p+X*x+Z*z;
        if(abs(q.x-a.x)<sw*.53f&&abs(q.z-a.z)<sd*.53f)continue;
        float rise=r(.49f,1.17f);
        if(j%3==2){
            g.cyl(q,q+Y*rise,.29f,drain,11);
            g.cyl(q+Y*rise,q+Y*(rise+.26f),.39f,zinc,11,.34f);
        }else{
            float tw=r(.9f,1.67f);
            g.box(q+Y*(rise*.5f),V(tw,rise,.731f),M(V(.243,.257,.218),PAINT,seed+j));
            g.face(q+Y*(rise*.5f)-Z*.386f,X*(tw*.931f),Y*(rise*.87f),M(V(.312,.317,.27),ACBOX,seed+j));
            g.box(q+Y*(rise+.046f),V(tw+.135f,.087f,.843f),zinc);
        }
        V start=q+X*.24f-Y*.013f;
        g.wire(start+Y*.44f,start+Y*.147f,.061f,drain);g.wire(start+Y*.147f,V(a.x,start.y+.147f,start.z),.061f,drain);
        g.wire(V(a.x,start.y+.147f,start.z),a+Y*.133f,.079f,drain);
    }
    if(hero||r.test(.93f)){
        V s=p-X*w*.368f-Z*d*.218f;
        float w2=min(3.8f,w*.35f),d2=min(4.04f,d*.38f);
        for(int k:{-1,1})for(int j:{-1,1}){
            V q=s+X*(w2*.45f*k)+Z*(d2*.46f*j);
            pipe(g,q,q+Y*(2.41f+.157f*j),.06f,iron);
        }
        V a=s+Y*2.43f;
        g.face(a,X*w2,Z*d2+Y*.33f,M(V(.086,.174,.213),SHUTTER,seed,0));
        g.face(a-Z*d2*.5f-Y*.22f,X*w2,Y*.23f,M(V(.131,.146,.151),PAINT,seed));
        for(int k=0;k<5;k++)flowerpot(g,s+X*(k*.51f-1.04f)-Z*d2*.436f,r(.36f,.97f),seed+k+145);
        if(r.test(.59f)||hero){
            g.wire(a-Y*.36f-X*.71f,a-Y*.36f+X*.73f,.053f,M(tube,GLOW));
            g.light(a-Y*.414f,tube*.96f,.64f,4.79f);
        }
    }
    antenna(g,a+Y*(rise+.189f)+X*sw*.32f+Z*sd*.237f,r(2.9f,5.77f),r(-.91f,.82f),seed);
    antenna(g,p-X*w*.419f+Z*d*.36f,r(3.46f,6.1f),r(-1.6f,1.4f),seed+435);
    if(hero||r.test(.63f)){
        V s=p+Z*d*.368f-X*w*.26f,e=s+X*(w*.68f);
        for(V a:{s,e})pipe(g,a,a+Y*2.31f,.052f,rail);
        laundry(g,s+Y*2.27f,e+Y*2.28f,Z,.21f,std::clamp(int(w*.74f),5,13),seed,.98f);
        for(int j=0;j<7;j++)flowerpot(g,s+X*(.92f*j)+Z*.58f,r(.31f,.67f),seed+851+j);
    }
}
inline void facade(const Wall&w,int levels,float H,float lobby,int type,M wall){
    Stage&g=w.g;RNG r(w.seed);
    float height=lobby+levels*H;
    int n=max(2,int(w.width/r(2.92f,3.83f)+.41f));float span=w.width/n;
    for(int k=0;k<n;k++){
        float x=(k+.5f)*span;
        if(g.visible(w.at(x,lobby*.5f,.93f),span+1.57f))shopfront(w,x,span,lobby,k,w.seed+k*79);
        for(int j=0;j<levels;j++){
            float y=lobby+j*H;
            V center=w.at(x,y+H*.5f,.48f);
            if(!g.visible(center,max(H,span)*1.21f))continue;
            float depth=dot(center-V(-10.44f,46.18f,-13.34f),V(.157f,-.496f,.853f));
            if(depth>116){
                bool busy=h(k,j,w.seed)<.37f;
                V c=busy?tableLight(h(j,k,w.seed))*h(k+397,j,w.seed)*.47f:rgb(10,23,28);
                w.panel(x,y+H*.544f,.049f,span*.783f,H*.54f,M(c,ROOM,w.seed+31*j+k,2,busy,w.u));
                continue;
            }
            apartment(w,x,y,span,H,j,k,type,w.seed+k*3157+j*5519,wall,depth<64);
        }
        if(k%2==0||k==n-1){
            float xx=k==n-1?w.width-.134f:k*span+.14f;
            float d=type==0?1.47f:type==2?.57f:1.12f;
            float base=r(.19f,1.02f);
            for(int j=0;j<2;j++){
                float a=xx+.119f*j;
                pipe(g,w.at(a,base,d),w.at(a,height+.41f,d),j?.058f:.109f,j?rail:drain);
                pipe(g,w.at(a,height+.41f,d),w.at(a,height+.41f,-.2f),j?.058f:.109f,drain);
            }
            for(int j=0;j<levels;j++){
                float y=lobby+j*H;
                w.rod(xx-.091f,y+.34f,d,xx+.21f,y+.34f,d,.071f,rail);
                if(r.test(.64f))g.cable(w.at(xx,y+H-.29f,d),w.at(xx+span*.92f,y+H-.39f,d+.16f),r(.21f,.73f),r(.019f,.042f),wire,9);
                if(r.test(.21f))w.block(xx,y+.76f,d+.09f,.333f,.521f,.173f,rail);
            }
        }
    }
    for(int j=0;j<=levels;j++){
        float y=lobby+j*H;
        w.block(w.width*.5f,y,.304f,w.width+.208f,.123f,.71f,wall);
        if(j==0||j==levels)w.block(w.width*.5f,y+.148f,.409f,w.width+.245f,.132f,.91f,dirty);
    }
    for(int k:{0,1}){
        float x=k?w.width-.061f:.062f;
        w.block(x,height*.5f,.197f,.188f,height,.487f,wall);
    }
}
inline void house(Stage&g,float x1,float x2,float z1,float z2,int levels,int seed,int type,bool detailedRoof=false){
    RNG r(seed);float step=r(2.872f,3.15f),lobby=r(3.91f,4.37f),height=lobby+levels*step;
    float w=x2-x1,d=z2-z1;
    V p{(x1+x2)*.5f,0,(z1+z2)*.5f};
    V paints[]={V(.341,.336,.275),V(.174,.236,.213),V(.227,.244,.216),V(.264,.204,.133),V(.201,.242,.255),V(.379,.246,.17),V(.49,.463,.355)};
    M wall(paints[r.i(7)]*r(.61f,1.11f),type==3?BRICK:TILES,seed,r(.078f,.187f),r(.061f,.134f));
    if(!g.visible(p+Y*height*.5f,(w+d+height)*.62f))return;
    g.box(p+Y*(height*.5f-.09f),V(w,height+.18f,d),wall);
    if(g.cam.p.z<z1)facade({g,{x1,0,z1},X,-Z,w,seed},levels,step,lobby,type,wall);
    if(g.cam.p.z>z2)facade({g,{x1,0,z2},X,Z,w,seed+72},levels,step,lobby,type,wall);
    if(g.cam.p.x<x1)facade({g,{x1,0,z1},Z,-X,d,seed+143},levels,step,lobby,type,wall);
    if(g.cam.p.x>x2)facade({g,{x2,0,z1},Z,X,d,seed+729},levels,step,lobby,type,wall);
    if(height<51.7f)roof(g,p+Y*height,w,d,seed+427,detailedRoof);
}
}

#pragma once
#include "dock.h"
namespace Lane{
const M wire(V(.018,.024,.023),PAINT),iron(V(.061,.071,.069),PAINT),zinc(V(.31,.36,.348),PAINT),
    drain(V(.171,.167,.136),PAINT),ivory(V(.615,.581,.489),PAINT),oxblood(V(.272,.033,.019),PAINT),
    jade(V(.024,.16,.119),PAINT),timber(V(.14,.071,.032),BRICK),rubber(V(.017,.018,.016),CLOTH),
    rail(V(.142,.175,.152),PAINT),brass(V(.38,.205,.061),PAINT),dirty(V(.121,.136,.124),TILES,22,.17f,.09f);
const V tube{1.18,1.96,1.798},bulb{2.83,1.328,.46},scarlet{3.36,.112,.036},gold{3.1,1.38,.216},jadeLight{.2,2.41,1.33};
struct Wall{
    Stage&g;V p,u,n;float width;int seed;
    V at(float x,float y,float z=0)const{return p+u*x+Y*y+n*z;}
    void panel(float x,float y,float z,float w,float h,M m)const{g.face(at(x,y,z),u*w,Y*h,m);}
    void block(float x,float y,float z,float w,float h,float d,M m)const{g.block(at(x,y,z),u*w,Y*h,n*d,m);}
    void rod(float x0,float y0,float z0,float x1,float y1,float z1,float d,M m)const{g.wire(at(x0,y0,z0),at(x1,y1,z1),d,m);}
};
inline void pipe(Stage&g,V a,V b,float d,M m,int steps=6){
    if(len2(a-b)<.00002f)return;
    if(d<.055f||dot(a-g.cam.p,g.cam.f)>61)g.wire(a,b,d,m);
    else g.cyl(a,b,d*.5f,m,steps);
}
inline void vine(Stage&g,V p,float size,int seed,int n=23){
    RNG r(seed);V plantTone=V(.052f,.135f,.04f)*r(.6f,1.32f);
    float sway=.114f*sinf(g.s*2.36f+seed*.27f);
    for(int j=0;j<n;j++){
        float a=r(0,TAU);V basis=horizon(a),left=cross(basis,Y);
        float ht=size*r(.23f,1.07f),out=r(.17f,.67f)*size;
        V tip=p+basis*out+Y*ht+X*(sway*ht);
        V stalk=mix(p,tip,.71f)+Y*.16f*out;
        if(j%3==0)g.wire(p,stalk,.017f*size,M(plantTone*.47f,FOLIAGE));
        float length=size*r(.24f,.57f),w=length*r(.17f,.376f);
        V a0=stalk,b=tip+basis*length*.34f-Y*length*.21f;
        V m=mix(a0,b,.43f)+Y*(length*.14f);
        V A=m+left*w,B=m-left*w;
        M leaf(plantTone*r(.48f,1.47f),FOLIAGE,seed+j);
        g.tri(a0,A,m,leaf);g.tri(m,A,b,leaf);g.tri(a0,m,B,leaf);g.tri(m,b,B,leaf);
    }
}
inline void flowerpot(Stage&g,V base,float size,int seed){
    RNG r(seed);float w=size*r(.22f,.34f),ht=size*r(.43f,.61f);
    M terra(V(.273f,.102f,.035f)*r(.6f,1.27f),BRICK,seed);
    if(r.test(.29f))terra=M(V(.34,.411,.313),PAINT,seed);
    g.cyl(base,base+Y*ht,w*.69f,terra,9,w);
    g.cyl(base+Y*ht,base+Y*(ht+.08f*size),w*1.07f,terra,9);
    vine(g,base+Y*(ht+.071f*size),size*r(.69f,1.35f),seed,14+r.i(16));
}
inline void laundry(Stage&g,V a,V b,V normal,float sag,int count,int seed,float scale=1){
    RNG r(seed);V across=b-a;float width=len(across);V u=un(across);
    auto cord=[&](float t){return mix(a,b,t)-Y*(4*sag*t*(1-t));};
    g.cable(a,b,sag,.016f,wire,15);
    V swatches[]={V(.73,.76,.654),V(.078,.175,.231),V(.293,.406,.372),V(.552,.163,.07),V(.762,.71,.544),V(.182,.195,.237),V(.758,.769,.721),V(.433,.04,.023)};
    for(int j=0;j<count;j++){
        float pos=(j+.46f+r(-.13f,.13f))/count;
        float garment=min(width/count*r(.67f,1.14f),r(.51f,.98f)*scale);
        float height=r(.62f,1.29f)*scale;
        V dye=swatches[r.i(8)]*r(.65f,1.15f);
        if(j==2&&seed%7==0)dye=V(.82,.042,.013);
        M m(dye,CLOTH,seed+j,r()<.14f?1:0);
        float phase=r(0,TAU);
        bool sleeve=r.test(.43f),trouser=!sleeve&&r.test(.31f);
        auto point=[&](float x,float y){
            float w=(x-.5f);
            if(sleeve)w*=.69f+.37f*ss(.34f,.24f,y)+.08f*ss(.58f,.95f,y);
            float a=phase+x*3.14f-y*3.64f+g.s*3.23f;
            float wiggle=.319f*sinf(a)+.127f*sinf(x*8.6f-y*4.41f+g.s*5.47f+phase);
            float folds=.042f*sinf(x*24.71f+.67f*y+phase)+.016f*sinf(x*42.31f+phase);
            float air=.24f+.34f*wiggle+.13f*sinf(g.s*2.09f+phase);
            return cord(pos+w*garment/width)+normal*(scale*(folds+air*y))+
                  u*(.071f*y*sinf(a)) - Y*(height*y*(.979f-.19f*air)+.035f*y*cosf(6.73f*x+phase)+y*y*wiggle*.137f);
        };
        int nu=12,nv=6;
        for(int ix=0;ix<nu;ix++)for(int iy=0;iy<nv;iy++){
            if(trouser&&iy>1&&ix==6)continue;
            if(sleeve&&iy>1&&(ix<1||ix>10))continue;
            float x=ix/float(nu),y=iy/float(nv),du=1.f/nu,dv=1.f/nv;
            g.quadUV(point(x,y),point(x+du,y),point(x+du,y+dv),point(x,y+dv),m,x,y,du,dv);
        }
        for(int s:{-1,1}){
            V p=cord(pos+garment*s*.36f/width);
            g.wire(p+Y*.053f,p-Y*.071f+normal*.019f,.025f,brass);
        }
    }
}
inline void compressor(const Wall&w,float x,float h,float z,float width,int seed,bool detailed){
    RNG r(seed);float ht=width*r(.55f,.71f),d=width*.401f;
    V paint=mix(V(.26,.252,.201),V(.541,.562,.501),r());
    M shell(paint,PAINT,seed);
    w.block(x,h,z+d*.52f,width,ht,d,shell);
    w.panel(x,h,z+d*1.04f,width*.936f,ht*.903f,M(paint,ACBOX,seed));
    w.block(x,h-ht*.53f,z+d*.56f,width*1.124f,.053f,d*1.27f,iron);
    if(!detailed)return;
    w.block(x,h+ht*.53f,z+d*.51f,width*1.04f,.037f,d*1.12f,zinc);
    for(int j:{-1,1}){
        float q=x+j*width*.36f;
        w.rod(q,h-ht*.53f,z+d*1.04f,q,h-ht*.99f,z,.041f,iron);
        w.rod(q,h-ht*.64f,z+d*1.04f,q,h-ht*.56f,z+d*1.04f,.046f,zinc);
    }
    V out=w.at(x+width*.522f,h+.052f,z+d*.56f);
    w.g.cable(out,out+w.u*r(.1f,.41f)-w.n*d*.5f+Y*r(-.42f,.29f),.19f,.043f,drain,8);
}
inline void laundryRack(const Wall&w,float xc,float y,float z,float width,int seed,float scale=.91f){
    RNG r(seed);float reach=r(.67f,1.18f);
    for(int side:{-1,1}){
        float x=xc+side*width*.48f;
        w.rod(x,y,z,x,y,z+reach,.043f,zinc);
        w.rod(x,y-.32f,z,x,y,z+reach*.76f,.034f,rail);
    }
    if(r.test(.73f))laundry(w.g,w.at(xc-width*.47f,y,z+reach),w.at(xc+width*.47f,y,z+reach),w.n,.08f,3+r.i(2),seed,scale);
    else w.rod(xc-width*.47f,y,z+reach,xc+width*.47f,y,z+reach,.026f,rail);
}
inline void awning(const Wall&w,float x,float h,float z,float width,float reach,int seed,bool vinyl=false){
    RNG r(seed);float slope=reach*r(.14f,.32f);
    V swatches[]={V(.076,.152,.143),V(.122,.182,.224),V(.283,.066,.041),V(.294,.291,.235),V(.097,.129,.127)};
    M m(vinyl?swatches[r.i(5)]:V(.217,.238,.224)*r(.57f,1.12f),vinyl?CLOTH:SHUTTER,seed,vinyl&&r.test(.57f)?1:0);
    V q=w.at(x,h,z),u=w.u*width,v=w.n*reach-Y*slope;
    w.g.face(q+v*.5f,u,v,m);
    w.g.face(q+v-Y*(vinyl?.098f:.024f),u,Y*(vinyl?.19f:.047f),m);
    for(int a:{-1,1}){
        V b=q+u*(.476f*a);
        w.g.wire(b,b+v,.041f,rail);w.g.wire(b+v,b-Y*slope*2.41f,.027f,rail);
    }
}
inline void tenant(const Wall&w,V p,float height,int seed,bool seated){
    Stage&g=w.g;RNG r(seed);V u=w.u,n=w.n;
    V clothes[]={V(.151,.202,.191),V(.437,.281,.129),V(.163,.099,.071),V(.033,.056,.06),V(.35,.336,.276)};
    M body(clothes[r.i(5)]*.53f,CLOTH,seed),head(V(.143,.07,.033),CLOTH,seed),hair(V(.012,.013,.012),CLOTH,seed);
    V q=p+Y*height;
    float turn=.046f*sinf(g.s*.96f+seed);
    V a=q-Y*.143f+u*turn;
    g.oval(a,u*.089f,Y*.123f,n*.101f,head,8,5);
    g.oval(a+Y*.054f-n*.023f,u*.107f,Y*.093f,n*.117f,hair,8,5);
    if(r.test(.48f))g.oval(a-Y*.041f-n*.077f,u*.112f,Y*.156f,n*.077f,hair,7,5);
    g.cyl(q-Y*.17f,q-Y*.31f,.058f,head,6);
    g.oval(q-Y*.511f,u*.229f,Y*.297f,n*.12f,body,9,6);
    g.cyl(q-Y*.458f,q-Y*.891f,.17f,body,8,.18f);
    for(int side:{-1,1}){
        V shoulder=q+u*(.176f*side)-Y*.339f;
        V elbow=shoulder+u*(.087f*side)-Y*.273f+n*.072f;
        V hand=elbow-u*(.136f*side)+n*.182f+Y*(.071f+.053f*sinf(g.s*1.48f+seed+side));
        g.wire(shoulder,elbow,.102f,body);g.wire(elbow,hand,.071f,head);g.ell(hand,V(.043,.052,.047),head,6);
        if(!seated)g.wire(q-Y*.836f+u*(side*.09f),p+u*(side*.114f),.13f,rubber);
    }
}
#include "dress.h"
inline void apartment(const Wall&w,float x,float floor,float span,float H,int level,int col,int type,int seed,M wall,bool full){
    Stage&g=w.g;RNG r(seed);
    float plinth=.12f;
    float outer=type==0?1.11f:type==1?.62f:type==2?.29f:.87f;
    float projection=outer*(.72f+.28f*h(w.seed,col));
    bool open=(type==0&&r.test(.86f))||r.test(.133f);
    float glassZ=open?.063f:projection;
    float ww=span*(open?.786f:type==2?.668f:.841f);
    float hh=H*(open?.706f:type==2?.491f:.587f);
    float floorToSill=open?.345f:H*(type==2?.302f:.248f);
    float y=floor+floorToSill+hh*.5f;
    bool busy=r.test(.42f+.17f*(h(w.seed,23)-.5f));
    int style=r.i(9);
    V tint=tableLight(r());
    if(type==2)tint=mix(tint,V(.46,.86,.91),.23f);
    float intensity=busy?r(.193f,1.11f):r(.007f,.021f);
    if(w.seed==817&&level==8&&col==4)intensity*=.51f;
    if(!busy&&r.test(.7f))intensity*=.14f;
    V light=tint*intensity;
    if(!busy)light=mix(light,rgb(9,22,26),.54f);
    if(!open&&projection>.34f){
        w.block(x,floor+H*.5f,projection*.47f,span*.966f,H-.092f,projection*.94f,wall);
        w.block(x,floor+.094f,projection*.51f,span*1.004f,.157f,projection*1.11f,dirty);
    }
    M frame=r.test(.28f)?zinc:r.test(.53f)?rail:iron;
    float back=glassZ+.011f;
    w.panel(x,y,back,ww,hh,M(light,ROOM,seed,float(style),busy?1.f:0.f,w.u));
    float edge=back+.051f;
    for(int side:{-1,1}){
        w.block(x+ww*.501f*side,y,edge,.075f,hh+.122f,.123f,frame);
        w.block(x,y+hh*.511f*side,edge,ww+.099f,.077f,.134f,frame);
    }
    int panes=2+(type==1||ww>2.47f)+(r.test(.21f));
    for(int j=1;j<panes;j++){
        float xx=x+(j/float(panes)-.5f)*ww;
        w.rod(xx,y-hh*.5f,edge,xx,y+hh*.5f,edge,.04f,frame);
    }
    if(r.test(.74f))w.panel(x,y+hh*.237f,edge+.026f,ww,.041f,frame);
    if(busy){
        V p=w.at(x,y+.18f,back+.34f);
        // Extended room spill warms the sill and the wall below the frame.
        g.light(p,light*(open?.76f:.53f),.894f,3.61f);
        V ledge=w.at(x+ww*(h(seed,14)-.5f)*.57f,y-hh*.323f,back+.38f);
        g.light(ledge,light*(open?.34f:.273f),.762f,2.73f);

        if(r.test(.41f)){
            float offset=r(-.19f,.19f);
            w.panel(x+offset,y+hh*.38f,back+.025f,min(ww*.57f,1.09f),.044f,M(tint*r(1.3f,2.81f),GLOW,seed));
        }
        if(full)livedIn(w,x,y,back,ww,hh,light,seed,style);
        if(full&&r.test(.281f)&&!(w.seed==817&&level==8&&(col==3||col==4))){
            float xx=x+r(-.27f,.31f)*ww+.118f*sinf(.91f*g.s+seed);
            bool sitting=r.test(.59f);
            V p=w.at(xx,y-hh*.5f-(sitting?.32f:.47f),back+.131f);
            tenant(w,p,sitting?1.31f:r(1.48f,1.76f),seed,sitting);
        }
    }
    w.block(x,y-hh*.5f-.068f,edge+.064f,ww+.214f,.098f,.282f,wall);
    if(open){
        float out=projection+.31f;
        w.block(x,floor+plinth*.5f,out*.5f,span+.04f,plinth,out+.097f,wall);
        for(int k:{-1,1})w.block(x+span*.477f*k,floor+H*.5f,out*.48f,.148f,H,out*.971f,wall);
        if(r.test(.49f))w.block(x,floor+.327f,out,span-.083f,.527f,.107f,wall);
        w.rod(x-span*.48f,floor+1.078f,out,x+span*.48f,floor+1.078f,out,.064f,rail);
        w.rod(x-span*.48f,floor+.24f,out,x+span*.48f,floor+.24f,out,.049f,rail);
        int bars=max(7,int(span/.164f));
        for(int j=1;j<bars;j++){
            float xx=x+(.96f*j/bars-.48f)*span;
            w.rod(xx,floor+.18f,out,xx,floor+1.078f,out,.025f,rail);
        }
        if(full&&r.test(.65f))flowerpot(g,w.at(x+r(-.32f,.32f)*span,floor+plinth,out-.29f),r(.39f,.87f),seed+47);
        if(full&&r.test(.32f))laundryRack(w,x,floor+H-.392f,out,span*.9f,seed,.73f);
        if(r.test(.26f)){
            V q=w.at(x,floor+H-.23f,out*.65f);g.wire(q,q+Y*.16f,.014f,wire);
            g.ell(q,V(.079f,.086f,.079f),M(busy?bulb:rgb(37,43,39),GLOW),6);
            if(busy){g.light(q,tint*.42f,.31f,3.17f);g.spot(q,bulb,.062f);}
        }
    }else{
        if(r.test(.618f)){
            float ax=x+(r.test(.5f)?-1:1)*ww*.261f;
            float size=min(span*.38f,r(.82f,1.08f));
            compressor(w,ax,floor+.371f,edge+.011f,size,seed,full);
        }
        if(full&&r.test(.217f))laundryRack(w,x,y+hh*.422f,edge+.07f,ww,seed,.812f);
        if(full&&r.test(.27f)){
            float xx=x+r(-.33f,.33f)*ww;
            flowerpot(g,w.at(xx,y-hh*.5f+.009f,edge+.084f),r(.27f,.49f),seed+411);
        }
        if(r.test(.24f))awning(w,x,y+hh*.558f,edge,ww+.193f,r(.39f,.692f),seed,r.test(.22f));
        if(full&&r.test(.296f)){
            float out=edge+.231f;int n=int(ww/.129f);
            for(int i=0;i<n;i++){
                float q=x-ww*.48f+i*ww*.96f/(n-1);
                w.rod(q,y-hh*.51f,out,q,y+hh*.51f,out,.017f,rail);
            }
            for(int k:{-1,0,1})w.rod(x-ww*.5f,y+k*hh*.463f,out,x+ww*.5f,y+k*hh*.463f,out,.024f,rail);
        }
    }
}
}

#pragma once
#include "roofs.h"
namespace Sliver{
using namespace Lane;
#include "sill.h"
#include "rainwindow.h"
inline Camera lens(int w,int h,float t){
    float sec=t*3.83f;
    float a=.61f*t+.39f*t*t*(3-2*t);
    if(t>.72f){
        constexpr float t0=.72f,d=.28f;
        constexpr float a0=.61f*t0+.39f*t0*t0*(3-2*t0),v0=.61f+2.34f*t0*(1-t0);
        float k=sat((t-t0)/d);
        a=mix(a0,1.f,k*k*(3-2*k))+d*v0*k*sq(1-k);
    }
    V eye(-.613f+6.542f*a,22.742f-.171f*a+.021f*sinf(2.71f*sec+.251f),.141f+.678f*a);
    float yaw=.006f+.019f*a+.00109f*sinf(1.98f*sec);
    float roll=-.0021f+.00247f*sinf(1.29f*sec+.31f);
    float pitch=.004f-.013f*a+.0011f*sinf(2.17f*sec+1.73f);
    return Camera(w,h,eye,yaw,pitch,roll,1.301f+.019f*a,.397f);
}
#include "shutter.h"
inline pair<int,int> sightline(const Camera&cam,float margin=.031f){
    float left=cam.project({-5.48f,22.7f,27.37f}).x;
    V origin(2.27f,22.7f,8.33f),outside=cross(Y,horizon(.261f));
    float right=min(cam.project(origin).x,cam.project(origin-outside*2.98f).x);
    int lo=max(0,(int)floorf(left-margin*cam.w)),hi=min(cam.w,(int)ceilf(right+margin*cam.w));
    return {lo,hi};
}
inline BoatPose ferryPose(const Stage&g){
    float t=g.t,s=g.s;
    return BoatPose({-9.74f+23.1f*t,.078f+.121f*sinf(1.79f*s+.61f),197.63f-8.61f*t},-.336f+.02f*sinf(s*.65f),
                       .0121f*sinf(1.63f*s+1.18f),.005f*sinf(1.79f*s-.16f),1,4);
}
inline void distantWall(Stage&g){
    house(g,-47.2f,-12.47f,49.17f,73.38f,26,1281,1);
    house(g,-28.5f,-5.48f,16.41f,27.37f,16,2568,3);
    house(g,14.1f,36.37f,27.6f,55.13f,21,1636,1);
    V a(-4.41f,26.21f,22.87f),b(10.17f,26.43f,15.61f);
    for(int k=0;k<3;k++){
        V d=Y*(k*.107f)+Z*(k*.163f);
        g.cable(a+d,b+d,1.37f+k*.261f,.032f+k*.011f,wire,29);
    }
    V q(-4.46f,22.66f,25.36f);
    for(int k:{-1,1}){
        g.wire(q+Y*(k*1.11f)-X*1.38f,q+Y*(k*1.11f)+X*.54f,.091f,iron);
        g.wire(q+Y*(k*1.51f)-X*1.21f,q+Y*(k*1.11f)+X*.23f,.044f,rail);
    }
    g.cable(q+Y*1.42f-X*.167f,q+Y*.34f+X*.419f,.248f,.022f,wire,12);
}
inline void room(const Wall&w,float left,float right,float low,float high){
    Stage&g=w.g;float center=(left+right)*.5f,width=right-left,hh=high-low;
    M plaster(V(.278,.193,.113),BRICK,1917),floor(V(.107,.074,.046),BRICK,137),
       slate(V(.051,.077,.064),PAINT,841),cedar(V(.166,.079,.028),BRICK,294);
    w.panel(center,(low+high)*.5f,-2.77f,width+.61f,hh+1.37f,plaster);
    w.block(center,low-.39f,-1.32f,width+.091f,.1f,2.91f,floor);
    w.block(center,high+.38f,-1.32f,width+.091f,.11f,2.91f,plaster);
    for(float j:{left,right})w.block(j,(low+high)*.5f,-1.39f,.127f,hh+.89f,2.91f,plaster);
    // A wall cupboard, porcelain bowls, a row of books, a switched-on reading lamp.
    float x=right-.67f;
    w.block(x,low+.719f,-2.258f,1.18f,2.23f,.517f,slate);
    for(int j=0;j<4;j++){
        float y=low+.123f+j*.481f;
        w.block(x,y,-1.951f,1.164f,.064f,.394f,cedar);
        if(j==1||j==2){
            for(int k=0;k<3;k++){
                V p=w.at(x-.367f+.357f*k+.043f*(h(k,j,889)-.5f),y+.032f,
                         -1.853f+.109f*(h(k,j,71)-.5f));
                if(j==1&&k==0)kettle(g,p,w.u,w.n,.973f);
                else if(k==1&&j==2){
                    V q=p+Y*.019f;
                    g.cyl(q,q+Y*.269f,.083f,jade,14,.097f);
                    g.cyl(q+Y*.073f,q+Y*.169f,.099f,ivory,14);
                }else if(j==1&&k==2){
                    V base=p+w.n*.023f;
                    g.cyl(base,base+Y*.121f,.047f,ivory,16,.062f);
                    g.rim(base+w.u*.059f+Y*.063f,w.u,Y,.038f,.009f,ivory,13);
                    g.cyl(base+Y*.117f,base+Y*.123f,.062f,jade,18);
                }else porcelain(g,p,.78f+.24f*h(j,k,23),181+j+k,1+(j+k)%3);
            }
        }else for(int k=0;k<9;k++){
            float h=.16f+.21f*::h(k,j,693);
            float q=x-.464f+k*.093f;
            if((k==2&&j==3)||(j==0&&k>=6))continue;
            float spine=.059f+.024f*::h(k,j,348);
            V foot=w.at(q,y+.034f,-1.841f-.069f*::h(k,j,816));
            V direction=j==3&&k<2?un(Y+w.u*.174f):Y;
            M mat=k%3?timber:jade;
            if(k==4||k==8)mat=M(V(.274,.078,.031),BRICK,461+k);
            g.block(foot+direction*(h*.5f),w.u*spine,direction*h,w.n*.179f,mat);
            g.face(foot+direction*(h*.77f)+w.n*.091f,w.u*(spine*.81f),direction*.021f,ivory);

        }
    }
    w.block(x,low+.73f,-1.774f,.052f,2.16f,.087f,floor);
    w.block(left+.941f,low+.24f,-1.341f,1.64f,.094f,.63f,cedar);
    w.block(left+.941f,low+.09f,-1.341f,1.53f,.254f,.58f,timber);
    for(int k=0;k<2;k++){
        float q=left+.561f+.753f*k;
        w.block(q,low+.12f,-1.041f,.67f,.192f,.066f,cedar);
        w.block(q,low+.12f,-1.f,.106f,.027f,.043f,brass);
    }
    V base=w.at(left+1.131f,low+.296f,-1.181f);
    g.cyl(base,base+Y*.041f,.162f,brass,16,.128f);
    g.cyl(base,base+Y*.461f,.019f,brass,9);
    V glowColor(2.89f,1.217f,.31f);
    for(int j=0;j<60;j++){
        float a=TAU*j/60,b=TAU*(j+1)/60;
        V l=horizon(a),r=horizon(b);
        V tone=V(1.62,.701,.204)*(.84f+.166f*cosf(a*13)+.071f*sinf(a*23));
        g.quad(base+Y*.42f+l*.271f,base+Y*.42f+r*.271f,base+Y*.684f+r*.159f,base+Y*.684f+l*.159f,M(tone,GLOW,j));
    }
    for(int j=0;j<8;j++){
        float d=.061f+j*.031f;
        g.cyl(base+Y*d,base+Y*(d+.029f),.039f-.0021f*j,brass,14,.037f-.0021f*j);
    }
    g.cable(base+w.u*.05f,base+w.u*.696f-w.n*.187f-Y*.069f,.043f,.014f,wire,15);
    g.cyl(base+Y*.411f,base+Y*.429f,.276f,timber,22);
    g.cyl(base+Y*.678f,base+Y*.698f,.161f,timber,22);
    g.ell(base+Y*.412f,V(.068,.049,.068),M(glowColor,GLOW),9);
    g.light(base+Y*.396f,glowColor*.57f,.323f,3.541f);
    g.light(base+Y*.779f,glowColor*.47f,.427f,3.931f);
    g.light(w.at(center,high-.179f,-1.431f),V(1.39,.669,.217),.791f,4.26f);
    g.light(w.at(left+.29f,low+.749f,-.56f),V(1.17,.431,.134),.882f,2.71f);
    // Folding screen and a pair of framed brush drawings seen obliquely through the bars.
    for(int k=0;k<2;k++){
        float xx=left+.47f+.721f*k,yy=low+1.229f+.094f*k;
        w.block(xx,yy,-2.673f,.542f,.748f,.084f,timber);
        w.panel(xx,yy,-2.619f,.47f,.659f,M(V(.571,.476,.312),CLOTH));
        inkBamboo(g,w.at(xx-.061f,yy-.219f,-2.583f),w.u,w.n,1.09f,829+k);
    }
    for(int k=0;k<4;k++){
        float xx=left+.334f+.131f*k,ht=.21f+.156f*h(k,38);
        V a=w.at(xx,low+.29f,-1.241f);
        g.cyl(a,a+Y*(ht*.66f),.052f,jade,9);
        g.cyl(a+Y*(ht*.66f),a+Y*(ht*.79f),.052f,jade,9,.022f);
        g.cyl(a+Y*(ht*.79f),a+Y*ht,.022f,jade,9);
    }
    // A second teacup, and the uneven exposed edges of several papers
    // tucked beneath the lamp. Their small offsets follow the tabletop.
    V papers=w.at(left+1.48f,low+.291f,-1.274f);
    for(int k=0;k<5;k++){
        float skew=(h(k,737)-.5f)*.39f;
        V a=un(w.u+w.n*skew),b=un(w.n-w.u*skew);
        V centre=papers+Y*(k*.0042f)+w.u*(.039f*h(k,72));
        g.block(centre,a*(.267f+.052f*h(k,23)),Y*.0041f,b*.229f,
                M(mix(V(.391,.318,.167),V(.636,.601,.47),h(k,18)),CLOTH,178+k));
    }
    V cup=w.at(left+.773f,low+.29f,-1.083f);
    g.cyl(cup,cup+Y*.097f,.047f,ivory,16,.067f);
    g.cyl(cup+Y*.097f,cup+Y*.10f,.068f,jade,18);
    g.rim(cup-w.u*.074f+Y*.053f,w.u,Y,.029f,.011f,ivory,12);
    // Uneven, heavy curtains pulled back behind the louvres.
    for(int side:{-1,1}){
        float base=side<0?left:right;
        M cloth(side<0?V(.397,.281,.164):V(.237,.176,.118),CLOTH,617+side);
        auto curtain=[&](float u,float v){
            float pull=side<0?.687f:.76f;
            float wiggle=.05f*sinf(2.46f*g.s+u*4.31f+v*2.11f);
            float width=pull*(1-.47f*gaussian((v-.57f)*4.27f))+wiggle*v;
            float d=.051f*sinf(u*33.71f+v*.57f+.37f*sinf(u*12.61f+v*2.1f))+.021f*sinf(u*66.21f+v*.37f);
            width*=.971f+.036f*noise(u*2.48f,v*2.71f,617+side);
            return w.at(base-side*width*u,high+.12f-v*(hh+.29f)-.04f*cosf(9.41f*u),-.22f+d+wiggle*v);
        };
        for(int i=0;i<43;i++)for(int j=0;j<17;j++){
            float a=i/43.f,b=j/17.f,c=(i+1)/43.f,d=(j+1)/17.f;
            g.quad(curtain(a,b),curtain(c,b),curtain(c,d),curtain(a,d),cloth);
        }
    }
}
inline void hanging(const Wall&w,V p,float width,float height,int seed,V dye,bool towel){
    Stage&g=w.g;RNG r(seed);float phase=r(0,TAU);
    M m(dye,CLOTH,seed);
    auto cloth=[&](float x,float y){
        float a=x*7.31f+y*4.27f+g.s*3.78f+phase;
        float b=g.s*5.19f+x*19.31f-y*3.91f;
        float wind=.37f+.18f*sinf(a*.49f)+.137f*sinf(a);
        float fold=.042f*sinf(x*29.13f+.36f*sinf(a))+.017f*sinf(x*51.731f+1.18f*y+.6f*sinf(b));
        float out=y*(wind*.42f+.039f*cosf(b))+.93f*fold;
        float x0=(x-.5f)*width;
        if(!towel)x0*=.84f+.14f*ss(.37f,.19f,y);
        float neck=towel?0.f:.084f*gaussian((x-.5f)*8.1f)*ss(.31f,.0f,y);
        float shoulder=towel?0.f:.079f*ss(.16f,.48f,abs(x-.5f))*ss(.41f,0.f,y);
        return p+w.u*(x0+.033f*y*sinf(a))+w.n*out-Y*(height*y*(.97f-.13f*wind)+.021f*cosf(x*12.81f)*y+neck+shoulder);
    };
    int nx=36,ny=21;
    for(int i=0;i<nx;i++)for(int j=0;j<ny;j++){
        float x=i/float(nx),y=j/float(ny),dx=1.f/nx,dy=1.f/ny;
        if(!towel&&y>.312f&&(x<.11f||x>.887f))continue;
        M mat=m;
        if(towel&&(j==ny-2||j==2))mat.c*=V(.56,.57,.49);
        if(!towel&&(j==0||j==ny-1||i==17||i==18||((i<4||i>31)&&j==6)))mat.c*=V(.64,.73,.82);
        g.quadUV(cloth(x,y),cloth(x+dx,y),cloth(x+dx,y+dy),cloth(x,y+dy),mat,x,y,dx,dy);
    }
    if(!towel){
        for(int j=0;j<5;j++){
            V q=cloth(.5f,.189f+.153f*j)+w.n*.005f;
            g.oval(q,w.u*.008f,Y*.008f,w.n*.003f,ivory,9,5);
        }
        for(int k:{-1,1}){
            V a=cloth(.5f+.157f*k,.019f),b=cloth(.5f+.016f*k,.067f),c=cloth(.5f+.093f*k,.159f);
            g.tri(a+w.n*.013f,b+w.n*.016f,c+w.n*.029f,M(dye*.84f,CLOTH,seed));
        }
    }
    for(int k:{-1,1}){
        V a=p+w.u*(width*k*.376f);
        g.wire(a+Y*.062f,a-Y*.075f+w.n*.032f,.021f,timber);
        g.wire(a+Y*.058f+w.n*.023f,a-Y*.068f+w.n*.046f,.021f,brass);
    }
}
inline void nearWall(Stage&g){
    V u=horizon(.261f),n=cross(Y,u);
    Wall w{g,V(2.27f,0,8.33f),u,n,12.59f,834};
    M tile(V(.19,.264,.229),TILES,386,.117f,.071f),edge(V(.114,.158,.142),BRICK,582);
    M lightTile(V(.293,.286,.247),TILES,921,.066f,.065f),sill(V(.384,.382,.334),BRICK,681);
    M alu(V(.296,.311,.283),PAINT,92),blue(V(.04,.119,.117),PAINT,123);
    float bottom=20.61f,top=23.91f,L=1.92f,R=5.57f,winLow=21.486f,winTop=23.366f;
    // The return on the older building is much shallower than the later addition behind it.
    w.block(5.9f,20.421f,-4.99f,9.51f,35.7f,4.12f,tile);
    w.block(8.9f,20.47f,-9.51f,6.61f,35.81f,6.07f,edge);
    w.block(L*.5f,22,-1.49f,L,17.f,2.98f,tile);
    w.block((w.width+R)*.5f,22,-1.49f,w.width-R,17.f,2.98f,tile);
    w.block((L+R)*.5f,(winLow+bottom)*.5f,-.14f,R-L,winLow-bottom,.28f,tile);
    w.block((L+R)*.5f,(top+winTop)*.5f,-.14f,R-L,top-winTop,.28f,tile);
    w.block(5.1f,top+3.53f,-1.22f,10.2f,7.06f,2.44f,tile);
    w.block(5.1f,bottom-3.52f,-1.22f,10.2f,7.07f,2.44f,tile);
    w.block(.25f,22,.069f,.5f,7.126f,.138f,lightTile);
    w.block(.036f,22,.112f,.104f,8.94f,.187f,sill);
    for(float h:{bottom,top}){
        w.block(4.7f,h,.347f,9.51f,.196f,1.09f,edge);
        w.block(4.7f,h+.161f,.439f,9.53f,.138f,.98f,sill);
    }
    room(w,L,R,winLow,winTop);
    w.block((L+R)*.5f,winLow-.078f,.155f,R-L+.17f,.174f,.545f,sill);
    w.block((L+R)*.5f,winTop+.038f,.127f,R-L+.174f,.154f,.384f,sill);
    for(int i=0;i<=5;i++){
        float x=mix(L,R,i/5.f);
        w.block(x,(winLow+winTop)*.5f,.061f,.063f,winTop-winLow,.134f,alu);
        w.rod(x-.026f,winLow,.132f,x-.026f,winTop,.132f,.012f,rail);
    }
    for(float h:{winLow+.038f,winTop-.424f,winTop-.069f}){
        w.block((L+R)*.5f,h,.059f,R-L,.056f,.137f,alu);
    }
    for(int i=0;i<5;i++){
        float x=mix(L,R,(i+.5f)/5);
        w.block(x+.246f,winLow+.618f,.157f,.024f,.201f,.051f,rail);
        if(i==2){
            V q=w.at(x,winTop-.194f,.22f);
            g.face(q,u*.64f,Y*.23f+n*.193f,M(V(.044,.088,.092),FRESNEL,691));
            g.wire(q-u*.324f-n*.101f-Y*.117f,q+u*.324f-n*.101f-Y*.117f,.036f,alu);
        }
    }
    // Welded window guard, chipped brackets and a waist-high dark enamel rail.
    float z=.784f;
    for(float y:{winLow-.173f,winLow+.593f}){
        g.cyl(w.at(L-.138f,y,z),w.at(R+.121f,y,z),.026f,blue,16);
        for(float x:{L-.138f,R+.121f})w.rod(x,y,.047f,x,y,z,.064f,blue);
    }
    for(int k=0;k<25;k++){
        float x=mix(L-.106f,R+.091f,k/24.f);
        g.cyl(w.at(x,winLow-.173f,z),w.at(x,winLow+.591f,z),.0118f,blue,8);
        if(k%4==0){
            w.rod(x,winLow-.164f,z,x,winLow-.391f,.12f,.042f,blue);
            g.rim(w.at(x+.071f,winLow+.429f,z+.014f),u,Y,.073f,.014f,blue,12);
        }
    }
    w.block((L+R)*.5f,winLow-.192f,.529f,R-L+.214f,.074f,.655f,edge);
    planter(g,w.at(2.193f,winLow-.148f,.433f),.86f,618,false);
    planter(g,w.at(2.648f,winLow-.148f,.522f),.63f,792,true);
    planter(g,w.at(4.784f,winLow-.148f,.451f),1.018f,419,false);
    planter(g,w.at(5.318f,winLow-.148f,.431f),.77f,196,true);
    for(float x:{.419f,.573f,1.66f,5.874f}){
        float d=x<.5f?.138f:x>.61f?.091f:.054f;
        pipe(g,w.at(x,15,.241f),w.at(x,31,.241f),d,x>1?rail:drain,12);
        for(float h=19.73f;h<26.91f;h+=1.219f){
            g.cyl(w.at(x,h,.241f),w.at(x,h+.073f,.241f),d*.681f,iron,10);
            w.block(x,h+.037f,.124f,.219f,.057f,.246f,rail);
        }
    }
    compressor(w,1.147f,22.856f,.041f,.894f,5816,true);
    for(int k=0;k<4;k++){
        V p=w.at(.677f,23.741f+k*.074f,.369f),q=w.at(6.28f,23.61f+k*.087f,.316f);
        g.cable(p,q,.19f+.039f*k,.019f+.006f*k,wire,25);
    }
    g.cable(w.at(.57f,22.83f,.456f),w.at(1.63f,22.86f,.23f),.618f,.027f,iron,19);
    for(int k=0;k<3;k++){
        w.block(1.01f+k*.157f,21.939f,.131f,.116f,.318f,.191f,rail);
        w.panel(1.011f+k*.157f,21.992f,.233f,.067f,.107f,M(V(.41,.37,.198),POSTER,921+k));
    }
    // Galvanised awning and two bamboo drying poles.
    awning(w,3.77f,23.849f,.09f,4.27f,1.196f,335,false);
    for(float x:{1.727f,5.894f}){
        pipe(g,w.at(x,23.441f,.079f),w.at(x,23.404f,1.191f),.049f,rail);
        pipe(g,w.at(x,23.04f,.093f),w.at(x,23.402f,.86f),.034f,rail);
    }
    pipe(g,w.at(1.617f,23.364f,1.083f),w.at(6.18f,23.364f,1.083f),.041f,brass);
    hanging(w,w.at(4.87f,23.341f,1.083f),.741f,1.254f,188,V(.61,.045,.027),true);
    hanging(w,w.at(5.621f,23.341f,1.083f),.821f,1.035f,319,V(.641,.612,.521),false);
    // Water spills from the gutter and beads under metalwork.
    RNG r(6692);
    for(int i=0;i<87;i++){
        float x=r(1.67f,5.912f),y=23.31f,z=1.17f;
        float phase=fr(g.s*r(.86f,1.84f)+r());
        float drop=4.7f*phase*phase,dx=.016f*sinf(i*1.37f+g.s);
        V a=w.at(x+dx,y-drop,z-.147f*phase);
        float radius=r(.0014f,.0059f);
        if(phase<.18f){
            g.ell(a,V(radius,radius*1.63f,radius),M(V(.16,.219,.229),GLOW),6);
        }else{
            g.wire(a,a-Y*(.041f+.11f*phase)+n*.009f,radius,M(V(.037,.092,.114),GLOW));
        }
    }
    for(int j=0;j<297;j++){
        float x=r(1.81f,5.84f),z=r(.42f,.893f);
        float phase=fr(g.s*r(1.51f,4.31f)+r());
        float y=21.281f+phase*(1-phase)*r(.047f,.21f);
        if(j%3==0)y=20.833f+phase*(1-phase)*r(.036f,.31f);
        V p=w.at(x+phase*.013f,y,z+.073f*phase);
        if(j%2)g.wire(p,p+w.n*.007f+Y*.005f,.0027f,M(V(.151,.246,.261),GLOW));
        if(j%5==0){
            V q=w.at(x,22.059f,.782f);
            g.ell(q,V(.004f,.007f,.004f)*(.51f+.7f*phase),M(V(.371,.438,.492),GLOW),6);
        }
    }
    g.light(w.at(3.31f,22.73f,.089f),V(1.21,.469,.17),1.01f,3.67f);
    g.light(w.at(4.62f,22.84f,.29f),V(.93,.379,.146),.91f,3.27f);
    g.light(w.at(.56f,22.31f,1.17f),V(.021,.221,.25),1.178f,4.561f);
}
inline void plate(Frame&out,const Camera&cam,float t,float time,int ssamp,bool near){
    Stage g(cam.scaled(ssamp),t,time);
    g.fixedType=true;
    if(near)nearWall(g);else distantWall(g);
    LightGrid grid(g);Layer layer(cam.w,cam.h);BalconyMat facade;
    float weight=1.f/(ssamp*ssamp);
    auto [l,r]=sightline(cam);
    int stop=near?cam.w:std::clamp(r+int(cam.w*.04f),0,cam.w);
    for(int y=0;y<cam.h;y++)for(int x=0;x<stop;x++){
        V c=0;float alpha=0,zmin=1e6f;
        int xx=x*ssamp,yy=y*ssamp;
        auto sample=[&](Hit hit,int i,int j,float x,float y,float w){
            if(!hit.id)return;
            float z=1/hit.iz;V ray=g.cam.ray(x,y);
            V p=g.cam.p+ray*z,e=un(-ray);
            auto&s=g.surfaces[hit.id];float oc=1;
            if(s.m.k!=GLOW&&s.m.k!=ROOM&&s.m.k!=HAN)oc=ao(g,i,j,z,s.n,ray,near?10:7);
            V col=laneShade(g,s,p,e,hit.u*z,hit.v*z,oc,grid);
            if(near)col=facade.finish(s,p,e,col,hit.u*z,hit.v*z,oc,g.s);
            else col=atmospheric(col,p,z,g.s);
            c+=col*w;alpha+=w;zmin=min(zmin,z);
        };
        if(ssamp==2){
            Hit a=g.image(xx,yy),b=g.image(xx+1,yy),d=g.image(xx,yy+1),e=g.image(xx+1,yy+1);
            if(a.id==b.id&&a.id==d.id&&a.id==e.id){
                if(!a.id)continue;
                Hit m{.5f*(a.iz+e.iz),.5f*(a.u+e.u),.5f*(a.v+e.v),a.id};
                sample(m,xx,yy,xx+1.f,yy+1.f,1);
            }else{
                sample(a,xx,yy,xx+.5f,yy+.5f,.25f);
                sample(b,xx+1,yy,xx+1.5f,yy+.5f,.25f);
                sample(d,xx,yy+1,xx+.5f,yy+1.5f,.25f);
                sample(e,xx+1,yy+1,xx+1.5f,yy+1.5f,.25f);
            }
        }else for(int j=0;j<ssamp;j++)for(int i=0;i<ssamp;i++)
            sample(g.image(xx+i,yy+j),xx+i,yy+j,xx+i+.5f,yy+j+.5f,weight);
        layer.c(x,y)=c;layer.a(x,y)=alpha;
        if(alpha>0)out.z(x,y)=zmin;
    }
    g.image.reset();
    if(near)facade.glazing(layer,cam,out.z,time);
    shutter(layer,cam,out.z,t,near);
    float focus=ss(.41f,.855f,t);
    float radius=near?mix(.00487f,.000499f,focus):mix(.00118f,.00223f,focus);
    layer.iris(out.color,max(.43f,cam.w*radius));
}
inline void reveal(Frame&out,const Camera&cam,float t,float sec,int ssamp){
    float rack=ss(.39f,.84f,t);
    if(rack>.018f){
        Pic small=smaller(out.color);soften(small,1);
        for(int y=0;y<cam.h;y++)for(int x=0;x<cam.w;x++)
           out.color(x,y)=mix(out.color(x,y),small.sample(x*.5f,y*.5f),rack*.96f);
    }
    if(sightline(cam,.041f).second>0)plate(out,cam,t,sec,ssamp,false);
    plate(out,cam,t,sec,ssamp,true);
    rain(out,cam,sec,1.46f);glow(out.color,1.04f);
}
}

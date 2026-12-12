#pragma once
// Close botanical model for the windowsill. Every leaf grows from an articulated stem.
inline void leaf(Stage&g,V root,V tangent,float length,float width,float angle,int seed,float tint=1.f){
    RNG r(seed);float phase=r(0,TAU),bend=r(.21f,.63f),roll=r(-.89f,.87f),curl=r(-.31f,.27f);
    V f=un(tangent),side=un(cross(f,Y));if(len2(side)<.3f)side=X;
    V normal=un(cross(side,f));if(normal.y<0)normal=-normal;
    V across=side*cosf(roll)+normal*sinf(roll),n=un(cross(f,across));
    if(n.y<0)n=-n;
    V green=mix(V(.036,.118,.046),V(.129,.29,.064),r())*tint;
    M surface(green,FOLIAGE,seed),vein(green*1.16f,FOLIAGE,seed+71);
    auto pos=[&](float t,float v){
        float breeze=.049f*sinf(3.71f*g.s+t*1.91f+phase);
        float w=powf(max(0.f,sinf(PI*powf(t,.82f))),.76f);
        float scallop=.967f+.033f*sinf(t*39.6f+phase);
        V center=root+f*(length*t)-Y*(length*bend*t*t)+across*(length*(curl*t*t+breeze*t*t));
        float fold=(.179f*abs(v)+.092f*v*v)*w+.119f*v*w*sinf(t*3.17f+phase);
        return center+across*(v*w*width*scallop)+n*(width*fold);
    };
    constexpr int nrow=9,ncol=4;
    V last[5],pts[5];for(auto&b:last)b=root;
    for(int j=1;j<=nrow;j++){
        float t=j/float(nrow);
        for(int k=0;k<=ncol;k++)pts[k]=pos(t,k*.5f-1);
        for(int k=0;k<ncol;k++)g.quadUV(last[k],pts[k],pts[k+1],last[k+1],surface,(j-1)/float(nrow),k*.25f,1.f/nrow,.25f);
        if(j>1&&j<nrow)g.wire(last[2]+n*.0009f,pts[2]+n*.0009f,.0021f,vein);
        for(int k=0;k<=ncol;k++)last[k]=pts[k];
    }
}
inline void planter(Stage&g,V p,float size,int seed,bool vine){
    RNG r(seed);float R=size*(vine?.276f:.24f),h=size*r(.344f,.443f);
    M earth(V(.061,.038,.018),BRICK,seed),clay(vine?V(.17,.217,.171):V(.279,.105,.041),BRICK,seed+41);
    M rim(clay.c*1.23f,PAINT,seed+91);
    auto pot=[&](float a,float b,float ra,float rb,M m){g.cyl(p+Y*(h*a),p+Y*(h*b),R*ra,m,26,R*rb);};
    pot(.0f,.079f,.821f,.944f,rim);pot(.079f,.128f,.944f,.966f,clay);
    pot(.118f,.211f,.637f,.679f,rim);pot(.211f,.887f,.68f,.984f,clay);
    pot(.873f,.926f,1.026f,1.054f,rim);pot(.923f,1.001f,1.048f,1.031f,clay);
    pot(1.f,1.01f,.941f,.936f,earth);
    V soil=p+Y*(h*1.012f);
    for(int i=0;i<17;i++){
        V q=soil+horizon(r(0,TAU))*(R*r(.1f,.84f));
        g.ell(q,V(.019,.01,.016)*r(.36f,1.0f),earth,6);
    }
    // Several bamboo-green canes share the soil but never the same branching pattern.
    int count=vine?6:9;
    for(int k=0;k<count;k++){
        float theta=r(0,TAU);V out=horizon(theta),wing=cross(Y,out);
        float reach=r(.26f,.54f)*size,rise=size*r(.31f,.98f);
        bool trail=vine&&k<3;
        if(trail){out=horizon(r(-2.14f,-.94f));reach*=1.31f;}
        V start=soil+out*(r(.04f,.43f)*R);
        float phase=r(0,TAU);
        auto stem=[&](float x){
            float wav=.032f*sinf(g.s*2.31f+x*1.91f+phase);
            if(trail)return start+out*(reach*ss(0.f,.71f,x))+Y*(size*(.11f*sinf(PI*x)-.91f*x*x*x))
                +wing*(size*(.112f*sinf(6.16f*x)+wav*x));
            return start+Y*(rise*(x-.19f*x*x))+out*(reach*(.32f*x+.68f*x*x))+wing*(size*(.041f*sinf(x*7.2f)+x*wav));
        };
        M bark(V(.097,.134,.031)*r(.51f,1.17f),FOLIAGE,seed+k);
        V prev=start;int n=trail?16:11;
        for(int j=1;j<=n;j++){
            float q=j/float(n);V cur=stem(q);
            g.wire(prev,cur,size*(.012f-.006f*q),bark);prev=cur;
            if(j<3||j%2!=k%2)continue;
            float side=(j/2)%2?1:-1;
            V f=un(out*r(.31f,.92f)+wing*(side*r(.68f,1.12f))+Y*r(.14f,.74f));
            if(trail)f=un(f-Y*.47f);
            V tip=cur+f*(size*.052f);
            g.wire(cur,tip,size*.005f,bark);
            float length=size*r(.143f,.331f)*(trail?.82f:1);
            leaf(g,tip,f,length,length*r(.22f,.37f),theta,seed+83*k+7*j,r(.61f,1.21f));
        }
        if(!trail)leaf(g,prev,out+Y*r(.16f,.93f),size*r(.146f,.277f),size*r(.046f,.083f),theta,seed+397*k);
        if(k==2&&!vine){
            V a=prev,b=a+Y*size*.156f;
            g.wire(a,b,.0046f,bark);
            for(int j=0;j<5;j++){
                float q=TAU*j/5;
                g.oval(b+horizon(q)*.026f,horizon(q)*.029f,Y*.017f,horizon(q+PI*.5f)*.016f,M(V(.61,.503,.31),CLOTH,seed),8,5);
            }
        }
    }
}
inline void porcelain(Stage&g,V p,float size,int seed,int count){
    M china(V(.62,.653,.584),PAINT,seed),blue(V(.032,.088,.164),PAINT,seed);
    for(int k=0;k<count;k++){
        float q=h(k,seed,197),f=h(seed,k,63);
        V a=p+Y*(.052f*k*size)+horizon(TAU*f)*(.009f*k*size);
        float d=size*(.942f+.11f*q);
        V axis=un(Y+X*((q-.5f)*.092f)+Z*((f-.5f)*.061f));
        china.c=mix(V(.48,.51,.43),V(.761,.701,.542),q);
        blue.c=mix(V(.039,.08,.112),V(.156,.163,.089),f);
        auto strip=[&](float lo,float hi,float r,float R,M mat){
            g.cyl(a+axis*(lo*d),a+axis*(hi*d),r*d,mat,24,R*d);
        };
        strip(0,.012f,.054f,.059f,blue);strip(.012f,.049f,.059f,.102f,china);
        strip(.049f,.082f,.102f,.117f,china);strip(.082f,.092f,.117f,.121f,blue);
        strip(.092f,.114f,.121f,.126f,china);strip(.114f,.12f,.126f,.127f,blue);
        strip(.12f,.121f,.122f,.119f,M(V(.37,.361,.271),PAINT));
    }
}
inline void kettle(Stage&g,V p,V u,V v,float size){
    M glaze(V(.231,.338,.284),PAINT,147);V y=Y*size;u*=size;v*=size;
    g.oval(p+y*.124f,u*.147f,y*.126f,v*.137f,glaze,18,11);
    g.cyl(p+y*.212f,p+y*.231f,.102f*size,glaze,19,.088f*size);
    g.oval(p+y*.232f,u*.092f,y*.034f,v*.092f,glaze,15,7);
    g.ell(p+y*.261f,V(.027,.031,.027)*size,brass,10);
    g.cyl(p-u*.091f+y*.123f,p-u*.217f+y*.176f,.056f*size,glaze,12,.033f*size);
    g.cyl(p-u*.217f+y*.176f,p-u*.246f+y*.227f,.033f*size,glaze,12,.027f*size);
    V a=p+u*.119f+y*.209f;
    for(int k=1;k<=14;k++){
        float t=PI*k/14;V b=p+u*(.119f+.103f*sinf(t))+y*(.13f+.079f*cosf(t));
        g.cyl(a,b,.014f*size,glaze,7);a=b;
    }
}
inline void inkBamboo(Stage&g,V p,V u,V n,float scale,int seed){
    RNG r(seed);
    M stalk(V(.041,.073,.028),CLOTH,seed),leaf(V(.041,.053,.031),CLOTH,seed+4);
    for(int k=0;k<3;k++){
        float tilt=r(-.15f,.58f);
        V a=p+u*(scale*r(-.121f,.03f));
        for(int j=0;j<5;j++){
            V b=a+(Y+u*tilt)*(scale*r(.039f,.082f));
            g.wire(a,b,(.011f-.00137f*j)*scale,stalk);
            if(j>0){
                float s=(j+k)%2?1:-1;
                V q=b+u*(s*scale*.077f)+Y*(.031f*scale);
                g.wire(b,q,.0039f*scale,stalk);
                for(int l=0;l<3;l++){
                    V tip=q+u*(s*r(.041f,.096f)*scale)+Y*(scale*r(-.056f,.047f));
                    V mid=mix(q,tip,.41f)+Y*.013f*scale;
                    g.quad(q,mid,tip,mid-Y*(.012f*scale),leaf);
                }
            }
            a=b+Y*.0021f;
        }
    }
}

#pragma once
#include "base.h"
// Set coordinates in metres. Materials are scene-linear relative reflectances,
// except the radiance fields GLOW, LAMP, and the transmission of SHEER and PANE.
enum Kind { FLAT, RENDER, TILE, TILE2, DARKTILE, STONE, METAL, STEEL, PAINT, BRASS, ENAMEL, BLK, FABRIC, HAIR, FLESH, GREEN, SHADE, ROAD, WALK, RIB, AC, GRILLE, BLIND, PANE, GLASS, SHEER, MIRROR, DRUM, LAMP, GLOW, DISTANT, FOIL, WINDOW, WIRE, TRIM, POSTER, PLASTIC, CEIL, SCREEN, STRIPE, SIGN, LIGHTBOX, GLINT, BUS, EYE, WOOD, PLASTER, GLYPH, CLOTH, TRAMGLASS, BARK, LEAF, LOUVRE, BLINDWARM, PAINTED, WATER, VELVET, HILLSIDE, CURTAINWALL, PAN_TILE };
struct M{
    V c;
    Kind k;
    float a,b;
    M(V c=V(.4),Kind k=FLAT,float a=0,float b=0):c(c),k(k),a(a),b(b){}
};
const M iron{V(.065,.079,.073),METAL}, steel{V(.40,.43,.43),STEEL}, tar{V(.024,.022,.020),BLK},lead{V(.24,.235,.19),METAL}, linen{V(.69,.64,.51),FABRIC},brass{V(.46,.28,.11),BRASS}, black{V(.01),BLK}, wire{V(.015,.011,.012),WIRE},jade{V(.029,.105,.092),PAINT},silver{V(.51,.55,.57),METAL},rust{V(.18,.067,.025),METAL},white{V(.8,.78,.68),ENAMEL};
struct T{
    V p,q,r; V np,nq,nr;
    M m;
};
struct Luminaire{
    V a,c;
    float r,maxD;
};
inline V ortho(V w){return unit(cross(abs(w.y)<.78f?Y:Z,w));}
inline V bz(V a,V b,V c,float t){return mix(mix(a,b,t),mix(b,c,t),t);}
inline V bz(V a,V b,V c,V d,float t){return mix(bz(a,b,c,t),bz(b,c,d,t),t);}
inline V rot(V a,V n,float t){return a*cosf(t)+cross(n,a)*sinf(t)+n*(dot(a,n)*(1-cosf(t)));}
struct Set{
    vector<T> ts;
    vector<Luminaire> lights;
    vector<V> shoes;
    int hold=-1; int trim=0; // cut the same masonry and services for both departments
    bool ext=false;
    float t=0;
    V up=Y;
    void light(V a,V c,float r,float maxD){lights.push_back({a,c,r,maxD});}
    void tri(V a,V b,V c,V na,V nb,V nc,M m){
        if(trim){
            float h=JOIN+(trim<0&&hold<0?.045f:0.f);
            int x=(a.y-h)*trim>=0, y=(b.y-h)*trim>=0, z=(c.y-h)*trim>=0;
            if(x+y+z==0)return;
            if(x+y+z<3){
                V p[4]={a,b,c,a},n[4]={na,nb,nc,na},v[5],w[5];int l=0;
                for(int j=0;j<3;j++){
                    bool A=(p[j].y-h)*trim>=0,B=(p[j+1].y-h)*trim>=0;
                    if(A){v[l]=p[j];w[l++]=n[j];}
                    if(A!=B){
                        float f=(h-p[j].y)/(p[j+1].y-p[j].y);
                        v[l]=mix(p[j],p[j+1],f);w[l++]=mix(n[j],n[j+1],f);
                    }
                }
                for(int j=1;j+1<l;j++)ts.push_back({v[0],v[j],v[j+1],w[0],w[j],w[j+1],m});
                return;
            }
        }
        ts.push_back({a,b,c,na,nb,nc,m});
    }
    void tri(V a,V b,V c,M m){V n=unit(cross(b-a,c-a));tri(a,b,c,n,n,n,m);}
    void quad(V a,V b,V c,V d,M m){tri(a,b,c,m);tri(c,d,a,m);}
    void surf(V p,V u,V v,M m){quad(p-u-v,p+u-v,p+u+v,p-u+v,m);}
    void box(V p,V u,V v,V w,M m){
        u*=.5f;v*=.5f;w*=.5f;
        surf(p+w,u,v,m);surf(p-w,-u,v,m);surf(p+u,-w,v,m);surf(p-u,w,v,m);surf(p+v,u,-w,m);surf(p-v,u,w,m);
    }
    void box(V p,V d,M m){box(p,X*d.x,Y*d.y,Z*d.z,m);}
    void bevel(V p,V d,float b,M m){
        V a[3]={X,Y,Z};
        d=d*.5f;b=min(b,.9f*min(d.x,min(d.y,d.z)));
        for(int i=0;i<3;i++){
            V u=a[i],v=a[(i+1)%3],w=a[(i+2)%3];
            float x=d[i],y=d[(i+1)%3],z=d[(i+2)%3];
            for(int j:{-1,1}){
                surf(p+u*(x*j),v*(y-b),w*(z-b),m);
                for(int k:{-1,1}){
                    V e=p+u*(x*j)+v*((y-b)*k),f=p+u*((x-b)*j)+v*(y*k),g=w*(z-b);
                    quad(e-g,f-g,f+g,e+g,m);
                    if(!i)for(int l:{-1,1})tri(e+g*l,f+g*l,e+g*l+(w*l-u*j)*b,m);
                }
            }
        }
    }
    void cyl(V a,V b,float r,M m,int sides=8,float R=-1,bool caps=true){
        if(R<0)R=r;
        if(len(a-b)<1e-6)return;
        V axis=unit(b-a),u=ortho(axis),v=cross(axis,u),p=u;
        float slope=(r-R)/len(a-b);
        V q=p+axis*slope;
        for(int i=1;i<=sides;i++){
            float f=i*2*PI/sides;
            V k=u*cosf(f)+v*sinf(f),l=k+axis*slope;
            tri(a+p*r,b+p*R,b+k*R,q,q,l,m);tri(a+p*r,b+k*R,a+k*r,q,l,l,m);
            if(caps){tri(a,a+p*r,a+k*r,m);tri(b,b+p*R,b+k*R,m);}
            p=k;q=l;
        }
    }
    void line(V a,V b,float r,M m,int sides=5){cyl(a,b,r,m,sides,r,false);}
    void beam(V a,V b,float w,float d,M m,V out=Z){
        V axis=unit(b-a),v=unit(cross(axis,out));
        if(len(v)<.01)v=ortho(axis);
        box((a+b)*.5,b-a,v*w,cross(axis,v)*d,m);
    }
    void cable(V a,V b,V c,float r,M m,int steps=10,int n=5){
        V p=a;for(int i=1;i<=steps;i++){V q=bz(a,b,c,float(i)/steps);line(p,q,r,m,n);p=q;}
    }
    void curve(V a,V b,V c,V d,float r,M m,int steps=12,int n=5){
        V p=a;for(int i=1;i<=steps;i++){V q=bz(a,b,c,d,float(i)/steps);line(p,q,r,m,n);p=q;}
    }
    template<class P>void grid(P fn,int nu,int nv,M m,bool smooth=true){
        vector<V>a((nu+1)*(nv+1)),n(a.size());
        int j=nu+1;
        for(int y=0;y<=nv;y++)for(int x=0;x<=nu;x++)a[y*j+x]=fn(float(x)/nu,float(y)/nv);
        if(smooth)for(int y=0;y<=nv;y++)for(int x=0;x<=nu;x++){
            int k=y*j+x;n[k]=unit(cross(a[k+(x<nu)]-a[k-(x>0)],a[k+(y<nv)*j]-a[k-(y>0)*j]));
        }
        for(int y=0;y<nv;y++)for(int x=0;x<nu;x++){
            int k=y*j+x,l=k+j;
            if(smooth){tri(a[k],a[k+1],a[l+1],n[k],n[k+1],n[l+1],m);tri(a[l+1],a[l],a[k],n[l+1],n[l],n[k],m);}
            else quad(a[k],a[k+1],a[l+1],a[l],m);
        }
    }
    void oval(V p,V u,V v,V w,M m,int n=12,int r=0){
        if(!r)r=n/2;
        grid([=](float x,float y){x*=2*PI;y=(y-.5f)*PI;return p+(u*cosf(x)+w*sinf(x))*cosf(y)+v*sinf(y);},n,r,m);
    }
    void ell(V p,V d,M m,int n=12){oval(p,X*d.x,Y*d.y,Z*d.z,m,n);}
    void hoop(V p,V u,V v,float R,float r,M m,int n=20,int k=5){
        grid([=](float x,float y){x*=2*PI;y*=2*PI;
            return p+(u*cosf(x)+v*sinf(x))*(R+r*cosf(y))+cross(u,v)*(r*sinf(y));},n,k,m);
    }
};

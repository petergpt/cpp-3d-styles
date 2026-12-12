#pragma once
#include "base.h"
enum Kind:int{FLAT,GLASS,WINDOWS,JARDINE,SERVICE,GLOW,HAN,PAINT,HULL,TILES,SHUTTER,ACBOX,CLOTH,ROOM,DECK,ROOF,STREET,GRILLE,NEON,SIGNBOX,LATTICE,FOLIAGE,MITT,POSTER,FOAM,FRESNEL,BRICK};
struct M{
    V c;
    Kind k;
    int seed;
    float a,b;
    V e;
    M(V c=0,Kind k=FLAT,int seed=0,float a=0,float b=0,V e=0):c(c),k(k),seed(seed),a(a),b(b),e(e){}
};
struct Surface{V n;M m;float w,h;};
struct Hit{float iz,u,v;int id;};
struct Spot{V p,c;float size,occl;};
struct Light{V p,c;float r,cut;};
struct Camera{
    V p,r,u,f;
    int w,h;float F,cx,cy;
    Camera(int w,int h,V pos,float yaw,float pitch,float roll,float fov,float vertical=.5f):
      p(pos),w(w),h(h),F(fov*w),cx(w*.5f),cy(h*vertical){
        f={sinf(yaw)*cosf(pitch),sinf(pitch),cosf(yaw)*cosf(pitch)};
        V right=un(cross(Y,f)),up=un(cross(f,right));
        r=right*cosf(roll)+up*sinf(roll);
        u=up*cosf(roll)-right*sinf(roll);
    }
    Camera scaled(int s)const{Camera temp=*this;temp.w*=s;temp.h*=s;temp.cx*=s;temp.cy*=s;temp.F*=s;return temp;}
    inline V ray(float x,float y)const{return f+r*((x-cx)/F)+u*((cy-y)/F);}
    inline V project(V v)const{
        v-=p;float z=dot(v,f);return {cx+F*dot(v,r)/z,cy-F*dot(v,u)/z,z};
    }
};
struct Vertex{float x,y,z,u,v;};
struct Node{V p;float u,v;};
struct Stage{
    Camera cam;
    const int w,h;
    float t,s;
    Image<Hit> image;
    vector<Surface> surfaces;
    vector<Spot> spots;
    vector<Light> lights;
    Stage* mirror=nullptr;
    bool fixedType=false;
    Stage(Camera c,float t,float sec):cam(c),w(c.w),h(c.h),t(t),s(sec),image(w,h){surfaces.reserve(90000);surfaces.push_back({});}
    inline void light(V p,V c,float r,float cut){lights.push_back({p,c,r,cut});}
    inline void spot(V p,V c,float size,float occl=.15f){spots.push_back({p,c,size,occl});if(mirror)mirror->spot(p,c,size,occl);}
    inline bool visible(V p,float radius)const{
        if(mirror&&mirror->visible(p,radius))return true;
        p-=cam.p;float z=dot(p,cam.f);
        float x=dot(p,cam.r),y=dot(p,cam.u);
        return z+radius>.03f&&abs(x)*cam.F<z*cam.cx+1.4f*radius*cam.F&&
        y*cam.F<z*cam.cy+1.4f*radius*cam.F&&-y*cam.F<z*(h-cam.cy)+1.4f*radius*cam.F;
    }
    inline Vertex vertex(V x,float u,float v)const{
        x-=cam.p;float d=1.f/dot(x,cam.f);
        return {cam.cx+cam.F*dot(x,cam.r)*d,cam.cy-cam.F*dot(x,cam.u)*d,d,u*d,v*d};
    }
    inline void raster(Vertex a,Vertex b,Vertex c,int id){
        int left=max(0,(int)floorf(min(a.x,min(b.x,c.x))));
        int right=min(w-1,(int)floorf(max(a.x,max(b.x,c.x))));
        if(left>right)return;
        int top=max(0,(int)floorf(min(a.y,min(b.y,c.y))));
        int bottom=min(h-1,(int)floorf(max(a.y,max(b.y,c.y))));
        if(top>bottom)return;
        float ax=b.x-a.x,ay=b.y-a.y,bx=c.x-a.x,by=c.y-a.y;
        float det=ax*by-ay*bx;
        if(abs(det)<1.e-7f)return;
        float rx=by/det,ry=-bx/det,sx=-ay/det,sy=ax/det;
        float dr=b.z-a.z,ds=c.z-a.z,ur=b.u-a.u,us=c.u-a.u,vr=b.v-a.v,vs=c.v-a.v;
        // Span intersections keep antennae, laundry lines and diagonal curtain walls cheap.
        bool slim=(right-left)*(bottom-top)>160&&abs(det)<.7f*((right-left)*(bottom-top));
        for(int y=top;y<=bottom;++y){
            int l=left,r=right;float yp=y+.5f-a.y;
            if(slim){
                float lo=-1e9f,hi=1e9f;
                auto clipedge=[&](float m,float q){
                    if(m>0)lo=max(lo,-q/m);else if(m<0)hi=min(hi,-q/m);else if(q<-.00002f)hi=-1e10f;
                };
                clipedge(rx,ry*yp);clipedge(sx,sy*yp);clipedge(-rx-sx,1-(ry+sy)*yp);
                if(lo>hi)continue;
                l=max(l,(int)floorf(a.x+lo-.0005f));r=min(r,(int)floorf(a.x+hi+.0005f));
            }
            Hit* row=image.a.data()+y*w;
            for(int x=l;x<=r;x++){
                float xp=x+.5f-a.x;
                float u=xp*rx+yp*ry,v=xp*sx+yp*sy;
                if(u<-.000012f||v<-.000012f||u+v>1.000012f)continue;
                float z=a.z+u*dr+v*ds;
                if(z>row[x].iz)row[x]={z,a.u+u*ur+v*us,a.v+u*vr+v*vs,id};
            }
        }
    }
    inline void poly(Node* pts,int count,M m,float width,float height,V normal=0){
        if(mirror&&m.k!=STREET)mirror->poly(pts,count,m,width,height,normal);
        constexpr float near=1.25f;
        int nearCount=0;
        for(int i=0;i<count;++i)nearCount+=dot(pts[i].p-cam.p,cam.f)<near;
        if(nearCount==count)return;
        Node tmp[8];
        if(nearCount){
            int n=0;
            for(int i=0;i<count;++i){
                Node a=pts[i],b=pts[(i+1)%count];
                float za=dot(a.p-cam.p,cam.f),zb=dot(b.p-cam.p,cam.f);
                if(za>=near)tmp[n++]=a;
                if((za>=near)!=(zb>=near)){
                    float f=(near-za)/(zb-za);
                    tmp[n++]={mix(a.p,b.p,f),mix(a.u,b.u,f),mix(a.v,b.v,f)};
                }
            }pts=tmp;count=n;
        }
        Vertex q[8];
        int out=15;
        for(int i=0;i<count;i++){auto a=pts[i];q[i]=vertex(a.p,a.u,a.v);
            out&=(q[i].x<0)|((q[i].x>=w)<<1)|((q[i].y<0)<<2)|((q[i].y>=h)<<3);
        }
        if(out)return;
        if(len2(normal)<1.e-8f)normal=un(cross(pts[1].p-pts[0].p,pts[2].p-pts[0].p));
        if(dot(cam.p-pts[0].p,normal)<0)normal=-normal;
        int id=surfaces.size();surfaces.push_back({normal,m,width,height});
        for(int i=2;i<count;i++)raster(q[0],q[i-1],q[i],id);
    }
    void quadUV(V a,V b,V c,V d,M m,float u,float v,float w,float h,V n=0){
        Node pts[]={{a,u,v},{b,u+w,v},{c,u+w,v+h},{d,u,v+h}};
        poly(pts,4,m,w,h,n);
    }
    inline void quad(V a,V b,V c,V d,M m){quadUV(a,b,c,d,m,0,0,len(b-a),len(d-a));}
    inline void tri(V a,V b,V c,M m){
        Node pts[]={{a,0,0},{b,len(b-a),0},{c,0,len(c-a)}};poly(pts,3,m,len(b-a),len(c-a));
    }
    inline void face(V p,V u,V v,M m){
        V o=p-(u+v)*.5f;quad(o,o+u,o+u+v,o+v,m);
    }
    inline void block(V p,V u,V v,V w,M m){
        V e=cam.p-p;
        auto side=[&](V a,V b,V c){
            float k=dot(e,c),sz=.5f*len2(c);
            if(k>sz)face(p+c*.5f,a,b,m);
            if(k< -sz)face(p-c*.5f,a,b,m);
        };
        side(u,v,w);side(w,v,u);side(u,w,v);
    }
    inline void box(V p,V size,M m){block(p,X*size.x,Y*size.y,Z*size.z,m);}
    inline void wire(V a,V b,float d,M m){
        if(len2(b-a)<1e-9f)return;
        V side=un(cross(b-a,cam.p-a))*d;
        face((a+b)*.5f,b-a,side,m);
    }
    void cable(V a,V b,float sag,float d,M m,int n=11){
        V p=a;
        for(int i=1;i<=n;++i){float u=i/float(n);V q=mix(a,b,u)-Y*(sag*4*u*(1-u));wire(p,q,d,m);p=q;}
    }
    void cyl(V a,V b,float r,M m,int n=9,float r2=-1,bool caps=true){
        if(r2<0)r2=r;
        V axis=un(b-a),u=ortho(axis),v=cross(axis,u),x=u;
        for(int i=1;i<=n;i++){
            float t=TAU*i/n;V y=u*cosf(t)+v*sinf(t);
            if(dot(cam.p-a,x+y)>-r)quad(a+x*r,a+y*r,b+y*r2,b+x*r2,m);
            if(caps){
                if(dot(cam.p-a,axis)<0)tri(a,a+y*r,a+x*r,m);
                if(dot(cam.p-b,axis)>0)tri(b,b+x*r2,b+y*r2,m);
            }x=y;
        }
    }
    void oval(V p,V u,V v,V w,M m,int n=9,int lat=6){
        for(int j=0;j<lat;j++){
            float lo=PI*(j/float(lat)-.5f),hi=lo+PI/lat;
            V a=p+v*sinf(lo),b=p+v*sinf(hi);float l=cosf(lo),k=cosf(hi);
            V x=u;
            for(int i=1;i<=n;i++){
                float t=TAU*i/n;V y=u*cosf(t)+w*sinf(t);
                quad(a+x*l,a+y*l,b+y*k,b+x*k,m);x=y;
            }
        }
    }
    void ell(V p,V d,M m,int n=9){oval(p,X*d.x,Y*d.y,Z*d.z,m,n,max(4,n/2));}
    void rim(V p,V u,V v,float r,float d,M m,int n=20){
        V a=p+u*r;
        for(int i=1;i<=n;++i){float t=TAU*i/n;V b=p+(u*cosf(t)+v*sinf(t))*r;wire(a,b,d,m);a=b;}
    }
    void label(V p,V u,V v,std::u16string text,V col,V bg,int type=0,bool vert=false){
        float n=text.size();int j=0;
        for(auto ch:text){
            V q=p+(vert?-v:u)*((j+.5f)/n-.5f);
            face(q,vert?u:u/n,vert?v/n:v,M(col,HAN,glyph(ch),type,fixedType?int(ch):0,bg));++j;
        }
    }
};

#include "render.h"
inline void rz(Surface&b,const Lens&l,V p,V q,V r,int id){
    V a,b1,c;
    auto proj=[&](V p){float z=1.f/p.z;return V(l.cx-.5f+p.x*l.F*z,l.cy-.5f-p.y*l.F*z,z);};
    a=proj(p);b1=proj(q);c=proj(r);
    int xl=max(0,int(ceilf(min(a.x,min(b1.x,c.x))))), xr=min(l.w-1,int(floorf(max(a.x,max(b1.x,c.x)))));
    int yl=max(0,int(ceilf(min(a.y,min(b1.y,c.y))))), yr=min(l.h-1,int(floorf(max(a.y,max(b1.y,c.y)))));
    if(xl>xr||yl>yr)return;
    V e=b1-a,f=c-a;
    float det=e.x*f.y-e.y*f.x;
    if(fabsf(det)<.00001f)return;
    float dx=f.y/det,dy=-f.x/det,ex=-e.y/det,ey=e.x/det;
    for(int y=yl;y<=yr;y++){
        float s0=(xl-a.x)*dx+(y-a.y)*dy,t0=(xl-a.x)*ex+(y-a.y)*ey;
        int i=y*l.w+xl;
        for(int x=0;x<=xr-xl;x++,i++){
            float s=s0+x*dx,t=t0+x*ex;
            if(s>=-.000005f&&t>=-.000005f&&s+t<=1.000005f){
                float z=a.z+s*e.z+t*f.z;
                if(z>b.inv[i]){b.inv[i]=z;b.id[i]=id;}
            }
        }
    }
}
void Surface::raster(const Set&s,const Lens&l,bool mirror){
    for(int i=0;i<int(s.ts.size());i++){
        auto &t=s.ts[i];
        if(mirror&&(t.m.k==ROAD||t.m.k==WALK||max(t.p.y,max(t.q.y,t.r.y))<-.06f))continue;
        V a=l.view(t.p),b=l.view(t.q),c=l.view(t.r);
        constexpr float near=.35f;
        int k=(a.z<near)+(b.z<near)+(c.z<near);
        if(k==3)continue;
        if(k==0){rz(*this,l,a,b,c,i);continue;}
        V p[4]={a,b,c,a},v[6];int m=0;
        for(int j=0;j<3;j++){
            if(p[j].z>=near)v[m++]=p[j];
            if((p[j].z>=near)!=(p[j+1].z>=near))
                v[m++]=mix(p[j],p[j+1],(near-p[j].z)/(p[j+1].z-p[j].z));
        }
        for(int j=1;j+1<m;j++)rz(*this,l,v[0],v[j],v[j+1],i);
    }
}

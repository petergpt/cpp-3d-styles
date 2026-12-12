// Twelve Steps From The Sea • the crossing. Original sets, light and performances.
// Mesh, raster and selected material routines adapted from our Sea Star Hotel (051).
#include "stage.h"
#include "shadow.h"
#include "clocks.h"
#include "father.h"
#include "jewel.h"
#include "shop.h"
#include "../shop/roofline.h"
#include "street.h"
#include "bank.h"
#include "modern.h"
#include "yesterday.h"
#include "metal.h"
#include "shade.h"
#include "foreground.h"
#include "optics.h"
#include "wet.h"
#include "reaction.h"
Lens camera(int w,int h){
    return Terrace::camera(w,h,present?Mei::drift():0.f);
}
Frame shoot(const Set&s,Lens l){
    int w=l.w,h=l.h;
    Grid g(s);Sunlight sun(s,w);
    Frame r;
    if(present){
        Lens rev=l;rev.w/=2;rev.h/=2;rev.F*=.5f;rev.cx*=.5f;rev.cy*=.5f;
        rev.f.y*=-1;rev.u.y*=-1;rev.r.y*=-1;rev.p.y=-.26f-l.p.y;
        Surface ref(rev.w,rev.h);ref.raster(s,rev,true);
        r=Frame(rev.w,rev.h);
        for(int y=rev.h/2;y<rev.h;y++)for(int x=0;x<rev.w;x++){
            int i=x+y*rev.w;V d=rev.ray(x+.5f,y+.5f),e=unit(-d);
            if(ref.id[i]<0){r.col[i]=Terrace::air(unit(d));continue;}
            const auto&t=s.ts[ref.id[i]];V p=rev.p+d/ref.inv[i],n=normAt(t,p);if(dot(n,e)<0)n=-n;
            r.col[i]=shade({p,n,e,.86f,hsh(x,y)},t.m,g,sun);
        }
    }
    const Set& firstPane=insert?crystals:glass;
    Surface b(w,h),win(w,h);b.raster(s,l);win.raster(firstPane,l);Frame film(w,h);
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        int i=x+y*w;
        V d=l.ray(x+.5f,y+.5f),e=unit(-d),c(.068,.11,.17);
        if(b.id[i]<0){film.col[i]=insert?c:Terrace::air(unit(d));film.z[i]=insert?25.f:580.f;continue;}
        auto&t=s.ts[b.id[i]];float z=1/b.inv[i];V p=l.p+d*z,n=normAt(t,p);if(dot(n,e)<0)n=-n;
        float grain=hsh(x,y,91);
        if(t.m.k==ROAD)c=road(p,e,t.m.c,grain,x,y,r);
        else{
            float ao=ambient(b,x,y,z,V(dot(n,l.r),dot(n,l.u),dot(n,l.f)),l.F,grain);
            c=shade({p,n,e,ao,grain},t.m,g,sun);
            if(present&&t.m.k==WALK)c=sidewalk(p,e,c,grain,x,y,r);
        }
        if(win.inv[i]>b.inv[i])c=glaze(c,l.p+d/win.inv[i],d,firstPane.ts[win.id[i]].m);
        film.z[i]=z;
        film.col[i]=c;
    }
    if(insert){
        // Composite back to front. A single depth pass hid the curved mineral
        // crystal behind the shopfront. Reuse this buffer at print resolution.
        fill(win.inv.begin(),win.inv.end(),0.f);
        win.raster(glass,l);
        for(int y=0,i=0;y<h;y++)for(int x=0;x<w;x++,i++){
            if(win.inv[i]<=b.inv[i])continue;
            V d=l.ray(x+.5f,y+.5f);
            film.col[i]=glaze(film.col[i],l.p+d/win.inv[i],d,glass.ts[win.id[i]].m);
        }
    }
    return film;
}
struct Bloom {
    int w,h;RGB a;
    Bloom(const Frame&f,int level,int rad){
        w=f.w;h=f.h;
        for(int i=0;i<level;i++){a=halfImage(i==0?f.col:a,w,h);w/=2;h/=2;}
        for(int j=0;j<3;j++)boxblur(a,w,h,min(rad,min(w,h)-1));
    }
    V at(float x,float y,int W,int H)const{return bilerp(a,w,h,(x+.5f)*w/W-.5f,(y+.5f)*h/H-.5f);}
};
float transfer(float x){
    x=max(0.f,x);
    return sqrtf(sat((x*(2.27f*x+.036f))/(x*(2.27f*x+.57f)+.177f)));
}
Bytes develop(Frame&f,int w,int h){
    Bloom lens(f,1,max(1,int(.0024f*f.w))),mid(f,2,max(2,int(.0038f*f.w))),air(f,3,max(3,int(.0073f*f.w)));
    Bytes out(w*h*3);int k=0;
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        float u=(x+.5f)*f.w/w-.5f,v=(y+.5f)*f.h/h-.5f;
        V c=lensSample(f,u,v,10.1f-ss(.6f,.717f,beat)*1.44f);
        V ga=lens.at(u,v,f.w,f.h),gb=mid.at(u,v,f.w,f.h),gc=air.at(u,v,f.w,f.h);
        float d=sq((x+.5f)/w-.5f)*4.f+sq((y+.5f)/h-.5f)*2.74f;
        c=c*.78f+ga*.125f+gb*.061f+gc*.045f+pos(gb-.172f)*V(.15,.065,.052)+pos(ga-.49f)*V(.114,.052,.035);
        c*=insert?.86f-.197f*d:1.045f-.184f*d;
        V col=V(transfer(c.x),transfer(c.y),transfer(c.z));
        col+=V(.014,.024,.028)*(1-sat(luma(col)*2.2f));
        for(int j=0;j<3;j++)out[k++]=uc(.5f+255*sat(col[j]));
    }
    return out;
}
// The return to the bank is centred on the pedestrian signal. Two moving
// sets share one lens, the same roofline and the same traffic-light clock.
Frame streetLight(const Lens&l,bool today){
    present=today;
    Set s;s.ts.reserve(154000);s.t=seconds;
    signs.clear();dials.clear();glass.ts.clear();crystals.ts.clear();
    neighbours(s);
    if(present){bank(s);now(s);}else{wingkee(s);if(!insert)yesterday(s);}
    // The old lettering fades out of the varnish before the new lettering
    // lights. Do this in the material, including its bevel, shadows and
    // reflection. The two names never occupy a board at the same instant.
    for(auto &board:signs){
        if(board.w<1.6f||board.p.y<2.53f||insert)continue;
        float change=abs(board.p.x)<2.41f?210.5f:205.5f;
        float tick=311.f*beat;
        board.inscription=today?ss(change,change+14.f,tick):1.f-ss(change-16.f,change,tick);
    }
    Frame a=shoot(s,l);
    if(present)rain(a,l);else{focus(a,l);motes(a,l);}
    return a;
}
Frame streetExposure(const Lens&l,int frame){
    if(insert||frame<=181)return streetLight(l,false);
    if(frame>=235)return streetLight(l,true);
    Frame a=streetLight(l,false),b=streetLight(l,true);
    float t=float(frame);
    // The high rises form behind the tiles first. The light on the pavement
    // changes last. Use depth and the real sign plane, even as the lens drifts.
    float skyline=ss(181.f,222.f,t),front=ss(190.f,231.f,t),roadway=ss(196.f,235.f,t);
    for(int y=0,i=0;y<l.h;y++)for(int x=0;x<l.w;x++,i++){
        V ray=l.ray(x+.5f,y+.5f);
        V wall=l.p+ray*((.536f-l.p.z)/ray.z);
        float far=ss(11.65f,18.8f,min(a.z[i],b.z[i]));
        float sky=max(far*ss(2.9f,3.67f,wall.y),ss(3.32f,4.71f,wall.y));
        float ground=ss(.43f,-.31f,wall.y);
        float k=mix(mix(front,skyline,sky),roadway,ground);
        V old=a.col[i],now=b.col[i];
        // Weight luminous sources in a gently compressed space to stop a
        // lamp hanging on until the final frame of the outgoing exposure.
        float wo=(1-k)/(1+.86f*max(0.f,luma(old)));
        float wn=k/(1+.86f*max(0.f,luma(now)));
        V c=(old*wo+now*wn)*(1/(wo+wn));
        a.col[i]=c;
        a.z[i]=1.f/mix(1.f/a.z[i],1.f/b.z[i],k);
    }
    return a;
}
int main(int argc,char**argv){
    if(argc!=7)return 1;
    insert=string(argv[1])=="father";if(!insert&&string(argv[1])!="crossing")return 1;
    int w=atoi(argv[2]),h=atoi(argv[3]),total=atoi(argv[4]),first=atoi(argv[5]),count=atoi(argv[6]);
    if(w<32||h<32||total<1||first<0||count<1||first+count>total)return 1;
    numerals();
    for(int n=first;n<first+count;n++){
        beat=n/float(max(1,total-1));
        // The edit holds the wide action while the 78-frame insert runs. Its
        // seconds hand ticks at 6 / 30 / 54, and again as we rejoin the wide.
        seconds=insert?5.75f+beat*(77.f/24.f):13.f*beat;
        mechanism=seconds+(!insert&&seconds>=5.75f?3.25f:0.f);
        present=!insert&&seconds>=8.8f;
        float scale=w>1700?1.25f:1.68f;
        Lens l=camera(int(w*scale),int(h*scale));
        Frame f=streetExposure(l,n);
        // Keep one foreground performance and one lens throughout the change.
        Mei::portrait(f,l);
        Bytes a=develop(f,w,h);
        if(fwrite(a.data(),1,a.size(),stdout)!=a.size())return 2;
    }
    return 0;
}

#include "sliver.h"
static int sampling(int w){
    if(auto s=getenv("SKYSAMPLES"))return std::clamp(atoi(s),1,4);
    return w>=1600?2:2;
}
Camera harbourLens(int w,int h,float t){
    float s=6.96f*t;
    float eased=t*t*(3-2*t);
    float yaw=(t-.5f)*.032f+.0011f*sinf(1.81f*s+.32f);
    float pitch=.00076f*sinf(1.41f*s+1.25f)-.008f*(eased-.5f);
    float roll=.00151f*sinf(.93f*s+.42f)+.00061f*sinf(2.24f*s+.247f);
    V eye(-4.91f+t*9.25f,10.83f+.09f*sinf(1.46f*s-.53f),-.85f+3.71f*t);
    return Camera(w,h,eye,yaw,pitch,roll,1.151f+.014f*eased,.646f);
}
void harbour(int w,int h,float t,bool passage=false){
    Timer watch;
    int ssamp=sampling(w);
    Camera cam=passage?Sliver::lens(w,h,t):harbourLens(w,h,t);
    Stage g(cam.scaled(ssamp),t,t*(passage?3.83f:6.96f));
    auto [lo,hi]=passage?Sliver::sightline(cam):pair<int,int>{0,w};
    if(passage&&hi<=lo){
        g.image.reset();Frame out(w,h);
        Sliver::reveal(out,cam,t,g.s,ssamp);watch.mark("balcony");writeFrame(out.color);return;
    }
    city(g);watch.mark("city");
    BoatPose hero=passage?Sliver::ferryPose(g):heroPose(g);
    ferry(g,hero);wash(g,hero);
    ferry(g,BoatPose({173-31*t,.06f*sinf(1.4f*g.s),558+7*t},-.231f,.006f,.002f,.94f,93),false);
    lighter(g,{-247+13.6f*t,.034f,743.92f},.32f,1.17f,801);
    lighter(g,{412-16.81f*t,.034f,1221.92f},-.44f,1.58f,387);
    channelWash(g,{173-31*t,.01f,558+7*t},-.231f,.94f,-1,93,1.31f);
    channelWash(g,{-247+13.6f*t,.014f,743.92f},.32f,1.17f,1,801,.92f);
    channelWash(g,{412-16.81f*t,.013f,1221.92f},-.44f,1.58f,-1,387,.91f);
    watch.mark("boats");
    float weatherTime=g.s+(passage?52.41f:0.f);
    Sky sky(cam,weatherTime,lo,hi);watch.mark("sky");
    Frame out(w,h);float inv=1.f/(ssamp*ssamp);
    for(int x=lo;x<hi;x++){
        float sy=cam.cy+cam.F*(cam.f.y+cam.r.y*(x-cam.cx)/cam.F-.176f)/cam.u.y;
        out.breakLight[x]=sky.storm.at(x,(int)sy).color;
    }
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        if(x<lo||x>=hi){out.coverage(x,y)=1;continue;}
        auto&weather=sky.storm(x,y);V c=0;
        float zmin=1e8f,cov=0;
        for(int j=0;j<ssamp;j++)for(int i=0;i<ssamp;i++){
            int u=x*ssamp+i,v=y*ssamp+j;const Hit&a=g.image(u,v);
            V ray=g.cam.ray(u+.5f,v+.5f);
            if(!a.id){
                if(ray.y< -g.cam.p.y/1531.f)continue;
                c+=weather.color;cov++;continue;
            }
            float dep=1.f/a.iz;V p=g.cam.p+ray*dep;
            auto& surf=g.surfaces[a.id];
            if(dep<230&&surf.m.k!=FOAM){
                float waterline=.023f+.084f*sinf(p.x*1.78f+p.z*1.14f-4.61f*g.s)+.089f*(noise(p.x*3.32f,p.z*4.25f-g.s*3.8f,291)-.5f);
                if(p.y<waterline)continue;
                out.hull[x]=y;
            }
            if(p.y<-.026f)continue;
            if(dep>310&&dep<1350&&p.y<3.f&&surf.m.k==HULL)out.channel[x]=y;
            zmin=min(zmin,dep);
            V col=marineShade(g.surfaces[a.id],p,un(-ray),a.u*dep,a.v*dep,dep,dep/g.cam.F,g.s,dep<230?&hero:nullptr,&weather);
            float alpha=1.f;
            if(surf.m.k==FOAM){
                float along=a.u*dep,sp=a.v*dep;
                float texture=noise(along*3.83f-g.s*11.49f,sp*6.13f,surf.m.seed);
                alpha=surf.m.a*ss(.54f,.11f,abs(sp-.5f))*(.34f+.64f*texture);
                alpha=sat(alpha);
            }
            c+=applyMist(col,weather,dep,p.y)*alpha;
            cov+=alpha;
        }
        out.color(x,y)=c*inv;out.coverage(x,y)=cov*inv;out.z(x,y)=zmin>=1e7f?0:zmin;
    }
    g.image.reset();sky.storm.reset();
    drawSpots(out,g,cam);watch.mark("shade");
    Sea water(cam,weatherTime,hero);water.fill(out);watch.mark("sea");
    if(passage)Sliver::reveal(out,cam,t,g.s,ssamp);
    else{pierForeground(out,cam,t,g.s);rain(out,cam,g.s,1.34f);glow(out.color,1.16f);}
    watch.mark("glow");
    writeFrame(out.color);watch.mark("out");
    if(getenv("SKYTIME"))fprintf(stderr,"%zu surfaces\n",g.surfaces.size());
}
int main(int argc,char**argv){
    if(argc!=7){fprintf(stderr,"Usage: ./render SHOT WIDTH HEIGHT TOTAL FIRST COUNT\n");return 2;}
    string shot=argv[1];int w=atoi(argv[2]),h=atoi(argv[3]),n=atoi(argv[4]),first=atoi(argv[5]),count=atoi(argv[6]);
    if(w<8||h<4||n<1||first<0||count<0||first+count>n)return 2;
    for(int j=0;j<count;j++){
        float t=n>1?(first+j)/float(n-1):0;
        if(shot=="harbour")harbour(w,h,t);
        else if(shot=="sliver")harbour(w,h,t,true);
        else if(shot=="roofs")Lane::render(w,h,t,sampling(w));
        else{fprintf(stderr,"Unknown shot %s\n",shot.c_str());return 2;}
    }
    return 0;
}

#pragma once
// Integrate the projected camera motion over a short shutter. Near masonry moves by
// several times the width of the distant windows, so expose the depth planes separately.
inline void shutter(Layer&layer,const Camera&cam,const Mask&depth,float t,bool near){
    constexpr float half=.183f/91.f;
    Camera before=lens(cam.w,cam.h,t-half),after=lens(cam.w,cam.h,t+half);
    Pic src=layer.c;Mask mask=layer.a;
    float nominal=near?8.82f:24.6f;
    for(int y=0;y<cam.h;++y){
        int l=cam.w,r=0;
        for(int x=0;x<cam.w;x++)if(mask(x,y)>.001f){l=min(l,x);r=max(r,x);}
        if(l>r)continue;
        for(int x=max(0,l-19);x<=min(cam.w-1,r+19);x++){
            float z=mask(x,y)>.051f?depth(x,y):nominal;
            V p=cam.p+cam.ray(x+.5f,y+.5f)*z;
            V vel=after.project(p)-before.project(p);
            float width=max(abs(vel.x),abs(vel.y));if(width<.47f)continue;
            int samples=std::clamp(1+int(width*.79f),3,15);
            V c=0;float alpha=0,weight=0;
            for(int i=0;i<samples;i++){
                float a=(i+.5f)/samples-.5f;
                float sx=x+vel.x*a,sy=y+vel.y*a;
                float w=1-.33f*sq(a*2);
                c+=src.sample(sx,sy)*w;alpha+=mask.sample(sx,sy)*w;weight+=w;
            }
            layer.c(x,y)=c/weight;layer.a(x,y)=alpha/weight;
        }
    }
}

struct ShadowProjection{
    V u=unit(cross(Y,lowSun)),v=unit(cross(lowSun,u)),aim=V(0,1.63,.03);
    int w,h;float sf;
    vector<float> z;
    bool detail;
    ShadowProjection(const Set&s,int width,bool detail=false):detail(detail){
        if(present){w=h=0;sf=0;return;}
        w=max(1300,min(3900,int(width*1.52f)));
        if(insert&&!detail)w=min(w,1632);
        h=w*.75f;sf=w/11.f;
        // Spend the shadow map on the two displayed watches in the close-up.
        // The previous whole-shop map could put the entire arbor in one cell.
        if(detail){aim={-.776f,.837f,-.017f};sf=w/.91f;}
        else if(insert){aim={-.85f,1.22f,-.05f};sf=w/5.5f;}
        z.assign(w*h,-100);
        auto project=[&](V p){p-=aim;return V(w*.5f+sf*dot(p,u),h*.5f+sf*dot(p,v),dot(p,lowSun));};
        for(auto&t:s.ts){
            if(t.m.k==GLOW||t.m.k==WIRE||t.m.k==ROAD)continue;
            V a=project(t.p),b=project(t.q),c=project(t.r);
            int x0=max(0,int(ceilf(min({a.x,b.x,c.x})))),x1=min(w-1,int(floorf(max({a.x,b.x,c.x}))));
            int y0=max(0,int(ceilf(min({a.y,b.y,c.y})))),y1=min(h-1,int(floorf(max({a.y,b.y,c.y}))));
            if(x1<x0||y1<y0)continue;
            V e=b-a,f=c-a;float d=e.x*f.y-e.y*f.x;
            if(abs(d)<.0004f)continue;
            V stepA(f.y/d,-f.x/d,0),stepB(-e.y/d,e.x/d,0);
            for(int y=y0;y<=y1;y++){
                float a0=(x0-a.x)*stepA.x+(y-a.y)*stepA.y,b0=(x0-a.x)*stepB.x+(y-a.y)*stepB.y;
                int k=x0+y*w;
                for(int x=0;x<=x1-x0;x++,k++){
                    float i=a0+x*stepA.x,j=b0+x*stepB.x;
                    if(i>=-.00001f&&j>=-.00001f&&i+j<=1.00001f)z[k]=max(z[k],a.z+e.z*i+f.z*j);
                }
            }
        }
    }
    inline float visibility(V p,float nl)const{
        V d=p-aim;
        float x=w*.5f+sf*dot(d,u),y=h*.5f+sf*dot(d,v);
        int i=int(x),j=int(y);
        if(i<2||j<2||i>=w-3||j>=h-3)return 1;
        if(detail){
            float t=dot(d,lowSun)+.00047f+min(6.f,1.34f/max(.18f,nl))/sf;
            float fx=x-i,fy=y-j,visibility=0;
            auto row=[&](int offset){
                auto a=&z[(j+offset)*w+i];
                return (1.f-fx)*(a[-1]<t)+(2.f-fx)*(a[0]<t)+(1.f+fx)*(a[1]<t)+fx*(a[2]<t);
            };
            visibility=(1.f-fy)*row(-1)+(2.f-fy)*row(0)+(1.f+fy)*row(1)+fy*row(2);
            return visibility*.0625f;
        }
        float t=dot(d,lowSun)+.0017f+min(7.f,1.6f/max(.18f,nl))/sf;
        float v=0;
        for(int l=-1;l<2;l++){
            auto a=&z[(j+l)*w+i];
            v+=(a[-1]<t)+(a[0]<t)*2+(a[1]<t);
        }
        return v/12.f;
    }
};
struct Sunlight{
    ShadowProjection room;
    vector<ShadowProjection> watch;
    Sunlight(const Set&s,int width):room(s,width){
        if(insert)watch.emplace_back(s,width,true);
    }
    float visibility(V p,float nl)const{
        if(!watch.empty()){
            const auto& local=watch[0];
            V d=p-local.aim;
            float edge=max(abs(dot(d,local.u)),abs(dot(d,local.v))/.75f);
            if(edge<.35f)return local.visibility(p,nl);
            if(edge<.447f)return mix(local.visibility(p,nl),room.visibility(p,nl),ss(.35f,.447f,edge));
        }
        return room.visibility(p,nl);
    }
};

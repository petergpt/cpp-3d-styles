struct Grid{
    static constexpr int NX=32,NY=32;
    vector<PointLight> cell[NX*NY];vector<PointLight> none;
    Grid(const Set&s){
        for(auto a:s.lights){
            for(int i=max(0,int((a.a.x-a.maxD)*.5+16));i<=min(NX-1,int((a.a.x+a.maxD)*.5+16));i++)
            for(int j=max(0,int((a.a.y-a.maxD)*.5+4));j<=min(NY-1,int((a.a.y+a.maxD)*.5+4));j++)
                cell[i+NX*j].push_back(a);
        }
    }
    inline const vector<PointLight>& at(V p)const{
        int a=int(p.x*.5f+16),b=int(p.y*.5f+4);
        if((unsigned)a>=NX||(unsigned)b>=NY)return none;
        return cell[a+b*NX];
    }
};
inline float dirt(float x,float y){
    return fb(1.52f*x,1.52f*y)*.62f+.25f*noise(14*x,17*y)+.13f*noise(72*x,62*y);
}
inline float joint(float u){return abs(fract(u)-.5f);}
inline float quad(float a){return sq(sq(a));}
inline float ambient(const Surface&b,int x,int y,float z,V n,float F,float grain){
    int w=b.w,h=b.h;
    constexpr float dx[]={1.f,-.72f,.11f,.83f,-.92f,.41f,.08f,-.63f,.96f,-.53f};
    constexpr float dy[]={.045f,.64f,-.95f,.53f,-.26f,-.89f,.99f,-.75f,.33f,.80f};
    float R=min(125.f,.75f*F/z);
    float sign=grain>.5f?-1:1;
    float occ=0;
    for(int i=0;i<10;i++){
        float r=(.022f+.014f*i*i)*R*(.71f+grain*.52f)+1.53f;
        int X=int(x+sign*(dx[i]*r)+.5f),Y=int(y+dy[i]*r+.5f);
        if((unsigned)X>=w||(unsigned)Y>=h)continue;
        float iz=b.inv[Y*w+X];
        if(iz<=0)continue;
        float dz=1/iz-z;
        float s=z/F;
        V v{(X-x)*s+(x-w*.5f)*dz/F,(y-Y)*s+(h*.5f-y)*dz/F,dz};
        float d=dot(v,v);
        float a=dot(n,v)/sqrtf(d+.00001f);
        occ+=sat(a-.075f)*sat(1-d*1.36f);
    }
    return max(.12f,1-.171f*occ);
}

// Aperture integration. For the close pass we scatter each exposed sample as a
// soft-edged hexagon using three oblique sweeps and fractional end coverage.
void focus(Frame&f,Lens l){
    if(!insert)return;
    int w=f.w,h=f.h;
    vector<float> radii(w*h);
    V p1=l.view({-.904f,.81f,-.114f}),p2=l.view({-.701f,.831f,.011f});
    float distance=mix(p1.z,p2.z,ss(.112f,.666f,beat))-.0007f;
    for(int y=0,i=0;y<h;y++)for(int x=0;x<w;x++,i++){
        float k=abs(1.f/distance-1.f/f.z[i]);
        // Retain the rack to the nearer fob. A slightly deeper stop keeps both
        // the raised hands and their shadows legible as we settle on enamel.
        radii[i]=min(.025f*w,k*.0225f*w);
    }
    RGB b(w*h);
    struct Sample{
        V c;float a;
        Sample& operator+=(const Sample&t){c+=t.c;a+=t.a;return *this;}
    };
    vector<Sample> d(max(w,h)+3);
    for(int pass=0;pass<3;pass++){
        int sx=pass==0?1:pass==1?1:-1,sy=pass==0?0:1;
        int delta=sx+sy*w;
        auto scan=[&](int x0,int y0){
            int n=min(sx>0?w-x0:x0+1,sy?h-y0:w);
            if(n<1)return;
            fill(d.begin(),d.begin()+n+1,Sample{{},0});
            int start=x0+y0*w;
            for(int j=0,i=start;j<n;j++,i+=delta){
                float r=radii[i]*(pass==0?.519f:.462f);
                int s=int(r);float a=r-s;
                int left=max(0,j-s),right=min(n,j+s+1);
                float q=1/(2*r+1);V c=f.col[i]*q;
                d[left]+={c,q};d[right]+={-c,-q};
                if(left>0){d[left-1]+={c*a,q*a};d[left]+={-c*a,-q*a};}
                if(right<n){d[right]+={c*a,q*a};d[right+1]+={-c*a,-q*a};}
            }
            Sample sum{{},0};
            for(int j=0,i=start;j<n;j++,i+=delta){
                sum+=d[j];b[i]=sum.c*(1.f/max(1e-5f,sum.a));
            }
        };
        if(pass==0){for(int y=0;y<h;y++)scan(0,y);}
        else{
            for(int x=0;x<w;x++)scan(x,0);
            for(int y=1;y<h;y++)scan(sx>0?0:w-1,y);
        }
        swap(b,f.col);
    }
}
void motes(Frame&f,const Lens&l){
    int count=insert?106:524;
    for(int i=0;i<count;i++){
        // A mote leaving the crop must not reseed the rest of the room.
        Rnd rng(32894+1777*i);
        V p;
        if(insert)p=V(rng(-1.198f,-.375f),rng(.657f,1.078f),rng(-.229f,.27f));
        else p=V(rng(-2.396f,2.39f),rng(.223f,2.423f),rng(.017f,2.699f));
        float t=seconds*rng(.351f,1.472f)+rng(0,9);
        p+=(X*(.028f*sinf(t*.81f))+Y*(.023f*sinf(t))+.021f*Z*cosf(1.43f*t))*(insert?.41f:1.f);
        V a=l.proj(p);if(a.z<.24f)continue;
        int x=a.x,y=a.y;
        if((unsigned)x>=l.w||(unsigned)y>=l.h)continue;
        float b=ss(.22f,.95f,noise(p.x*3.7f,p.y*6.27f+seconds*.073f))*(.026f+.226f*quad(rng()));
        float size=l.w*(.00028f+.00037f*rng());
        if(insert)size+=l.w*.0041f*abs(1/a.z-1.f/.682f);
        float energy=b/(1.f+.33f*size);
        int r=ceilf(size*1.5f);
        for(int yy=max(y-r,0);yy<=min(y+r,l.h-1);yy++)for(int xx=max(x-r,0);xx<=min(x+r,l.w-1);xx++){
            int j=xx+yy*l.w;
            if(a.z>f.z[j])continue;
            float k=(sq(xx-a.x)+sq(yy-a.y))/(sq(size)+1e-3f);
            f.col[j]+=V(1,.743,.39)*(energy*expf(-k));
        }
    }
}
inline V lensSample(const Frame&f,float u,float v,float center){
    int i=min(max(0,int(v)),f.h-1)*f.w+min(max(0,int(u)),f.w-1);
    float z=f.z[i];
    float radius=.38f+.000177f*f.w;
    if(!insert)radius+=min(2.15f,f.w*.0094f*abs(1.f/z-1.f/center));
    V c=bilerp(f.col,f.w,f.h,u+.15f*radius,v+.83f*radius);
    c+=bilerp(f.col,f.w,f.h,u+.748f*radius,v-.21f*radius);
    c+=bilerp(f.col,f.w,f.h,u-.17f*radius,v-.817f*radius);
    c+=bilerp(f.col,f.w,f.h,u-.783f*radius,v+.192f*radius);
    return c*.20f+bilerp(f.col,f.w,f.h,u,v)*.20f;
}

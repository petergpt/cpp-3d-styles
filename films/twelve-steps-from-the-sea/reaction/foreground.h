// Camera is just behind the waiting woman. Her hair and canopy live in a
// separate near-focus pass. The sharp focal plane remains across the road.
void witness(Set&s,const Lens&l){
    float t=seconds,move=ss(-.25f,1.2f,beat),shift=ss(8.86f,10.28f,t);
    V R=l.r,F=unit(cross(Y,R)),U=Y;
    float z=1.553f-.111f*move+.009f*ss(10.6f,13.7f,t);
    float side=beat>.442f?.195f:0.f;
    V p=l.p+F*z+R*(side+.737f-.037f*move-.051f*shift+.008f*sinf(t*1.072f))-Y*l.p.y;
    float look=.133f+.054f*sinf(.721f*t)+.16f*shift;
    V r=rot(R,Y,look),f=rot(F,Y,look);
    V head=p+Y*(1.393f-.016f*ss(8.94f,9.62f,t)+.008f*sinf(t*1.67f));
    M coat{V(.019,.072,.077),FABRIC},hair{V(.212,.234,.229),HAIR};
    s.oval(head,r*.099f,U*.137f,f*.116f,M(V(.293,.151,.086),FLESH),24);
    auto cap=[&](float a,float j){
        float A=a*PI*2;
        float h=j*PI*.555f-.04f;
        float wave=.028f*sinf(A*13+j*7)+.011f*sinf(28*A+7*j)+.014f*sinf(A*43+j*9);
        float k=1+.11f*sinf(PI*min(1.f,j*3.f))+wave;
        float width=(.108f+.015f*sinf(PI*j))*cosf(h*.915f)*k;
        float fall=.124f*(1-.58f*ss(.1f,.9f,sinf(A)))+.006f*sinf(A*23);
        float y=.156f*sinf(h)-fall*sq(1-j);
        return head+r*(cosf(A)*width)+f*(sinf(A)*width*1.15f-.026f)+Y*y;
    };
    s.grid(cap,72,23,hair);
    Rnd rng(1994);
    for(int i=0;i<260;i++){
        float a=rng(),u=rng(.041,.631),end=rng(-.073,.052);
        M m{mix(V(.054,.064,.071),V(.55,.575,.547),rng()),HAIR};
        V p=cap(a,u);
        for(int j=1;j<=6;j++){
            float d=j/6.f;
            V q=cap(a+.01f*sinf(d*4+a*28),mix(u,end,d));
            q+=unit(q-head)*(.001f+.0044f*sinf(PI*d));
            s.line(p,q,rng(.00035f,.00128f),m,3);p=q;
        }
    }
    V neck=p+Y*1.222f;
    s.oval(neck+r*.015f-f*.014f,r*.201f,Y*.082f,f*.11f,coat,24);
    s.oval(neck-Y*.16f,r*.213f,Y*.211f,f*.132f,coat,26);
    s.oval(neck-r*.182f-Y*.173f,r*.084f-Y*.023f,Y*.18f,f*.083f,coat,19);
    s.oval(neck+Y*.025f,r*.152f,U*.071f,f*.125f,M(V(.024,.081,.078),FABRIC),21);
    float yaw=.23f+.053f*sinf(t*.97f)+.115f*shift;
    V N=unit(Y+R*(.285f+.069f*shift+.041f*sinf(.862f*t))+F*(.099f+.043f*sinf(.54f*t)));
    V V0=unit(cross(N,F)),V1=cross(V0,N);
    V apex=p+R*(.235f+.019f*sinf(1.32f*t))+Y*(1.951f-.026f*shift+.009f*sinf(t*.832f))+F*.085f;
    s.cyl(apex-N*1.18f,apex+N*.023f,.007,iron,12);
    for(int i=0;i<8;i++){
        auto panel=[&](float a,float j){
            float phi=yaw+(i+a)*PI*.25f;
            float k=sinf(PI*a)*j;
            float rr=.52f*j*(1-.065f*sq(j)*k);
            return apex+(V0*cosf(phi)+V1*sinf(phi))*rr-N*(.224f*j*j+.053f*j-.023f*k);
        };
        M m{V(.546f,.028f,.011f)*(.814f+.32f*hsh(i,85)),SHADE_RED};
        s.grid(panel,14,14,m);
        for(int j=0;j<12;j++)s.line(panel(0,j/12.f)-N*.004f,panel(0,(j+1)/12.f)-N*.004f,.003f,iron);
        s.line(apex-N*.30f,panel(0,.62f),.0028f,lead);
        for(int j=0;j<12;j++)s.line(panel(j/12.f,1),panel((j+1)/12.f,1),.003f,M(V(.198,.014,.005),FABRIC));
        s.ell(panel(0,1)-N*.001f,{.006,.011,.007},lead,6);
    }
}
void nearPass(Frame&dst,Lens l){
    if(insert)return;
    l.w/=2;l.h/=2;l.F*=.5f;l.cx*=.5f;l.cy*=.5f;
    int w=l.w,h=l.h;
    Set s;witness(s,l);
    Surface b(w,h);b.raster(s,l);
    RGB c(w*h);vector<float>a(w*h);
    for(int i=0;i<w*h;i++){
        int id=b.id[i];if(id<0)continue;
        auto&t=s.ts[id];
        V d=l.ray(i%w+.5f,i/w+.5f),p=l.p+d/b.inv[i];
        V n=normAt(t,p);if(dot(n,d)>0)n=-n;
        float rim=sat(1.f+dot(n,unit(d))),sky=sat(n.y*.785f+.315f);
        V k=present?V(.044f,.093f,.112f):V(.136f,.164f,.177f);
        V spl=present?V(.093,.16,.18):V(.297,.214,.093);
        V col=t.m.c*k*(.17f+.84f*sky+.44f*rim);
        if(t.m.k==SHADE_RED){
            float q=.348f+.53f*sat(dot(-n,lowSun))+.166f*noise(p.x*9,p.z*11);
            col=t.m.c*q*(present?V(.38,.41,.43):V(.51,.50,.39));
            col+=V(.52,.047,.011)*(.063f+.23f*quad(rim));
        }else if(t.m.k==HAIR){
            col+=spl*(.052f+.61f*sq(rim))*(.09f+.88f*sky);
            col+=t.m.c*(.19f*sq(sat(dot(n,lowSun))));
        }
        a[i]=1;c[i]=col;
    }
    int radius=max(2,int(w*.0065f));
    for(int k=0;k<3;k++){boxblur(a,w,h,radius);boxblur(c,w,h,radius);}
    for(int y=0;y<dst.h;y++)for(int x=dst.w/2;x<dst.w;x++){
        int i=x+y*dst.w;
        int j=min(y/2,h-1)*w+min(x/2,w-1);
        dst.col[i]=dst.col[i]*(1-sat(a[j]))+c[j];
    }
}

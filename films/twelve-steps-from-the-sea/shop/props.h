void pot(Set&s,V foot,float size,int seed,bool herb){
    Rnd g(seed+956);
    float r=size*.39f;
    M clay{mix(V(.13,.050,.023),V(.63,.25,.092),g()),PAINT};
    if(seed%4==1&&!herb)clay=M(V(.13,.26,.23),ENAMEL);
    V a=foot+Y*(size*.75f);
    s.cyl(foot,a,r*.66,clay,12,r);
    s.cyl(a-Y*(size*.14),a,r*1.06f,clay,12,r*1.1f);
    s.cyl(a,a+Y*.006,r*.88f,tar,12);
    int count=herb?33:14;
    for(int i=0;i<count;i++){
        float b=g(0,6.283f),d=g(.14,.82),h=g(.43f,1.54f)*(1.12f-.64f*d);
        V dir=X*cosf(b)+Z*sinf(b);
        V v=cross(dir,Y);
        V x=a+dir*(r*d*.53f),y=x+Y*(size*h)+dir*size*d;
        V stem=bz(x,x+Y*(size*h),y,.5f);
        M m{V(g(.073,.18),g(.19,.42),g(.024,.087)),GREEN};
        if(herb)m.c=V(.33,.57,.052)*g(.43,1.25);
        s.line(x,stem,.008f*size,m,3);
        s.line(stem,y,.007f*size,m,3);
        int k=herb?6:3;
        for(int j=0;j<k;j++){
            float t=1.f-float(j)/k*.84f;
            V p=t<.5?mix(x,stem,2*t):mix(stem,y,2*t-1);
            float L=size*(herb?g(.14,.32):g(.31,.81));
            V u=unit(dir*g(-1,1)+v*((j&1)?1:-1)+Y*g(.08,.63));
            V l=p+u*L-Y*(L*g(.1,.84));
            V v1=(l+p)*.5f+Y*(L*.19f);
            V b1=unit(cross(u,Y))*L*(herb?.32f:g(.11,.35));
            s.tri(p,v1+b1,l,m);s.tri(p,l,v1-b1-Y*(.12*L),m);
        }
    }
}
void compressor(Set&s,V p,float w,int seed){
    Rnd g(37427+seed);
    float h=g(.51,.69)*w,z=.22*w,r=h*.407f;
    M caseM{V(.54,.53,.44)*g(.57,1.18),PAINT};
    s.bevel(p,{w,h,2*z},.026f,caseM);
    V front=p+Z*(z+.001f);
    s.box(front+X*(.365*w),{w*.16f,h*.67f,.006},M(V(.17,.168,.138),AC,45));
    s.box(front+X*(.36*w)+Y*(.26*h)+Z*.006f,{w*.134f,.046f,.006},M(seed%3?V(.06,.152,.205):V(.47,.082,.015),PAINT));
    V a=front-X*(.14*w);
    if(seed%4==2){
        s.box(a+Z*.006,{.61f*w,h*.81f,.014},M(V(.105,.115,.096),AC,56));
        for(int i=-1;i<=1;i++)s.box(a+Z*.021+X*(.18f*w*i),{.014,h*.83f,.018},caseM);
    }else{
        s.cyl(a,a+Z*.012,r*1.06,tar,24);
        for(int j=0;j<4;j++){
            V v=rot(X,Z,seed*.47f+j*PI/2);
            s.oval(a+v*r*.52+Z*.018,v*(.43*r),cross(v,Z)*r*.24,Z*.008,iron,7);
        }
        s.cyl(a+Z*.02,a+Z*.034,r*.21,lead,9);
        for(int j=0;j<3;j++)s.hoop(a+Z*.036,X,Y,r*(.38+.31*j),.007,lead,14,4);
        for(int j=0;j<4;j++){
            V v=rot(X,Z,j*PI/4);
            s.line(a-v*r+Z*.034,a+v*r+Z*.034,.006,lead,4);
        }
    }
    for(int j:{-1,1}){
        V b=p+X*(.34*w*j)-Y*(h*.5+.023);
        s.box(b,{.04,.052,2.32f*z},rust);
        s.beam(b-Z*z-Y*.18,b+Z*z,.023,.027,iron,X);
    }
    V pipe=p+X*(.51*w)-Y*.08,Z1=pipe-Y*.34f+X*.17-Z*.37;
    s.curve(pipe,pipe+X*.26,pipe+X*.25-Y*.37,Z1,.027,lead,7);
    s.curve(pipe-Y*.056,pipe+X*.25-Y*.19,pipe+X*.05-Y*.52,Z1-Y*.03,.013,wire,7);
}
// mode 0 hangs outside the rail and doubles over it. 1 is a T-shirt; 2 is a split pair.

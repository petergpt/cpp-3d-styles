V signalPaint(const M&m,V p,float &spec,V &em){
    float x=(p.x-m.a)/.157f,y=(p.y-m.b)/.157f;
    bool green=m.b<2.1f;
    float k=green?.68f+.291f*cosf((seconds-8.8f)*PI*3.13f):0.f;
    auto segment=[&](float ax,float ay,float bx,float by,float rad){
        float t=sat(((x-ax)*(bx-ax)+(y-ay)*(by-ay))/(sq(bx-ax)+sq(by-ay)+.000001f));
        return sqrtf(sq(x-mix(ax,bx,t))+sq(y-mix(ay,by,t)))-rad;
    };
    float n;
    if(!green){
        n=min(segment(0,.524f,0,.548f,.127f),segment(0,.234f,0,-.118f,.144f));
        for(int j:{1,-1}){
            n=min(n,segment(j*.114f,.246f,j*.227f,.173f,.059f));
            n=min(n,segment(j*.227f,.173f,j*.242f,-.129f,.052f));
            n=min(n,segment(j*.092f,-.103f,j*.108f,-.649f,.076f));
        }
    }else{
        // Alternating stride on the lower lens.
        float k=.69f+.31f*cosf((seconds-8.8f)*PI*3.13f);
        n=min(segment(-.121f,.496f,-.121f,.516f,.125f),segment(-.086f,.242f,.023f,-.135f,.127f));
        n=min(n,segment(-.056f,.232f,.184f,.129f,.067f));
        n=min(n,segment(.184f,.129f,.284f+.074f*k,-.087f,.053f));
        n=min(n,segment(-.103f,.166f,-.289f,-.023f,.064f));
        n=min(n,segment(-.289f,-.023f,-.413f-.096f*k,.029f,.055f));
        n=min(n,segment(.026f,-.095f,.109f+.073f*k,-.316f,.078f));
        n=min(n,segment(.109f+.073f*k,-.316f,.223f+.217f*k,-.534f,.068f));
        n=min(n,segment(-.021f,-.119f,-.131f-.127f*k,-.321f,.079f));
        n=min(n,segment(-.131f-.127f*k,-.321f,-.187f-.127f*k,-.643f,.069f));
    }
    float led=ss(.39f,.091f,sq(fract(25*x)-.5f)+sq(fract(25*y)-.5f));
    V active=green?V(.027,3.49,.892):V(4.85,.027,.004);
    // One working signal in both exposures, on the sound cue at frame 1135.
    if(green==(!insert&&seconds>=8.8f)){
        em=active*(ss(.026f,-.013f,n)*(.64f+.46f*led)+.047f*expf(-8.3f*max(0.f,n))+.004f);
    }
    spec=.06f;
    return V(.009,.013,.012)*(.41f+.63f*led+.57f*ss(.02f,-.013f,n));
}
void crossing(Set&s){
    float x=-2.113f;float z=1.978f;
    V p(x,0,z);
    s.cyl(p,p+Y*2.594f,.054f,lead,20,.041f);
    s.cyl(p,p+Y*.219f,.086f,iron,16,.078f);
    for(float y:{.117f,.202f,.581f,1.40f,1.567f,2.418f})s.cyl(p+Y*y,p+Y*(y+.031f),y>.5?.053f:.081f,iron,14);
    M gray{V(.073,.087,.080),METAL};
    V a=p+Y*2.118f+Z*.123f;
    s.bevel(a,{.423,.871,.258},.036f,gray);
    s.bevel(a+Z*.139,{.394,.845,.072},.021f,tar);
    for(int j:{-1,1}){
        V c=a+Y*(j*.203f)+Z*.18f;
        s.cyl(c,c+Z*.026,.181f,iron,42);
        s.cyl(c+Z*.027,c+Z*.038,.161f,M(V(.014),SIGNAL,c.x,c.y),52);
        s.hoop(c+Z*.037,X,Y,.164f,.012f,tar,48,6);
        s.grid([&](float v,float u){
            float phi=mix(-1.69f,1.69f,v);
            return c+X*(.176f*sinf(phi))+Y*(.176f*cosf(phi))+Z*(.04f+(.111f+.08f*cosf(phi))*u);
        },26,3,tar);
        for(int h:{-1,1})s.box(c+V(h*.202f,0,-.051f),{.018,.094,.113},iron);
    }
    V button=p+Y*1.039f+Z*.047f;
    s.bevel(button,{.156,.283,.134},.019f,M(V(.82,.44,.046),PAINT));
    s.cyl(button+Z*.064,button+Z*.084,.054f,tar,24);
    s.cyl(button+Z*.084,button+Z*.096,.043f,steel,20);
}
void neighbours(Set&s){
    s.box({0,-.077,.428},{43,.154,3.61},M(V(.307,.314,.292),WALK));
    s.box({0,-.19,6.7},{46,.12,9.05},M(V(.088,.091,.092),ROAD));
    for(int j=-24;j<=24;j++)s.box({.804f*j,-.071f,2.218f},{.797f,.154f,.179f},M(V(.42,.398,.349),RENDER));
    // Old drain immediately below the kerb. Rubbish lodges in the shadow
    // of the lip in both eras, with different odds and ends after the cut.
    for(float x : {-1.706f,2.25f}){
        V a(x,-.124f,2.449f);
        s.box(a,{.546f,.012f,.244f},tar);
        for(int j:{-1,1}){
            s.box(a+V(j*.268f,.006f,0),{.028f,.013f,.26f},iron);
            s.box(a+V(0,.006f,j*.117f),{.544f,.013f,.019f},lead);
        }
        for(int k=0;k<13;k++)s.box(a+V((k-6)*.0395f,.007f,0),{.016f,.015f,.225f},k%7?iron:rust);
    }
    if(!insert){
        Rnd rng(present?1709:12766);
        for(int k=0;k<71;k++){
            int side=k%2?1:-1;
            float x=rng(-4.63f,4.68f);
            bool gutter=k<40;
            V p(gutter?x:side*rng(1.97f,4.131f),gutter?-.127f:.0024f,
                gutter?rng(2.318f,2.405f):rng(.32f,1.263f));
            float angle=rng(-PI,PI),l=rng(.016f,.065f);
            V u=rot(X,Y,angle)*l,v=rot(Z,Y,angle)*l*rng(.18f,.44f);
            V mid=p+Y*rng(.003f,.021f);
            M leaf(k%11?mix(V(.125,.059,.018),V(.411,.256,.071),rng()):V(.559,.476,.349),PAPER);
            s.quad(p-u,mid-v,p+u,mid,leaf);
            s.quad(p-u,mid,p+u,mid+v*.91f-Y*.002f,leaf);
        }
    }
    if(insert){
        s.box({0,3.772,-.51},{18,.879,1.248},concrete);
        s.box({0,3.45,.361},{18,.12,.989},concrete);
    }else Terrace::build(s);
    for(int j:{-1,1}){
        V a(j*2.482f,1.73f,-.082f);
        s.box(a,{.433f,3.46f,.968f},M(j>0?V(.38,.365,.303):V(.26,.341,.299),TILE));
        s.box(a-Y*1.567f+Z*.051,{.493,.319,.973},M(V(.167,.142,.11),STONE));
        if(present)continue;
        float x=j*4.39f;
        s.box({x,1.55,-.71},{3.37,3.26,.842},M(V(.123,.221,.192),RIB));
        s.box({x,2.861,.176},{3.439,.701,.562},mahogany);
        V signbase(x,2.873,.47);
        if(j<0)plaque(s,signbase,3.41f,.654f,V(.153,.037,.019),.72f).
              line("德昌茶莊",han,0,.024,2.974f,.465f,antique);
        else plaque(s,signbase,3.41f,.654f,V(.76,.699,.485),.65f).
              line("大華藥房",han,0,.024,2.928f,.463f,redOx);
        for(float h:{2.22f,2.277f,2.331f}){
            V A(j*2.743f,h,.16),B(j*6.4f,h+.6f,.273);
            cablebow(s,A,B,.38f,.013f,wire);
        }
        if(!present){
            if(j<0){
                pot(s,{-3.041f,0,.318f},.489f,55,false);
                pot(s,{-5.03f,0,.734f},.561f,32,false);
            }else {
                pot(s,{2.813f,0,.44f},.367f,9,false);pot(s,{3.774f,0,.318f},.541f,23,false);
            }
        }
        V v(j*2.66,0,.436);
        s.cyl(v,v+Y*(insert?4.8f:3.518f),.052,lead,14);
        for(float y:{.203f,1.168f,2.367f,3.108f})s.cyl(v+Y*y,v+Y*(y+.061f),.064,iron,14);
    }
    V a(2.455f,1.751,.409f);
    if(!present){
        s.box(a,{.289,1.92,.094},mahogany);
        plaque(s,a+Z*.05f,.257f,1.849f,M(V(.348,.033,.009),PAINT).c,.635f).
             vertical("專修各國鐘錶",han,0,.009f,.201f,1.679f,antique);
    }
    if(insert)for(int i=0;i<7;i++)cablebow(s,{-5.67f,3.617f+.095f*i,.82f},{4.71f,3.85f+.127f*i,.892f},.315f+.266f*hsh(i),.006f+.007f*hsh(541,i),wire);
    crossing(s);
}

void cabinet(Set&s,V p,float w,float h,float d,int n,int m,int seed){
    Rnd r(seed);s.box(p,{w,h,d},ebony);
    for(int j=0;j<m;j++)for(int i=0;i<n;i++){
        V q=p+V(((i+.5f)/n-.5f)*w,((j+.5f)/m-.5f)*h,d*.5f+r(.002f,.027f));
        s.box(q,{w/n-.008f,h/m-.007f,.035f},M(mahogany.c*r(.53f,1.49f),WOOD));
        s.box(q+Z*.021f,{w/n*.36f,h/m*.189f,.008f},bronze);
        s.box(q+Z*.027f,{w/n*.295f,h/m*.112f,.004f},M(ivory*r(.3f,.7f),PAPER));
        s.cyl(q+Z*.03f-Y*.019f,q+Z*.041f-Y*.019f,.013f,brass);
    }
}
void bench(Set&s,V o,int seed){
    Rnd r(seed);
    s.box(o-Y*.038f,{1.68,.078,.677},teak);
    for(int j:{1,-1})for(int k:{-1,1})s.box(o+V(j*.765f,-.431f,k*.23f),{.071,.86,.074},mahogany);
    cabinet(s,o+V(.506,-.43,.015),.499,.744,.594,2,6,22);
    for(int j=0;j<23;j++){
        V a=o+V(r(-.766f,.74f),.003f,r(-.186f,.26f));
        float w=r(.055,.195),h=r(.011,.06);
        s.box(a+Y*h*.5f,{w,h,w*.72f},M(mix(V(.16,.065,.017),ivory,r()),PAPER));
        if(j%5==0)s.cyl(a+Y*h,a+Y*(h+.062f),.023f,brass,9);
    }
    V a=o+V(-.491,.075,-.14),b=a+V(-.096,.45,0),c=b+V(.427,-.07,.028);
    s.cyl(a-Y*.072,a,.115f,iron,18,.054f);
    for(int j:{-1,1}){
        s.line(a+X*(j*.023f),b+X*(j*.023f),.008f,iron);
        s.line(b+Y*(j*.022f),c+Y*(j*.022f),.009f,iron);
    }
    s.ell(b,{.037,.037,.034},bronze);
    V d=c+V(.063,-.096,.02);
    s.cyl(c,d,.054,jade,26,.136);s.cyl(d,d-Y*.008,.129,M(lampColor*3,GLOW),26);
    s.light(d-Y*.067,lampColor*.31f,.19f,.91f);
}
// Waxed cotton and buff stock. Some watches are waiting to be collected, a
// few have working notes pinned to the backboard. All sit behind the glass.
void serviceTicket(Set&s,V anchor,float angle,float hang,int seed){
    V u=rot(X,Z,angle),v=rot(Y,Z,angle);
    V hole=anchor+V(.013f*sinf(angle*7),-hang,.011f);
    V p=hole-v*.041f;
    s.cable(anchor,anchor+V(.011f,-hang*.57f,.015f),hole,.00115f,linen,7);
    s.cable(anchor+X*.013f,hole+V(-.016f,.018f,.003f),hole,.00092f,linen,7);
    M paper(mix(V(.687,.566,.342),V(.481,.319,.183),hsh(seed,73)),PAPER);
    s.box(p,u*.072f,v*.108f,Z*.0018f,paper);
    s.cyl(hole+Z*.001f,hole+Z*.0017f,.0057f,bronze,10);
    s.cyl(hole+Z*.0017f,hole+Z*.002f,.0029f,iron,9);
    for(int i=0;i<4;i++){
        V p0=p+v*(.012f-.0123f*i)-u*.026f+Z*.0012f;
        s.line(p0,p0+u*(.022f+.027f*hsh(i,seed)),.0013f,i==0?M(redOx,PAINT):iron,3);
    }
    V edge=p-v*.053f;
    s.quad(edge-u*.036f,edge+u*.036f,edge+u*.036f-v*.012f+Z*.005f,edge-u*.036f-v*.009f+Z*.004f,paper);
}
void windowDisplay(Set&s){
    V p(-1.022f,0,-.12f);
    s.box(p+Y*.318f,{2.184,.635,.593},mahogany);
    for(int j=0;j<4;j++){
        V q=p+V(-.798f+j*.534f,.34f,.297f);
        s.box(q,{.491,.513,.018},ebony);
        trimframe(s,q+Z*.016,.464,.462,.027,.029,teak);
        s.box(q+Z*.02f,{.378,.39,.014},mahogany);
    }
    for(float h:{.633f,.70f,1.09f,1.671f,2.303f}){
        V q=V(-1.017f,h,-.197f);
        s.box(q,{2.23f,.036f,.561f},h<.76?mahogany:ebony);
        s.box(q+Z*.286,{2.235f,.046f,.013f},brass);
        s.box(q+Z*.293+Y*.011,{2.232f,.008f,.006f},gold);
        if(h>.83f){
            s.box(q-Z*.091-Y*.03,{1.988f,.011f,.018f},M(lampColor*1.94f,GLOW));
            for(int j:{-1,1})s.light(q+V(j*.546f,-.092f,.03f),lampColor*.091f,.22f,.828f);
        }
    }
    for(float x:{-2.092f,-1.035f,.078f}){
        s.box({x,1.472f,.109f},{.048f,1.76f,.079f},ebony);
        s.box({x,1.472f,.155f},{.015f,1.76f,.009f},bronze);
    }
    pane({-1.019f,1.497f,.14f},2.151f,1.674f,.214f);
    Rnd r(456);
    for(int j=0;j<7;j++){
        float x=-1.915f+.296f*j;
        if(j!=3){
            float rad=r(.085,.126);
            V o=V(x+.019f*sinf(j*4.1f),1.126f+rad*1.22f,-.079f+.045f*hsh(j,122));
            s.box(o-Y*rad*1.10f-Z*.036f,{rad*2.06f,.032f,.127f},ebony);
            clockcase(s,o,rad,30+j,j%4,r(-.07,.32),-1,insert);
            if(j==0||j==4||j==6)for(int a:{-1,1})
                s.ell(o+X*(a*.57f*rad)+Y*(rad*.971f)-Z*.03f,{rad*.39f,rad*.236f,rad*.31f},j==4?steel:brass,10);
            else s.hoop(o+Y*rad*1.061f-Z*.036f,X,Y,.022f,.0037f,bronze,15,4);
        }else{
            s.box({x,1.36f,-.071f},{.267f,.466f,.141f},mahogany);
            clockcase(s,{x,1.429f,.033f},.111f,966,1);
        }
    }
    for(int i=0;i<8;i++){
        float r0=r(.084,.115);
        float x=-1.916f+.256f*i+.017f*cosf(1.38f*i);
        float angle=r(-.09,.30);
        if(i==2||i==6){
            int h=i==2?3:1;
            for(int j=0;j<h;j++){
                V q(x+.019f*sinf(j*2.33f),1.721f+.061f*j,-.073f+.026f*cosf(2*j));
                s.bevel(q,{.21f,.058f,.189f},.0031f,j==0?mahogany:ebony);
                s.box(q+Z*.096f,{.069f,.019f,.003f},M(V(.511,.397,.231),PAPER));
                s.cyl(q+Z*.097f,q+Z*.104f,.0066f,bronze,7);
            }
            if(i==6)pocket(s,V(x-.023f,1.831f,-.009f),.065f,-.261f,148);
        }else{
            clockcase(s,{x,1.738f+r0,-.079f+.038f*hsh(526,i)},r0,441+i,i%4,angle,-1,insert);
            s.box({x,1.723f,-.086f},{r0*1.674f,.045f,.19f},mahogany);
        }
    }
    for(int j=0;j<13;j++){
        float x=-1.978f+.1599f*j;
        float R=r(.033f,.062f);
        if(j>=6&&j<=9)continue;
        V pt=V(x,.717f+R*1.196f,.017f);
        if(j%3!=1)pocket(s,pt,R,r(.00f,.37f),j+154);
        else{
            V q=V(x,.815f,.005f);
            s.box(q,{.062f,.176f,.055f},M(V(.26,.096,.03),FABRIC));
            s.box(q+Z*.034f,{.026f,.174f,.008f},M(V(.048,.029,.021),FABRIC));
            clockcase(s,q+Z*.052f,.027f,410+j,3,.12f);
        }
        s.box({x,.724f,.08f},{.062,.027,.009},M(ivory*.72f,PAPER));
    }
    benchStillLife(s);
    serviceTicket(s,{-1.773f,1.691f,.085f},.098f,.177f,505);
    serviceTicket(s,{-1.344f,1.350f,.052f},-.13f,.079f,335);
    serviceTicket(s,{-.306f,1.892f,.061f},.212f,.122f,63);
    serviceTicket(s,{-.429f,1.694f,.079f},-.145f,.071f,276);
    serviceTicket(s,{-1.196f,1.116f,.08f},-.108f,.092f,317);
    for(int i=0;i<7;i++){
        float x=-1.942f+i*.31f+.038f*sinf(i*1.57f);
        if(i==0||i==4)continue;
        V q(x,1.104f,.108f),up=rot(Y,X,-.29f);
        s.box(q,X*.109f,up*.047f,Z*.003f,M(ivory*(.48f+.31f*hsh(339,i)),PAPER));
        s.line(q-X*.038f+Z*.003f,q+X*.017f+Z*.003f,.0017f,iron,4);
    }
    for(int j=0;j<5;j++){
        V q(-1.88f+j*.42f,2.133f,-.714f);
        regulator(s,q,r(.115f,.147f),27+j);
    }
    s.box({-1.011,.419,.24},{1.806,.213,.031},brass);
    plaque(s,{-1.011,.419,.257},1.782f,.189f,V(.041,.026,.012),.71f).
        line("WATCH  &  CLOCK  REPAIRS",eng,0,0,1.652,.092,antique,.003f);
}
void wingkee(Set&s){
    // Room behind the glass. A second room can be glimpsed under the stairs.
    s.box({0,-.025,-1.93},{4.56,.176,4.53},M(V(.39,.34,.24),DARKTILE));
    // A low, worn doorstep projects out to meet both feet before the lift.
    s.bevel({.79f,.022f,.495f},{1.45f,.092f,.711f},.011f,M(V(.316,.292,.243),STONE));
    s.box({.79f,.064f,.761f},{1.413f,.013f,.043f},bronze);
    s.box({0,2.812,-1.81},{4.77,.28,4.5},M(V(.15,.10,.056),WOOD));
    for(int j:{-1,1})s.box({j*2.25f,1.34,-1.808},{.16,2.72,4.49},M(V(.224,.199,.14),RENDER));
    s.box({0,1.333,-4.111},{4.5,2.82,.24},M(V(.31,.212,.101),RENDER));
    for(int k=0;k<10;k++)s.box({-2.065f+k*.484f,2.642,-1.921f},{.075,.129,4.431},ebony);
    for(int k=0;k<7;k++){
        V p(-1.76f+.631f*k,2.103f,-3.866f);
        if(k==3||k==4)continue;
        regulator(s,p,.193f,k+63);
    }
    cabinet(s,{-1.215,.613,-3.661},1.657,1.109,.51,5,8,12);
    cabinet(s,{1.685,1.094,-3.704},.93,2.042,.456,3,12,67);
    V window(.55f,1.61f,-3.974f);
    s.box(window,{1.241f,1.751f,.067f},M(V(.714,.477,.239),WINDOW));
    for(int i=0;i<6;i++)s.box(window+X*((i-2.5f)*.234f)+Z*.06f,{.038,1.76,.056},ebony);
    for(int i=0;i<5;i++)s.box(window+Y*((i-2.f)*.374f)+Z*.06f,{1.21,.049,.068},mahogany);
    // A partly raised bamboo screen and its pull cord at the rear window.
    for(int j=0;j<9;j++){
        V p=window+V(0,.833f-j*.034f,.112f);
        s.box(p,{1.241f,.028f,.012f},j%3?teak:mahogany);
    }
    for(float x:{-.447f,.419f})
        s.line(window+V(x,.864f,.121f),window+V(x,.543f,.121f),.0041f,linen);
    V tie=window+V(.561f,.845f,.139f);
    s.cable(tie,tie+V(.011f,-.841f,-.027f),tie+V(-.012f,-.921f,.037f),.0039f,linen,8);
    s.ell(tie+V(-.012f,-.925f,.037f),{.013,.026,.013},bronze,10);
    s.light(window+Z*.35,lampColor*.81f,.37f,2.36f);
    bench(s,{.513,.916,-2.58},434);bench(s,{-1.124,.916,-1.542},516);
    pendant(s,{.433,2.658,-1.227},.39,.176,.172);
    pendant(s,{-1.051,2.657,-.431},.309,.125,.168);
    pendant(s,{1.844,2.61,-1.771},.566,.151,.132);
    for(float x:{-2.168f,.136f,1.459f,2.165f}){
        s.box({x,1.29,.018},{.113f,2.64f,.256f},ebony);
        s.box({x,1.29,.161},{.041f,2.64f,.026f},mahogany);
        for(float y:{.143f,2.269f})s.box({x,y,.042},{.138f,.075f,.276f},bronze);
    }
    windowDisplay(s);
    for(int i=0;i<2;i++)regulator(s,{1.826f,2.125f-1.026f*i,-.206f},.19f,79+i);
    s.box({1.821,.206,-.143},{.595,.371,.509},mahogany);
    pane({1.817,1.422,.102},.601f,2.064f,.176);
    V p0(.80,2.37,.011);
    s.box(p0,{1.36,.11,.22},mahogany);
    for(int i=0;i<8;i++)s.box(p0+X*((i-3.5f)*.15f)+Y*.153f,{.019,.22,.098},brass);
    for(int j:{-1,1}){
        V p(j*2.261f,1.333f,.185f);
        s.box(p,{.073,2.651,.128},iron);
        s.box(p+Z*.074f,{.039,2.651,.027},lead);
    }
    float h=rollheight();
    s.box({0,(2.625f+h)*.5f,.213f},{4.499f,2.625f-h,.036f},M(V(.259,.293,.238),ROLLER,h));
    for(int k=1;k<18;k++){
        float y=h+k/12.58f+.001f;
        if(y>2.558f)break;
        float bend=.006f*(hsh(711,k)-.5f);
        s.cable({-2.229f,y,.232f},{.04f,y+bend,.232f},{2.229f,y-.002f,.232f},.0034f,
                M(V(.169,.189,.155)*(.73f+.53f*hsh(k,63)),METAL),8,6);
        for(int j:{-1,1}){
            V stud(2.188f*j,y+.021f,.229f);
            s.cyl(stud,stud+Z*.008f,.0084f,k%5==0?rust:lead,7);
        }
    }
    s.bevel({0,h+.026f,.226f},{4.479f,.061f,.056f},.004f,iron);
    s.box({0,h+.058f,.257f},{4.471f,.007f,.009f},lead);
    for(float x:{-.947f,.746f}){
        V lock(x,h+.046f,.267f);
        s.bevel(lock,{.125,.064,.034},.006f,lead);
        s.cyl(lock+Z*.014f,lock+Z*.021f,.021f,bronze,14);
        s.cyl(lock+Z*.021f,lock+Z*.023f,.013f,steel,12);
        s.line(lock+Z*.024f-Y*.007f,lock+Z*.024f+Y*.006f,.0023f,tar,5);
        for(float u:{-.048f,.048f})s.cyl(lock+V(u,0,.016f),lock+V(u,0,.02f),.005f,iron,7);
    }
    for(int j:{-1,1}){
        V worn(.751f+j*.273f,h-.0006f,.249f);
        s.bevel(worn,{.13f,.011f,.024f},.002f,M(V(.31,.29,.21),METAL));
    }
    // The old black lacquer sign has gilded side mouldings and raised type.
    V b(0,2.948f,.31f);
    s.box(b,{4.76,.809,.41},ebony);
    trimframe(s,b+Z*.224f,4.70f,.791f,.051f,.085f,mahogany);
    trimframe(s,b+Z*.259f,4.613f,.704f,.009f,.023f,brass);
    auto& sign=plaque(s,b+Z*.219f,4.55f,.678f,V(.018,.045,.037),.762f);
    sign.line("永記鐘錶",han,-.754f,.011f,2.38f,.504f,V(.735,.446,.154),.014f)
        .line("WING KEE",eng,1.312f,.071f,1.45f,.236f,ivory,.009f)
        .line("WATCH  CO.",eng,1.32f,-.171f,1.04f,.084f,antique,.005f);
    s.box(b+V(.493,0,.239),{.011,.485,.026},brass);
    for(int j:{1,-1}){
        s.box(b+V(j*2.29f,0,.246),{.032,.648,.064},brass);
        for(int k:{-1,1})s.cyl(b+V(j*2.237f,k*.277f,.211f),b+V(j*2.237f,k*.277f,.24f),.019f,brass,10);
    }
    s.box({0,2.49,.333},{4.683,.099,.459},ebony);
    s.box({0,2.427,.328},{4.637,.038,.356},mahogany);
    for(int j=0;j<6;j++){
        V q(-1.96f+j*.796f,2.397f,.353f);
        V tint=mix(V(1.f,.487f,.147f),V(.965f,.68f,.326f),hsh(72,j));
        float strength=j==3?.26f:.69f+.474f*hsh(j,12);
        s.cyl(q,q-Y*.019,.041,bronze,10);
        s.cyl(q-Y*.011f,q-Y*.029f,.046f,iron,14,.071f);
        s.hoop(q-Y*.029f,X,Z,.071f,.0033f,bronze,18,5);
        s.ell(q-Y*.038,{.032,.042,.032},M(tint*(3.6f*strength),GLOW),14);
        s.light(q-Y*.061,tint*(.049f*strength),.148f,.84f);
    }
    // Suspended clock at the end of a cast-iron bracket.
    V k(-1.438f,2.14f,.851f);
    for(int j:{-1,1}){
        s.line(k+V(j*.077,.29,.00),k+V(j*.077,.381,.00),.012,bronze);
        s.line(k+V(j*.077,.381,0),k+V(j*.077,.381,-.421),.016,iron);
    }
    clockcase(s,k,.296,145,4,.22f,36626,1);
    s.cyl(k+Y*.263-Z*.048,k+Y*.331-Z*.048,.044f,bronze,16);
    father(s);
}

// The branch still occupies the old masonry opening. Nothing else survived.
const V glacier(.78,.932,.954),cyan(.014,.57,.545),slate(.019,.060,.086);
M anodized(V(.247,.298,.319),STEEL),ceramic(V(.461,.504,.519),ENAMEL);
void marque(Set&s,V q,float scale,V color,float twist=0){
    V r=rot(X,Z,twist),u=rot(Y,Z,twist);
    for(int i=0;i<3;i++){
        V p=q+r*((i-1)*.102f*scale);
        s.beam(p+(r*(-.068f)+u*.145f)*scale,p+(r*.068f-u*.145f)*scale,.073f*scale,.014f*scale,M(color,GLOW));
    }
}
void terminal(Set&s,float x,int j){
    V o(x,0,0);
    auto to=[&](float a,float y,float z){return o+V(a,y,z);};
    M pearl(V(.341,.399,.406),ENAMEL),matt(V(.043,.047,.05),PLASTIC),blue(V(.009,.047,.074),PLASTIC);
    s.box(to(0,1.219,-.377),{.993,2.47,.73},M(V(.026,.09,.127),ENAMEL));
    // Each terminal sits inside its own reveal, with vertical privacy wings.
    s.box(to(0,1.22,.011),{.787,1.878,.068},tar);
    s.bevel(to(0,1.199,.066),{.749,1.844,.125},.019f,anodized);
    s.bevel(to(0,1.21,.104),{.714,1.802,.10},.024f,pearl);
    s.bevel(to(0,1.963,.169),{.695,.293,.084},.014f,blue);
    plaque(s,to(0,1.961,.213),.667,.253,V(.009,.053,.079),0,.94f).
        line("ATM",plain,-.093,.023,.323,.132,glacier).
        line("自動櫃員機",sans,.134,-.079,.311,.044,glacier).
        line("24h",plain,.212,.033,.125,.069,cyan);
    V tube=j?V(.341,.814,.887):V(.471,1.091f,1.243f);
    s.box(to(0,1.80,.198),{.618,.026,.039},M(tube,GLOW));
    s.light(to(0,1.762,.388),tube*.14f,.13,.766);
    s.bevel(to(0,1.401,.196),{.621,.742,.133},.038,matt);
    s.bevel(to(0,1.492,.261),{.566,.444,.043},.013,tar);
    s.box(to(0,1.49,.29),{.452,.346,.024},blue);
    auto& screen=plaque(s,to(0,1.49,.303),.424,.317,j?V(.024,.201,.248):V(.033,.219,.263),0,j?.716f:.815f);
    screen.line("維港銀行",sans,-.093,.119,.155,.037,glacier,0)
          .line("Welcome",plain,-.031,.003,.238,.048,glacier,0)
          .line("請插入銀行卡",sans,-.031,-.058,.213,.027,glacier,0)
          .line("ENGLISH     中文",plain,.014,-.126,.279,.019,glacier,0);
    for(int k=0;k<4;k++)for(int d:{-1,1}){
        V q=to(d*.250f,1.386f+.065f*k,.292f);
        s.bevel(q,{.032,.031,.014},.004f,steel);
    }
    for(int k=0;k<7;k++){
        s.box(to(.073f+k*.014f,1.578f,.306f),{.009f,.016f+.0037f*k,.003f},M(glacier*.42f,GLOW));
    }
    s.bevel(to(.149f,1.173f,.273f),{.217,.172,.048},.017f,blue);
    s.box(to(.14f,1.187f,.301),{.152,.049,.026},black);
    s.box(to(.14f,1.19,.319),{.138,.018,.007},M(V(.018f,.69f+.315f*sinf(seconds*4+j),.19f),GLOW));
    s.box(to(-.13f,1.173f,.282f),{.217,.104,.044},anodized);
    s.box(to(-.13f,1.189f,.31f),{.178,.033,.012},black);
    s.box(to(-.11f,1.183f,.32f),{.099,.007,.003},M(V(.369,.733,.368),GLOW));
    s.bevel(to(0,1.018f,.327f),{.639,.075,.344},.018f,steel);
    s.box(to(0,1.06f,.399f),{.183,.024,.161},black);
    for(int d=-1;d<=1;d++)for(int m=0;m<4;m++)s.box(to(.049f*d,1.078f,.347f+.032f*m),{.042,.014,.026},silver);
    for(int m=0;m<4;m++){
        V a=to(.123f,1.074f,.348f+.032f*m);
        s.bevel(a,{.052f,.018f,.028f},.003f,M(m==0?V(.351,.022,.011):m==3?V(.017,.198,.118):V(.302,.243,.141),PLASTIC));
    }
    // Recess, receipt slot, little pry marks and a ragged service sticker.
    for(int k=0;k<5;k++){
        V p=to(-.184f+.019f*k,1.141f+.003f*hsh(k,35),.304f);
        s.line(p,p+V(.014f,-.006f,0),.0012f,steel,4);
    }
    if(!j){
        V stub=to(-.127f,1.171f,.329f);
        s.grid([&](float a,float v){
            return stub+V((a-.5f)*.086f,-.047f*v*v+.004f*v*noise(15.f*a,12.f),.009f+.043f*v);
        },11,5,M(V(.488,.531,.494),PAPER));
    }
    for(int d:{-1,1}){
        V q=to(.319f*d,.503f,.159f);
        s.cyl(q,q+Z*.008f,.0075f,iron,7);
    }
    s.bevel(to(.034f,.855f,.184f),{.478,.098,.065},.016,iron);
    s.box(to(.034f,.856f,.225f),{.376,.044,.021},black);
    s.box(to(.034f,.882f,.242f),{.344,.009,.004},M(V(.131,.701,.36),GLOW));
    s.box(to(0,.535,.159),{.556,.386,.011},anodized);
    s.box(to(0,.531,.167),{.536,.364,.011},pearl);
    for(int d:{-1,1}){
        V b=to(.35f*d,1.391,.298);
        s.bevel(b,{.037,.891,.36},.016,anodized);
        s.oval(to(.248f*d,1.76,.244),X*.031f,Y*.023f,Z*.023f,steel,12);
    }
    for(int i=0;i<4;i++){
        V pos=to(-.228f+i*.143f,.708,.177);
        V col=i==0?V(.029,.113,.22):i==1?V(.587,.086,.014):i==2?V(.026,.256,.166):V(.097,.102,.137);
        plaque(s,pos,.129,.066,col,0,.35f).line(i==0?"VISA":i==1?"PLUS":i==2?"EPS":"JETCO",plain,0,0,.101,.032,glacier,0);
    }
    s.light(to(.023,1.312,.562),V(.027,.058,.052),.23,.89);
}
void office(Set&s){
    M stone(V(.37,.408,.384),STONE),laminate(V(.263,.273,.244),ENAMEL);
    s.box({1.016,-.064,-2.73},{2.509,.18,5.71},stone);
    s.box({1.016,2.57,-2.73},{2.612,.198,5.955},M(V(.537,.576,.55),CEIL));
    s.box({1.087,1.281,-5.374},{2.721,2.641,.149},laminate);
    for(float x:{-.118f,2.179f}){
        s.box({x,1.266f,-2.67f},{.124,2.587f,5.678f},ceramic);
        for(int k=0;k<9;k++)s.box({x+(x<0?.067f:-.067f),1.263f,-.39f-k*.635f},{.016f,2.54f,.017f},anodized);
    }
    for(int j=0;j<4;j++){
        V q(.947f,2.403f,-.55f-1.18f*j);
        s.box(q,{1.669f,.052f,.346f},anodized);
        s.box(q-Y*.036f,{1.61f,.023f,.281f},M(V(.642,.888,1.047),GLOW));
        s.light(q-Y*.237f,V(.361,.488,.511),.38,2.58);
    }
    for(int i=0;i<15;i++){
        float x=.079f+.145f*i;
        s.box({x,1.426,-5.203},{.099f,2.516,.048},M(V(.236,.195,.127),WOOD));
    }
    plaque(s,{1.126,1.608,-5.126},1.997,.607,V(.037,.063,.071),0,-.531).
        line("維港銀行",sans,0,.055,1.255,.31,glacier).line("VICTORIA BANK",plain,0,-.185,.892,.106,glacier);
    for(int k=0;k<2;k++){
        V a(.601f+k*.934f,.437,-3.666);
        s.box(a,{.909,.79,.633},M(V(.22,.236,.23),MARBLE));
        s.box(a+Y*.423,{.954,.081,.745},ceramic);
        s.box(a+Y*.479+Z*.254,{.831,.023,.041},anodized);
        s.box(a+Y*.618-Z*.136,{.045,.343,.057},iron);
        s.box(a+Y*.749-Z*.126,{.453,.266,.067},tar);
        s.box(a+Y*.741-Z*.084,{.041,.041,.004},lead);
        s.box(a+V(.316,.503,.102),{.128,.106,.091f},M(V(.183,.242,.207),PAPER));
        s.box(a+V(.342,.609,.102),{.079,.139,.011f},M(glacier,PAPER));
    }
    for(int i=0;i<3;i++){
        V a(1.581,.48,-1.487f-i*.609f);
        s.bevel(a,{.666,.155,.493},.036,M(V(.031,.121,.115),FABRIC));
        s.bevel(a+X*.266+Y*.186,{.11,.402,.503},.043,M(V(.027,.109,.12),FABRIC));
        for(float u:{-.23f,.23f})for(float v:{-.172f,.172f})s.line(a+V(u,-.41f,v),a+V(u,-.036f,v),.022,steel);
    }
    V q(.545,.069,-1.731);
    for(int j:{-1,1}){
        V a=q+V(j*.377f,0,j*.367f);
        s.cyl(a,a+Y*.051f,.168,anodized,21,.103);
        s.cyl(a+Y*.043f,a+Y*.932,.026,steel,14);
        s.cyl(a+Y*.908,a+Y*1.014,.04,iron,14);
    }
    s.beam(q+V(-.377,.957,-.367),q+V(.377,.957,.367),.038,.008,M(cyan,FABRIC),Y);
    // Suspended rate card and custom city silhouette.
    V p(1.632,1.409,-.23);
    s.box(p,{.628,1.297,.042},anodized);
    auto& offer=plaque(s,p+Z*.028,.593,1.262,V(.026,.132,.184),0,.449f);
    offer.line("定期存款",sans,0,.472,.421,.091,glacier,0)
         .line("TIME DEPOSIT",plain,0,.365,.382,.041,glacier,0)
         .line("4.28",plain,-.039,.17,.35,.155,V(.99,.668,.23),0)
         .line("%",plain,.182,.181,.078,.086,V(.99,.668,.23),0)
         .line("p.a.",plain,.177,.092,.072,.031,glacier,0)
         .line("維 港 銀 行",sans,0,-.509,.286,.052,glacier,0);
    for(int i=0;i<27;i++){
        float x=-.267f+i*.0204f;
        float h=.051f+hsh(i,45)*.169f+.202f*expf(-sq((x+.031f)/.06f));
        V q=p+V(x,-.387f+.5f*h,.031f);
        s.box(q,{.017,h,.002},M(mix(V(.021,.22,.222),V(.48,.74,.684),hsh(i,429))*.46f,GLOW));
    }
    for(float x:{-.23f,.23f})s.line(p+X*x+Y*.651f,p+X*x+Y*1.02f,.0045f,steel);
    pot(s,{1.91,.045,-.81},.42,981,false);
}
void bank(Set&s){
    office(s);
    s.box({0,2.962,.321},{4.782,.856,.415},M(V(.019,.129,.16),METAL));
    plaque(s,{0,2.962,.544},4.722,.814,V(.008,.081,.109),.03f,-.864f).
        line("維港銀行",sans,-.696f,.011f,1.631f,.358f,V(.92,.97,1),.012f).
        line("VICTORIA BANK",plain,1.127f,-.013f,1.759f,.178f,V(.87,.96,1),.006f);
    marque(s,{-1.895,2.951,.571},1.012,V(.052,1.675,1.366));
    for(float x:{-1.638f,.25f,2.201f})s.box({x,2.951,.547},{.003,.804,.004},iron);
    s.box({0,2.478,.316},{4.59,.115,.497},anodized);
    s.box({0,2.403,.353},{4.462,.018,.19},M(V(.61,1.19,1.4),GLOW));
    s.box({0,2.412,.551},{4.464,.034,.051},lead);
    for(int j:{-1,1}){
        s.box({j*2.17f,1.22,.033},{.213,2.418,.527},anodized);
        for(int i=0;i<4;i++)s.box({j*2.165f,.308f+i*.59f,.3f},{.207,.584,.02},M(V(.187,.23,.239),ENAMEL));
    }
    terminal(s,-1.567,0);terminal(s,-.56,1);
    for(float x:{-.018f,1.035f,2.03f})s.box({x,1.205,.012},{.059,2.425,.174},steel);
    pane({1.046,1.211,.113},2.085,2.364,.578,1);
    for(float h:{.885f,.937f,1.065f,1.098f})s.box({1.033f,h,.136f},{2.056,.012,.009},M(V(.53,.69,.701),ENAMEL));
    for(float x:{.511f,1.554f}){
        plaque(s,{x,1.003,.14f},.968,.106,V(.274,.481,.523),0,.105f).
            line("維港銀行     VICTORIA BANK",plain,0,0,.731,.044,glacier,0);
    }
    for(float x:{.956f,1.12f}){
        s.cyl({x,.733,.245},{x,1.527,.245},.018,steel,12);
        for(float h:{.766f,1.491f})s.cyl({x,h,.12},{x,h,.249},.021f,anodized,12);
        s.box({x,1.624,.145},{.071,.121,.018},M(V(.437,.763,.758),ENAMEL));
    }
    s.box({1.014,.041,.132},{2.075,.079,.272},anodized);
    s.bevel({1.034,.007,.469},{1.922,.017,.617},.004f,M(V(.021,.042,.041),FABRIC));
    for(int i=0;i<25;i++){
        V q(1.034f,.016f,.181f+i*.023f);
        s.box(q,{1.878f,.0027f,.006f},M(V(.011,.029,.029),FABRIC));
    }
    s.box({1.03f,.076f,.219f},{2.031f,.011f,.036f},iron);
    s.box({1.03f,.083f,.222f},{2.028f,.004f,.013f},steel);
    for(float x:{.956f,1.12f}){
        for(float y:{.766f,1.491f}){
            s.cyl({x,y,.137f},{x,y,.159f},.042f,steel,19);
            s.cyl({x,y,.159f},{x,y,.165f},.031f,iron,16);
        }
    }
    V d(.307,1.58,.127);
    plaque(s,d,.39,.429,V(.121,.237,.24),0,.122f).
        line("營業時間",sans,0,.135,.268,.061,glacier,0)
        .line("BUSINESS HOURS",plain,0,.062,.274,.028,glacier,0)
        .line("MON - FRI   9 - 5",plain,0,-.041,.294,.026,glacier,0)
        .line("SATURDAY  9 - 1",plain,0,-.101,.294,.026,glacier,0);
    for(int i=0;i<5;i++)s.light({-1.833f+.896f*i,2.264,.484},V(.121,.228,.266)*(.71f+.46f*hsh(81,i)),.293,1.86);
    s.light({1.041f,1.611,-.969},V(.247,.351,.396),.376,2.517);
    s.light({1.32f,1.812f,.918f},V(.102,.201,.243),.78,2.26);
    // The same crossing taxi that passes through the reflection rakes the
    // metal reveals with its front lamps, then leaves a weaker red return.
    float car=(seconds-10.63f)*5.05f;
    s.light({car+1.97f,.638f,3.926f},V(1.17f,.981f,.687f),.391f,5.6f);
    s.light({car-1.99f,.696f,3.927f},V(.486f,.033f,.013f),.281f,4.9f);
    s.light({-2.094f,1.896f,2.344f},V(.007f,.123f,.043f),.31f,1.96f);
}

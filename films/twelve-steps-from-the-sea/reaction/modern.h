void now(Set&s){
    M grout(V(.239,.243,.234),MARBLE);
    for(int j:{-1,1}){
        V a(j*2.475f,1.685f,.452f);
        for(int i=0;i<5;i++){
            // The left jamb survived when the old shop was gutted. A new
            // metal reveal meets the same tile and chipped address plate.
            if(j<0)continue;
            s.box(a+Y*(.661f*(i-2)),{.373,.653,.084},grout);
        }
        if(j<0){
            s.box({-2.664,1.703,.417},{.042,3.379,.037},anodized);
            s.box({-2.279,1.703,.417},{.034,3.379,.044},anodized);
        }
        V p(j*2.741f,0,.531f);
        s.cyl(p,p+Y*3.687f,.041f,iron,12);
        for(int k=0;k<5;k++)s.cyl(p+Y*(.22f+k*.79f),p+Y*(.26f+k*.79f),.054f,lead,12);
    }
    // Modern cladding either side stops at the old party walls.
    for(float x:{-5.881f,4.701f}){
        V end(x,3.465f,.57f);
        s.box(end,{3.89f,.136f,.38f},M(V(.17,.21,.22),STEEL));
        s.box(end+V(0,.09f,.102f),{3.89f,.057f,.21f},iron);
    }
    for(float x:{-5.65f,-4.89f,5.49f})compressor(s,{x,3.91f,.793f},.763f,96+x*8);
    // A lit convenience store, shelves visible between the street railing.
    {
        s.box({-4.464,1.412,-1.562},{3.57,2.869,.264},M(V(.233,.272,.245),TILE));
        s.box({-4.424,2.956,.201},{3.445,.731,.547},M(V(.147,.221,.216),PAINT));
        plaque(s,{-4.424,2.958,.486},3.406,.707,V(.067,.244,.165),0,.63).
           line("都會便利店",sans,-.182,.018,2.846,.32,V(.873,1.08,.827),0);
        for(int j:{-1,1}){
            s.box({-4.424f,2.956f+j*.267f,.496f},{3.416,.071,.013},M(j<0?V(.793,.142,.028):V(.821,.549,.054),GLOW));
        }
        for(int j=0;j<4;j++){
            V p(-3.057f-j*.823f,1.283,-.936);
            s.box(p,{.79,2.519,.586},M(V(.275,.326,.305),STEEL));
            s.box(p+Z*.302f,{.716,2.32,.042},M(V(.039,.069,.067),METAL));
            Rnd r(j+883);
            for(int k=0;k<6;k++){
                V b=p+Y*(.345f*(k-2.57f))+Z*.376f;
                s.box(b,{.72,.034,.173},M(V(.44,.545,.508),ENAMEL));
                s.box(b+Z*.119f,{.712,.027,.018},M(V(.827,.388,.078),PLASTIC));
                s.box(b+Y*.287f+Z*.061f,{.684,.013,.02},M(V(.299,.736,.628),GLOW));
                for(int m=0;m<8;m++){
                    // A few empty slots and products put back further in.
                    if(hsh(j,k,m)<.129f)continue;
                    float h=r(.146f,.223f);
                    V q=b+X*((m-3.5f)*.082f+.01f*(hsh(m+71,j,k)-.5f))+Y*.017f+Z*(.032f-.077f*quad(hsh(m+21,j,k)));
                    M label{mix(V(.365,.01,.004),V(.68,.66,.476),r()),PLASTIC};
                    if(k==2&&m<5)label.c=mix(V(.032,.123,.164),V(.141,.279,.231),r());
                    if(k==3&&m>4){
                        s.box(q+Y*h*.48f,{.072f,.96f*h,.064f},M(V(.414,.431,.271),PAPER));
                        s.box(q+Y*h*.656f+Z*.033f,{.071f,.246f*h,.002f},M(V(.081,.128,.049),PAPER));
                        continue;
                    }
                    s.cyl(q,q+Y*(h*.78f),.034f,label,7);
                    s.cyl(q+Y*(h*.78f),q+Y*h,.034f,leadwhite,7,.015);
                    s.cyl(q+Y*h,q+Y*(h+.015f),.018f,label,7);
                    V tag=m%3?V(.812,.779,.571):V(.057,.121,.218);
                    s.cyl(q+Y*(h*.19f),q+Y*(h*.49f),.035f,M(tag*(.76f+.2f*r()),PAPER),8);
                    s.cyl(q+Y*(h*.32f),q+Y*(h*.38f),.036f,label,8);
                }
                for(int m=0;m<4;m++)if(hsh(m,k,j+39)>.31f){
                    V p=b+V(-.258f+.175f*m,-.002f,.131f);
                    s.box(p,{.082f,.023f,.004f},M(V(.496,.541,.433),PAPER));
                    s.line(p-X*.029f+Z*.003f,p+X*.012f+Z*.003f,.0023f,iron,4);
                }
            }
            s.light(p+Z*.76f,V(.204,.242,.187)*(.72f+.42f*hsh(j,339)),.51,1.89);
            s.box({p.x,2.388,.071f},{.791,.029,.071},M(V(.824,1.225,.845),GLOW));
            pane({p.x,1.211f,.141f},.798,2.391,.48,1);
            s.box({p.x+.407f,1.282f,.154f},{.049,2.514,.086},steel);
        }
        s.box({-4.05,.231,.143},{2.722,.484,.195},M(V(.085,.181,.163),ENAMEL));
        s.light({-3.633,2.17,.806},V(.289,.417,.269),.53,2.655);
        V v(-3.17,.064,1.761);
        for(float x:{-4.64f,-3.284f,-2.869f})s.cyl({x,0,1.842},{x,.914,1.842},.031,steel,12);
        for(float y:{.143f,.732f,.892f})s.cyl({-5.4f,y,1.842},{-2.868f,y,1.842},.026,steel,12);
        for(int j=0;j<13;j++)s.cyl({-2.996f-j*.16f,.141f,1.842f},{-2.996f-j*.16f,.732f,1.842f},.011f,lead,7);
    }
    {
        s.box({4.326,1.445,-.381},{3.349,2.949,.607},M(V(.071,.093,.108),RIB));
        s.box({4.311,2.959,.123},{3.284,.763,.64},M(V(.095,.083,.063),ENAMEL));
        plaque(s,{4.312,2.981,.457},3.271,.713,V(.271,.041,.039),0,.38).
            line("潮 流 電 訊",sans,-.05,-.016,2.746,.32,glacier,.006);
        V p(3.294f,1.322f,.087f);
        s.box(p,{.933f,2.429f,.231f},iron);
        plaque(s,p+Z*.121f,.882,2.341,V(.249,.041,.031),0,.537).
             line("5G",futura,0,.811,.619,.392,V(1,.734,.407),0)
            .line("無限數據",sans,0,.413,.709,.159,ivory,0)
            .line("$ 128",plain,0,-.536,.68,.242,glacier,0)
            .line("每月",sans,0,-.819,.364,.129,ivory,0);
        s.light(p+Z*.366,V(.403,.093,.051),.55,2.13);
        V q=p+V(.056,.006,.132);
        for(int k=0;k<4;k++)s.hoop(q,X,Y,.108f+k*.064f,.013f,M(V(.556,.204,.091),GLOW),37,5);
        // Acrylic cover in a shallow metal return. Its corners and lower
        // seal pick up water, and its edge catches the neighbouring light.
        trimframe(s,p+Z*.162f,.938f,2.437f,.031f,.058f,anodized);
        trimframe(s,p+Z*.185f,.885f,2.365f,.009f,.017f,iron);
        pane(p+Z*.177f,.887f,2.377f,.181f,3);
        for(int j:{-1,1})for(int k:{-1,1}){
            V v=p+V(j*.452f,k*1.197f,.195f);
            s.cyl(v,v+Z*.004f,.007f,iron,7);
        }
        s.box({4.019,1.292,.119},{.095,2.52,.144},anodized);
        for(int j=0;j<4;j++)s.box({3.559f+j*.38f,.068f,.55f},{.241,.113,.285},M(V(.131,.115,.076),CARDBOARD));
        V p0(2.513f,.09f,1.817f);
        s.cyl(p0,p0+Y*.91,.062f,iron,16);
        for(float h:{.69f,.765f})s.cyl(p0+Y*h,p0+Y*(h+.049f),.064f,M(V(.533,.443,.116),ENAMEL),16);
        s.ell(p0+Y*.911f,{.067,.041,.067},steel,14);
    }
    {
        V p(-2.42f,2.26f,.438f);
        s.box(p,{.211,.183,.04},ebony);
        plaque(s,p+Z*.022f,.192,.162,V(.013,.067,.112),.79f).
            line("63",eng,0,.0,.148,.11,ivory);
        s.light(p+V(.127f,.18f,.228f),V(.037f,.066f,.071f),.191f,.751f);
        V e(2.487f,2.111f,.546f);
        s.box(e,{.201,.178,.069},anodized);
        plaque(s,e+Z*.04f,.183,.157,V(.041,.062,.067),0,.43).
            line("65",cond,0,.0,.142,.103,glacier,0);
    }
}

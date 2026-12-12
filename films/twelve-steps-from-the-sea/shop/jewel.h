// The pocket watch in the window. All measurements use the same coordinates
// in both takes, including the sweep of the seconds hand and the winding crown.
void fob(Set&s,V p,float r,float yaw,bool hero,int id){
    V u=rot(X,Y,yaw),n=rot(Z,Y,yaw);
    V t=rot(Y,u,-.126f);n=rot(n,u,-.126f);
    M metal=hero?gold:steel;
    auto W=[&](float x,float y,float z){return p+(u*x+t*y+n*z)*r;};
    auto ring=[&](float z,float R,float thick,M mat,int cnt=76){
        s.hoop(p+n*(z*r),u,t,r*R,r*thick,mat,insert?cnt:18,insert?9:4);
    };
    auto disk=[&](float a,float b,float R,M mat,int segments=64){
        s.cyl(p+n*a*r,p+n*b*r,r*R,mat,insert?segments:23);
    };
    disk(-.33f,-.065f,1.056f,hero?bronze:steel);
    ring(-.169f,1.037f,.118f,metal,112);
    ring(-.024f,1.011f,.074f,metal,112);
    ring(.008f,.964f,.033f,hero?bronze:iron,112);
    ring(.006f,.934f,.017f,metal,112);
    ring(.043f,1.014f,.018f,hero?brass:steel,112);
    if(insert){
        for(int i=0;i<150;i++){
            float phi=i*PI/75;
            V v=u*cosf(phi)+t*sinf(phi);
            s.ell(p+v*1.082f*r-n*.060f*r,V(.018f*r),metal,6);
        }
    }
    float R=.919f*r;
    M dial{hero?V(.76,.68,.49):V(.073,.123,.139),DIAL,float(dials.size())};
    dials.push_back({p,u,t,R,hero?5:3,true});
    for(int j=0;j<88;j++){
        float A=j*2*PI/88,B=(j+1)*2*PI/88;
        s.tri(p,p+(u*cosf(A)+t*sinf(A))*R,p+(u*cosf(B)+t*sinf(B))*R,dial);
    }
    float time=mechanism+(hero?36626.f:31318.f);
    M hand=hero?M(V(.016,.029,.046),METAL):gold;
    auto blade=[&](float phi,float L,float w,float z,M m){
        V d=u*sinf(phi)+t*cosf(phi),b=u*cosf(phi)-t*sinf(phi);
        V a=p+n*z*r;
        auto pt=[&](float x,float y){return a+(b*x+d*y)*r;};
        // Shallow centre fold gives the steel different returns on either side.
        V ridge=n*(w*r*.173f);
        M polished=m;
        if(hero)polished.c=V(.033,.062,.089);
        s.quad(pt(-w,0),pt(-w*.31f,L),pt(0,L)+ridge*.43f,pt(0,0)+ridge,m);
        s.quad(pt(0,0)+ridge,pt(0,L)+ridge*.43f,pt(w*.31f,L),pt(w,0),polished);
        s.tri(pt(-w*.65f,L),pt(0,L+.039f),pt(w*.65f,L),m);
        s.cyl(pt(0,.02),pt(0,-.138f),w*r*.68f,m,7);
        s.hoop(pt(0,L*.65f),d,b,2.06f*w*r,.52f*w*r,m,21,5);
        s.cyl(pt(0,L*.65f)-n*.00007f,pt(0,L*.65f)+n*.00007f,1.41f*w*r,hero?bronze:lead,14);
    };
    blade(time*PI/21600,.471f,.026f,.018f,hand);
    blade(time*PI/1800,.735f,.017f,.03f,hand);
    V sec=W(0,-.309f,.009f);
    s.hoop(sec,u,t,.156f*r,.004f*r,brass,48,5);
    for(int i=0;i<60;i++){
        V d=u*sinf(i*PI/30)+t*cosf(i*PI/30);
        s.line(sec+d*r*(i%5?.143f:.123f),sec+d*r*.152f,r*(i%5?.0014f:.0029f),tar,4);
    }
    float secT=floorf(time);
    V sd=u*sinf(secT*PI/30)+t*cosf(secT*PI/30);
    s.line(sec-sd*r*.06f+n*r*.009f,sec+sd*r*.142f+n*r*.009f,r*.005f,M(V(.441,.019,.009),PAINT),6);
    s.cyl(sec,sec+n*.015f*r,r*.018f,brass,12);
    disk(.024,.058,.051f,metal,27);disk(.058,.066,.026f,hero?bronze:iron,22);
    ring(.058f,.043f,.005f,metal,42);
    disk(.066f,.068f,.017f,iron,24);
    s.line(W(-.012f,.006f,.068f),W(.012f,-.006f,.068f),r*.0037f,tar,6);
    // Slightly domed crystal. It catches the upper-left transom as we move.
    auto& cover=insert?crystals:glass;
    cover.grid([&](float a,float b){
        float phi=a*2*PI;
        return p+(u*cosf(phi)+t*sinf(phi))*(r*.932f*b)+n*(r*(.116f-.059f*b*b));
    },55,9,M(V(.94,.98,1),CLOCKGLASS,.074f,dials.size()-1));
    V crown=W(0,1.04f,-.166f);
    s.cyl(crown,crown+t*r*.269f,r*.068f,metal,16,r*.095f);
    for(int i=0;i<4;i++){
        V a=crown+t*r*(.011f+.048f*i);
        s.cyl(a,a+t*r*.021f,r*(.112f-.009f*i),metal,20);
    }
    V top=crown+t*r*.219f;
    s.oval(top,u*r*.137f,t*r*.097f,n*r*.124f,metal,22);
    if(insert)for(int i=0;i<19;i++){
        V v=(u*cosf(i*2*PI/19)+n*sinf(i*2*PI/19));
        s.cable(top-t*r*.074f+v*r*.093f,top+v*r*.163f,top+t*r*.074f+v*r*.093f,r*.009f,metal,5);
    }
    s.hoop(crown+t*(.29f*r),u,t,r*.306f,r*.044f,metal,42,9);
    V ground(p.x,.724f,p.z-.03f);
    s.bevel(ground,{r*1.76f,.031f,r*1.332f},.005f,mahogany);
    s.box(ground+Y*.016f,{r*1.719f,.004f,r*1.29f},bronze);
    for(int j:{-1,1}){
        V q=ground+u*(j*.636f*r)+Y*.018f;
        V tip=q+n*.044f+Y*.031f;
        s.cyl(q,tip,r*.041f,metal,12);
        // Leather-covered ends grip the case, clear of the crystal.
        V claw=q+n*.043f+Y*.022f;
        s.cyl(q+Y*.005f,claw,r*.046f,metal,10);
        s.cyl(claw,tip+n*.006f,r*.051f,M(V(.091,.049,.024),BLK),11,r*.038f);
        s.oval(tip+n*.006f,u*(r*.037f),t*(r*.034f),n*(r*.024f),M(V(.086,.049,.031),BLK),12);
    }
    if(hero&&insert){
        V start=crown+t*r*.588f-u*r*.083f;
        s.hoop(start,u*.71f+n*.706f,t,.0049f,.0008f,metal,26,7);
        auto path=[&](float x){
            if(x<.6f)return bz(start,start-u*.036f-Y*.019f,start-u*.071f-Y*.034f,start-u*.082f-Y*.082f+n*.011f,x/.6f);
            x=(x-.6f)*2.5f;
            return bz(start-u*.082f-Y*.082f+n*.011f,start-u*.091f-Y*.128f+n*.026f,start-u*.094f-Y*.204f+n*.049f,V(p.x-.117f,.737f,.06f),x);
        };
        for(int i=0;i<95;i++){
            float a=(i+.5f)/95;
            V c=path(a),l=unit(path(a+.001f)-path(a-.001f)),k=unit(cross(n,l));
            V b=rot(k,l,(i%2)*1.37f+sin(a*29)*.31f);
            s.hoop(c,l*1.49f,b,.00186f,.000593f,metal,11,5);
        }
    }
}
void benchStillLife(Set&s){
    fob(s,{-.701f,.831f,.011f},.077f,-.109f,true,12);
    fob(s,{-.904f,.81f,-.114f},.061f,.348f,false,74);
    Rnd rng(1421);
    // Small price slip, folded end and cotton loop.
    V q(-.563f,.753f,.068f);
    V u=rot(X,Z,-.074f),v=rot(Y,Z,-.074f);
    s.box(q,u*.087f,v*.039f,Z*.002f,M(V(.599,.502,.311),PAPER));
    plaque(s,q+Z*.00115,.082,.035,V(.737,.644,.462),.32f,0,u,v).
         line("No.  631",eng,0,.006f,.063f,.011f,V(.099,.057,.027),0)
        .line("永 記 鐘 錶",han,0,-.008f,.054f,.009f,V(.147,.034,.013),0);
    V eye=q-u*.037f+v*.009f+Z*.0014f;
    s.cyl(eye-Z*.0003f,eye+Z*.0002f,.00197f,tar,18);
    s.hoop(eye+Z*.0004f,u,v,.00222f,.00036f,bronze,23,5);
    s.cable(eye+Z*.0006f,q-X*.051f+Y*.035f,q-X*.078f+Y*.002f,.00052f,linen,14);
    s.cable(eye-Z*.0008f,q-X*.056f+Y*.032f,q-X*.078f+Y*.002f,.00037f,linen,14);
    for(int j=0;j<5;j++){
        V p(-.565f,.727f+.016f*j,-.123f);
        s.bevel(p,{.108f,.014f,.086f},.0025f,j%2?ebony:mahogany);
        s.box(p+Z*.044f,{.032f,.005f,.002f},brass);
    }
    for(int j=0;j<19;j++){
        V p(-.868f+rng(-.067f,.089f),.723f+rng(0,.002f),rng(.006,.068f));
        float r=rng(.004f,.016f);
        s.hoop(p,X,Z,r,.0009f,brass,19,5);
    }
}

// The tea merchant's roadster. Hand-woven split cane at the herb shop.
void roadster(Set&s){
    V o(-3.845f,.353f,.846f);
    V u=unit(V(.993,.0,.116)),z=unit(V(-.117f,.088f,.993)),v=unit(cross(z,u));
    M frame(V(.021,.064,.048),PAINT),tube(V(.039,.034,.029),BLK);
    auto at=[&](float x,float y,float d=0.f){return o+u*x+v*y+z*d;};
    V back=at(-.561f,0),front=at(.557f,0),saddle=at(-.192f,.536f),crank=at(-.039f,-.055f),fork=at(.399f,.448f);
    for(int j:{-1,1}){
        V p=j>0?front:back;
        s.hoop(p,u,v,.326f,.023f,tube,51,8);
        s.hoop(p,u,v,.301f,.009f,silver,52,5);
        s.hoop(p+z*.017,u,v,.317f,.004f,lead,51,5);
        s.cyl(p-z*.061f,p+z*.061f,.023,lead,12);
        for(int i=0;i<30;i++){
            float a=i*2*PI/30;
            s.line(p+z*(i&1?.03f:-.031f),p+(u*cosf(a)+v*sinf(a))*.302f,.0017f,steel,3);
        }
        V prev;
        for(int i=0;i<=26;i++){
            float a=(j>0?.69f:.112f)+i*2.39f/26;
            V q=p+(u*cosf(a)+v*sinf(a))*.365f;
            if(i)s.beam(prev,q,.016,.053,frame,z);
            prev=q;
        }
        s.line(p,p+(u*(-j*.8f)+v*.597f)*.364f,.0035f,lead);
        s.line(p,p+(u*(j*.49f)+v*.873f)*.364f,.0035f,lead);
    }
    s.line(saddle,crank,.018f,frame,9);s.line(saddle,fork,.016f,frame,9);s.line(crank,fork-v*.086f,.021f,frame,9);
    for(int j:{-1,1}){
        V q=z*(.046f*j);
        s.line(back+q,crank+q*.61f,.011f,frame);
        s.line(back+q,saddle,.011f,frame);
        s.cable(front+q,at(.44,.131f)+q,fork-v*.078f,.015,frame,9,8);
        s.line(back+q,at(-.709f,.406f)+q,.008f,lead);
        s.line(at(-.79f,.406f)+q,at(-.31f,.406f)+q,.011f,iron);
    }
    s.hoop(crank+z*.06f,u,v,.094f,.011f,steel,24,5);
    for(int j:{-1,1}){
        s.line(back+v*(.032f*j)+z*.061f,crank+v*(.097f*j)+z*.061f,.008f,iron);
        V foot=crank+u*(.11f*j)-v*(.099f*j)+z*(.069f*j);
        s.line(crank+z*.06f*j,foot,.012f,steel);
        s.box(foot+z*.04f*j,u*.082f,v*.026f,z*.112f,tar);
    }
    V seat=saddle+v*.111f-u*.032f;
    s.line(saddle,seat,.014f,steel,9);
    s.oval(seat,u*.141f,v*.035f,z*.078f,M(V(.127,.057,.027),FABRIC),16);
    s.line(fork-v*.128f,fork+v*.222f-u*.041f,.023,frame,9);
    V h=fork+v*.239f-u*.029f;
    s.line(h,h+u*.049f,.017f,steel);
    for(int j:{-1,1}){
        V p=h+z*(.191f*j)+v*.053f-u*.069f;
        s.cable(h+u*.049f,h+u*.108f+z*.24f*j,p,.013f,steel,10);
        s.line(p,p-u*.113f,.019f,tar,9);
        s.cable(p-u*.043f,fork-u*.172f-v*.029f,crank,.0037f,wire,11);
    }
    s.ell(h+Y*.047f,{.038,.037,.035},steel,12);
    V basket=at(.601f,.443f);
    for(int i=0;i<12;i++){
        float t=i/11.f;V p=basket+Y*(t*.232f);
        s.hoop(p,u,z,.139f+t*.046f,.0052f,bronze,24,4);
    }
    for(int i=0;i<19;i++){
        float a=i*2*PI/19;V d=u*cosf(a)+z*sinf(a);
        s.line(basket+d*.139f,basket+d*.188f+Y*.232f,.005f,teak);
    }
    for(int i=0;i<4;i++)s.ell(basket+u*(i-.9f)*.049f+Y*(.193f+.011f*i),{.059,.089,.082},M(V(.278,.222,.103),PAPER),9);
    V parcel=at(-.573f,.481f,.011f);
    s.box(parcel,u*.351f,v*.134f,z*.227f,M(V(.428,.294,.142),PAPER));
    for(float d:{-.09f,.114f}){
        V q=parcel+u*d+v*.068f;
        s.line(q-z*.115f,q+z*.115f,.0035f,linen,4);
        s.line(q+z*.115f,q+z*.115f-v*.134f,.0035f,linen,4);
    }
    s.line(parcel+z*.116f-u*.177f,parcel+z*.116f+u*.177f,.0037f,linen,4);
    V page=parcel+v*.071f+u*.029f;
    s.box(page,u*.117f,v*.0018f,z*.089f,M(V(.697,.628,.432),PAPER));
    s.line(back+u*.213f,back+u*.157f-v*.343f+z*.167f,.008,iron);
}
void woven(Set&s,V p,float r,float h,int seed,bool lid=true){
    Rnd rng(seed+365);
    M cane(V(.397,.186,.053),WOOD);
    s.cyl(p+Y*.012,p+Y*(h-.008f),r*.83f,M(V(.187,.105,.038),WOOD),25,r*.961f);
    for(int i=0;i<=18;i++){
        float a=i*.05555f;
        s.hoop(p+Y*(a*h),X,Z,r*(.846f+.141f*a),r*.034f,M(cane.c*rng(.699f,1.26f),WOOD),24,4);
    }
    for(int i=0;i<23;i++){
        float a=2*PI*i/23;
        V d=X*cosf(a)+Z*sinf(a);
        s.line(p+d*(.871f*r),p+Y*h+d*(r*.99f),.0046f,M(cane.c*.72f,WOOD),4);
    }
    if(lid){
        s.cyl(p+Y*h,p+Y*(h+.019f),r*1.035f,teak,30);
        s.hoop(p+Y*(h+.019f),X,Z,r,.009f,ebony,31,4);
    }
}
void shutterGate(Set&s,float mid){
    float w=.191f;
    for(int i=0;i<16;i++){
        V a(mid-1.433f+w*i,0,-.028f);
        s.box(a+Y*1.18f,{.038f,2.366f,.056},M(V(.098,.152,.106),PAINT));
        for(int j=0;j<5;j++){
            V b=a+Y*(.234f+j*.46f)+Z*.033f;
            s.cyl(b-Z*.018f,b+Z*.02f,.019f,bronze,7);
            for(int k:{-1,1})s.beam(b,b+X*w+Y*(k*.228f),.018f,.016f,iron);
        }
    }
}
void awning(Set&s){
    V start(-6.151f,2.593f,.362f);
    float w=3.38f;
    for(int i=0;i<15;i++){
        V a=start+X*(w/15*i);
        auto at=[&](float q,float j){
            float k=i+q;
            float wind=sinf(1.12f*seconds+k*.83f);
            return a+X*(w*q/15.f)+Z*(1.107f*j)+Y*(-.335f*j-.044f*sinf(PI*k/15.f)+.004f*wind*sinf(j*PI)+.006f*sinf(k*3));
        };
        M m(i%3==0?V(.476,.449,.291):V(.043,.19,.138),FABRIC);
        s.grid(at,5,5,m);
        s.grid([&](float q,float y){return at(q,1)-Y*(y*(.124f+.042f*sinf(PI*q)))+Z*(.023f*sinf(seconds*1.301f+i*.89f)*y);},6,3,m);
    }
    for(int j=0;j<4;j++){
        V p=start+X*(.036f+(w-.084f)*j/3.f);
        s.line(p,p+V(0,-.362f,1.102f),.014f,iron);
        s.line(p-Y*.83f,p+V(0,-.362f,1.102f),.009f,iron);
    }
}
void yesterday(Set&s){
    roadster(s);awning(s);shutterGate(s,4.309f);
    for(int k=0;k<3;k++)woven(s,{3.433f,k*.243f,.52f},.268f,.221f,k);
    woven(s,{3.977f,.0f,.824f},.263f,.409f,9,false);
    woven(s,{3.102f,.0f,.835f},.179f,.278f,54,false);
    for(int i=0;i<6;i++){
        float x=3.052f+.053f*hsh(i,88);
        V a(x,.167f,.793f+hsh(i,511)*.123f);
        s.cyl(a,a+V((i-2)*.046f,.47f+.109f*hsh(i),0),.023f,teak,7);
    }
    V p(3.487f,1.485f,.087f);
    s.box(p,{.654,.924,.024},ebony);
    plaque(s,p+Z*.017f,.613f,.884f,V(.604,.483,.259),.72f).
        line("大華藥房",han,0,.341,.506,.119,redOx,0)
       .vertical("滋補養生",han,-.139f,-.048f,.171f,.57f,V(.084,.052,.023))
       .vertical("燕窩人參",han,.114f,-.048f,.174f,.57f,redOx);
    for(int i=0;i<3;i++){
        V p=V(-2.476f,.877f+i*.192f,.435f)+X*(.061f*hsh(i,84));
        V r=rot(X,Z,-.104f+.12f*i),u=rot(Y,Z,-.104f+.12f*i);
        plaque(s,p,.211f,.272f,V(.623,.55,.419),.84f,0,r,u).
            line(i==2?"招 租":"通 告",han,0,.079,.167,.071,redOx,0).
            line("香港九龍",han,0,.004,.146,.032,black.c,0).
            line("德昌茶莊",han,0,-.054,.143,.029,black.c,0);
    }
    for(float x:{-2.398f,2.539f}){
        V a(x,3.118,.556);
        s.line(a,a+Y*.411,.009f,iron);
        s.cable(a+Y*.351f,a-X*.391f-Y*.41f,a-X*.256f-Y*.096f,.006f,wire,16);
        s.cable(a+Y*.357f,a+X*.241f-Y*.239f,a+X*.133f-Y*.073f,.008f,wire,15);
    }
    p=V(-2.42f,2.26f,.438f);
    s.box(p,{.211,.183,.04},ebony);
    plaque(s,p+Z*.022f,.192,.162,V(.013,.067,.112),.79f).
        line("63",eng,0,.0,.148,.11,ivory);
    for(int i=0;i<2;i++){
        V a(-2.376f+.073f*i,1.739f,.416f);
        s.box(a,{.062,.178,.095},M(V(.239,.217,.14),METAL));
        s.cyl(a+Z*.049,a+Z*.073,.024f,tar,9);
        s.cable(a-Y*.068f,a-Y*.49f-X*.129f,a-Y*.436f,.008f,wire,11);
    }
}

// A family of enamel dials, with physically separate hands and brass bezels.
struct Dial{V c,u,v;float r;int style;bool fob=false;};
vector<Dial> dials;
const Lettering* arabic[12]={}, *roman[12]={};
void numerals(){
    const char* numer[12]={"XII","I","II","III","IV","V","VI","VII","VIII","IX","X","XI"};
    for(int i=0;i<12;i++){arabic[i]=letters(to_string(i?i:12),eng);roman[i]=letters(numer[i],"Baskerville-SemiBold");}
}
V clockPaint(const M&m,V p,float& spec,V& em){
    auto&b=dials[int(m.a)];
    float x=dot(p-b.c,b.u)/b.r,y=dot(p-b.c,b.v)/b.r;
    float r=sqrtf(x*x+y*y),angle=atan2f(x,y);
    float a=angle*(6.f/PI);int i=int(floorf(a+.5f)),id=(i+12)%12;
    float mDist=abs(a*5-roundf(a*5)),hDist=abs(a-i);
    V c=m.c*(.925f+.14f*noise(x*6,y*6));
    V print=b.style==3?V(.92,.67,.31):V(.015,.013,.009);
    float patina=fb(x*31.f,y*29.f);
    c*=1-.39f*ss(.62f,.86f,patina)*ss(.55f,1.f,r);
    if((r>.85&&r<.927&&(mDist<.077f||hDist<.042f))||abs(r-.934f)<.006f||abs(r-.509f)<.005f)c=print;
    if(r>.45f&&r<.88f){
        float phi=i*PI/6;
        float dx=x-.683f*sinf(phi),dy=y-.683f*cosf(phi);
        bool classic=b.style==1;
        float alpha;
        if(classic){
            float w=(id==8?.38f:(id==3||id==7||id==11||id==0)?.3f:id==1?.086f:.23f);
            alpha=roman[id]->at((dx*cosf(phi)-dy*sinf(phi))/w+.5f,(dy*cosf(phi)+dx*sinf(phi))/.215f+.5f);
        }else alpha=arabic[id]->at(dx/(id>=10||id==0?.238f:.153f)+.5f,dy/.246f+.5f);
        c=mix(c,print,alpha);
    }
    if(b.style==5){
        if(r<.498f)c*=.912f+.072f*cosf(88.f*angle+81.f*r)*cosf(178*r-28*angle)+.055f*cosf(451*r);
        if(abs(r-.471f)<.004f||abs(r-.865f)<.004f)c*=.31f;
    }
    if(abs(x)<.34f&&y>.075f&&y<.39f){
        static auto face=letters("WING KEE","Baskerville-SemiBold");
        static auto line=letters("HONG KONG",plain);
        c=mix(c,print,face->at(x/(b.style==5?.472f:.558f)+.5f,(y-(b.style==5?.294f:.263f))/.076f+.5f));
        c=mix(c,print,line->at(x/.275f+.5f,(y-(b.style==5?.196f:.167f))/.039f+.5f));
    }
    if(insert&&b.fob){
        bool gilt=b.style==5;
        float pixels=noise(x*117.f,y*111.f),salt=noise(x*57.f+11.f,y*61.f);
        float edge=ss(.58f,.99f,r);
        // Gasket residue, pits in the enamel and one pair of fine, branching
        // cracks worked in from the ferrule. Their positions belong to the dial.
        float tarnish=ss(.61f,.83f,.53f*patina+.32f*salt+.16f*pixels+.14f*edge);
        c*=.928f+.108f*pixels+.073f*salt-.073f*edge;
        c=mix(c,c*V(.52f,.305f,.137f),(.21f+.76f*edge)*tarnish);
        if(gilt){
            float fissure=.011f*(noise(x*31.f,y*24.f)-.5f)+.004f*(pixels-.5f);
            float line=abs(x+.57f-.382f*(.75f-y)+.067f*sinf(9*y)+fissure);
            float fork=abs(y-.626f+.391f*(x+.48f)-.029f*sinf(19*x)+fissure);
            float hair=ss(.0044f,.0005f,line)*ss(.42f,.611f,y)
                      +ss(.0031f,.0004f,fork)*ss(-.72f,-.55f,x)*ss(-.391f,-.485f,x);
            float chip=ss(.798f,.93f,.48f*salt+.25f*pixels+.58f*ss(.938f,1.f,r));
            c*=1.f-.57f*sat(hair)-.54f*chip;
        }
        float T=mechanism+(gilt?36626.f:31318.f);
        float sx=.919f*x,sy=.919f*y+.309f,sub=sqrtf(sq(sx)+sq(sy));
        // Sunk seconds dial. The upper bevel shades its edge, and the
        // opposite bevel takes a sliver of light from the shelf.
        if(sub<.165f){
            float t=ss(.165f,.154f,sub),bright=sy*5.1f-sx*2.f;
            V disc=m.c*(.818f+.067f*cosf(761.f*sub)+.068f*pixels+.102f*salt);
            disc*=1.f-ss(.117f,.153f,sub)*(.36f+.31f*bright);
            if(sub<.145f){
                static const Lettering* index[]={letters("60",eng),letters("15",eng),letters("30",eng),letters("45",eng)};
                int k=abs(sy)>abs(sx)?(sy>0?0:2):(sx>0?1:3);
                float tx=sx-(k==1?.096f:k==3?-.096f:0),ty=sy-(k==0?.102f:k==2?-.102f:0);
                disc=mix(disc,print,index[k]->at(tx/.047f+.5f,ty/.036f+.5f)*.87f);
            }
            c=mix(c,disc,t);
            c*=1.f+ss(.005f,.0004f,abs(sub-.161f))*bright*.36f;
            float phi=floorf(T)*PI/30.f;
            float d=(sx-.006f)*cosf(phi)-(sy+.012f)*sinf(phi);
            float l=(sx-.006f)*sinf(phi)+(sy+.012f)*cosf(phi);
            c*=1-.39f*ss(.013f,.001f,abs(d))*ss(-.068f,-.05f,l)*ss(.15f,.137f,l);
        }
        // Hand heights and profiles match the blued needles in jewel.h.
        auto shadow=[&](float phi,float L,float w,float z){
            float u=x*.919f-z*.59f,v=y*.919f+z*.83f;
            float along=u*sinf(phi)+v*cosf(phi),perp=u*cosf(phi)-v*sinf(phi);
            float pen=.0054f+.326f*z;
            float width=w*(1-.69f*sat(along/L));
            float mask=ss(width+pen,width-pen,abs(perp))*ss(-.15f,-.132f,along)*ss(L+.041f,L,along);
            float ring=sqrtf(sq(along-L*.65f)+sq(perp));
            return max(mask,ss(w*2.53f+pen,w*1.82f-pen,ring));
        };
        c*=1-.24f*shadow(T*PI/21600.f,.471f,.026f,.018f);
        c*=1-.21f*shadow(T*PI/1800.f,.735f,.017f,.030f);
        c*=1-.47f*ss(.087f,.037f,sqrtf(sq(x-.023f)+sq(y+.028f)));
    }
    V col=c*(.98f-.38f*ss(.88f,.996f,r));
    if(b.style==4)em=col*.34f;
    spec=.065f;return col;
}
void clockcase(Set&s,V p,float r,int id,int style=0,float a=0,float T=-1,int detail=1){
    V u=rot(X,Y,a),n=rot(Z,Y,a),v=Y;
    float z=r*.29f;
    M casing=id%4==0?mahogany:id%4==1?gold:id%4==2?ebony:bronze;
    int k=detail?48:20;
    auto ring=[&](float inner,float outer,float rr,M mat){
        s.cyl(p+n*(inner*r),p+n*(outer*r),rr*r,mat,k);
    };
    ring(-.43f,-.16f,1.06f,casing);ring(-.16f,-.102f,1.094f,casing);
    ring(-.102f,-.073f,1.05f,bronze);ring(-.073f,-.044f,1.012f,gold);
    ring(-.044f,-.014f,.961f,tar);
    if(detail)s.hoop(p-n*(r*.034f),u,v,r*.982f,r*.027f,gold,48,6);
    float R=r*.938f;
    V face=style==3?V(.018,.043,.04):mix(V(.58,.435,.242),ivory,hsh(id,49)*.84f+.19f);
    M dial(face,DIAL,dials.size());
    dials.push_back({p,u,v,R,style});
    for(int j=0;j<k;j++){
        float A=j*2*PI/k,B=(j+1)*2*PI/k;
        s.tri(p,p+(u*cosf(A)+v*sinf(A))*R,p+(u*cosf(B)+v*sinf(B))*R,dial);
    }
    if(T<0)T=hsh(id,78)*43200.f;
    T+=mechanism;
    M hand=style==3?gold:tar;
    auto needle=[&](float phi,float L,float W,float h,float aft,M m){
        V d=u*sinf(phi)+v*cosf(phi),b=v*sinf(phi)-u*cosf(phi);
        V q=p+n*(h*R),mid=q+d*R*.39f;
        s.quad(q-d*R*aft,mid-b*W*R,q+d*L*R,mid+b*W*R,m);
        s.line(q-d*R*aft,q+d*L*R,W*R*.38f,m,4);
        if(detail&&W>.016f){
            s.hoop(mid-n*.0001,b,d,W*R,W*R*.31f,m,12,4);
        }
    };
    needle(T*PI/21600,.57,.043,.016f,.109f,hand);
    needle(T*PI/1800,.82,.028,.034f,.118f,hand);
    if(detail||id%2)needle(floorf(T)*PI/30,.907,.009,.055f,.23f,M(V(.62,.023,.006),PAINT));
    ring(.035,.068,.048,brass);ring(.062,.075,.022,black);
    if(detail){
        int m=18;
        for(int j=0;j<m;j++){
            float A=j*2*PI/m,B=(j+1)*2*PI/m;
            V q=p+n*R*.083f;
            glass.tri(q,q+(u*cosf(A)+v*sinf(A))*R,q+(u*cosf(B)+v*sinf(B))*R,M(V(.8),WINDOW_RAIN,.093f,2));
        }
    }
}
void regulator(Set&s,V p,float r,int id){
    float width=r*2.73f,height=r*5.38f;
    V q=p-Y*(r*1.12f);
    M wood=id%2?mahogany:ebony;
    s.box(q-Z*r*.56f,{width,height,r*.58f},wood);
    s.box(q-Z*r*.228f,{width*.85f,height*.93f,r*.144f},tar);
    for(int j:{-1,1}){
        s.box(q+Y*(j*height*.5f)-Z*r*.31f,{width*1.08f,r*.17f,r*.85f},wood);
        s.box(q+Y*(j*height*.47f)-Z*r*.31f,{width*1.04f,r*.049f,r*.86f},brass);
        s.cyl(q+X*(j*r*1.24f)-Y*height*.455f,q+X*(j*r*1.24f)+Y*height*.455f,r*.105f,wood,12);
        for(int k:{-1,1}){
            V m=q+X*(j*r*1.24f)+Y*(k*height*.433f);
            s.cyl(m-Y*r*.085,m+Y*r*.085,r*.15f,bronze,10);
        }
    }
    clockcase(s,p+Z*r*.247f,r,id,1);
    V base=p-Y*r*.76f;
    float swing=.12f*sinf(PI*mechanism*(id%2?1.48f:1.93f)+id);
    V bob=base+rot(-Y,Z,swing)*r*1.83f;
    s.line(base,bob,r*.062f,gold);s.cyl(bob-Z*r*.03,bob+Z*r*.08,r*.58f,bronze,28);
    s.oval(bob+Z*r*.078,X*r*.535f,Y*r*.535f,Z*r*.123f,gold,20);
    trimframe(s,p-Y*r*2.45f+Z*r*.194f,width*.82f,r*2.30f,r*.101f,r*.064f,wood);
    pane(p-Y*r*2.45f+Z*r*.221f,width*.77f,r*2.18f,.107f);
}
void pocket(Set&s,V p,float radius,float yaw,int id){
    float r=radius;
    V u=rot(X,Y,yaw),n=rot(Z,Y,yaw);
    M b=id%3?gold:steel;
    s.cyl(p-n*.021f,p-n*.003f,r*1.07f,b,36);
    clockcase(s,p,r,id,id%3?1:0,yaw,-1,1);
    V w=p+Y*1.08f*r-n*r*.07f;
    s.cyl(w,w+Y*r*.25f,r*.103f,b,12,r*.133f);
    for(int i=0;i<5;i++)s.cyl(w+Y*r*(i*.029f+.121f),w+Y*r*(i*.029f+.135f),r*.164f,b,14);
    s.hoop(w+Y*r*.27f,u,Y,r*.27f,r*.036f,b,25,6);
    V foot=p-Y*r*1.13f-n*r*.29f;
    s.box(foot,u*r*1.36f,Y*r*.135f,n*r*.89f,mahogany);
    for(int i:{-1,1})s.cyl(foot+u*i*r*.58f,foot+u*i*r*.65f+Y*r*.37f+n*r*.45f,.003,b);
}

#pragma once
// A narrow row near the old waterfront. A tiled roof, its two party walls
// and the chipped number plate are the fixed points when the light changes.
// Both cameras use this set, including the second view in the rainwater.
namespace Terrace {
inline float bell(float x){return expf(-x*x);}
inline V air(V d){
    float a=atan2f(d.x,-d.z), t=seconds, y=d.y;
    float x=a-.0018f*t;
    float loose=fb(x*3.6f+7.1f,y*8.82f-1.41f);
    float shape=fb(x*7.31f-9.43f, y*16.0f+1.3f*loose);
    float veil=ss(.36f,.74f,.6f*loose+.4f*shape);
    float wisp=fb(x*21.1f-8,32.f*y+2.18f*shape+.76f);
    float billow=ss(.439f,.65f,.29f*loose+.31f*shape+.4f*wisp);
    if(present){
        float mist=.56f+.38f*ss(.8f,.21f,y)+.162f*wisp+.12f*veil;
        return V(.232f,.338f,.397f)*mist*(1.f-.212f*billow);
    }
    // A sunlit cloud shelf above a darker, much softer line of hills.
    float above=ss(.212f,.597f,y);
    V sky=mix(V(1.286f,1.034f,.698f),V(.241f,.455f,.635f),above);
    float silver=ss(.174f,.614f,y)*.76f+.18f*shape;
    V cloud=mix(V(.868f,.854f,.729f),V(1.936f,1.565f,1.078f),silver);
    float cirrus=fb(33.f*x+shape*.82f,61.f*y+wisp*.684f);
    sky=mix(sky,cloud,.249f*veil+.608f*billow+.109f*wisp);
    sky*=.831f+.174f*cirrus+.11f*wisp;
    sky+=V(.87f,.51f,.184f)*bell((a+1.0f)/.573f)*bell((y-.3f)/.463f);
    float land=a*1.07f-.12f;
    float ridge=.249f+.093f*noise(4.081f*land+31,0)+.036f*noise(9*land+51,2)
                   +.031f*noise(22*land+67,0)+.012f*fb(85*land-19,3);
    ridge+=.043f*bell((a+.72f)/.21f)-.054f*bell((a-.15f)/.157f);
    float rough=fb(41.f*land+11.f*y,35.f*y)+.17f*noise(235*land,166*y);
    float haze=ss(ridge+.032f,ridge-.109f,y);
    V hills=mix(V(.379f,.422f,.36f),V(.87f,.779f,.544f),.22f+.296f*rough+.38f*haze);
    hills+=V(.284f,.17f,.056f)*bell((a+.89f)/.368f);
    sky=mix(sky,hills,ss(ridge+.003f,ridge-.005f,y-.002f*rough)*.85f);
    float spur=.197f+.103f*noise(3.59f*land-5.f,8)+.054f*fb(13*land,28.f)+.016f*rough;
    return mix(sky,V(.139f,.191f,.147f)*(.78f+.32f*rough)+V(.262f,.248f,.164f),
               .785f*ss(spur+.002f,spur-.0045f,y));
}
inline V tiles(V p,V n,V e,M m,float ao,float grain,const Sunlight&sun){
    float wet=present?1.f:0.f;
    float u=p.x*6.4f,v=p.z*4.38f;
    float mineral=fb(4.9f*u+.7f*v,5.73f*v);
    float runoff=fb(2.f*u,.46f*v+.4f*mineral);
    float grit=noise(u*18.f,v*23.f);
    float lip=ss(.38f,.49f,joint(v+.08f*noise(u,v)));
    float lichen=ss(.604f,.796f,.42f*mineral+.289f*runoff+.241f*grit+.078f*grain);
    V c=m.c*(.561f+.441f*mineral+.249f*grit+.193f*grain-.226f*lip);
    c=mix(c,V(.197f,.193f,.085f),.65f*lichen);
    float nl=dot(n,lowSun),vis=present?0:sun.visibility(p,nl);
    float nv=sat(dot(n,e)),rim=.01f+.36f*quad(1-nv);
    float patina=fb(2.74f*p.x+.39f*runoff,1.74f*p.z+.62f*mineral);
    float scum=ss(.558f,.798f,.63f*patina+.29f*runoff+.17f*mineral);
    c=mix(c,V(.094f,.126f,.047f),(.17f+.41f*wet)*scum);
    float broken=ss(.307f,.717f,patina+.083f*(grit-.5f));
    float shine=ss(.23f,.95f,n.y)*(.036f+.186f*wet)*(.39f+.61f*runoff)*(.31f+.69f*rim);
    shine*=1.f+wet*(1.31f*broken-.64f-.23f*scum);
    shine+=wet*ss(.253f,.951f,n.y)*ss(.539f,.998f,p.z)*(.03f+.105f*ss(.63f,.899f,runoff+.242f*grit));
    V amb=present?V(.091f,.163f,.204f):V(.181f,.232f,.278f);
    V lit=c*(amb*(.6f+.64f*sat(n.y))+V(1.04f,.695f,.306f)*(vis*sat(nl)));
    V flash=V(.475f,.742f,.794f)*shine*(1.f-.83f*lichen-.48f*lip);
    flash+=V(.57f,.349f,.116f)*quad(quad(sat(dot(lowSun,n*(2*dot(n,e))-e))))*vis*.62f;
    return (lit+flash)*(.4f+.6f*ao);
}
inline V foliage(V p,V n,V e,M m,float ao,float random){
    float shine=sat(dot(n,lowSun));
    float lit=.42f*shine+.226f*abs(dot(e,lowSun))+.36f;
    float sunlit=ss(4.f,7.f,p.y+.44f*noise(2*p.x,p.y));
    return m.c*(.5f+lit*(.48f+sunlit))+
           V(.134f,.119f,.058f)*(.18f+.47f*sunlit+.29f*random);
}
// Windows are evaluated on real, differently oriented office and housing
// blocks. The stair lights and blinds are fixed to the building, while the
// reflected street and the highlight at a wet arris follow the eye.
inline V facade(V p,V n,V e,M m,float ao,float grain){
    float depth=max(0.f,-p.z);
    float fog=1.f-expf(-.00598f*depth);
    float front=abs(n.z);
    int id=int(m.a);
    float lift=ss(3.51f,15.2f,p.y);
    float side=.54f+.46f*front;
    float u=dot(p,V(n.z,0,-n.x)),v=p.y;
    float r=noise(.198f*u+.8f*id,.127f*v),d=noise(6*u,1.38f*v);
    V diffuse=m.c*(side*(.61f+.38f*lift+.178f*r+.055f*grain));
    V c;
    if(m.k==RAINSCREEN){
        float jointX=ss(.48f,.496f,joint(u*.774f)),jointY=ss(.481f,.498f,joint(v*.71f));
        float g=fb(2.17f*u,.41f*v);
        float water=ss(.673f,.859f,.53f*noise(u*19,v*.41f)+.27f*d+.28f*g);
        c=diffuse*(.599f+.52f*g+.204f*noise(3.8f*u,9*v)-.53f*max(jointX,jointY)-.159f*water);
        c+=V(.042f,.071f,.077f)*water*lift;
        c+=V(.027f,.043f,.047f)*sat(n.y);
    }else{
        bool residential=m.b>1.5f;
        float bay=residential?1.27f:(1.37f+.166f*hsh(id));
        float floorH=residential?2.867f:(3.431f+.336f*hsh(id,5));
        float fx=(u+.327f*id)/bay,fy=(v-3.548f)/floorH;
        int i=int(floorf(fx)),j=int(floorf(fy));
        float x=fract(fx),y=fract(fy);
        float a=hsh(i,j,id),group=hsh(int(floorf(fx*.33f)),j,id+27),bank=hsh(j,id,311);
        float salt=.61f*noise(u*4.67f,v*.66f)+.32f*noise(u*66.f,v*5.f);
        float bent=.028f*sinf(PI*x)*sinf(PI*y)+.014f*(d-.5f)+.023f*(a-.5f);
        V ray=n*(2*dot(n,e))-e;
        float h=ray.y+bent*.28f;
        float angle=atan2f(ray.x,ray.z)+bent;
        float stripe=ss(.1f,.22f,abs(sinf(6.f*angle+.107f*h)));
        float tower=ss(.219f,.235f,abs(cosf(4.36f*angle-.34f)));
        float sill=ss(.541f,.495f,abs(h+.24f+.239f*noise(floorf(14*angle),12)));
        float wall=ss(.427f,.49f,joint(angle*16.25f));
        float gloss=ss(.36f,.842f,salt);
        float wash=ss(.745f,.114f,y)*gloss;
        float fresnel=quad(1.f-sat(dot(n,e)));
        V reflection=diffuse*(.746f+.283f*r+.263f*a+.7f*lift);
        reflection*=.527f+.41f*tower*stripe+.273f*(1.f-sill)+.41f*wall-.207f*wash;
        reflection+=V(.035f,.064f,.073f)*fresnel;
        bool dark=bank<.205f;
        float occ=group*.62f+.287f*a+.121f*bank;
        float lit=ss(residential?.656f:.568f,.773f,occ)*ss(.097f,.293f,bank);
        bool warm=hsh(j,id,31)+.314f*group>(residential?.44f:.767f);
        V lamps=warm?V(.328f,.161f,.051f):V(.196f,.284f,.304f);
        if(residential)lamps*=V(1.03f,.90f,.78f);
        float blind=.193f+.767f*hsh(i,j,id+409);
        float louver=ss(.094f,.16f,fract(21.f*y+.195f*x));
        float inside=ss(.09f,.168f,y)*ss(.975f,.871f,y);
        float cover=ss(blind+.023f,blind-.021f,y);
        float slab=ss(residential?.19f:.116f,residential?.15f:.083f,y);
        float upr=ss(.442f,.486f,abs(x-.5f));
        float divider=ss(.483f,.498f,abs(y-.5f));
        float behind=ss(.33f,.41f,joint(x*1.65f+.18f*y+.4f*a))*ss(.603f,.201f,y);
        float tube=bell((y-.802f-.037f*x)/.027f)*ss(.478f,.403f,abs(x-.5f));
        float down=ss(.64f,.943f,y);
        // A lit floor has depth behind its mullions. Project office strips,
        // furniture and hanging blinds to the plane behind the return glass.
        float dist=1.f/max(.209f,dot(e,n));
        float sx=fx-dot(e,V(n.z,0,-n.x))*.91f*dist;
        float sy=y-.41f*e.y*dist;
        float desk=ss(.38f,.309f,sy+.052f*a)*ss(.41f,.355f,abs(fract(sx*.73f)-.52f));
        float shade=ss(.41f,.61f,group+.24f*bank)*ss(.27f+.579f*a,.23f+.579f*a,y);
        float inner=ss(.071f,.009f,abs(fract(sx*.49f)-.497f));
        float darkBlinds=ss(.526f,.713f,hsh(i+7,id,j));
        float draw=ss(.869f,.407f,y+.486f*(a-.5f));
        float slats=ss(.326f,.677f,fract(38.f*y+.103f*x));
        float lamp=(.38f+.32f*down+.24f*group+.089f*d-.202f*behind);
        lamp*=1.f-.528f*inner-.287f*desk-.174f*shade;
        lamp*=1.f-darkBlinds*draw*(.211f+.258f*slats);
        lamp*=mix(.479f+.167f*louver,.92f,cover);
        if(!residential)lamp+=.385f*tube;
        float shadow=.516f*darkBlinds*draw*(.57f+.44f*slats)+.225f*inner+.218f*desk;
        float prismatic=ss(.068f,.031f,abs(sinf(6.f*angle-.18f*h+.2f*salt)));
        c=reflection*((dark?.786f:1.f)-shadow*.613f)+lamps*(lit*inside*lamp);
        c+=V(.029f,.048f,.063f)*prismatic*.41f;
        if(id==245||id==247){
            float lower=ss(.109f,.173f,y),exposed=ss(.919f,.839f,y);
            float partition=ss(.025f,.011f,abs(fract((x+.1f)*2.f)-.16f));
            float rail=ss(.028f,.019f,abs(y-.453f));
            float blinds=ss(.411f,.566f,hsh(i+7,id))*(.632f+.368f*slats)*ss(.408f,.44f,y);
            float room=ss(.469f,.767f,hsh(i/2,27,id))*(.54f+.39f*group);
            V spill=hsh(i/3,98)>.453f?V(.308f,.149f,.055f):V(.142f,.218f,.238f);
            c+=spill*(lower*exposed*room*inside*(.493f-.364f*desk-.165f*shade-.147f*inner));
            c*=1.f-(.113f*partition+.194f*rail+.224f*blinds+.196f*inner)*inside;
            c*=.927f+.116f*noise(18*u,2.f*v+.8f*d);
            c+=V(.027f,.039f,.03f)*(ss(.928f,.945f,salt)*ss(.181f,.53f,y));
        }
        c+=V(.025f,.037f,.038f)*sq(salt)*(.106f+.57f*lift);
        V trim=diffuse*(.319f+.394f*r+.151f*bank);
        if(residential){
            float masonry=ss(.369f,.422f,abs(x-.5f));
            bool flue=((i+id+84)%7)<1;
            float edge=max(max(ss(.316f,.261f,y),ss(.88f,.917f,y)),masonry);
            if(flue)edge=1.f;
            V concrete=V(.061f,.083f,.09f)*(.61f+.46f*r+.079f*grain+.18f*a-.316f*wash)*side;
            concrete*=.789f+.297f*ss(.31f,.75f,y);
            c=mix(c,concrete,edge);
            c*=1.f-.581f*ss(.027f,.008f,abs(x-.53f));
        }
        c=mix(c,trim,max(slab,max(upr,divider)));
        c+=V(.043f,.079f,.091f)*ss(.021f,.0f,abs(.048f-x))*(.23f+.62f*lift)*front;
        c+=V(.03f,.054f,.061f)*ss(.012f,.003f,abs((residential?.734f:.67f)-y))*inside;
        if(!residential&&m.b>.4f)c+=V(.044f,.061f,.074f)*ss(.485f,.495f,joint(fx*.3333f))*(.417f+lift);
    }
    c*=.54f+.46f*ao;
    V mist=V(.147f,.216f,.247f)*(.705f+.281f*lift+.169f*noise(p.x*.076f,p.y*.094f));
    return mix(c,mist,fog*.89f);
}
// The front pitch is laid in pans with overlapping half-round covers. A
// thicker cement fire wall marks each tenancy. A few repairs survive in the
// silhouette of number 63 even after the mahogany and clocks have gone.
void roof(Set&s,float left,float right,float sill,float rise,float depth,int id){
    bool home=id==0;
    float x=(left+right)*.5f,sw=right-left;
    float z=home?.89f:.789f;
    float top=sill+rise,back=z-depth;
    float t0=home?.036f:.055f;
    V c=home?V(.114f,.142f,.132f):mix(V(.076f,.087f,.079f),V(.173f,.116f,.074f),hsh(id,79));
    M dark(V(.039f,.034f,.024f),WOOD);
    M lime(home?V(.643f,.598f,.432f):V(.478f,.456f,.363f),RENDER);
    M edge(V(.212f,.249f,.225f),TRIM);
    M patina(home?V(.074f,.168f,.146f):V(.115f,.132f,.119f),PAINT);
    M fin(V(.094f,.102f,.088f),PANROLL);
    s.box({x,3.326f+(sill-3.326f)*.5f-.03f,-.56f},{sw,sill-3.255f,2.2f},lime);
    s.box({x,sill-.085f,z-.267f},{sw,.093f,.534f},dark);
    s.box({x,sill-.146f,.627f},{sw,.047f,.126f},home?patina:dark);
    s.box({x,sill-.042f,z-.031f},{sw,.096f,.068f},edge);
    int rafters=max(5,int(sw/.295f));
    for(int k=0;k<rafters;k++){
        float xx=left+sw*(k+.5f)/rafters;
        s.beam({xx,sill-.189f,z-.097f},{xx,sill-.038f,z-.532f},.079f,.088f,ebony,X);
        s.box({xx,sill-.182f,z-.089f},{.061f,.074f,.024f},patina);
    }
    for(int j:{-1,1}){
        float a=x+j*sw*.5f;
        V l(a,sill-.1f,z),r(a,top,back),b(a,sill-.1f,back-.083f);
        s.tri(l,b,r,lime);s.tri(r,b,r-Z*.24f,lime);
        s.box({a,3.235f,.282f},{.145f,.561f,.714f},lime);
    }
    int rows=roundf(sw/.205f),courses=12;
    float spacing=sw/rows;
    float jitter=home?.011f:.019f;
    auto at=[&](float X,float q){
        float sag=t0*sinf(PI*q)*2.21f;
        float dip=.021f*cosf(1.271f*X+id)*sinf(PI*q)+.037f*powf(abs((X-x)*2/sw),4);
        return V(X,sill+rise*q-sag+dip,z-depth*q);
    };
    V norm=unit(V(0,depth,rise));
    // Each overlapping tile has its own material, a projecting lip and a
    // little drift out of line as it meets the next course.
    for(int i=0;i<rows;i++){
        float xi=left+spacing*i;
        float run=(hsh(i,62,id)-.5f)*.008f;
        for(int k=0;k<courses;k++){
            float q=k/float(courses),q1=(k+1.f)/courses;
            float j=hsh(i,k,id),r=hsh(i,k+22,id+53);
            bool rep=present&&hsh(i,21,k)>.927f;
            float v=.728f+.38f*r+.19f*j;
            M tile((rep?V(.158f,.154f,.129f):c)*v,PANROLL);
            float t=run*q;
            float l=(j-.53f)*jitter;
            V A=at(xi+t,q-.009f)+norm*(.009f+l);
            V B=at(xi+spacing+t,q-.009f)+norm*(.009f+l);
            V C=at(xi+spacing+t,q1+.002f),D=at(xi+t,q1+.002f);
            s.quad(A,B,C,D,tile);
            s.quad(A-norm*.012f,B-norm*.012f,B,A,fin);
            float radius=.043f+j*.008f;
            V origin=A+norm*.009f;
            V end=D+norm*.007f;
            s.cyl(origin,end,radius,M(c*(v+.096f),PANROLL),6,.041f,k==0);
            if(!k){
                V q=origin+V(0,-.007f,.008f);
                s.cyl(q,q+Z*.012f,radius*.939f,fin,8);
            }
        }
    }
    V peak(x,top+.018f,back);
    s.box(peak+Y*.016f,{sw+.071f,.164f,.231f},lime);
    s.box(peak+Y*.103f+Z*.033f,{sw+.107f,.046f,.241f},patina);
    s.cyl(peak-X*(sw*.5f+.071f)+Y*.122f,peak+X*(sw*.5f+.071f)+Y*.122f,.081f,fin,12);
    for(int j:{-1,1}){
        float u=x+j*sw*.5f;
        for(int k=0;k<8;k++){
            V a=at(u,k/8.f),b=at(u,(k+1)/8.f);
            s.beam(a+Y*.077f,b+Y*.078f,.194f,.121f,lime,X);
            s.beam(a+Y*.148f,b+Y*.148f,.059f,.138f,edge,X);
            s.cyl(a+Y*.183f,b+Y*.183f,.063f,fin,8);
        }
        V q=at(u,1);
        s.box(q+Y*.137f,{.153f,.312f,.299f},lime);
        s.box(q+Y*.305f,{.194f,.066f,.331f},patina);
        s.cyl(q+Y*.342f-Z*.174f,q+Y*.342f+Z*.176f,.085f,fin,9);
        V drip=at(u,0)+Y*.085f+Z*.011f;
        s.box(drip,{.147f,.287f,.192f},lime);
        s.box(drip+Y*.112f,{.194f,.057f,.231f},edge);
        s.box(drip-Y*.119f,{.16f,.053f,.224f},patina);
        if(home){
            V foot(u-j*.103f,3.444f,.565f);
            s.line(foot,foot+V(0,.149f,.253f),.036f,mahogany);
            s.line(foot-Y*.071f,foot+Z*.28f,.027f,patina);
            s.ell(foot+Z*.283f,{.044f,.051f,.044f},brass,10);
            // Small, recognisable saddle at the apex of the dividing walls.
            s.beam(q+Y*.19f+Z*.086f,q+Y*.428f-Z*.029f,.087f,.19f,edge,X);
        }
    }
    if(home){
        V a(x,sill-.021f,z+.043f);
        s.cyl(a-X*2.666f,a+X*2.666f,.044f,patina,10);
        for(int i=-3;i<=3;i++)s.cyl(a+X*(.81f*i),a+X*(.81f*i+.043f),.052f,iron,9);
        // The same run-off pipe turns through the eave in both views.
        V o(2.596f,.156f,.59f),b=o+Y*(sill-.326f);
        s.cyl(o,b,.046f,patina,11);
        s.cable(b,b+V(0,.21f,0),a+X*2.6f,.045f,patina,8,10);
        for(float y:{.261f,1.798f,3.036f})s.cyl(o+Y*y,o+Y*(y+.053f),.054f,iron,12);
        if(present){
            // Lead soakers turn up over the party wall. The little angle
            // can still be seen where a wet strip was let into the roof.
            for(int j:{-1,1}){
                float u=j*2.554f;
                for(int k=0;k<8;k++){
                    V a=at(u,k/8.f)+norm*.087f,d=at(u,(k+1)/8.f)+norm*.088f;
                    M metal(V(.081f,.108f,.106f)*(.68f+.36f*hsh(k,j)),METAL);
                    s.beam(a,d,.013f,.212f,metal,X);
                    s.beam(a+X*(j*.078f)+norm*.092f,d+X*(j*.078f)+norm*.092f,.193f,.024f,metal,X);
                    s.beam(a+norm*.008f-X*(j*.032f),a+norm*.008f-X*(j*.032f)+(d-a)*.119f,.024f,.19f,lead,X);
                }
            }
            V bottom=at(-1.924f,.034f)+norm*.098f, upper=at(-1.924f,.448f)+norm*.112f;
            s.beam(bottom,upper,.013f,.321f,M(V(.097f,.124f,.126f),METAL),X);
            for(int j:{-1,1})s.line(bottom+X*(.132f*j),upper+X*(.132f*j),.009f,lead,7);
            for(int i=0;i<15;i++){
                float x=-2.62f+hsh(i,182)*5.197f;
                float birth=seconds*1.927f+.891f*hsh(i,28);
                float age=.489f*fract(birth);
                float y=sill-.058f-4.905f*age*age;
                V p(x,y,z+.049f);
                if(hsh(i,853,int(birth))>.49f)s.ell(p,{.0031f,.004f+.023f*age,.0031f},M(V(.189f,.344f,.369f),GLOW),5);
            }
        }
    }
}
void grove(Set&s,V base,float r,int seed){
    Rnd R(seed);
    for(int j=0;j<15;j++){
        V top=base+V(R(-1.f,1.f),R(-.621f,.82f),R(-.81f,.72f))*r;
        float u=R(.281f,.603f)*r;
        V tip=top-Y*.21f;
        s.cyl(base-Y*(r+.991f),tip,.057f,ebony,5,.015f);
        for(int k=0;k<302;k++){
            V b=top+V(R(-1.f,1.f),R(-1.f,1.f),R(-1.f,1.f))*u;
            if(len(b-top)>u)continue;
            float wind=sinf(seconds*1.729f+b.x*1.08f+b.y*.56f)*.034f;
            V p=b+V(wind,wind*.26f,-wind*.293f);
            float ang=R(-PI,PI),length=R(.078f,.184f);
            V d=unit(V(cosf(ang),R(-1,1),sinf(ang)))*length;
            V k0=unit(cross(d,Y))*(length*.41f);
            V pigment=mix(V(.018f,.039f,.011f),V(.206f,.24f,.054f),R());
            V l=p+Y*(.213f*length);
            s.tri(p-d,p+k0,l,M(pigment,OVERHEAD));
            s.tri(p+k0,p+d,l,M(pigment*.883f,OVERHEAD));
            s.tri(p+d,p-k0,l,M(pigment*.739f,OVERHEAD));
            s.tri(p-k0,p-d,l,M(pigment*.916f,OVERHEAD));
        }
    }
}
void outskirts(Set&s){
    for(int j:{-1,1}){
        float x=j*8.351f;
        M wall(V(.397f,.352f,.24f),RENDER);
        s.box({x,1.626f,-.319f},{4.47f,3.34f,.934f},wall);
        s.box({x,1.26f,.196f},{3.91f,2.521f,.157f},M(V(.116f,.106f,.062f),WOOD));
        for(int k=0;k<11;k++)s.box({x+(k-5)*.338f,1.263f,.298f},{.029f,2.532f,.051f},teak);
        for(int i:{-1,1}){
            s.box({x+i*2.087f,1.631f,.31f},{.283f,3.262f,.403f},wall);
            s.box({x+i*2.087f,.194f,.351f},{.304f,.386f,.431f},concrete);
        }
        s.box({x,2.838f,.282f},{3.834f,.54f,.19f},ebony);
        s.box({x,3.203f,.538f},{4.38f,.068f,.47f},mahogany);
        for(int k=-2;k<3;k++)s.line({x+k*.821f,2.418f,.412f},{x+k*.821f,3.306f,.62f},.018f,iron);
        s.box({x,2.238f,.399f},{3.97f,.451f,.142f},M(V(.171f,.203f,.131f),BLIND));
        for(int i=0;i<43;i++){
            float v=2.008f+.0108f*i;
            s.box({x,v,.486f},{3.98f,.0083f,.011f},M(V(.312f,.234f,.08f),WOOD));
        }
        for(int i:{-1,1}){
            V a(x+i*1.647f,2.923f,.731f);
            s.line(a,a-Y*.329f,.006f,wire);
            V q=a-Y*.52f;
            s.ell(q,{.126f,.185f,.126f},M(V(.519f,.054f,.017f),FABRIC),12);
            for(float h:{-.138f,.14f})s.cyl(q+Y*h,q+Y*(h+.043f),.083f,bronze,9);
            s.line(q-Y*.161f,q-Y*.301f,.011f,mahogany);
        }
        pot(s,{x-j*1.682f,0,.717f},.62f,53+j,true);
        s.box({j*6.104f,1.727f,.118f},{.281f,3.511f,.734f},wall);
        s.box({j*6.103f,.185f,.138f},{.309f,.369f,.776f},concrete);
        s.box({j*13.6f,1.931f,-.747f},{6.232f,4.008f,1.851f},M(V(.275f,.237f,.181f),RENDER));
        s.box({j*13.6f,2.86f,.279f},{6.23f,.672f,.832f},mahogany);
        for(int i=0;i<5;i++){
            V a(j*(11.24f+i*.99f),1.204f,.42f);
            s.box(a,{.923f,2.361f,.44f},ebony);
            s.box(a+Z*.241f,{.861f,2.09f,.07f},M(V(.036f,.17f,.099f),RIB));
        }
    }
    roof(s,-16.51f,-10.531f,3.902f,1.746f,3.23f,84);
    roof(s,-10.531f,-6.142f,3.371f,1.56f,3.013f,76);
    roof(s,-6.142f,-2.69f,3.479f,1.411f,2.893f,26);
    roof(s,2.691f,6.119f,3.466f,1.388f,2.96f,64);
    roof(s,6.119f,10.471f,3.387f,1.771f,2.876f,674);
    grove(s,{-10.f,5.47f,-4.17f},1.483f,618);
    grove(s,{5.9f,4.85f,-3.538f},1.39f,172);
    grove(s,{-4.533f,4.631f,-3.87f},1.026f,816);
    // A staggered pair of timber posts, porcelain cups, and a light service
    // spur to the watchmaker. None of the strands change when the head turns.
    V p(-5.689f,0,1.562f),c=p+Y*6.537f-X*.076f;
    s.cyl(p,c,.103f,M(V(.167f,.087f,.036f),WOOD),13,.068f);
    for(float y:{.13f,.24f,.813f,1.46f,3.44f,4.91f,5.196f,5.41f})s.cyl(p+Y*y-X*(y*.011f),p+Y*(y+.045f)-X*(y*.011f),.114f-y*.005f,iron,11);
    for(int k=0;k<2;k++){
        V a=c-Y*(.176f+k*.539f)+Z*.066f;
        s.box(a,{1.071f,.083f,.074f},ebony);
        for(int j:{-1,1}){
            V r=a+X*(j*.423f);
            s.line(a-Y*.361f,r,.014f,iron);
            s.cyl(r,r+Y*.144f,.013f,iron);
            V b=r+Y*.103f;
            s.cyl(b,b+Y*.102f,.033f,enamel,10);
            for(int m=0;m<3;m++)s.cyl(b+Y*(m*.032f),b+Y*(.018f+m*.032f),.047f,enamel,9,.035f);
            b+=Y*.061f;
            for(int i:{-1,1}){
                V d0=b+V(i*15.87f,-.68f-.178f*k,i*1.07f+j*.421f);
                cablebow(s,b,d0,.718f+.248f*k+.069f*j,.0112f+.0014f*k,wire);
            }
        }
    }
    cablebow(s,c-Y*1.484f,{2.606f,3.807f,.95f},.62f,.007f,wire);
    cablebow(s,c-Y*1.584f,{-2.654f,3.683f,.931f},.335f,.009f,wire);
}
M finMetal(V c){return M(c,RAINSCREEN);}
void block(Set&s,V front,float w,float ht,float depth,float az,int id,int kind,V blue,float base=0){
    V u=rot(X,Y,az),n=rot(Z,Y,az);
    V p=front+Y*(base+.5f*ht)-n*(depth*.5f);
    M glass(blue,CURTAINWALL,id,kind);
    M rib=finMetal(blue*(kind==2?.644f:1.214f));
    s.box(p,u*w,Y*ht,n*depth,glass);
    for(int j:{-1,1}){
        V a=front+u*(j*(w*.5f-.079f))+Y*base;
        s.box(a+Y*(ht*.5f),u*.197f,Y*ht,n*.237f,rib);
    }
    int strips=max(4,int(w/(kind==2?4.52f:3.88f)));
    for(int i=1;i<strips;i++){
        V a=front+u*(w*(float(i)/strips-.5f))+Y*base;
        s.box(a+Y*(ht*.5f),u*(kind==2?.326f:.091f),Y*ht,n*(kind==2?.34f:.149f),rib);
        if(kind==2){
            s.cyl(a+n*.235f,a+n*.235f+Y*ht,.079f,finMetal(V(.122f,.144f,.142f)),7);
        }
    }
    float step=kind==2?2.867f:3.431f+.336f*hsh(id,5);
    for(float h=3.548f;h<base+ht;h+=step){
        if(h<base)continue;
        V a=front+Y*h;
        s.box(a+Y*.067f,u*(w+.108f),Y*.139f,n*(kind==2?.83f:.274f),rib);
        if(kind==2){
            for(int i=0;i<strips;i++){
                if(hsh(i,id,int(h))>.692f)continue;
                V q=a+u*(w*((i+.5f)/strips-.5f));
                s.box(q+Y*.712f+n*.532f,u*.892f,Y*.563f,n*.81f,finMetal(V(.086f,.127f,.139f)));
                s.box(q+Y*.712f+n*.942f,u*.778f,Y*.394f,n*.014f,M(V(.019f,.026f,.031f),RAINSCREEN));
            }
        }
    }
    V top=p+Y*(ht*.5f);
    s.box(top+Y*.312f,u*(w+.22f),Y*.69f,n*(depth+.17f),rib);
    s.box(top+Y*1.48f,u*(w*.536f),Y*3.257f,n*(depth*.433f),rib);
    for(int i=0;i<4;i++){
        V q=top+u*(w*(hsh(i,id)-.5f)*.42f)+Y*2.173f;
        s.cyl(q,q+Y*(2.791f+2.778f*hsh(id,i,731)),.081f,rib,5);
    }
}
void city(Set&s){
    // Placements leave an unbroken view of the tiled ridge, surrounded by
    // residential slabs, a set-back glass corner, and a hazy vertical slot.
    block(s,{-57.1f,0,-106.f},16.1f,76.5f,20,.172f,58,2,{.054f,.086f,.083f});
    block(s,{-39.26f,0,-125.f},18.96f,64.8f,14,.117f,73,1,{.034f,.063f,.081f});
    block(s,{-21.91f,0,-118.3f},14.51f,89.15f,18,-.294f,829,2,{.047f,.069f,.076f});
    block(s,{-3.f,0,-134.1f},17.4f,71.96f,15,.035f,47,1,{.077f,.091f,.112f});
    block(s,{-34.84f,0,-60.8f},14.19f,67.9f,11.87f,-.21f,23,1,{.061f,.103f,.13f});
    block(s,{-11.39f,0,-70.6f},10.23f,36.5f,9.91f,.19f,115,2,{.069f,.071f,.083f});
    block(s,{3.15f,0,-49.6f},13.88f,51.1f,14.3f,.387f,143,0,{.043f,.071f,.079f});
    block(s,{-25.31f,0,-36.1f},14.79f,39.7f,14.3f,-.145f,12,0,{.029f,.076f,.099f});
    block(s,{6.18f,0,-8.58f},7.26f,37.42f,8,.14f,240,2,{.049f,.081f,.088f},3.3f);
    // A retained ground lease between new podiums. The facades step back
    // clear of the ridge, so that the small building keeps its silhouette.
    M frame=finMetal(V(.082f,.141f,.153f)),alloy=finMetal(V(.147f,.192f,.214f));
    for(int j:{-1,1}){
        float left=j<0?-17.87f:2.749f, right=j<0?-2.749f:15.3f;
        float mid=(right+left)*.5f,w=right-left;
        float offset=j<0?-.099f:-.498f;
        M post=finMetal(j<0?V(.083f,.112f,.116f):V(.107f,.121f,.115f));
        s.box({mid,3.404f,-.327f},{w,.274f,2.273f},frame);
        s.box({mid,3.527f,.611f},{w,.11f,.43f},post);
        s.box({j*2.938f,3.946f,-2.118f},{.368f,1.08f,4.85f},post);
        s.box({j*3.052f,4.729f,-2.408f},{.221f,3.321f,4.519f},alloy);
        s.box({j*2.762f,4.365f,.36f},{.091f,1.58f,.186f},post);
        for(int i=0;i<4;i++){
            V a(j*2.767f,3.792f+i*.391f,.452f);
            s.cyl(a,a+Z*.011f,.019f,lead,8);
        }
        block(s,{mid,0,offset},w,9.268f,3.37f,0,246+j,j<0?1:2,
              j<0?V(.043f,.103f,.123f):V(.065f,.109f,.108f),3.469f);
        // The return of the slab, the soffit and a spandrel cross the
        // lit bays. They stop where the watchmaker's roof begins.
        if(j<0){
            s.box({mid,5.912f,offset+.178f},{w,.379f,.427f},post);
            s.box({mid,5.768f,offset+.348f},{w,.069f,.417f},frame);
            s.box({mid,6.144f,offset+.299f},{w,.067f,.231f},alloy);
            for(int k=0;k<11;k++){
                float x=right-1.289f*(k+.5f);
                M stone=finMetal(V(.087f,.139f,.152f)*(.526f+.373f*hsh(15,k)));
                s.box({x,5.93f,offset+.408f},{1.274f,.281f,.048f},stone);
                if((k%4)==2)
                    s.box({x,5.723f,offset+.442f},{.763f,.021f,.072f},M(V(.161f,.219f,.21f),GLOW));
            }
        }else{
            s.box({mid,5.526f,offset+.307f},{w,.252f,.73f},post);
            s.box({mid,5.643f,offset+.69f},{w,.048f,.13f},frame);
            for(int k=0;k<9;k++){
                float x=left+.191f+1.413f*k;
                s.box({x,6.434f,offset+.66f},{.134f,2.243f,.132f},post);
                s.box({x+.69f,6.068f,offset+.549f},{1.326f,.751f,.036f},M(V(.049f,.118f,.113f),PANE));
                s.box({x+.69f,6.471f,offset+.689f},{1.382f,.054f,.084f},steel);
            }
        }
        int count=int(w/1.157f);
        for(int k=0;k<=count;k++){
            float x=left+(right-left)*(float(k)/count);
            V p(x,6.413f,offset);
            if(j<0||k%3==0){
                s.box(p+Z*.129f,{.081f,5.729f,.363f},post);
                s.box(p+Z*.317f,{.027f,5.714f,.039f},alloy);
                s.box(p+V(0,-2.136f,.27f),{.205f,.213f,.15f},frame);
            }
            if(k%3==1&&k+1<count){
                V pos(x+.29f,4.215f,offset+.47f);
                s.box(pos,{1.214f,.954f,.348f},post);
                s.box(pos+Z*.183f,{1.117f,.846f,.021f},iron);
                for(int i=0;i<16;i++)s.box(pos+Z*.232f+Y*((i-7.5f)*.048f),{1.08f,.029f,.084f},alloy);
            }
        }
        float farLeft=j>0?5.899f:-17.87f,farRight=j>0?15.306f:-6.024f;
        float centre=.5f*(farLeft+farRight);
        s.box({centre,1.662f,-.128f},{farRight-farLeft,3.43f,.513f},frame);
        for(float k=farLeft+.178f;k<farRight;k+=1.153f){
            V pub(k,1.389f,.218f);
            s.box(pub,{1.108f,2.749f,.162f},M(V(.046f,.081f,.089f),PANE));
            s.box(pub+X*.524f+Z*.054f,{.062f,2.864f,.17f},finMetal(V(.169f,.21f,.219f)));
            s.box(pub+Y*1.431f,{1.137f,.238f,.493f},post);
            s.box(pub+Y*1.321f+Z*.13f,{1.114f,.018f,.088f},M(V(.322f,.452f,.489f),GLOW));
            pane(pub+Z*.092f,1.073f,2.724f,.459f,1);
        }
        s.box({j*6.134f,1.703f,.238f},{.416f,3.423f,.664f},post);
    }
    V p(-6.161f,0.f,1.73f);
    for(int k=0;k<6;k++){
        V q=p-X*(.901f*k);
        s.cyl(q,q+Y*.921f,.036f,steel,9);
        for(float h:{.182f,.803f,.91f})s.cyl(q+Y*h,q+Y*h-X*.901f,.021f,steel,7);
    }
    for(float x:{-8.601f,-6.454f,5.798f}){
        V a(x,0,.534f);
        s.box(a+Y*.159f,{.769f,.318f,.732f},finMetal(V(.113f,.109f,.086f)));
        pot(s,a+Y*.319f,.561f,188+int(x*5),false);
    }
}
void build(Set&s){
    roof(s,-2.69f,2.691f,3.651f,1.872f,2.936f,0);
    if(present)city(s);else outskirts(s);
}
Lens camera(int w,int h,float drift){
    float move=ss(-.21f,1.23f,beat);
    V p(3.083f-.24f*move,1.532f+.014f*move,10.2f-.6f*move);
    V target(.236f+.081f*move,1.363f+.021f*move,-.15f);
    // Come back from the watch on a wider lens. No change of angle at
    // the green light. The two views move on one continuous camera path.
    float zoom=1.030f;
    if(!insert){
        float first=ss(-.08f,.50f,beat);
        zoom=.899f+.070f*first;
        target.y=1.751f-.219f*first;
        if(beat>.442f){
            float open=ss(.395f,.695f,beat), settle=ss(.73f,.975f,beat);
            zoom=.625f-.032f*open+.070f*settle;
            target.y=2.71f+.122f*open-1.239f*settle;
            target.x+=.107f-.079f*settle;
        }
    }
    if(insert){p={-.536f-.119f*move,.916f-.037f*move,.716f-.083f*move};target={-.792f+.067f*move,.836f+.015f*move,-.022f};zoom=1.393f+.047f*move;}
    p+=X*(.134f*drift);
    target+=V(.584f,-.079f,-.036f)*drift;
    V f=unit(target-p),u=unit(cross(f,Y)),v=cross(u,f);
    return Lens(p,u,v,f,w,h,w*zoom);
}
} // namespace Terrace

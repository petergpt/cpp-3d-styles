// Joint centres are in metres. The grip follows the lifting rail through two
// short pushes. The cloth pattern stays attached to each ring of the torso.
float rollheight(){
    float t=seconds;
    float z=ss(.52f,2.12f,t)*.497f+.314f*ss(2.27f,3.48f,t);
    z+=.012f*ss(.8f,1.73f,t)*ss(2.28f,1.88f,t);
    z+=.011f*sinf(16*t)*ss(2.5f,3.2f,t)*ss(3.9f,3.45f,t);
    return 1.38f+z;
}
// Keep contact, shoe pitch and the cast shadow on the same pair of feet.
// The rear foot takes up the weight first and leads into the shop.
struct ShoePose{
    V ankle,sole,right,up,forward;
    float lift,pitch,swing;
};
ShoePose soles[2];
ShoePose fatherFoot(int j,float t,float reach){
    float gait=ss(j<0?5.39f:6.16f,j<0?6.17f:6.93f,t);
    float swing=sinf(PI*gait);
    float pitch=reach*(j<0?.224f:.113f)+.305f*ss(.0f,.19f,gait)
               -.45f*ss(.28f,.77f,gait)+.145f*ss(.77f,1.f,gait);
    float lift=.059f*sq(swing)+.012f*swing;
    float yaw=-j*.119f+gait*(j<0?-.14f:-.083f);
    V ahead=rot(-Z,Y,yaw),right=cross(ahead,Y);
    V forward=ahead*cosf(pitch)-Y*sinf(pitch),up=Y*cosf(pitch)+ahead*sinf(pitch);
    float floor=.068f-.005f*ss(.63f,.97f,gait);
    // Pivot the foot about the planted toe or heel, including at full reach.
    V sole=V(.768f+(.143f-.034f*gait)*j+j*.016f*swing,floor+.012f+lift,
             .54f-.087f*j-(j<0?.629f:.391f)*gait)+ahead*.046f;
    sole+=Y*(.124f*abs(sinf(pitch)))+ahead*(.12f*(1.f-cosf(pitch)));
    return {sole-forward*.047f+up*.065f,sole,right,up,forward,lift,pitch,swing};
}
// Solve in the plane of the limb, with a separate bend direction for knee
// and elbow. The end point is dictated by the floor or the bottom rail.
V jointCentre(V a,V b,V pole,float upper,float lower){
    float length=max(.001f,len(b-a));
    V dir=(b-a)/length,perp=unit(pole-dir*dot(pole,dir));
    float along=(sq(upper)-sq(lower)+sq(length))/(2*length);
    return a+dir*along+perp*sqrtf(max(.00016f,sq(upper)-sq(along)));
}
void father(Set&s){
    float t=seconds;
    float up=ss(.53f,2.05f,t),reach=ss(2.33f,3.47f,t)-ss(3.88f,4.68f,t);
    float load=ss(.07f,.48f,t)-ss(.51f,1.17f,t);
    float catchRail=ss(1.92f,2.25f,t)-ss(2.32f,2.79f,t);
    float release=ss(3.76f,4.46f,t)-ss(4.56f,5.1f,t);
    soles[0]=fatherFoot(-1,t,reach);soles[1]=fatherFoot(1,t,reach);
    float stride=soles[0].swing-soles[1].swing;
    float go=.58f*ss(5.37f,6.34f,t)+.42f*ss(6.f,6.99f,t);
    float back=ss(6.5f,8.2f,t),settle=ss(3.71f,5.02f,t);
    float loadFoot=.067f*ss(5.09f,5.65f,t)-.125f*ss(5.87f,6.38f,t)+.063f*ss(6.57f,7.07f,t);
    float lean=.203f*(1-up)+.063f+.047f*go+.012f*sinf(t*2.67f)
              +.078f*load+.054f*catchRail+.048f*reach+.051f*release+.043f*sq(stride);
    float shift=-.032f+.039f*up-.022f*settle+.027f*go+.011f*sinf(.99f*t)
               -.031f*load+.027f*catchRail+.021f*reach+loadFoot;
    float twist=-.034f+.032f*sinf(t*1.78f)-.224f*go-.20f*back
               -.068f*load+.061f*catchRail-.084f*release+.102f*stride;
    V U=rot(X,Y,twist),fr=rot(-Z,Y,twist),u=unit(Y*cosf(lean)+fr*sinf(lean)),F=unit(fr*cosf(lean)-Y*sinf(lean));
    float y0=.067f;
    V base(.771f,y0,.539f-.506f*go-.067f*reach+.025f*load+.017f*catchRail);
    float doubleSupport=ss(5.84f,6.16f,t)-ss(6.16f,6.55f,t);
    V hip=base+X*shift+Y*(.906f-.057f*(1-up)+.034f*reach-.025f*load
                         -.027f*catchRail-.018f*release-.018f*doubleSupport+.006f*sq(stride)
                         +.006f*go+.003f*sinf(2.12f*t));
    V pelvis=rot(U,Y,-.19f*stride-.38f*twist);
    V chest=hip+u*(.484f+.021f*reach+.004f*cosf(2.21f*t));
    V neck=chest+u*.086f;
    M shirt{V(.495,.526,.474),FABRIC,hip.x,hip.y},pants{V(.052,.059,.058),FABRIC},heel{V(.042,.027,.018),BLK};
    M skin{V(.485,.215,.102),FLESH},hair{V(.024,.017,.014),HAIR};
    auto tube=[&](V a,V b,float r,float R,M m,int seed,float rumple,float depth){
        V dir=unit(b-a),l=unit(U-dir*dot(dir,U)+.094f*cross(dir,U)),v=cross(dir,l);
        s.grid([=](float h,float j){
            float i=h*PI*2;
            float q=mix(r,R,j)*(1+.112f*sinf(PI*j)*(.54f+.76f*(1-j)));
            float w=1+.015f*sinf(7*i+j*3+seed)+rumple*(.039f*sinf(8*i+j*4+cosf(i*3))+.043f*sinf(j*27+cosf(i)*4+seed)+.054f*sinf(j*42+2*i)*ss(.48f,.93f,j));
            return mix(a,b,j)+(l*cosf(i)+v*sinf(i)*depth)*q*w;
        },16,16,m);
    };
    auto seat=[&](float a,float h){
        float phase=PI*2*a,c=cosf(phase),q=sinf(phase);
        float join=ss(.381f,.006f,abs(c));
        float z=.111f+.019f*sinf(h*PI)-.021f*join*(1-h);
        float width=.164f+.012f*sinf(h*PI);
        float crease=.0021f*sinf(phase*12+2*h)+.0015f*cosf(phase*6-14*h);
        return hip+pelvis*((width+crease)*c)+F*((z+crease)*q)
              +Y*(mix(-.139f+.039f*join,.026f,h)+.009f*c*stride);
    };
    s.grid(seat,48,16,pants);
    for(int j:{-1,1}){
        const auto& boot=soles[j>0];
        V ankle=boot.ankle,h=hip+pelvis*(j*.083f)+Y*(.004f+.009f*j*stride);
        V knee=jointCentre(h,ankle,fr+U*(j*(.141f+.08f*load)),.434f,.418f);
        V shin=unit(ankle-knee),thigh=unit(knee-h);
        tube(h-thigh*.016f,knee+thigh*.014f,.092f,.069f,pants,j,.51f,1.16f);
        s.oval(knee,U*.073f,Y*.079f,F*.08f,pants,16);
        tube(knee-shin*.022f,ankle+shin*.008f,.071f,.061f,pants,j+23,.74f,1.064f);
        tube(ankle-shin*.032f,ankle+shin*.008f,.066f,.067f,M(pants.c*.78f,FABRIC),j+17,.47f,1.02f);
        V q=boot.sole,R=boot.right,A=boot.up,D=boot.forward;
        s.oval(q,R*.056f,A*.012f,D*.143f,tar,20);
        s.box(q-D*.088f,R*.085f,A*.021f,D*.064f,tar);
        s.oval(q+A*.032f+D*.024f,R*.054f,A*.037f,D*.113f,heel,20);
        s.oval(q+A*.043f-D*.064f,R*.049f,A*.052f,D*.068f,heel,18);
        // The shoe throat and heel seam stay attached as the heel rises.
        s.cable(q+A*.042f-D*.107f-R*.038f,q+A*.051f-D*.15f,
                q+A*.042f-D*.107f+R*.038f,.0025f,M(V(.118,.071,.034),BLK),8);
    }
    s.oval(hip+Y*.026f,U*.156f,Y*.039f,F*.114f,heel,20);
    for(int j : {-1,1}){
        float f=.75f+j*.077f;
        V q=seat(f,.99f)-F*.005f;
        s.box(q,U*.017f,Y*.052f,F*.008f,pants);
        s.grid([&](float d,float k){return seat(f+.119f*(d-.5f),.615f+.05f*k-.041f*j*d)-F*.002f;},10,2,M(pants.c*.48f,FABRIC));
        s.grid([&](float d,float k){return seat(f+.119f*(d-.5f),.563f+.052f*k-.041f*j*d)-F*.0025f;},10,2,M(pants.c*1.19f,FABRIC));
    }
    auto dropArm=[&](int j){return ss(j<0?3.54f:3.86f,j<0?4.72f:5.23f,t);};
    float raised=ss(1.1f,2.13f,t);
    float lft=raised*(1-dropArm(-1)),rgt=raised*(1-dropArm(1));
    auto cloth=[&](float a,float j){
        float d=a*2*PI;
        float tension=mix(lft,rgt,.5f+.5f*cosf(d));
        float w=.151f+.036f*ss(.0f,.18f,j)-.015f*sinf(j*PI)+.035f*ss(.36f,.825f,j)-.126f*ss(.814f,1.f,j);
        float b=.111f+.019f*ss(.022f,.146f,j)-.021f*sinf(j*PI)+.031f*ss(.32f,.69f,j)-.068f*ss(.732f,1.0f,j);
        float f=.026f*sinf(d*11+4*j)+.031f*sinf(13*d-j*3+sinf(j*5))+.023f*cosf(d*8-4*j);
        f+=.048f*sinf(j*27+cosf(d*3.0f)*3.6f+j*1.1f+1.039f*tension)*ss(.72f,.08f,j);
        f+=.043f*sinf(j*48+cosf(d)*8)*ss(.31f,.11f,j);
        f+=.014f*sinf(21*d+2*j+sin(j*6))+.018f*cosf(28*j+d*8+sinf(d*3)*3);
        float pleat=abs(cosf(d))-.57f*j;
        f+=(.023f+.031f*tension)*cosf(18.f*pleat-2.f*tension)*ss(.93f,.67f,j)*ss(.07f,.38f,j);
        f+=.067f*ss(.44f,.75f,j)*ss(.935f,.785f,j)*ss(-.46f,-.71f,sinf(d))*(.41f+.59f*tension);
        V q=mix(hip+u*.037f,neck-u*.007f,j);
        q+=Y*((.038f*tension+.023f*reach)*sq(cosf(d))*ss(.3f,.89f,j)
             +.008f*sinf(5*d+1.f)*(1-j)+.011f*stride*cosf(d)*j);
        return q+(U*(w*cosf(d))+F*(b*sinf(d)))*(1+f);
    };
    s.grid(cloth,64,42,shirt);
    auto yoke=[&](float a){return .742f+.054f*sq(cosf(a*PI*2));};
    s.grid([&](float a,float d){a=.5f+.5f*a;return cloth(a,yoke(a)+.012f*d)-F*.0017f;},42,2,M(shirt.c*.697f,FABRIC));
    s.grid([&](float a,float d){a=.5f+.5f*a;return cloth(a,yoke(a)+.012f+.005f*d)-F*.0019f;},42,2,M(shirt.c*1.047f,FABRIC));
    for(float a:{.714f,.786f})
        s.grid([&](float k,float d){return cloth(a+.003f*k,.17f+.573f*d)-F*(.0038f*d);},3,26,M(shirt.c*.766f,FABRIC));
    float hangle=twist-.122f+.077f*sinf(t*1.69f)-.508f*back-.092f*catchRail+.088f*release;
    float tilt=.206f*(1-up)-.187f*raised*(1-settle)-.18f*reach+.143f*settle-.13f*back+.061f*release;
    V ear=rot(X,Y,hangle),face=rot(-Z,Y,hangle)*cosf(tilt)-Y*sinf(tilt),top=unit(cross(ear,face));
    V head=neck+u*.111f+F*.040f;
    tube(neck-u*.081f,head-Y*.033f,.066f,.057f,skin,0,0,1.1f);
    s.oval(neck-u*.042f,U*.091f,u*.049f,F*.087f,shirt,22);
    s.grid([&](float a,float j){
        float d=2*PI*a;
        return neck-u*.022f+(U*cosf(d)+F*sinf(d))*(.077f+.026f*j)-u*(.059f*j)+F*.002f;
    },32,4,shirt);
    s.oval(head,ear*.083f,top*.117f,face*.096f,skin,24);
    s.oval(head+face*.03f-top*.061f,ear*.066f,top*.065f,face*.065f,skin,18);
    auto scalp=[&](float a,float j){
        float x=2*PI*a;
        float h0=-.756f+.543f*ss(-.82f,.05f,sinf(x))+.73f*ss(-.2f,.85f,sinf(x));
        float b=mix(h0+.035f*sinf(27*x),PI*.5f,j);
        float r=cosf(b)*(1+.01f*sinf(23*x+3*b)+.017f*cosf(b*7+5*x));
        return head+ear*(.089f*r*cosf(x)+.009f*sq(j))+top*(.124f*sinf(b)+.007f)+face*(.105f*r*sinf(x)-.007f);
    };
    s.grid(scalp,57,24,hair);
    Rnd fleck(11230);
    for(int h=0;h<196;h++){
        float a=fleck(.45f,1.11f),start=fleck(.019f,.724f),end=max(fleck(-.047f,.011f),start-fleck(.09f,.33f));
        V p=scalp(a,start);
        M m(mix(hair.c,V(.16,.129,.093),.081f*fleck()+.72f*quad(fleck())*ss(.197f,.048f,start)),HAIR);
        for(int k=1;k<=4;k++){
            float d=k*.25f;
            V q=scalp(a-.025f*sinf(d*1.97f+.283f),mix(start,end,d));
            q+=unit(q-head)*(.0013f+.0016f*sinf(d*PI));
            s.line(p,q,.00067f,m,4);p=q;
        }
    }
    for(int j:{-1,1}){
        V pinna=head+ear*(j*.082f)-top*.018f-face*.003f;
        s.oval(pinna,ear*.014f,top*.03f,face*.019f,skin,15);
        s.oval(pinna+ear*(j*.009f),ear*.006f,top*.022f,face*.011f,M(skin.c*.71f,FLESH),12);
        float rest=dropArm(j),strain=(j<0?lft:rgt);
        V a=chest+U*(j*.169f)+u*(.036f*strain+.018f*reach-.007f*j+.009f*stride*j-.013f);
        a+=F*(.009f+.026f*strain+.012f*load+.017f*stride*j);
        V grab=V(.751f+j*.273f,rollheight()-.078f,.289f);
        V free=a+U*(j*(.063f+.013f*settle))+fr*(.053f+j*.129f*stride) -Y*(.565f-.031f*sq(stride));
        float arc=sinf(rest*PI);
        V wrist=mix(grab,free,rest)+(U*(j*.242f)+fr*.086f)*arc;
        wrist+=Z*(.041f*ss(.0f,.09f,rest)*ss(.42f,.14f,rest));
        V delta=wrist-a;
        // A final few millimetres come from the shoulder blade as he stretches.
        a+=unit(delta)*max(0.f,len(delta)-.596f);
        // As the elbow folds, it comes in beside the ribs. Leaving the pole
        // behind the forearm here would point the entire hand down the lens.
        float swingDown=ss(.28f,.74f,rest)*ss(1.f,.807f,rest);
        V pole=U*(j*(.59f-1.22f*swingDown))-fr*(.74f-.47f*arc)-Y*(1.06f-.49f*swingDown);
        V elbow=jointCentre(a,wrist,pole,.316f,.284f);
        V e1=unit(elbow-a),e2=unit(wrist-elbow);
        s.oval(a,U*.08f,u*.069f,F*.085f,shirt,20);
        tube(a,elbow,.062f,.043f,skin,0,0,1.03f);
        s.ell(elbow,{.045f,.05f,.046f},skin,14);
        tube(elbow,wrist,.046f,.029f,skin,0,.04f,1.016f);
        V cuff=mix(a,elbow,.709f+.019f*j);
        tube(a-e1*.029f,cuff,.079f,.067f,shirt,6+j,.845f,1.04f);
        tube(cuff-e1*.037f,cuff+e1*.003f,.074f,.073f,M(shirt.c*.855f,FABRIC),13,.32f,1.07f);
        tube(cuff-e1*.006f,cuff+e1*.001f,.075f,.074f,M(shirt.c*1.05f,FABRIC),13,.31f,1.07f);
        // Grip under the rolled lip, thumb outside. Open on release, with
        // a softer curl when the wrist swings down beside the thigh.
        float off=ss(.0f,.28f,rest);
        V palm=unit(mix(unit(Y*.79f-Z*.62f),unit(e2-Y*(.41f*swingDown)),off));
        V span=unit(mix(X,U*.56f-fr*j*.816f,rest));
        span=unit(span-palm*dot(palm,span));
        V inner=unit(mix(-Z,-U*float(j),off));
        s.oval(wrist+palm*.036f,span*.038f,palm*.05f,unit(cross(palm,span))*.023f,skin,16);
        V thumb=wrist+palm*.026f-span*(j*.027f)-inner*.011f;
        V thumbTip=thumb+unit(mix(Y,palm,off))*.053f-span*(j*.016f);
        s.cyl(thumb,thumbTip,.014f,skin,9,.01f);
        s.ell(thumbTip,{.011,.012,.01},skin,9);
        for(int f=0;f<4;f++){
            float l=(f==3?.85f:f==0?.94f:1.f);
            V q=wrist+palm*.061f+span*(j*(f-1.5f)*.0175f);
            V knuckle=q+unit(mix(unit(Y*.53f-Z),palm+inner*.14f,off))*(.037f*l);
            V tip=knuckle+unit(mix(unit(Y*.19f-Z),palm+inner*.74f,off))*(.024f*l);
            s.cyl(q,knuckle,.0091f,skin,8,.0082f);
            s.cyl(knuckle,tip,.0085f,skin,8,.0066f);
            s.ell(tip,{.0067,.0068,.0073},skin,8);
        }
        if(j<0)s.cyl(wrist-e2*.021f,wrist-e2*.003f,.034f,heel,12);
    }
}

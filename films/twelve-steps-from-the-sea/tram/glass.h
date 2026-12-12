// Fixed deposits on the inside of one sash. Coordinates here are metres in
// the frame of the car. The light that makes any one mark visible is sampled
// from the passing exterior and the virtual image of the cabin, per exposure.
// x = forward scatter, y = rough residue, z = small angular error.
struct Sash {
    static constexpr int w=1664,h=1536;
    RGB film;
    float pitch=seatedView?1.297f:1.367f;
    float sill=seatedView?-.408f:-.548f,head=seatedView?.631f:.716f;
    float sx=w/pitch,sy=h/(head-sill);
    Sash():film(w*h){
        // The cloth clears the centre but leaves arcs of dirty water and
        // narrow unswept margins where it rolled against the rubber seal.
        for(int j=0,k=0;j<h;j++)for(int i=0;i<w;i++,k++){
            float x=(i+.5f)/sx,y=sill+(j+.5f)/sy;
            float edge=min(min(x,pitch-x)-(seatedView?.052f:.036f),min(y-sill,head-y));
            float rock=noise(x*11.2f+4,y*14.9f),stain=noise(x*51.3f,36*y);
            float ripple=noise(94*x+rock,15*y+stain*.21f);
            float salt=ss(.175f,-.016f,edge+.046f*(rock-.5f));
            float rubber=ss(.033f,.002f,edge+.012f*(stain-.5f));
            float v=y+.23f-.05f*x,u=x-.387f;
            float arc=sqrtf(.71f*u*u+v*v)+.003f*rock+.00081f*stain;
            float cloth=ss(.196f,.362f,v)*ss(.145f,.264f,x)*ss(1.229f,.903f,x);
            float sweep=ss(.126f,.058f,abs(arc-.472f))*cloth;
            float edge1=ga((arc-.561f)*119.f)+.72f*ga((arc-.393f)*218.f);
            float rag=noise(arc*413.f+78.4f,x*5.2f),grit=noise(659*arc+4.12f,x*12.9f);
            float drag=(.64f*rag+.36f*grit)*(.21f+rock);
            float wipe=(.27f*edge1+.105f*ss(.52f,.78f,drag))*sweep;
            float wash=noise(6.2f*x+1.13f,4.861f*y)*.65f+.35f*rock;
            float spot=ss(.443f,.81f,wash+.069f*(ripple-.5f));
            float dirty=(.12f+.68f*spot)*(.3f+.64f*stain+.39f*ripple);
            float reach=ss(1,.26f,sq((x-.558f)*1.91f)+sq((y-.019f)*3.66f));
            float soil=dirty*(.146f-.056f*reach-.039f*sweep)
                       +(.194f*salt+.126f*rubber)*(.27f+.68f*rock+.4f*stain);
            film[k]={soil+wipe, .033f*spot*stain+wipe*.93f+.036f*salt*ripple,
                     (ripple-.5f)*(.27f*dirty+.39f*salt)+wipe*(rag-.51f)};
        }
        Rnd g(781244);
        // A palm bracing against a sway leaves uneven, partly dragged pads.
        // Several earlier touches have been crossed by the cleaning cloth.
        auto touch=[&](float cx,float cy,float slope,int count,float strength){
            for(int i=0;i<count;i++){
                float x=cx+i*.0187f+g(-.004f,.003f),y=cy+g(-.022f,.016f);
                float a=slope+g(-.14f,.16f);
                float len=g(.019f,.084f),r=g(.007f,.0112f);
                stroke(x,y,x+a*len,y-len,r,strength*g(.58f,1.19f),g(-.005f,.004f),true);
            }
        };
        touch(.183f,-.031f,.36f,3,.164f);
        touch(.335f,.172f,-.21f,2,.134f);
        touch(.808f,.006f,-.57f,3,.143f);
        touch(1.119f,-.129f,.32f,2,.213f);
        // Fine grazes run in families. Scatter them toward the sill and
        // edges where bags, buckles and the cleaner's ring reach the glass.
        for(int i=0;i<101;i++){
            float x=g(.034f,pitch-.034f),y=g(sill,head);
            if(i%4==0)y=g(sill+.031f,sill+.196f);
            if(i%4==1)x=i%3?g(.021f,.308f):pitch-g(.037f,.254f);
            float a=g(-1.71f,1.68f),length=g(.014f,.111f);
            float c=cosf(a),s=sinf(a),bend=g(-.0036f,.0032f);
            for(int n=1+g.i(3);n--;){
                float offset=n*g(.0013f,.0051f);
                float z=length*g(.45f,1.13f);
                stroke(x-s*offset,y+c*offset,x+z*c-s*offset,y+z*s+c*offset,
                       g(.00054f,.00134f),g(.036f,.14f),bend,false);
            }
        }
        // Partially dried water spots have an irregular mineral rim and a
        // clearer centre. Coalesced spray is concentrated by the gaskets.
        for(int n=0;n<3705;n++){
            float x=g(0,pitch),y=g(sill,head);
            if(n%4==1)x=n%3?g(.033f,.201f):pitch-g(.031f,.185f);
            float r=.00033f+.0037f*sq(sq(g())),a=g(.029f,.125f),ecc=g(.67f,1.42f);
            int ix=int(x*sx),iy=int((y-sill)*sy),box=int(2.2f*r*sx+2);
            for(int j=max(0,iy-box);j<=min(h-1,iy+box);j++)
            for(int i=max(0,ix-box);i<=min(w-1,ix+box);i++){
                float u=((i+.5f)/sx-x)/r,v=((j+.5f)/sy+sill-y)*ecc/r;
                float q=u*u+v*v;if(q>2.34f)continue;
                float f=a*(.37f+.71f*hsh(i,j,367))*(.33f+ga((q-.82f)*3.18f))*ss(2.34f,1,q);
                film[j*w+i]+=V(f,f*.89f,f*u*.37f);
            }
        }
        // Prefilter at the glass, so a thin line neither shimmers nor sticks
        // to a screen pixel as the viewpoint pans and approaches the pane.
        boxblur(film,w,h,seatedView?1:2);
    }
    void stroke(float x,float y,float X,float Y,float r,float a,float bend,bool pad){
        float dx=X-x,dy=Y-y,L=sqrtf(dx*dx+dy*dy),guard=r*1.7f+abs(bend);
        int i0=max(0,int((min(x,X)-guard)*sx)),i1=min(w-1,int((max(x,X)+guard)*sx));
        int j0=max(0,int((min(y,Y)-sill-guard)*sy)),j1=min(h-1,int((max(y,Y)-sill+guard)*sy));
        for(int j=j0;j<=j1;j++)for(int i=i0;i<=i1;i++){
            float u=(i+.5f)/sx-x,v=(j+.5f)/sy+sill-y;
            float f=(u*dx+v*dy)/(L*L),s=sat(f);
            float b=((u*dy-v*dx)/L-bend*4*s*(1-s))/r;
            float e=(f-s)*L/r,q=e*e+b*b;
            if(q>2.2f)continue;
            float k=noise(226*u+37*y,271*v+71*x);
            float opacity=ss(1.89f,.033f,q)*(.19f+.94f*k)*(.94f-.59f*s);
            if(pad){
                float pressure=.69f+.43f*noise(b*7.74f+.49f*s,17*x+s*2.1f);
                opacity*=pressure*(1+.27f*ga((abs(b)-.627f)*7.36f));
            }else opacity*=.24f+.76f*ss(.19f,.62f,k);
            film[j*w+i]+=V(pad?.97f:.51f,pad?.66f:1.52f,b*.52f)*(a*opacity);
        }
    }
    V deposits(float post,float y)const{
        float index=floorf(post/pitch),x=post-pitch*index;
        if(int(index)&1)x=pitch-x;
        return bilerp(film,w,h,x*sx-.5f,(y-sill)*sy-.5f);
    }
};

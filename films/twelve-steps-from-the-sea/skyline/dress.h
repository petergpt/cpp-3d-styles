#pragma once
// Domestic objects behind a narrow pane. Their depth lets the frame bars occlude them in motion.
inline void livedIn(const Wall&w,float x,float y,float z,float width,float H,V light,int seed,int style){
    Stage&g=w.g;RNG r(seed+821);float sign=r.test(.46f)?1:-1;
    float bottom=y-H*.5f,top=y+H*.5f;
    M wood(V(.071,.043,.019),BRICK,seed),shadow(V(.026,.032,.027),CLOTH,seed);
    if(r.test(.79f)){
        float size=width*r(.32f,.74f),xx=x+sign*(width*.421f-size*.5f);
        float ht=r(.11f,.317f);
        w.block(xx,bottom+ht*.5f,z+.042f,size,ht,.084f,wood);
        w.block(xx,bottom+ht+.022f,z+.083f,size+.07f,.044f,.156f,shadow);
        int n=r.i(6)+2;
        for(int j=0;j<n;j++){
            float shift=(j+.5f)/n-.5f;
            float a=xx+size*.84f*shift;
            float hh=r(.06f,.319f);
            V p=w.at(a,bottom+ht+.041f,z+.103f);
            if(j%3==0)g.cyl(p,p+Y*hh,.061f,M(V(.194,.145,.083),PAINT),7,.039f);
            else w.block(a,bottom+ht+.044f+hh*.5f,z+.084f,r(.047f,.113f),hh,.098f,j%2?shadow:wood);
        }
    }
    if(r.test(.51f)){
        float xd=x+sign*width*r(.13f,.31f);
        float hang=r(.23f,.64f);
        V p=w.at(xd,top-hang,z+.118f);
        g.wire(p,p+Y*hang,.017f,wire);
        V warm=mix(light,V(1.87f,.79f,.174f),.67f);
        g.cyl(p,p-Y*.141f,.067f,wood,12,.172f);
        g.ell(p-Y*.148f,V(.087,.047,.087),M(warm,GLOW),8);
        g.light(p-Y*.172f,warm*.198f,.41f,2.21f);
    }
    if(style%3==1){
        float xx=x-width*.253f;
        w.block(xx,y+.083f,z+.024f,width*.24f,H*.31f,.042f,wood);
        w.panel(xx,y+.087f,z+.05f,width*.205f,H*.251f,M(light*.19f,GLOW));
        w.rod(xx-width*.101f,y-.071f,z+.056f,xx+width*.069f,y+.14f,z+.056f,.032f,wood);
    }
    if(r.test(.36f)){
        V p=w.at(x-sign*width*.31f,bottom+.018f,z+.169f);
        flowerpot(g,p,r(.37f,.61f),seed+497);
    }
    if(r.test(.32f)){
        float ww=width*r(.21f,.39f);
        float xx=x+sign*(width*.491f-ww*.5f);
        V cloth=mix(V(.161,.091,.046),V(.348,.35,.232),r());
        for(int j=0;j<13;++j){
            float f=j/13.f;float dd=ww/13.f;
            V q=w.at(xx+(f-.5f)*ww,top-.051f,z+.048f+.039f*sinf(j*2.13f));
            V shift=w.n*(.033f*sinf(j*2.13f+g.s*1.98f));
            g.quad(q,q+w.u*dd,q+w.u*dd-Y*(H*.79f)+shift,q-Y*(H*.79f+.061f*cosf(j*2.13f))+shift,M(cloth*(.73f+.22f*sinf(j*2.17f)),CLOTH,seed));
        }
    }
}

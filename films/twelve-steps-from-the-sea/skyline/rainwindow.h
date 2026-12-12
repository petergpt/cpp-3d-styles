#pragma once
struct BalconyMat{
    V o={2.27f,0,8.33f},u=horizon(.261f),n=cross(Y,u);
    inline V finish(const Surface&s,V p,V eye,V c,float uv,float vv,float occ,float time)const{
        V q=p-o;float x=dot(q,u),y=q.y,z=dot(q,n);
        auto&m=s.m;
        if(m.k==GLOW)return c;
        if(z<-.093f&&x>.06f&&x<6.f){
            if(m.k==PAINT){
                float glint=q8(sat(dot(s.n,un(eye+un(V(-.61f,.47f,-.39f))))));
                c+=V(.214f,.109f,.04f)*(.33f*glint*glint);
            }
            if(m.k==BRICK){
                float wood=noise(x*5.41f,y*41.f,53),fine=noise(x*63,y*54,29);
                c*=.81f+.217f*wood+.147f*fine;
            }
            return c;
        }
        float grain=noise(x*131.f+z*42.f,y*151.f,1586);
        float runoff=noise(x*38.43f+z*17.45f,y*1.08f,189);
        float scale=noise(x*8.211f+z*21.96f,y*11.54f,731);
        float water=noise(x*71.53f+z*41.93f,y*3.31f+time*.41f,479);
        float nv=sat(dot(eye,s.n));V reflected=s.n*(2*nv)-eye;
        float sky=ss(-.29f,.66f,reflected.y);
        float wet=.26f+.37f*runoff+.24f*water+.23f*grain;
        V moon=V(.087f,.218f,.281f),sodium=V(.314f,.123f,.026f);
        float wrap=ss(.20f,2.46f,x)*ss(5.98f,4.74f,x);
        float fresnel=.097f+.79f*q4(1-nv);
        if(m.k==TILES||m.k==BRICK||m.k==ACBOX){
            float stain=ss(.41f,.818f,.57f*runoff+.19f*scale+.19f*grain+.13f*water);
            float lime=ss(.616f,.813f,.36f*grain+.24f*scale+.26f*water+.17f*runoff);
            c*=.72f+.23f*grain+.39f*water;
            c*=1-.47f*stain;
            c+=rgb(32,31,21)*lime*.71f;
            if(m.k==TILES){
                float tw=m.a>.03f?m.a:.116f,th=m.b>.03f?m.b:.071f;
                float a=x/tw,b=y/th,w=fr(a),v=fr(b);
                float shift=h(floorf(a),floorf(b),81);
                float joint=ss(.418f,.496f,max(tooth(a),tooth(b)));
                float bevel=ss(.096f,.018f,1-v)*ss(.92f,.719f,w);
                c*=.86f+.18f*shift;
                c*=1-.44f*joint;
                c+=moon*(bevel*(.026f+.093f*wet)*(.17f+.79f*shift));
                c+=moon*(.031f*sq(wet)*(.24f+.75f*sky));
                c+=sodium*(wrap*.023f*(.31f+.87f*water)*wet);
            }
            if(m.k==BRICK&&s.n.y>.39f){
                float puddle=noise(x*4.67f,z*4.39f,273)*.61f+.39f*grain;
                float streak=ss(.27f,.61f,puddle);
                c+=moon*(.06f+.41f*streak)*fresnel;
                c+=sodium*(.81f*wrap*wet*streak*fresnel);
                c*=.53f+.33f*scale+.24f*grain;
            }
        }else if(m.k==PAINT||m.k==FRESNEL){
            float chip=ss(.59f,.791f,.39f*grain+.29f*runoff+.21f*scale+.14f*water);
            float streak=ss(.62f,.83f,.62f*water+.38f*grain);
            c*=1-.35f*chip;
            c+=rgb(51,27,12)*chip*.54f;
            float high=q8(sat(dot(reflected,V(-.316f,.859f,-.399f))));
            float lit=q8(sat(dot(reflected,V(.193f,.381f,.904f))));
            c+=moon*((.063f*sky+.46f*high)*wet*(.63f+.61f*streak)+fresnel*.096f);
            c+=sodium*((.016f+.98f*lit)*wrap*wet);
            c+=V(.231,.441,.503)*(.116f*streak*q4(grain)*(.7f+sky)*fresnel);
        }else if(m.k==FOLIAGE){
            float stem=ss(.047f,.003f,abs(vv-.5f));
            float veins=ss(.083f,.018f,abs(fr(uv*12.f+abs(vv-.5f)*2.2f)-.5f));
            c*=.69f+.21f*scale+.27f*grain+.21f*stem+.067f*veins;
            float glint=q8(sat(dot(reflected,un(V(-.419f,.87f,-.48f)))));
            c+=moon*((.39f*glint+sky*.27f*fresnel)*wet);
            c+=V(.261f,.107f,.024f)*(.21f*wrap*fresnel*(.32f+.43f*grain));
        }else if(m.k==CLOTH){
            float denim=noise(x*119.3f,y*98.7f,441),dap=noise(uv*87.7f,vv*169.8f,m.seed);
            c*=.72f+.21f*denim+.28f*dap;
            c+=m.c*V(.093,.068,.042)*(.11f+fresnel)*wrap;
            c+=moon*(.051f*fresnel*wet);
        }
        return c*(.86f+.14f*occ);
    }
    inline V neighbour(V loc,V eye,float t,float smudge)const{
        float f=dot(n,eye);
        V r=n*(2*f)-eye;
        V p=loc+r*((14.37f+smudge*.054f)/max(.16f,dot(n,r)));
        float x=dot(p-o,u)*.332f+.18f+.017f*smudge,y=p.y*.323f+.19f+.007f*smudge;
        int i=floorf(x),j=floorf(y);
        float a=h(i,j,625),b=h(i,j,1044),d=h(i,j,473);
        float window=ss(.408f,.362f,tooth(x))*ss(.326f,.267f,tooth(y));
        float bars=.088f+.912f*ss(.496f,.418f,tooth(x*4))*ss(.482f,.407f,tooth(y*2));
        V c=rgb(14,32,39)*(.38f+.49f*a+.49f*smudge);
        if(a<.54f){
            V lit=mix(tableLight(b),V(.217,.56,.63),.64f);
            c+=lit*(window*bars*(.023f+.183f*d)*(.46f+.41f*smudge));
        }else c+=rgb(16,36,47)*window;
        if(fr(y)<.067f)c*=.43f;
        return c;
    }
    inline V cap(float x,float y,int seed,float density,float t,bool moving)const{
        float width=moving?.119f:.044f,height=moving?.336f:.052f;
        float a=x/width;int col=int(floorf(a));float q=h(seed,col);
        float travel=moving?t*(.11f+.39f*q):0;
        float b=y/height+q+travel;int row=int(floorf(b));
        float id=h(col,row,seed);
        if(id>density)return V(0);
        float radius=(moving?.052f:.072f)+.097f*q4(h(row,col,-seed));
        float dx=(fr(a)-.21f-.58f*h(col-7,row+1,seed))/radius;
        float dy=(fr(b)-.263f-.474f*h(col,row,seed+51))/(radius*(moving?.69f:1.04f));
        dx+=dy*(q-.5f)*.17f;
        float q2=dx*dx+dy*dy;
        if(q2>=1.12f)return V(0);
        return {dx,dy,ss(1.12f,.79f,q2)};
    }
    void glazing(Layer&plate,const Camera&cam,const Mask&depth,float t)const{
        Pic base=plate.c;float d=dot(o-cam.p,n)+.039f;
        for(int y=0;y<cam.h;y++)for(int x=0;x<cam.w;x++){
            if(plate.a(x,y)<.98f)continue;
            V ray=cam.ray(x+.5f,y+.5f);float dist=d/dot(ray,n);
            if(depth(x,y)<=dist+.037f)continue;
            V q=cam.p+ray*dist;float xx=dot(q-o,u),yy=q.y;
            if(xx<1.921f||xx>5.564f||yy<21.49f||yy>23.361f)continue;
            float stain=fb(xx*3.83f,yy*2.43f,723);
            float streak=noise(xx*49.18f,yy*2.17f,917);
            float grain=noise(xx*113.7f,yy*156.6f,631);
            float grime=.55f*stain+.26f*streak+.19f*grain;
            float edge=ss(.27f,.49f,tooth((xx-1.92f)/.73f));
            // Old panes retain mineral traces around the putty. A moving
            // bead wets a wandering channel, briefly clearing condensation.
            float lane=(xx-1.92f)*9.61f;
            int gutter=(int)floorf(lane);
            float seed=h(gutter,257);
            float wav=.032f*sinf(yy*17.3f+gutter)+.018f*sinf(yy*32.23f+seed*21.6f);
            float groove=fr(lane)-.253f-.493f*seed-wav;
            float width=.019f+.041f*h(gutter,462);
            float slope=groove/width;
            float flow=gaussian(slope);
            float speed=.071f+.281f*seed;
            float pos=fr((yy-21.49f)*1.19f+t*speed+h(gutter,419));
            float fall=ss(.052f,.066f,pos)*ss(.619f,.131f,pos)*ss(.17f,.61f,seed);
            float trace=flow*fall;
            float meniscus=flow*gaussian((pos-.068f)*81.f)*ss(.17f,.61f,seed);
            float seal=ss(.121f,.019f,min(abs(yy-23.362f),abs(yy-21.49f)));
            float fog=(.042f+.163f*grime+.204f*edge*streak+.079f*seal)*(1-.79f*trace);
            V reflection=neighbour(q,un(-ray),t,grime);
            float scale=cam.F*.00186f;
            float bend=flow*fall*slope;
            float warp=(stain-.53f)*.18f+.037f*(streak-.5f);
            V c=base.sample(x+scale*(warp+1.83f*bend),y+scale*(.07f*(grime-.52f)-.76f*meniscus))*V(.944f,.966f,.983f);
            c*=1-.13f*trace-.24f*meniscus;
            c+=V(.112f,.176f,.197f)*(meniscus*.71f+abs(bend)*(.26f+.29f*grain));
            c=mix(c,rgb(54,78,84)*(.31f+.87f*stain),fog);
            c+=reflection*(.179f+.201f*grime);
            V drop=cap(xx,yy,183,.643f,t,false);
            drop.z*=ss(.108f,.487f,stain+.23f*streak-.29f*trace);
            if(drop.z<.01f)drop=cap(xx,yy,316,.187f,t,true);
            if(drop.z>0){
                float scale=cam.w*.0054f;
                V inverse=base.sample(x+drop.x*scale,y-drop.y*scale);
                float a=ss(.23f,.91f,sq(drop.x)+sq(drop.y));
                float catchlight=q4(sat(.43f-.32f*drop.x-.83f*drop.y));
                V source=mix(V(.149f,.241f,.307f),V(.61f,.307f,.096f),
                             gaussian((xx-3.14f)*1.651f)*gaussian((yy-22.36f)*2.46f));
                V refract=inverse*(.721f-.41f*a)+source*catchlight+reflection*.151f;
                c=mix(c,refract,drop.z*.72f);
            }
            plate.c(x,y)=c;
        }
    }
};

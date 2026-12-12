#pragma once
#include "traffic.h"
namespace Lane{
struct LightGrid{
    static constexpr int nx=30,ny=15,nz=48;
    vector<vector<Light>> fields;vector<Light> empty;
    LightGrid(Stage&g):fields(nx*ny*nz){
        for(auto&l:g.lights){
            V lo=(l.p-V(l.cut))* .2f+V(12,1,3),hi=(l.p+V(l.cut))*.2f+V(12,1,3);
            for(int x=max(0,int(lo.x));x<=min(nx-1,int(hi.x));x++)
            for(int y=max(0,int(lo.y));y<=min(ny-1,int(hi.y));y++)
            for(int z=max(0,int(lo.z));z<=min(nz-1,int(hi.z));z++)
                fields[(z*ny+y)*nx+x].push_back(l);
        }
    }
    inline const vector<Light>& at(V p)const{
        int x=int(p.x*.2f+12),y=int(p.y*.2f+1),z=int(p.z*.2f+3);
        if((unsigned)x>=nx||(unsigned)y>=ny||(unsigned)z>=nz)return empty;
        return fields[(z*ny+y)*nx+x];
    }
};
inline float ao(const Stage&g,int x,int y,float dep,V n,V ray,int samples=9){
    constexpr float ax[]={.882f,-.683f,-.221f,.651f,-.751f,.116f,.914f,-.554f,-.33f,.416f,-.887f,.316f};
    constexpr float ay[]={.414f,.714f,-.938f,.758f,.652f,-.981f,-.131f,-.891f,.94f,-.93f,.412f,.886f};
    float r=clip(g.cam.F*.93f/dep,4.f,134.f),sum=0;
    float a0=dot(n,g.cam.r),a1=-dot(n,g.cam.u),a2=dot(n,ray);
    float offset=h(x,y,58);
    for(int j=0;j<samples;j++){
        float radius=1.65f+r*(.025f+j*j*.0157f)*(.73f+.48f*offset);
        int i=int(x+ax[j]*radius+.5f),k=int(y+ay[j]*radius+.5f);
        if((unsigned)i>=g.w||(unsigned)k>=g.h)continue;
        const auto&t=g.image(i,k);if(!t.id)continue;
        float z=1/t.iz,dz=z-dep;if(abs(dz)>1.56f)continue;
        float m=z/g.cam.F,dx=(i-x)*m,dy=(k-y)*m;
        float len=sq(dx)+sq(dy)+sq(dz);
        float a=(dx*a0+dy*a1+dz*a2)/sqrtf(1e-5f+len);
        sum+=sat(a-.055f)*sat(1-len*.59f);
    }
    return max(.13f,1-sum*(1.68f/samples));
}
inline V roomShade(const Surface&s,V p,V eye,float u,float v,float sec,bool fast){
    auto&m=s.m;float x=sat(u/s.w),y=sat(v/s.h);
    float side=dot(eye,m.e),forward=max(.16f,dot(s.n,eye));
    float slope=-side/forward,rise=-eye.y/forward;
    int seed=m.seed,style=int(m.a);
    bool lit=m.b>.5f;
    float a=h(seed,41),b=h(seed,732),d=h(seed,921),f=h(seed,-64);
    float sideDepth=(slope>0?1-x:x)*s.w/max(.0001f,abs(slope)),verticalDepth=(rise>0?1-y+.28f:y+.49f)*s.h/max(.0001f,abs(rise));
    float depth=min(2.37f,min(sideDepth,verticalDepth));
    bool sidewall=sideDepth==depth,bottom=verticalDepth==depth;
    float xx=x+slope*depth/s.w,yy=y+rise*depth/s.h;
    if(sidewall)xx=depth/2.37f;
    float mott=noise(x*4.91f,y*3.71f,seed);
    V c=m.c;
    float theta=ss(.04f,.39f,abs(x-.5f));
    if(lit){
        float foot=ss(-.61f,.86f,yy);
        c*=.521f+.63f*foot+.086f*mott;
        if(sidewall)c*=.57f+.186f*mott;
        if(bottom)c*=.373f+.41f*abs(yy);
        float lamp=.157f+.768f*a;
        float hal=1/(1+sq((xx-lamp)*4.17f)+sq((yy-.61f)*1.35f));
        c*=.69f+.9f*hal;
        if(!fast){
            if(style%3==0){
                float rows=fr(yy*5.91f),col=fr(xx*14);
                if(xx>.13f&&xx<.71f&&yy<.41f&&yy>-.19f){
                    float book=h(int(xx*14),int(yy*6),seed+318);
                    c*=rows<.109f?.085f:col<.11f?.19f:.113f+.44f*book;
                }
            }else if(style%3==1){
                if(xx>.27f&&xx<.79f&&yy<.73f&&yy>.29f){
                    float e=max(abs(xx-.53f)*1.92f,abs(yy-.51f)*2.24f);
                    c*=e>.83f?.136f:.491f+.36f*mott;
                }
            }else{
                if(xx>.18f&&xx<.84f&&yy<.31f){
                    float k=ss(.441f,.34f,abs(xx-.49f))*ss(.29f,.17f,yy);
                    c*=1-.82f*k;
                    if(xx>.32f&&xx<.728f&&yy>.074f&&yy<.291f&&a>.43f)c+=V(.044,.177,.31)*(.51f+.43f*noise(sec*3.93f,.47f,seed));
                }
            }
            float curtains=ss(.12f,.58f,abs(x-.5f)+.063f*a);
            float fold=.5f+.5f*sinf(x*81.31f+.461f*sinf(y*4.2f)+seed);
            float drape=ss(.271f,.288f,abs(x-.5f)+.178f*(d-.5f)+.073f*y+.029f*sinf(y*6));
            if(b<.59f)c*=1-drape*(.31f+.396f*fold);
            if(style==5||style==8){
                float trough=ss(.29f,.49f,tooth(v*13.87f+u*.031f));
                c*=.61f+.37f*trough;
            }
            if(yy<.134f&&a<.41f)c*=.57f;
        }
    }else{
        c*=.38f+.62f*mott;
        if(a<.53f&&x>.52f)c*=.54f;
    }
    float dirt=noise(12.7f*u,v*2.87f,seed);
    float rim=ss(0,.14f,x)*ss(1,.83f,x)*ss(0,.14f,y)*ss(1,.912f,y);
    c*=.57f+.43f*rim;
    c*=.91f+.14f*dirt;
    float r=ss(.42f,.73f,mott*.62f+.38f*dirt);
    V glass=mix(rgb(8,17,21),rgb(23,44,48),r*.48f)*(.53f+.57f*q4(1-forward));
    if(!lit&&!fast){
        V reflect=s.n*(2*forward)-eye;
        float sign=abs(s.n.z)>.5f?1.f:-1.f;
        float reach=(sign>0?11.46f:13.19f)/max(.2f,forward);
        V q=p+reflect*reach;
        float shake=(dirt-.5f)*.13f+.053f*sinf(u*11.7f+seed);
        float a=dot(q,m.e)/3.24f+shake*.31f,b=q.y/2.94f+shake*.21f;
        int i=floorf(a),j=floorf(b);float val=h(i,j,741);
        float pane=ss(.38f,.32f,tooth(a))*ss(.32f,.24f,tooth(b));
        V env=rgb(19,34,41)*(.34f+.53f*val)*(.29f+.63f*pane);
        if(val<.421f)env+=tableLight(h(i,j,-63))*(pane*(.011f+.031f*h(i,j,722))*(.48f+.51f*fr(b)));
        float frame=ss(.494f,.441f,tooth(a*4))*ss(.494f,.431f,tooth(b*3.1f));
        glass+=env*(.28f+.49f*frame)*(.38f+.57f*dirt);
    }
    if((b<.29f||f>.76f)&&fr(x*4.13f+f)<.056f)glass+=V(.0081f,.0164f,.0161f);
    return c+glass;
}
inline V emission(const Surface&s,float u,float v,V p,V e,float t,bool fast=false){
    auto&m=s.m;
    switch(m.k){
    case ROOM: return roomShade(s,p,e,u,v,t,fast);
    case GLOW: return m.c*(.83f+.23f*noise(u*6,v*3.5f,m.seed));
    case HAN: return letterShade(s,u,v);
    case SIGNBOX:{
        float decay=ss(.19f,.036f,v)*.21f+ss(s.h-.17f,s.h,v)*.18f;
        float grime=fb(u*2.6f,v*.91f,m.seed)*.61f+.39f*noise(u*14.4f,v*1.47f,m.seed);
        return m.c*((.57f+.72f*grime)*(1-decay));
    }
    default:return BLACK;
    }
}
inline V atmospheric(V c,V p,float depth,float t){
    float f=ss(9,132,depth);
    float vapour=fb(p.x*.0416f+p.z*.014f+t*.016f,p.y*.052f-p.z*.021f,476);
    float mist=(.009f+.184f*f+.361f*sq(f))*(.46f+.93f*vapour);
    mist+=.091f*ss(27,72,depth)*ss(15,0,p.y)*vapour;
    return mix(c,rgb(43,81,98)*(.71f+.67f*vapour),min(.94f,mist));
}
inline V laneShade(const Stage&g,const Surface&s,V p,V eye,float u,float v,float occ,const LightGrid&grid){
    auto&m=s.m;V n=s.n;V al=m.c;
    int seed=m.seed;
    if(m.k==GLOW||m.k==ROOM||m.k==HAN||m.k==SIGNBOX)return emission(s,u,v,p,eye,g.s);
    float x=abs(n.x)>.67f?p.z:p.x,y=abs(n.y)>.67f?p.z:p.y;
    float speckle=noise(x*63.41f,y*54.18f,seed),large=noise(x*.87f,y*.71f,seed),grain=noise(x*17.6f,y*19.1f,seed);
    float leak=noise(x*13.71f,y*.623f,seed+213),wet=noise(x*1.87f,y*2.52f,seed+98);
    float shine=.09f,rough=.27f,bead=0,roofWater=0;
    if(abs(n.y)<.53f&&(m.k==TILES||m.k==PAINT||m.k==BRICK||m.k==ACBOX)){
        // Water takes established channels below joints. Long-lived stains
        // stay dry-looking above them while specular beads travel down.
        float lane=x*8.13f+.086f*noise(x*4.51f,y*2.29f,seed+47);
        int col=(int)floorf(lane);
        float window=h(col,seed,481);
        float path=ss(.114f,.013f,abs(fr(lane)-.23f-.52f*window));
        float speed=.28f+.83f*window;
        float crest=ss(.47f,.81f,noise((float)col,y*3.31f+speed*g.s,seed+628));
        bead=ss(.31f,.79f,leak)*path*(.134f+.82f*crest);
    }
    float nv=sat(dot(n,eye)),up=ss(-.44f,.97f,n.y),roof=ss(6,38,p.y);
    if(m.k==TILES||m.k==BRICK||m.k==ROOF){
        float mould=fb(x*1.41f,y*1.23f,seed)*.63f+.37f*leak;
        float stains=ss(.41f,.81f,.57f*mould+.18f*large+.17f*grain+.193f*leak);
        float scratch=ss(.653f,.777f,.34f*speckle+.31f*grain+.21f*leak+.14f*large);
        al*=.47f+.67f*mould+.24f*speckle+.26f*grain;
        al=mix(al,V(.028,.044,.033)*(.68f+.71f*grain),stains*.79f);
        al=mix(al,V(.116,.057,.027),scratch*.66f);
        if(m.k==TILES){
            float tw=m.a>.001f?m.a:.147f,th=m.b>.001f?m.b:.107f;
            float a=x/tw,b=y/th;
            float grout=ss(.42f,.49f,max(tooth(a),tooth(b)));
            float patch=h(floorf(a),floorf(b),seed);
            al*=.71f+.51f*patch;
            al=mix(al,V(.082,.079,.059)*(.61f+.72f*mould),grout*.76f);
            shine=.091f+.21f*wet+.071f*patch;rough=.36f+patch*.33f;
        }else if(m.k==ROOF){
            float pool=ss(.34f,.651f,.64f*wet+.36f*large);
            al*=.51f+.393f*grain+.134f*large;
            shine=.42f+.29f*pool+.11f*grain+.067f*speckle;rough=.811f;
            float seam=ss(.481f,.499f,max(tooth(x/1.48f),tooth(y/3.77f)));
            al*=1-.51f*seam;
            shine*=.54f+.31f*wet+.23f*grain;
            float crack=ss(.016f,0.f,abs(noise(x*1.13f,y*1.66f,seed)-.5f));
            al*=1-.64f*crack;
        }else{shine=.07f+.08f*wet;rough=.13f;}
    }
    if(m.k==ACBOX){
        float a=u/s.w,b=v/s.h;float r=sqrtf(sq((a-.341f)*s.w/s.h)+sq(b-.5f));
        if(r<.436f){
            float blades=.5f+.5f*sinf(6*atan2f(b-.5f,a-.341f)+7.32f*r+seed);
            float rings=ss(.34f,.479f,tooth(r*19.731f));
            float louvre=ss(.401f,.497f,tooth(v*39.31f));
            float grille=max(rings,louvre);
            al*=.062f+.13f*blades+.341f*grille+.29f*ss(.392f,.42f,r);
            if(r<.093f)al=V(.112,.147,.149);
        }else if(a>.72f&&a<.93f&&b>.21f&&b<.78f)al*=.34f+.43f*ss(.17f,.461f,tooth(v*23.78f));
        else if(a>.727f&&a<.9f&&b>.812f&&b<.901f)al=V(.26,.041,.013);
        al*=.61f+.47f*leak+.19f*speckle;shine=.143f;rough=.36f;
    }
    if(m.k==SHUTTER||m.k==GRILLE){
        float t0=m.a==1?v:u;
        float wave=fr(t0*(m.k==GRILLE?18.7f:9.11f)+.14f*grain);
        al*=.32f+.61f*ss(.07f,.83f,wave)+.13f*speckle;
        al*=.61f+.44f*leak+.24f*wet;
        if(wave<.11f)n=un(n+(abs(n.y)<.5f?Y:X)*.61f);
        shine=.38f;rough=.49f;
    }
    if(m.k==PAINT||m.k==FRESNEL){
        float corrode=ss(.62f,.811f,.47f*leak+.32f*speckle+.21f*large);
        if(m.k==PAINT)al=mix(al,V(.141,.047,.012),corrode*.69f);
        al*=.74f+.27f*leak+.16f*grain;
        shine=m.k==PAINT?.34f:.87f;rough=m.k==PAINT?.57f:.86f;
    }
    if(m.k==CLOTH||m.k==FOLIAGE){
        al*=.58f+.41f*grain+.23f*large+.114f*speckle;
        if(m.k==CLOTH&&m.a==1&&fr((u+.017f*grain)*4.91f)<.39f)al*=V(.41,.71,.64);
        if(m.k==FOLIAGE){al*=.41f+1.09f*wet;shine=.276f;rough=.477f;}
        else if(m.a==3){
            float fold=ss(.039f,.189f,min(v,1-v));
            float panel=noise(v*14.49f+u*.31f,u*1.37f,seed+792);
            float drop=ss(.62f,.831f,noise(v*31.51f,u*17.17f-g.s*3.18f,seed-87));
            al*=.72f+.271f*fold+.13f*panel-.12f*u;
            shine=.028f+.129f*sq(panel)+.243f*drop;
            rough=.45f+.33f*drop;
        }else{shine=.036f;rough=.13f;}
    }
    if(m.k==POSTER){
        al*=.71f+.41f*grain;if(fr(v*11.64f)<.54f&&fr(u*8.14f)<.73f)al*=.38f;
    }
    if(m.k==ROOF&&n.y>.57f){
        float channel=fb(x*.218f,y*.318f,seed+148);
        float puddle=ss(.412f,.644f,.766f*channel+.183f*large+.051f*wet);
        roofWater=puddle;
        float water=noise(x*8.66f+.23f*g.s,y*14.1f+.81f*g.s,seed+533);
        al*=.92f-.34f*puddle;
        shine+=puddle*(.101f+.235f*water);
        n=un(n+X*((water-.5f)*.089f)+Z*((speckle-.5f)*.072f));
    }
    al*=1-.321f*bead;
    shine+=.31f*bead;
    float wallShade=sat(.52f+.23f*n.x-.29f*n.z);
    V skylight=V(.037,.092,.112)*(.282f+.83f*up+.43f*wallShade)*(.62f+.52f*roof);
    V fill=V(.019,.018,.013)*(.91f-.34f*up);
    V color=al*(skylight+fill)*occ;
    V refl=n*(2*nv)-eye;float fresnel=.059f+.9f*q4(1-nv);
    float heaven=ss(-.091f,.451f,refl.y);
    float env=(.31f+.77f*heaven)*(.69f+.28f*wet+.21f*speckle);
    color+=V(.066,.148,.184)*(shine*fresnel*env*occ);
    color+=rgb(64,111,128)*(bead*(.079f+.73f*fresnel)*(.37f+.46f*roof)*occ);
    if(m.k==ROOF&&n.y>.57f){
        float breakage=.59f+.36f*wet+.19f*speckle;
        color+=rgb(35,65,77)*((.029f+.216f*roofWater)*shine*breakage*occ);
    }

    for(auto&lamp:grid.at(p)){
        V d=lamp.p-p;float q=dot(d,d),R=sq(lamp.cut);
        if(q>=R)continue;
        V l=d*(1/sqrtf(q+.00001f));float nl=dot(n,l);
        float atten=sq(1-q/R)/(q+sq(lamp.r));
        float vis=.15f+.85f*occ;
        float diffuse=.039f+.82f*sat(.09f+.91f*nl);
        float spec=sat(dot(l,refl));float hot=q8(spec);
        hot=hot*mix(1.f,4.21f*sq(hot),rough);
        color+=lamp.c*(al*diffuse+V(hot*shine*(.22f+fresnel)))*(atten*vis);
    }
    return color*(.76f+.24f*occ);
}
inline Pic mirrored(const Stage&g){
    int w=g.w,h=g.h;Frame out(w,h);
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        const auto&hit=g.image(x,y);V c=rgb(16,31,39);
        if(hit.id){
            float z=1/hit.iz;
            V ray=g.cam.ray(x+.5f,y+.5f),p=g.cam.p+ray*z;
            auto&s=g.surfaces[hit.id];
            V col=emission(s,hit.u*z,hit.v*z,p,un(-ray),g.s,true);
            c+=col;
            if(s.m.k==FRESNEL||s.m.k==PAINT)c+=s.m.c*.051f;
            out.z(x,y)=z;
        }
        out.color(x,y)=c;
    }
    drawSpots(out,g,g.cam);soften(out.color,1);return std::move(out.color);
}
inline V streetShade(V p,V eye,float sec,float x,float y,const Pic&reflection,const LightGrid&grid,const vector<Vehicle>&vehicles){
    float a=p.x,b=p.z;
    float asphalt=noise(a*19.36f,b*23.14f,197),grit=noise(a*78.47f,b*72.46f,246);
    float patch=fb(a*.86f,b*.71f,137),wear=noise(a*3.13f,b*2.73f,875);
    float rip=noise(a*5.19f-sec*.53f,b*6.74f+sec*.74f,169);
    float gutter=ss(.49f,.061f,abs(abs(a)-3.816f+.081f*(wear-.5f)));
    float tyre=ss(.301f,.063f,abs(abs(abs(a)-2.087f)-.776f+.071f*(patch-.5f)));
    float puddle=ss(.299f,.689f,.631f*patch+.23f*wear+.139f*asphalt+.16f*gutter+.068f*tyre);
    float wash=noise(a*5.47f,b*1.71f-sec*(a<0?.331f:-.288f),829);
    float eddy=ss(.31f,.771f,wash+.14f*(rip-.5f));
    float ripple=0;
    if(puddle>.176f){
        float ax=a*3.21f,bz=b*3.21f;
        int i=(int)floorf(ax),j=(int)floorf(bz);
        float clock=sec*1.914f+h(i,j,161);
        float age=fr(clock);int cycle=(int)floorf(clock);
        float dx=fr(ax)-.297f-.41f*h(i,j,482+cycle);
        float dz=fr(bz)-.283f-.43f*h(i,j,27-cycle);
        float r=sqrtf(dx*dx+dz*dz+.00001f);
        float q=(r-.026f-.241f*age)*14.7f;
        ripple=q*gaussian(q)*ss(0,.12f,age)*ss(1,.31f,age)*puddle;
    }
    V al=V(.064,.078,.082)*(.47f+.71f*grit+.41f*asphalt);
    bool cross=b>39.12f&&b<50.25f;
    bool line=false,yellow=false;
    if(abs(a)<4.35f){
        if(!cross){
            if(abs(abs(a)-4.21f)<.062f||abs(abs(a)-3.986f)<.062f)yellow=true;
            if(abs(a)<.069f&&fr(b/6.31f)<.63f)line=true;
            if(abs(b-38.27f)<.157f&&a<0)line=true;
            if(abs(b-50.71f)<.154f&&a>0)line=true;
        }
        if((b>39.43f&&b<41.52f)||(b>47.529f&&b<49.628f)){
            if(fr((a+.11f)/.887f)<.57f)yellow=true;
        }
        if(b>41.9f&&b<47.1f){
            if(tooth((b+a*.91f)/2.14f)>.47f||tooth((b-a*.91f)/2.14f)>.47f)yellow=true;
        }
        if(abs(abs(a)-3.761f)<.331f&&fr((b+1.2f)/11.6f)<.061f)al*=.17f+.26f*ss(.32f,.48f,tooth(a*19));
        if(sq(a+.794f)+sq(fr(b*.087f)*11.49f-4.71f)<.162f)al*=.43f+.18f*ss(.17f,.42f,tooth((a+b)*14));
    }
    if((line||yellow)&&wear+.18f*grit>.26f)al=(line?V(.538,.514,.397):V(.748,.452,.067))*(.31f+.58f*asphalt);
    al*=1-.18f*tyre-.12f*gutter;
    float scatter=(.184f+.737f*(1-puddle))*(.557f+.51f*grit);
    float dx=(asphalt-.5f)*.71f+(rip-.5f)*.65f+(grit-.5f)*.31f;
    float dy=(grit-.5f)*.87f+(wear-.5f)*.47f+(rip-.5f)*.61f;
    dx+=.31f*ripple+.18f*(eddy-.5f)*gutter;
    dy+=.69f*ripple+.31f*(wash-.5f)*tyre;
    float r=reflection.w*.023f*scatter;
    V refl=0;
    for(int j=0;j<4;j++){
        // A rotated footprint follows the paving under the moving camera.
        constexpr float px[]={-.371f,.296f,.419f,-.156f};
        constexpr float py[]={-.196f,-.416f,.271f,.356f};
        float u=dx+(px[j]+py[j]*(grit-.5f))*.541f;
        float v=dy+(py[j]-px[j]*(grit-.5f))*.91f;
        refl+=reflection.sample(x+u*r*.61f,y+v*r*1.81f);
    }
    refl*=.25f;
    V c=al*V(.073,.131,.164);
    float fr=.061f+.93f*q4(1-abs(eye.y));
    float film=(.23f+.811f*puddle)*(.64f+.39f*grit+.17f*asphalt+.16f*eddy*gutter);
    film*=1+.179f*tyre+.147f*ripple;
    c+=refl*V(.891,.916,.952)*((fr+.246f)*film);
    V reflected=Y*(2*eye.y)-eye;
    for(auto&l:grid.at(p)){
        V a=l.p-p;float q=len2(a);
        if(q>sq(l.cut))continue;
        float coef=sq(1-q/sq(l.cut))/(q+sq(l.r));
        float proj=sat(dot(reflected,un(a)));
        c+=l.c*(al*.54f+V((.063f+sq(q8(proj))*1.47f)*film))*coef;
    }
    float shade=1;
    for(const auto&o:vehicles){
        float xx=abs(o.p.x-p.x)-o.width*.5f,zz=abs(o.p.z-p.z)-o.length*.5f;
        if(xx<1.2f&&zz<1.2f){
            shade*=.213f+.787f*ss(-.24f,.85f,max(xx,zz));
            bool across=o.length<o.width;
            float wheel=across?zz:xx,along=across?xx:zz;
            float splash=gaussian((wheel-.061f)*4.21f)*gaussian((along+.81f)*2.94f);
            c+=(refl*.181f+rgb(46,81,84))*splash*(.19f+.86f*eddy);
        }
    }
    return c*shade;
}
}

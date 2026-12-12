#pragma once
#include "studio.hpp"
// The original lens is locked. All changes occur inside the set, before
// the lens spread, shutter, transparent panes and near rail are resolved.
namespace study {
void stairCut(int f,int w,int h,unsigned char* rgb);
void flyCut(int f,int w,int h,unsigned char* rgb,V focus);
struct MaterialEdit {
    using Light=float __attribute__((ext_vector_type(4)));
    std::vector<Light> body;
    int left=0,top=0,stride=0,bottom=0;
    float px=1;
    void set(int f,int w,int h,unsigned char *rgb,V focus){
        if(f>=169&&f<251)stairCut(f,w,h,rgb);
        if(f>=260&&f<333)flyCut(f,w,h,rgb,focus);
    }
    static bool live(int f){
        return (f>=13&&f<86)||(f>=131&&f<177)||(f>=263&&f<332)||(f>=384&&f<455);
    }
    static float clarity(int f){
        return ss(138,147,f)*ss(174,164,f)+ss(266,280,f)*ss(332,320,f)+ss(390,403,f)*ss(451,438,f);
    }
    bool active()const{return stride>0;}
    void light(int f,int w,int h){
        stride=0;
        if(!live(f))return;
        px=w/1600.f;
        Sculpt actor;
        actor.body(f);
        Lens lamp;
        lamp.pivot={800,450,(actor.chest.z+actor.seat.z)*.5f};
        // There is only one lens. Re-aim the large softbox, never the camera.
        lamp.key=f<107?-1.f+2*ss(19,77,f):f<257?-.6f+1.2f*ss(133,177,f):
                 f<335?.95f-1.7f*ss(268,319,f):-.91f+1.79f*ss(391,442,f);
        Studio stage(w,h);
        stage.expose(actor,lamp);
        if(stage.x1<stage.x0)return;
        int edge=4+int(px*2);
        left=max(0,stage.x0-edge);top=max(0,stage.y0-edge);
        bottom=min(h,stage.y1+1+edge);
        stride=min(w,stage.x1+1+edge)-left;
        const int count=stride*(bottom-top);
        body.assign(count,Light{});
        // The seams between looks live on the model. A change of depth
        // advances the transition relative to the corresponding pleat.
        for(int y=top;y<bottom;y++)for(int x=left;x<left+stride;x++){
            int i=(y-top)*stride+x-left;
            auto &g=stage.buf[y*w+x];if(!g.id)continue;
            float u=(x+.5f)/px,v=(y+.5f)/px,z=g.z/px;
            float line=0,ink=0;
            if(f<107){
                // His hand opens on "Next". The light clears the cloth in
                // the same direction, travels over the chest, then rests.
                float across=u+.30f*(v-420)+.37f*z;
                float a=mix(393.f,1275.f,ss(13,43,f))-across;
                float b=across-mix(372.f,1286.f,ss(55,85,f));
                float cut=min(a,b);
                line=ss(-19,19,cut);
                ink=.95f*ss(-12,8,cut)*ss(137,52,cut);
                if(g.id==hair||g.id==skull||g.id==eye||g.id==ear)ink*=.31f;
            }else if(f<257){
                // The first sheet of glass strips only the moving figure.
                // The slate twists back into colour as his palm hits the floor.
                float angle=u-810-.28f*(v-500)+.56f*z;
                float a=mix(-740.f,615.f,ss(131,151,f))-angle;
                float b=angle-mix(-840.f,640.f,ss(156,176,f));
                line=ss(-29,25,min(a,b));
                ink=.97f*ss(135,149,f)*ss(175,159,f);
            }else if(f<335){
                // Hands release, shoes touch the sill, body compresses.
                // The rim of the second balustrade puts the colour back.
                float a=v+.11f*(u-800)+.22f*z-mix(1010.f,-118.f,ss(263,284,f));
                float b=mix(1010.f,-132.f,ss(312,331,f))-v+.19f*z+.16f*(u-800);
                line=ss(-17,25,min(a,b));
                ink=.88f*ss(268,283,f)*ss(320,309,f);
            }else{
                // The runner meets the second window coming the other way.
                // Let the glass expose the white volume from head to foot.
                // Ink follows its return edge before the sprint into daylight.
                float a=mix(-196.f,1207.f,ss(384,406,f))-v-.41f*(u-790)-.4f*z;
                float b=v+.52f*(u-770)-mix(-297.f,1407.f,ss(430,454,f))+.38f*z;
                line=ss(-23,22,min(a,b));
                ink=ss(406,421,f)*ss(448,436,f)*.975f;
                ink=max(ink,.68f*ss(128,16,a));
            }
            if(line<.0001f)continue;
            V col=stage.illuminate(x,y,g,ink);
            if(f>=263&&f<332){
                // A broad light, just out of shot above the lens, picks up
                // the arms and the silhouette before the plunge. It follows
                // the real normals and loses intensity as the feet settle.
                float key=ss(268,283,f)*ss(325,317,f);
                float light=ss(.91f,.08f,-g.n.z)*.65f+.36f*ss(.31f,-.92f,g.n.y);
                float sail=ss(299,311,f)*ss(321,314,f);
                V flash=(V{49,55,63}*light+V{17,17,16})*key;
                col=col*(1.f+key*.106f)+flash+V{14,11,9}*(sail*key);
                auto filmic=[](float c){return c<=191.f?c:191.f+62.f*(1.f-expf((191.f-c)/62.f));};
                col={filmic(col.x),filmic(col.y),filmic(col.z)};
            }
            body[i]=Light{col.x*line,col.y*line,col.z*line,line};
        }
        // Filter light in premultiplied form. Leave the existing shuttered
        // silhouette and cover matte in charge of the edge and the contacts.
        int r=f<107?std::max(1,int(px*.92f)):(w>=1500?1:0);
        if(r){
            std::vector<Light> buf(count);
            const float sd=f<107?max(.55f,.54f*px):.69f;
            auto filter=[&](const Light* src,Light *dst,int step,int jump,int len,int rows){
                float q[16],sum=1;q[0]=1;
                for(int k=1;k<=r;++k){q[k]=expf(-.5f*sq(k/sd));sum+=2*q[k];}
                for(int y=0;y<rows;++y)for(int x=0;x<len;++x){
                    int i=x*step+y*jump;
                    auto c=src[i];
                    for(int k=1;k<=r;k++)c+=(src[i-min(x,k)*step]+src[i+min(len-x-1,k)*step])*q[k];
                    dst[i]=c*(1.f/sum);
                }
            };
            filter(body.data(),buf.data(),1,stride,stride,bottom-top);
            filter(buf.data(),body.data(),stride,1,bottom-top,stride);
        }
    }
    void shade(int x,int y,Light& scene)const{
        if(!stride||scene.w<.00001f||unsigned(x-left)>=unsigned(stride)||y<top||y>=bottom)return;
        Light p=body[(y-top)*stride+(x-left)];
        if(p.w<.001f)return;
        float t=std::min(p.w*1.095f,1.f);
        float a=scene.w;
        scene=scene*(1.f-t)+p*((t/p.w)*a);scene.w=a;
    }
};
}

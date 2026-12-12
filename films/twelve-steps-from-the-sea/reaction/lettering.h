// Text from local typefaces. CoreText supplies glyph coverage, never the artwork.
#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>
#include <CoreText/CoreText.h>
struct Lettering {
    int w,h; Bytes a;
    Lettering(string text, string name, float sz=144) {
        auto make=[](const string&s){return CFStringCreateWithCString(nullptr,s.c_str(),kCFStringEncodingUTF8);};
        auto fontname=make(name),what=make(text);
        auto f=CTFontCreateWithName(fontname,sz,nullptr);
        const void *keys[]={kCTFontAttributeName,kCTForegroundColorFromContextAttributeName};
        const void *vals[]={f,kCFBooleanTrue};
        auto attrs=CFDictionaryCreate(nullptr,keys,vals,2,&kCFTypeDictionaryKeyCallBacks,&kCFTypeDictionaryValueCallBacks);
        auto sign=CFAttributedStringCreate(nullptr,what,attrs);
        auto line=CTLineCreateWithAttributedString(sign);
        auto r=CTLineGetBoundsWithOptions(line,kCTLineBoundsUseGlyphPathBounds);
        w=max(4,int(ceil(r.size.width))+4);h=max(4,int(ceil(r.size.height))+4);
        a.resize(w*h);
        auto cs=CGColorSpaceCreateDeviceGray();
        auto ctx=CGBitmapContextCreate(a.data(),w,h,8,w,cs,kCGImageAlphaNone);
        CGContextSetGrayFillColor(ctx,1,1);
        CGContextSetTextPosition(ctx,2-r.origin.x,2-r.origin.y);CTLineDraw(line,ctx);
        CGContextRelease(ctx);CGColorSpaceRelease(cs);CFRelease(line);CFRelease(sign);CFRelease(attrs);CFRelease(what);CFRelease(f);CFRelease(fontname);
    }
    float at(float u,float v) const {
        if(u<0||u>1||v<0||v>1)return 0;
        float x=u*(w-2),y=(1-v)*(h-2);
        int i=int(y)*w+int(x);
        return (1/255.f)*mix(mix(float(a[i]),float(a[i+1]),fract(x)),mix(float(a[i+w]),float(a[i+w+1]),fract(x)),fract(y));
    }
};
map<pair<string,string>,Lettering> ink;
Lettering* letters(string str,string name){
    auto id=make_pair(str,name);
    auto i=ink.find(id);if(i==ink.end())i=ink.try_emplace(id,str,name).first;
    return &i->second;
}
const string han="STSongti-TC-Bold",sans="PingFangHK-Semibold",eng="Baskerville-Bold",futura="Futura-Medium",plain="HelveticaNeue-Medium",cond="DINCondensed-Bold";
struct Label {
    Lettering *type;
    float x,y,sx,sy;
    V pigment;
    float depth;
};
struct Plaque {
    V p,U,Vv,c;
    float w,h,age,lit;
    vector<Label> text;
    float inscription=1.f;
    Plaque& line(string str,string font,float x,float y,float width,float height,V col,float relief=.004){
        text.push_back({letters(str,font),x,y,width,height,col,relief});return *this;
    }
    Plaque& vertical(string str,string font,float x,float y,float width,float height,V col){
        int n=str.size()/3;
        for(int j=0;j<n;j++)line(str.substr(j*3,3),font,x,y+height*(.5f-(j+.5f)/n),width,height/n*.86f,col);
        return *this;
    }
    V paint(V &n,V p0,float dirt0,float grain,float &spec,V &em)const{
        float x=dot(p0-p,U),y=dot(p0-p,Vv);
        float q=fb(x*6+3,y*2.5f),bl=fb(x*27,y*4),s=fb(60*x,74*y);
        float ew=min(w*.5f-abs(x),h*.5f-abs(y));
        float aging=(1-ss(0,.052f,ew))*.49f+(s-.46f)*.83f+.41f*bl+.22f*q+.20f*grain;
        float chip=ss(.67f,.80f,aging);
        V col=c;float stroke=0;
        for(auto &r:text){
            float u=(x-r.x)/r.sx+.5f,v=(y-r.y)/r.sy+.5f;
            if(u<-.10f||u>1.1f||v<-.13f||v>1.13f)continue;
            float height=r.depth,du=height/r.sx,dv=height/r.sy;
            float fg=r.type->at(u,v);
            if(height>0){
                float shadow=r.type->at(u-du*1.43f,v+dv*1.99f),edge=r.type->at(u-.61f*du,v+.75f*dv);
                col*=1-.65f*shadow*inscription;
                col=mix(col,r.pigment*V(.29f,.195f,.084f),edge*inscription);
                if(fg>.1){
                    float nx=r.type->at(u+.30f*du,v)-r.type->at(u-.30f*du,v);
                    float ny=r.type->at(u,v+.30f*dv)-r.type->at(u,v-.30f*dv);
                    n=unit(n-(U*nx+Vv*ny)*(.76f*inscription));
                }
            }
            float coverage=fg*(1-.76f*age*chip)*inscription;
            col=mix(col,r.pigment,coverage);stroke=max(stroke,coverage);
        }
        if(age>0){
            col*=mix(1.f,.53f+.58f*q+.18f*bl+.23f*grain,age);
            col=mix(col,V(.13,.061,.026)*(.3f+s),age*chip*.93f);
            col*=1-.43f*age*ss(.81f,.98f,noise(x*97,y*1.8f));
            if(w>4.4f&&age>.6f){
                float hair=noise(42*x,111*y+3*bl),cuts=noise(117*x,28*y);
                float leaf=ss(.701f,.86f,.52f*s+.28f*hair+.291f*cuts+.144f*ss(.17f,.039f,ew));
                col=mix(col,V(.238,.113,.041)*(.36f+.91f*hair),.75f*leaf*stroke);
                float streak=ss(.69f,.872f,.41f*noise(53.f*x,y*2.1f)+.38f*bl+.24f*cuts);
                col*=1.f-.31f*streak*ss(-.22f,.224f,y);
                stroke*=1.f-.71f*leaf;
            }
        }
        spec=.04f+.28f*stroke+.07f*age;
        if(lit>0)em=col*lit*(.67f+.39f*bl+.22f*ss(0,h*.19f,ew));
        if(lit<0)em=col*(-lit*stroke)*(.92f+.16f*bl);
        return col;
    }
};
vector<Plaque> signs;
Plaque& plaque(Set&s,V p,float w,float h,V base,float age=0,float light=0,V a=X,V b=Y){
    int id=signs.size();signs.push_back({p,a,b,base,w,h,age,light,{}});
    s.surf(p,a*(w*.5f),b*(h*.5f),M(base,BOARD,id));
    return signs.back();
}

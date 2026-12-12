// Installed glyph outlines only. Flatten the true quadratic/cubic contours,
// scan-convert by winding, then build a signed distance field for bent neon.
#include "sequence.h"
#include <CoreText/CoreText.h>
#include <CoreGraphics/CoreGraphics.h>
namespace {
constexpr int N=144;
struct Edge {float x,y,X,Y;};
struct Pen {
    float x=0,y=0,u=0,v=0;vector<Edge> segments;
    void line(float a,float b){if(abs(b-y)>1e-5f)segments.push_back({x,y,a,b});x=a;y=b;}
    static void feed(void*p,const CGPathElement*e){
        Pen& self=*(Pen*)p; auto pts=e->points;
        float x=self.x,y=self.y;
        switch(e->type){
        case kCGPathElementMoveToPoint:self.x=self.u=pts[0].x;self.y=self.v=pts[0].y;break;
        case kCGPathElementAddLineToPoint:self.line(pts[0].x,pts[0].y);break;
        case kCGPathElementAddQuadCurveToPoint:for(int j=1;j<=8;j++){
            float a=j/8.f,b=1-a;self.line(x*b*b+2*pts[0].x*a*b+pts[1].x*a*a,y*b*b+2*pts[0].y*a*b+pts[1].y*a*a);
        }break;
        case kCGPathElementAddCurveToPoint:for(int j=1;j<=9;j++){
            float a=j/9.f,b=1-a;self.line(x*b*b*b+3*pts[0].x*a*b*b+3*pts[1].x*a*a*b+pts[2].x*a*a*a,y*b*b*b+3*pts[0].y*a*b*b+3*pts[1].y*a*a*b+pts[2].y*a*a*a);
        }break;
        case kCGPathElementCloseSubpath:self.line(self.u,self.v);break;
        }
    }
};
struct Glyph {
    vector<float> data;
    void build(UniChar c,int style) {
        static CTFontRef fonts[2]={CTFontCreateWithName(CFSTR("STHeitiTC-Medium"),150,0),CTFontCreateWithName(CFSTR("SongtiTC-Bold"),150,0)};
        CTFontRef font=fonts[style];CGGlyph g=0;
        if(!CTFontGetGlyphsForCharacters(font,&c,&g,1)){font=fonts[0];CTFontGetGlyphsForCharacters(font,&c,&g,1);}
        data.resize(N*N,-1000);
        CGPathRef path=CTFontCreatePathForGlyph(font,g,nullptr);if(!path)return;
        Pen pen;CGPathApply(path,&pen,&Pen::feed);
        auto bounds=CGPathGetPathBoundingBox(path);CGPathRelease(path);
        float scale=(N-14)/max(1.,max(bounds.size.width,bounds.size.height));
        float ox=bounds.origin.x+bounds.size.width*.5f,oy=bounds.origin.y+bounds.size.height*.5f;
        vector<pair<float,int>> intersections;
        for(int j=0;j<N;j++){
            float y=(N*.5f-j-.5f)/scale+oy;intersections.clear();
            for(auto&e:pen.segments){
                if((e.y>y)==(e.Y>y))continue;
                intersections.emplace_back((e.x+(e.X-e.x)*(y-e.y)/(e.Y-e.y)-ox)*scale+.5f*N,e.y>e.Y?-1:1);
            }
            sort(intersections.begin(),intersections.end()); int n=0,pos=0;
            for(int i=0;i<N;i++){
                while(pos<intersections.size()&&intersections[pos].first<=i+.5f)n+=intersections[pos++].second;
                data[j*N+i]=n?1000:-1000;
            }
        }
        for(int pass:{1,-1})for(int J=0;J<N;J++)for(int I=0;I<N;I++){
            int i=pass==1?I:N-I-1,j=pass==1?J:N-J-1,b=i+j*N;
            auto step=[&](int k,float d){
                float a=data[b],f=data[k];
                data[b]=copysignf(min(abs(a),(a*f<0?d*.5f:d+abs(f))),a);
            };
            if(I)step(b-pass,1);
            if(J){step(b-pass*N,1);if(I)step(b-pass*(N+1),1.4142f);if(I<N-1)step(b-pass*(N-1),1.4142f);}
        }
    }
    float at(float u,float v)const{
        float x=clamp(u*N-.5f,0.f,N-1.001f),y=clamp(v*N-.5f,0.f,N-1.001f);
        int a=(int)x+(int)y*N;
        return mix(mix(data[a],data[a+1],fract(x)),mix(data[a+N],data[a+N+1],fract(x)),fract(y));
    }
};
vector<Glyph> cache;map<int,int>table;
}
vector<Signature> panels;
void sign(Set&s,V centre,V U,V D,const char* text,V bg,V ink,int style,bool powered,float rim){
    V a=centre-(U+D)*.5;
    Signature sig={a,U/dot(U,U),D/dot(D,D),bg,ink,powered,rim,style,{}};
    auto str=CFStringCreateWithCString(nullptr,text,kCFStringEncodingUTF8);
    for(int i=0;i<CFStringGetLength(str);i++){
        int c=CFStringGetCharacterAtIndex(str,i),variant=style==1?1:0,key=c+variant*65536;
        if(!table.count(key)){
            int n=cache.size();table[key]=n;cache.emplace_back();cache.back().build(c,variant);
        }
        sig.gs.push_back(table[key]);
    }
    CFRelease(str);
    int j=panels.size();panels.push_back(std::move(sig));
    s.surf(centre,U*.5,D*.5,M(bg,GLYPH,j,0));
}
V readSign(int index,V p,float& glow){
    const Signature&a=panels[index];
    float u=dot(p-a.o,a.u),v=dot(p-a.o,a.v);
    if(dot(a.u,a.u)>dot(a.v,a.v))swap(u,v);
    float f=min({u,v,1-u,1-v});
    bool vertical=dot(a.u,a.u)>dot(a.v,a.v);
    u=clamp(u*float(a.gs.size()),0.f,float(a.gs.size())-.0001f);
    const auto&g=cache[a.gs[int(u)]];
    float d=vertical?g.at(v,fract(u)):g.at(fract(u),v);
    float mask=ss(-1.1f,1.1f,d);
    if(a.style==2)mask=ss(2.3f,.52f,abs(d))+.052f*mask;
    else if(a.style==3)mask=ss(-2.45,-.45,d);
    float r=a.rim>0?ss(a.rim+1.5f,a.rim-.1f,abs(d)):0;
    glow=(a.powered?1.f:0.f)+((a.style==2||a.style==3)?mask:0.f);
    V color=mix(a.bg,a.ink,mask)+V(.24,.156,.05)*r;
    if(a.style>=2)color+=a.ink*(.053f*expf(-abs(d)*.211f));
    return color;
}

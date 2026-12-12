// The credits above the two comparison pictures. Uses the local system font.
#include <CoreGraphics/CoreGraphics.h>
#include <CoreText/CoreText.h>
#include <cstdio>
#include <cstdlib>
#include <vector>
int main(int argc,char**argv){
    const int w=argc==2 ? std::atoi(argv[1]) : 1920;
    if(argc>2 || (w!=1920 && w!=3072 && w!=3840))return 2;
    const int h=w/8;
    std::vector<unsigned char> px(w*h*4);
    auto space=CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
    auto ctx=CGBitmapContextCreate(px.data(),w,h,8,w*4,space,kCGImageAlphaNoneSkipLast);
    if(!ctx)return 1;
    auto tint=[&](int r,int g,int b){CGContextSetRGBFillColor(ctx,r/255.,g/255.,b/255.,1);};
    tint(16,17,17);CGContextFillRect(ctx,CGRectMake(0,0,w,h));
    // Lay out the type in a 1920 x 240 design space. Rasterise at final size.
    CGContextScaleCTM(ctx,w/1920.,h/240.);
    CTFontRef face=CTFontCreateUIFontForLanguage(kCTFontUIFontEmphasizedSystem,90,nullptr);
    const void *keys[]={kCTFontAttributeName,kCTForegroundColorFromContextAttributeName};
    const void *values[]={face,kCFBooleanTrue};
    auto tags=CFDictionaryCreate(nullptr,keys,values,2,&kCFTypeDictionaryKeyCallBacks,&kCFTypeDictionaryValueCallBacks);
    auto print=[&](CFStringRef words,double y){
        auto a=CFAttributedStringCreate(nullptr,words,tags);
        auto line=CTLineCreateWithAttributedString(a);
        auto box=CTLineGetBoundsWithOptions(line,kCTLineBoundsUseGlyphPathBounds);
        double left=960.-CGRectGetMidX(box);
        tint(248,247,242);
        CGContextSetTextPosition(ctx,left,y-CGRectGetMidY(box));
        CTLineDraw(line,ctx);CFRelease(line);CFRelease(a);
    };
    // Core Graphics starts at the bottom. Each row is 120 design units high.
    print(CFSTR("Original"),180);
    print(CFSTR("GPT-6.3-Astra & C++ Render"),60);
    CGContextRelease(ctx);CGColorSpaceRelease(space);CFRelease(tags);CFRelease(face);
    for(int i=0;i<w*h;i++)for(int j=0;j<3;++j)px[3*i+j]=px[4*i+j];
    return fwrite(px.data(),1,w*h*3,stdout)==size_t(w*h*3)?0:2;
}

#pragma once
#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>
#include <CoreText/CoreText.h>
#include <algorithm>
#include <string>
#include <vector>
#include <cmath>
struct Letterpress {
 int w,h;
 std::vector<unsigned char> a;
 Letterpress(const char *text,const char *font,float size=196,float tracking=.08f) {
  auto str=[](const char*t){return CFStringCreateWithCString(nullptr,t,kCFStringEncodingUTF8);};
  auto word=str(text),name=str(font);
  auto face=CTFontCreateWithName(name,size,nullptr);
  float v=tracking*size;
  auto space=CFNumberCreate(nullptr,kCFNumberFloatType,&v);
  const void *keys[]={kCTFontAttributeName,kCTForegroundColorFromContextAttributeName,kCTKernAttributeName};
  const void *values[]={face,kCFBooleanTrue,space};
  auto spec=CFDictionaryCreate(nullptr,keys,values,3,&kCFTypeDictionaryKeyCallBacks,&kCFTypeDictionaryValueCallBacks);
  auto attr=CFAttributedStringCreate(nullptr,word,spec);
  auto line=CTLineCreateWithAttributedString(attr);
  auto b=CTLineGetBoundsWithOptions(line,kCTLineBoundsUseGlyphPathBounds);
  w=ceil(b.size.width)+8;h=ceil(b.size.height)+8;
  a.assign(w*h,0);
  auto cs=CGColorSpaceCreateDeviceGray();
  auto c=CGBitmapContextCreate(a.data(),w,h,8,w,cs,kCGImageAlphaNone);
  CGContextSetShouldSmoothFonts(c,false);
  CGContextSetShouldAntialias(c,true);
  CGContextSetGrayFillColor(c,1,1);
  CGContextSetTextPosition(c,4-b.origin.x,4-b.origin.y);
  CTLineDraw(line,c);
  CGContextRelease(c);CGColorSpaceRelease(cs);
  CFRelease(line);CFRelease(attr);CFRelease(spec);CFRelease(space);CFRelease(name);CFRelease(face);CFRelease(word);
 }
 float mask(float x,float y,float width,float aspect=1.f)const{
  float u=(.5f+x/width)*w-.5f,v=.5f*h+y*w/(width*aspect)-.5f;
  if(u<0.f||u>=w-1||v<0.f||v>=h-1)return 0.f;
  int i=int(u),j=int(v);u-=i;v-=j;
  auto p=&a[i+j*w];
  return ((p[0]*(1-u)+p[1]*u)*(1-v)+(p[w]*(1-u)+p[w+1]*u)*v)/255.f;
 }
};

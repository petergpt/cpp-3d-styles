#pragma once
#include "geometry.hx"
#include <CoreFoundation/CoreFoundation.h>
#include <CoreText/CoreText.h>
#include <CoreGraphics/CoreGraphics.h>
#include <unordered_map>
// Use only vector paths from the system font. Store flattened segments,
// scan-convert them with nonzero winding at native sign resolution.
struct Letter{
 struct Edge{P a,b;}; vector<Edge> edge;
 P pt,start;
 static constexpr int K=97;
 array<unsigned char,K*K> hits;
 void ln(P b){edge.push_back({pt,b});pt=b;}
 static void path(void* q,const CGPathElement* e){
  Letter &g=*(Letter*)q;
  auto v=[&](int i){return P{float(e->points[i].x),float(e->points[i].y)};};P a=g.pt;
  if(e->type==kCGPathElementMoveToPoint){g.start=g.pt=v(0);}
  if(e->type==kCGPathElementAddLineToPoint)g.ln(v(0));
  if(e->type==kCGPathElementAddQuadCurveToPoint)for(int j=1;j<=5;j++){float t=j*.2f;g.ln(mix(mix(a,v(0),t),mix(v(0),v(1),t),t));}
  if(e->type==kCGPathElementAddCurveToPoint)for(int j=1;j<=7;j++){float t=j/7.f;g.ln(a*sq(1-t)*(1-t)+v(0)*(3*sq(1-t)*t)+v(1)*(3*(1-t)*sq(t))+v(2)*(t*sq(t)));}
  if(e->type==kCGPathElementCloseSubpath)g.ln(g.start);
 }
 void make(char16_t c){
  hits.fill(0);static CTFontRef font=CTFontCreateWithName(CFSTR("STHeitiSC-Medium"),K,nullptr);
  CGGlyph glyph;UniChar ch=c;if(!CTFontGetGlyphsForCharacters(font,&ch,&glyph,1))return;
  auto p=CTFontCreatePathForGlyph(font,glyph,nullptr);if(!p)return;
  CGPathApply(p,this,path);auto r=CGPathGetPathBoundingBox(p);CGPathRelease(p);
  float a=(K-5)/max(r.size.width,r.size.height);P bias={float(r.origin.x+r.size.width*.5),float(r.origin.y+r.size.height*.5)};
  for(int j=0;j<K;j++){
   float y=(K*.5f-j-.5f)/a+bias.y;
   vector<std::pair<float,int>> cuts;
   for(auto&e:edge)if((e.a.y>y)!=(e.b.y>y))cuts.push_back({e.a.x+(e.b.x-e.a.x)*(y-e.a.y)/(e.b.y-e.a.y),e.a.y>y?1:-1});
   std::sort(cuts.begin(),cuts.end());int winding=0;
   for(int i=0,q=0;i<K;i++){
    float x=(i+.5f-K*.5f)/a+bias.x;
    while(q<cuts.size()&&x>cuts[q].first)winding+=cuts[q++].second;
    hits[j*K+i]=(winding!=0);
   }
  }
  edge.clear();
 }
};
struct Inscription{std::u16string line;bool vertical;V base,ink;};
struct Signs{
 vector<Inscription> panels;std::unordered_map<char16_t,Letter> font;
 void hang(Geometry&g,V q,V x,V y,std::u16string line,V panel,V ink,bool vertical=false){
  int index=panels.size();
  panels.push_back({line,vertical,panel,ink});
  for(auto j:line)if(!font.count(j))font[j].make(j);
  g.rect(q,x*.5f,-y*.5f,Mat(SEAM,panel,index));
 }
 V read(int index,P uv)const{
  auto&s=panels[index];if(s.vertical)std::swap(uv.x,uv.y);
  uv=(uv-P{.5f,.5f})*(1.105f)+P{.5f,.5f};if(uv.x<=0||uv.x>=1||uv.y<=0||uv.y>=1)return s.base;
  float f=uv.x*s.line.size();auto &c=font.at(s.line[int(f)]);int a=int(frac(f)*Letter::K),b=int(uv.y*Letter::K);if(s.vertical)std::swap(a,b);
  return c.hits[a+b*Letter::K]?s.ink:s.base;
 }
}signs;

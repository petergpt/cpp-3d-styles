#pragma once
#include "raster.h"
#include "utility.h"
#include "blur.h"
#include "props.h"
#include "lettering.h"
bool present=false,insert=false;
float seconds=0,beat=0,mechanism=0;
// The window is a second optical surface in front of the watch crystals.
Set glass,crystals;
const V lowSun=unit(V(-.82,.51,.79));
const V antique(.80,.53,.20),ivory(.86,.815,.65),redOx(.44,.033,.015),peacock(.019,.16,.16);
const M mahogany{V(.255,.086,.028),WOOD},teak{V(.39,.176,.063),WOOD},ebony{V(.076,.039,.021),WOOD},
    enamel{V(.8,.76,.58),ENAMEL},gold{V(.72,.39,.105),BRASS},bronze{V(.288,.136,.034),BRASS},leadwhite{V(.52,.60,.57),PAINT},concrete{V(.51,.51,.45),RENDER};
const V lampColor(1.f,.54f,.154f);
void trimframe(Set&s,V p,float w,float h,float b,float d,M m){
    for(int f:{-1,1}){
        s.box(p+X*(f*(w-b)*.5f),{b,h,d},m);
        s.box(p+Y*(f*(h-b)*.5f),{w-2*b,b,d},m);
    }
}
void pane(V p,float w,float h,float weight=.15f,float type=0,V a=X,V b=Y){
    glass.surf(p,a*(w*.5f),b*(h*.5f),M(V(.7,.9,.87),WINDOW_RAIN,weight,type));
}
void cablebow(Set&s,V a,V b,float fall,float thick,M m){
    s.cable(a,(a+b)*.5f-Y*(fall*2)+Z*.07,b,thick,m,17);
}
void pendant(Set&s,V p,float len,float size,float strength,int id=0){
    V q=p-Y*len;
    s.cyl(p,p-Y*.044,.058,iron);
    s.line(p,q,.006f,wire);
    s.cyl(q,q-Y*.09,.036,bronze,12);
    s.cyl(q-Y*.072,q-Y*.12,size*.49f,iron,24,size);
    s.cyl(q-Y*.117,q-Y*.129,size*.994f,brass,24);
    s.cyl(q-Y*.125,q-Y*.13,size*.92f,M(lampColor*2.6,GLOW),24);
    s.ell(q-Y*.146,{.042,.053,.042},M(lampColor*8,GLOW),14);
    s.light(q-Y*.212,lampColor*strength,.22f,1.72f);
}

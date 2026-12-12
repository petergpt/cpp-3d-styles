#pragma once
#include "hollow_litter.hx"
inline void clearHollow(Geometry&g,const TinFrame& tin,float frame){
 Recess::Pose pose(frame);
 int first=int(g.faces.size());
 Recess::Hand{g,tin,pose}.draw();
 Recess::Litter{g,tin,pose,first}.draw();
}

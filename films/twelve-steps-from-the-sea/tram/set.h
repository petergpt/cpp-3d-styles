#pragma once
#include "geometry.h"
void hotel(Set&s);
void baseShop(Set&s);
void city(Set&s);
void ground(Set&s);
void person(Set&s,V p,float a,float scale,int pose,int id,M robe,float speed=0,V grip={});
void pot(Set&s,V foot,float size,int seed,bool herb=false);
void compressor(Set&s,V p,float w,int seed);
void washing(Set&s,V a,float w,float length,M m,int seed,int mode);
void shadecloth(Set&s,V p,float w,float h,V col,int seed,bool live=false);
void lampWire(Set&s,V a,V b,float sag,float r,M m,int n=16);

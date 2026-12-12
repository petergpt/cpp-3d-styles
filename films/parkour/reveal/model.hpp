#pragma once
#include "../src/mesh.h"

// The normal, the two grid coordinates and the distance to the lens belong
// to each vertex. A surface pass never sees pixels from the final picture.
namespace study {
using pk::V;
struct Point {V p,n;float u=0,v=0;};
struct Facet {int a,b,c,material;};
struct Sculpt {
    std::vector<Point> points;
    std::vector<Facet> faces;
    void quad(int a,int b,int c,int d,int material){
        faces.push_back({a,b,d,material});faces.push_back({b,c,d,material});
    }
    void body(double frame);
    V skull,cuff[2],chest,seat;
    float size;
};
enum {skull=6,hair=7,ear=8,eye=9,fingers=10,metal=11};
void cranium(Sculpt&,float);
void gloves(Sculpt&,float);
}

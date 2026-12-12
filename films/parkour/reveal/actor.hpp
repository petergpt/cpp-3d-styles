// Read the exact sewn surfaces from the shot rig before perspective projection.
#include "model.hpp"
#include "../src/rig.h"
#include "../src/shirt.h"
#include "../src/jeans.h"
namespace study {
static thread_local Sculpt* target=nullptr;
static void addSheet(const pk::Vertex *src,int n,int m,int material){
    auto& scene=*target;
    int first=int(scene.points.size());
    // Only draw a subset of the parametric seams at screen resolution.
    // Every line follows the edges of the original subdivided surface.
    int everyU=std::max(1,(n+29)/30),everyV=std::max(1,(m+33)/34);
    for(int j=0;j<=m;j++)for(int i=0;i<=n;i++){
        int k=(n+1)*j+i;
        auto &pt=src[k];
        scene.points.push_back({pt.p,pt.c,float(i)/everyU,float(j)/everyV});
        if(i&&j){
            int a=first+k-n-2;
            scene.quad(a,a+1,a+n+2,a+n+1,material);
        }
    }
}
void Sculpt::body(double frame){
    static pk::Motion animation;
    points.reserve(700000);faces.reserve(1250000);
    int f=int(frame+.5);float sample=frame-f;
    auto p=animation.eval(f,sample);
    pk::Raster r(1,1);r.w=3840;r.h=2160;r.scale=2.4f;
    pk::Body costume(r,p,f,sample);
    skull=p[pk::head];cuff[0]=p[pk::rw];cuff[1]=p[pk::lw];
    chest=costume.sh;seat=costume.hp;size=p.size();
    target=this;
    pk::Raster::sink=addSheet;costume.render();pk::Raster::sink=nullptr;
    target=nullptr;
    cranium(*this,frame);
    if(f<107||f>=521)gloves(*this,frame);
}
}

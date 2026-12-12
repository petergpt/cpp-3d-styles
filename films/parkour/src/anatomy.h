#pragma once
// A constrained, camera-space inverse-kinematics pass. The film supplies
// one angle at a time. The guide is stronger in image X/Y than in depth.
// Each chain has a shared model-space length ratio. Its scale in the camera
// varies with distance. Neither end can move during this solve.
namespace anatomy {
struct Chain {int root,hinge,tip; float upper,lower;};
constexpr Chain chains[]={{ls,le,lw,198,184},{rs,re,rw,198,184},
                          {lhip,lk,la,271,263},{rhip,rk,ra,271,263}};
inline int run(int f){
 return f<107?0:f<257?1:f<335?2:f<465?3:f<484?4:5;
}
inline bool same(std::array<Pose,554>& take,int f,int g){
 return g>=0 && g<int(take.size()) && run(f)==run(g) && take[g].live();
}
// Intersect spheres around the root and contact. Of the possible bends,
// select the one whose projected hinge is nearest the observed elbow/knee.
inline V solve(V A,V E,V B,float upper,float lower){
 V axis=B-A; float r=axis.len(); if(r<=abs(upper-lower)+.001f)return E;
 axis=axis/r;
 float a=(r*r+upper*upper-lower*lower)/ (2*r);
 V pivot=A+axis*a; float reach=sqrtf(max(0.f,upper*upper-a*a));
 V plane=E-pivot;
 V pole=plane-axis*dot(axis,plane);
 if(pole.len2()<.01f)return pivot;
 V u=unit(pole)*reach, v=cross(axis,u);
 auto arm=[&](float t){return pivot+u*cosf(t)+v*sinf(t);};
 auto cost=[&](float t){
  V d=arm(t)-E;return sq(d.x)+sq(d.y)+.116f*sq(d.z)+.037f*sq(t*reach);
 };
 float best=0,c=cost(0);
 for(int i=-15;i<=15;++i){
  float t=.09f*i,score=cost(t);
  if(score<c){best=t;c=score;}
 }
 float step=.045f;
 for(int it=0;it<7;it++,step*=.5f){
  float l=cost(best-step),h=cost(best+step);
  if(l<c && l<h){c=l;best-=step;}else if(h<c){c=h;best+=step;}
 }
 return arm(best);
}
inline void conform(std::array<Pose,554>& take){
 for(auto b:chains){
  std::array<V,554> correction{};
  std::array<float,554> length{};
  float size=b.upper+b.lower;
  bool leg=b.hinge>=lk;
  for(int i=0;i<554;++i)if(take[i].live()){
   auto&p=take[i];
   length[i]=(dist(p[b.root],p[b.hinge])+dist(p[b.tip],p[b.hinge]))/size;
  }
  for(int f=0;f<554;++f)if(take[f].live()){
   auto&p=take[f];float k=p.size();
   V A=p[b.root],E=p[b.hinge],B=p[b.tip];
   // Smooth overshoot in apparent length, never a leap or a foot plant.
   float weight=0, local=0;
   for(int j=f-3;j<=f+3;j++)if(same(take,f,j)){
    float w=bell((j-f)/2.15f);
    weight+=w;local+=w*length[j]/take[j].size();
   }
   float s=mix(length[f],k*mix(local/weight,1.f,.26f),.53f);
   s=max(s,dist(A,B)*1.00015f/size);
   V ideal=solve(A,E,B,b.upper*s,b.lower*s);
   V d=(ideal-E)/k;
   // The outer cloth crease is a soft marker, not a bare anatomical joint.
   // Bound correction where the silhouette is accurately observed. Depth
   // has greater latitude, but must not invert the order of crossed limbs.
   float cap=leg?11.7f:9.8f;
   if(f<92||f>=516)cap*=.67f;
   V lateral=d.xy()/sqrtf(1.f+d.xy().len2()/sq(cap));
   float axial=leg?33.f:31.f;
   correction[f]=lateral+Z*(d.z/sqrtf(1.f+sq(d.z/axial)));
  }
  // Blend *corrections*, not recorded positions. Thus a hard impact stays
  // at the same instant, and there is no causal lag in a change of direction.
  for(int f=0;f<554;++f)if(take[f].live()){
   V delta{};float sum=0;
   for(int j=f-2;j<=f+2;j++)if(same(take,f,j)){
    float w=bell((j-f)/1.38f);
    delta+=correction[j]*w;sum+=w;
   }
   auto&p=take[f];p[b.hinge]+=delta*(p.size()/sum);
  }
  // Remove tracking chatter without applying a low-pass filter to the
  // trajectory. Minimise the change in acceleration, symmetrically in time.
  // A constant-velocity or ballistic arc incurs no cost. The robust weight
  // protects an intentional change of direction at an impact or snap turn.
  for (int iteration=0;iteration<6;++iteration){
   std::array<V,554> change{};
   for(int f=0;f<551;++f)if(take[f].live() && same(take,f,f+3)){
    V delta=take[f+3][b.hinge]-take[f+2][b.hinge]*3.f+
            take[f+1][b.hinge]*3.f-take[f][b.hinge];
    float cap=(leg?27.f:23.f)*take[f+1].size();
    V step=delta*(.0148f/sqrtf(1.f+delta.len2()/sq(cap)));
    change[f]+=step;change[f+1]-=step*3;
    change[f+2]+=step*3;change[f+3]-=step;
   }
   for(int f=0;f<554;f++)if(take[f].live())take[f][b.hinge]+=change[f];
  }
 }
}
} // namespace anatomy

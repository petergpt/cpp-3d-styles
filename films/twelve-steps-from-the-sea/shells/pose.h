#pragma once
struct Tilt {
 V c;float ca,sa,cb,sb,h;
 Tilt(V center,float a,float b,float z):c(center),ca(cosf(a)),sa(sinf(a)),cb(cosf(b)),sb(sinf(b)),h(z){}
 V rotate(V q)const{
  float y=q.y*cb-q.z*sb, z=q.y*sb+q.z*cb;
  return V(q.x*ca-z*sa,y,q.x*sa+z*ca);
 }
 V transform(V p)const{return c+rotate(p-c)+V(0.f,0.f,h);}
};
// Lowest stable centre of mass for each rigid valve with the liner, ribbon
// and labels as the supporting bed. Measured at the actual triangle positions.
inline void settleShells(World &w) {
 const Tilt swing[]={
  Tilt(V(-23.625152588f,-10.822246552f,11.026315689f),.031517576f,-.025727537f,-.890555322f),
  Tilt(V(20.816101074f,3.028891563f,9.272834778f),.034396484f,-.062336911f,-.598284364f)
 };
 int k=0;
 for(auto&m:w.meshes)if(m.mat==SHELL&&m.v.size()>1000){
  if(k>=12)exit(71);
  const auto&t=swing[k++/6];
  for(auto&v:m.v){v.p=t.transform(v.p);v.n=t.rotate(v.n);}
 }
 if(k!=12)exit(72);
}

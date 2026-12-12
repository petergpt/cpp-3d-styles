#pragma once
#include "math.hx"
enum Kind {
 WOOD,ROOT,MORTAR,GRANITE,GRASS,LEAF,FERN,SEAM,COAT,SKIN,HAIR,SHIRT,CLOTH,STRAW,
 UMBRA,ENAMEL,BRASS,LID,BLACK,GLOW,HOUSE,CEMENT,STORE,RAIL,RUBBER,ROAD,PAINT,
 BOAT,SAIL,SCUD,FIGURE,CHAISE,METAL,DROP
};
struct Mat{
 V a; float id=0;
 Kind k;
 Mat(Kind k=GRANITE,U c=0x888888,float seed=0):a(rgb(c)),id(seed),k(k){}
 Mat(Kind k,V c,float seed=0):a(c),id(seed),k(k){}
};
struct Vert {
 V p,n;P uv;float sway=0;
 Vert()=default;Vert(V p,V n,P uv={},float sway=0):p(p),n(n),uv(uv),sway(sway){}
};
struct Tri {Vert a,b,c; Mat m;};
struct Geometry {
 vector<Tri> faces;
 void tri(Vert a,Vert b,Vert c,Mat m){faces.push_back({a,b,c,m});}
 void tri(V a,V b,V c,Mat m){V n=unit(cross(b-a,c-a));tri({a,n,{0,0}},{b,n,{1,0}},{c,n,{.5,1}},m);}
 void quad(Vert a,Vert b,Vert c,Vert d,Mat m){tri(a,b,c,m);tri(a,c,d,m);}
 void quad(V a,V b,V c,V d,Mat m,P gain={1,1}){
  V n=unit(cross(b-a,c-a));quad({a,n,{}},{b,n,{gain.x,0}},{c,n,gain},{d,n,{0,gain.y}},m);
 }
 void rect(V c,V x,V y,Mat m,P gain={1,1}){quad(c-x-y,c+x-y,c+x+y,c-x+y,m,gain);}
 void brick(V c,V x,V y,V z,Mat m){
  rect(c+z,x,y,m);rect(c-z,-x,y,m);rect(c+x,y,z,m);rect(c-x,-y,z,m);rect(c+y,z,x,m);rect(c-y,-z,x,m);
 }
 void box(V c,V size,Mat m,float yaw=0){
  brick(c,orient(X*size.x*.5f,yaw),Y*size.y*.5f,orient(Z*size.z*.5f,yaw),m);
 }
 void stick(V a,V b,float r,Mat m,int k=5,float tip=-1,float sw0=0,float sw1=0){
  V z=unit(b-a),x=side(z),y=cross(z,x);if(tip<0)tip=r;
  Vert u,v;
  for(int j=0;j<=k;j++){
   float t=TAU*j/k;V n=x*cosf(t)+y*sinf(t);
   Vert p(a+n*r,n,{t,0},sw0),q(b+n*tip,n,{t,(b-a).len()},sw1);
   if(j)quad(u,p,q,v,m);u=p;v=q;
  }
 }
 void ell(V p,V sizes,Mat m,int k=12,V x=X,V y=Y,V z=Z){
  vector<Vert> a(k+1);int n=max(4,k/2);
  for(int j=0;j<=n;j++){
   float th=PI*(j/float(n)-.5f),r=cosf(th);
   Vert prev,old;
   for(int i=0;i<=k;i++){
    float b=TAU*i/k;V v{cosf(b)*r,sinf(th),sinf(b)*r};
    V q=v*sizes,w=v/sizes;Vert u{p+x*q.x+y*q.y+z*q.z,unit(x*w.x+y*w.y+z*w.z),{i/float(k),j/float(n)}};
    if(i&&j)quad(old,a[i],u,prev,m);
    old=a[i];a[i]=u;prev=u;
   }
  }
 }
 // sweep a bark tube with radial buttressing and non-circular growth rings
 struct Stem { V p;float r;float blow=0;};
 void tube(const vector<Stem>& v,Mat m,int k=12,float groove=.11f,float bulk=0.f){
  float arc=0,seed=m.id;
  V p=v[0].p,tan=unit(v[1].p-p),x=side(tan);
  vector<Vert>a(k+1);float f=1.f/max(v[0].r,.001f);
  for(int j=0;j<v.size();j++){
   auto&o=v[j];auto&b=v[max(0,j-1)];auto&c=v[min(int(v.size()-1),j+1)];
   V z=unit(c.p-b.p);float sl=(b.r-c.r)/max(.00001f,(c.p-b.p).len());
   x=unit(x-z*dot(x,z));V y=cross(z,x);
   arc+=(o.p-p).len();p=o.p;
   Vert prev,old;
   for(int i=0;i<=k;i++){
    float a0=TAU*i/k,theta=a0+groove*.64f*sinf(arc*f*1.3f+a0*3+seed);
    float d=1;
    if(groove>.0001f)d+=groove*(.52f*sinf(4*theta+seed+arc*f*.21f)+.69f*cosf(2*theta-seed)+.44f*sin(8*theta+1.7f*seed+arc*f*.62f)+.19f*cosf(11*theta+arc*f*.4f));
    V ray=x*cosf(theta)+y*sinf(theta),nn=ray;
    if(groove>.001f)nn+=(-x*sinf(theta)+y*cosf(theta))*(groove*.97f*sinf(theta*8+1.44f*seed+arc*.97f*f));
    Vert r{p+ray*(d*o.r)+x*(bulk*o.r*sq(cosf(theta))),unit(nn+z*sl),{a0/TAU,arc},o.blow};
    if(i&&j)quad(old,a[i],r,prev,m);old=a[i];a[i]=r;prev=r;
   }
  }
  if(v.back().r>.001f)for(int i=0;i<k;i++){Vert tip{v.back().p,a[i].n,{.5f,arc},v.back().blow};tri(tip,a[i],a[i+1],m);}
 }
 void curve(V a,V b,V c,V d,float w1,float w2,Mat m,int steps=10,int k=8,float groove=.07f,float sw=0){
  vector<Stem> v;
  for(int i=0;i<=steps;i++){float t=i/float(steps);v.push_back({cubic(a,b,c,d,t),mix(w1,w2,t),sw*t});}
  tube(v,m,k,groove);
 }
};
struct FaceRef{float inv=0,u=0,v=0;int k=-1;};
template<class Func>
inline void paint(V a,V b,V c,int W,int H,Func pixel){
 float lowx=min(a.x,min(b.x,c.x)),lowy=min(a.y,min(b.y,c.y)),highx=max(a.x,max(b.x,c.x)),highy=max(a.y,max(b.y,c.y));
 if(lowx>=W||lowy>=H||highx<0||highy<0)return;
 int x0=ceilf(max(0.f,lowx)),x1=min(W-1,int(highx)),y0=ceilf(max(0.f,lowy)),y1=min(H-1,int(highy));
 if(x1<x0||y1<y0)return;
 float bx=b.x-a.x,by=b.y-a.y,cx=c.x-a.x,cy=c.y-a.y,det=bx*cy-by*cx;
 if(abs(det)<.000001f)return;
 float f=1/det,ux=cy*f,uy=-cx*f,vx=-by*f,vy=bx*f;
 for(int j=y0;j<=y1;j++){
  float u=ux*(x0-a.x)+uy*(j-a.y),v=vx*(x0-a.x)+vy*(j-a.y);
  for(int i=x0;i<=x1;i++,u+=ux,v+=vx){
   if(u>=-.000005f&&v>=-.000005f&&u+v<=1.000005f)pixel(j*W+i,u,v);
  }
 }
}
struct Orth {
 V cen,light,x,y;
 float q,epsilon;
 int K;
 vector<float> depth;
 V pt(V p)const{p=p-cen;return {dot(p,x)*q+K*.5f,dot(p,y)*q+K*.5f,dot(p,light)};}
 Orth(const Geometry& g,int size,V centre,float width,V dir,bool skip=false,int first=0):cen(centre),light(unit(dir)),K(size),depth(K*K,-1.e7f){
  q=K/width;epsilon=.8f/q;
  x=unit(cross(abs(light.y)<.97f?Y:Z,light));y=cross(light,x);
  for(int id=first;id<g.faces.size();id++){
   const auto&t=g.faces[id];
   auto k=t.m.k;
   if(k==GLOW||k==HOUSE||k==STORE||k==BOAT||k==FIGURE||k==SCUD||k==DROP)continue;
   if(skip&&(k==LEAF||k==GRASS||k==FERN))continue;
   V a=pt(t.a.p),b=pt(t.b.p),c=pt(t.c.p);
   paint(a,b,c,K,K,[&](int i,float u,float v){depth[i]=max(depth[i],a.z+(b.z-a.z)*u+(c.z-a.z)*v);});
  }
 }
 float shadow(V p,float slope=1,int soft=0)const{
  V a=pt(p);
  if(a.x<2||a.y<2||a.x>K-3||a.y>K-3)return 1;
  int i=int(a.x),j=int(a.y);auto at=&depth[j*K+i];
  float z=a.z+epsilon*slope;
  auto read=[&](int k){return float(at[k]<z);};
  if(!soft)return read(0);
  float u=a.x-i,v=a.y-j;
  float r=mix(mix(read(0),read(1),u),mix(read(K),read(K+1),u),v);
  if(soft>1){
   float s=read(-1)+read(-K)+read(-2)+read(2)+read(K+2)+read(2*K+1)+read(2*K)+read(-K-1);
   r=(s+r*4)/12.f;
  }
  return r;
 }
 float vis(V p,float dist,float slope=1)const {
  V a=pt(p);if(a.x<1||a.y<1||a.x>K-2||a.y>K-2)return 1;
  float am=depth[int(a.y+.5f)*K+int(a.x+.5f)]-a.z-epsilon*slope;
  if(am<=0)return 1;
  return 1-bell(am/dist);
 }
};
struct Shadows{
 vector<Orth> all; V key; V o;float w;
 Shadows(const Geometry& g,int k,V centre,float width,V source,int n=6,int first=0):key(unit(source)),o(centre),w(width){
  all.reserve(n+1);all.emplace_back(g,k,centre,width,key,false,first);
  for(int i=0;i<n;i++){
   float a=2.39996f*i+.6f;
   V d=unit(polar(a)*1.f+Y*(.4f+1.4f*h1(i*31+73)));
   all.emplace_back(g,k/2,centre,width,d,i%2,first);
  }
 }
 float light(V p,V n)const{return all[0].shadow(p+n*(.62f*all[0].epsilon),.91f,1);}
 float ao(V p,V n,float dist)const{
  float total=0,v=0;
  V at=p+n*(1.3f*all[1].epsilon);
  for(int k=1;k<all.size();k++){
   auto &m=all[k];float a=max(0.f,dot(n,m.light))+.21f;
   total+=a;v+=m.vis(at,dist,1.15f)*a;
  }
  return v/total;
 }
};
struct Visible {
 const Camera& c;
 int W,H;
 vector<FaceRef> hits;
 Visible(const Camera& cc):c(cc),W(c.w),H(c.h),hits(W*H){}
 void draw(const Geometry&g,float sec,int first=0,int last=-1){
  if(last<0)last=int(g.faces.size());
  V wind={sinf(sec*1.2f)*.071f+.032f*cosf(sec*1.8f),.014f*cosf(sec*1.93f),.026f*cosf(sec*1.03f)};
  auto project=[&](const Vert&v){
   V p=v.p;
   if(v.sway){
    float t=p.x*5.2f+p.z*4-p.y*6.7f+sec*3;
    p+=v.sway*(wind+V{.022f,.019f,-.018f}*sinf(t)+V{.006f,-.008f,.011f}*sinf(t*2.2f));
   }
   auto a=c.project(p);a.x-=.5f;a.y-=.5f;return a;
  };
  for(int k=first;k<last;k++){
   const auto&t=g.faces[k];
   if(t.m.k==BLACK&&t.m.id==933)continue; // hidden volume in the shadow atlas
   V a=project(t.a),b=project(t.b),d=project(t.c);
   if(min(a.z,min(b.z,d.z))<.012f){
    // Clip the two long street edges that pass behind the travelling lens.
    // Reproject the basis weights with the new corners so the boundary never
    // exposes clear sky or shifts the pattern on the rain-darkened granite.
    if(max(a.z,max(b.z,d.z))<=.012f)continue;
    struct Corner{V p;float u,v,z;};
    Corner ring[3]={{t.a.p,0,0,a.z},{t.b.p,1,0,b.z},{t.c.p,0,1,d.z}};
    Corner crop[5];int count=0;
    for(int j=0;j<3;j++){
     auto A=ring[(j+2)%3],B=ring[j];
     if((A.z<.012f)!=(B.z<.012f)){
      float z=(.012f-A.z)/(B.z-A.z);
      crop[count++]={mix(A.p,B.p,z),mix(A.u,B.u,z),mix(A.v,B.v,z),.012f};
     }
     if(B.z>=.012f)crop[count++]=B;
    }
    for(int j=0;j<count;j++){
     auto &e=crop[j];e.p=c.project(e.p)-V{.5f,.5f,0};e.p.z=1/e.z;
     e.u*=e.p.z;e.v*=e.p.z;
    }
    for(int j=2;j<count;j++){
     auto A=crop[0],B=crop[j-1],C=crop[j];
     paint(A.p,B.p,C.p,W,H,[&](int i,float u,float v){
      float w=1-u-v,inv=w*A.p.z+u*B.p.z+v*C.p.z;
      if(inv>hits[i].inv)hits[i]={inv,w*A.u+u*B.u+v*C.u,w*A.v+u*B.v+v*C.v,k};
     });
    }
    continue;
   }
   a.z=1/a.z;b.z=1/b.z;d.z=1/d.z;
   paint(a,b,d,W,H,[&](int i,float u,float v){
    float inv=a.z+(b.z-a.z)*u+(d.z-a.z)*v;
    if(inv>hits[i].inv)hits[i]={inv,u*b.z,v*d.z,k};
   });
  }
 }
};

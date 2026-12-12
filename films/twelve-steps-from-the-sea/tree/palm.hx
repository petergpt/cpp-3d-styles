#pragma once
#include "holding.hx"
// A single skin over the thenar eminence, thumb web, four metacarpals and
// flexed digits. Dimensions are in the tin's local millimetres. Construct
// the rest surface once. The two hands are posed separately at exposure.
struct Palm {
 struct Node {V p,n;float open;};
 vector<Node> nodes;
 vector<array<int,3>> faces;
 static constexpr float step=.807f;
 static constexpr int nx=149,ny=243,nz=126;
 static constexpr V low{25.f,-66.f,-34.f};
 static constexpr int row=nx,layer=ny*nx;
 static int index(int x,int y,int z){return x+nx*y+layer*z;}
 static V point(int x,int y,int z){return low+V{float(x),float(y),float(z)}*step;}
 vector<float> field;
 float fieldAt(V p)const{
  V t=(p-low)/step;
  int x=floorf(t.x),y=floorf(t.y),z=floorf(t.z);
  if(unsigned(x)>=nx-1||unsigned(y)>=ny-1||unsigned(z)>=nz-1)return 24;
  float u=t.x-x,v=t.y-y,w=t.z-z;
  int i=index(x,y,z);
  auto flat=[&](int k){return mix(mix(field[k],field[k+1],u),mix(field[k+row],field[k+row+1],u),v);};
  return mix(flat(i),flat(i+layer),w);
 }
 V normal(V p,float d=.85f)const{
  auto slope=[&](V k){return fieldAt(p+k*d)-fieldAt(p-k*d);};
  return unit({slope(X),slope(Y),slope(Z)});
 }
 static float smoothMin(float r,float d,float k){
  float t=max(0.f,1-abs(r-d)/k);
  return min(r,d)-.25f*k*sq(t);
 }
 // A tapered, elliptical section with round ends. Blend each compartment
 // independently. No hard rings at the knuckles or the base of the thumb.
 void sweep(V a,V b,float r0,float r1,V axes,float k){
  float r=max(r0,r1)+k+3;
  auto grid=[&](V q){return (q-low)/step;};
  V hi=grid(pmax(a,b)+axes*r),lo=grid(-pmax(-a,-b)-axes*r);
  V inv=white/axes;V L=(b-a)*inv;
  float len=L.len(),den=1/max(.0001f,L.len2()),slope=(r1-r0)/max(len,.001f);
  float taper=slope*1.f/sqrtf(max(.1f,1-slope*slope));
  for(int z=max(0,int(lo.z));z<=min(nz-1,int(hi.z));z++){
   for(int y=max(0,int(lo.y));y<=min(ny-1,int(hi.y));y++){
    for(int x=max(0,int(lo.x));x<=min(nx-1,int(hi.x));x++){
     V d=(point(x,y,z)-a)*inv;
     float h=dot(d,L)*den;
     float t=sat(h+(d-L*h).len()*taper/max(len,.001f));
     float dist=(d-L*t).len()-mix(r0,r1,t);
     auto&v=field[index(x,y,z)];
     v=smoothMin(v,dist,k);
    }
   }
  }
 }
 static float tin(V p){
  float x=abs(p.x)-63.7f,y=abs(p.y)-35.33f;
  float d=sqrtf(sq(max(0.f,x))+sq(max(0.f,y)))+min(max(x,y),0.f)-10.36f;
  float z=abs(p.z-17.49f)-17.63f;
  float r=1.63f;
  d+=r;z+=r;
  return sqrtf(sq(max(0.f,d))+sq(max(0.f,z)))+min(max(d,z),0.f)-r;
 }
 static V thumbAxis(){return unit(V{-19.52f,-12.16f,1.61f});}
 static V thumbN(){
  V a=thumbAxis(),n=unit(V{.155f,-.263f,1});
  return unit(n-a*dot(a,n));
 }
 static V thumbX(){return unit(cross(thumbAxis(),thumbN()));}
 static V thumbBase(){return {77.42f,38.74f,41.19f};}
 void model(){
  field.assign(nx*ny*nz,36.f);
  sweep({110,104,-4.7f},{104.9f,66.75f,-4.6f},22.15f,23.6f,{1.069f,1,.804f},1.7f);
  sweep({105,63,-3.1f},{99.57f,34.1f,-3.1f},21.87f,21.74f,{1.121f,1,.975f},7.74f);
  sweep({99.7f,31,-3.71f},{92.41f,3.5f,-4.7f},21.49f,19.73f,{1.098f,1,1.058f},9.37f);
  sweep({95.45f,15.5f,-2.73f},{90.f,-4.7f,-4.66f},19.1f,17.22f,{1.01f,1,1},6.38f);
  // Palm crossing beneath the tin, hollow of the hand and the pad of
  // the little finger, where the underside of the rolled edge takes load.
  sweep({88,46,-8.51f},{77.6f,11.38f,-10.08f},13.7f,16.9f,{1.281f,1,.748f},7.71f);
  sweep({102.58f,52.31f,6.1f},{94.8f,30.37f,9.1f},14.92f,13.84f,{.981f,1,.975f},12.82f);
  // The oblique adductor and the curved first web between thumb and index.
  sweep({104.4f,63,4.98f},{96.34f,50.18f,17.75f},12.53f,13.83f,{1,.995f,1},11.37f);
  sweep({95.7f,51.39f,18.01f},{87.49f,44.7f,31.76f},12.82f,10.67f,white,6.31f);
  sweep({93.32f,39.6f,15.17f},{86.63f,23.08f,15.02f},9.54f,8.44f,{.919f,1,1},7.8f);
  sweep({88.57f,45.8f,30.3f},{78.65f,39.62f,39.59f},10.58f,9.75f,white,4.65f);
  sweep({79.54f,39.93f,39.69f},{73.72f,36.3f,41.56f},9.77f,9.65f,{1,1,.956f},3.24f);
  sweep({74.38f,36.81f,41.38f},{65.02f,31.26f,42.62f},9.04f,8.84f,{1,1,.889f},2.7f);
  sweep({66.13f,31.91f,42.41f},{62.52f,29.43f,42.16f},8.66f,7.56f,{1,1,.911f},2.44f);
  // Index curls around the far corner. The other three digits are offset
  // in height and their fingertips wrap further beneath the base.
  sweep({95.11f,20.2f,10.34f},{89.39f,-2.84f,11.71f},10.41f,9.58f,{.973f,1,1},6.71f);
  sweep({89.61f,-2.52f,11.49f},{84.53f,-19.57f,14.87f},9.22f,8.34f,{1,1,.991f},3.6f);
  sweep({84.67f,-19.32f,14.81f},{82.37f,-29.42f,15.37f},8.52f,7.841f,{1,1,1},2.44f);
  sweep({82.17f,-30.41f,15.66f},{77.63f,-40.28f,15.39f},7.82f,7.17f,white,2.23f);
  sweep({77.37f,-40.38f,15.39f},{70.36f,-47.8f,14.69f},7.17f,6.91f,white,2.35f);
  sweep({70.2f,-47.35f,14.66f},{65.04f,-50.87f,13.74f},6.86f,5.71f,white,2.42f);
  for(int k=0;k<3;k++){
   float x=99.f-13.57f*k,m=1-.103f*k,z=-2.93f-4.83f*k,dy=9.7f*k;
   sweep({x,13,z},{x-3.8f,-17+dy*.21f,z+.71f},9.52f*m,8.94f*m,white,5.24f);
   sweep({x-3.81f,-17+dy*.21f,z+.71f},{x-9.47f,-35+dy*.53f,z+1.87f},8.89f*m,7.99f*m,white,2.73f);
   sweep({x-9.63f,-35.1f+dy*.53f,z+1.71f},{x-18.26f,-47.f+dy*.692f,z+.46f},7.98f*m,7.26f*m,white,2.67f);
   sweep({x-18.38f,-47+dy*.692f,z+.42f},{x-31.17f,-51.2f+dy,z+.82f},7.11f*m,5.91f*m,{1,1,.957f},2.29f);
  }
  for(int z=0;z<nz;z++)for(int y=0;y<ny;y++)for(int x=0;x<nx;x++){
   float&d=field[index(x,y,z)];if(d>4.2f)continue;
   V p=point(x,y,z);
   float edge=tin(p);
   d=-smoothMin(-d,edge+.19f,1.41f);
   if(abs(d)>3.f)continue;
   float joints=N(p*.829f);
   float length=dot(p-thumbBase(),thumbAxis()),side=dot(p-thumbBase(),thumbX());
   float finger=ss(32,42,p.z)*ss(19,9,abs(side))*ss(14,3,abs(length));
   float g=length-.03f*sq(side)+.156f*joints+.127f*sine(.76f*side);
   float wrinkles=.281f*pulse((g-1.41f)/.632f)+.268f*pulse((g+1.14f-.23f*side)/.588f)+.212f*pulse((g+3.17f)/.77f);
   float cord=0;
   for(int j=0;j<3;j++){
    float ray=p.x-(90.1f+8.43f*j+.273f*p.y-.00057f*sq(p.y));
    cord+=pulse(ray/(2.13f+.32f*j))*(.587f-.084f*j);
   }
   cord*=ss(3,15,p.z)*ss(-3,19,p.y)*ss(88,55,p.y);
   d+=(finger*wrinkles-cord+.034f*joints+.117f*fb(p*.147f,3))*ss(-.05f,1.61f,edge);
  }
 }
 // Dual cells avoid the diagonal ridges of a stitched stack of cylinders.
 void mesh(){
  vector<int> vertex(nx*ny*nz,-1);
  constexpr int e[]={1,row,layer};
  int off[]={0,1,row,row+1,layer,layer+1,layer+row,layer+row+1};
  for(int z=1;z<nz-2;z++)for(int y=1;y<ny-2;y++)for(int x=1;x<nx-2;x++){
   int i=index(x,y,z);
   if(abs(field[i])>3.14f)continue;
   int mask=0;
   for(int j=0;j<8;j++)if(field[i+off[j]]<0)mask|=1<<j;
   if(!mask||mask==255)continue;
   V sum;int count=0;
   for(int j=0;j<8;j++)for(int axis=0;axis<3;axis++){
    if(j&(1<<axis))continue;
    int k=j+(1<<axis);
    if(((mask>>j)&1)==((mask>>k)&1))continue;
    float a=field[i+off[j]],b=field[i+off[k]];
    V p{float(j&1),float((j>>1)&1),float((j>>2)&1)};
    sum+=p+(axis==0?X:axis==1?Y:Z)*(a/(a-b));count++;
   }
   V p=point(x,y,z)+sum*(step/count);V n=normal(p);
   vertex[i]=int(nodes.size());nodes.push_back({p,n,1});
   for(int j=0;j<3;j++){
    if((field[i]<0)==(field[i+e[j]]<0))continue;
    int a=e[(j+1)%3],b=e[(j+2)%3];
    int A=vertex[i],B=vertex[i-a],C=vertex[i-a-b],D=vertex[i-b];
    if(min(min(A,B),min(C,D))<0)continue;
    if(field[i]>=0)std::swap(B,D);
    faces.push_back({A,B,C});faces.push_back({A,C,D});
   }
  }
  for(auto&v:nodes){
   V p=v.p,n=v.n;
   V x=side(n),y=unit(cross(n,x));float light=0;
   for(int j=0;j<16;j++){
    float t=j*2.39996f,r=sqrtf((j+.367f)/16.f);
    V d=n*sqrtf(1-r*r)+(x*cosf(t)+y*sinf(t))*r;
    float unblocked=1;
    for(float h:{1.62f,3.53f,6.26f,10.45f,16.79f,24.06f}){
     V s=p+n*.27f+d*h;
     float a=min(fieldAt(s),tin(s));
     unblocked=min(unblocked,ss(-.41f,.13f*h,a));
    }
    light+=unblocked;
   }
   v.open=light*(1.f/16);
  }
 }
 Palm(){model();mesh();}
};

#pragma once
#include "hollow_hand.hx"
namespace Recess {
inline P turn(P p,float a){return {p.x*cosf(a)-p.y*sinf(a),p.y*cosf(a)+p.x*sinf(a)};}
// A working plane in millimetres. Below a blade is the set of blades already
// laid down. Above it is the actual lower surface of the animated hand.
struct Envelope{
 static constexpr int nx=246,ny=242;
 vector<float> below,above;
 Envelope():below(nx*ny,0.f),above(nx*ny,200.f){}
 static V cell(V p){return p+V{122.f,72.f,0};}
 void stamp(V a,V b,V c,bool lower){
  a=cell(a);b=cell(b);c=cell(c);
  paint(a,b,c,nx,ny,[&](int i,float u,float v){
   float z=a.z+(b.z-a.z)*u+(c.z-a.z)*v;
   if(lower)below[i]=max(below[i],z);else above[i]=min(above[i],z);
  });
 }
 float get(P p,bool under)const{
  const auto&field=under?below:above;
  float x=std::clamp(p.x+122.f,0.f,nx-1.01f),y=std::clamp(p.y+72.f,0.f,ny-1.01f);
  int i=int(x),j=int(y),k=i+j*nx;
  float v=mix(mix(field[k],field[k+1],x-i),mix(field[k+nx],field[k+nx+1],x-i),y-j);
  if(!under)v=min(v,min(min(field[k],field[k+1]),min(field[k+nx],field[k+nx+1]))+.61f);
  return v;
 }
 void hand(const Geometry&scene,const TinFrame&t,int start){
  auto local=[&](V p){p=(p-t.o)*1000.f;return V{dot(p,t.x),-dot(p,t.z),dot(p,t.y)};};
  for(int i=start;i<scene.faces.size();i++){
   auto &f=scene.faces[i];
   if(f.m.k!=SKIN)continue;
   stamp(local(f.a.p),local(f.b.p),local(f.c.p),false);
  }
  // Continue the pressure smoothly just outside a pad. A sparse cap with
  // a hard step at a silhouette lets a small triangle spear between samples.
  // This two-pass distance transform bounds the slope of that contact.
  for(int pass=0;pass<2;pass++){
   int dx=pass?1:-1,dy=dx*nx;
   for(int row=1;row<ny-1;row++)for(int col=1;col<nx-1;col++){
    int y=pass?ny-1-row:row,x=pass?nx-1-col:col,k=x+nx*y;
    float adjacent=min(above[k+dx],above[k+dy])+.483f;
    float diagonal=min(above[k+dy-dx],above[k+dy+dx])+.683f;
    above[k]=min(above[k],min(adjacent,diagonal));
   }
  }
 }
};
struct Blade {
 P a,b;
 float half;
 U dye;
 float curve,curl; // centreline curvature and transverse bend
 int finger=-1;
 float first=0,last=0,angle=0;
 P rest={};
 bool falls=false;
};
struct Litter:Model {
 const Pose &pose;
 Envelope bed;
 float time;
 Litter(Geometry&g,const TinFrame&e,const Pose&p,int start):Model{g,e},pose(p),time(p.frame){
  if(time>16&&time<79)bed.hand(g,e,start);
 }
 // Unwrap the near hem, the vertical side and the stone beneath. Arc length
 // is continuous over the lip, even for a blade straddling two surfaces.
 V wrap(V a)const{
  float x=a.x,v=a.y,h=a.z;
  float q=std::clamp(x,-73.f,73.f);
  float y=max(-44.7f,min(45.66f,v));
  float top=tin.height(q,y);
  // The lid has two rolled edges. The blade bridges the trough just before
  // the outer lip, bending about a larger radius than the corroded bead.
  float over=ss(40.05f,45.66f,v);
  top=mix(top,max(top,42.33f+.15f*N(x*.19f,4.61f)),over);
  float sideEdge=73.69f-ss(34.f,45.f,abs(v))*4.21f;
  float side=max(0.f,abs(x)-sideEdge);
  float near=max(0.f,v-45.66f);
  if(near>0||side>0){
   float off=sqrtf(near*near+side*side);
   float sn=near/off,cs=copysignf(side/off,x),r=3.47f;
   // A higher, more tightly crumpled layer must travel farther before
   // it turns down. Add its own radius to the arc length as well as its
   // world position, so the uppermost tissue cannot stretch at the lip.
   float radius=r+h;
   float theta=min(.5f*PI,off/radius);
   float face=max(0.f,off-.5f*PI*radius);
   float gnd=mix(-.6f,siltHeight(x,max(0.f,3.6f+.76f*(v-88.f)))+.32f,sn);
   float hei=top-r+radius*cosf(theta)-face;
   float bow=.113f*face*ss(0,16,face)*(1-ss(19,34,face));
   float out=radius*sinf(theta)+bow;
   float high=hei;
   if(hei<gnd+3.27f){
    float foot=gnd+3.27f-hei,u=min(PI*.5f,foot/3.27f);
    out+=3.27f*(1.f-cosf(u))+max(0.f,foot-PI*1.635f)-min(h,3.12f)*(1-cosf(u));
    high=gnd+3.27f*(1.f-sinf(u))+min(h,5.64f)*sinf(u);
   }
   float dst=v+sn*(out-off);
   if(dst>45.7f)high=max(high,siltHeight(x,dst-46.1f)+.23f);
   return {x+cs*(out-off),dst,high};
  }
  if(v< -43.f)top+=.36f*abs(v+43.f);
  return {x,v,top+h};
 }
 float ceiling(P p)const{
  if(abs(p.x)>77||p.y>45||p.y< -45)return 100.f;
  return max(.094f,bed.get(p,false)-tin.height(p.x,p.y)-.33f);
 }
 void blade(const Blade &leaf,int id){
  constexpr int L=53,K=20,H=K/2,S=K+1;
  float seed=1.6721f*id+1.46f;
  P axis=leaf.b-leaf.a;
  float length=axis.len(),yaw=atan2f(axis.y,axis.x);
  float pick=0,load=0,go=0,toss=0,flying=0,settle=0,rotateBy=0;
  float lift=0;
  P contact={},origin={},offset={},padAt={};
  int knot=0;
  if(leaf.finger>=0){
   auto pad=[&](float t){return Pose(t).digit[leaf.finger].p[3].xy();};
   P start=pad(leaf.first),delta=start-leaf.a;
   float where=sat((axis.x*delta.x+axis.y*delta.y)/(length*length));
   knot=std::clamp(int(std::round(where*L)),1,L-1);
   pick=knot/float(L);
   origin=mix(leaf.a,leaf.b,pick);
   float held=std::clamp(time,leaf.first,leaf.last);
   go=ss(leaf.first,leaf.last,time);
   float coast=leaf.falls?10.06f+.71f*(id%3):5.33f+.62f*(id%5);
   float after=time-leaf.last;
   settle=ss(0.f,coast,after);
   load=ss(leaf.first-1.21f,leaf.first+1.62f,time)*(1-ss(leaf.last-.71f,leaf.last+1.33f,time));
   toss=ss(leaf.first,leaf.first+4.7f,time)*(1-ss(leaf.last,leaf.last+coast,time));
   flying=sinf(PI*settle);
   float late=ss(leaf.first+1.42f,leaf.last+2.34f,time);
   float diff=leaf.angle-yaw;
   diff-=TAU*floorf(diff/TAU+.5f);
   rotateBy=diff*late+.14f*sin(PI*go)*sinf(seed);
   rotateBy+=.088f*flying*sinf(4.8f*settle+seed);
   padAt=pad(held);
   contact=padAt+turn(origin-start,rotateBy);
   P end=leaf.rest;
   float loose=settle;
   if(leaf.falls){
    // A damp stem sticks to the rolled edge while its free half keeps
    // moving. Gravity takes over when the weight clears the bead.
    loose=.223f*ss(0,.53f,settle)+.777f*ss(.19f,1.f,settle);
   }
   contact=mix(contact,end,loose);
   contact=contact+P{-.91f*flying,1.43f*flying*cosf(seed)};
   lift=flying*(leaf.falls?5.93f:2.41f);
   offset=contact-origin;
  }
  // Integrate the spine out from the spot beneath the pad. Each segment
  // retains its rest length. The wet end lags before the stem turns and
  // the freed tip rings down independently after it leaves the finger.
  array<V,L+1> spine;
  auto heading=[&](float u){
   float d=u-pick,lag=abs(d)*(.47f+.22f*cosf(seed));
   float theta=yaw+rotateBy+leaf.curve*(u-.5f)+.047f*sinf(11*u+seed);
   theta-=toss*lag*(1.06f-go)*rotateBy;
   theta+=.18f*toss*d*sinf(5.f*u+seed+go*4.17f);
   theta+=.157f*flying*d*cosf(6.23f*settle+seed);
   if(leaf.falls)theta+=.47f*d*toss*cosf(4.69f*go+seed)+.33f*flying*d*sinf(5.1f*u+seed);
   return theta;
  };
  auto tangent=[&](float u){
   float d=u-pick;
   float theta=heading(u);
   float pitch=.124f*cosf(u*6.13f+seed)+.066f*sinf(14.17f*u+seed);
   pitch+=.38f*powf(max(0.f,2*u-1.f),5.26f)*(.67f+.32f*sinf(seed));
   pitch+=toss*d*(.41f+.61f*sinf(6.f*d+go*3.41f+seed));
   pitch+=.58f*flying*d*sinf(4.1f*settle+seed);
   return V{cosf(theta)*cosf(pitch),sinf(theta)*cosf(pitch),sinf(pitch)}*(length/L);
  };
  P a=mix(leaf.a,leaf.b,pick)+offset;
  spine[knot]={a.x,a.y,.39f+lift};
  for(int j=knot+1;j<=L;j++)spine[j]=spine[j-1]+tangent((j-.5f)/L);
  for(int j=knot-1;j>=0;j--)spine[j]=spine[j+1]-tangent((j+.5f)/L);
  array<V,(L+1)*S> sheet,world,rest;
  array<float,(L+1)*S> low,high;
  float tear1=.113f+.71f*h1(id*149+23),tear2=.15f+.69f*h1(id*223+47);
  for(int j=0;j<=L;j++){
   float u=j/float(L),angle=heading(u),d=u-pick;
   P side{-sinf(angle),cosf(angle)};
   float flare=powf(max(.00001f,sinf(PI*u)),.655f+.093f*cosf(seed))*(1.09f-.246f*u);
   for(int k=0;k<S;k++){
    float v=(k-H)/float(H),r=abs(v),sign=v>0?1.f:-1.f;
    float freckles=N(47.f*u+seed,2.71f*v);
    float taper=1.f-.33f*g((u-(v>0?tear1:tear2))/.016f)*ss(.25f,1.f,r);
    taper-=.27f*g((u-(v>0?.81f-.41f*tear2:.49f+.43f*tear1))/.026f)*ss(.36f,1.f,r);
    taper*=.985f+.063f*r*freckles+.071f*sinf(8.8f*u+seed)*v+.051f*sin(21.f*u+seed);
    float rot=ss(.48f,.96f,freckles+.13f*N(21*u+seed,5.4f*v))*.41f;
    taper*=1.f-rot*ss(.63f,1.f,r);
    float width=leaf.half*flare*taper;
    float arc=leaf.curl*(.73f+.33f*sinf(6.16f*u+seed))+.22f*sq(sinf(u*8.24f+seed));
    arc+=.39f*toss*(.51f+.49f*sin(4.73f*u+seed+go*6.5f));
    float twist=.16f*sinf(7.1f*u+seed)+.07f*cosf(12.47f*u-seed);
    twist+=d*toss*.61f*cosf(4.2f*go+seed)+.62f*flying*sinf(seed+settle*4.93f);
    if(leaf.falls)twist+=.44f*d*sinf(4.35f*u+seed)+.89f*flying*d*cosf(5.62f*u+seed);
    if(id==15)twist+=.59f*ss(.41f,.83f,u)*(1-.38f*settle);
    float q=arc*r;
    float tilt=twist+sign*q*.5f;
    float radius=width*v*(abs(q)<.001f?1:sinf(.5f*q)/(.5f*q));
    P pos=spine[j].xy()+side*(radius*cosf(tilt));
    float wy=radius*sinf(tilt);
    float waviness=.39f*flare*r*(.61f*freckles+sin(seed+23.f*u+.91f*v))+.11f*N(24*u,7*v+seed);
    float rib=.18f*flare*g(v/.109f);
    float z=spine[j].z+wy+waviness+rib+.45f*flare;
    rest[j*S+k]={pos.x,pos.y,z};
    if(leaf.falls){
     float lag=ss(41.5f,66.f,pos.y);
     float free=lag*(.31f+.69f*ss(.12f,.62f,u));
     z+=free*(1.74f+3.45f*toss+2.91f*flying)*(.71f+.28f*sinf(5.47f*u+seed+3.f*go));
     pos.x+=free*(3.72f*toss*sinf(3.78f*go+seed)+5.16f*flying*sin(5.7f*settle+seed));
    }
    float packing=.245f+.187f*ss(-24.f,-61.f,pos.x)*ss(47.f,57.f,time)*ss(45.f,31.f,pos.y);
    float seat=bed.get(pos,true)+packing;
    float cap=ceiling(pos);
    if(!leaf.falls&&leaf.finger>=0){
     float crumple=settle*ss(-20,-41,pos.x);
     z+=crumple*(1.1f+1.82f*r+1.63f*sin(seed+u*7.2f+v));
    }
    float above=max(seat,z+.32f*seat);
    if(load>0){
     float under=g((pos-padAt).len()/6.71f)*load;
     // A small pressure ridge forms just ahead of the pad. Do not pull
     // the wet blade up when the finger lifts back out of the recess.
     above=mix(above,max(above,min(cap-.07f,6.94f)),under);
    }
    int at=j*S+k;
    float pinned=load*g((pos-padAt).len()/3.61f);
    low[at]=min(max(seat,above*pinned),cap);high[at]=cap;
    sheet[at]={pos.x,pos.y,std::clamp(above,low[at],high[at])};
   }
  }
  // Stiffness across the veins prevents a sheet taking an exact cast of
  // the litter underneath. The caps come from the deformed finger mesh.
  for(int pass=0;pass<4;pass++){
   for(int r=0;r<=L;r++)for(int s=0;s<S;s++){
    int k=pass%2?s:S-1-s,j=pass%2?r:L-r,a=j*S+k;
    float neighbours=(sheet[a-(k>0)].z+sheet[a+(k<K)].z+
                      sheet[a-(j>0)*S].z+sheet[a+(j<L)*S].z)*.25f;
    sheet[a].z=std::clamp(mix(sheet[a].z,neighbours,.71f),low[a],high[a]);
   }
  }
  for(int j=0;j<=L;j++)for(int k=0;k<S;k++){
   int a=j*S+k;
   if(j&&k){
    bed.stamp(sheet[a-S-1],sheet[a-S],sheet[a],true);
    bed.stamp(sheet[a-S-1],sheet[a],sheet[a-1],true);
   }
   world[a]=wrap(sheet[a]);
  }
  // Constrain the bent part of each blade using the actual distances
  // along and across the original lamina. The anchored portion stays on
  // the pressed mat, the overhanging portion can buckle around a neighbour.
  if(max(leaf.a.y,leaf.b.y)>37.f||leaf.falls||leaf.finger>=0){
   auto startPoint=world;
   array<float,(L+1)*S> weight;
   for(int k=0;k<world.size();k++)weight[k]=ss(37,51,sheet[k].y);
   auto bond=[&](int i,int j,float stiff){
    float w=weight[i]+weight[j];if(w<.0001f)return;
    V gap=world[i]-world[j];
    float len=gap.len(),target=(rest[i]-rest[j]).len();
    if(len<.0001f||target<.0001f)return;
    float strain=len-std::clamp(len,target*.931f,target*1.042f);
    V correction=gap*(strain*stiff/(len*w));
    world[i]+=correction*(-weight[i]);
    world[j]+=correction*weight[j];
   };
   for(int pass=0;pass<12;pass++){
    for(int i=0;i<=L;i++)for(int a=0;a<=K;a++){
     int j=pass&1?i:L-i,k=pass&1?a:K-a,u=j*S+k;
     if(j)bond(u,u-S,.79f);
     if(k)bond(u,u-1,.72f);
     if(j&&k){bond(u,u-S-1,.48f);bond(u-S,u-1,.46f);}
    }
    for(int i=0;i<world.size();i++)if(weight[i]>.001f){
     V q=mix(world[i],startPoint[i],.017f);
     q.z-=.033f*weight[i];
     // The steel is impenetrable. Project onto its rolled upper shoulder,
     // then onto the actual muddy bank at the foot of the tin.
     if(abs(q.x)<73.1f){
      float y=max(0.f,q.y-44.41f),z=max(0.f,q.z-39.3f);
      float d=sqrtf(y*y+z*z);
      if(d<3.05f&&q.y>44.41f&&q.z>39.3f){
       q.y=44.41f+y*3.05f/d;q.z=39.3f+z*3.05f/d;
      }else if(q.y<=44.41f)q.z=max(q.z,tin.height(q.x,q.y)+.19f);
      else if(q.z<=39.3f)q.y=max(q.y,47.46f);
     }
     if(q.y>46.f&&q.z<19.f)q.z=max(q.z,siltHeight(q.x,q.y-46.1f)+.21f);
     world[i]=q;
    }
   }
  }
  // Check the wrapped mesh once more in world positions. Some tips
  // cross the hem directly below the index, outside the flat working plane.
  for(auto &w:world){
   float roof=bed.get(w.xy(),false);
   w.z=min(w.z,roof-.462f);
  }
  if(time>35&&time<71){
   // A cut in the margin can span several cells. Check the long edges
   // between samples as well as their endpoints beneath a curved finger.
   auto limitEdge=[&](V &a,V &b){
    if((a-b).len2()<4.31f)return;
    V middle=(a+b)*.5f;
    float pinch=middle.z-bed.get(middle.xy(),false)+.44f;
    if(pinch>0){a.z-=pinch;b.z-=pinch;}
   };
   for(int j=0;j<L;j++)for(int k=0;k<K;k++){
    int a=j*S+k;
    limitEdge(world[a],world[a+1]);
    limitEdge(world[a],world[a+S]);
    limitEdge(world[a],world[a+S+1]);
   }
  }
  auto point=[&](int j,int k){return world[j*S+k];};
  size_t firstFace=scene.faces.size();
  surface(L,K,{LEAF,leaf.dye,float(leafId+id)},[&](float u,float v){
   return Vert{point(int(u*L+.5f),int(v*K+.5f)),{},{u,v*2-1}};
  },false);
  // A few gaps have eaten through both surfaces, interrupted by the
  // stronger rib fibres. Work in leaf coordinates so these tears deform
  // with the same patch of tissue throughout the sweep.
  size_t write=firstFace;
  for(size_t index=firstFace;index<scene.faces.size();index++){
   auto &tri=scene.faces[index];
   P uv=(tri.a.uv+tri.b.uv+tri.c.uv)/3.f;
   float q=abs(uv.y);
   float erosion=N(17.f*uv.x+seed,4.1f*uv.y)+.44f*N(49.f*uv.x,11.f*uv.y+seed);
   float t=uv.x-.21f-.48f*tear1,r=uv.y-(id%2==0?.41f:-.49f);
   bool through=sq(t/.038f)+sq((r-1.77f*t)/.141f)+.27f*erosion<.74f;
   if((q>.3f&&erosion>1.193f-.27f*sq(q))||through)continue;
   if(write<index)scene.faces[write]=tri;
   write++;
  }
  scene.faces.resize(write);
  Mat rib(LEAF,mix(rgb(leaf.dye),rgb(0xc19a63),.32f),float(ribId+id));
  for(int j=0;j<L;j++){
   float r=mix(.236f,.049f,j/float(L))*ss(3,12,leaf.half);
   thread(point(j,H)+Z*.047f,point(j+1,H)+Z*.046f,r,rib,5,.966f*r);
   if(j>=3&&j<L-7&&(j+id)%6==0){
    for(int v:{-1,1}){
     V prev=point(j,H);
     for(int k=1;k<9;k++){
      V next=point(j+(k+1)/2,H+v*k);
      thread(prev+Z*.046f,next+Z*.046f,(.112f-.011f*k)*ss(4,15,leaf.half),rib,4);
      prev=next;
     }
    }
   }
  }
  // Silt and condensed water persist in tiny pockets alongside a vein.
  // Their frames follow the local leaf tangent, even on the vertical folds.
  Rnd caught(53751+id*331);
  for(int j=0;j<19;j++){
   int k=caught.i(5,L-4),l=caught.i(2,K-2);
   if(j<9)l=H+(j%2?-1:1);
   V p=point(k,l),u=unit(point(k+1,l)-point(k-1,l));
   V n=unit(cross(u,point(k,l+1)-point(k,l-1)));
   if(n.z<0&&p.z>40)n=-n;
   V v=unit(cross(n,u));
   float r=caught.r(.12f,.46f);
   if(j==10||j==12){
    scene.ell(at(p),V{.00088f,.00072f,.00121f}*r,{DROP,0x604b32},6,direction(u),direction(n),direction(v));
   }else{
    V tint=mix(rgb(0x1b1813),rgb(0x90744f),sq(caught.f()));
    scene.ell(at(p+n*r*.21f),V{.00117f,.00081f,.001f}*r,{GRANITE,tint,float(dirtId+j)},4,direction(u),direction(n),direction(v));
   }
  }
  V stem=point(0,H),dir=unit(stem-point(2,H));
  V tail=stem+dir*(length*.074f);
  tail.z=max(tail.z,stem.z-1.18f);
  thread(stem,tail,.291f*ss(3,13,leaf.half),rib,6,.134f);
 }
 // Grit and small husks run ahead of the hooked index. A grain bounces
 // once at the foot of the wall, another remains in the trough on the lid.
 void loose(){
  Rnd seeds{991387};
  for(int i=0;i<57;i++){
   float pick=seeds.r(46.7f,60.8f),letGo=pick+seeds.r(1.6f,4.3f);
   P offset{seeds.r(-3.1f,3.4f),seeds.r(2.93f,9.11f)};
   int finger=i%9==0?1:0;
   P p=Pose(std::clamp(time,pick,letGo)).digit[finger].p[3].xy()+offset;
   float r=seeds.r(.23f,.82f)*(i%8==0?1.84f:1.f);
   float z=r*.42f;
   float dt=max(0.f,time-letGo),vu=seeds.r(-2.71f,.47f),vv=seeds.r(1.45f,4.7f);
   float length=seeds.r(2.7f,6.3f);
   float roll=length*(1.f-expf(-dt/length));
   float halo=seeds.r(1.1f,4.1f),tilt=seeds.r(.074f,2.8f);
   bool spills=i%7&&finger==0;
   if(spills){
    float crossT=(45.67f-p.y)/vv;
    float drop=max(0.f,dt-crossT);
    float descent=3.8f*sq(drop)+drop*vv;
    float fall=min(1.f,descent/42.1f);
    float bounce=max(0.f,dt-crossT-2.9f);
    float flight=ss(.87f,1.f,fall);
    p.y+=min(dt,crossT)*vv+min(descent,42.1f)+5.61f*ss(0,2.71f,bounce);
    p.x+=roll*vu;
    z+=halo*sinf(PI*fall)+flight*1.86f*abs(sinf(3.21f*bounce))*expf(-bounce);
   }else{
    p.x+=roll*vu;
    p.y+=min(43.f-p.y,roll*vv);
    z+=.36f*halo*sin(PI*sat(dt/4.3f));
   }
   if(time>=pick){
    float compressed=ss(pick,pick+1.63f,time)*(1-ss(letGo,letGo+1.4f,time));
    z+=compressed*min(5.14f,bed.get(p,true));
   }
   V position=wrap({p.x,p.y,z});
   V axis=horizontal(tilt+.22f*roll),side=cross(Z,axis);
   float tau=min(2.84f*PI,.45f*roll+.74f*min(dt,6.1f));
   V up=rotate(Z,side,tau),a=rotate(axis,side,tau);
   V colour=mix(rgb(0x2e2016),rgb(0xa28358),seeds.f());
   scene.ell(at(position),V{.00132f,.00074f,.00093f}*r,
      {GRANITE,colour,float(dirtId+i)},6,direction(a),direction(up),direction(side));
  }
 }
 void draw(){
  // The first specimens stay pressed between the walls and the roots.
  // The longer blades are caught in turn by the ring, middle and index
  // fingers. Two spanning the front are pulled over the rolled hem.
  static const Blade litter[]={
   {{-68,-33},{-19,-41},10.9f,0x5d371d,-.31f,.57f},
   {{-74,-26},{-48,18},12.2f,0x703f1c,.32f,.57f},
   {{31,-42},{73,-28},11.9f,0x795024,.41f,.68f},
   {{68,-24},{72,32},9.6f,0x432a19,-.33f,.53f},
   {{-72,41},{-57,85},11.28f,0x71451d,-.61f,.73f},
   {{74,73},{61,34},11.31f,0x62361f,.48f,.51f},
   {{-64,93},{-11,88},10.8f,0x563719,.36f,.47f},
   {{9,86},{52,99},12.31f,0x644427,.32f,.39f},
   {{-59,-32},{-4,-5},14.62f,0x795127,-.29f,.39f,2,46.8f,59.9f,1.24f,{-58,19}},
   {{-18,-37},{42,-26},14.86f,0x68421f,.53f,.41f,2,40.7f,57.3f,.73f,{-52,-17}},
   {{-47,14},{7,81},16.54f,0x684329,-.45f,.65f,0,54.1f,59.4f,.63f,{-37,88},true},
   {{-38,4},{21,39},17.61f,0x8a5930,.29f,.61f,0,48.7f,64.6f,.93f,{-48,38}},
   {{-41,27},{26,1},16.1f,0x53311e,.38f,.38f,1,45.3f,63.4f,1.28f,{-48,21}},
   {{-8,-34},{47,-13},13.22f,0x865429,-.29f,.68f,1,39.66f,61.3f,1.26f,{-47,7}},
   {{31,-18},{-32,14},18.47f,0x7a4124,.23f,.51f,1,42.4f,64.8f,1.96f,{-48,10}},
   {{45,1},{36,79},16.3f,0x83573a,-.47f,.81f,0,40.35f,52.3f,.96f,{-2,91},true},
   {{46,18},{-22,-22},16.47f,0x7e4726,.38f,.88f,0,40.1f,64.3f,-2.03f,{-38,35}},
   {{-19,-25},{20,2},9.76f,0x755126,-.61f,.71f,2,40.5f,55.4f,1.08f,{-57,18}},
   {{-9,36},{22,12},10.33f,0x89613a,.51f,.64f,0,47.36f,60.6f,1.36f,{-48,28}},
   {{-8,11},{34,84},22.3f,0x70462d,.73f,.58f,0,49.68f,56.3f,1.36f,{-18,93},true},
   {{-23,18},{-48,95},21.3f,0x614224,.54f,.86f,0,57.1f,62.9f,1.83f,{-55,41}},
   {{58,84},{31,15},17.61f,0x57351f,.53f,.62f,0,43.16f,49.2f,-2.13f,{17,93},true},
   {{28,-8},{63,-39},13.7f,0x704326,.13f,.72f,1,40.3f,54.2f,-2.64f,{-24,-26}},
   {{-66,32},{-9,-1},21.1f,0x70462c,.32f,.45f,2,49.7f,62.8f,-.42f,{-55,11}},
   {{-58,102},{-11,84},12.74f,0x422c1c,-.11f,.41f},
   {{-47,2},{10,32},13.91f,0x80613d,-.72f,.41f,1,50.3f,61.2f,.14f,{-57,26}},
   {{16,-33},{47,31},17.14f,0x5e3822,.72f,.93f,1,39.3f,59.4f,1.67f,{-54,18}}};
  for(bool mobile:{false,true}){
   int i=0;
   for(auto& leaf:litter){
    if((leaf.finger>=0)==mobile)blade(leaf,i);
    i++;
   }
  }
  loose();
 }
};
}

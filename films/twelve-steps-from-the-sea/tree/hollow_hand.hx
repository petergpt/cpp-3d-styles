#pragma once
#include "hollow_surface.hx"
namespace Recess {
// The recess uses the tin's own right-handed metric frame. U runs across
// the printing, V towards the near lip and Z away from the sheet of steel.
struct Model {
 Geometry& scene; const TinFrame& tin;
 V at(V p)const{return tin(p.x,p.y,p.z);}
 V direction(V n)const{return tin.x*n.x-tin.z*n.y+tin.y*n.z;}
 template<class F>
 void surface(int nu,int nv,Mat mat,F make,bool closed=true)const{
  vector<Vert> points((nu+1)*(nv+1));
  for(int i=0;i<=nu;i++)for(int j=0;j<=nv;j++)points[i*(nv+1)+j]=make(i/float(nu),j/float(nv));
  for(int i=0;i<=nu;i++)for(int j=0;j<=nv;j++){
   int k=i*(nv+1)+j;
   int b=i==0?k:k-nv-1,a=i==nu?k:k+nv+1;
   int l=j==0?(closed?k+nv-1:k):k-1,r=j==nv?(closed?k-nv+1:k):k+1;
   V x=points[a].p-points[b].p,y=points[r].p-points[l].p;
   points[k].n=direction(unit(cross(x,y)));
  }
  for(auto& p:points)p.p=at(p.p);
  for(int i=0;i<nu;i++)for(int j=0;j<nv;j++){
   int a=i*(nv+1)+j,b=a+nv+1;
   scene.quad(points[a],points[b],points[b+1],points[a+1],mat);
  }
 }
 void thread(V a,V b,float radius,Mat m,int rings=5,float end=-1)const{
  scene.stick(at(a),at(b),radius*.001f,m,rings,end<0?-1:end*.001f);
 }
};
inline V horizontal(float a){return {cosf(a),sinf(a),0};}
inline float ramp(float x,float width){
 if(x<=-width)return 0;
 return x>=width?x:sq(x+width)/(4*width);
}
struct Finger{
 V p[4]; // metacarpal knuckle, proximal and distal joints, centre of the pad
 float radius=6,load=0;
};
struct Pose{
 V c,f,r;float roll,load,travel,reach,release,frame;
 array<Finger,5> digit;
 V hand(float x,float y,float h)const{
  return c+f*x+r*y+Z*(h-.087f*x+roll*y);
 }
 static float stroke(float t){
  return .902f*ss(39.3f,64.6f,t)+.098f*ss(61.1f,69.65f,t);
 }
 Pose(float k):frame(k){
  reach=ss(11.3f,37.5f,k);travel=stroke(k);
  float leave=ss(66.1f,86.34f,k);
  release=ss(62.7f,71.6f,k);
  float lean=ss(31.3f,40.1f,k),strain=g((k-51.7f)/8.53f);
  load=lean*(1-release);
  float yaw=-.724f-.153f*(1-reach)-.263f*travel-.092f*leave+.026f*sinf(.14f*k);
  f=horizontal(yaw);r=cross(Z,f);
  roll=-.092f-.022f*reach+.082f*travel+.065f*release;
  // A slight dip into the leaf mat and a second, shorter curl to free the
  // trailing tip. The small oscillation dies away when the finger is planted.
  V marker=cubic({-193.f,131.f,0},{-115.f,81.f,0},{-12.f,-2.8f,0},{37.1f,-9.25f,0},reach);
  marker+=V{1.39f*ss(35.1f,40.1f,k)-89.6f*travel-176.f*leave,
            29.f*travel+4.27f*strain+119.f*leave,0};
  marker+=V{.34f*sinf(k*.41f)+.13f*sinf(k*.88f),.209f*sinf(k*.53f),0}*(1-.76f*load);
  float height=72.2f+19.2f*(1-reach)+4.01f*strain+6.2f*release+14.f*leave;
  float rise=21.87f*(1-lean)+17.85f*release+12.06f*leave;
  // Flexion of the two distal joints fixes the shape of the grasp. Solve
  // the proximal angle to bring each pad down without lengthening a bone.
  struct Bone {float x,y,z,l1,l2,l3,r,spread,rest;};
  constexpr Bone bones[]={
   {-2.9f,22.73f,-.68f,35.1f,21.6f,11.43f,5.97f,.081f,.39f},
   {0,6.73f,.25f,38.7f,23.3f,12.98f,6.24f,-.006f,0},
   {-4.1f,-10.16f,-.52f,36.1f,21.5f,11.92f,5.92f,-.06f,1.5f},
   {-11.4f,-25.5f,-2.3f,28.5f,17.66f,9.86f,5.21f,-.149f,4.6f}};
  for(int id:{1,0,2,3}){
   const auto &m=bones[id];auto &d=digit[id];d.radius=m.r;
   float press=ss(30.3f+id*1.02f,39.1f+id*.62f,k)*(1-ss(62.6f-id*.91f,71.4f-id*.47f,k));
   d.load=press;
   float curl=ss(37.6f+id*.8f,56.3f+id*.42f,k)*(1-.7f*ss(65.4f,80.f,k));
   float grapple=(id==3?.49f:id==2?.17f:id==1?.04f:0.f);
   float a=.213f+.103f*(1-reach)+.354f*curl+grapple+.112f*release;
   float b=.137f+.19f*curl+.49f*grapple+.11f*g((k-42.f-id*1.36f)/4.6f);
   float top=height+m.z+roll*m.y;
   float tip=48.78f+m.rest+rise+(.82f+1.54f*id)*g((k-39.1f-1.3f*id)/5.36f)+(2.26f+.77f*id)*g((k-59.7f+id*.66f)/7.7f);
   tip+=.28f*sinf(.39f*k+1.53f*id)*(1-.6f*press)+.77f*ss(50,63,k)*press;
   tip+=.51f*sinf(.391f*k+id*1.71f)*ss(37,41,k)*(1-ss(55,65,k));
   if(id==3)tip+=4.91f*ss(41,56,k)*(1-.9f*release);
   float U=m.l1+m.l2*cosf(a)+m.l3*cosf(a+b),W=m.l2*sinf(a)+m.l3*sinf(a+b);
   float alpha=atan2f(W,U)+asinf(std::clamp((tip-top)/sqrtf(U*U+W*W),-.92f,.92f));
   float spread=m.spread*(1.19f-.43f*curl)+.024f*sinf(1.31f*id+.094f*k);
   V forward=f*cosf(spread)+r*sinf(spread);
   auto step=[&](float slope,float span){return (forward*cosf(slope)+Z*sinf(slope))*span;};
   V v1=step(alpha,m.l1),v2=step(alpha-a,m.l2),v3=step(alpha-a-b,m.l3);
   if(id==1){
    c=marker-v1-v2-v3-r*m.y;c.z=height;
   }
   d.p[0]=c+f*m.x+r*m.y;d.p[0].z=top;
   d.p[1]=d.p[0]+v1;d.p[2]=d.p[1]+v2;d.p[3]=d.p[2]+v3;
  }
  // The thumb lies on the camera side of the left hand. Its first metacarpal
  // originates well back in the thenar pad, folded in beside the index.
  auto&d=digit[4];d.radius=7.41f;
  d.p[0]=hand(-59,14.6f,-2.63f);
  float turn=.68f+.074f*reach-.087f*travel+.065f*g((k-37.5f)/6.1f);
  auto thumb=[&](float yaw,float tilt,float length){
   return ((f*cosf(yaw)+r*sinf(yaw))*cosf(tilt)+Z*sinf(tilt))*length;
  };
  d.p[1]=d.p[0]+thumb(turn,-.098f-.041f*travel,31.8f);
  d.p[2]=d.p[1]+thumb(turn-.181f,-.068f-.044f*load,22.8f);
  d.p[3]=d.p[2]+thumb(turn-.576f,-.116f+.186f*load-.109f*travel,16.5f);
 }
};
struct Hand : Model {
 const Pose& pose;
 Hand(Geometry& s,const TinFrame& t,const Pose& p):Model{s,t},pose(p){}
 void finger(int i)const{
  auto &digit=pose.digit[i];auto &p=digit.p;
  V a=unit(p[3]-p[2]),b=unit(p[2]-p[1]),c=unit(p[1]-p[0]);
  float cap=digit.radius*.971f;
  float last=(p[3]-p[2]).len(),joint=last+(p[2]-p[1]).len();
  float full=joint+(p[1]-p[0]).len()+cap+2.62f;
  float j1=last+cap,j2=joint+cap;
  float pressure=digit.load;
  auto axis=[&](float s){
   float d=s-cap;
   return p[3]-a*d+(a-b)*ramp(d-last,3.37f)+(b-c)*ramp(d-joint,4.02f);
  };
  float seed=13.17f*i;
  surface(157,62,{SKIN,V{pressure,j1,j2},float(digitId+i)},[&](float u,float v){
   float s=.004f+full*powf(u,1.258f),phi=TAU*(v-.5f);
   V center=axis(s),forward=unit(axis(s-.17f)-axis(s+.17f));
   float turn=i==4?-.702f+.239f*ss(6,39,s):pose.roll-.073f*(2-i)-.11f*cosf(.057f*s+i);
   V side=rotate(unit(cross(Z,forward)),forward,turn),up=cross(forward,side);
   float r=digit.radius,h=cosf(phi),w=sinf(phi),q=phi*r;
   float taper=sqrtf(max(.00001f,1-sq(max(0.f,1.f-s/cap))));
   float condyle=g((s-j1)/3.21f)+1.21f*g((s-j2)/4.51f);
   float waist=g((s-.73f*j1)/3.4f)+.781f*g((s-j2+7.48f)/4.91f);
   float fill=ss(j1,full,s),pad=g((s-6.7f)/5.71f);
   float wid=r-.31f+1.12f*condyle+1.26f*fill-.56f*waist+.24f*pad;
   float deep=r*.792f+1.12f*condyle+.92f*fill-.295f*waist+.437f*pad;
   if(i==4){
    wid+=4.27f*ss(35,full,s);
    deep+=2.92f*ss(33,full,s);
   }
   float x=wid*taper*w*(1-.04f*h),y=deep*taper*h;
   y-=pad*(.542f*sq(min(0.f,h))+.058f*sinf(q));
   float creases=wrinkles(s,q,j1,seed+5,1)+wrinkles(s,q,j2,seed+11,1.23f);
   float relief=-.171f*creases+.042f*N(.71f*s+seed,1.23f*q)+.022f*N(2.3f*s,q*2.4f);
   y+=.173f*condyle*g(q/3.61f);
   if(s<19.4f){
    Nail nail(s,q,i);
    float z=r*.812f+.31f*(i==4)-.048f*sq(nail.q)-.019f*sq(nail.s-7.84f);
    z+=.025f*N(s*.21f,nail.q*4.16f+seed);
    y=mix(y,z,ss(1.72f,-.16f,nail.sd));
    relief+=.111f*nail.plate+.114f*nail.side*g((nail.sd-.48f)/.46f)-.057f*g((nail.sd-.09f)/.192f);
   }
   x+=w*relief;y+=h*relief;
   V pos=center+side*x+up*y;
   if(pressure>0&&s<17){
    float floor=p[3].z-.773f*r;
    float d=floor-pos.z;
    float displacement=.5f*(d+sqrtf(d*d+.39f))*pressure*ss(17,8,s);
    pos.z+=displacement;pos+=side*(.18f*w*displacement);
   }
   return Vert{pos,{},P{s,q}};
  });
 }
 void palm()const{
  auto along=[&](float rel,float side,float h){return pose.hand(rel,side,h);};
  surface(84,126,{SKIN,V{},float(palmId)},[&](float u,float v){
   float a=TAU*(v-.5f),sa=sinf(a),ca=cosf(a),front=ss(.26f,.86f,u);
   float flank=copysignf(powf(abs(sa),.892f),sa);
   float width=24.41f+9.61f*front+2.02f*g((u-.69f)/.19f)-.982f*g((u-.24f)/.13f);
   float spread=width*flank;
   float metacarpal=-6.9f*sq(min(0.f,flank))-.94f*sq(max(0.f,flank));
   float end=7.18f+metacarpal-1.6f*sq(flank)+2.94f*cosf((spread-6.82f)*.371f);
   float x=mix(-113.f,end,u);
   float surface=copysignf(powf(abs(ca),.681f),ca);
   float h=surface*(13.63f-.76f*front+1.13f*g((x+49.f)/21.f)-3.3f*ss(-28,1,x));
   float thenar=disk((x+34.f)/24.f,(spread-19)/15.6f);
   float dorsal=ss(.02f,.64f,ca);
   float tendons=0,bones=0;
   for(float y:{-25.5f,-10.16f,6.73f,22.73f}){
    float tube=spread-y*(.73f+.27f*ss(-78.f,-6.f,x))-.64f*sinf(.074f*x+y);
    tendons+=g(tube/(1.73f+.41f*ss(-28,0,x)));
    bones+=g(tube/5.87f);
   }
   h+=dorsal*(1.43f*tendons*g((x+31)/38.f)+3.55f*bones*g((x+4.2f)/8.7f)-1.93f*g((x+21)/22.f));
   h-=thenar*(1.08f+5.38f*ss(0,-.59f,ca));
   // The web narrows as the thumb swings away. It joins the palm on its
   // upper and lower surfaces before disappearing into the thenar eminence.
   V q=pose.digit[4].p[1]-pose.c;
   float root=dot(q,pose.f),level=dot(q,pose.r);
   float web=ss(.29f,.95f,flank)*g((x-root-6.3f)/22.4f)*ss(1,-14,x);
   spread+=web*(level-width+6.85f);
   h-=web*(4.6f+2.74f*ca);
   float vein=a*width-3.7f*sinf((end-x)*.089f+65.85f)-2.74f*N(.083f*(end-x),65.85f);
   h+=.39f*dorsal*ss(16,39,end-x)*(g((vein+16)/1.51f)+g((vein-6)/1.64f));
   h+=.157f*N(.48f*spread,.22f*x)+.061f*N(1.08f*spread,.91f*x);
   h*=sqrtf(max(.0001f,1-sq(max(0.f,1-(end-x)/8.8f))));
   return Vert{along(x,spread,h),{},{end-x,a*width}};
  });
 }
 void sleeve()const{
  auto shape=[&](float d,float a,float extra){
   float v=cosf(a),s=sinf(a),b=ss(-3.f,36.f,d),rolled=1.72f*g((d-2.1f)/2.9f);
   float wrinkle=1.07f*sinf(a*5.18f+.041f*d)+.82f*cosf(7.f*a-.133f*d)+.56f*N(a*4.21f,.27f*d);
   float fold=1.42f*g((d-13.f-3.41f*sinf(3*a))/3.6f)-1.11f*g((d-20.1f+2.45f*cosf(4*a))/3.4f);
   float r=31.5f+3.08f*b+6.27f*ss(30,139,d)+rolled+wrinkle+fold+extra;
   float lip=1.81f*sinf(a*2+.1f)+.61f*N(3.f*a,.03f*d);
   float x=-80.6f-d+lip;
   float fore=d*.108f*ss(0,58,d);
   return pose.hand(x,s*r+fore,v*r*.804f-1.34f+(.116f*d));
  };
  surface(59,102,{COAT,0x1e4547,float(cuffId)},[&](float u,float v){
   float d=143*powf(u,1.56f),a=TAU*v;
   return Vert{shape(d,a,0),{},{a*32,d}};
  });
  surface(10,102,{CLOTH,0x203b3a,float(cuffId+1)},[&](float u,float v){
   float a=TAU*v;
   V p=shape(.44f-1.6f*sinf(u*PI),a,-8.19f*u);
   return Vert{p,{},{a*33.f,1+7.f*u}};
  });
  for(float d:{1.62f,9.61f}){
   Mat seam(CLOTH,d<3?0x456061:0x102e30,float(cuffId+2));
   for(int i=0;i<127;i++){
    float a=i*TAU/127.f,b=(i+1)*TAU/127.f;
    thread(shape(d,a,.051f),shape(d,b,.047f),d<3?.41f:.34f,seam,5);
    thread(shape(d+1.19f,a,.047f),shape(d+1.19f,mix(a,b,.668f),.064f),.136f,{CLOTH,0x59716a,float(cuffId+3)},4);
   }
  }
 }
 void draw()const{
  if(pose.frame<=9.f||pose.frame>=88.f)return;
  sleeve();palm();
  for(int i=0;i<5;i++)finger(i);
 }
};
}

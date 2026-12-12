// Rounded extrusion used for the pier. The surface normal is interpolated through the bends.
void Frame::column(){
 for(int base=0;base<2;base++){
  float inset=base?.022f:0.f,r=.084f-inset;
  float xs[]={EX-.084f,EX-.084f,CX+.084f,CX+.084f},zs[]={CZ+.084f,JZ-.084f,JZ-.084f,CZ+.084f};
  Vertex last1,last2,first1,first2;
  for(int k=0;k<4;k++){
   for(int i=0;i<=12;i++){
    float a=(k-1+i/12.f)*.5f*pi,nx=cosf(a),nz=sinf(a),x=xs[k]+r*nx,z=zs[k]+r*nz;
    Vertex hi={{x,base?-.032f:-H,z},{nx,nz,0}},lo={{x,base?0.f:-.028f,z},{nx,nz,0}};
    if(k||i)quad(last1,hi,lo,last2,base?ColumnBase:Column);
    else {first1=hi;first2=lo;}
    last1=hi;last2=lo;
   }
  }
  quad(last1,first1,first2,last2,base?ColumnBase:Column);
 }
 xz(CX+.017f,EX-.017f,CZ+.017f,JZ-.017f,-.028f,ColumnBase,{0,-1,0});
}
struct RailKnot {float x,z,nx,nz,top,low;};
void Frame::rails(){
 // Sweep a double-height profile around the landing. The finger recess is a real hollow.
 for(int spine=0;spine<2;spine++){
  std::vector<RailKnot> knots;
  const float rad=.158f,bend=.266f,dx=spine?-1.f:1.f,x0=spine?A:0.f;
  auto add=[&](float x,float z,float nx,float nz,int ret=0){
   float top=0,lo=0;
   if(ret){
    top=D+.562f*eased(3.30f-z,.16f);lo=D+.562f*eased(3.37f-z,.16f);
   }else{
    top=(eased(z-.135f,.15f)-eased(z-3.50f,.15f))*(D/(3.50f-.135f));
    lo=(eased(z-.026f,.105f)-eased(z-3.36f,.105f))*(D/(3.36f-.026f));
   }
   knots.push_back({x,z,nx,nz,top,lo});
  };
  auto arc=[&](float x,float z,float radius,float a0,float a1,bool inside=false,int ret=0){
   for(int i=1;i<=16;i++){
    float a=mix(a0,a1,i/16.f),nx=cosf(a),nz=sinf(a);
    add(x+radius*nx,z+radius*nz,inside?-nx:nx,inside?-nz:nz,ret);
   }
  };
  add(spine?X+.002f:W,-B,0,-1);
  add(x0-dx*rad,-B,0,-1);
  arc(x0-dx*rad,-B+rad,rad,-pi/2,spine?-pi:0);
  for(int i=0;i<=20;i++)add(x0,-.128f+i*.026f,dx,0);
  for(int i=0;i<=8;i++)add(x0,.46f+i*.092f,dx,0);
  add(x0,3.16f,dx,0);
  for(int i=0;i<=21;i++)add(x0,3.215f+i*.024f,dx,0);
  if(spine){
   constexpr float br=.083f,zEnd=3.824f;
   add(A,zEnd-br,-1,0);
   arc(A+br,zEnd-br,br,pi,pi/2);
   add(A+S-br,zEnd,0,1);
   arc(A+S-br,zEnd-br,br,pi/2,0);
   add(A+S,3.56f,1,0,1);
  }else{
   add(0,Q-bend,1,0);arc(bend,Q-bend,bend,pi,pi/2,true);
   add(TW-bend,Q,0,-1);arc(TW-bend,Q-bend,bend,pi/2,0,true);
   add(TW,3.56f,-1,0,1);
  }
  for(int i=0;i<=24;i++)add(spine?A+S:TW,3.52f-i*.019f,-dx,0,1);
  add(spine?A+S:TW,.04f,-dx,0,1);
  auto section=[&](RailKnot k){
   auto put=[&](float off,float y,float h)->Vertex{return {{k.x-k.nx*off,y,k.z-k.nz*off},{k.nx,k.nz,h}};};
   float t=k.top-BEL,u=k.top-TOP,low=k.low-.016f;
   float g=spine?.085f:.089f,w=spine?.154f:.162f;
   // The top of the central newel thickens at the upper floor. The descending
   // return flight is already far below this shoulder.
   float drift=0.f;
   if(spine&&k.x<A+.33f){
    float rise=smooth(1.18f,.15f,k.z);
    float transverse=smooth(.33f,.13f,k.x-A);
    float expansion=rise*transverse;
    drift=.060f*expansion;
    w+=.152f*expansion;
   }
   auto cross=std::array<Vertex,10>{
    put(0,low,1),put(0,t+.004f,.004f),put(.005f,t,0),put(.034f,t,.034f),
    put(.036f,t+.004f,.036f),put(.036f,t+.112f,.036f),put(g,t+.112f,g),
    put(g,u+.004f,0),put(g+.005f,u,.005f),put(w,u,w-g)};
   for(int j=1;j<10;j++)cross[j].p.x+=drift;
   return cross;
  };
  for(size_t k=1;k<knots.size();k++){
   auto l=section(knots[k-1]),r=section(knots[k]);
   Mat profile[]={Rail,RailLedge,RailLedge,RailCove,RailCove,RailCove,RailReturn,RailTop,RailTop};
   // Offset trims in very tight inside corners are limited by the sweep radius.
   if(spine && knots[k-1].z>3.68f && knots[k].z>3.68f){
    for(int j=6;j<10;j++){
     auto compress=[&](Vertex &a,RailKnot n){
      a.p.x=n.x+(a.p.x-n.x)*.42f;a.p.z=n.z+(a.p.z-n.z)*.42f;
     };
     compress(l[j],knots[k-1]);compress(r[j],knots[k]);
    }
   }
   for(int j=0;j<9;j++)quad(l[j],r[j],r[j+1],l[j+1],profile[j]);
   auto left=l[9],right=r[9];left.p.y=l[0].p.y+.04f;right.p.y=r[0].p.y+.04f;
   quad(l[9],r[9],right,left,RailReturn);
   auto a=l[0],b=r[0];a.p.y+=.035f;b.p.y+=.035f;a.p.x-=.03f*a.a.x;a.p.z-=.03f*a.a.y;b.p.x-=.03f*b.a.x;b.p.z-=.03f*b.a.y;
   quad(l[0],r[0],b,a,RailCove);
   auto c=a,d=b;c.p.y+=.351f;d.p.y+=.351f;
   quad(a,b,d,c,Plinth);
  }
 }
}
void Frame::stair(){
 // A twelve-riser flight descends to the north landing. Its return is below the first balcony.
 // The two stair openings have different lengths. Keep the shorter slab clear of the return.
 xz(-.15f,A+S*.5f,R+.02f,Q+.14f,D,Landing);
 xz(A+S*.5f,TW+.15f,R+.20f,Q+.14f,D,Landing);
 xz(-.07f,A+.07f,-.725f,-.056f,0,Floor);
 xz(W,.025f,-.719f,-.362f,0,Floor);
 xz(A-.025f,X,-.719f,-.362f,0,Floor);
 constexpr int count=12;
 for(int i=0;i<count;i++){
  float z0=-.056f+i*(R+.076f)/count,z1=-.056f+(i+1)*(R+.076f)/count,y=(i+1)*D/count;
  xz(-.035f,A+.035f,z0,z1,y,Tread,{float(i),z0,z1});
  xy(-.035f,A+.035f,y-D/count,y,z0,Rise);
  float z2=R+.20f-i*.285f,z3=z2-.285f;
  xy(A+S-.06f,TW+.04f,D+y-D/count,D+y,z2,Rise2);
  xz(A+S-.06f,TW+.04f,z3,z2,D+y,Tread2,{float(i),z2,z3});
 }

}
void Frame::arch(){
 // Limestone gallery and ceiling coffers seen across the glazing.
 xy(-10,X,-H,7,Z,Back);zy(DO,Z,-H,8,X,Right);
 xz(-10,12,-10,Z,-H,Ceiling);
 xz(-10,11,-12,-B,0,Floor);
 xz(-10,GL,-B+.001f,Z,0,SideGallery);
 xz(GL,W,-.72f,Z,0,Sill);
 zy(-.51f,Z,0,L,W,Beam);
 xz(GL,W,-.51f,Z,L,Beam,{0,1,0});
 xy(GL,W,-H,4,Z-.012f,Reveal);
 xz(GL,W,-.51f,Z,-H+.012f,Reveal);
 xz(-4.82f,GL+.121f,JZ,Z,-H+.225f,Reveal,{1,0,0});
 zy(JZ,Z,-H,-H+.225f,GL+.121f,Reveal,{1,0,0});
 zy(-.51f,Z,-H,6,-4.3f,GalleryWall);
 // Along the opposite side of the light court: the balcony, clerestory and its narrow uprights.
 zy(-.51f,Z,-1.39f,-.78f,-4.26f,GalleryFace,{1,0,0});
 zy(-.51f,Z,-.78f,.022f,-4.26f,GalleryFace,{2,0,0});
 for(int j=0;j<5;j++){
   float z=Z-j*1.67f;
   xy(-4.30f,-4.13f,-H,.0f,z,GalleryFace,{3,0,0});
   zy(z-.026f,z+.026f,-H,0,-4.13f,GalleryFace,{4,0,0});
 }
 // Aperture between the upper and lower halls.
 zy(-.5f,Z,L,3.91f,-3.72f,GalleryFace,{5,0,0});
 xz(-5.05f,W,-.51f,Z,3.911f,LowerGallery);
 xy(-5.2f,GL,-H,6,Z-.009f,FarHall);
 // The glazing extends beyond the deep window reveal.
 xy(-4.5f,GL,-H,0,Z-.215f,FarHall,{1,0,0});
 xy(-1.574f,GL,-H,0,Z-.288f,FarHall,{2,0,0});
 zy(Z-.293f,Z-.215f,-H,0,-1.574f,FarHall,{3,0,0});
 for(int k=0;k<6;k++){
  float z=Z-.38f-1.10f*k;
  xy(-4.5f,GL,-2.989f,-2.933f,z,Header,{0,0,2});
  xz(-4.5f,GL,z,z+.2f,-2.933f,Header,{0,0,3});
 }

 // Side window. A reveal is cut around a recessed flush glazed assembly.
 xy(GL,W,-H,0,JZ,Plain,{0,0,2});
 zy(DO,-.47f,-H,0,W,Plain,{0,0,1});
 for(int i=0;i<8;i++){
  float z=Z-.45f-i*1.11f;
  xz(-5.05f,GL,z-.14f,z+.14f,-H+.025f,Header,{0,0,1});
  xy(-5.05f,GL,-H+.024f,-H+.135f,z-.14f,Header,{0,0,2});
  xz(-5.05f,GL,z-.14f,z+.14f,-H+.135f,Header,{0,0,3});
 }
 // Doorstop, rebated brass reveals and the recessed aluminium door track.
 // Pair of floor-mounted clamps securing the left fixed panel.
 for(int n=0;n<2;n++){
  float cx=n?-.598f:-.504f,cz=n?-1.43f:-1.526f;
  float r=n?.014f:.027f,h=n?.019f:.026f;
  for(int i=0;i<20;i++){
   float a=i*pi*.1f,b=a+pi*.1f;
   V p={cx+r*cosf(a),-.001f,cz+r*sinf(a)},q={cx+r*cosf(b),-.001f,cz+r*sinf(b)};
   V shift={0,-h,0};
   flat(p,p+shift,q+shift,q,Post,{sinf(a),0,0});
   flat({cx,-h-.001f,cz},p+shift,q+shift,{cx,-h-.001f,cz},Post,{1,1,0});
  }
 }
 float zx=DO-.018f;
 zy(zx-.211f,zx,-H,0,X,Portal);
 xy(X,X+1.46f,-H,0,zx-.211f,PortalEnd);
 zy(-14,zx-.138f,-H,0,X+1.46f,Plain);
 zy(-14,zx-.138f,-H,-H+.032f,X+1.44f,Header,{0,0,4});
 zy(DO-.017f,DO+.018f,-H,.002f,X-.009f,Track);
 xz(EX-.02f,X+.01f,DO-.041f,DO+.045f,-.003f,Threshold);
 for(int j=0;j<3;j++){
  float z=DO-.16f+j*.16f;
  xz(EX-.02f,X+.024f,z-.009f,z+.009f,-H+.023f,Track,{0,0,1});
 }
 stair(); rails(); if(frame<173)column();
}

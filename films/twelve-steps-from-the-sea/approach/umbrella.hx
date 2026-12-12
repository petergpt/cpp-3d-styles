// Eight bias-cut gores. Panel coordinates are attached to the cloth, so the
// folded strap, drying marks and weft turn with the ribs as Mei changes grip.
void umbrella(V apex,V down,float angle,V recoil,float size=1){
 V d=unit(down),u=unit(cross(d,Z)),v=cross(d,u);
 Mat ferrule(METAL,0x6b5744),brass(METAL,0x83654a),frame(METAL,0x332e29);
 g.stick(apex-d*.035f,apex+d*.778f*size,.0053f,frame,10);
 g.ell(apex-d*.011f,{.013f,.021f,.013f},{RUBBER,0x2f2824},12,u,d,v);
 g.ell(apex-d*.002f,{.026f,.007f,.026f},ferrule,14,u,d,v);
 g.stick(apex+d*.313f,apex+d*.353f,.013f,frame,10);
 auto point=[&](float t,float w){
  float a=angle+TAU*t/8,c=frac(t),arch=4*c*(1-c);
  float drift=.0036f*sinf(5*a+.52f)+.0017f*sinf(9*a-1.35f);
  float pull=.0056f*sinf(2*a+sec*2.34f)+.0024f*sinf(5*a-sec*3.62f);
  float radius=(.512f+drift)*w*(1-.053f*arch*w+.0012f*sinf(22*a-w));
  float crease=.0021f*sinf(21*a+1.81f*w)+.0014f*sinf(41*a-3.12f*w)+.0008f*sinf(67*a+.931f*w);
  float rib=std::min(c,1-c),tuck=.0046f*pulse((rib-.063f)*26)*ss(.2f,1,w);
  float slope=.039f*w+.239f*powf(w,2.41f)+.024f*sinf(PI*w)*arch-.015f*arch*fourth(w);
  slope+=crease*ss(0,.23f,w)+tuck+fourth(w)*(drift*.65f+pull*(.25f+.75f*arch));
  // Rib tips flex a little after the shaft changes direction. Most of
  // the give is in the outer third of the canopy, between the spokes.
  V direction=u*cosf(a)+v*sinf(a);
  float flex=w*w*w*(.77f+.23f*arch)*(dot(recoil,d)-.62f*dot(recoil,direction));
  return apex+size*(direction*(radius-.43f*flex)+d*(slope+flex));
 };
 auto vert=[&](float a,float w,float offset=0.f){
  float k=max(w,.004f);
  V n=unit(cross(point(a,k+.001f)-point(a,k-.001f),point(a+.003f,k)-point(a-.003f,k)));
  if(dot(n,d)>0)n=-n;
  return Vert{point(a,w)+n*offset,n,{a,w}};
 };
 for(int j=0;j<8;j++){
  float dye=.93f+.086f*h1(j*31+14);
  Mat fabric(UMBRA,rgb(0xbc291c)*dye,j+5),selvedge(UMBRA,0x76201a,26);
  vector<Vert> band(43);
  for(int k=0;k<=26;k++){
   float w=k/26.f;
   Vert left,old;
   for(int i=0;i<=42;i++){
    float t=j+i/42.f;
    Vert q=vert(t,w);
    if(k&&i)g.quad(old,band[i],q,left,fabric);
    if(!i&&k)g.stick(band[i].p,q.p,.0018f,selvedge,5);
    if(k==26&&i)g.stick(left.p,q.p,.0022f,selvedge,5);
    old=band[i];band[i]=q;left=q;
   }
  }
  V rib=point(j,1),radial=unit((rib-apex)-d*dot(rib-apex,d));
  g.stick(rib-radial*.008f-d*.008f,rib+radial*.0038f+d*.0041f,.0032f,brass,7,.0038f);
  g.ell(rib+radial*.004f+d*.004f,{.0038f,.0047f,.0038f},{RUBBER,0x312423},7);
  g.stick(apex+d*.333f,point(j,.687f)+d*.002f,.0022f,frame,5);
  for(int k=0;k<8;k++)g.stick(point(j,k*.125f)+d*.0024f,point(j,(k+1)*.125f)+d*.0024f,.0016f,frame,4);
  // Water runs to the tips. It gathers there before the bead detaches.
  float q=frac(sec*(1.16f+.632f*h1(j*701))+h1(j*211+13));
  V end=rib+radial*.003f+d*.004f;
  float wet=ss(0,.83f,q);
  g.ell(end-Y*(.0015f+.0016f*wet),{.001f+.0013f*wet,.0017f+.0037f*wet,.001f+.0013f*wet},{DROP,0x839693},6);
  float t=q/(1.16f+.632f*h1(j*701));
  if(t<.462f){
   V pos=end-Y*(.006f+4.91f*t*t)+V{.083f,0,.029f}*t;
   g.stick(pos,pos-Y*(.004f+.045f*t),.0011f,{DROP,0x819c9c,91},5,.00058f);
  }
 }
 // The metal snap and keeper are just large enough to catch a single lamp.
 for(int i=0;i<10;i++){
  float a=1.40f+.024f*i,b=a+.024f;
  g.quad(vert(a,.681f,.0024f),vert(b,.681f,.0024f),vert(b,.707f,.0024f),vert(a,.707f,.0024f),{UMBRA,0x972219,26});
 }
 auto snap=vert(1.62f,.694f,.0042f);
 g.ell(snap.p,{.0041f,.0041f,.0041f},{METAL,0x362e2a},9);
}

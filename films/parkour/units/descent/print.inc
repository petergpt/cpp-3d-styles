void Frame::render(bool cover){
 arch();
 // Shade the nearest actual surface. Clear glass is evaluated after opaque visibility.
 for(int j=0;j<ih;j++){
  float ry=(j+.5f-midY)/fd;
  for(int i=0;i<iw;i++){
   int n=j*iw+i;Pixel px=gb[n];
   float rx=(i+.5f-midX)/fd;V d=cam.ray(rx,ry);
   float dep=1/max(.0001f,px.iz);V p=cam.o+d*dep;
   float area=dep/fd,alpha=0;
   bool rail=px.m>=Rail&&px.m<=RailReturn;
   // The right arm and both hands pass in front of the side panels. Only the
   // horizontal lip hides the trailing legs during the launch down the first flight.
   if(frame>=173&&frame<=192&&px.m==Floor&&p.z>-.8f&&p.z<-.100f&&p.x>=-.03f&&p.x<=A+.03f){
    alpha=smooth(172,176,frame)*smooth(193,190,frame);
    if(p.x>.95f&&frame<181)alpha*=smooth(179,181,frame);
   }
   // He clears the landing rail, catches the rim and drops into the undercroft.
   // The beam takes foreground priority once his back passes behind it. Leave
   // the top of the rail exposed to receive both grips, including the fingertips.
   if(frame>=249 && (px.m==Beam||px.m==Sill))alpha=smooth(250,252,frame);
   if(frame>=240&&rail&&p.x<.02f&&p.z<4.96f){
    float sole=smooth(4.08f,3.76f,p.z)*smooth(240,244,frame);
    float returnWall=(px.m==Rail)?smooth(1.23f,1.31f,p.y):0.f;
    alpha=max(sole,returnWall);
   }
   V c=cover?V{}:shade(p,d,px,area,rx);
   if(!cover&&(p.x-GL)*(cam.o.x-GL)<0){
    V lens=exterior(d,max(.0008f,area*1.15f));
    float t=(GL-cam.o.x)/d.x;
    V q=cam.o+d*t;
    if(q.z>JZ&&q.z<Z){
     if(cam.o.x<GL)c=mix(c,reflectedAisle(q,d,area),.72f);
     else c=mix(c,V{129,158,165},.054f);
     c=c-lens.x*45-lens.y*84-lens.z*94;
    }
   }
   if(frame<179)c=doorway(c,d,dep,1/fd,alpha);
   if(cover)c={255*alpha,255*alpha,255*alpha};
   else{
    float edge=sq(rx)+sq(ry);
    float dark=1.6f*edge+4.f*edge*edge+26*smooth(.778f,1.05f,edge);
    c=c-dark;
   }
   raw[n]=c;
  }
 }
 // A small separable lens spread keeps the ceramic nosings and steel joints from aliasing.
 // Torque at the corners of the ultra-wide lens increases astigmatism off axis.
 if(!cover){
  float sig=refScale*(.93f+.50f*smooth(130,164,frame)-.23f*smooth(184,218,frame));
  float step=max(.31f,sig*.91f);
  std::vector<V> tmp(iw*ih);
  auto pass=[&](const V *a,V *out,int step1,int step2,int w,int h){
   for(int j=0;j<h;j++){
    for(int i=0;i<w;i++){
     int n=i*step1+j*step2;
     auto tap=[&](float q){
      int i1=max(-i,min(w-1-i,int(floorf(q)))),i2=max(-i,min(w-1-i,int(floorf(q))+1));
      return mix(a[n+i1*step1],a[n+i2*step1],q-floorf(q));
     };
     float s=step*(1+.25f*sq((i-w*.5f)/(w*.5f)));
     out[n]=a[n]*.362f+(tap(-s)+tap(s))*.248f+(tap(-2*s)+tap(2*s))*.071f;
    }
   }
  };
  pass(raw.data(),tmp.data(),1,iw,iw,ih);pass(tmp.data(),raw.data(),iw,1,ih,iw);
 }
 // Directional shutter reconstruction in the instantaneous projective tangent plane.
 int channels=cover?1:3;
 std::vector<unsigned char> row(width*channels);
 auto sample=[&](float x,float y){
  x=max(.001f,min(float(iw-1.005f),x));y=max(.001f,min(float(ih-1.005f),y));
  int i=int(x),j=int(y),n=j*iw+i;float a=x-i,b=y-j;
  return mix(mix(raw[n],raw[n+1],a),mix(raw[n+iw],raw[n+iw+1],a),b);
 };
 for(int j=0;j<height;j++){
  float y=(j+.5f-height*.5f)/fd;
  for(int i=0;i<width;i++){
   float x=(i+.5f-width*.5f)/fd,r=x*x+y*y;
   float correction=1-r*(lensK1+lensK2*r);
   float u=x*correction,v=y*correction;
   float sx=midX-.5f+u*fd,sy=midY-.5f+v*fd;
   int ix=std::clamp(int(sx+.5f),0,iw-1),iy=std::clamp(int(sy+.5f),0,ih-1),n=iy*iw+ix;
   V d=cam.ray(u,v);
   float depth=1/max(.0001f,gb[n].iz),motion=0;
   if(frame<179&&cam.o.z<DO&&d.z>.08f){
    float distZ=(DO-cam.o.z)/d.z,gx=cam.o.x+distZ*d.x;
    if(distZ<depth&&((gx<DL+.045f&&gx>DL-.65f&&fabsf(cam.o.y+d.y*distZ+HD)<.058f)||fabsf(gx-doorL)<.035f||fabsf(gx-doorR)<.032f)){
     depth=distZ;if(fabsf(gx-doorL)<.035f)motion=leafSpeed;
    }
   }
   V point=cam.o+d*depth;
   V p0=prev.local(point-V{motion*.5f,0,0}),p1=next.local(point+V{motion*.5f,0,0});
   float dx=std::clamp((p1.x/p1.z-p0.x/p0.z)*fd*.425f,-70.f*refScale,70.f*refScale);
   float dy=std::clamp((p1.y/p1.z-p0.y/p0.z)*fd*.425f,-70.f*refScale,70.f*refScale);
   float span=sqrtf(dx*dx+dy*dy);
   int count=std::clamp(int(span*.73f)+3,3,33);
   V acc{};
   for(int k=0;k<count;k++){
    float offset=(k+.5f)/count-.5f;
    acc=acc+sample(sx+dx*offset,sy+dy*offset);
   }
   V c=acc/count;
   auto toByte=[](float x){return static_cast<unsigned char>(min(255.f,max(.0f,x+.5f)));};
   row[i*channels]=toByte(c.x);
   if(channels==3){row[i*3+1]=toByte(c.y);row[i*3+2]=toByte(c.z);}
  }
  fwrite(row.data(),1,row.size(),stdout);
 }
}

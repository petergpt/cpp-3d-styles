#pragma once
// When she lifts her face the temple of the glasses passes very near the
// lens. A gather from the nearest visible surface would cut a hard outline
// in the tin. Expose the coat, hands and tin behind her first. Scatter the
// premultiplied foreground through the iris over that complete exposure.
struct NearField{
 struct Sample{
  V col;float a=0,z=0;
  void add(const Sample&v,float t){col+=v.col*t;a+=v.a*t;z+=v.z*t;}
  void deposit(V c,float alpha,float inv,float t){col+=c*t;a+=alpha*t;z+=inv*alpha*t;}
 };
 int w,h;vector<Sample> layer;
 int xmin,ymin,xmax=0,ymax=0;
 NearField(int w,int h):w(w),h(h),layer(w*h),xmin(w),ymin(h){}
 void deposit(int x,int y,V c,float a,float z,float s){
  if(a<.00002f)return;
  layer[y*w+x].deposit(c,a,z,s);
  xmin=min(xmin,x);ymin=min(ymin,y);xmax=max(xmax,x);ymax=max(ymax,y);
 }
 void expose(Plate&out,const Camera&c){
  if(xmin>xmax||ymin>ymax)return;
  int stride=w+1;
  const int limit=std::clamp(int(.0187f*w+.5f),3,64);
  vector<Sample> rows(stride*h);
  // Tabulate the chord lengths through an iris at eighth-pixel increments.
  struct Chord{int half;float edge,mass;};
  struct Disc{int n=0;Chord line[67];};
  vector<Disc> disks(8*limit+1);
  for(int k=0;k<disks.size();k++){
   float r=k/8.f,area=0;
   Disc&d=disks[k];d.n=int(r+.5f);
   for(int j=0;j<=d.n;j++){
    float a=sat(r+.5f-j);
    float f=sqrtf(max(0.f,r*r-sq(float(j))+.074f));
    int b=int(f+.5f);float edge=f+.5f-b;
    if(b==0){b=1;edge=0;}
    d.line[j]={b-1,edge,a};
    area+=a*(2*b-1+2*edge)*(j?2:1);
   }
   for(int j=0;j<=d.n;j++)d.line[j].mass/=max(area,.001f);
  }
  int top=ymin<=limit?-limit:ymin,bottom=ymax>=h-1-limit?h-1+limit:ymax;
  int left=xmin<=limit?-limit:xmin,right=xmax>=w-1-limit?w-1+limit:xmax;
  for(int y=top;y<=bottom;y++){
   auto src=&layer[std::clamp(y,0,h-1)*w];
   for(int x=left;x<=right;x++){
    const auto&t=src[std::clamp(x,0,w-1)];
    if(t.a<.00003f)continue;
    float z=t.z/t.a;
    float r=min(float(limit),c.blur*w*.001f*abs(z*c.focus-1));
    auto&d=disks[int(8.f*r+.5f)];
    for(int j=max(-d.n,-y);j<=min(d.n,h-1-y);j++){
     auto l=d.line[abs(j)];int i=x-l.half,k=x+l.half+1;
     if(k<0||i>w)continue;
     auto buf=&rows[(y+j)*stride];
     if(i<=0)buf[0].add(t,l.mass);
     else {buf[i-1].add(t,l.edge*l.mass);buf[i].add(t,(1-l.edge)*l.mass);}
     if(k<0||k>=w)continue;
     buf[k].add(t,-(1-l.edge)*l.mass);buf[k+1].add(t,-l.edge*l.mass);
    }
   }
  }
  for(int y=max(0,ymin-limit);y<=min(h-1,ymax+limit);y++){
   Sample a;
   for(int x=0;x<w;x++){
    a.add(rows[y*stride+x],1);
    if(a.a<.00003f)continue;
    int k=y*w+x;
    float alpha=sat(a.a);
    // A fully occupied pupil stays opaque under shallow depth changes.
    if(layer[k].a>.99f&&alpha>.905f)alpha=mix(alpha,1.f,ss(.905f,.984f,alpha));
    V front=a.col/a.a;
    out.rgb[k]=mix(out.rgb[k],front,alpha);
    out.depth[k]=mix(out.depth[k],a.z/a.a,ss(.15f,.853f,alpha));
   }
  }
 }
};

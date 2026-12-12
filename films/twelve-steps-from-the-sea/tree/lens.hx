#pragma once
void wet(Plate&out,const Camera&cam,const Visible&vis,const Geometry&g,float sec,float power){
 int w=out.w,h=out.h;Plate org=out;
 for(int y=0,i=0;y<h;y++)for(int x=0;x<w;x++,i++){
  int k=vis.hits[i].k;if(k<0||g.faces[k].m.k!=ROAD)continue;
  V ray=cam.ray(x+.5f,y+.5f),p=cam.e+ray/out.depth[i];V mirror=cam.project(V{p.x,0,p.z}+V{0,2*cam.e.y,0});
  float n=fb(p.xz()*.751f,4);
  float a=N(p.x*2.81f,p.z*12.3f+sec*.423f),b=N(p.x*7.51f,p.z*37.91f+sec*.79f),c=N(p.x*47.01f,p.z*128.64f-sec*.73f);
  float shake=w*.0071f*(.7f*a+.8f*b+.62f*c);
  V sample=org.sample(x+shake*.37f,mirror.y+shake*2.3f);
  sample+=org.sample(x+shake*.45f+2,mirror.y+shake*3.95f);
  sample+=org.sample(x+shake*.38f-2,mirror.y+shake*1.34f);sample=sample/3;
  if(mirror.y<0)sample=rgb(0x476261)*(.9f+.17f*b);
  out.rgb[i]=mix(out.rgb[i],sample,power*ss(-.86f,.281f,n)*(.25f+.301f*sq(ray.z)));
 }
}
void defocus(Plate&out,const Camera&cam){
 int w=out.w,h=out.h;
 Plate src=out;
 const int n=55;P taps[n];for(int j=0;j<n;j++){float a=2.4f*j,d=sqrtf((.5f+j)/n);taps[j]={cosf(a)*d,sinf(a)*d};}
 for(int i=0;i<int(out.rgb.size());i++){
  float z=src.depth[i];float r=min(27.f,cam.blur*w*.001f*abs(z*cam.focus-1));
  if(r<.41f)continue;
  int x=i%w,y=i/w;
  float weight=1;V col=src.rgb[i];
  for(int j=0;j<n;j++){
   int xx=x+int(roundf(taps[j].x*r)),yy=y+int(roundf(taps[j].y*r));if(xx<0||xx>=w||yy<0||yy>=h)continue;
   int k=xx+yy*w;
   if(src.depth[k]>z*1.22f+.0013f){
    // Preserve an in-focus occluder. Distant objects that are both well
    // behind the focus plane share the same soft circle of confusion.
    if(cam.blur<4||src.depth[k]*cam.focus>.72f||z*cam.focus>.63f)continue;
   }
   float l=src.rgb[k].lum(),boost=1+s(sat((l-.561f)*2))*1.126f;
   col+=src.rgb[k]*boost;weight+=boost;
  }
  out.rgb[i]=mix(src.rgb[i],col/weight,ss(.4f,.83f,r));
 }
}
void combine(Plate&modern,const Plate&past,const Camera&c,float sec){
 int W=c.w,H=c.h;
 auto sun=c.project(c.e+Harbour::sun*300);
 float px=sun.x/W,py=sun.y/H;
 float dusk=ss(3.29f,4.721f,sec)*ss(6.74f,5.164f,sec);
 for(int i=0;i<W*H;i++){
  float u=(i%W+.5f)/c.w,v=(i/W+.5f)/c.h;
  float radius=sqrtf(sq(u-px)+sq((v-py)*.5f));
  float cloud=fb(u*5.417f,v*3.97f,3);
  float span=sat(.174f+1.32f*radius+.086f*cloud);
  float high=ss(.754f,.443f,v);
  // Light first finds the waterfront. Rock, bark and grass stay anchored
  // for the change of season, giving the eye time to recognise the place.
  float ground=ss(.443f,.836f,v);
  float shore=ss(3.596f+span*.746f,4.838f+span*.856f,sec);
  float stone=ss(4.114f+span*.947f,5.009f+span*1.241f,sec);
  float surface=max(modern.depth[i],past.depth[i])*c.focus;
  float west=ss(.428f,.257f,u)*ss(.491f,.867f,surface);
  float a=mix(shore,stone,sat(.953f*ground+west));
  // A short interval on the open water keeps the cab and far buildings
  // entirely out of the silhouettes as she remembers the embrace.
  float seated=ss(.174f,.068f,abs(u-.519f))*ss(.35f,.452f,v)*ss(.768f,.639f,v);
  a=mix(a,max(a,ss(4.218f,5.412f,sec)),seated);
  V now=modern.rgb[i],then=past.rgb[i];
  float far=ss(.155f,.076f,modern.depth[i]);
  float solar=.149f*bell(radius*8.12f)+.057f*bell((u-px)*12.971f);
  float strength=(.269f+.731f*far)*(.704f+.296f*high);
  V daylight=V{1,.71f,.339f}*(solar*dusk*strength);
  now*=mix(white,V{1.114f,1.036f,.919f},dusk);
  modern.rgb[i]=mix(now,then,a)+daylight;
  modern.depth[i]=mix(modern.depth[i],past.depth[i],a);
 }
}

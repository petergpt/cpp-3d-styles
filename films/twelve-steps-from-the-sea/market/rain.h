#pragma once
void Shot::weather(){
  float sec=t*(137.f/24.f);
  // Drizzle entries have a persistent place in the air, independent of frames,
  // shutter speed and render dimensions. A few drips break away from the valance.
  Random r(47017);
  auto strand=[&](V a,V b,float d,float alpha,V c,bool falling){
   V q=lens.cam(a),e=lens.cam(b);if(q.z<.23f||e.z<.23f)return;
   V u=lens.project(q),v=lens.project(e);
   if(min(u.x,v.x)>W+20||max(u.x,v.x)<-20||min(u.y,v.y)>H+20||max(u.y,v.y)<-20)return;
   float k=fabsf(1.f/focal-u.z)*W*.016f;
   float width=max(.51f,d*lens.f*u.z),spread=min(.011f*W,.57f*k);
   float radius=width+spread;
   float density=alpha*width/radius;
   float dx=v.x-u.x,dy=v.y-u.y;
   if(fabsf(dy)<.2f)return;
   int y0=max(0,int(min(v.y,u.y)-radius)),y1=min(H-1,int(max(v.y,u.y)+radius+1));
   for(int y=y0;y<=y1;y++){
    float t=cl((y-u.y)/dy),x0=u.x+t*dx;float weight=ss(.0f,.20f,t)*ss(1.f,.75f,t);
    float dist=y-u.y-dy*t;
    int left=max(0,int(x0-radius)),right=min(W-1,int(x0+radius)+1);
    for(int x=left;x<=right;x++){
     int j=y*W+x;
     if(p.iz[j]>u.z+.0002f)continue;
     float w=1-(sq(x-x0)+dist*dist)/sq(radius);if(w<=0)continue;
     float head=ss(1.3f,0.f,fabsf((y-v.y)/radius));
     float lum=density*(weight*w*w+.018f*w+(falling?head*w*.56f:0));
     im[j]+=c*lum;
    }
   }
  };
  for(int i=0;i<3160;i++){
   float x=r(.672f,3.81f),z=r(-1.37f,12.3f);
   float seed=r(),speed=r(3.4f,6.4f),y=3.41f*fr(seed-sec*speed/3.41f);
   float crosswind=.097f+.042f*sinf(sec*1.46f+z*1.31f)+r(-.017f,.021f);
   float along=.038f+.027f*cosf(z*2.03f+sec*1.98f);
   x+=.046f*sinf(sec*1.4f+z*1.73f)+crosswind*(y-1.5f);
   V a(x,y,z+along*(y-1.5f)),vel(crosswind,1,along);
   float d=r(.00023f,.00081f),len=speed*r(.009f,.0202f);
   float intensity=.046f+.128f*p4(r())+.146f*ss(.226f,.014f,fabsf(x-.78f));
   intensity*=.69f+.48f*ss(.03f,.37f,noise(V(x*3.f,y*1.24f,z*1.64f)));
   V c=lerp(V(.43f,.78f,1.08f),V(.933f,.653f,.33f),.65f*ss(1.7f,.74f,x));
   strand(a,a-vel*len,d,intensity,c,false);
  }
  // A stream remembers its own seed through dry spells. Each bead starts
  // from the position of the cloth at release, then follows a ballistic arc.
  for(int i=0;i<74;i++){
   Random flow(17923+i*851);
   float z=flow(-.79f,5.8f),start=flow();
   bool leak=i<8;
   if(leak)z=(i<3?1.398f:i<6?2.054f:3.618f)+flow(-.014f,.014f);
   float rate=leak?flow(3.14f,5.4f):flow(.33f,1.46f);
   float cycle=start+rate*sec;
   for(int k=0;k<(leak?4:1);k++){
    float age=(fr(cycle)+k)/rate;
    if(age>.66f)continue;
    Random splash(7319+i*1753+(int(floorf(cycle))-k)*83);
    float vx=splash(-.016f,.113f),vz=splash(-.084f,.069f);
    float release=splash(.008f,leak?.44f:.17f);
    V root=Night::valance(z,1.f,t-age*24.f/137.f);
    auto dropAt=[&](float a){
      return root+V(vx*a-.062f*a*a,-a*(release+4.905f*a),vz*a);
    };
    V q=dropAt(age);if(q.y<-.034f)continue;
    float diam=splash(.00064f,.00155f),a=splash(.19f,.49f);
    float warmth=ss(1.15f,.28f,fabsf(q.y-1.58f))*ss(.62f,.1f,fabsf(z-.46f));
    V col=lerp(V(.428f,.731f,.892f),V(.982f,.646f,.314f),warmth*.86f);
    strand(q,dropAt(age+splash(.008f,.017f)),diam,a,col,true);
    if(leak&&splash()>.54f&&age>.079f){
     V trail=dropAt(age-.016f)+V(.004f,.002f,-.003f);
     strand(trail,trail-Y*(age*.064f),diam*.55f,a*.48f,col,false);
    }
    if(q.y<.11f){
     V p0=q-Y*(q.y+.029f);
     for(int j=0;j<3;j++){
      V d=pol(splash(0,TAU))*splash(.015f,.062f);
      V p1=p0+d+Y*splash(.007f,.037f);
      strand(p1,p1+d*.19f+Y*.006f,.00078f,a*.66f,col,false);
     }
    }
   }
  }
}
void Shot::mist(){
  float sec=t*(137.f/24.f);
  // The cooler night air condenses steam beside the far stall. A warm plume is
  // visible in the cross-light under the red plastic shades.
  auto cloud=[&](V center,float rx,float ry,V tint,float density,float speed,float key){
   V p0=lens.cam(center);if(p0.z<.16f)return;
   V p1=lens.project(p0);
   float sx=lens.f*rx/p0.z,sy=lens.f*ry/p0.z;
   int x0=max(0,int(p1.x-sx)),x1=min(W-1,int(p1.x+sx));
   int y0=max(0,int(p1.y-sy)),y1=min(H-1,int(p1.y+sy));
   for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
    int i=y*W+x;
    // Integrate the visible depth of the plume, including its near edge.
    // This happens before defocus so the fog cannot cut a sharp outline
    // around a distant raincoat or an out-of-focus canopy.
    float pass=ss(1.14f,.79f,p.iz[i]/p1.z);if(pass<=0)continue;
    float u=(x-p1.x)/sx,v=(y-p1.y)/sy;
    float d=1-u*u-v*v;if(d<=0)continue;
    V q(2*u+.31f*sin(4*v+sec*.9f)+key,2.9f*v+sec*speed,key+.15f*sec);
    float f=cl(.39f+.65f*fb(q));
    im[i]=lerp(im[i],tint,density*pass*d*d*f);
   }
  };
  cloud(V(.72f,1.34f,3.87f),.646f,.891f,V(.292f,.391f,.397f),.28f,.78f,8.5f);
  cloud(V(1.53f,1.32f,6.51f),1.68f,1.62f,V(.136f,.348f,.449f),.37f,.47f,3.9f);
  cloud(V(-.076f,1.52f,1.31f),.441f,.398f,V(.127f,.126f,.088f),.182f,.493f,4.12f);
}

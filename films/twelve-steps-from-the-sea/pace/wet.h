#pragma once
// The falling path and the capillary wave refer to the same world-space
// impact. A new impact in a given cell has a new size and position.
struct RainImpact {
 float x,y,t,size;
 RainImpact(int i,int j,float seconds,bool next=false){
  float seed=chash(i,j,912),rate=.72f+seed*.93f;
  float cycle=seconds*rate+fract(seed*271.13f);
  int id=int(floorf(cycle))+int(next);
  size=chash(i,j,212+id*23);
  x=(i+.18f+.64f*chash(i,j,501+id*17))*.089f;
  y=(j+.19f+.62f*chash(i,j,170+id*11))*.097f;
  t=(cycle-id)/rate;
 }
};
struct GroundEvent {
 V centre,along,across;
 float age,release,fore,sign,speed;
 GroundEvent(int n,float f){
  centre={xpos(n),ypos(n),0};
  along={cosf(azimuth(n)),sinf(azimuth(n)),0};
  across={-along.y,along.x,0};
  age=n>0?(f-tap[n-1])/24.f:9.f;
  release=(f-footOff(n+2))/24.f;
  fore=age-(loadTime(n)-.41f)/24.f;
  sign=n&1?-1.f:1.f;speed=.189f+.057f*rnd(n+23);
 }
};
void Expose::cityFloor(){
 vector<V> reflection=C;vector<float> distance=Z;
 vector<uint8_t> reflected=layer;fill(layer.begin(),layer.end(),0);
 vector<GroundEvent> events;
 for(int n=-1;n<=5;n++){
  GroundEvent e(n,f);
  if((e.age>=0&&e.age<1.f)||(e.release>=0&&e.release<1.41f))events.push_back(e);
 }
 for(int j=0,k=0;j<H;j++)for(int i=0;i<W;i++,k++){
  V d=ray(i+.5f,j+.5f);
  float zd=-eye.z/min(-.023f,d.z);V point=eye+d*zd;
  float x=point.x,y=point.y;
  float sharp=sm(.621f,.014f,abs(y)),away=sm(.27f,1.85f,y),wet=sm(-.04f,-.302f,y);
  float rough=fb(x*33.f,61.f*y,55),crush=fb(x*122,y*119,17);
  float stone=d2(x*449.f,y*462.f,873),grain=d2(x*1328.f,y*1422.f,33);
  float scuff=stone*.39f+.41f*crush+.36f*grain;
  float patch=fb(x*4.35f,y*5.4f,237);
  float paper=sm(.261f,.078f,patch+rough*.41f+.207f*crush);
  V off{};float ring=0,print=0;
  if(abs(y)<.54f){
   for(const auto &hit:events){
    V d=point-hit.centre;
    if(abs(d.x)>.35f||abs(d.y)>.293f)continue;
    float dx=dot(d,hit.along),dy=dot(d,hit.across);
    // A rubbed-out tread in the water survives the toe-off for a beat.
    if(hit.release>=0&&hit.release<1.41f&&abs(dx)<.138f&&abs(dy)<.061f){
     float heel=sqrtf(sq(max(0.f,abs(dx+.083f)-.010f))+sq(dy))-.027f;
     float toe=sqrtf(sq(max(0.f,abs(dx-.055f)-.022f))+sq(dy+.0029f*hit.sign))-.0417f;
     float margin=min(heel,toe)+.0019f*stone+.0038f*rough;
     float tread=sm(.0025f,-.0019f,margin)*sm(.267f,-.142f,scuff+.57f*rough);
     print+=sm(1.41f,.04f,hit.release)*(tread-.34f*gauss((margin-.0018f)*463.f));
    }
    if(hit.age>=1.f)continue;
    auto wave=[&](float u,float v,float age,float amp,float width){
     if(age<0||age>.837f)return;
     float axis=max(0.f,abs(u)-width);
     float r=sqrtf(sq(axis)+sq(v));
     float delta=r-(.0302f+age*hit.speed)+.0031f*crush+.0061f*rough+.008f*patch;
     if(abs(delta)>.048f||r<.012f)return;
     float wetPatch=sm(.157f,-.176f,patch+1.21f*rough+.77f*crush+.56f*stone);
     wetPatch*=.30f+.70f*sm(-.03f,.63f,abs(v)/r+1.09f*rough);
     float strength=amp*sm(.838f,.018f,age)*sm(.0f,.027f,age)*(.031f+.937f*wetPatch);
     float wave=(gauss(delta*238.f)-.74f*gauss((delta+.0076f)*239.f)
              +.28f*gauss((delta+.0186f)*184.f))*strength;
     ring+=wave;
     off+=(hit.along*copysignf(axis,u)+hit.across*v)*(wave/r);
    };
    wave(dx+.089f,dy+.0059f*hit.sign,hit.age,.622f,.0095f);
    wave(dx-.056f,.898f*dy-.0027f*hit.sign,hit.fore,.55f,.025f);
   }
  }
  if(y<1.7f){
   RainImpact drop(int(floorf(x/.089f)),int(floorf(y/.097f)),s);
   if(drop.t<.37f){
    float rx=x-drop.x,ry=y-drop.y;
    float rad=sqrtf(rx*rx+ry*ry);
    float dr=rad-drop.t*(.075f+.041f*drop.size)+.00046f*rough;
    if(abs(dr)<.008f){
     float b=gauss(dr*894.f)-.673f*gauss((dr+.0021f)*762.f);
     float q=b*sm(.36f,.011f,drop.t)*sm(.0f,.0036f,rad)*(.3f+.7f*paper)*(.49f+.61f*drop.size)
          *sm(.045f,.032f,rad);
     ring+=.56f*q;off+=V(rx,ry,0)*(q*.46f/max(.001f,rad));
    }
   }
  }
  float u=(i+.5f)/W,v=(j+.5f)/H;
  float dx=(rough*.46f+crush*.71f+scuff*.53f)*sharp+.33f*away*fb(u*26,v*95,44);
  float nx=(dx+.235f*rough+.019f*sinf(392*y+31*x+s*4.15f)+.79f*off.x);
  float ny=(crush*.54f+.504f*rough+.371f*stone+.612f*off.y);
  float norm=1.f+.55f*scuff*sharp+.29f*rough+.12f*ring-.21f*print;
  float horiz=u+.334f*cam+.037f*nx+.009f*ny-.024f*v;
  V backdrop=V(.064,.131,.164)*(.882f+rough*.429f)+V(.10,.162,.19)*sm(.48f,.87f,v);
  float orange=glow((horiz-.716f)*14.43f)+glow((horiz-.371f)*22.f)*.565f;
  float cold=glow((horiz-.153f)*16.71f)+glow((horiz-.867f)*21.24f)+.321f*glow((horiz-.407f)*34.2f);
  float red=glow((horiz-.029f-s*.111f)*27.f)+.57f*glow((horiz-.27f-s*.135f)*49.7f);
  float headlight=glow((horiz-1.72f+s*.33f)*23.f)+glow((horiz-1.794f+s*.33f)*24.f);
  float sky=sm(.88f,.17f,v);
  backdrop+=V(.815,.39,.14)*orange*(.48f+.64f*sky)+V(.156,.53,.633)*cold*(.71f+.46f*sky)+V(.881,.067,.025)*red*.69f;
  backdrop+=V(1.28,1.05,.66)*headlight*(.24f+sky*.97f);
  backdrop+=V(.16,.34,.439)*(.321f+.092f*gauss((horiz-.58f)*7.43f));
  float shine=sm(.19f,.47f,scuff+.41f*rough+ring*.41f)*paper;
  V terr=V(.152,.174,.181)*(.68f+.26f*patch+scuff+.29f*rough);
  float gxj=abs(fract(x/.653f+.386f+.5f*floorf(y/.342f+.26f))-.5f);
  float gyj=abs(fract(y/.342f+.26f)-.5f);
  float joint=min(.653f*(.5f-gxj),.342f*(.5f-gyj))+.0008f*stone+.00178f*crush+.0011f*rough;
  float groove=sm(.00136f,.0031f,joint);
  terr*=.39f+.61f*groove;
  float slick=.36f+.573f*paper;
  V col=mix(terr,backdrop*(.782f+.229f*rough+.144f*crush+.14f*scuff),slick*.88f);
  col+=V(.139,.134,.113)*shine+backdrop*.49f*shine;
  col*=norm*(.672f+.328f*groove)*(.63f+.26f*sky+.117f*away);
  col+=backdrop*(ring*.53f+.26f*off.x+.18f*off.y);
  col+=backdrop*(.165f*gauss((joint-.00324f)*1390.f)*sm(-.07f,.35f,scuff));
  // A continuous strip of brass, set flush with the pavers.
  if(abs(x)<.016f){
   float brush=fb(x*1282.f,y*18.f,2);
   float scratch=sm(.239f,.473f,brush+crush*.46f);
   float high=gauss((y+.06f)*5.91f);
   float l=abs(x+.00035f*stone);
   float patina=sm(.081f,.381f,crush+.44f*rough+.226f*scuff);
   V metal=mix(V(.871,.642,.374),V(.249,.235,.171),.61f*patina)*(.72f+.32f*brush+.22f*stone+.18f*high);
   metal+=V(.96,.71,.43)*gauss((l-.01065f)*1323.f)*(.689f+.42f*crush)+backdrop*(.26f+.12f*scratch);
   metal*=sm(.0135f,.0093f,l)*(.76f+.39f*rough+.15f*off.y);
   col=mix(col,metal,sm(.0147f,.0127f,l));
  }
  V a=shadowfall(point,right),b=shadowfall(point,left);
  float contact=max(a.x,b.x),meniscus=max(a.z,b.z);
  float shade=(1-contact*.74f)*(1-.39f*max(a.y,b.y));
  col*=shade;
  float breakage=(1.35f-.55f*paper+.72f*(1-groove))*sm(1.13f,.21f,contact);
  float wx=i+(nx*.0146f+off.x*.021f)*W*(.43f+1.32f*wet)*breakage;
  float wy=j+(ny*.023f+off.y*.052f)*H*(.62f+1.31f*wet)*breakage;
  int xx=clamp(int(wx),0,W-1),yy=clamp(int(wy),0,H-1),index=xx+yy*W;
  if(distance[index]<990.0f){
   V reflectionCol=reflection[index]*V(.462,.525,.563);
   float amount=(.584f+.311f*paper-.19f*rough-.09f*scuff)*sm(.61f,.068f,abs(y))*(1-.69f*sm(.014f,.0108f,abs(x)));
   amount=sat(amount*(.68f+.32f*groove)*(1-.34f*abs(ring)));
   col=mix(col,reflectionCol+V(.013,.031,.036)*shade,amount);
   if(amount>.52f)layer[k]=reflected[index];
  }
  col+=meniscus*(.21f+.64f*paper)*sm(-.11f,.31f,crush+.32f*scuff)*(V(.061,.079,.083)+backdrop*.29f);
  if(y>.36f){
   float u1=u+.61f*cam,v1=v-.53f*f/113;
   float lights=.22f+.51f*sm(.91f,.22f,v)+.114f*rough;
   V shop=V(.044,.128,.146)*(.83f+.28f*cosf((u1+.11f)*14.f))+.341f*backdrop;
   for(int p=0;p<9;p++){
    float lx=rnd(293u+p)*1.8f,ly=.036f+.35f*rnd(5674u+p*39);
    float aa=(u1-lx)*29,bb=(v-ly)*16.4f,z=aa*aa+bb*bb;
    if(z<9.f)shop+=(p%3==0?V(.98,.191,.026):p%3==1?V(.93,.71,.437):V(.214,.637,.79))*(sm(1.78f,.49f,z)*.477f+.37f*glow(z));
   }
   col=mix(col,shop,sm(.74f,2.3f,y));
  }
  C[k]=max0(col);Z[k]=zd;
 }
}
void Expose::drizzle(){
 // A heel landing forces a little water sideways. A second, lower spray
 // leaves the outside of the forefoot as its own contact patch grows.
 for(int p=0;p<5;p++){
  GroundEvent stamp(p+1,f);
  if(stamp.age<0||stamp.age>.39f)continue;
  for(int n=0;n<99;n++){
   int b=p*3234+n*1731+51;
   bool toe=rnd(b)>.48f;
   float dt=(toe?stamp.fore:stamp.age)-rnd(b+3)*.039f;
   if(dt<0||dt>.176f)continue;
   float angle=rnd(b+5)*tau;
   float wind=.098f+.54f*rnd(b+6);
   float jump=(.181f+.464f*rnd(b+10))*(toe?.778f:1.f);
   float z=jump*dt-4.90f*dt*dt;
   if(z<0)continue;
   float u=(toe?.058f:-.086f)+cosf(angle)*((toe?.064f:.038f)+wind*dt);
   float v=sinf(angle)*((toe?.043f:.028f)+wind*dt);
   V P=stamp.centre+stamp.along*u+stamp.across*v+V(0,0,z+.00053f);
   float water=sm(.31f,.035f,fb(P.x*4.35f,P.y*5.4f,237));
   if(water<.19f)continue;
   V c=mix(V(.393,.552,.604),V(.918,.688,.441),rnd(b+97)*.78f);
   float radius=.00021f+sq(rnd(b+241))*.00071f;
   bead(project(P),radius,c,(.29f+.84f*rnd(b+99))*(.46f+.54f*water));
  }
 }
 // Integrate a short segment of the falling path up to the pavement,
 // clipping each sample against legs, shoes and the plane of the water.
 for(int j=-5;j<=30;j++)for(int i=int(floorf(cam/.089f))-18;i<int(floorf(cam/.089f))+20;i++){
  RainImpact drop(i,j,s,true);
  float dt=-drop.t;
  if(dt>.186f)continue;
  float g=drop.size,vel=2.12f+2.56f*g,wind=.39f+.187f*g;
  float head=max(0.f,dt-.0097f),tail=dt+.0097f;
  V hit(drop.x,drop.y,0);
  V from=project(hit+V(-wind,-.19f,vel)*tail),to=project(hit+V(-wind,-.19f,vel)*head);
  if(min(from.z,to.z)<.25f || min(from.x,to.x)>W || max(from.x,to.x)<0 || from.y>=H || to.y<0)continue;
  float length=max(1.f,to.y-from.y);
  float width=clamp((.000077f+.00016f*g)*fl/to.z,.32f,1.09f);
  float brightness=(.046f+.111f*g*g)*sm(.215f,.032f,dt);
  for(int l=0;l<=length;l++){
   float t=l/length;
   V d=mix(from,to,t);
   int y=floorf(d.y),x=floorf(d.x);
   if(y<0||y>=H||x<1||x>=W-2)continue;
   float weight=brightness*(.17f+.83f*sinf(pi*t));
   for(int o=-1;o<=1;o++){
    int k=x+o+y*W;
    if(Z[k]+.0005f<d.z)continue;
    float ab=abs(d.x-x-.5f-o);
    float amount=weight*sat(.66f+width-ab);
    C[k]+=V(.843f,.94f,1.f)*amount;
   }
  }
 }
}
void Expose::lens(){
 // A small focus pull follows the searching shoe. Thereafter split the
 // depth of field between both vamps with a slight bias to the next heel.
 float lead=.852f-.246f*sm(26,51,f)-.242f*(sm(30,49,f)-sm(54,70,f)
           +sm(74,90,f)-sm(94,108,f));
 V subject=mix(right.p(18,-20,59),left.p(18,-20,59),lead);
 vector<V> acc=C;float focus=dot(subject-eye,F);
 vector<uint8_t> sweep=layer;
 shutter.extend(W,H,Z,layer,sweep);
 // Stratify time separately from the low-discrepancy pupil samples.
 const int N=19;float X[N],Y[N],T[N];
 for(int m=0;m<N;m++){
  float a=m*2.39996323f,r=sqrtf((m+.5f)/N);
  X[m]=r*cosf(a);Y[m]=r*sinf(a)*.862f;
  T[m]=(((m*7)%N)+.5f)/N-.5f;
 }
 for(int j=0,k=0;j<H;j++)for(int i=0;i<W;i++,k++){
  float z=Z[k];if(z<=.02f)continue;
  float r=min(.0179f,abs(1/z-1/focus)*.0146f)*W;
  float ax=(i+.5f)/W-.48f,ay=(j+.5f)/H-.498f;
  float shade=1.f-.28f*ax*ax-.46f*ay*ay;
  int id=sweep[k];
  V delta=id?shutter.group[id].travel(i,j):shutter.floorPath(eye+ray(i+.5f,j+.5f)*z);
  float spread=max(r,.64f*max(abs(delta.x),abs(delta.y)));
  if(spread<.71f){acc[k]=C[k]*shade;continue;}
  V b=C[k]*.18f;float w=.18f;
  float bias=1.46f*sm(.94f,3.1f,r);
  r*=sm(.51f,1.04f,r);
  for(int m=0;m<N;m++){
   float x=clamp(i+r*X[m]+T[m]*delta.x,0.f,W-1.001f);
   float y=clamp(j+r*Y[m]+T[m]*delta.y,0.f,H-1.001f);
   int l=int(x)+int(y)*W;
   if(Z[l]+.126f<min(focus,z)&&layer[l]!=id)continue;
   V c=mix(mix(C[l],C[l+1],fract(x)),mix(C[l+W],C[l+W+1],fract(x)),fract(y));
   float ww=1+bias*sm(.36f,1.17f,lum(c));b+=c*ww;w+=ww;
  }
  acc[k]=mix(C[k],b/w,sm(.67f,1.19f,spread))*shade;
 }
 C.swap(acc);
}

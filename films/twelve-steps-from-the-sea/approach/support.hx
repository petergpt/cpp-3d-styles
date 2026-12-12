// The shoe is measured from the back of the heel. The leather folds where
// the ball of the foot bears weight. The front sole stays on the paving
// while the heel comes away, then unfolds as the foot swings through.
struct Shoe {
 V heel,ankle,x,y,z;
 float stride,lift,roll,pressure,settle;
 V toeY,toeZ;
 static constexpr float ball=.166f;
 V at(float u,float v,float w)const{
  float q=w-ball,a=sat((q+.013f)/.026f);
  float eased=q>.013f?q:.013f*a*a;
  return heel+x*u+y*v+z*w+(toeZ-z)*eased+(toeY-y)*(a*v);
 }
};
struct Pace {
 // Each shoe centre crosses the cut on the very same stone as in 12b.
 // The seven remaining heel strikes land on the original sound cues.
 static constexpr int count=10;
 static constexpr float start[count]={-40,-21,-3,15,33,51,69,87,106,127};
 static constexpr float travel[count]={-2.0080f,-1.7675f,-1.5130f,-1.2685f,-1.0240f,-.7533f,-.5015f,-.2262f,0,-.0738f};
 static constexpr float lane[count]={-.062f,.058f,-.058f,.058f,-.058f,.061f,-.055f,.063f,-.066f,.071f};
 static constexpr float out[count]={.082f,.069f,.071f,.079f,.069f,.065f,.081f,.061f,.110f,.026f};
 static constexpr float landing[count]={.097f,.077f,.093f,.089f,.087f,.096f,.079f,.082f,.064f,.043f};
 static constexpr float flat[count]={2.87f,2.66f,3.14f,2.94f,2.93f,3.46f,2.91f,3.31f,3.72f,4.1f};
 // A placement has its own heel-off, toe-off, peak heel angle and
 // clearance. These are indexed by the shoe that is LEAVING its mark.
 static constexpr float liftOff[count]={5.09f,5.29f,5.12f,4.77f,5.18f,4.93f,5.72f,6.33f,0,0};
 static constexpr float peel[count]={1.33f,2.96f,1.75f,1.10f,1.71f,1.01f,1.95f,2.42f,0,0};
 static constexpr float pitchOff[count]={.203f,.248f,.212f,.232f,.209f,.227f,.198f,.139f,0,0};
 static constexpr float air[count]={.0084f,.0080f,.0082f,.0102f,.0087f,.0093f,.0078f,.0061f,0,0};
 static constexpr float ankleHeight=.0762f,hipHeight=.832f;
 static constexpr float thigh=.39f,shin=.38f,ground=-.006f;
 V at{-.245f,ground,-.586f};
 float yaw=.873f;
 V x=orient(X,yaw),z=orient(Z,yaw);
 float frame,progress,side,vertical,step,stopping;
 float lift,look,dip,reach,load,lead,hipTilt;
 float brace,turn,compression,heave,check;
 V root;
 int mark;
 static float softMin(float a,float b,float band=.009f){
  float t=max(0.f,band-abs(a-b));
  return min(a,b)-.25f*t*t/band;
 }
 static float gauss(float x){return expf(-sq(x));}
 static int lastMark(float f){
  int m=0;while(m<count-1&&start[m+1]<=f)m++;return m;
 }
 static float release(int k){return start[k+1]+liftOff[k];}
 // Integrate the ankle drive twice. Acceleration grows through toe-off,
 // persists while the trailing shin straightens, then eases while the
 // foot passes the support. At either end both speed and acceleration
 // in the plane of the ground vanish.
 static float swingTravel(float r,int k){
  float toe=k==7?.123f:.072f;
  float brake=k==7?.216f:k&1?.249f:.266f;
  float end=k==7?.397f:.414f;
  float timing=k==7?-.013f:k==3?.019f:k==5?.006f:k&1?.012f:.003f;
  float u=r+timing*sq(4*r*(1-r));
  auto drift=[&](float t){
   auto ramp=[](float v){v=max(0.f,v);return v*v*v;};
   return (ramp(t)-ramp(t-toe))/(6*toe)-(ramp(t-brake)-ramp(t-end))/(6*(end-brake));
  };
  float d=.5f*drift(min(u,1-u))/drift(.5f);
  return u<.5f?d:1-d;
 }
 static int anchor(float f,int sign){
  int k=sign>0?1:0;
  while(k+2<count&&f>=start[k+2])k+=2;
  return k;
 }
 static float advance(float f,int k){
  if(k+2>=count)return 0;
  return sat((f-release(k))/(start[k+2]-release(k)));
 }
 static float footTravel(float f,int sign){
  int k=anchor(f,sign);
  return k+2<count?mix(travel[k],travel[k+2],swingTravel(advance(f,k),k)):travel[k];
 }
 static float separation(float f){
  return (footTravel(f,1)-footTravel(f,-1))*3.93f;
 }
 // A small spread in time gives the spine and arms their own inertia.
 static float twist(float t,float spread){
  return .37f*separation(t)+.245f*(separation(t-spread)+separation(t+spread))
        +.07f*(separation(t-2*spread)+separation(t+2*spread));
 }
 static P pressure(int k,float t){
  int sign=k&1?1:-1;
  float age=t-start[k];
  float pad;
  if(k<8){
   float u=sat(age/(release(k)-start[k]));
   pad=.028f+.048f*ss(0,.283f,u)+.047f*ss(.19f,.823f,u)+.055f*ss(.585f,.998f,u);
  }else{
   // The penultimate near shoe brakes. It remains flat when the other
   // foot comes alongside, and takes the weight again for the reach.
   pad=.032f+.041f*ss(0,5.2f,age)+.036f*ss(2.4f,14.9f,age)
        +.012f*gauss((t-128)/5.3f)-.013f*ss(132,146,t)+.047f*ss(152,171,t);
  }
  float across=lane[k]+sign*((pad-.12f)*sinf(out[k])+.0072f-.0124f*ss(2,17,age));
  return {across,travel[k]+pad};
 }
 static P centreOfPressure(float f){
  if(f<start[0])return {lane[0],travel[0]+.028f+(f-start[0])*.0134f};
  int k=lastMark(f);
  P now=pressure(k,f);
  if(!k)return now;
  P old=pressure(k-1,f);
  float weight=k==9?(.525f*ss(127,136.5f,f)-.084f*ss(137,145,f)-.284f*ss(152,170,f)):
                       ss(start[k],release(k-1),f);
  return old+(now-old)*weight;
 }
 // Linearised inverted pendulum. Convolving the path of the pressure
 // centre with exp(-|time|/sqrt(h/g)) gives a continuous centre of mass
 // through both planted feet. The preview includes her actual final
 // footprint, so the slowing begins before the last heel strike.
 static P balance(float f){
  double x=0,z=0,massX=0,massZ=0;
  for(int i=-43;i<=43;i++){
   P p=centreOfPressure(f+i);
   float wx=expf(-abs(i)/6.38f),wz=expf(-abs(i)/7.11f);
   x+=double(wx)*p.x;z+=double(wz)*p.y;massX+=wx;massZ+=wz;
  }
  return {float(x/massX),float(z/massZ)};
 }
 V joint(int sign)const{
  return root+Y*(hipHeight+sign*hipTilt)+x*(.073f*sign)+z*(.0102f*sign*lead);
 }
 static float impulse(float f,float delay,float width){
  const float strength[count]={.98f,.92f,1.f,.89f,1.08f,.94f,1.04f,.87f,1.17f,.68f};
  float q=0;
  for(int k=0;k<count;k++)q+=strength[k]*gauss((f-start[k]-delay)/width);
  return q;
 }
 Pace(float f):frame(f){
  mark=lastMark(f);
  // She has spotted the tree before she stops. The eyes climb first,
  // then the umbrella clears her view. One arm starts back down while
  // she is still looking up. The reach only follows the returning gaze.
  check=gauss((f-91.2f)/8.7f);
  brace=ss(93.5f,111.7f,f)-.79f*ss(116,133,f);
  stopping=ss(101,131.2f,f);
  step=1-stopping;
  turn=ss(88,132.5f,f);
  lift=ss(123,147.1f,f)-.162f*ss(153,173,f);
  look=.141f*ss(82,108,f)+.859f*ss(122,148.2f,f)-.998f*ss(151.3f,169.3f,f);
  dip=ss(151.7f,174.6f,f);
  reach=.104f*ss(138.5f,153.7f,f)+.896f*ss(146.3f,173,f);
  P mass=balance(f);
  side=1.072f*mass.x-.0016f+.0021f*check-.002f*gauss((f-133)/5.3f);
  load=side/.031f;
  lead=twist(f+.62f,2.83f);
  hipTilt=-.00223f*load-.00105f*lead+.0035f*dip;
  compression=impulse(f,3.63f+.72f*ss(3,12,f),3.83f);
  heave=impulse(f,10.88f,4.91f)*(1-ss(109,130,f));
  // The upper body goes first on the long right steps. This keeps the
  // leading shin clear as she lowers a heel instead of dropping the pelvis
  // in a single frame to accommodate a fully extended knee.
  float carry=.0143f*ss(1.2f,14.2f,f)*ss(109,96,f)
              +.0061f*gauss((f-49.8f)/6.7f)+.0091f*gauss((f-84.4f)/6.4f);
  // When the hand comes forward, send her seat back. The weight
  // remains over the near forefoot even before she touches the tree.
  float forward=mass.y-.055f+.0022f*lead-.0039f*check+.0061f*brace+carry
               +.0183f*stopping+.0073f*gauss((f-130.4f)/6.f)-.0124f*look
               +.0094f*ss(121,141,f)-.0932f*dip;
  progress=forward-.061f;
  vertical=.0066f*heave-.0069f*compression-.0038f*brace+.0044f*look-.0137f*dip
            +.00282f*ss(7.8f,0,f)-.0019f*impulse(f,-.95f,4.08f)*ss(1.6f,10.f,f);
  root=at+z*forward+x*side+Y*vertical;
  // Preserve a reserve even on the longer right step. Both legs share
  // this height before the two-bone solves, including subframe samples.
  for(int sign:{-1,1}){
   V delta=joint(sign)-foot(sign).ankle;
   float limit=sqrtf(max(.001f,sq(thigh+shin-.0039f)-delta.x*delta.x-delta.z*delta.z));
   root.y+=softMin(delta.y,limit,.009f)-delta.y;
  }
  vertical=root.y-at.y;
 }
 Shoe foot(int sign)const{
  int k=anchor(frame,sign),next=k+2<count?k+2:k;
  float r=advance(frame,k),adv=swingTravel(r,k);
  auto setDown=[&](int m){
   float dt=frame-start[m],before=m==9?1.78f:1.24f;
   return landing[m]*(1-ss(-before,flat[m],dt))/(1-ss(-before,flat[m],0));
  };
  float up=setDown(k),down=0;
  if(k!=next){
   float trail=start[k+1];
   float delay=k==1?1.39f:k==7?3.38f:2.67f;
   float unload=ss(trail-peel[k],release(k)+delay,frame);
   if(k!=1)unload*=.52f+.48f*unload;
   down=pitchOff[k]*unload*(1-ss(.126f,.649f,r));
   up+=setDown(next)*ss(.476f,.867f,r);
  }
  float angle=up-down,foreAngle=up-down*ss(.02f,.471f,r);
  float swing=sq(sinf(PI*r)),lift=air[k]*sq(4*r*(1-r))
              *(1.286f+.54f*(.5f-r)+.21f*gauss((r-.231f)/.166f)-.249f*gauss((r-.536f)/.155f));
  float lateral=mix(lane[k],lane[next],adv)+sign*.0057f*swing;
  float along=mix(travel[k],travel[next],adv);
  float yaw1=yaw-sign*(mix(out[k],out[next],adv)+.020f*swing);
  V xr=orient(X,yaw1),forward=orient(Z,yaw1);
  auto aim=[&](float theta){return forward*cosf(theta)+Y*sinf(theta);};
  auto normal=[&](float theta){return Y*cosf(theta)-forward*sinf(theta);};
  V bearing=aim(up),d=aim(angle),tip=aim(foreAngle),y=normal(angle);
  // Compose a heel rocker and a forefoot rocker. Both angles are smooth
  // when the sole passes horizontal, with no abrupt change of pivot.
  V heel=at+z*along+(z-forward)*.120f+x*lateral+Y*lift+(forward-bearing)*.013f
          +(bearing-d)*Shoe::ball+(bearing-tip)*(.198f-Shoe::ball);
  float age=frame-start[k];
  float pressure=ss(.07f,4.08f,age)*(k==next?1:1-ss(start[k+1]-peel[k]-1.63f,release(k),frame));
  float settle=ss(0,2.95f,age)*ss(9.1f,2.99f,age);
  float pad=.00094f*pressure+.00158f*(1-expf(-age*.878f))*expf(-age*.562f);
  return {heel,heel+y*(ankleHeight-pad)+d*.056f,xr,y,d,along,lift,angle,pressure,settle,normal(foreAngle),tip};
 }
};

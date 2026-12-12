// Lumbar bend, shoulder girdle and gaze have separate response times.
// All motion is evaluated in continuous picture time, including shutter
// samples. No state from an earlier rendered frame is needed.
struct Upper {
 V hip,x,f,up,neck,grip,cane,apex;
 float yaw,pitch,breath,shift,swing,lag,roll,hood,headPitch,headYaw;
 float headLean,bend,reset,soften,follow,fall;
 V p(float lr,float y,float fb)const{
  float t=ss(.828f,1.315f,y);
  float curve=4*t*(1-t)*bend;
  return hip+up*(y-Pace::hipHeight)+x*lr+f*(fb-curve);
 }
 HeadFrame head()const{return {neck,headYaw,headLean,headPitch};}
 Upper(const Pace&a){
  float t=a.frame,sec=t/24.f;
  float energy=1-ss(103.5f,134,t);
  auto bump=[&](float at,float span){return Pace::gauss((t-at)/span);};
  float braking=ss(95,118,t)-ss(119,141,t);
  reset=ss(124.4f,150.1f,t)-ss(154.8f,172.3f,t);
  // As one hip advances the opposite shoulder follows. The free arm and
  // the lower folds of the mac carry on after the trunk reverses.
  shift=Pace::twist(t-1.33f,3.18f)*energy;
  lag=Pace::twist(t-3.09f,4.07f)*energy;
  swing=Pace::balance(t-1.2f).x*(energy/.031f);
  fall=Pace::impulse(t,5.38f,3.93f)-.66f*Pace::impulse(t,12.41f,4.4f);
  follow=Pace::impulse(t,7.81f,4.18f)-.64f*Pace::impulse(t,13.98f,4.87f);
  soften=.43f*a.compression+.57f*fall;
  breath=.0036f*sine(1.94f*sec-.97f)+.0024f*bump(123.5f,8.4f)+.0041f*bump(147,9);
  hip=a.root+Y*Pace::hipHeight;
  yaw=a.yaw-.069f*shift-.011f*swing+.055f*a.turn+.204f*a.lift-.231f*a.dip
      +.014f*bump(44,8.7f)-.018f*bump(84,10.92f)+.007f*sine(1.67f*sec);
  x=orient(X,yaw);
  V z=orient(Z,yaw);
  pitch=.176f+.019f*a.step+.011f*soften+.025f*braking-.138f*reset+.477f*a.dip
        -.016f*a.check+.0094f*bump(30.5f,7.86f)+.0039f*sine(2.21f*sec);
  roll=.017f*swing+.0085f*shift-.012f-.023f*braking-.067f*a.dip+.009f*reset;
  up=unit(Y+z*pitch+x*roll);
  f=unit(cross(x,up));x=unit(cross(up,f));
  bend=.0131f+.0042f*a.step+.0023f*soften-.004f*reset+.0034f*a.dip;
  neck=p(-.003f-.0032f*shift,1.300f+breath+.0022f*a.compression-.001f*follow,
          .055f-.0057f*reset+.0027f*fall+.0063f*a.dip);
  // She checks the wet paving, catches sight of a root, then follows
  // the trunk up and only afterwards looks back to where she will touch.
  headLean=-.018f-.017f*swing-.086f*a.look+.016f*bump(91,8.3f)-.009f*lag;
  headYaw=a.yaw-.019f*shift+.01f*lag+.036f*bump(32,10.1f)+.118f*ss(73,106,t)
          +.13f*ss(110,144,t)+.209f*ss(151,170,t)+.0085f*sine(1.82f*sec)+.024f*a.check;
  headPitch=.344f+.043f*a.step+.012f*follow-.009f*fall+.016f*sine(1.12f*sec)
            +.034f*bump(32.2f,7.9f)-.042f*bump(72.1f,14.3f)-.036f*a.check
            -.642f*a.look+.039f*bump(111,5.83f)+.489f*ss(152.1f,171.1f,t);
  // The raised right shoulder insulates the wrist from part of the
  // downward impact. A wrist correction propagates up to the crown.
  float raise=a.lift,angle=ss(126.4f,150.1f,t)-.172f*ss(157,173,t);
  float wrist=.0054f*a.compression-.0039f*follow+.0032f*swing+.0058f*braking-.0042f*bump(74,5.6f);
  float fore=.297f-.021f*lag-.0093f*a.check-.108f*raise-.012f*bump(153,7.5f);
  grip=p(.157f+.169f*raise-.009f*swing+.012f*braking,1.106f+.279f*raise+wrist+.049f*a.dip,fore);
  float gust=.011f*sine(sec*2.321f+.71f)+.006f*sine(sec*4.245f-.63f);
  float recoil=.017f*follow-.010f*fall+.033f*bump(151.7f,4.36f)+.016f*bump(92,5.2f)
              -.018f*bump(119,5.71f)-.013f*bump(162,4.73f);
  V axis=Y+f*(-.172f-.174f*angle+recoil+gust)+x*(.004f+.207f*angle+.021f*lag-.76f*gust);
  cane=unit(axis);
  apex=grip+cane*.72f;
  hood=.17f+.019f*swing-.013f*shift+.097f*angle+.38f*gust+.017f*braking;
 }
};
struct Arm {
 V shoulder,elbow,hand;
 // Bark-space contact from the adjoining close shot. The elbow plane
 // and palm settle onto this mark while the other arm carries the canopy.
 static constexpr V touch={-.911421776f,.700221300f,-.431293249f};
 static constexpr V socket={-.637412548f,1.120166421f,-.573319137f};
 static constexpr V elbowMark={-.733380675f,.860950351f,-.555259109f};
 static constexpr V touchNormal={-.558358848f,-.026990239f,-.829160452f};
 static constexpr V touchAxis={-.699091792f,-.522812665f,.487788498f};
 static V freeShoulder(const Pace&a,const Upper&b){
  return b.p(-.158f,1.228f+b.breath+.014f*a.reach+.0049f*b.swing,.009f+.05f*a.reach+.0045f*b.fall);
 }
 Arm(const Pace&a,const Upper&b,int sign){
  float t=a.frame,reach=a.reach;
  if(sign>0){
   shoulder=b.p(.158f,1.24f+b.breath+.044f*a.lift-.0049f*b.swing,.009f+.018f*a.lift+.0045f*b.fall);
   hand=b.grip;
   V guide=b.x*(.44f+.38f*a.lift)-b.up*(.94f-.08f*a.lift)-b.f*(.39f+.57f*a.lift);
   elbow=jointBend(shoulder,hand,guide,.277f,.27f);
   return;
  }
  float settle=ss(158.7f,173,t);
  // Let the shoulder blade travel forward over the ribs. Carry just
  // the required protraction through the reach, preserving the motion
  // of the spine all the way to the bark.
  static const V protract=[](){
   Pace end(173);Upper torso(end);return socket-freeShoulder(end,torso);
  }();
  shoulder=freeShoulder(a,b)+protract*ss(149.6f,173,t);
  // A light, bent pendulum hanging from the near shoulder. Length is
  // conserved. Forearm flexion absorbs the arm's swing at the stop.
  float arc=.113f*b.lag+.015f*b.shift+.022f*b.swing+.018f*a.check;
  float floatBack=Pace::gauss((t-112.4f)/9.54f);
  float check=Pace::gauss((t-127.4f)/8.51f);
  float angle=-.262f+arc-.037f*floatBack+.061f*check+.043f*b.reset;
  float bend=.489f+.061f*b.shift+.044f*b.follow+.112f*a.brace+.045f*b.reset+.029f*check;
  V upper=unit(a.z*sinf(angle)-Y*cosf(angle)-a.x*(.185f+.024f*b.swing));
  V lower=unit(a.z*sinf(angle+bend)-Y*cosf(angle+bend)-a.x*(.066f-.022f*b.swing));
  V looseElbow=shoulder+upper*.277f,rest=looseElbow+lower*.27f;
  V hover=b.p(-.243f,.796f,.161f),seek=b.p(-.26f,.944f,.402f);
  hand=cubic(rest,hover,seek,touch,reach);
  V loose=unit(looseElbow-(rest+shoulder)*.5f);
  V reachGuide=-b.x*.401f-b.f*(.94f-.49f*reach)-b.up*(.22f+.65f*reach);
  V plane=mix(loose,reachGuide,ss(.03f,.72f,reach));
  plane=mix(plane,unit(elbowMark-(touch+socket)*.5f),settle);
  elbow=jointBend(shoulder,hand,plane,.277f,.27f);
 }
};

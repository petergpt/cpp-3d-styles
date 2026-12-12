// The warm maple court is lit through a cold glazed aisle. Evaluate the bounced
// daylight, occlusion and material variation in object space, in display RGB units.
inline float grain(float x,float z,float px){
 float n=noise(x*31,z*31)*.85f+noise(x*98,z*98)*1.2f;
 if(px<.007f)n+=noise(x*330,z*330)*2.85f;
 return n;
}
V Frame::shade(V p,V d,Pixel px,float aa,float sx){
 float x=p.x,y=p.y,z=p.z,a=px.u,b=px.v,k=px.w;
 V c{};
 // The sunlit gallery is raised slightly above the floor inside the door. The
 // pitched glazing casts two thin diagonal shadows over its polished apron.
 auto gallery=[&](){
  V fp=cam.o+d*((-.104f-cam.o.y)/max(d.y,.0001f));
  float zone=fp.z+.041f*(fp.x+1.5f);
  float band=dist(zone-2.987f,3.061f);
  float edge=fp.x+3.102f;
  float foot=aa/max(.17f,d.y);
  V c=V{225,225,222}-V{48,40,39}*stripFilter(band,.188f,foot+.041f);
  if(edge<.10f){
   V wall=mix(V{141,155,155},V{165,173,168},smooth(.0f,1.15f,-edge));
   wall=wall-18*line(edge+.024f,.023f,foot)-9*fall(edge+.07f,.09f);
   wall=wall-12*line(dist(fp.z-2.012f,2.44f),.032f,foot);
   c=mix(wall,c,smooth(-foot-.023f,foot+.023f,edge));
  }
  return c;
 };
 auto nosing=[&](float offset,float stride,float width){
  float slope=d.z/max(.057f,fabsf(d.y));
  float footprint=aa*sqrtf(sq(cam.rt.z-slope*cam.rt.y)+sq(cam.dn.z-slope*cam.dn.y));
  footprint=max(aa,footprint);
  return stripFilter(offset,width,footprint)+stripFilter(offset-stride,width,footprint)+stripFilter(offset+stride,width,footprint);
 };
 switch(px.m){
 case Column:case ColumnBase:{
  float edge1=fabsf(x-CX),edge2=fabsf(x-EX);
  float cool=smooth(-.15f,-.98f,a);
  float q=smooth(-3.18f,-.35f,y);
  c=mix(V{168,166,160},V{181,184,184},q);
  c=mix(c,V{134,143,145}+((z-CZ)*3.0f+2.4f*q),cool);
  c=c-4*fall(edge1,.083f)-1*fall(edge2,.043f)-5*fall(y,.065f);
  c=c+2.2f*fall(y+1.15f,.44f)-3*smooth(-1.34f,-2.3f,y)-5*fall(y,.41f);
  float alb=fall(edge1-.064f,.014f)*smooth(.3f,.89f,-b);
  c=c-4*alb+3*fall(edge1-.105f,.018f)*smooth(.3f,.89f,-b);
  if(cool<.999f)c=c-24*sq(min(1.f,fabsf(sx)/.86f))*(1-cool)*smooth(126.f,145.f,float(frame));
  float gr=(fabsf(b)>.5f?x:z);
  c=c+noise(gr*2.f,y*4.f)*2.8f+noise(gr*11,y*42)*1.3f+noise(gr*5,y*14)*1.5f;
  float vein=noise(gr*1.7f,y*7);
  c=c+noise(gr*5.f+vein,y*51+vein*4)*1.65f+noise(gr*3,y*16+vein)*1.6f;
  float v=mod(y+.008f,CH);if(v>CH*.5f)v-=CH;
  float seam=1.f-fall(v,.009f);
  c=c-line(v,.002f,aa)*8-line(v-.004f,.002f,aa)*3+line(v+.005f,.0022f,aa)*8-1.7f*(1-seam);
  if(a<-.98f)c=c-4*line(z+1.608f,.003f,aa)-fall(z+1.608f,.016f)*3;
  if(px.m==ColumnBase)c=mix(V{162,168,169},V{94,114,116},cool)+9*(y+.03f)/.03f-31*fall(y+.027f,.004f);
  break;}
 case Floor:{
  float inside=smooth(DO-.6f,DO+.3f,z);
  c=mix(V{161,163,157},V{156,153,144},inside);
  if(x<CX+.40f)c=mix(c,V{141,153,154},smooth(CX+.4f,CX-.19f,x));
  float dx=max(0.f,max(CX-x,x-EX)),dz=max(0.f,max(CZ-z,z-JZ));
  float pier=sqrtf(dx*dx+dz*dz);
  c=c-22*fall(pier,.031f)-6*fall(pier,.18f);
  if(z<CZ)c=c+8*fall(pier,.55f)*smooth(CX-.4f,CX+.02f,x);
  if(x<CX+.15f && z<.28f)c=mix(c,V{143,154,157},smooth(CX+.17f,CX-.75f,x)*.77f);
  c=c+V{3,3,1}*fall(x-2.5f,1.5f)*fall(z+1.4f,.86f);
  // The polished floor picks up both curved bases and the dark inset beneath them.
  constexpr float turn=.158f;
  float u=min(x,A-x)+turn,v=turn-B-z;
  float run=sqrtf(sq(max(.0f,u))+sq(max(.0f,v)))-turn+min(.0f,max(u,v));
  run=sqrtf(sq(max(.0f,run))+sq(max(.0f,W-x)));
  c=c-22*fall(run,.033f)-7*fall(run,.121f)-5*fall(run,.0065f);
  c=c+V{10,12,15}*(fall(run,.58f)-fall(run,.125f));
  c=c-4*fall(z-DO,.055f)-11*fall(x-X,.025f);
  if(x<CX||z<CZ)c=c-line(z-CZ,.0039f,aa)*20-line(x-CX-.423f,.0024f,aa)*21;
  if(z>-2.57f)c=c-line(z+1.018f,.003f,aa)*16-line(dist(x-2.56f,3.43f),.002f,aa)*7;
  if(z>-.68f&&x>-.015f&&x<A+.015f){
   c=c-nosing(z+.128f,.023f,.0041f)*63;
  }
  // The satin floor brightens at grazing angles and carries a broad return from the long glass wall.
  if(x>CX){
   c=c+V{13,15,15}*fall(d.y-.094f,.177f)-V{5,5,4};
   c=c+V{7,9,12}*fall(x-2.52f,.81f)*fall(z+.98f,.85f);

   c=c-(4.4f*fall(x-X,.21f)+5*fall(x-DR,.081f))*fall(z-DO,.6f);
   c=c-5*fall(z-DO,.25f)*smooth(1.04f,1.81f,x);
  }
  if(x<0&&z>-1.69f&&z< -1.32f) {
   c=c-38*fall(x+.50f,.036f)*fall(z+1.526f,.042f)-18*fall(x+.60f,.028f)*fall(z+1.43f,.029f);
   c=c-13*line((x+.505f)+(z+1.526f)*.78f,.006f,aa)*fall(z+1.48f,.076f);
  }
  c=c+grain(x,z,aa);break;}
 case Post:c=b>.5f?V{145,150,149}+65*fall(x+.497f,.011f):V{47,51,55}+42*fall(a+.45f,.09f);break;
 case Plinth:c=V{122,117,103}-8*fall(p.y-1.2f,.51f);break;
 case Landing:case Tread:case Tread2:case Rise:case Rise2:{
  bool landing=px.m==Landing,ret=(x>A+S*.5f);float w=ret?TW-x:x;
  float nearLeft=fabsf(w),nearRight=fabsf(A-w);
  float r0=.265f,dx=max(max(r0-x,x-TW+r0),0.f),dz=max(z-Q+r0,0.f);
  float edge=r0-sqrtf(dx*dx+dz*dz);
  float spine=max(fabsf(x-A-S/2)-S*.5f,0.f),sd=sqrtf(sq(spine)+sq(max(z-3.824f,0.f)));
  if(landing){
   float ambient=smooth(.1f,3.5f,x),ao=min(edge,sd);
   c=mix(V{152,150,139},V{143,137,121},ambient);
   c=c-28*fall(ao,.031f)-9*fall(ao,.17f)-3.5f*fall(ao,.46f)-16*fall(ao,.008f);
   c=c+5*fall(x-.88f,.64f)*fall(z-4.39f,.69f);
   c=c+V{7,7,8}*smooth(3.46f,5.11f,z)+V{4,4,5}*fall(x-1.81f,.6f)-V{6,9,17}*fall(x,.47f);
   float sn=ret?3.437f:3.248f;
   c=c-nosing(z-sn,.026f,.0043f)*74.f;
   if(x>A&&x<A+S&&z<3.78f)c={111,101,86};
  }else{
   float near=min(nearLeft,nearRight);
   float u=ret?(b-z)/.285f:(z-b)/.263f;
   c=ret?V{135,127,107}:V{144,143,132};
   c=c-11*fall(near,.065f)-6*fall(near,.21f);
   if(!ret)c=c+V{6,9,12}*(x/A-.62f)+3*fall(z-3.25f,.82f)-2*fall(z-1.14f,.60f);
   if(ret)c=c+21*fall(u,.151f)+3*fall(u,.5f)-10*fall(1-u,.18f);
   else c=c-5*fall(u,.148f)-3*fall(u,.5f)+2*fall(1-u,.045f)-9*fall(near,.19f)*fall(u,.55f);
   if(px.m==Rise2)c=V{148,140,123}-17*fall(near,.1f);
   if(px.m==Rise)c=V{129,127,115}-16*fall(near,.1f);
  }
  c=c+.48f*grain(x,z,aa);break;}
 case Rail:case RailLedge:case RailTop:case RailCove:case RailReturn:{
  float front=sat(-b),far=smooth(-.52f,3.74f,z),mid=smooth(2.5f,5.58f,z);
  float across=smooth(.3f,3.5f,x);
  V outer=mix(V{178,183,182},V{191,197,195},smooth(.5f,1.89f,x));
  outer=outer-17*smooth(2.4f,4.52f,x);
  V side=V{155,158,157}-3.8f*sat(a);
  c=mix(side,outer,front);
  c=c-6*fall(z+B,.034f)*(1-front);
  c=mix(c,mix(V{147,145,135},V{146,141,125},across),far);
  c=c+3*fall(z-.6f,.54f)-5*mid*smooth(2.3f,3.9f,x);
  if(px.m==Rail){
   c=c-3*fall(k,.066f)-2*fall(1-k,.084f);
   float high=fall(z-1.42f,.89f);
   c=c-5.3f-V{7,8,11}*high+V{10,11,12}*smooth(2.63f,5.25f,z)+4*fall(z+.36f,.12f);
   c=c-7*fall(x+.63f,.46f)*front-6*fall(z+.53f,.06f)*(1-fabsf(b));
   c=c+6*fall(k-.43f,.55f)*fall(x-.02f,.19f)*fall(z-1.56f,1.61f);
   float slide=smooth(-1.48f,.02f,cam.o.z);
   c=c-V{7,9,12}*fall(x,.21f)*fall(z-1.60f,1.41f)*slide;
   c=c-V{7,9,9}*fall(x-1.66f,.14f)*fall(z+.58f,.14f)*smooth(-1.32f,-.86f,cam.o.z);
   c=c+V{3,3,4}*fall(x-A,.053f)*fall(z-.4f,1.79f);
   c=c+V{2,3,5}*fall(x-.03f,.32f)*fall(z-1.6f,1.95f);
   c=c-4*fall(k-.982f,.037f)*smooth(1.7f,3.2f,z);
   c=c+5*fall(x-3.21f,.79f)*front;
   c=c-V{3,4,5}*fall(x-.68f,1.37f)*smooth(.28f,.64f,k)*smooth(2.85f,.41f,z);
   c=c-3*fall(k,.21f)*smooth(1.f,4.5f,z);
   float joint=100;
   if(fabsf(a)>.98f){joint=dist(z+.535f,2.06f);if(x<.08f)joint=dist(z-3.86f,2.f);}
   if(z>Q-.02f)joint=dist(x-.45f,2.22f);
   if(z<-.63f && b<-.98f)joint=dist(x-4.21f,3.f);
   c=c-line(joint,.0018f,aa*1.3f)*10-2.6f*fall(joint,.015f);
  }else if(px.m==RailLedge){
   c=c+V{3,3,2}+2*fall(k,.005f)-V{10,13,19}*smooth(4.48f,.17f,z)-8*front;
   c=c+V{5,6,5}*fall(x,.48f)+2*mid-3*fall(k-.032f,.007f)-2.2f;
  }
  else if(px.m==RailTop){
   c=c+V{8,8,6}+3*fall(k,.006f)-V{11,15,18}*smooth(3.23f,-.37f,z)-12*front;
   c=c+V{2,1,0}*fall(z-4.8f,1.1f)+V{4,6,7}*fall(x,.49f)-4-3*smooth(2.1f,3.55f,x);
   c=c-2*line(dist(z-3.86f,2.f),.003f,aa);
   if(x>A+.10f&&x<A+S+.15f&&z<2.42f){
    c=mix(c,V{154,146,131}-6*fall(z+.52f,.24f),smooth(.061f,.202f,k));
    c=c-4*line(z+.427f,.003f,aa);
   }
  }
  else if(px.m==RailCove)c=c-(26+3*mid);
  else if(px.m==RailReturn){
   c=c+V{3,2,0}+V{8,9,13}*smooth(1.45f,4.65f,z)-12*fall(k-.087f,.027f);
   c=c-5.f*front-5*fall(x+.49f,.51f)*front;
   c=c-3*front-4*fall(k,.033f)-3.5f*smooth(3.63f,5.28f,z);
   c=c-V{14,15,17}*smooth(.18f,.85f,-a)*fall(z-.28f,.74f)*fall(k-.058f,.019f);
   c=c-V{18,20,21}*fall(z+.56f,.056f)*smooth(-1.45f,-.89f,cam.o.z)*smooth(1.39f,1.73f,x);
   c=c+V{6,7,9}*smooth(3.5f,5.7f,z);
   c=c-7*fall(k-.075f,.028f)*smooth(2.47f,-.90f,z);
   // Shadow where the underside of the projecting cap meets the lower reveal.
   float recess=fall(k-.064f,.0175f);
   c=c-V{10,11,13}*recess*(.54f+.78f*smooth(4.3f,2.0f,z))*(1-front);
   c=c-V{7,9,11}*recess*fall(x,.40f);
   if(x>A+.125f&&x<A+S-.125f&&z<3.8f)c=c-V{22,26,29}*smooth(.7f,1.04f,y);
   if(fabsf(a)>.85f)c=c-12*line(dist(z+.45f,2.2f),.0033f,aa)-3*fall(dist(z+.45f,2.2f),.009f);
   if(z>Q)c=c-8*line(dist(x-.45f,2.22f),.0023f,aa);
  }
  c=c+noise(x*9+z*11,y*7)*.9f;
  break;}
 case Back:case Right:{
  bool rear=px.m==Back;
  float u=rear?x:z;
  if(rear){
   float wave=fall(x-W,.95f);
   c=mix(V{143,132,111},V{167,161,144},expf(-.46f*max(0.f,x-W)));
   c=c+V{6,7,6}*wave+4*fall(x-.99f,1.3f);
   c=c-12*fall(y+H,.27f)-13*smooth(.05f,1.31f,y)-11*fall(x-X,.32f);
   c=c-13*fall(y-.97f,.5f)*smooth(0.f,1.4f,x);
   c=c+V{7,5,6}*smooth(-1.2f,2.29f,x)+V{5,7,9}*fall(y+1.08f,.74f)+V{3,4,7}*fall(y-.69f,.34f);
   c=c+V{2,1,3}*fall(x-.68f,.71f);
   c=c-V{6,4,6}*smooth(-2.33f,-3.19f,cam.o.z)-V{4,4,6}*smooth(-.58f,.52f,cam.o.z);
  }else{
   c=V{141,135,115}-9*fall(y+H,.33f)-4*fall(z-Z,.52f);
   c=c-24*smooth(-.3f,1.4f,y)-10*fall(z-DO,.3f);
   c=c+4*fall(z+1.7f,.45f);
   c=c+V{5,2,1}*smooth(.30f,3.7f,z)+V{4,3,4}*fall(y+1,.64f)-3*fall(y+2.67f,.53f);
  }
  if(!rear&&z<0){
   float edge=min({fabsf(z+.489f),fabsf(z+.719f),fabsf(z+1.444f),fabsf(z+2.173f)});
   c=c-16*line(edge,.0045f,aa)-2.5f*fall(edge,.014f)-14*line(y+.176f,.0046f,aa);
   c=c+5*fall(y+.13f,.21f)-8*fall(y,.047f);
  }
  float seam=dist(u-(rear? .49f:-1.329f),rear?1.339f:1.6f);
  float seamY=min(fabsf(y),fabsf(y-L));
  c=c-line(seam,.0032f,aa)*11-2.25f*fall(seam,.015f);
  if(rear||y>-.02f)c=c-line(seamY,.0036f,aa)*8-1.75f*fall(seamY,.021f);
  c=c+1.28f*noise(27*u,1.9f*y)+.95f*noise(57*u,3.8f*y)+1.20f*noise(6*u,.8f*y);
  c=c-17*fall(y,.014f)*(rear||z>-.52f?0:1)-12*fall(y+H,.03f);
  break;}
 case Ceiling:{
  c=V{146,144,133}+4*fall(z-2,3)+4*smooth(W,GL,x);
  if(z<DO)c=V{168,168,155};
  float joint=dist(z+.81f,1.625f);
  if(z>DO)c=c-23*line(joint,.041f,aa)-12*line(fabsf(joint-.04f),.005f,aa);
  c=c-12*fall(x-X,.091f)-7*fall(z-Z,.065f)-8*fall(z-DO,.085f);
  if(z>DO)c=c+V{9,10,9}*fall(x+.24f,1.1f)-V{17,18,20}*smooth(.43f,3.42f,x)*fall(z-1.7f,3.0f);
  else c=c-3;
  break;}
 case Plain:{
  if(k>.5f){c=V{161,166,163}+4*fall(y+1,.8f);break;}
  c=mix(V{166,165,150},V{190,197,190},smooth(-2.93f,-.83f,y));
  c=c-11*fall(z-DO+.28f,.84f)-8*fall(y,.14f)-4*line(dist(z+3.76f,1.68f),.004f,aa);
  if(y>-.033f)c=c-13;
  if(fabsf(y+1.005f)<.024f&&z>-3.76f)c=c-line(dist(z+.013f,.128f),.0055f,aa)*112;
  break;}
 case Portal:c=V{160,152,135}+13*smooth(-2.6f,0.f,y)-6*fall(x-X,.055f);if(y>-.09f)c={133,133,128};break;
 case PortalEnd:c=V{174,172,161}+11*smooth(-2.6f,0.f,y);if(y>-.09f)c={136,138,132};break;
 case Track:c=V{27,28,24}+14*noise(x*9,y*3);if(k)c=c+24;break;
 case Threshold:{
  float t=z-DO;
  c=V{102,101,95}+7*noise(x*5,z*150)+17*fall(t+.031f,.006f);
  if(x<DL||x>DR)c=c-59*line(t,.009f,aa)-22*line(t-.022f,.005f,aa);
  break;}
 case Beam:{
  c=mix(V{128,131,130},V{140,134,123},smooth(2.8f,Z,z))-5*fall(z-Z,.42f)-4*fall(y-L,.09f);
  c=c-3*line(dist(z-Z,1.60f),.0025f,aa)-.9f*fall(dist(z-Z,1.60f),.024f);
  c=c+noise(z*4,y*11)*1.9f+V{3.8f,-.8f,-5.9f};
  c=c+7*fall(y-.60f,.22f)*fall(z-5.65f,1.05f)-4*fall(z-3.6f,1.06f);
  float contact=dist(z-4.23f,2.30f);
  c=c-6*line(contact,.003f,aa)-1.5f*fall(contact,.014f)-3.4f*line(y-.492f,.0025f,aa);
  c=c+1.1f*noise(z*10,y*51)+1.5f*noise(z*3.5f,y*13)+1.5f*noise(z*.9f,y*9);
  c=c+V{3,2,1}*fall(y-.52f,.43f);
  if(b)c=c-24;
  break;}
 case Sill:{
  c=V{154,162,165}+9*fall(x-GL,.119f);
  c=c-10*line(dist(z-Z,1.67f),.003f,aa)-8*line(x-W+.073f,.003f,aa);
  c=c-60*line(x-GL-.027f,.014f,aa)+28*line(x-GL-.071f,.016f,aa);
  break;}
 case Reveal:{
  c=V{160,162,157}+15*fall(y+1.4f,.97f)-95*line(x-GL-.015f,.018f,aa);
  if(a>.5f)c=V{181,186,178}-119*line(x-GL-.083f,.017f,aa)-54*line(x-GL+.019f,.012f,aa)-24*fall(x-GL-.032f,.028f)-5*fall(x-GL+.11f,.065f);
  break;}
 case SideGallery:case LowerGallery:{
  float q=z-.008f*x;
  c=V{225,225,222}-V{52,44,42}*line(dist(q-3.23f,3.10f),.192f,aa+.045f);
  c=c-9*fall(x+4.71f,.33f);
  if(px.m==SideGallery&&cam.o.x>GL&&z>.35f)c=gallery();
  if(px.m==LowerGallery)c=c+V{6,5,4};
  if(z<.34f)c=mix(V{143,154,154},c,smooth(.283f,.323f,z));
  break;}
 case FarHall:{
   if(y>L){
    c=V{167,177,176}+V{60,56,52}*line(y-2.81f+.77f*(x+1.96f),.193f,.037f);
    c=c-6*line(x+2.11f,.008f,aa);
    c=c+V{10,10,7}*fall(x+2.31f,.52f);
    c=c-12*fall(y-L,.13f);
    break;
   }
   if(a>.5f&&cam.o.x>GL&&d.y>.018f&&y<.01f){
    V tail=cam.o+d*((-.104f-cam.o.y)/d.y);
    if(tail.x>-3.23f&&tail.z<14.1f){
     c=gallery();
     if(a>1.5f)c=c-13*fall(x-GL,.075f);
     break;
    }
   }
   if(a>1.5f){
    c=V{206,208,198}-18*fall(y,.09f)-17*fall(x-GL,.14f)+5*fall(y+.52f,.3f);
    c=c-18*fall(x+1.554f,.039f)-14*fall(y+1.7f,.43f);
    break;}
   // Beyond the aperture a longer roof runs past the end of the staircase.
   // The opening frames the rafters and narrows to a lit cross-corridor.
   if(a>.5f&&cam.o.x>GL&&d.y<-.01f){
    float face=(-H-cam.o.y)/d.y;
    V roof=cam.o+d*face;
    float edge=roof.x+2.70f+.087f*roof.z;
    if(roof.z<18.86f&&edge>.0f){
     float pitch=1.707f;
     float off=mod(roof.z-5.81f,pitch);
     float fs=max(.018f,face/fd*max(.8f,fabsf(d.z/d.y)));
     float metal=stripFilter(off-.51f,.505f,fs);
     c=mix(V{188,201,198},V{140,161,173},metal);
     c=c-19*stripFilter(off-.924f,.078f,fs)+7*stripFilter(off-.161f,.104f,fs);
     c=c-22*fall(edge,.065f)-6*fall(x+1.58f,.053f);
     break;
    }
    c=V{148,160,161}+5*fall(y+1.35f,.61f)+2*noise(x*4,y*9);
    c=c-9*line(dist(x+.89f,1.29f),.006f,aa)-7*fall(y+1.46f,.18f);
    c=c-20*line(y+1.408f,.044f,aa)*line(x+1.951f,.204f,aa);
    c=c+V{75,69,63}*line(y+1.24f,.11f,aa)*line(x+1.951f,.204f,aa);
    break;
   }
   c=mix(V{130,141,143},V{145,157,157},smooth(-2.f,-.9f,y))-17*line(x+2.09f,.067f,aa);
   c=c+V{15,20,18}*fall(y+.16f,.27f)-16*fall(y+1.49f,.34f);
   c=c-22*line(x+3.41f,.19f,aa)*line(y+1.22f,.41f,aa);
   c=c-7*line(y+2.06f,.022f,aa);
   c=c-24*line(x+2.25f,.107f,aa)*smooth(-1.8f,-.94f,y)+15*fall(x+1.83f,.12f);
   c=c-15*line(y+.68f,.024f,aa)-9*line(y+.28f,.046f,aa);
   break;}
 case GalleryWall:{
  c=V{136,149,149}+9*noise(z*.8f,y*.4f)-10*line(dist(z-1.2f,2.4f),.009f,aa);
  if(y>-1.52f&&y<-.18f&&z>2.42f&&z<3.29f)c=c-36;
  if(y>-1.20f)c=c+14;
  c=c-15*line(y+1.04f,.021f,aa);
  break;}
 case GalleryFace:{c=a<1.5f?V{166,178,177}:a<2.5f?V{141,152,151}:a<3.5f?V{111,124,127}:a<4.5f?V{140,155,157}:V{214,215,206};c=c-9*fall(z-Z,.2f);if(a>1.5f&&a<2.5f)c=c-13*fall(y+.41f,.23f);break;}
 case Header:c=(k>2.5f?V{158,171,172}:V{118,134,140})+noise(z*33,y*24)*2;break;
 default:c={162,162,150};break;
 }
 return c;
}
// Secondary rays through the lobby door reflect the sunlit garden on the other side.
V Frame::doorway(V c,V d,float depth,float pixsz,float &alpha){
 if(cam.o.z>DO||d.z<.01f)return c;
 float t=(DO-cam.o.z)/d.z;
 if(t<0||t>depth+.006f)return c;
 V g=cam.o+d*t;
 if(g.x<EX-.03f||g.x>X||g.y>0||g.y< -H)return c;
 float aa=max(.00015f,pixsz*t/max(d.z,.34f));
 float dx=g.x-doorL,dy=g.x-doorR;
 if(dx<0||dy>0){
  bool left=dx<0;
  V mirror=g+V{d.x,d.y,-d.z}*(3.5f/d.z);
  float u=mirror.x,v=mirror.y;
  float green=noise(u*3.4f,v*2.7f)+.64f*noise(u*7.2f,v*7.8f)+.29f*noise(u*27,v*30)+.15f*noise(u*78,v*68);
  float cloud=max(fall(u-1.19f,.17f)*fall(v+1.91f+.31f*(u-1.19f),.054f),fall(u-1.97f,.08f)*fall(v+1.66f,.04f))*(.94f+green*.87f);
  float crown=max(max(.47f*fall(u-.13f,.27f),.38f*fall(u-.77f,.23f)),max(.42f*fall(u-1.99f,.21f),.31f*fall(u+.65f,.14f)));
  crown=max(crown,.28f*fall(u-1.37f,.36f)+.23f*fall(u-1.58f,.14f));
  float twig=noise(u*16,v*13)+.7f*noise(u*39,v*31)+.54f*noise(u*81,v*58);
  float edge= -1.048f-crown-.12f*green-.13f*noise(u*22,1.5f)-.05f*noise(u*87.f,v*39.f)-.084f*twig;
  float tree=smooth(edge-.02f,edge+.024f,v);
  V outside=mix(V{132,164,202},V{182,201,221},smooth(-2.45f,-1.15f,v))+cloud*53;
  outside=mix(outside,V{123,119,82}+green*24+noise(u*32,v*34)*18+twig*15,tree);
  outside=outside+cloud*9;
  float panel=left?smooth(-2.51f,-2.49f,v)*smooth(.05f,.016f,v):smooth(-2.82f,-1.61f,v)*smooth(1.15f,.1f,v);
  V refl=(left?outside:mix(V{191,217,239},V{209,217,197},smooth(-.83f,.2f,v))+green*10);
  float power=left?.52f*panel:.54f*panel;
  float ground=left?smooth(-.01f,.04f,v):smooth(-.96f,.04f,v);
  refl=mix(refl,left?V{132,146,153}:V{199,204,200},ground);
  power+=left?.13f*ground:.27f*ground;
  if(left){
   c=mix(c,V{126,150,158},.06f);
   float bright=smooth(149.f,172.f,c.y);
   float strength=(.085f+power*.82f)*(1-.58f*bright)*(1-.60f*smooth(164,172,frame));
   c=mix(c,refl,strength);
   c=c+V{2,5,11}*fall(v+.83f,.99f);
   c=c+V{12,6,-1}*smooth(-1.96f,-2.65f,v);
   if(v>-2.53f&&v<-1.06f)c=mix(c,V{155,169,181}+11*smooth(-2.46f,-1.1f,v),.25f*(1-tree));
   V dst=cam.o+d*depth;
   if(fabsf(dst.y)<.004f)c=c-V{5,5,5};
   if(fabsf(dst.y+H)<.008f)c=c+V{6,2,-8};
   if(dst.z>5.8f&&dst.x<W)c=c-V{20,24,30}*smooth(5.85f,6.23f,dst.z);
   alpha=max(alpha,sat(.24f+power*.58f)*smooth(147,155,frame));
  }else{
   float bloom=fall(v+.60f,1.68f)*(.84f+.23f*noise(u*1.7f,v*2.9f));
   c=mix(c,refl,.18f+power*bloom*.79f);
   c=c+V{9,11,13}*fall(g.y+.29f,.48f)-V{6,6,8}*fall(g.y+1.20f,.46f);
   c=c-9*fall(g.y,.023f)+2*fall(g.y+.52f,.25f);
   c=c-7*line(g.y+.177f,.0045f,aa)*smooth(.24f,.8f,dy)-6*line(dist(g.x-.31f,1.66f),.005f,aa);
   V dst=cam.o+d*depth;
   if(fabsf(dst.y)<.005f)c=c-V{16,18,20};
   if(fabsf(dst.x-X)<.021f){
    c=c+V{17,15,15}*fall(dst.y+1.73f,.52f)+4*fall(dst.y+2.59f,.65f);
    c=c-V{13,15,16}*fall(dst.y+.814f,.211f)-5*fall(dst.z+2.24f,.15f);
   }
   alpha=max(alpha,.28f*smooth(151,156,frame));
  }
  float stickers=line(dist(g.x-DR-.077f,left?.155f:.10f),.0063f,aa)*line(g.y+1.052f,.020f,aa);
  c=c-stickers*(left?31:32);
  if(!left){
   float lx=g.x-DR-.247f,ly=g.y+1.451f;
   float box=line(lx,.075f,aa)*line(ly,.051f,aa);
   V sign=V{200,201,191}-line(ly-.009f,.007f,aa)*line(lx,.052f,aa)*84-line(ly+.026f,.01f,aa)*line(lx,.017f,aa)*70;
   c=mix(c,sign,box);
   if(ly<-.108f&&ly>-.232f){
    float jt=mod(-ly-.108f,.031f);
    c=c+27*line(lx+floorf((-ly-.108f)/.031f)*.021f,.005f,aa);
    if(jt<.008f)c=c+22*line(lx+floorf((-ly-.108f)/.031f)*.021f+.007f,.012f,aa);
   }
  }
  if(dx<0&&g.y>-.084f&&dx>-.17f){
   float shade=(dx>-.027f?45:94)+noise(g.x*19,g.y*10)*5;
   c={shade,shade+3,shade+1};
  }
 }
 float edge=line(dx,.0053f/max(.54f,d.z),aa);
 float edge2=line(dy,.0083f/max(.54f,d.z),aa);
 c=mix(c,mix(V{80,91,86},V{51,104,107},smooth(140.f,159.f,float(frame)))+12.f*fall(dx+.004f,.0015f),edge);
 c=mix(c,V{18,51,59}+12.f*fall(dy+.004f,.002f),edge2);
 c=c-line(dx+.016f,.0019f,aa)*33;
 alpha=max(alpha,.92f*max(edge,edge2)*smooth(148,154,frame));
 // Brushed steel bent return with two chrome lugs and a row of black safety dashes.
 if(g.x<DL+.1f){
  for(int j=0;j<2;j++){
   float z=DO+(j?.034f:-.049f);
   float depthH=(z-cam.o.z)/d.z;
   V h=cam.o+d*depthH;
   float ax=h.x-(DL-.578f+.183f*smooth(156,165,frame)),ay=h.y+HD;
   float u=h.x-DL+.071f;
   float shape=100,normal=0;
   if(ax>.044f){
    shape=sqrtf(ay*ay+sq(max(u,0.f)));normal=ay/.018f;
   }else if(ay>-.044f){
    shape=fabsf(sqrtf(sq(ax-.044f)+sq(ay+.044f))-.044f);normal=ay/.018f;
   }else if(ay>-.373f){shape=fabsf(ax);normal=-ax/.018f;}
   float bar=line(shape,.014f,aa);
   float tone=89+65*fall(normal+.15f,.14f)+17*fall(normal+.63f,.13f)-12*fall(normal-.56f,.32f);
   tone+=32*fall(u+.05f,.035f)+11*fall(u+.28f,.055f)-21*fall(u+.104f,.12f);
   tone+=56*fall(u+.032f,.023f)*fall(normal+.29f,.59f);
   if(ax<.044f)tone+=25+29*fall(normal-.26f,.22f);
   c=mix(c,V{tone,tone-.5f,tone-3.f},bar*(j?.35f:.72f));
   if(u>-.65f&&u<.015f)c=c-line(dist(u+.071f,.148f),.0045f,aa)*line(ay-.012f,.024f,aa)*(j?0:76);
   alpha=max(alpha,bar*.94f*smooth(149,155,frame));
  }
 }
 return c;
}
V Frame::exterior(V d,float aa){
 if((cam.o.x-GL)*d.x>=0)return {};
 float t=(GL-cam.o.x)/d.x;
 if(t<.01f)return {};
 V q=cam.o+d*t;
 if(q.z<JZ||q.z>Z)return {};
 float seam=dist(q.z-(cam.o.x<GL?1.645f:1.89f),2.265f);
 float trim=line(seam,.005f,aa);
 float stop=line(q.z-Z,.016f,aa)+line(q.y,.016f,aa)+line(q.y-L,.016f,aa);
 float ink=line(q.y+1.062f,.025f,aa)*line(dist(q.z-Z,.104f),.0059f,aa);
 return {trim,stop,ink};
}
// The near side of the gallery glass at the opening acts almost like a mirror.
// Reflect into a second light court so that the coffers and colonnade move with the lens.
V reflectedAisle(V q,V dir,float aa){
 V d={-dir.x,dir.y,dir.z};
 float t1=(-4.765f-q.x)/d.x,t2=(16.82f-q.z)/d.z;
 float t3=d.y<0?(-H-q.y)/d.y:-q.y/d.y;
 float t=min(t1,min(t2,t3));V p=q+d*t;
 V c{145,155,152};
 if(t==t3){
  if(d.y<0){
   float seam=dist(p.z-1.05f,1.73f);
   c=mix(V{163,179,186},V{113,133,143},line(seam,.15f,.032f));
   c=c-19*line(seam-.15f,.022f,.019f)+20*line(seam-.21f,.047f,.032f);
  }else{
   c=V{183,193,185}-21*line(dist(p.z,2.76f),.13f,.061f);
   c=c-5*line(dist(p.x,1.38f),.013f,.03f)-13*fall(p.x+4.7f,.32f);
  }
 }else if(t==t1){
  float edge=dist(p.z-1.25f,2.53f);
  c=V{124,136,133}+10*fall(p.y+.2f,.77f)-16*fall(p.y+H,.48f);
  c=c-line(edge,.009f,aa*2)*18;
  if(p.y<-.38f&&p.y>-1.22f&&p.z>9.1f&&p.z<11.83f)c=V{177,183,175}-11*line(p.y+.72f,.027f,aa);
  c=c-16*line(p.y+1.035f,.047f,aa)-14*fall(p.y,.111f);
 }else{
  c=V{139,145,139}-15*fall(p.y,.144f);
  if(p.x< -2.1f&&p.x> -4.f&&p.y<-.57f&&p.y>-1.38f)c=V{178,187,182};
 }
 c=c-10*line(dist(q.z-1.62f,2.27f),.008f,aa)+4*noise(q.y*7,q.z*4);
 if(q.z>4.55f)c=mix(c,V{192,198,188}-8*fall(q.y,.24f),.63f*smooth(4.53f,4.67f,q.z));
 return c;
}

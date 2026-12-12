// Taxi service after the rain. Sweep the pressed-steel bonnet, wings and
// boot through profile stations. The roof is a second loft above the glass.
void car(V o,float dir,int style,float time){
 V ex=X*dir;auto at=[&](float a,float y,float z){return o+ex*a+Y*y+Z*z;};
 Mat body{CHAISE,style==1?0xa02318u:style==2?0x29363du:0x393836u};
 Mat charcoal{RUBBER,0x16191a},glass{CHAISE,0x142226,1},chrome{CHAISE,0x94918a,2},steel{METAL,0x4b4c4b};
 Mat roof=style==1?Mat{CHAISE,0xc3bdb0,2}:body;
 struct Sec {float a,b,w,sl;};
 Sec sec[]={{-2.287f,.646f,.651f,.093f},{-2.232f,.829f,.759f,.047f},{-2.136f,.876f,.829f,.031f},{-1.922f,.893f,.862f,.015f},{-1.54f,.898f,.89f,.013f},{-.877f,.898f,.892f,.009f},{.118f,.887f,.892f,.012f},{.99f,.874f,.891f,.014f},{1.481f,.853f,.887f,.019f},{1.913f,.815f,.863f,.029f},{2.153f,.763f,.811f,.038f},{2.248f,.708f,.744f,.082f},{2.27f,.598f,.677f,.119f}};
 vector<Vert> band(23);
 for(int i=0;i<13;i++){
  auto [a,b,w,s]=sec[i];float t=.169f+s;
  Vert last,prev;
  for(int j=0;j<=22;j++){
   float rad=(j/22.f-.5f)*PI*1.37f;float sn=sinf(rad),cs=cosf(rad);
   float z=copysignf(powf(abs(sn),.489f),sn)*w;
   float y=t+(b-t)*(.419f+.581f*copysignf(powf(abs(cs),.591f),cs));
   if(j==0||j==22)y=t;
   float nz=sn*sn*sn,ny=copysignf(powf(abs(cs),1.4f),cs);
   Vert q{at(a,y,z),unit(V{(i<2?-.16f:i>9?.131f:.007f)*dir,ny,nz}),{a,rad}};
   if(i&&j)g.quad(prev,band[j],q,last,body);prev=band[j];band[j]=q;last=q;
  }
 }
 g.box(at(0,.399f,0),{4.412f,.417f,1.646f},body);
 for(int k=0;k<10;k++){
  float t=k*.1f,u=t+.1f;
  auto glassR=[&](float t,float side){return at(-1.442f+.518f*t,.874f+.547f*t,-side*(.821f-.185f*t));};
  auto glassF=[&](float t,float side){return at(1.121f-.692f*t,.858f+.551f*t,-side*(.817f-.178f*t));};
  for(float s:{-1.f,1.f}){
   g.quad(glassR(t,s),glassF(t,s),glassF(u,s),glassR(u,s),glass);
   g.stick(glassR(t,s),glassR(u,s),.062f,roof,8,.063f);g.stick(glassF(t,s),glassF(u,s),.034f,roof,6);
  }
  g.quad(glassR(t,-1),glassR(t,1),glassR(u,1),glassR(u,-1),glass);
  g.quad(glassF(t,-1),glassF(t,1),glassF(u,1),glassF(u,-1),glass);
 }
 for(float s:{-1.f,1.f}){
  g.ell(at(-.233f,1.407f,0),{.811f,.074f,.693f},roof,18);
  g.stick(at(-.935f,1.427f,s*.627f),at(.438f,1.418f,s*.627f),.026f,roof,6);
  g.stick(at(-.212f,.838f,s*.837f),at(-.293f,1.41f,s*.657f),.047f,charcoal,5);
  g.stick(at(-1.471f,.864f,s*.834f),at(1.131f,.847f,s*.836f),.014f,chrome,5);
  g.stick(at(-2.139f,.449f,s*.893f),at(2.14f,.434f,s*.886f),.027f,charcoal,5);
  g.ell(at(.934f,.967f,s*.909f),{.079f,.061f,.111f},body,10);
  for(float a:{-.859f,.159f})g.box(at(a,.744f,s*.883f),{.143f,.031f,.017f},chrome);
  for(float y:{.186f,.672f})g.stick(at(-1.006f,y,s*.889f),at(.929f,y,s*.889f),.0041f,charcoal,4);
  for(float a:{-1.421f,1.448f}){
   V hub=at(a,.323f,s*.893f);
   g.ell(hub,{.346f,.342f,.119f},charcoal,21);
   g.ell(hub+Z*(s*.104f),{.198f,.196f,.021f},steel,17);
   g.ell(hub+Z*(s*.128f),{.141f,.142f,.016f},chrome,15);
   for(int k=0;k<7;k++){
    float ang=k*TAU/7+time*dir*13.f;
    g.ell(hub+Z*(s*.147f)+V{.128f*cosf(ang),.128f*sinf(ang),0},{.031f,.033f,.011f},charcoal,6);
   }
  }
  g.box(at(2.209f,.618f,s*.636f),{.102f,.127f,.391f},{GLOW,V{1.94f,1.702f,1.171f}});
  g.ell(at(2.154f,.611f,s*.806f),{.117f,.061f,.069f},{GLOW,V{1.31f,.769f,.297f}},10);
  g.box(at(-2.214f,.684f,s*.611f),{.127f,.184f,.366f},{GLOW,V{1.55f,.087f,.031f}});
  g.ell(at(-2.172f,.693f,s*.793f),{.106f,.109f,.045f},{GLOW,V{1.64f,.078f,.026f}},10);
 }
 for(float p:{1.f,-1.f}){
  g.box(at(p*2.249f,.362f,0),{.093f,.112f,1.482f},charcoal);
  g.box(at(p*2.297f,.473f,0),{.022f,.121f,.591f},{PAINT,0x989087});
  g.box(at(p*2.264f,.598f,0),{.023f,.117f,.783f},deep);
 }
 if(style==1){
  g.box(at(-.216f,1.522f,0),{.299f,.125f,.322f},{GLOW,V{1.46f,1.157f,.697f}});
  g.box(at(-.216f,1.479f,0),{.338f,.034f,.374f},iron);
 }
}
void traffic(float time){
 for(int i=0;i<3;i++){
  float speed=i==0?-6.38f:i==1?6.64f:-7.08f;
  float when=i==0?.036f:i==1?3.821f:6.41f;
  float x=(time-when)*speed;
  if(abs(x)>29)continue;
  car({x,.001f,i==1?6.784f:9.652f},speed<0?-1:1,i==1?1:2,time);
 }
}

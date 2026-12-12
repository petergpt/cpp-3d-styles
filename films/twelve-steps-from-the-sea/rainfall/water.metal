// Local surface gradients of a dispersive ring and its darker return wave.
// The period and point of impact are fixed in the road, independent of the lens.
inline float4 impact(float2 p,float scale,float rate,int seed,float s,float px){
 float2 q=p*scale;
 int2 cell=int2(floor(q));
 float g=chash(cell.x,cell.y,seed);
 float clock=s*rate*(.72f+.55f*g)+31.77f*g;
 float t=fract(clock);
 if(t>.875f)return float4(0);
 int k=seed+int(floor(clock))*1753;
 float2 pos=.209f+.582f*float2(chash(cell.x,cell.y,k),chash(cell.x,cell.y,k+57));
 float2 d=(fract(q)-pos)/scale;
 float r=length(d)+.000001f;
 float amp=chash(cell.x,cell.y,k+34);
 float size=(.009f+.395f*t*(1.f-.29f*t))/scale;
 float width=.00154f+.00127f*t+.70f*px;
 float x=(r-size)/width;
 if(x>4.f||x< -11.f)return float4(0);
 float edge=sm(.898f,.19f,t)*(.30f+.98f*amp)*sm(0.f,.039f,t);
 float w=(gauss(x-.59f)-gauss(x+.69f))-.57f*(gauss(x+1.98f)-gauss(x+3.21f));
 float rim=gauss(x+.17f)+.64f*gauss(x+2.91f);
 float arc=.57f+.43f*dot(d/r,float2(-.45f,.89f));
 float splash=sm(.126f,.02f,t)*gauss((r-.0045f)/(.0019f+px*.44f));
 return float4((d/r)*(w*edge),edge*(rim*arc-.48f*gauss(x+1.4f)),splash);
}
inline float4 footwave(float2 p,float4 stepAt,float direction,float px){
 float t=stepAt.z;
 float2 d=p-stepAt.xy;
 d.x*=direction;
 float contact=sm(.42f,.50f,t)*sm(.13f,.01f,abs(d.y));
 float under=contact*sm(.18f,.049f,abs(d.x-.072f));
 float age=(t-.485f)*1.16f;
 if(age<0||age>.58f)return float4(0,0,0,under);
 // Separate centres for the heel and ball. The sheet breaks over the
 // aggregate and barely gathers on the high parts of the paint.
 float depth=fb(p.x*8.21f,p.y*7.24f,947);
 float4 total=float4(0,0,0,under);
 for(int j=0;j<2;j++){
  float dt=age-float(j)*.102f;
  if(dt<0)continue;
  float2 v=(d-float2(j?.148f:-.014f,j?.013f:0.f))*float2(.92f,1.07f);
  float r=length(v)+.0001f;
  float x=(r-.029f-.55f*dt+depth*.038f)/(.0063f+.019f*dt+px);
  float w=sm(.51f,.038f,dt)*sm(0.f,.038f,dt)*sm(-.144f,.205f,depth+.123f*v.x/r);
  float slope=(gauss(x-.74f)-gauss(x+.35f)+.36f*gauss(x+3.56f))*w;
  total.xy+=v/r*float2(direction,1)*slope;
  total.z+=(gauss(x)+.41f*gauss(x+2.52f))*w;
 }
 return total;
}
// The surrounding blocks, lit notice boards and cables are seen in reflection.
// A changing surface normal moves the image across a fixed facade.
inline float3 canyon(float3 p,float3 r,float rough,float s){
 float2 sign2=select(float2(-1),float2(1),r.xy>0.f);
 float2 wall=(float2(7.62f,11.35f)-sign2*p.xy)/max(abs(r.xy),float2(.001f));
 bool along=wall.x<wall.y;
 float d=min(wall.x,wall.y);
 float3 q=p+d*r;
 float u=along?q.y:q.x;
 float side=along?sign2.x:sign2.y;
 int id=(along?937:1268)+(side>0?152:0);
 int block=int(floor((u+.13f)*.143f));
 float height=17.4f+31.f*chash(block,id,193);
 float sky=sm(-.8f-rough*4.f,.5f+rough*4.f,q.z-height);
 float haze=sm(9.f,45.f,q.z);
 float3 cloud=mix(float3(.274f,.42f,.532f),float3(.65f,.86f,1.04f),sat(.67f-.57f*r.x+.23f*r.y));
 float row=q.z/3.21f, bay=(u+.51f)/1.49f;
 int j=int(floor(row)), k=int(floor(bay));
 float fy=abs(fract(row)-.52f),fx=abs(fract(bay)-.47f);
 float g=chash(k,j,id);
 float edge=.023f+.18f*rough;
 float window=sm(.408f+edge,.385f-edge,fx)*sm(.304f+edge,.281f-edge,fy);
 float rib=sm(.46f,.5f,fx)+.41f*sm(.393f,.463f,fy);
 float3 cool=float3(.453f,.803f,1.f),hot=float3(1.f,.587f,.222f);
 float3 lamp=mix(cool,hot,sm(.22f,.55f,chash(k,j,id+23)));
 float3 facade=float3(.069f,.119f,.163f)*(.62f+.65f*haze+.88f*window-.35f*rib);
 float occupancy=sm(.56f,.68f,g);
 facade+=window*lamp*(.17f+1.80f*occupancy*mix(.43f,1.f,chash(k,j,id+392)));
 facade+=cool*(.31f*glow((fy-.285f)/(.026f+.034f*rough))*occupancy);
 float3 env=mix(facade,cloud,sky);
 // Hanging panels project from opposite sides at different heights.
 float2 m=p.xy+r.xy*(7.9f/max(.075f,r.z));
 float2 n=p.xy+r.xy*(12.3f/max(.075f,r.z));
 float amber=glow((m.x+.125f*m.y+2.46f)/(.145f+.355f*rough))*sm(5.8f,2.4f,abs(m.y-2.91f));
 float red=glow((m.x+.119f*m.y+3.03f)/(.096f+.29f*rough))*sm(3.3f,1.7f,abs(m.y-3.31f));
 float blue=glow((n.x-.17f*n.y-2.33f)/(.14f+.24f*rough))*sm(5.9f,2.9f,abs(n.y-3.83f));
 float bus=glow((m.y-5.82f+.54f*s)/(.091f+.36f*rough))*sm(4.4f,1.7f,abs(m.x+.68f));
 float pattern=.38f+.62f*sm(.46f,.24f,abs(fract(m.y*1.29f)-.5f));
 env+=hot*(amber*3.87f*pattern)+float3(1.f,.205f,.089f)*(red*2.44f);
 env+=cool*(blue*3.02f*(.76f+.22f*cos(n.y*5.3f)));
 env+=float3(.95f,.91f,.72f)*bus*1.76f;
 float wire=abs(abs(m.y-.084f*m.x-1.96f)-.16f);
 env*=1.f-.56f*sm(.031f+rough*.023f,.004f,wire);
 return env;
}
inline float box(float2 uv,float2 halfsize,float edge){
 return sm(edge,-edge,max(abs(uv.x)-halfsize.x,abs(uv.y)-halfsize.y));
}
inline float3 surfacePaint(float2 p,float px,float broad,float moss,float grit,float stones,float grain,float salt,thread float& soak,thread float& metall){
 float x=p.x,y=p.y;
 float3 ash=float3(.059f,.071f,.078f)*(.96f+.40f*broad+.52f*grit);
 ash+=float3(.36f,.41f,.43f)*max(0.f,grit-.335f);
 float bend=x+.006f*broad+.008f*moss+.002f*grain+.0028f*sin(y*7.f);
 float stripe=abs(fract(bend/.995f+.21f)-.5f)*.995f;
 float edge=.240f-stripe;
 float bound=3.38f-abs(y+.005f*grain+.011f*moss);
 float fade=sm(.58f,.22f,stones*.7f+grain*.46f+moss*.65f+.3f*salt);
 float erosion=sm(.15f,-.32f,stones*1.5f+moss+grain+.45f*salt)*.015f;
 float coat=sm(-px*.8f,px*.7f,min(edge,bound)-erosion*.97f);
 float roll=gauss((abs(x)-3.2f)*5.f);
 float tyre=fb(x*22.f+y*.83f,y*2.3f,212);
 float scuff=sm(.10f,.41f,tyre+.42f*stones+.21f*salt+.22f*moss)*(.54f+.42f*roll);
 float wear=sat(.83f-.19f*roll+.28f*moss+.16f*stones+.19f*grain-.11f*max(broad,0.f)-.53f*scuff);
 float crack=sm(.009f,0.f,abs(fb(x*.41f+3.f,y*.94f+3.f)*1.1f+.036f*stones+.006f*grain))*sm(-.05f,.23f,moss);
 float3 amber=float3(.618f,.451f,.148f)*(.81f+.23f*broad+.27f*moss+.136f*grit);
 ash=mix(ash,amber,coat*fade*wear*(.88f-.55f*crack));
 ash*=1.f-.38f*crack;
 soak*=1.f-.22f*coat;
 // Worn white line behind the crossing and inlaid road studs at its boundary.
 float line=sm(.113f+px,.10f-px,abs(abs(y+.008f*moss)-3.97f))*sm(-.04f,.05f,x*sign(y));
 float2 stud=float2(fract(x+.47f)-.5f,abs(y)-3.54f);
 float pad=box(stud,float2(.054f,.037f),px);
 ash=mix(ash,float3(.596f,.58f,.493f),line*wear*fade);
 ash=mix(ash,float3(.14f,.156f,.17f)+.36f*sm(.03f,.014f,abs(stud.y)),pad);
 metall=max(metall,pad);
 // An iron cover set back from the central figure, with a wet recessed lip.
 float2 iron=p-float2(-1.037f,.575f);
 float r=length(iron);
 if(r<.408f){
  float inside=sm(.353f+px,.351f-px,r);
  float3 metal=float3(.078f,.078f,.074f)*(.9f+.81f*grit);
  float2 uv=float2(dot(iron,float2(.881f,.47f)),dot(iron,float2(-.47f,.881f)));
  float2 cell=abs(fract(uv*float2(19.2f,24.5f))-.5f);
  float ribs=sm(.16f+px*21.f,.062f-px*8.f,abs(cell.x+cell.y-.46f))*sm(.31f,.294f,r);
  metal+=float3(.123f,.118f,.105f)*(ribs*.63f+gauss((r-.329f)/(.007f+px)));
  metal*=1.f-.78f*gauss((r-.341f)/(.005f+px))-.47f*gauss((r-.295f)/(.0042f+px));
  float slot=box(float2(abs(uv.x)-.201f,uv.y),float2(.013f,.028f),px);
  metal*=1.f-.89f*slot;
  ash=mix(ash*(1.f-.58f*gauss((r-.36f)/(.011f+px))),metal,inside);
  metall=max(metall,inside);
  soak=mix(soak,.72f+.21f*grit,inside);
 }
 // Dropped kerb and drainage channel. Paving courses break the regular
 // rhythm of the yellow paint as the crane rises past the second carriageway.
 if(x>5.42f){
  float u=x-5.94f;
  float border=sm(-.009f,.007f,u+.002f*moss);
  float seam=sm(.009f+px,.002f,abs(fract(y/1.003f)-.5f));
  float3 granite=float3(.269f,.276f,.265f)*(1.f+.33f*grit+.12f*broad-.6f*seam);
  float bevel=gauss((u-.014f)/(.012f+px));
  granite+=float3(.24f,.261f,.253f)*bevel;
  float lane=floor((u-.25f)/.366f);
  float courses=fract((u-.25f)/.366f);
  float pieces=fract((y+.252f*lane)/.583f);
  float joints=min(min(pieces,1.f-pieces)*.583f,min(courses,1.f-courses)*.366f);
  float tile=chash(int(lane),int(floor((y+.252f*lane)/.583f)),367);
  float3 stone=mix(float3(.168f,.177f,.184f),float3(.304f,.25f,.21f),tile);
  stone*=(.83f+.21f*broad+.31f*grit+.13f*tile)*(.44f+.56f*sm(.003f,.01f+px,joints));
  if(u>.27f&&u<.875f&&abs(y)<3.32f){
   float2 mat=float2(u-.27f,y);
   float2 cell=(fract(mat/.06f)-.5f)*.06f;
   float bump=sm(.015f+px,.009f-px,length(cell));
   float divider=min(abs(fract(mat.x/.30f+.5f)-.5f),abs(fract(mat.y/.30f+.5f)-.5f));
   float l=1.f+bump*(-.23f-23.f*cell.x+16.f*cell.y)-.49f*sm(.026f,.006f,divider);
   stone=float3(.574f,.402f,.122f)*l*(.8f+.24f*broad+.17f*grit);
  }
  granite=mix(granite,stone,sm(.234f,.245f,u));
  ash=mix(ash,granite,border);
  ash*=1.f-.44f*gauss((u+.004f)/.024f);
  soak=mix(soak,.94f,sm(.37f,.056f,abs(u+.088f)));
  soak=mix(soak,.13f+.4f*sat(.43f+1.3f*broad+moss),border);
  float2 inset=float2(u+.192f,fract(y/3.35f+.16f)-.5f);inset.y*=3.35f;
  float drain=box(inset,float2(.172f,.276f),.004f+px);
  float hole=sm(.33f+px*11.f,.278f-px*10.f,abs(fract(inset.y*21.15f+.5f)-.5f))*sm(.14f,.123f,abs(inset.x))*sm(.239f,.227f,abs(inset.y));
  float steel=.13f+.045f*grit-.111f*hole+.059f*gauss((abs(inset.x)-.148f)*131.f);
  ash=mix(ash,float3(.99f,.949f,.889f)*steel,drain);
  metall=max(metall,drain*(1.f-.96f*hole));soak*=1.f-drain*.88f;
 }
 return ash;
}
float3 wetStreet(float3 p,float3 view,float px,float s,primitive_acceleration_structure scene,
 device const Cut *cloth,device const uint *kind,device const Downstep* folk,device const uint *grid){
 float2 xy=p.xy;
 float x=p.x,y=p.y;
 float broad=fb(x*.81f,y*.86f,1231);
 float moss=fb(x*6.9f,y*6.9f,182);
 float grain=d2(108.f*x,108.f*y,99)*(.52f+.48f*sm(.012f,.0024f,px));
 float salt=d2(x*354.f,y*354.f,71)*sm(.0069f,.0011f,px);
 float stones=fb(x*41.f,y*41.f,550);
 float grit=.94f*grain+.76f*stones+.27f*salt;
 float basin=broad+.041f*sin(1.2f*y+x)+moss*.213f+.03f*stones;
 float pool=sm(-.106f,.052f,basin);
 float film=.29f+.70f*pool;
 float metal=0.f;
 float3 albedo=surfacePaint(xy,px,broad,moss,grit,stones,grain,salt,film,metal);
 // A shoe pushes out a bow wave as its heel takes the load.
 int2 g=clamp(int2(floor(xy))+16,int2(0),int2(31));
 uint cursor=uint(g.y*32+g.x)*12;
 float4 kick=0;float shade=1.f;
 for(uint i=1;i<=grid[cursor];i++){
  Downstep walker=folk[grid[cursor+i]];
  float2 distance=xy-walker.ground.xy;
  float q=dot(distance,distance);
  if(q>1.42f)continue;
  shade*=1.f-.45f*exp(-q*.78f/sq(walker.ground.z))-.34f*exp(-q*17.f);
  if(q<.535f){
   kick+=footwave(xy,walker.left,walker.ground.w,px);
   kick+=footwave(xy,walker.right,walker.ground.w,px);
  }
 }
 shade*=1.f-.72f*min(1.f,kick.w);
 float4 rings=impact(xy,2.58f,1.69f,27,s,px);
 rings+=impact(xy+float2(.212f,.336f),4.52f,2.13f,47,s,px)*.81f;
 rings+=impact(xy+float2(.042f,.067f),7.05f,2.61f,433,s,px)*.47f;
 float field=fb(x*4.1f+s*.29f,y*13.44f+s*.62f,99);
 float flow=d2(x*16.f+s*.78f,y*42.2f-s*.89f);
 float2 slope=float2(field*.078f+.033f*flow,fb(x*11.f+s*.29f,y*6.1f-s*.71f,8)*.091f);
 float stream=sm(.28f,.012f,abs(x-5.847f));
 slope+=float2(.021f*fb(x*68.f,y*3.41f+s*1.62f),.035f*d2(x*15.f+s*.96f,y*24.9f+s*2.63f))*stream;
 slope+=float2(grit,d2(x*63.f,y*109.f,318))*(.013f+.091f*sq(1.f-film));
 slope+=(rings.xy*.091f+kick.xy*.088f)*(.32f+.71f*film);
 float3 normal=normalize(float3(slope,1.f));
 float3 R=reflect(-view,normal);
 float rough=.12f+.83f*sq(1.f-film);
 float spread=.0039f+.048f*rough;
 float3 sky=canyon(p,R,rough,s)*.4f;
 sky+=canyon(p,R+spread*float3(.81f,.32f,0),rough,s)*.15f;
 sky+=canyon(p,R+spread*float3(-.81f,-.32f,0),rough,s)*.15f;
 sky+=canyon(p,R+spread*float3(-.34f,.99f,0),rough,s)*.15f;
 sky+=canyon(p,R+spread*float3(.34f,-.99f,0),rough,s)*.15f;
 // Hit the actual changing undersides, hands, poles and shoes in the water.
 intersector<triangle_data> check;
 check.assume_geometry_type(geometry_type::triangle);
 ray bounce(p+float3(0,0,.001f),R,.0002f,4.8f);
 auto hit=check.intersect(bounce,scene);
 float blocked=0.f;
 if(hit.type==intersection_type::triangle){
  uint mat=kind[hit.primitive_id];
  float3 image=float3(.031f,.045f,.056f);
  float share=1.f;
  if(mat!=plain){
   Cut panel=cloth[mat];
   // Lamplight filters through the red cloth. Gaps in the shallow film
   // expose the pigment of the road marking between the mirrored fragments.
   float transmission=.69f;
   if(panel.wear.z>.5f){
    float abrasive=sm(.12f,.39f,albedo.r)*.22f;
    float continuity=sm(.34f,.93f,film+.44f*field+.23f*moss+.14f*grit-2.6f*length(slope)-abrasive);
    float corrugation=fb(p.x*19.4f+s*.61f,p.y*58.1f+s*1.23f,342);
    float unbroken=sm(.05f,.71f,.45f+1.04f*field+1.21f*corrugation+.41f*stones-.19f*abs(kick.y));
    share=mix(.27f,.964f,(.29f+.71f*unbroken)*(.37f+.63f*continuity));
    transmission=.408f+.738f*continuity;
   }
   image+=panel.dye.xyz*transmission;
  }
  blocked=sm(.48f,.2f,rough);
  sky=mix(sky,image,share*(.78f+.21f*blocked));
 }
 float fresnel=.02f+.98f*pow(1.f-saturate(dot(view,normal)),5.f);
 float veil=clamp((.088f+9.1f*fresnel)*film*(.71f+.29f*film)*(.92f+grit*(.31f+.52f*rough))+.054f*metal,.013f,.58f);
 float3 colour=albedo*(shade*(.95f-.32f*film)) + sky*veil*(.84f+.16f*shade);
 // Broad lamps remain after the sharp image breaks into the aggregate.
 float swept=glow((x-.26f*y-2.19f+1.21f*s+field*.14f+grit*.25f)/.39f);
 float warm=glow((x-.36f*y+2.586f+grit*.41f)/.56f);
 float cold=glow((x+.31f*y-.85f+grit*.36f)/.49f);
 float3 lamps=float3(1.f,.53f,.21f)*(warm*.19f+swept*.31f*sm(.24f,1.f,s))
             +float3(.182f,.578f,.78f)*cold*.154f;
 colour+=lamps*((.34f+.76f*film)*(.4f+.6f*shade)*(.81f+.82f*grit));
 float lift=.71f*film+.29f;
 float3 rim=mix(float3(.64f,.79f,.87f),float3(1.f,.73f,.39f),warm);
 colour+=(rim+sky*.15f)*lift*((rings.z*.169f+rings.w*.216f)*(.42f+.58f*shade)+kick.z*.147f);
 // Broken highlights turn as runoff gathers in the nearest gully.
 if(stream>.003f){
  float dst=abs(fract(y/3.35f+.16f)-.5f)*3.35f;
  float fall=sm(1.38f,.27f,dst)*sm(.23f,.28f,dst);
  float run=d2((x-5.85f)*44.f+3.f*fall,dst*10.f+s*4.38f,772);
  float threadOfWater=sm(.13f,.46f,run+.12f*field+.15f*moss);
  colour+=float3(.118f,.174f,.215f)*(stream*fall*threadOfWater);
 }
 colour*=1.f-.1f*abs(kick.x);
 return max(colour,float3(.005f));
}

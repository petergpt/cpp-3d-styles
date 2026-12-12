kernel void crossing(uint2 xy [[thread_position_in_grid]],constant Info& cam [[buffer(0)]],
 primitive_acceleration_structure scene [[buffer(1)]],device const Site* mesh [[buffer(2)]],
 device const uint* ix [[buffer(3)]],device const Cut* cloth [[buffer(4)]],device const uint *kind [[buffer(5)]],
 device const Downstep* folk [[buffer(6)]],device const uint* grid [[buffer(7)]],device float4* dst [[buffer(8)]]){
 float3 origin=cam.eye.xyz;
 float f=cam.eye.w;
 float3 D=normalize(cam.forward.xyz+cam.right.xyz*((float(xy.x)+.5f-cam.right.w)/f)+cam.up.xyz*((cam.up.w-.5f-float(xy.y))/f));
 float z=-origin.z/D.z;
 intersector<triangle_data> check;
 check.assume_geometry_type(geometry_type::triangle);
 auto hit=check.intersect(ray(origin,D,.018f,z),scene);
 float3 col;
 if(hit.type==intersection_type::triangle){
  z=hit.distance;
  uint primitive=hit.primitive_id,index=primitive*3;
  float2 w=hit.triangle_barycentric_coord;
  float a=1.f-w.x-w.y;
  Site p=mesh[ix[index]],q=mesh[ix[index+1]],r=mesh[ix[index+2]];
  float3 N=normalize(p.n.xyz*a+q.n.xyz*w.x+r.n.xyz*w.y);
  float4 coord=p.uv*a+q.uv*w.x+r.uv*w.y;
  uint mat=kind[primitive];
  if(mat!=plain){
   Cut panel=cloth[mat];
   col=canopyLight(panel,coord.xy,N,origin+D*z,-D,cam.clock.x);
   if(panel.wear.w>3.5f){
    // A few clear vinyl domes in the crowd let the street, hair and coat
    // show through. A folded edge and the ribs attenuate the transmitted light.
    float3 at=origin+D*z;
    float v=coord.y,u=coord.x;
    float2 ripple=float2(d2(u*12.f,v*21.f),d2(v*9.f,u*22.f))*float2(.014f,.018f);
    float3 refr=normalize(D+float3(ripple,0));
    float l=-at.z/refr.z;
    auto next=check.intersect(ray(at,refr,.0025f,l),scene);
    float3 below;
    if(next.type==intersection_type::triangle){
      uint j=next.primitive_id;
      uint inner=kind[j];
      if(inner==plain){
       float2 w2=next.triangle_barycentric_coord;
       Site P=mesh[ix[j*3]],Q=mesh[ix[j*3+1]],S=mesh[ix[j*3+2]];
       float3 D2=P.uv.xyz*(1-w2.x-w2.y)+Q.uv.xyz*w2.x+S.uv.xyz*w2.y;
       float3 n=normalize(P.n.xyz*(1-w2.x-w2.y)+Q.n.xyz*w2.x+S.n.xyz*w2.y);
       below=D2*(.42f+.47f*abs(dot(n,D)))+.031f;
      }else below=cloth[inner].dye.xyz*.59f;
    }else below=wetStreet(at+refr*l,-refr,(z+l)/f,cam.clock.x,scene,cloth,kind,folk,grid);
    float seam=sm(.0065f,.0011f,min(u,1.f-u)*panel.side.w*panel.dye.w*v);
    float frame=max(seam,sm(.972f,.990f,v));
    float3 env=canyon(at,reflect(D,N),.27f,cam.clock.x);
    float fall=sq(1.f-saturate(-dot(D,N)));
    col=mix(col*.42f+below*.55f+min(env,float3(1.6f))*(.086f+.28f*fall),col*.26f,frame*.84f);
   }
  }
  else{
   if(dot(N,D)>0)N=-N;
   float3 light=normalize(float3(-.58f,.55f,.84f));
   float spec=gauss((1.f-max(0.f,dot(N,normalize(light-D))))*25.f);
   float l=.36f+.5f*max(0.f,dot(N,light))+.23f*max(0.f,-dot(D,N));
   col=coord.rgb*l+coord.w*spec*float3(.78f,.84f,.87f);
  }
 }else col=wetStreet(origin+D*z,-D,z/f,cam.clock.x,scene,cloth,kind,folk,grid);
 dst[xy.y*uint(cam.dim.x)+xy.x]=float4(col,z*dot(D,cam.forward.xyz));
}

inline float3 rolloff(float3 c){
 return select(c,.79f+.21f*(1.f-exp(-4.76f*max(c-.79f,float3(0)))),c>.79f);
}
kernel void expose(uint2 xy [[thread_position_in_grid]],constant Info& cam [[buffer(0)]],
 device const float4* source [[buffer(1)]],device float4* integrated [[buffer(2)]],
 device const Shower* streaks [[buffer(3)]],device const uint *first [[buffer(4)]],
 device const uint *list [[buffer(5)]],device uchar* rgb [[buffer(6)]]){
 uint W=uint(cam.dim.x),H=uint(cam.dim.y),i=xy.y*W+xy.x;
 float2 cell=float2(xy)+.5f,uv=cell/cam.dim.xy;
 float4 data=source[i];
 float3 colour=data.rgb;
 float s=cam.clock.x,t=cam.clock.z;
 // Keep the focal plane on the scarlet canopy while leaving the street legible.
 float sharpDepth=(cam.eye.z-1.894f)/-cam.forward.z;
 float coc=W*.0031f*sq(1.f-sm(-.18f,.62f,t))*sm(.18f,1.23f,abs(data.w-sharpDepth));
 if(coc>.53f){
  float3 sum=colour;
  float spin=rnd(i)*tau;
  for(int j=0;j<18;j++){
   float a=float(j)*2.39996323f+spin;
   float2 d=coc*float2(cos(a),sin(a))*sqrt((float(j)+.7f)/18.f);
   int2 q=clamp(int2(cell+d),int2(0),int2(int(W)-1,int(H)-1));
   sum+=source[q.y*W+q.x].rgb;
  }
  colour=mix(colour,sum/19.f,sm(.53f,1.17f,coc));
 }
 float b=.34f+.66f*glow((uv.x-.21f)*6.f);
 float light=glow((uv.x-.75f)*4.f)*gauss((uv.y-.12f)*2.7f);
 float rad=sq((uv.x-.5f)*1.42f)+sq((uv.y-.45f)*1.05f);
 colour*=float3(.98f,.998f,.985f)*(1.035f-.246f*rad);
 colour+=float3(.027f,.048f,.063f)*(light*(.65f+.35f*sin(s)))+float3(.081f,.037f,.011f)*glow((uv.x+.14f)*6.5f);
 colour+=float3(.018f,.034f,.039f)*(b*(.31f+.69f*sat((data.w-2.f)*.10f)))*(1.f-.58f*uv.y);
 // Integrate the projected trajectory of every visible drop. Foreground
 // streaks have a softer, wider circle of confusion. Canopies mask the rain below.
 uint bin=(xy.y/20)*uint(cam.forward.w)+xy.x/20;
 for(uint k=first[bin];k<first[bin+1];k++){
  Shower drop=streaks[list[k]];
  if(drop.stats.z>data.w+.002f)continue;
  float2 e=cell-drop.p.xy,v=drop.p.zw;
  float along=saturate(dot(e,v)*drop.stats.x);
  float2 side=e-v*along;
  float r=dot(side,side)*drop.stats.y;
  if(r>4.f)continue;
  float power=drop.stats.w*exp(-r*1.54f)*(.22f+.78f*sm(1.f,.36f,abs(along*2.f-1.f)));
  float3 sparkle=drop.rgb.xyz*(.83f+.31f*along);
  colour+=power*(sparkle-colour*.41f);
 }
 float3 acc=colour;
 if(cam.dim.w>.5f)acc+=integrated[i].rgb;
 if(cam.dim.w+1.5f<cam.dim.z){
  integrated[i]=float4(acc,1.f);
 }else{
  float grain=(rnd(i)-.5f)*.7f;
  float3 outc=clamp(255.f*rolloff(acc/cam.dim.z)+.5f+grain,float3(0),float3(255));
  rgb[i*3]=uchar(outc.x);rgb[i*3+1]=uchar(outc.y);rgb[i*3+2]=uchar(outc.z);
 }
}

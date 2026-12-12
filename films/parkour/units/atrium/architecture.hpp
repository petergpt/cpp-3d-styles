#pragma once
#include "landscape.hpp"
namespace park {
struct Atrium:Buffer {
 using Buffer::Buffer;
 // Bonded travertine skin. The front of the elevator wall and its deep
 // returns are individually exposed as sunlight strikes only the west side.
 void stone(Plane plane,Quad q,Light l,float seam,float scale,float slope,float strength=1,float fill=0.f,float edge=0.f,float bounce=0.f){
  surface(plane,q,[&](UV p,C){
   float h=scale+slope*(p.x-q.a.x);
   float origin=382.3f;
   float tt=(p.y-origin)/h-(seam-origin)/scale;
   float row=std::floor(tt+.5f),gap=(tt-row)*h;
   float variation=.76f*noise(p.point.x*1.1f+p.point.z*.9f,p.point.y*1.5f)+.53f*noise(p.point.z*4.f+9,p.point.y*4.f);
   float n=strength*(-7.9f*bell(gap/1.43f)+.86f*noise(p.point.z*.34f,row));
   n+=noise(.1f*p.point.x+.12f*p.point.z,.56f*p.point.y)*1.3f;
   // Variation in the slab finish and indirect light from adjacent bays.
   float jointLight=bell((abs(gap)-.24f*h)/(.21f*h));
   n+=strength*(jointLight*.9f-1.16f*noise(2.51f*row,.3f*p.point.z+1.223f));
   n+=.65f*noise(p.point.x*1.33f+1.9f*p.point.z,p.point.y*.82f+4.63f);
   float crowd=(bell(p.u*23)+bell((1.f-p.u)*23));
   float dome=4*p.v*(1-p.v);
   return l.eval(p.u,p.v)+(variation+n+fill*dome-edge*crowd+bounce*(4*p.u*(1-p.u)));
  });
 }
 void roof(){
  // The skylight fins recede towards a common vanishing point.
  // Left-to-right fall accounts for roll. Bow increases towards the camera.
  const float ribs[][5]={{21.8,18.8,43.4,39.4,54.5},{74.4,70.3,90.2,86.1,100.5},{119.6,115.8,130.5,127.1,139.9},{156.2,153.8,165.9,162.2,174.9},{188.2,186.5,196.5,193.3,204}};
  quad(cross(25),slab(420,-10,1160,220),across(0x9da2a6,0x818c90));
  for(int k=0;k<5;k++){
   auto z=ribs[k];float span=302-24*k;
   float l=cx-span,r=cx+span;
   Plane p=cross(24+4*k);
   float y0=k? ribs[k-1][4]:-10;
   surface(p,band(l-55,r+55,y0+.5f,y0-3.5f,z[1]+3,z[0]+3),[&](UV a,C){
    float fall=ramp(1025,480,a.x);
    float light= -2.4f*a.v+17.f*sq(fall)+6.1f*bell((a.x-535.f)/56.f);
    return C(0x818b90)+(light+min(3,k)*3.f);
   });
   surface(p,band(l,r,z[0]-1,z[1]-1,z[3]+1,z[2]+1),[&](UV a,C){
    float edge=abs(a.u-.50f)*2.f;
    C c=mix(C(0x8aa5af),C(0x849b9e),k*.22f);
    return c+(10.6f*(1-smooth(.25f,.69f,a.v))+8.f*edge+15.f*std::pow(edge,15.f)-4.f*k*bell(a.v*3.f));
   });
   surface(p,band(l,r,z[2],z[3],z[4]-3.5f,z[4]+1.f),[&](UV a,C){
    float fall=ramp(930,555,a.x);
    return C(0x4f5658)+(12*sq(fall)+5*a.v+1.6f*k-12.f*bell(a.v*6));
   });
   // Chamfered ends catch strong skylight just inside the upstand.
   float x0=492.f+z[0]*.662f,x1=1112.f-z[1]*.64f;
   line({x0+9.f,z[0]+1.3f},{x0+16.f,z[2]-3.f},5.f,0xc6d6e1,.49f,2.5f);
   line({x1-10.f,z[1]},{x1-19.f,z[3]-4.f},4.3f,0xcde5f7,.58f,3.1f);
   line({x0+15.f,z[0]+1.f},{x0+22.f,z[2]-1.f},2.2f,0x82939a,.42f,1.22f);
   line({x1-17.f,z[1]},{x1-23.f,z[3]-2.f},2.f,0x747e85,.39f,1.f);
   line({l,z[0]},{r,z[1]},1.6,0x939b9d,.42f);
   line({l+3,z[0]},{l+13,z[2]},4.5,0xe6e5e0,.36f);
   line({r-4,z[1]},{r-12,z[3]},4,0xecf3f7,.36f);
  }
  // South-facing end beam. The small dark expansion joint on its lower lip
  // is distinctly cooler than the reflected sky.
  quad(facade,slab(618,203,990,221),above(0x9fa3a6,0xb1b2b0));
  surface(facade,band(618,990,218,215,317,320),[](UV p,C){
   float g=1.f-smooth(612,911,p.x);
   return C(0xa1a4a4)+C{33,28,23}*g+(-7.f*bell(p.v*3.2f)-5.f*bell((1-p.v)*10.f));
  });
  line({635,219},{977,216},2.2,0x7d7d77,.69f);
  line({636,286.6},{978,283.6},2.5,0x514f48,.85f);
  sheet(band(621,998,312,309,317,319),above(0xb2ab9a,0x9e9587),.82f);
  line({628,319},{987,316.5},1.8,0x827d70,.76f);
  rect(626,320,651,330,0xbfc0bf);
  rect(962,317,983,327,0xa3a5a2);
 }
 void upper(){

  // West wing. A luminous sunlit edge separates two deep lift recesses.
  stone(north,{{-6,-8},{239,-8},{248,538},{-6,600}},Light(0xb1b3b4,0xbec0c0,0xdededa,0xd8d6d3),421,87,-.101f,.85f,2,0,6);
  stone(north,{{48,-6},{238,-6},{248,540},{55,589}},Light(0xb9babb,0xd8d8d7,0xe9e6e1,0xdedbd8),418,82,-.103f,.75f,1.3f,0,4.3f);
  line({44.6f,-2},{54,589},8.3f,0x7b8388,.55f,6.3);
  line({39.5f,-2},{50,590},1.7,0xe3e5e1,.61f);
  line({173.8f,-4},{177.5f,208},6.1,0x737f86,.63f);
  for(float x:{110.f,193.f})line({x,-4},{x+6,410},1.15f,0x858488,.095f);
  quad(cross(10.92f),{{116,187},{195,205.5f},{193,211},{117,213}},across(0xc8c5bc,0xd0cbc2));
  stone(cross(11),{{117,206},{194,205.5f},{198,555},{126,556}},Light(0xa29f92,0xb0aea2,0xd3d1c6,0xbfbeb2),415,69.8f,0,1.50f,-2.5f);
  quad(cross(11),{{186,206},{195,205},{203,554},{192,554}},across(0xa9a496,0xe0ddd0),.68f);
  line({117,206},{195,205.5f},2.1f,0x8c887a,.51f);
  line({118,210},{126,555},1.1f,0x857f79,.38f);
  // Slab return beside the green glass transom.
  stone(cross(13.2f),{{238,-8},{292,-8},{302,533},{247,546}},Light(0x868e91,0x91989c,0xbebfbc,0xbbbdbd),411,63.1f,.018f,.61f,2.6f,0,-2.4f);
  sheet({{288.5,-3},{292,-3},{304,534},{298,534}},above(0xa6a9a9,0xfff6f2));
  sheet({{294,255},{297,250},{298,280},{294,271}},0xf4e8e6);
  surface(north,{{291,-5},{365,-5},{376,508},{304,523}},[](UV p,C){
   float d=-19.f*bell((p.y-57-p.u*28)*.028f)+10.f*bell((p.y-290)*.035f)-6.8f*bell((p.y-149.f)*.012f);
   return mix(C(0x859da1),C(0xa0b6b6),p.v)+d+(-10.f*sq(p.u))+12.f*p.u*(1-p.u)+3.f*bell((p.y-129)*.016f);
  });
  line({293,79},{364,111},2.6,0x596f73,.67f);
  line({293,77},{364,109},1.45f,0xb6cacd,.52f);
  quad(north,{{298,298},{370,307},{375,507},{304,520}},Light(0x84999e,0x677c80,0xa3aaaa,0xbccbc9));
  sheet({{329,302},{341,303},{345,508},{334,513}},above(0x6a7778,0x8c9594),.75f);
  sheet({{341,303},{355,305},{361,506},{345,508}},above(0x757973,0x8f9891));
  sheet({{356,304},{369,308},{375,504},{360,508}},across(0x7b8888,0x5b7376),.75f);
  line({297,298},{370,307},2.7f,0x506062,.69f);
  line({342,303},{346,508},1.5,0x576060,.7f);
  line({361,-4},{373,505},5.4f,0x3c5355,.7f);
  stone(cross(16.8f),{{363,-5},{441,-5},{451,505},{374,507}},Light(0x8f9796,0x949b9d,0xc1c0bb,0xc2c2bb),405,49.3f,-.005f,1.04f,-.6f,0,2.f);
  sheet({{404,-4},{440,-4},{451,501},{416,503}},above(0x616a73,0x85878a),.15f);
  line({406,-2},{416,496},1.8f,0x525c63,.095f);
  // Five more cladding bays lead to the end portal. The last bay has a
  // traversable opening, made by separate cheek, lintel and pier pieces.
  Quad wall={{440,-77},{637,218},{641,310},{446,291}};
  stone(north,wall,Light(0xe1dfde,0xe0dbdd,0xe1dadc,0xe4dedf),273,43,-.112f,.50f,.76f);
  stone(north,{{445,237},{571,278},{576,471},{450,498}},Light(0xdfdcdc,0xe2dddf,0xeee6e3,0xe6e3df),402,44,-.063f,.53f,1.7f);
  for(P pt: {P{468,-18},P{508,20},P{542,71},P{571,116},P{597,156},P{620,190}}){
   float reach=pt.x>=571?302.f+(pt.x-571)*.14f:490.f-(pt.x-468)*.19f;
   float w=pt.x>=571?1.95f:2.25f;
   line(pt,{pt.x+(reach-pt.y)*.014f,reach},w,0x89898d,.47f);
   line({pt.x+1.8f,pt.y},{pt.x+1.8f+(reach-pt.y)*.014f,reach},.8f,0xf7f4f3,.61f);
  }
  sheet({{473,272},{498,278},{497,284},{473,285}},0xd0c8bd);
  stone(cross(23),{{473,277},{497,278},{503,488},{477,489}},above(0xa9a598,0xcfcac2),401,40.8f,0,1.15f,0,6);
  line({498,278},{503,486},2.2f,0x8e8878,.42f);
  stone(cross(38),{{585,300},{625,307},{630,464},{589,469}},across(0x9fa19b,0xbeb9b0),399,31.5f,.012f,1.3f);
  line({605,304},{607,467},3.2f,0x232a22,.95f);
  quad(north,{{622,196},{637,216},{642,454},{626,463}},above(0xe3dddf,0xe8e4df));
  line({572,299},{623,309},3.f,0x89867b,.77f);
  // The cooler reflected wing is in shade. Its accumulated bounce darkens
  // away from the roof and towards the lens.
  stone(south,{{974,215},{1145,-54},{1201,157},{974,320}},Light(0xb6b5b7,0xaaadac,0xafafae,0xa6a6a6),275,21,.11f,.68f,2);
  stone(south,{{1042,115},{1196,-34},{1195,502},{1039,472}},Light(0xb4b3b5,0xaeafad,0x9b9d9b,0xb0afb0),394,35.2f,.093f,.86f,5);
  stone(south,{{974,218},{1045,106},{1043,292},{975,308}},Light(0xa6a7a7,0xb2afb1,0xb5b4b4,0xa0a1a1),298,22,.079f,.71f,3.6f);
  stone(cross(37),{{991,304},{1025,298},{1028,469},{990,464}},above(0x85857f,0x747776),399,32.7f,0,1.f);
  line({1008,301},{1008,462},3.15,0x22251f,.94f);
  sheet({{974,216},{991,194},{990,464},{976,464}},above(0xaaa9ab,0x9e9e9f));
  line({990,306},{1043,293},3.5f,0x615f57,.67f);
  sheet({{1114,273},{1140,266},{1140,281},{1114,282}},above(0x969490,0x777674));
  stone(cross(23),{{1115,272.5f},{1140,272},{1141,486},{1115,486}},above(0x83817a,0x737571),396,40.3f,.018f,1.5f,1.5f,4);
  stone(cross(16.6f),{{1197,-16},{1247,-16},{1244,503},{1194,496}},Light(0x828987,0x818786,0x696f71,0x6c7677),397.6f,49.1f,-.001f,1.00f,9.f,0,-1.f);
  line({1197,-2},{1194,503},3.7f,0x787b74,.5f);
  quad(south,{{1246,-3},{1319,-3},{1315,515},{1241,508}},Light(0x506366,0x84979c,0xa6aeae,0x58686a));
  surface(south,{{1246,-3},{1319,-3},{1315,290},{1242,302}},[](UV p,C f){
   return f+10.f*bell((p.u-.59f)*3.f)+(-11.f*bell((p.y-79)*.023f))+mix(14.f-22.f*p.u,-9.f+7.f*p.u,p.v)+18.f*p.v*(1-p.v);
  });
  line({1245,103},{1318,69},3.2f,0x384f51,.78f);
  sheet({{1242,301},{1281,294},{1279,511},{1241,504}},across(0x4b6165,0x4e5a5b));
  sheet({{1257,299},{1272,296},{1271,510},{1256,508}},0x464f4e);
  line({1272,296},{1271,511},2.f,0x323d3b,.8f);
  line({1246,-5},{1242,503},4.2f,0x334849,.87f);
  line({1243,300},{1316,290},3.0f,0x3e4846,.85f);
  stone(south,{{1318,-6},{1604,-6},{1604,593},{1315,525}},Light(0x9da0a1,0x808485,0x7c8083,0x909290),400,59.7f,.099f,.93f,17.7f,0,5.2f);
  for(float x:{1364,1414,1494,1575})line({x,-2},{x-3,506},1.6f,0x6c7074,.095f);
  sheet({{1416,196},{1494,176},{1493,196},{1417,202}},above(0x92908a,0x85827e));
  stone(cross(11.0f),{{1422,195.5f},{1494,195},{1490,543},{1417,545}},Light(0x81837e,0x6e6e68,0x686a67,0x74797a),402.7f,69.f,0,1.42f,5.f);
  sheet({{1413,196},{1424,195.5f},{1420,535},{1410,538}},across(0xa5a7a4,0x7c7c78),.58f);
  line({1419,196},{1493,195},2.1f,0x58594f,.54f);

 }
};
}

#include "galleries.hpp"
namespace park {
struct AtriumSet:Set {
 using Set::Set;
 void skybridge(){
  // Top corridor, skim light across the stone.
  quad(deck(1.42f),{{-6,597},{585,457},{736,452},{-6,686}},Light(0xdbdbd6,0xf3e6ea,0xdbd6df,0xf4f1ee));
  sheet({{-5,600},{194,555},{244,550},{-4,659}},above(0xd8d7d3,0xe3e1dc));
  sheet({{120,556},{300,533},{353,533},{122,573}},0xe7e5e2);
  sheet({{214,556},{477,485},{572,468},{382,557}},above(0xdad8d0,0xeae8e2));
  sheet({{292,534},{561,531},{520,544},{249,546}},across(0xc3c8c6,0x898d8e),.66f);
  sheet({{304,520},{376,505},{446,506},{371,533}},above(0xdbdddc,0xe6e7df));
  sheet({{376,532},{450,506},{576,484},{576,501}},above(0xc8c6bf,0xe4e1da));
  sheet({{451,497},{571,471},{642,460},{583,493}},above(0xe5dbe6,0xe4e2dd));
  line({-5,600},{126,571},3.4f,0x75756c,.59f);
  line({126,556},{198,555},2.2f,0x92968d,.73f);
  line({198,555},{300,531},3.f,0x83867e,.70f);
  line({375,506},{451,505},2.3f,0x807f78,.68f);
  line({371,534},{450,506},3,0x797b70,.49f);
  line({449,497},{571,470},2.8f,0x878984,.69f);
  for(float y:{590.f,560.f,543.f,534.f,506.f}){
   float x=(684-y)*3.11f;
   line({(601.f-y)*4.35f,y},{x+16,y-2.f},1.9f,0x646465,.42f);
  }
  line({-1,657},{448,535},1.1f,0x77776e,.18f);
  // Polished glass of the two long ribbon spandrels; reflected pilasters
  // below this plane make the shadow appear almost continuous in the shot.
  quad(north,{{-4,685},{729,453},{728,479},{-4,787}},Light(0x919fa0,0xaeb7b8,0x9ba8a9,0x839293));
  surface(north,{{-4,685},{729,453},{728,479},{-4,787}},[](UV a,C c){
   return c+(22*bell((a.x-281)*.0064f)-3.0f*a.v);
  });
  for(P pt:{P{179,628},P{308,586},P{401,557},P{448,542},P{481,532},P{590,498},P{612,490},P{642,481},P{681,468},P{700,462},P{717,456}}){
   float x=pt.x;
   line(pt,{x+.25f,786-x*.423f},x<350?7.f:3.4f,0x39494c,.38f);
  }
  sheet({{447,541},{477,533},{477,584},{447,596}},0x676c68,.81f);
  line({-1,786},{729,478},1.5,0x485352,.58f);
  // The eastern gallery receives the other wing in reflection.
  quad(deck(1.42f),{{877,450},{1047,456},{1610,587},{1610,670}},Light(0xaeb1af,0xb5b7b5,0x999d99,0x7e898a));
  sheet({{1043,460},{1194,499},{1418,544},{1601,586}},0x9a9e99);
  line({1047,467},{1600,586},3.8,0x767e7b,.83f);
  quad(south,{{890,452},{1606,666},{1606,764},{890,478}},Light(0x9aa5a6,0x787f7e,0x687475,0x8c9693));
  sheet({{1420,613},{1490,633},{1491,718},{1420,692}},across(0x697572,0x606c6c),.67f);
  line({892,478},{1602,763},1.7,0x515e5d,.88f);
  // Return across the court. Upper lip is white glass, fascia cool grey.
  sheet(band(570,1047,450,444,492,492),across(0xcacbd1,0xbfc3cc));
  quad(north,{{576,501},{727,453},{728,479},{576,543}},across(0xa6aeae,0x899595));
  quad(south,{{890,452},{1049,498},{1049,542},{890,478}},across(0x979fa1,0x8b9697));
  sheet(band(726.5f,892,453,452,477,478),across(0x89908d,0x7d8786));
  sheet({{727,478},{892,477},{979,501},{640,504}},across(0x959790,0x8b8c82));
  line({726,478.5},{892,477.5},3,0x2a3028,.96f);
  sheet(band(505,1096,450,444,450.5,455),across(0xded8e1,0xe6dfe8));
 }
 void rails(const Buffer& trees){
  // Reflect the opposite stone wall and opening in low-iron laminated
  // glass. Sample only the procedural set, never a source frame.
  Buffer room=*this;
  surface(glass,{{-6,465},{728,403},{728,479},{-6,786}},[&](UV p,C c){
   float x=p.x,y=p.y;
   float f=684.f-x*.317f;
   float sill=455.f-.0095f*(x-575.f);
   float meeting=479.f-(x-580.f)*.009f;
   C reflect=room.at(1592.f-.705f*x,283.f+(y-464.f)*.72f);
   C tint=mix(c,reflect,.164f-.048f*ramp(456,603,y));
   float portal=smooth(242,248,x)*smooth(302,297,x)*smooth(543.f-(x-248)*.18f,538.f-(x-248)*.18f,y);
   float tower=smooth(371,376,x)*smooth(452,446,x)*smooth(508,502,y);
   float wall=1.f-smooth(f-2,f+1,y);
   float stoneShadow=min(0.f,449.f-y);
   tint=tint+((min(-.36f*stoneShadow,22.f)*(-portal-tower)-7.f*tower)*wall);
   tint=tint+4.f*bell((x-218.f)*.034f)*wall;
   tint=tint+C{-2.3f,-2.f,-3.8f}*(1.f-smooth(181,328,x));
   if(y<sill && x>353 && x<640){
    float vis=smooth(394,646,x)*smooth(453,448,y);
    C light=trees.at(392.f+.39f*x,426.f+(y-433.f)*.69f);
    tint=mix(tint,light,.40f*vis);
   }
   // Reflection of the bridge cap, duplicated inside the laminate.
   if(y>sill-7&&y<sill){
    C band=room.at(762.f+.05f*x,451.3f);
    tint=mix(tint,band,(.20f+.61f*ramp(310,621,x))*smooth(sill-7,sill-6,y));
   } else if(y>sill&&y<meeting) {
    float opacity=ramp(215,430,x)*.15f;
    tint=mix(tint,C(0xc7ced1),opacity);
    float centre=bell((y-(meeting-1.3f))*.42f);
    tint=tint+(-2.8f*centre);
   }
   if(x>=570&&x<629&&y>452&&y<497){
    float stripe=7.f*bell((x-605)*.11f);
    tint=mix(tint,C(0xaaaead),.48f)+(-stripe);
   }
   if(y>=f) {
    tint=mix(c,C(0x9dafb0),.07f);
    if((x>475&&x<642)||(x>347&&x<399)){
     float mask=smooth(f+2,f+9,y);
     C leaves=trees.at(695.f+(x-508.f)*.77f,542.f+(y-536.f)*.76f);
     float gain=x<400?.16f:.30f;
     float mullion=x>566&&x<590?.79f:1.f;
     tint=mix(tint,leaves+C{15,9,23},mask*gain)*mullion;
    }
   }
   if(x>571&&x<724){
    if(y>453.f && y<min(f,478.f))tint=mix(tint,C(0xb2b8ba),.22f);
    if(y<492.f&&y>meeting)tint=mix(tint,C(0xadb2b3),.20f);
   }
   return tint+C{1.7f,1.8f,2.1f};
  });
  // A reflection reverses the corridor axis. From this low view the white
  // sunlit wall all but disappears into the silver face of the far spandrel.
  surface(glass,{{891,400},{1610,451},{1610,768},{892,478}},[&](UV p,C c){
   float x=p.x,y=p.y;
   float lip=451.f+max(0.f,x-1041.f)*.079f;
   float join=474.f+max(0.f,x-1037.f)*.115f;
   float base=498.f+max(0.f,x-1037.f)*.143f;
   float floor=451.5f+(x-892.f)*.302f;
   float gap=442.2f+(x-1050.f)*.053f;
   float screen=1.f-smooth(1450,1609,x);
   float rebate=(x>1418&&x<1492)?1.f:0.f;
   float deep=(x>1467&&x<1492)?1.f:0.f;
   float lift=(x>1192&&x<1302)?1.f:0.f;
   C tint=mix(c,C(0x9da8a7),.15f);
   C mirror=room.at(238.f-(x-1300.f)*.48f,393.f+(y-lip)*2.33f);
   C low=room.at(103.f-(x-1180.f)*.18f,549.f+(y-gap)*.61f);
   float light=ramp(889,1509,x);
   if(y<lip){
    if(x<1135 && y<443){
     C treesInGlass=trees.at(970.f+(x-1060.f)*.82f,429.f+(y-435)*.97f);
     return mix(tint,treesInGlass,.47f)+C{-6,-2,-2}+(-9.f+22.f*bell((x-986.f)/42.f));
    }
    if(x<1135 && y<451){
     return mix(tint,C(0xd4d7df),.87f);
    }
    if(x<1135&&y>=451){
     return mix(C(0xc3c7cc),low,.22f);
    }
    if(x<1191){
     C shimmer=mix(C(0xbabdb7),low,.48f);
     return mix(tint,shimmer,.93f);
    }
    if(x<1302){
     float fade=smooth(426,456,y);
     C reflected=mix(mirror,low,fade);
     if(y>gap-7 && y<gap-1)reflected=reflected+19.f;
     if(y>gap+1 && y<gap+9)reflected=reflected+12.f;
     return mix(tint,reflected,.35f+.38f*fade)+C{0,5,8};
    }
    float strength=(x<1467?.68f:.34f);
    float dim=(rebate-deep)*5.f;
    C reflected=mix(mirror,C(0xd7dad8),.85f);
    if(y>lip-14&&y<lip-11)reflected=reflected+(-14.f);
    if(y>lip-11)reflected=mix(reflected,low,.51f);
    return mix(c,reflected,strength)+C{-4,-2,-2}+(-dim+2.f*deep);
   }
   if(y<join){
    if(x<975&&y<452.f+.295f*(x-891.f))return C(0xbfc1c8);
    float shade=18.f*lift+20.f*rebate+26.f*deep+19.f*(1.f-screen);
    C material=(x<1030?C(0x858e8f):C(0xa0acab));
    return mix(material+(-shade),c,.14f);
   }
   // The two windows cut through both reflections and face, all the
   // way to the soffit. A spreading penumbra masks each leaf group.
   float soffit=min(478.f+(x-892.f)*.402f,618.5f);
   float opening=496.0f+.095f*(x-1038.f);
   if(y>opening && y<soffit && ((x>1209&&x<1302)||(x>1037&&x<1138))){
    C canopy=trees.at(863.f-(x-1230.f)*.84f,527.f+(y-553.f)*.78f);
    if(x>1200)canopy=canopy+(-12.f+8.f*noise(x*.05f,y*.072f));
    float fac=(x>1200?.36f:.31f);
    float fall=(1.f-smooth(510,566,y))*13.f*lift;
    C shade=mix(C(0x757e71),canopy,fac);
    return shade+C{0,1,8}+(-fall);
   }
   if(y<base){
    float shade=10.f*lift+21.f*rebate+16.f*deep+17.f*(1.f-screen);
    C material=(x<1030?C(0x929896):C(0x989d9a));
    return mix(material+(-shade),c,.16f)+(-7.f*bell((y-base+4)*.19f));
   }
   if(y<floor+1){
    float shadow=18.f*(1.f-screen)+6.f*rebate+14.f*deep;
    return mix(c,C(0x9ea5a2),.90f)+(-shadow-8.f*smooth(base,floor,y));
   }
   return mix(C(0x8a9391),c,.24f)+(-23.f*light*light+12.f*screen+14.f*bell((x-1370)/105.f)-1.f*rebate-6.f*deep);
  });
  // These lines continue into the reflected room beyond the two balustrades.
  line({570,479.5f},{728,477.8f},1.9,0x555851,.51f);
  line({891,477.4f},{1045,474.6f},2.1,0x424a44,.62f);
  line({1139,442.8f},{1466,464.8f},2.1f,0x83908f,.39f);
  line({1210,446},{1299,451},1.7,0xe3e6f0,.61f);
  line({1207,451},{1301,456},2.6f,0xb9c3cd,.65f);
  line({1304,458},{1468,468},2.1,0xacb5b2,.48f);
  line({1260,473},{1262,519},4,0x606e70,.42f);
  line({1359,433},{1360,473},1.7f,0x898f8c,.33f);
  line({1432,439},{1433,483},3.4f,0x83918d,.44f);
  line({1045,411},{1046,499},2,0x404441,.43f);
  line({1467.2f,439.9f},{1468.4f,622.7f},1.3f,0x35403a,.70f);
  line({1221,565},{1599,663},1.9f,0x5a6662,.53f);
  for(float x:{425.f,489.f,514.f,550.f,614.f,643.f,662.f,681.f,701.f,1160.f,1190.f,1250.f,1323.f,1402.f,1533.f}){
   float top=x<800?685.f-x*.32f:451.f+(x-1040.f)*.079f;
   float low=x<800?785.f-x*.42f:475.f+(x-1037.f)*.12f;
   line({x,top},{x+.35f,low},1.75f,0x516264,.30f);
  }
  line({808,316},{810,839},1.4,0x383835,.31f);
  line({681.5,412},{683,479},1.6f,0x3b403c,.37f);
  line({932,408},{933,476},1.7f,0x54564b,.31f);
  for(P p:{P{148.3,453},P{354,434},P{485,423},P{572,415},P{640,410},P{1043,410},P{1135,417},P{1261,427},P{1467,440}}){
   float bottom=p.x<810?max(480.f,684.f-p.x*.317f):max(482.f,453.f+(p.x-890.f)*.298f);
   float a=(p.x==1467||p.x<200)?.74f:.26f;
   line(p,{p.x+1.5f,bottom},1.8f,0x52615c,a*.72f);
   line({p.x+1.5f,p.y},{p.x+3.f,bottom},.9f,0xe3e5dd,a*.46f);
  }
 }
 // A second reflection on the nearer face of the rail. The glass receiving
 // these images is above the fascia. The transmitted image continues across
 // the boundary, so the same tree appears over stone, glass and air.
 void mirrors(const Buffer& trees){
  surface(north,{{338,544},{401,523},{401,613},{339,629}},[&](UV p,C c){
   float x=p.x,y=p.y;
   C t=trees.at(693.f+(x-376.f),530.f+(y-549.f)*.8f);
   float d=smooth(338,375,x)*smooth(409,390,x);
   float angle=.16f+.073f*noise(.23f*x,.25f*y);
   return mix(c,t+C{31,34,41},d*angle)+2.f*d;
  });
  surface(north,{{475,505},{598,483},{590,539},{473,585}},[&](UV p,C c){
   float x=p.x,y=p.y;
   C t=trees.at(662.f+(x-499.f),519.f+(y-511.f)*.8f);
   float d=smooth(475,488,x)*smooth(592,564,x);
   return mix(c,t+C{17,10,24},.12f*d);
  });
  // Small sparse sunlit highlights, including a few doubled by the laminate.
  Rng seeds{4918277};
  for(int i=0;i<324;i++){
   bool rear=i<240;
   float x=rear?477.f+109.f*seeds.unit():354.f+47.f*seeds.unit();
   float y=rear?510.f+seeds.unit()*60:514.f+seeds.unit()*101;
   if(y>785-x*.42f-5 || y<645.f-x*.298f)continue;
   float r=seeds.unit()*2.25f+.58f;
   C light=mix(C(0xe1ddc1),C(0xffe9d1),seeds.unit());
   float exposure=rear?.34f:.23f;
   leaf({x,y},r*1.38f,r,.57f,light,exposure);
   if(seeds.unit()>.67f)leaf({x+3.2f,y-1.8f},r*.76f,r*.6f,.4f,light,exposure*.64f);
  }
  // The first and last vertical floodlights behind the glazing produce two
  // narrow white reflections, separated by an air gap.
  quad(cross(17.7f),{{305,422},{375,418},{376,472},{303,480}},above(0xd4e0de,0xc4d4d8),.15f);
  line({252,458.2f},{414,445.1f},4.7f,0xe3e4ec,.13f);
  line({252,461.3f},{423,448.5f},1.6f,0xc8cfcc,.17f);
  line({340,480.5f},{401,471.9f},1.8f,0x8d9d9d,.14f);
  sheet(band(479,640,450,447,455,463),across(0xe2dce8,0xe1d9e7),.59f);
  line({569,448},{729,447.5f},1.4f,0xf2f3f8,.68f);
  sheet({{1173,420},{1196,421},{1193,462},{1171,461}},across(0xabaaa1,0x747f80),.56f);
  sheet({{1189,421},{1299,429},{1300,440},{1188,441}},across(0x96997a,0xaabb8f),.19f);
  sheet({{1207,443},{1270,440},{1270,461},{1207,456}},above(0x839398,0xc0ced0),.27f);
  sheet({{1139,534},{1167,542},{1167,586},{1139,576}},across(0x717671,0xb7bcb4),.24f);
  line({1256,470},{1256,497},3.5f,0x283f40,.32f);
  line({1263,426},{1263,511},1.7f,0x43534d,.37f);
  line({1268,425},{1268,515},1.2f,0x42535e,.35f);
  line({1034,452},{1034,476},2.2f,0x606967,.36f);
  line({1211,524},{1301,531},1.5f,0x888874,.26f);
  // On the opposite side the hidden half of a lower storey is visible
  // through the narrow opening below the front balustrade's top edge.
  sheet({{1244,618},{1302,618},{1302,641},{1282,634}},above(0x969fa8,0x919ca5),.94f);
  sheet({{1516,444},{1532,445},{1532,486},{1516,481}},above(0x9ba29f,0x8b9592),.24f);
  line({1047,451},{1414,480},.9f,0xdfe6e4,.52f);
  line({1139,499},{1455,533},.94f,0x75827f,.40f);
  // Shallow floor shadow at the front line of the recess.
  occlusion({-3,598},{125,571},3.5f,-5.8f);
  occlusion({299,534},{390,533},4.1f,-2.5f);
 }
 void prepare(){
  Grove forest{*this};forest.grow();
  Buffer trees=*this;
  roof();upper();lower();intermediate();secondGlass(trees);doors();skybridge();bounce();rails(trees);mirrors(trees);
  blur(1.24f);
  // Sharp edge of the glass closest to focus. It has a bevel on each face
  // and picks up two narrow glints from the skylight.
  line({-3,631},{1605,615.5f},3.35f,0x777975,.47f);
  line({-2,630.3f},{1605,615.2f},1.1f,0xe4e0d8,.53f);
  line({148,629.7f},{617,623.1f},1.55f,0xfffaf3,.60f);
  line({157,629.4},{352,627.7},1.15f,0xe9ede9,.74f);
  line({709,621.7},{1083,618.5},1.5f,0x8c8c83,.52f);
  line({323,627.7f},{477,625.4f},.9f,0xe9d8ca,.84f);
  line({466,625.1f},{532,624.8f},1.28f,0xf9f7f2,.86f);
  line({881,620.7f},{1005,619.7f},1.6f,0x434739,.42f);
  line({1007,619.4f},{1207,618.3f},1.34f,0xc5c0b7,.58f);
  line({1104,617.7f},{1321,616.6f},1.2f,0x747569,.74f);
  blur(.53f);
 }
};
// The measured motion is almost entirely shift with a trace of roll.
// No measurable tracking parallax remained after the four-parameter fit.
// The pinhole image of the static geometry can therefore be sampled once
// per batch at a higher density and integrated through the moving film gate.
struct Drift{float x,y,s,r;};
Drift camera(int frame){
 struct Key{int n;Drift d;};
 const Key keys[]={
  {0,{0,0,0,0}},
  {9,{-.018f,-.043f,.13f,.26f}},
  {18,{-.05f,-.11f,.2f,.76f}},
  {25,{-.061f,-.137f,.06f,.61f}},
  {29,{-.075f,-.185f,.02f,-.136f}},
  {39,{-.025f,-.161f,-.29f,-.24f}},
  {49,{.04f,-.14f,-.14f,.39f}},
  {55,{.083f,-.151f,-.387f,.54f}},
  {60,{.142f,-.15f,-.36f,.27f}},
  {69,{.169f,-.156f,-.394f,.40f}},
  {76,{.305f,-.178f,-.24f,.47f}},
  {84,{.424f,-.191f,-.33f,.29f}},
  {89,{.638f,-.24f,-.38f,.57f}},
  {93,{.853f,-.222f,-.88f,.65f}},
  {97,{1.179f,-.308f,-.24f,.24f}},
  {101,{1.484f,-.336f,-.46f,-.42f}},
  {104,{1.448f,-.295f,-1.2f,.83f}},
  {106,{1.439f,-.327f,-.93f,.54f}}
 };
 frame=clamp(frame,0,106);
 for(int i=1;i<int(std::size(keys));i++)if(frame<=keys[i].n){
  auto [p,a]=keys[i-1];auto [q,b]=keys[i];float t=float(frame-p)/(q-p);
  return{mix(a.x,b.x,t),mix(a.y,b.y,t),mix(a.s,b.s,t)*.0001f,mix(a.r,b.r,t)*.0001f};
 }
 return{};
}
}
int main(int argc,char** argv){
 if(argc!=5)return 2;
 int w=std::atoi(argv[1]),h=std::atoi(argv[2]),first=std::atoi(argv[3]),count=std::atoi(argv[4]);
 if(w<=0||h<=0||count<=0)return 2;
 park::AtriumSet set(park::clamp((w+15)/16*16,2400,3840));set.prepare();
 std::vector<unsigned char> output(size_t(w)*h*3);
 auto byte=[](float c){return static_cast<unsigned char>(park::clamp(c+.5f,0.f,255.f));};
 for(int n=0;n<count;n++){
  auto a=park::camera(first+n);auto* head=output.data();
  for(int j=0;j<h;j++){
   float y=(j+.5f)*(900.f/h);
   for(int i=0;i<w;i++){
    float x=(i+.5f)*(1600.f/w);
    auto c=set.at(x-a.x-a.s*(x-800)+a.r*(y-450),y-a.y-a.s*(y-450)-a.r*(x-800));
    *head++=byte(c.r);*head++=byte(c.g);*head++=byte(c.b);
   }
  }
  if(std::fwrite(output.data(),1,output.size(),stdout)!=output.size())return 1;
 }
}

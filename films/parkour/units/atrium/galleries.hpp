#pragma once
#include "architecture.hpp"
namespace park {
struct Set:Atrium{
 using Atrium::Atrium;
 void lower(){
  // In the court at the lowest visible level, the crown of the indoor
  // tree breaks the darker underside of the end beam.
  quad(cross(43.8f),band(536,1080,803,797,900,900),Light(0xc7c9da,0xbcc2d3,0xa4a7b2,0xb8b6c1));
  quad(cross(43.8f),band(700,912,839,838,864,863),across(0x4a5550,0x353f3d));
  quad(deck(11.7f),band(681,929,865,863,893,893),across(0x555952,0x48504e));
  line({708,865},{927,863},2.6f,0x282f2d,.9f);
  sheet({{728,787},{731,786},{675,904},{666,904}},0x4e585c,.5f);
  sheet({{895,789},{898,789},{957,901},{942,901}},0x475354,.43f);
  sheet({{728,788},{897,787},{953,902},{668,902}},0x6a8387,.13f);
  sheet({{649,845},{698,843},{671,901},{614,901}},0xf1e6e8);
  line({623,871},{691,870},1.8f,0x979a96,.67f);
  quad(cross(42),slab(589,772,642,862),across(0x8b8880,0xb2b2a8));
  quad(north,{{626,773},{642,775},{642,848},{627,862}},above(0xb9b6aa,0xd0cec6));
  quad(cross(42),slab(979,762,1032,859),across(0x676862,0x555954));
  line({1012,787},{1013,859},3,0x262921,.91f);
  sheet({{538,856},{629,861},{599,907},{547,907}},across(0x777872,0xa19f99));
  sheet({{995,857},{1058,856},{1091,906},{1043,905}},across(0x73736f,0x6e716e));
  // A final strip of sunlit terrace is visible below the bottom lip.
  quad(cross(44.f),band(695,926,890,887,902,902),above(0xddc0aa,0xf6d2c6));
  sheet({{640,848},{642,848},{614,902},{605,901}},0x9d9793,.75f);
  sheet({{986,797},{1011,819},{1013,860},{989,859}},above(0x66665c,0x757770));
  sheet({{1030,858},{1080,905},{1038,905},{1030,887}},above(0x69726f,0x818886));
  occlusion({588,859},{628,861},14,-24.f);
  occlusion({629,860},{642,847},11,-18.f);
  occlusion({979,857},{1032,858},11,-18.f);
  occlusion({627,782},{628,861},5,-9.f);
  Grove tree{*this,Rng{1369953}};
  for(P tip:{P{729,826},P{761,828},P{797,811},P{815,830},P{842,815},P{860,797},P{879,813},P{898,802},P{942,865}}){
   float x=tip.x;
   P start{x+(x-813.f)*.06f,935};
   line(start,tip,2,0x303526,.82f,.47f);
   for(int k=0;k<32;k++){
    float v=tree.gen.unit();
    float spread=(6.f+v*12.f)*tree.gen.sym();
    P a=mix(tip,start,v);
    P shoot={a.x+spread,a.y-3.f-tree.gen.unit()*5.f};
    line(a,shoot,1.2f,0x212c21,.81f,.34f);
    V pt=survey(shoot,38);
    tree.spray(pt,(.13f+.15f*v),0x111f19,0x33443a,int(5+v*13),-.05f,.47f);
   }
  }
  tree.crown(795,886,46,31,31,0x151812,0x343c28);
  tree.crown(855,878,47,42,29,0x181f15,0x3b4732);
  tree.crown(748,868,45,20,25,0x151c15,0x394334);
  // Floor of the intermediate gallery, its sunlit stripe and polished
  // overhead reflection. North and south stay separately exposed.
  quad(deck(5.52f),band(527,1087,621,618,646,644),across(0xd9d7e4,0xc5c8d6));
  quad(deck(5.52f),{{175,910},{595,623},{730,644},{515,910}},Light(0x545e59,0x999892,0xd0d2d5,0xc5c9c3));
  quad(deck(5.52f),{{890,644},{1004,619},{1391,903},{1104,904}},Light(0xbac3ce,0xa0a09f,0x585d59,0xb5bcb1));
  quad(deck(5.52f),{{371,900},{649,647},{678,646},{447,900}},above(0xf0e7ea,0xf1e8e6));
  sheet({{417,816},{603,814},{549,840},{396,841}},0x848988,.8f);
  sheet({{434,840},{447,840},{423,900},{397,900}},across(0xf3e6e6,0x6e726e),.45f);
  sheet({{483,815},{611,814},{576,840},{458,841}},across(0xb4bbbf,0x93a3af),.79f);
  sheet({{617,700},{687,700},{616,792},{521,792}},above(0xb5b8ad,0xc5c4ba),.67f);
  // The glass slits between piers run down to the joint in the next slab.
  quad(cross(39.4f),{{572,621},{592,621},{592,702},{572,716}},above(0xcac9db,0xd4d0d9));
  quad(cross(39.4f),{{1026,618},{1046,618},{1046,694},{1026,678}},above(0xaeb6c5,0xa1a9b6));
  // The stone rear piers, the containing walls and door machinery below the beam.
  stone(cross(39),{{589,510},{641,499},{642,657},{590,658}},above(0x87857a,0xa09e94),580,29.8f,-.01f,1.1f,1,3.5f);
  sheet({{625,511},{641,502},{642,647},{628,658}},above(0x97938a,0xbcbab5));
  line({590,658},{627,658},1.6,0x68695f,.8f);
  stone(cross(39),{{975,504},{1027,513},{1029,655},{977,655}},above(0x646558,0x71736a),576,30.6f,.014f,1,2,3);
  sheet({{975,500},{991,501},{993,655},{978,646}},above(0x88897a,0xa9aaa9));
  line({1009,517},{1010,655},3.2f,0x292c22,.96f);
  line({1011,655},{1050,686},1.8f,0x54564f,.64f);
  stone(north,{{-4,705},{304,593},{305,913},{-4,913}},Light(0x7b7c75,0x878881,0xa1a69d,0x7f817d),871,86,-.10f,.67f,-1.7f,0,12.5f);
  stone(cross(11),{{127,645},{198,647},{199,910},{129,910}},across(0x72726b,0x8a8a81),814.8f,68.7f,0.f,1.27f,1.3f);
  line({197,689},{200,905},3.5,0x5d5d56,.30f);
  quad(north,{{303,588},{376,580},{376,835},{305,890}},Light(0x74827f,0x464e47,0x62665d,0x85908c));
  quad(cross(15.6f),{{335,615},{376,600},{376,834},{338,854}},across(0x5c5f56,0x494b42));
  sheet({{344,626},{360,624},{362,846},{347,845}},above(0x545851,0x4b5049));
  line({305,669},{375,638},3.4f,0x2a332a,.89f);
  line({337,671},{339,856},1.7,0x434840,.53f);
  line({345,651},{347,845},1.8f,0x232a23,.67f);
  line({376,619},{376,834},4.5f,0x252a24,.72f);
  stone(cross(17.4f),{{376,568},{423,564},{425,833},{376,834}},Light(0x89887d,0x88877a,0x797974,0x70706b),735,47.8f,0,.82f,9.1f,2,-3.f);
  stone(north,{{421,559},{575,503},{576,712},{423,834}},Light(0x8f8c83,0xa19e97,0xd1cfc8,0xa1a59c),721,44.0f,-.114f,.78f,-4.8f,4,7.5f);
  stone(cross(23.1f),{{477,542},{502,542},{503,765},{478,766}},above(0x858176,0x86877f),681,41.f,0,.92f,0,5);

  sheet({{478,766},{503,765},{478,789},{478,789}},across(0x83857f,0x92928b));
  occlusion({435,809},{477,774},9,6.f);
  line({422,835},{478,788},3.6f,0x65655d,.45f);
  line({478,766},{503,765},3.5f,0x64695f,.6f);
  line({503,765},{575,711},3.1f,0x696b65,.73f);
  // Occlusion at each foot and thin pressure joints of the opposing wing.
  stone(south,{{1042,498},{1194,553},{1199,826},{1046,705}},Light(0xa09d94,0x96968d,0x838782,0x939592),627,28.3f,.117f,.88f,-2.7f,3,4.5f);
  stone(cross(23.1f),{{1117,540},{1141,543},{1143,760},{1119,760}},above(0x76746a,0x64665f),674,40.f,0,.9f,1,3);
  stone(cross(17.4f),{{1194,546},{1243,569},{1246,826},{1199,826}},across(0x61655f,0x5b615b),727,47.9f,0,.99f,-2.f,3,1.2f);
  line({1046,705},{1119,760},2.3f,0x686860,.7f);
  line({1119,760},{1143,760},2.7f,0x57594f,.69f);
  sheet({{1118,760},{1142,759},{1144,781},{1144,781}},0x83857e);
  line({1143,782},{1199,826},2.3f,0x56594f,.65f);
  line({1199,826},{1246,826},2.5f,0x41453f,.65f);
  quad(south,{{1243,601},{1316,606},{1317,879},{1246,826}},across(0x333d3a,0x64716a));
  sheet({{1258,615},{1284,624},{1285,850},{1259,836}},across(0x414844,0x303530));
  line({1245,628},{1315,660},3.3f,0x252c29,.82f);
  line({1283,651},{1285,850},1.9f,0x181d1a,.78f);
  stone(south,{{1315,604},{1607,683},{1606,907},{1317,908}},Light(0x8d9189,0x6e726c,0x666961,0x7b817a),720,61,.105f,.98f,7.f,0,7.f);
  stone(cross(11),{{1421,674},{1492,680},{1495,908},{1423,908}},Light(0x656760,0x565751,0x4c4d47,0x5e6059),803,68.5f,0,1.4f,4.9f,2);
 }
 void intermediate(){
  // Interior air below the floor is dark. The outer strips of the laminated
  // glass reflect the wall lights, and supply a second faint window image.
  quad(deck(6.45f),{{727,667},{894,666},{915,692},{705,694}},across(0x888981,0x646c65));
  sheet(band(727,894,645,644,668,669),across(0x747d79,0x555e5b));
  line({727,669},{894,668},3.4,0x252b23,.99f);
  sheet({{383,924},{683,645},{728,645},{491,924}},above(0x7f9498,0x809399),.25f);
  sheet({{395,916},{699,620},{727,595},{434,908}},above(0xa8b8bd,0xc4cbd1),.19f);
  sheet({{892,644},{944,642},{1236,918},{1100,918}},above(0x8c9fa8,0xc5cecf),.32f);
  sheet({{893,644},{913,594},{932,619},{1232,913}},above(0xaeb8c2,0xb4bec5),.14f);
  // Fascia mirrored in the corridor glazing.
  quad(north,{{727,644},{728,669},{527,917},{500,917}},above(0x909b9f,0x697678),.83f);
  quad(south,{{892,644},{1127,912},{1093,916},{894,668}},above(0x778582,0x3f4b46),.79f);
  line({728,645},{514,902},1.6f,0x526061,.55f);
  line({894,645},{1115,901},1.3f,0x4b5554,.5f);
  line({703,619},{401,905},1.5f,0x354240,.46f);
  line({919,617},{1221,904},1.5f,0x394544,.56f);
  line({702,621},{729,595},2,0xe1e3de,.85f);
  line({917,618},{893,594},2.1f,0xd5d9d3,.87f);
  float crosscuts[]={659,678,700,725,754,788,838,895};
  for(float y:crosscuts){
   float a=(y-645)*1.066f,b=.835f*(y-645);
   line({654-a,y},{727-b,y-1},1.9,0x61675f,.39f);
   line({894+b,y-1},{964+a,y-3},1.8,0x59605b,.37f);
   line({727-b,y-43},{727-b,y+21},1.5,0x606762,.23f);
   line({894+b,y-41},{894+b,y+19},1.5,0x58625f,.20f);
  }
 }
 void bounce(){
  // Soft contacts are in addition to each slab's black pressure joint.
  occlusion({117,207},{196,205},12,-5);
  occlusion({190,209},{196,555},5,-6);
  occlusion({361,0},{372,505},9,-6);
  occlusion({341,303},{344,500},3,-4);
  occlusion({301,300},{371,307},5,-4);
  occlusion({438,0},{448,496},6,2.5f);
  occlusion({494,276},{502,485},4,-3);
  occlusion({604,307},{607,465},6,-7);
  occlusion({570,299},{626,309},5,-9);
  occlusion({992,305},{1042,293},7,-6);
  occlusion({1114,274},{1141,273},7,-5);
  occlusion({1197,-6},{1193,499},6,-6);
  occlusion({1244,-5},{1243,502},12,-4);
  occlusion({1415,196},{1494,195},14,-7);
  occlusion({1421,196},{1419,538},6,-6);
  occlusion({1494,178},{1492,553},6,-3);
  // Pressure joints at the foot of the upper wall.
  occlusion({-2,600},{126,572},7,-5.5f);
  occlusion({125,555},{196,554},9,-9.f);
  occlusion({197,555},{302,531},5,-7.f);
  occlusion({300,520},{338,512},7,-7.f);
  occlusion({373,505},{450,504},13,-19.5f);
  occlusion({451,497},{573,471},6,-6.f);
  occlusion({476,489},{506,487},4,-8.f);
  occlusion({244,547},{273,540},9,-9.f);
  // Lower floor. The depth of the return shadows is conspicuous.
  occlusion({305,888},{338,863},8,-21.f);
  line({305,889},{338,863},2.3f,0x353c36,.72f);
  line({338,854},{347,846},2.4f,0x2c3029,.6f);
  line({347,846},{362,845},2.f,0x272f2a,.55f);
  line({363,845},{375,834},2.1f,0x272f2a,.67f);
  line({375,834},{422,833},2.f,0x3b403b,.51f);
  line({1246,825},{1261,837},1.7f,0x29312d,.61f);
  line({1261,837},{1276,838},1.7f,0x2f3431,.72f);
  line({1285,852},{1318,879},2.f,0x26322d,.76f);
  occlusion({337,652},{339,854},7.5f,-5.f);
  occlusion({339,855},{375,837},13,-17.f);
  occlusion({374,834},{423,833},16,-19.f);
  occlusion({423,833},{479,789},16,-14.f);
  occlusion({478,765},{504,764},11,-17.f);
  occlusion({503,765},{576,711},9,-11.f);
  occlusion({590,643},{589,658},14,-7.f);
  occlusion({412,825},{416,779},11,4.f);
  occlusion({446,825},{464,739},23,8.5f);
  occlusion({501,721},{531,686},25,6.f);
  occlusion({591,658},{627,657},10,-17.f);
  occlusion({626,658},{642,647},9,-8.f);
  occlusion({1009,656},{1031,655},8,-12.f);
  occlusion({1046,704},{1119,761},10,-7.f);
  occlusion({1118,760},{1144,760},9,-12.f);
  occlusion({1142,780},{1201,827},12,-8.f);
  occlusion({1199,826},{1247,826},10,-13.f);
  occlusion({1246,826},{1318,879},10,-9.f);
  occlusion({1318,701},{1317,883},7,-6.f);
  occlusion({1422,681},{1423,901},4,-6.f);
  occlusion({1492,632},{1493,907},5,-5.f);
  occlusion({421,579},{423,834},8,-4.f);
  occlusion({476,550},{478,793},6,-7.f);
  occlusion({501,544},{503,765},5,-4.f);
  occlusion({375,610},{376,833},5.5f,-12.f);
  occlusion({122,677},{128,900},5,-3.3f);
  occlusion({199,666},{200,903},6,-9.f);
 }
 void secondGlass(const Buffer& trees){
  // Glass side-rails at the next level. A real crown and the roof sampled
  // through successive interfaces, with increasing weight at grazing angles.
  surface(north,{{705,619},{727,644},{515,902},{396,903}},[&](UV p,C b){
   float x=p.x,y=p.y;

   float glassWidth=(x-414.f+(y-900.f)*1.057f);
   float edge=1.f-smooth(48,87,glassWidth);
   float w=smooth(675,736,y)*smooth(856,773,y);
   C leaves=trees.at(690.f-(x-576.f)*.58f,544.f+(y-742.f)*.66f);
   C tint=mix(b,C(0xced5d6),.097f+.09f*edge);
   if(y>793&&y<843){
    float rr=(y-809.f)*.7f;
    C t=trees.at(911.f-.72f*(x-578.f),745.f+rr);
    tint=mix(tint,mix(t,C(0x8f9b9d),.76f),.49f*smooth(448,523,x));
   }

   return mix(tint,leaves,.17f*w);
  });
  surface(south,{{893,644},{919,617},{1223,900},{1106,900}},[&](UV p,C b){
   float x=p.x,y=p.y;
   float glaze=smooth(688,699,y)*smooth(798,792,y);
   C leaves=trees.at(1030.f-(x-969.f)*.95f,721.f+(y-726.f)*.78f);
   C tint=mix(b,C(0xb2bdcb),.23f);
   float highlight=smooth(1004,1143,x)*smooth(820,876,y);
   tint=mix(tint,C(0xc7cdc4),highlight*.76f);
   float branches=smooth(806,836,y)*smooth(1165,1100,x);
   C branchColor=trees.at(897.f-(x-1004.f)*.54f,711.f+(y-806.f));
   tint=mix(tint,mix(C(0x405454),branchColor,.34f),.72f*branches);
   return mix(tint,leaves,.46f*glaze);
  });
  line({944,643},{1220,900},1.7f,0x596562,.65f);
  line({679,645},{410,900},1.65f,0x75817b,.65f);
  line({1046,720},{1049,829},1.5f,0x566354,.34f);
  line({1137,824},{1138,902},1.5f,0x535f55,.38f);
  line({485,766},{485,902},1.6f,0x6f7875,.37f);
  line({572,727},{572,831},1.5f,0x5f6a63,.27f);
  line({896,669},{942,668},1.7f,0x444f4d,.32f);
  line({685,670},{730,669},1.6f,0x485654,.25f);
  // Rectangular pools of roof light and narrow reflections in the lower rails.
  quad(deck(5.52f),{{433,841},{471,841},{412,901},{369,901}},above(0xf1e9e7,0xf2e7e2),.85f);
  line({439,841},{397,902},6.3f,0x696969,.35f);
  line({469,841},{410,902},2.5f,0x5b6360,.54f);
  quad(deck(5.52f),{{1112,839},{1155,839},{1220,901},{1147,901}},above(0xc7c9c7,0xd6d2c7),.38f);
  line({1082,894},{1211,891},2.4f,0x686f67,.47f);
  sheet({{994,797},{1105,795},{1149,837},{1030,838}},above(0xbcc0ce,0x9ba6b0),.58f);
  sheet({{1014,838},{1055,838},{1113,899},{1069,900}},across(0x434d49,0x43514e),.54f);
  sheet({{491,814},{584,814},{567,839},{462,841}},above(0xb4bbc1,0x929ea7),.55f);
  sheet({{567,839},{591,837},{590,856},{567,885}},0x1a302d,.36f);
  sheet({{531,903},{567,859},{567,884},{548,904}},0x647176,.53f);
  line({944,642},{1220,900},1.35f,0x394644,.66f);
  // Dappled little mirror images of the interior tree near the camera.
  Rng g{5432113};
  for(P p:{P{1077,844},P{1103,852},P{1046,838},P{575,833},P{550,846}}){
   for(int k=0;k<194;k++){
    float h=g.sym(),v=g.sym();float t=p.y+v*17.f;
    float x=p.x+h*(13.f+v*12.f)-7.f*v;
    if(t<815||t>895)continue;
    leaf({x,t},1.65f,2.4f,g.sym(),0x324537,.19f);
   }
  }
 }
 void doors(){
  for(P pt:{P{350.4f,382.4f},P{1264.3f,373.8f},P{354.f,720.5f},P{1266.4f,711.5f}}){
   float x=pt.x,y=pt.y,s=(x>800?1.f:-1.f),k=(y<500?.35f:.9f);
   rect(x-4.6f,y-4,x+4.6f,y+4,0x0c100c,.97f);
   rect(x-.7f,y-1.8f,x+.9f,y+1.9f,0xa19c91,.64f);
   rect(x-.5f,y-2.5f,x+1.9f,y-1.1f,0x9c988d,.54f);
   rect(x+10*s-2.6,y-3,x+10*s+2.8,y+3,0x181815,.20f);
   for(float offset:{-55.f,-46.6f}){
    P t{x+s*19.8f,y+offset};
    leaf(t,2.f,3.9f,0.f,0x323c39,.51f);
    leaf({t.x+.5f,t.y+.2f},1.5f,2.9f,0.f,0xf5f7f7,.48f*k);
   }
  }
 }
};
}

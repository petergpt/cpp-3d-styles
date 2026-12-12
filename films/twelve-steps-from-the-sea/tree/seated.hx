// The back, sleeves, cuffs, hairline and tin are one pose. This is in People.
#include "face.hx"
void silverHead(const Held::Head&head){
  V neck=head.neck,x=head.x,y=head.y,z=head.z;
  auto p=[&](float a,float b,float c){return neck+x*a+y*b+z*c;};
  g.ell(p(0,.034f,0),{.053f,.088f,.052f},skin,20,x,y,z);
  profile(neck,x,y,z);
  g.ell(head.h+y*.005f-z*.012f,{.069f,.091f,.076f},{HAIR,0x423c36,17},36,x,y,z);
  for(float dir:{-1.f,1.f}){
   g.ell(p(dir*.075f,.118f,.017f),{.0095f,.028f,.016f},skin,22,x,y,z);
   g.ell(p(dir*.075f,.134f,.011f),{.0105f,.02f,.016f},skin,15,x,y,z);
   g.ell(p(dir*.084f,.101f,.014f),{.0026f,.0029f,.0028f},{METAL,0xb78046},11,x,y,z);
   V prev=p(dir*.073f,.139f,.111f);
   g.stick(p(dir*.081f,.135f,-.008f),prev,.0019f,Mat(METAL,0x69513a),8);
   for(int k=0;k<=36;k++){
    float theta=k*TAU/36;
    V q=p(dir*(.042f+.031f*cosf(theta)),.132f+.021f*sinf(theta),.111f);
    if(k)g.stick(prev,q,.00131f,Mat(METAL,0x5d3928),7);
    prev=q;
   }
  }
  g.curve(p(-.012f,.135f,.111f),p(-.008f,.145f,.118f),p(.008f,.145f,.118f),p(.012f,.135f,.111f),.0012f,.0012f,{METAL,0x75553c},9,4,0);
}
// Tapered sleeve sections turn with the forearm. The last section has a
// second return and a wet, slightly puckered topstitched edge.
void sleeve(const Held&pose,float d){
 V shoulder=pose.torso(d*.147f,.425f,-.004f);
 V wrist=pose.wrist(d);
 V delta=wrist-shoulder,to=unit(delta);
 float upper=.258f,lower=.223f,dist=delta.len();
 V reverse=unit(pose.across*(d*.21f)-Y*.72f-pose.forward*.6f);
 V bend=unit(reverse-to*dot(reverse,to));
 float reach=(sq(upper)-sq(lower)+sq(dist))/(2*dist);
 V elbow=shoulder+to*reach+bend*sqrtf(max(.0001f,sq(upper)-sq(reach)));
 V arm=unit(elbow-shoulder),fore=unit(wrist-elbow);
 V indent=unit(arm-fore);
 V l=mix(shoulder,elbow,.3f);
 V r=unit(pose.across-fore*dot(pose.across,fore)),normal=unit(cross(r,fore));
 V cuff=wrist-fore*.014f;
 Mat outer{COAT,0x275053,55},hem{COAT,0x214346,56},seam{COAT,0x385655,57};
 fmSweep({{shoulder-arm*.041f-pose.across*(d*.049f),.017f,.036f},{shoulder-arm*.021f-pose.across*(d*.023f),.047f,.054f},
  {shoulder,.064f,.077f},{l,.069f,.079f},{mix(shoulder,elbow,.617f),.068f,.07f},
  {elbow-arm*.049f,.063f,.066f},{elbow-arm*.031f,.062f,.071f},
  {elbow-arm*.026f,.069f,.074f},{elbow-arm*.014f,.059f,.065f},
  {elbow,.064f,.061f},{elbow+arm*.019f,.052f,.056f},
  {elbow+arm*.043f,.025f,.031f}},outer,pose.across,.0587f,2.39f*d,47,4);
 V q=elbow-fore*.045f;
 auto k=[&](float x){return mix(q,cuff,x);};
 fmSweep({{q,.021f,.026f},{k(.09f),.053f,.052f},{k(.17f),.062f,.063f},
  {k(.34f),.062f,.059f},{k(.439f),.066f,.062f},{k(.462f),.064f,.058f},{k(.51f),.06f,.057f},
  {k(.73f),.053f,.053f},{k(.78f),.055f,.054f},{k(.83f),.052f,.052f},{k(.886f),.047f,.05f},
  {k(.937f),.046f,.045f},{cuff,.043f,.043f}},outer,r,.057f,d*1.466f,51,4);
 auto add=[&](float z,float w,float h){return Ring{cuff+fore*z,w,h};};
 loft({add(-.023f,.048f,.047f),add(-.021f,.050f,.05f),add(-.002f,.046f,.047f),
       add(.006f,.045f,.046f),add(.008f,.043f,.043f),add(.009f,.032f,.029f)},
       hem,.027f,d*2.79f,46,r,normal,3);
 loft({add(-.004f,.0472f,.0474f),add(-.0029f,.0471f,.0472f)},seam,.026f,d*2.79f,46,r,normal,1);
 V palm=pose.p(d*104,73,-4);
 g.curve(cuff-fore*.052f,cuff-fore*.011f,palm+fore*.007f,pose.p(d*101,54,-3),.027f,.022f,
         {SKIN,0xa57560,501},10,26,.023f);
}
void elder(float t,bool rest=true){
 Held b(sec);
 auto p=[&](float x,float h,float f){return b.torso(x,h,f);};
 V x=b.across,z=b.forward;
 Mat m{COAT,0x284c4d,38};
 vector<Ring> shell={
  {p(0,-.017f,.008f),.174f,.128f},{p(0,.022f,.005f),.187f,.148f},
  {p(0,.064f,-.002f),.181f,.135f},{p(0,.124f,-.011f),.164f,.128f},
  {p(0,.157f,-.004f),.163f,.123f},{p(0,.181f,.004f),.152f,.119f},
  {p(0,.223f,.001f),.154f,.112f},{p(0,.303f,-.017f),.159f,.121f},
  {p(0,.368f,-.022f),.169f,.126f},{p(0,.411f,-.022f),.179f,.122f},
  {p(0,.438f,-.019f),.172f,.114f},{p(0,.459f,-.016f),.153f,.099f},
  {p(0,.476f,-.008f),.113f,.078f},{p(0,.499f,.009f),.073f,.062f}};
 fmSweep(shell,m,x,.051f,3.392f,78,5,false,true);
 // The raincoat folds back from the nape. The stand and the facing are
 // continuous. The return tapers into a dark lining inside the neckline.
 Mat collar{COAT,0x34585a,44};
 fmSweep({{p(0,.435f,-.004f),.123f,.111f},{p(0,.417f,-.024f),.133f,.127f},
        {p(0,.421f,-.031f),.134f,.126f},{p(0,.438f,-.029f),.132f,.119f},
        {p(0,.454f,-.021f),.123f,.112f},{p(0,.477f,-.011f),.106f,.097f},
        {p(0,.498f,-.003f),.086f,.082f},{p(0,.514f,.002f),.078f,.073f},
        {p(0,.521f,.003f),.076f,.071f},{p(0,.523f,.003f),.071f,.068f},
        {p(0,.515f,.006f),.069f,.064f},{p(0,.486f,.012f),.065f,.059f},
        {p(0,.473f,.012f),.05f,.049f},{p(0,.467f,.018f),.034f,.032f}},
        collar,x,.061f,5.93f,72,5,false,true);
 // The skirt of the coat folds over the far side of the wall. A pair of
 // shaped knee caps carry the forearms when she lets the box come to rest.
 for(float d:{-1.f,1.f}){
  V knee=b.pelvis+x*(d*.085f)+z*.327f+Y*.095f;
  V h=b.pelvis+x*(d*.079f)+Y*.08f;
  g.ell((knee+h)*.5f,{.091f,.085f,.236f},{COAT,0x1f4144,47},39,x,Y,z);
  g.ell(knee,{.091f,.083f,.091f},{COAT,0x224346,47},33,x,Y,z);
  V shin=knee+z*.025f-Y*.355f;
  loft({{shin,.046f,.052f},{shin+Y*.168f,.058f,.07f},{knee,.067f,.08f}},dark,.043f,d,24,x,z);
  sleeve(b,d);
 }
 V along=b.pelvis+z*.251f;
 vector<Vert> row(72);
 for(int j=0;j<55;j++){
  Vert prev,last;float u=j/54.f;
  for(int i=0;i<72;i++){
   float v=i/71.f,s=(v-.5f)*.382f;
   float ridge=.0083f*sine(25*v+6*u)+.004f*sine(51*v-8*u);
   ridge+=.0021f*sine(79*v+2.2f*u+.59f*sinf(17*u))-.0031f*pulse((v-.176f+.221f*u)*31.f);
   float crease=-.017f*pulse(s/.031f)-.028f*ss(.145f,.193f,abs(s));
   float drape=.198f*sq(ss(.727f,1,u));
   float edge=ss(.132f,.191f,abs(s));float h=.176f+ridge+crease-drape;
   h-=edge*(.054f+.031f*ss(.209f,.753f,u));
   float corner=ss(.704f,.992f,u);
   s*=1-.137f*sq(edge)-.076f*corner;
   float depth=.101f+u*.388f-.046f*sq(ss(.772f,1,u));
   V q=b.pelvis+x*s+Y*h+z*(depth-.048f*edge-.023f*corner*edge);
   V n=unit(Y-x*(.26f*cosf(25*v+6*u)+.086f*cosf(51*v-8*u)-edge*(s<0?-2.6f:2.6f))+z*ss(.68f,.907f,u)*4.5f);
   Vert a{q,n,{v,u}};
   if(j&&i)g.quad(last,row[i],a,prev,{COAT,0x28494a,49});
   last=row[i];row[i]=a;prev=a;
  }
 }
 // A low, hidden support in the shadow pass receives the same sleeve shadow
 // as the detailed tin. It stays inside the real rolled edge.
 g.brick(b.p(0,0,11.3f),b.tx*.066f,b.ty*.0401f,b.tz*.0107f,{BLACK,0x161914,933});
 Hands{g,b}.make();
 headStart=int(g.faces.size());silverHead(b.head);headEnd=int(g.faces.size());
 if(rest)umbrella({1.076f,1.216f,.289f},{-.655f,-.58f,.478f},.153f,1,true);
}

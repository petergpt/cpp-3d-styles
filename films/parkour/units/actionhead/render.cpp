#include "camera.hpp"
#include "hair.hpp"
// Three interior lighting rigs and a cool open skylight. Skin and silver
// hair respond differently to the warm stone bounce and the overhead source.
struct Light {V skin,hair,key;F contrast;};
Light dissolve(Light a,Light b,F t){
 return {mix(a.skin,b.skin,t),mix(a.hair,b.hair,t),mix(a.key,b.key,t).unit(),
         mix(a.contrast,b.contrast,t)};
}
Light lightAt(F f){
 const Light glass={{130,90,77},{110,108,104},{-.76f,-.55f,.2f},.23f};
 const Light shade={{118,85,79},{106,105,108},{-.55f,-.57f,.2f},.21f};
 const Light window={{148,116,102},{145,143,139},{-.54f,-.63f,.44f},.245f};
 const Light stone={{141,105,91},{112,104,99},{-.69f,-.62f,.30f},.2f};
 const Light well={{128,86,68},{109,97,84},{.73f,-.48f,.49f},.225f};
 const Light lobby={{153,110,94},{138,128,119},{.62f,-.47f,.47f},.21f};
 const Light apron={{173,136,123},{153,151,149},{.71f,-.46f,.47f},.218f};
 const Light sky={{110,83,73},{123,132,136},{.89f,-.34f,.17f},.34f};
 if(f<257){
  auto l=dissolve(glass,shade,smooth(144,171,f));
  return dissolve(l,stone,smooth(232,265,f)*.53f);
 }
 if(f<335){
  auto l=dissolve(window,stone,smooth(291,321,f));
  F fill=bell(f-297,10);
  l.skin+=V{14,17,19}*fill;
  l.key=(l.key+V{-.26f,.15f,.12f}*fill).unit();
  return l;
 }
 if(f<465){
  auto l=dissolve(well,lobby,smooth(364,400,f));
  l=dissolve(l,apron,smooth(402,439,f));
  F dim=smooth(444,464,f);
  l.hair=l.hair*(1-.05f*dim);
  l.skin=l.skin*(1-.08f*dim);
  return l;
 }
 auto l=sky;F descent=smooth(471,483,f);
 l.skin+=V{6,3,1}*descent;l.hair=l.hair+V{2,-10,-15}*descent;
 return l;
}
struct Projected{V p,col;};
struct Sample{F z=-10000;V c;uint8_t mat=0;};
struct Raster {
 int W,H,S,X,Y,w,h;
 vector<Sample> buf;
 vector<Projected> vp;
 Raster(int W,int H,int s,int x0,int y0,int x1,int y1):W(W),H(H),S(s),X(max(0,x0)),Y(max(0,y0)),w(max(0,min(x1,W)-X)*S),h(max(0,min(y1,H)-Y)*S),buf(w*h){}
 void triangle(const Projected&a,const Projected&b,const Projected&c,uint8_t tag){
  F dx=b.p.x-a.p.x,dy=b.p.y-a.p.y,ex=c.p.x-a.p.x,ey=c.p.y-a.p.y;
  F det=dx*ey-dy*ex;if(abs(det)<.0001f)return;
  int x0=max(0,(int)ceilf(min(a.p.x,min(b.p.x,c.p.x)))),x1=min(w-1,(int)floorf(max(a.p.x,max(b.p.x,c.p.x))));
  int y0=max(0,(int)ceilf(min(a.p.y,min(b.p.y,c.p.y)))),y1=min(h-1,(int)floorf(max(a.p.y,max(b.p.y,c.p.y))));
  if(x0>x1||y0>y1)return;
  F inv=1/det,du=ey*inv,dv=-dy*inv;
  for(int y=y0;y<=y1;y++){
   F u=((x0-a.p.x)*ey-(y-a.p.y)*ex)*inv;
   F v=((y-a.p.y)*dx-(x0-a.p.x)*dy)*inv;
   auto*r=&buf[y*w+x0];
   for(int x=x0;x<=x1;x++,r++,u+=du,v+=dv)if(u>=-.0001f&&v>=-.0001f&&u+v<=1.0001f){
    F z=a.p.z+(b.p.z-a.p.z)*u+(c.p.z-a.p.z)*v;
    if(z>r->z){r->z=z;r->c=a.col+(b.col-a.col)*u+(c.col-a.col)*v;r->mat=tag;}
   }
  }
 }
 void draw(const Mesh&mesh,const Camera&cam,int f){
  Light L=lightAt(f);F sc=W/1600.f;F size=cam.h*sc*S/232;
  const Expression e=Expression::at(f);
  // Inertia at the roots is small. The swept ends lift and settle again
  // between the palm plant, the turn and the final dive.
  F lift=2.9f*bell(f-278,6)-1.7f*bell(f-290,4)+2.25f*bell(f-308,6)
        +2.1f*bell(f-367,4)-2.8f*bell(f-393,3)+3.4f*bell(f-400,5)
        -1.6f*bell(f-410,4)+3.8f*bell(f-420,4)-1.7f*bell(f-426,3)
        +2.3f*bell(f-438,5)-2.2f*bell(f-445,3)+3.0f*bell(f-466,4);
  F drag=3.3f*e.air+1.5f*e.glance-2.8f*bell(f-294,8)-1.8f*bell(f-315,7);
  F turnLight=smooth(407,429,f)*smooth(465,459,f);

  vp.resize(mesh.v.size());
  int i=0;
  for(const auto&v:mesh.v){
   V local=v.p;
   bool hair=v.flexibility>.5f;
   if(hair){
    if(f>=465){
      // Shear the outer locks across the part in free fall.
      float wind=bell(f-468,6.7f)*smooth(-2,-67,local.y)*smooth(11,66,local.z);
      local.x+=wind*(8.1f+2.3f*cosf(.23f*local.x));
      local.y-=wind*(3.f+.053f*local.x);
    }
    F spring=smooth(10,92,v.p.z)*smooth(-100,-50,v.p.y);
    F nape=smooth(-28,-89,v.p.z)*smooth(-42,44,v.p.y);
    local+=V{drag*spring+1.5f*e.glance*nape,-lift*(spring+.36f*nape),
             1.25f*e.air*spring-1.9f*e.air*nape};
   }else local=mix(local,e.expression(local),.46f);
   if(f>=465 && local.z>57 && local.y>33 && local.y<97){
    // He pulls his lower lip in and tightens the left corner mid-fall.
    F pull=spot(local.x,local.y-61,26,11)*e.effort;
    local.x-=pull*(.19f*local.x+1.2f);
    local.y+=pull*(.075f*local.x-1.25f);
    local.z+=3.1f*pull;
   }
   local=runningProfile(f,local,hair);
   V p=cam.rotate(local),n=cam.rotate(v.n);
   F zoom=1.f/(1-p.z*cam.h/(232*1460));
   F x=((cam.x+.5f)*sc-X)*S-.5f+p.x*size*zoom;
   F y=((cam.y+.5f)*sc-Y)*S-.5f+p.y*size*zoom;
   F diffuse=n.dot(L.key);
   F rim=powf(sat(1-n.z),2);
   F scene=1+L.contrast*(.67f*diffuse-.25f-.32f*n.y)+rim*(hair?.056f:.03f);
   F gloss=v.spec*powf(sat(n.dot((L.key+V{0,0,1}).unit())),hair?6:15);
   if(!hair){
    if(f>=257){
     V global=cam.rotate(V{local.x*.9f,local.y*.76f,local.z-3}.unit());
     F lit=1+L.contrast*(.67f*global.dot(L.key)-.25f-.32f*global.y);
     scene=mix(scene,lit,f>=465?.28f:.395f);
    }
    scene*=1-.055f*smooth(40,98,local.y)-.07f*smooth(-25,-65,local.y);
   }
   if(hair&&f>=257&&f<465)scene*=.935f;
   if(hair&&f<257)scene*=.945f;
   V unit=hair?V{1/174.f,1/172.f,1/168.f}:V{1/162.f,1/121.f,1/103.f};
   V col=(hair?L.hair:L.skin)*v.albedo*unit*scene+gray(gloss*.83f);
   if(hair){
    // A cool edge from the glass and a warm, low skylight bounce,
    // with separate illumination for each side of the part.
    F face=smooth(28,77,local.z);
    F silver=smooth(-30,20,local.x)*face*smooth(12,-59,local.y);
    F temple=smooth(44,71,abs(local.x))*smooth(-69,-27,local.y);
    F under=face*smooth(-60,-30,local.y);
    col+=V{7,7,8}*silver+V{5,7,10}*temple-V{5,5,5}*under;
    F sideLight=smooth(248,259,f)*smooth(330,304,f);
    col+=sideLight*(V{19,17,14}*under+V{9,7,7}*silver-V{5,4,4}*temple);
    F backLight=smooth(405,414,f)*smooth(437,429,f);
    col+=backLight*V{7,8,9}*(.53f*temple+.45f*silver+.32f*under);
    if(f>=465)col+=V{12,13,15}*rim;
   }else{
    // The brow and the close-fitting temple cast soft contact shadows.
    F u=std::abs(local.x),x=local.x,y=local.y;
    F front=smooth(32,68,local.z);
    F browShadow=spot(u-26,y+4,19,8.5f);
    F furrow=spot(u-9,y+12,2.75f,12);
    F tear=spot(u-26,y-7+.15f*(u-27),16,3.4f);
    F fold=spot(u-19-.37f*(y-38),y-45,2.65f,13);
    F nose=spot(x+3,y-15,9,19)+.6f*spot(x+5,y-30,14,8);
    F eyeCorner=spot(u-45,y-5+.2f*(u-45),8,2);
    F brace=spot(u-22,y-60,10,5);
    F nearSide=spot(x-37,y-37,25,31);
    F chin=spot(x-3,y-81,27,15);
    F acting=.066f*furrow*(e.focus+e.brace)+.09f*browShadow*(.4f+e.focus)
             +.059f*tear*e.effort+.075f*fold*e.effort+.062f*eyeCorner*e.focus
             +.081f*brace*e.brace;
    col=col*(1-front*acting);
    // Bone and flesh reflect the window differently. Light breaks at the
    // ridge of the nose and rolls across the plane under the near eye.
    F browPlane=spot(u-30,y+8,15,4.6f);
    F outerPlane=spot(u-46,y-17,20,15);
    F downStage=smooth(351,376,f)*smooth(401,392,f);
    F bridge=spot(x-1,y-20,5,22);
    F fill=spot(x-22,y-15,27,34);
    col+=front*(V{7,6,5}*browPlane+V{3,4,4}*outerPlane
          +V{5,7,8}*chin+V{6,4,3}*bridge);
    col+=front*downStage*(V{9,6,5}*fill-V{6,5,4}*nose+V{6,4,3}*outerPlane);
    col+=front*turnLight*(V{3,3,2}*nearSide-V{5,3,1}*nose);
    // Transition to the neck under the mandible. This low warm bounce is
    // independent of the key light on the forward-facing cheek.
    F underside=smooth(53,93,y)*smooth(76,27,local.z);
    col=mix(col,col*V{.82f,.79f,.77f},underside);
    col+=V{4,.7f,0}*smooth(40,85,y)*turnLight;

    F cast=(f>=465?.13f:.066f)*smooth(47,71,u)*smooth(-52,-1,local.y)*smooth(47,16,local.y);
    cast+=.049f*smooth(-21,-53,local.y)*smooth(13,73,local.z)+.47f*(1-silverShadow(v.p))+.078f*front*spot(x-8,y+35,54,11);
    if(f>=465){
     F sidePlane=spot(x-39,y-19,29,54);
     F eyeSocket=spot(x+28,y-1,17,11);
     col+=V{14,12,11}*sidePlane - V{13,10,9}*eyeSocket;
     col+=V{19,15,13}*front*spot(u-26,y+7,16,4);
     col=col-V{5,4,3}*front*spot(u-24,y-1,14,9);
     col=col-V{8,6,5}*front*spot(u-21-.44f*(y-38),y-53,3.1f,18);
     col+=V{11,9,7}*front*spot(u-25-.44f*(y-38),y-51,3,16);
     col+=V{15,11,10}*front*spot(u-31,y-11+.017f*sq(u-28),17,3.2f);
     col=col-V{13,10,9}*front*spot(x+13,y-35,7,5);
     col+=V{8,6,6}*front*spot(x-3,y-15,5,20);
     // A steep shaft of skylight falls onto his right cheek and nose.
     F skylight=spot(local.x-41,local.y-7,33,59)+.25f*spot(local.x-4,local.y-28,13,9);
     cast-=.11f*skylight;
     cast+=.056f*spot(local.x+32,local.y,16,9);
     cast-=.045f*spot(local.x+26,local.y-21,14,8);
     cast+=.063f*spot(local.x+7,local.y-32,11,7);
     cast+=.33f*spot(local.x-33,local.y+49,19,14);
     cast+=.12f*spot(local.x+12,local.y+63,49,13);
    }
    col=col*(1-cast);
    col+=V{7.2f,6.4f,6.1f}*front*spot(u-32,y,21,19);
    col+=V{4,5.1f,5.4f}*spot(x+12,y-68,41,37);
    col+=V{3.4f,3.7f,3.8f}*spot(x-42,y-40,31,44);
    if(f>=465){
     col+=V{4.6f,3.9f,4.2f}*spot(x+21,y-20,34,47);
     col=col*(1.f-.21f*smooth(70,112,y)-.081f*spot(x+51,y-42,22,35));
     col+=front*V{9,8,6}*spot(x-21,y-32,18,31);
    }
    // Warm translucency at the nostrils and a cool catch at the eyelid.
    F bridgeRim=spot(x+5,y-20,4.9f,18);
    F alar=spot(u-11,y-34.8f+.045f*(u-11),9,4.3f);
    F lower=spot(u-31,y-8+.012f*sq(u-28),13.5f,3.f);
    F temple=spot(u-53,y+5,8,22);
    F underEye=spot(u-24,y-8,12,7);
    col+=front*(V{9,3,2}*alar+V{4,5,6}*lower-V{6,4,3}*temple);
    col+=turnLight*front*(V{11,7,5}*bridgeRim-V{9,8,6}*underEye);
    col+=front*V{5,1,0}*spot(x,y-32,12,8);
    F stall=smooth(374,380,f)*smooth(398,390,f);
    col+=stall*front*(V{6,5,4}*spot(x-12,y-11,48,65)
         +V{6,5,4}*spot(u-29,y+8,19,5)-V{6,5,4}*spot(u-30,y+15,17,3));
    // The pale stairwell kicks cool light up into the new profile.
    col+=turnLight*front*(V{2,4,6}*spot(x-35,y-42,19,21)
                -V{4,3,3}*spot(x-22,y-13,12,6));
    if(f>=376 && f<465){
     F profile=smooth(406,425,f);
     F keyCheek=spot(local.x-38,local.y-31,26,23);
     F jawFill=spot(local.x-34,local.y-64,32,15);
     col+=V{8,7,6}*((.33f+.32f*profile)*keyCheek+1.02f*jawFill);
    }

   }
   // The diffuse light from the courtyard wraps the orbital ridge.
   // Suppress the indoor specular hotspot as he passes the white wall.
   F bank=inBank(f);
   if(bank>0){
     if(hair){
       F root=smooth(-74,0,local.y);
       col=mix(col,(col-V{155,152,150})*.89f+V{151,147,144}
                +V{9.5f,8.2f,9.8f}*root,bank);
       F behind=smooth(9,-48,local.z);
       F temp=spot(local.x-63,local.y+15,42,49)*smooth(-19,18,local.z);
       col=col-V{20,22,19}*temp*bank;
       F hairRoot=smooth(-19,-75,local.y);
       F frontTuft=smooth(38,89,local.z)*smooth(11,-31,local.y);
       F memory=local.y-6.f*sinf(.046f*local.x+2.2f)+.5f*sinf(local.x*.17f);
       col+=V{1,1,1}*frontTuft*bank*(12.f*bell(memory+56,4.f)-23.f*bell(memory+62,4.25f)
              +15.f*bell(memory+68,4.2f)-16.f*bell(memory+73,5.8f));
       col+=V{4,4.9f,5}*smooth(416,424,f)*smooth(436,428,f)*hairRoot;
       col=col-V{5,6,4}*bank*smooth(3,-75,local.z)*smooth(-94,13,local.y);
       col=mix(col,V{156,152,150},.19f*bank*smooth(-16,-79,local.z));
       col+=bank*V{4,5,5}*hairRoot*behind;
       // Individual brow hairs are darker and much finer than scalp hair.
       if(v.flexibility>.5f&&v.albedo.x<96&&local.y>-29&&local.z>48){
          col=mix(col,V{109,80,67}+(v.albedo-V{61,52,47})*.31f,bank*.84f);
       }
       F tip=spot(local.x-3,local.y+47,58,33)*smooth(37,87,local.z);
       F wave=local.y+.11f*local.x+4*sinf(.066f*local.x-.4f);
       col+=bank*tip*(V{25,24,23}*(.7f*sinf(.38f*wave)+.26f*sinf(.88f*wave))-
            V{14,13,15}*smooth(-55,-24,local.y));
     }else{
       F orbit=spot(abs(local.x)-27,local.y,27,17)*smooth(18,68,local.z);
       F front=smooth(20,76,local.z);
       F jaw=spot(local.x-31,local.y-71,41,22);
       V bounce={154,117,104};
       V daylight=(col-V{165,127,117})*V{.59f,.61f,.60f}+bounce;
       daylight+=V{9,7,6}*orbit+V{8,8,6}*jaw;
       F socket=spot(abs(local.x)-29,local.y+3,15,4.7f)*front;
       // Near-eye catchlight stays separated from the crease in the brow.
       daylight=daylight-V{7,8,6}*socket;
       F rim=spot(abs(local.x)-28,local.y+10,19,5)*front;
       daylight+=V{22,18,16}*rim;
       F brows=spot(abs(local.x)-28,local.y+21,22,9)*front;
       daylight+=V{22,17,15}*brows;
       if(v.material==Eye){
         // Keep the pupil, sclera and the sky reflected in the cornea
         // distinct, even in a long horizontal exposure.
         F sclera=smooth(55,104,v.albedo.x);
         daylight=mix(V{54,39,30},V{131,113,100},sclera);
         daylight+=V{71,78,85}*smooth(144,235,v.albedo.x);
       }
       F ear=spot(abs(local.x)-71,local.y-9,14,30)*smooth(51,9,local.z);
       daylight+=V{10,-2,-1}*ear;
       daylight=daylight-V{8,2,4}*spot(local.x-37,local.y-29,26,27)*front;
       daylight=daylight-V{11,9,9}*spot(local.x-1,local.y-57,14,6.4f)*front;
       daylight+=V{4,-3,-4}*spot(local.x,local.y-34,18,13)*front;
       daylight+=V{4,2,1}*(1-front);
       F nearCorner=smooth(417,423,f)*smooth(435,429,f);
       daylight+=V{4,5,4}*nearCorner;
       F stubble=spot(local.x-23,local.y-72,39,25);
       daylight+=V{3,4,3}*stubble;
       // Small, warm bounce on the bottom of the ear, with the rear
       // cheek in shade. Keep the lower lip separate from the mouth.
       daylight+=V{5,3,1}*spot(local.x-63,local.y-27,19,18);
       daylight+=V{3,3,2}*spot(local.x-6,local.y-71,20,9);
       daylight+=V{4,-2,-3}*spot(local.x-7,local.y-34,20,14)*front;
       daylight=daylight-V{4,5,4}*spot(local.x-14,local.y-42,21,8)*front;
       col=mix(col,daylight,bank);
     }
   }
   vp[i++]={{x,y,p.z},col};
  }
  for(const auto&t:mesh.tri)triangle(vp[t.i],vp[t.j],vp[t.k],t.part);
 }
 void resolve(vector<uint8_t>&pixels,bool labels){
  auto pack=[](float x){return uint8_t(clamp((int)(x+.5f),0,255));};
  for(int j=0;j<h/S;j++)for(int i=0;i<w/S;i++){
   int count=0; V c={};int mat[5]{};
   for(int yy=0;yy<S;yy++){
    auto*row=&buf[(j*S+yy)*w+i*S];
    for(int xx=0;xx<S;xx++)if(row[xx].mat){
     count++;c+=row[xx].c;mat[row[xx].mat]++;
    }
   }
   if(count==0)continue;
   c=c/count;
   int ix=((j+Y)*W+i+X)*4;
   pixels[ix]=pack(c.x);pixels[ix+1]=pack(c.y);pixels[ix+2]=pack(c.z);pixels[ix+3]=labels?int(max_element(mat,mat+5)-mat):pack(255.f*count/(S*S));
  }
 }
};
int main(int argc,char**argv){
 if(argc<5)return 1;int W=atoi(argv[1]),H=atoi(argv[2]),first=atoi(argv[3]),count=atoi(argv[4]);
 if(W<=0||H<=0||first<0||count<0||first+count>554)return 1;
 bool labels=argc>=6&&argv[5][0]=='m';
 Mesh hair=sweptHair();
 vector<uint8_t> pixels((size_t)W*H*4);
 for(int f=first;f<first+count;f++){
  const Camera c=actionCamera(f);
  fill(pixels.begin(),pixels.end(),0);
  if(c.h>0){
   // Every visible head uses the same skull, ears, follicles, eyelids,
   // teeth and hair. Change only performance, perspective and room light.
   Mesh mesh;
   auto move=Expression::at(f);
   modelling::Face face(0);
   auto& e=face.E;
   e.end=false;
   e.q=mouthDrop(f)+1.7f*breath(f)+.74f*move.effort;
   e.smile=-.11f*move.effort+.04f*move.air;
   e.round=.11f*move.effort+.3f*move.fall;
   e.wide=27.6f-3.f*move.fall-1.8f*move.brace;
   e.brow=.087f*move.brow-.16f*move.focus;
   e.clench=.64f*move.effort+.24f*move.focus+.13f;
   e.alert=move.alarm*.7f+.21f*move.air;
   e.eye=move.open*(6.07f+inBank(f)*2.2f);
   e.look=move.gazeX; e.up=move.gazeY-.21f+inBank(f)*2.58f;
   e.breath=breath(f);e.blink=0;
   e.teeth=.16f*move.air;
   face.draw(mesh);
   // An upward angle sees the compressed underside of the brow and chin.
   // A cubic fold at the jaw angle moves with the masseter under load.
   for(auto& q:mesh.v){
    auto&p=q.p;
    p.z-=1.58f*move.effort*spot(p.x,p.y-74,21,20);
    p.x*=1+.018f*move.effort*smooth(14,67,p.y);
   }
   F sc=W/1600.f;F r=c.h*sc*.77f+4;
   int S=(c.h*sc<80?4:(c.h*sc<230?3:2));
   Raster rbuf(W,H,S,c.x*sc-r,c.y*sc-r,c.x*sc+r,c.y*sc+r);
   rbuf.draw(mesh,c,f);
   rbuf.draw(hair,c,f);
   rbuf.resolve(pixels,labels);
  }
  if(fwrite(pixels.data(),1,pixels.size(),stdout)!=pixels.size())return 4;
 }
 return 0;
}

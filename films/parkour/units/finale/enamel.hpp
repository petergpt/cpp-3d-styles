#pragma once
// Included in the modelling namespace. All four lip boundaries, the tooth
// rows, the tongue and the interior of the mouth are separate surfaces.
// The cutting edges of the front teeth stay with the maxilla. The lower
// incisors move with the chin and tongue, even when neither lip parts.
inline void Face::talk(Mesh&m)const{
 const F w=E.wide,air=E.q;
 const auto &s=voice;
 auto back=[&](F x){
    return depth(x,lip(x))-1.18f+6.35f*s.purse*bell(x,18)-.042f*air;
 };
 auto span=[&](F x){return sat(1.f-sq(x/w));};
 if(air>.04f){
  // The oral vestibule is deepest behind the upper teeth. Dark buccal
  // recesses persist at the corners even in the widest smile.
  m.grid(135,36,Skin,[&](F u,F v){
    F x=w*(2*u-1),y=top(x)+gap(x)*v;
    F z=back(x)-3.43f*span(x)*sinf(pi*v)-.25f;
    F corner=smooth(.53f,1.f,abs(x/w));
    V c=mix(V{28.f,10.f,14.f},V{87,46,45},smooth(.26f,.91f,v));
    c+=V{42,22,18}*(corner*bell(v-.73f,.24f)*s.cheek);
    c+=V{16,11,12}*spot(x,v-.86f,23,.18f);
    return Node{{x,y,z},{},c*(.94f-.27f*corner),0};
  });
  // The tongue rises in "Next", recedes for the stops, then cups
  // forward for "Mac". The median sulcus and the rim catch the bounce.
  F tongueWidth=w*(.55f+.172f*s.tongue);
  m.grid(103,30,Skin,[&](F u,F v){
    F a=u*2-1,x=a*tongueWidth+1.2f-2.81f*s.tongue;
    F h=gap(x);
    F y0=(.82f-.607f*s.tongue)+.313f*sq(a)+.033f*bell(x,2.8f)+.024f*a;
    y0+=(.119f*s.cheek-.18f*s.tongue)*bell(x+12,11);
    F t=mix(sat(y0),1.f,v),y=top(x)+h*t;
    F crest=sinf(pi*v)*span(x),z=back(x)-1.54f+1.38f*crest+.18f*bell(x-4,8);
    F sun=smooth(.03f,.99f,v)*(.65f+.35f*s.tongue)+.077f*bell(v-.62f,.19f);
    V c=mix(V{51.f,23.f,25.f},V{134,74,72},sun);
    c+=V{13,8,7}*texture(.28f*x,.41f*y);
    c+=gray(2.5f*texture(x*1.15f,y*1.4f)+9*bell(v-.58f,.05f));
    c+=V{28,19,16}*spot(x+7,v-.69f+.14f*a,9.6f,.097f);
    c+=V{39,31,27}*(s.tongue*spot(x+10,v-.71f-.22f*a,9,.27f));
    c+=V{11,10,11}*(s.tongue*spot(x-7,v-.24f+.18f*a,5,.42f));
    c+=V{17,16,14}*spot(x+8,v-.66f+.22f*a,10.5f,.039f);
    c=c*(1-.18f*spot(x-11,v-.84f,6,.3f));
    c=c*(1-.097f*bell(x-.2f*v,1.72f)*bell(v-.69f,.35f)-.18f*sq(a));
    return Node{{x,y,z},{},c,3.2f};
  });
  // Different widths for central and lateral incisors, canines and
  // premolars. Rounded shoulders and occlusion soften their boundaries.
  static constexpr F roots[]={0,7.96f,14.27f,19.61f,23.18f,26.05f,29.58f};
  for(int side:{-1,1})for(int j=0;j<6;j++){
    if(roots[j]>=w || s.incisor<.022f)continue;
    m.grid(17,15,Skin,[&](F u,F v){
      F shoulder=abs(u-.5f)*2;
      F x=side*mix(roots[j],min(w,roots[j+1]),u)-.17f;
      F a=abs(x)/w,A=sat(1.08f-1.52f*sq(a));
      F ridge=s.up+s.incisor+.67f-.34f*sq(x/17)-.032f*x-.81f*powf(shoulder,5.8f)
          +(j==0?.24f:j==1?-.36f:j==2?.28f:-.095f)+pr(j,side)*.179f;
      F height=std::clamp(ridge-top(x),0.f,gap(x)*.969f);
      F y=top(x)+v*height;
      F z=back(x)+.39f+.94f*(1-sq(shoulder))+.16f*sinf(pi*v);
      F soft=.73f+.27f*smooth(0.f,.38f,v);
      F rim=.069f*bell(v-.76f,.25f)-.048f*bell(v-.995f,.066f);
      F distal=side<0?1.f:0.f;
      F arch=.61f+.058f*distal-.082f*s.cheek*distal+.051f*s.cheek*(1-distal);
      F arc=1.f-smooth(arch,arch+.212f,a);
      // Back teeth disappear in the shadow of the cheek. The cold
      // window is on his left, and the first incisors miss its reflection.
      F key=.896f+.081f*smooth(-4.f,10.f,x)+.099f*spot(x-6,v-.59f,10,.49f);
      F value=(.736f+.264f*A)*(soft+rim)*(.997f-.215f*powf(shoulder,6))*(1-.019f*j);
      F warm=.957f+.088f*s.cheek+.026f*pr(j+4,side);
      V c=(V{180,158,139}+gray(2.9f*pr(side,j)))*(value*warm);
      c+=V{12,13,14}*spot(u-.51f,v-.65f,.165f,.25f)*A;
      c=c*(1-.19f*spot(x+12,v-.41f,13,.67f)+.046f*pr(j,side*2));
      c+=V{12,8,6}*spot(x-12,v-.58f,4.8f,.29f);
      c=mix(V{37,16,14},c*(key*(1.f-.17f*s.press)),arc);
      return Node{{x,y,z},{},c,3.9f};
    },side<0);
  }
  if(s.lower>.01f)for(int side:{-1,1})for(int j=0;j<5;j++){
    m.grid(13,10,Skin,[&](F u,F v){
      F x=side*((j+u)*4.1f-.11f),t=abs(2*u-1),r=1-smooth(9,19.2f,abs(x));
      F rise=s.lower*(4.86f+.42f*r-.31f*sq(sq(t))+.164f*pr(side,j))*(.53f+.47f*r);
      rise*=1-.38f*s.tongue+.12f*s.press;
      F h=min(gap(x)*.365f,rise*r);
      F tongueEdge=s.tongue*smooth(.14f,.27f,s.lower);
      h+=tongueEdge*1.28f*bell(x+9.7f,5.7f);
      F y=bottom(x)-h*(1-v)-.11f;
      F z=back(x)+.119f+.31f*(1-t*t)+.061f*sinf(pi*v);
      F shade=(.53f+.43f*r)*(.94f-.213f*v-.164f*powf(t,6));
      V c=mix(V{112,64,57},V{193,157,138}*shade,smooth(.46f,2.18f,h));
      F glint=smooth(.082f,.285f,s.lower)*s.tongue;
      c+=V{37,29,22}*(glint*spot(x+9,v-.3f,6.3f,.41f));
      return Node{{x,y,z},{},c,3.f};
    },side<0);
  }
 }
 // A moist inner edge, then a soft roll outside it. Contract at the
 // corner rather than leaving a uniform outline around the open mouth.
 for(int sign:{-1,1})m.grid(145,16,Skin,[&](F u,F v){
   F x=(u*2-1)*w,a=abs(x)/w;
   F edge=sign<0?top(x):bottom(x);
   F breadth=(sign<0?4.34f:5.67f)*(.47f+.53f*span(x))*(1+.36f*s.purse);
   F y=edge+sign*(v*breadth-.04f);
   F z=back(x)+1.93f+1.78f*sinf(v*pi*.85f)+.99f*v+.31f*span(x)-.36f*(sign>0)
       -.062f*(sign>0)*air;
   F crease=smooth(.66f,.98f,a);
   F wash=smooth(.015f,.91f,v);
   V c=sign<0?V{143,92,81}:V{155,100,94};
   c+=V{2,-2,0}*bell(x,15);
   c=c*(.854f+.174f*v+.034f*texture(x*.65f,y*.53f));
   F highlight=spot(x+1.8f,v-.52f,13.64f,.195f);
   if(sign>0)c+=V{10,9,9}*highlight;
   c=mix(c,dermis(x,lip(x)+sign*(2.f+5.f*v),1),.96f*wash);
   c=c*(1.f-.264f*crease*(1-v));
   c+=V{5,-1,1}*s.press*bell(v-.41f,.41f);
   c+=V{3,4,5}*spot(x-11,v-.53f,13,.4f);
   if(sign>0){
    F v0=.29f+.09f*sinf(.29f*x);
    c+=V{22,21,20}*spot(x+8,v-v0,12.5f,.126f);
    c+=V{6.2f,2.1f,.9f}*texture(x*1.29f,y*.18f);
    c+=V{2.1f,-3.9f,-1.3f}*spot(x+1,v-.46f,26,.32f);
   }
   c=c*(1.f-.073f*spot(x+14,v-.47f,10,.72f));
   c+=V{16,9,7}*(s.purse*bell(v,.4f));
   c+=V{15,11,11}*(s.phrase*spot(x-12,v-.44f,8,.34f));
   c+=V{18,14,11}*(s.awe*spot(x+8,v-.51f,15,.42f));
   z+=s.awe*1.8f*bell(x,14)*bell(v-.4f,.61f);
   if(sign<0)c+=V{3.4f,-4.3f,-2.2f}*spot(x-1,v-.46f,14,.4f);
   if(sign>0)c+=V{24.4f,16.3f,12.1f}*s.tongue*spot(x+7,v-.19f,16,.32f);
   if(sign>0)c+=V{29,22,20}*(spot(x+6,v-.32f,6.2f,.11f)+.73f*spot(x-10,v-.29f,3,.12f));
   return Node{{x,y,z},{},c,4.2f};
 },sign<0);
 // The inner lip remains a thin dark seam on "b" and "m".
 F seal=1-smooth(.05f,3.4f,air);
 if(seal>.003f)m.grid(127,6,Skin,[&](F u,F v){
    F x=(u*2-1)*w,y=top(x)+gap(x)*.5f+(v-.5f)*seal*1.16f;
    V c=mix(V{77,40,39},V{119,76,72},abs(2*v-1));
    return Node{{x,y,back(x)+3.15f},{},c,1.3f};
 });
}

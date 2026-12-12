// The lower garment is cut to the same cuff and malleolus measurements
// as the shoe insert. Raise and settle each cuff from the motion of that
// ankle. Continue through the bend to the thigh with a single surface.
V trouser(const Pace&a,int sign,const Pace&late,const Pace&prior){
 Shoe shoe=a.foot(sign);
 V ankle=shoe.ankle,hip=a.joint(sign),knee=kneeOf(a,sign);
 V shin=unit(knee-ankle),thigh=unit(hip-knee),outer=a.x*sign;
 Mat slacks{CLOTH,0x2c3533,21},edge{CLOTH,0x232c2d,22},hose{CLOTH,0x23282a,23};
 loft({{ankle-shin*.027f,.028f,.033f},{ankle,.031f,.034f},{ankle+shin*.012f,.032f,.034f},
       {ankle+shin*.034f+a.z*.003f,.0255f,.028f},{ankle+shin*.065f,.026f,.03f},
       {ankle+shin*.127f-a.z*.003f,.033f,.041f}},hose,.025f,3.f+sign,22,a.x,a.z,2,true);
 V then=late.foot(sign).ankle,before=prior.foot(sign).ankle;
 V trailing=then-ankle,impulse=(before-then)+(ankle-then);
 float drag=.022f*tanhf(dot(trailing*.145f-impulse*.128f,a.z)/.022f);
 V delay=a.z*drag+a.x*(.22f*dot(trailing,a.x))+Y*(.37f*trailing.y-.192f*impulse.y);
 float travel=.5f*dot(ankle-before,a.z);
 float flex=ss(.985f,.866f,dot(shin,thigh));
 float bend=dot(knee-ankle,a.z),bearing=ss(-.084f,.154f,bend);
 float ankleLean=ss(.02f,.2f,-shoe.roll);
 float foldForce=.52f*bearing+.39f*flex+.34f*shoe.settle;
 constexpr int n=32,low=43,last=low+5;
 auto cloth=[&](int i,int j){
  float v=i/float(low),alpha=j*TAU/n,ca=cosf(alpha),sa=sinf(alpha);
  float hem=.0371f+.0022f*sign+.0034f*sinf(3*alpha+sign*.62f)+.0029f*sa-.0049f*ca
            +.0044f*flex+.0025f*ankleLean-.0038f*shoe.settle+.043f*travel*(.44f+.48f*ca)-.002f*shoe.pressure;
  float near=Pace::gauss(v*4.3f);
  float h=i<=low?mix(hem,.508f,v)+.0031f*sinf(5*alpha-2.2f*v)*near:.508f+.0524f*(i-low);
  float crease=h-.019f*ca-.017f*sa+.0081f*sinf(3*alpha+.46f*sign)+.012f*(bearing-.4f)*ca+.037f*travel;
  float fold=.0083f*Pace::gauss((crease-.107f)*50)-.0071f*Pace::gauss((crease-.133f)*56)
            +.0044f*Pace::gauss((crease-.161f-.009f*ca)*39);
  fold*=(.56f+.48f*foldForce+.39f*shoe.settle)*(.76f-.29f*ca+.16f*sa);
  float diagonal=h+.024f*ca+.007f*sinf(4*alpha+.74f*sign)-.005f*ankleLean+.008f*shoe.settle;
  fold+=(.0037f*Pace::gauss((diagonal-.078f)*101)-.0026f*Pace::gauss((diagonal-.088f)*87))
        *(.44f+.32f*sa*sign+.25f*ankleLean+.44f*shoe.settle);
  // Opposed diagonal folds gather behind the kneecap. The front goes
  // into tension and smooths as she leans on that leg.
  float seat=h-.371f-.023f*sign*sa+.008f*ca;
  float slack=ss(.68f,-.51f,ca)*(.47f+.72f*flex);
  fold+=slack*(.0078f*Pace::gauss((seat+.03f)*47)-.0074f*Pace::gauss(seat*57)
               +.005f*Pace::gauss((seat-.026f)*48));
  float angle=alpha+.29f*v+.082f*sinf(2.4f*v+.68f*sign)+near*(.66f*travel-.045f*bearing)*sign;
  float drape=.0038f*cosf(4*angle+.77f*sign)+.0031f*sinf(7*angle-h*13)
             +.0016f*cosf(11*angle+8*h+sign)+.0034f*Pace::gauss(sa*6.4f);
  float calf=Pace::gauss((h-.245f)/.079f);
  float cap=Pace::gauss((h-.374f)/.052f);
  float radius=.0503f+.0062f*ss(.113f,.23f,h)+.0032f*Pace::gauss((h-.067f)*18)
             +.0052f*calf-.0034f*Pace::gauss((h-.317f)*23)+.0037f*cap+.0231f*ss(.383f,.746f,h);
  radius+=fold+drape*(1-.51f*flex*cap*ss(-.2f,.85f,ca))-.002f*bearing*ca+.0027f*flex*near;
  float d=h-Pace::shin,half=.044f,w=sat((d+half)/(2*half)),soft=d>half?d:half*w*w;
  V centre=ankle+shin*h+(thigh-shin)*soft;
  V axis=unit(mix(shin,thigh,w)),across=unit(a.x-axis*dot(axis,a.x)),forward=unit(cross(across,axis));
  V pos=centre+forward*(ca*radius*1.064f-.0102f*calf+.004f*cap)+across*(sa*radius*.927f);
  pos+=near*(delay+outer*.0017f+a.z*(.0027f*ca-.002f*foldForce));
  pos.y+=near*(.82f*dot(shin,a.z)*ca+.62f*dot(shin,a.x)*sa)*radius;
  return pos;
 };
 vector<Vert> mesh((last+1)*n);
 auto at=[&](int i,int j)->Vert&{return mesh[i*n+(j+n)%n];};
 for(int i=0;i<=last;i++)for(int j=0;j<n;j++)at(i,j)={cloth(i,j),{},{j/float(n),i/float(last)}};
 for(int i=0;i<=last;i++)for(int j=0;j<n;j++){
  V around=at(i,j+1).p-at(i,j-1).p,along=at(min(last,i+1),j).p-at(max(0,i-1),j).p;
  at(i,j).n=unit(cross(around,along));
 }
 for(int i=0;i<=last;i++)for(int j=0;j<n;j++){
  auto left=at(i,j),right=at(i,j+1);right.uv.x=(j+1)/float(n);
  if(i){
   auto old=at(i-1,j+1);old.uv.x=right.uv.x;
   g.quad(at(i-1,j),old,right,left,i==1?edge:slacks);
   if(j==(sign==1?n/4:3*n/4))g.stick(at(i-1,j).p,left.p,.0013f,edge,4);
  }else{
   V end=ankle+shin*.108f;
   g.quad(left.p,right.p,mix(right.p,end,.94f),mix(left.p,end,.94f),edge);
   g.stick(left.p,right.p,.0012f,edge,4);
  }
 }
 slipper(shoe,sign);
 return knee;
}

// The two folded ribbon ends follow the hair, with a slight catch from the
// breeze. A rolled edge on the silk catches the sun on the outside bend.
void hairBow(V centre,V x,V y,V z,float scale){
 Mat cloth(CLOTH,0xc82315,63),shadow(CLOTH,0x71170e,63),fold(CLOTH,0xe73d22,63);
 auto p=[&](V at){return centre+(x*at.x+y*at.y-z*at.z)*(scale*.001f);};
 for(int side:{-1,1}){
  float d=side;
  float lift=.55f*sinf(sec*1.16f+.462f*d)+.25f*sinf(sec*2.176f+.71f*d);
  for(int item=0;item<2;item++){
   auto panel=[&](float u,float v){
    float b=2*v-1;
    if(!item){
     float curve=sinf(PI*u),depth=1-cosf(TAU*u);
     float width=4.03f+7.15f*curve;
     float crush=1.57f*sinf(b*5.76f+u*1.66f)*sq(1-curve)+.742f*sinf(1.3f+4*b);
     V c={d*(4.45f+(35.61f+d*1.32f)*powf(max(0.f,curve),.713f)),2.17f+(6.37f+d*5.16f)*curve,
          1.7f+4.f*depth+8.1f*sinf(TAU*u)};
     c.y+=b*width+1.96f*sinf(TAU*u+1.87f*d);
     c.x-=b*(1.53f*d+2.15f)*curve;
     c.z+=crush+1.46f*sq(b)+.45f*lift*curve;
     return p(c);
    }
    float w=5.94f+1.72f*ss(.15f,.867f,u);
    float end=ss(.88f,1,u)*(6.36f*(1-abs(b))+.83f*b);
    V c={d*(4.38f+20.3f*u+5.59f*u*u)+lift*u*u*3.74f,
         -3.48f-u*(64.f-6.4f*d)+end,1.29f+6.41f*ss(.02f,.627f,u)};
    c.x+=b*w+.76f*sin(u*7.31f)*d;
    c.y+=d*b*2.1f;
    c.z+=2.27f*sinf(3.61f*u+1.58f*d+1.17f*b)-1.29f*sq(b)+1.47f*lift*u*u;
    return p(c);
   };
   vector<Vert> last(13);int steps=item?23:36;
   for(int j=0;j<=steps;j++){
    float u=j/float(steps);Vert prev,old;
    for(int i=0;i<=12;i++){
     float v=i/12.f;V at=panel(u,v);
     V tangent=panel(min(1.f,u+.003f),v)-panel(max(0.f,u-.003f),v);
     V across=panel(u,v+.011f)-panel(u,v-.011f);
     Vert q{at,unit(cross(tangent,across)),{v,u}};
     if(j&&i)g.quad(old,last[i],q,prev,(i==1||i==12)?fold:!item&&u>.61f?shadow:cloth);
     old=last[i];last[i]=q;prev=q;
    }
   }
  }
 }
 g.ell(p({0,0,8.73f}),V{.0081f,.0076f,.0075f}*scale,cloth,20,x,y,z);
 g.ell(p({.88f,0,9.34f}),V{.0056f,.0089f,.0068f}*scale,shadow,21,x,y,z);
}

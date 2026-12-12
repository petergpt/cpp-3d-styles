// Worn hands over wet enamel. All the small-scale variation follows the grip.
V fingers(Mat m,P uv,V p,V n,V view,float ao,float direct)const{
 V q=held->local(p);
 float x=abs(q.x),y=q.y,z=q.z;
 bool nail=m.id==561;
 float grain=N(q*4.13f);
 float soft=fb(q*.183f,4);
 float local=N(q*1.379f);
 V base=m.a;
 float glint=.061f;
 float open=m.id>=580?uv.x:1.f;
 float l=dot(V{x,y,z}-Palm::thumbBase(),Palm::thumbAxis());
 float b=dot(V{x,y,z}-Palm::thumbBase(),Palm::thumbX());
 float fine=fb(q*.617f,3);
 if(nail){
  float a=uv.x,v=uv.y;
  float cuticle=pulse((v-.045f-.012f*sq(a))/.044f);
  float tip=ss(.891f,.964f,v+.045f*sq(a)+.014f*local);
  float edge=ss(.751f,1,abs(a));
  float moon=ss(.26f,.121f,v+.377f*sq(a));
  base=mix(base,V{.801f,.662f,.581f},.369f*moon);
  base+=V{.076f,.118f,.108f}*tip;
  base*=.986f-.114f*edge-.149f*cuticle+.021f*N(a*21,v*2.13f);
  n=unit(n+held->tx*(.026f*N(a*43.1f+4.f,2.1f*v))+
            held->tz*(.072f*cuticle+.018f*local));
  glint=.089f;
 }else{
  float finger=ss(29.f,40.f,z)*ss(21.f,12.f,abs(b));
  float g=l-.031f*sq(b)+.196f*local+.091f*sinf(1.23f*b);
  float line=pulse((g-1.41f)/.579f)+.71f*pulse((g+1.14f-.23f*b)/.523f)+.5f*pulse((g+3.17f)/.456f);
  line*=finger*(.726f+.297f*local);
  float tip=ss(2,14,l)*finger;
  float joint=ss(113,89,x)*ss(3,10,z)*pulse((y+20.73f-.24f*z+fine*.32f)/6.72f);
  float creases=ss(.169f,.84f,-N(q.x*.402f+q.z*.273f,1.76f*y+.67f*local+.34f*soft))*joint;
  float dots=ss(.527f,.742f,soft+.179f*local-.133f*fine);
  float r=x-92.f-.206f*y+3.29f*sinf(.069f*y+.113f*z)+.81f*soft;
  float vein=(pulse(r/1.22f)+.56f*pulse((r+7.3f-.29f*y)/.96f))*ss(9.3f,33,y)*ss(12,18,z);
  float wrinkles=N(q.x*.41f+.84f*q.y,1.3f*q.z-.66f*q.x+.623f*soft);
  float weather=.067f*soft+.034f*local+.029f*grain+.024f*wrinkles;
  base*=.976f+weather-.128f*line-.121f*creases-.189f*dots-.039f*vein;
  base+=V{.037f,-.02f,-.019f}*(tip+.77f*line+.55f*joint);
  base+=V{-.049f,.019f,.017f}*vein;
  n=unit(n+held->tx*(.037f*grain+.038f*local)+held->ty*(.044f*wrinkles+.024f*soft));
  glint*=.86f+.32f*local+.41f*weather;
 }
 V sun=unit(held->vec(-.59f,-.51f,1));
 if(grip){
  float gate=ss(3.92f,2.92f,sec);
  ao*=1-.361f*gate*(1-grip->ao(p,n,.023f));
  direct=mix(direct,grip->light(p,n),gate);
 }
 float heat=held->heat;
 float pool=ss(-.52f,.64f,fb(q.x*.027f+.4f*sec,y*.039f+z*.021f,3));
 float hemi=.26f+.74f*sat(dot(n,held->tz)*.729f+.241f);
 float edge=sq(1-sat(dot(view,n)));
 float glow=sat(dot(n,sun)*.625f+.392f)*(.48f+.52f*direct);
 float contact=.402f+.598f*open;
 V cool=mix(V{.463f,.492f,.555f},V{.826f,.882f,.935f},hemi);
 V hot=V{.432f,.286f,.13f}*(heat*(.534f+.366f*pool));
 V col=base*(cool+hot*glow)*(.689f+.311f*ao)*(.742f+.309f*glow)*contact;
 col+=V{.173f,.061f,.026f}*((.23f+.54f*heat)*edge*ao*open);
 col+=V{.061f,.023f,.011f}*((1-open)*ao);
 float fresnel=p8(sat(dot(n,unit(view+sun))));
 col+=mix(V{.631f,.801f,.83f},V{1,.747f,.504f},heat)
        *(glint*(.39f*fresnel+1.071f*fourth(fresnel))*(.39f+.61f*direct)*contact);
 return col;
}

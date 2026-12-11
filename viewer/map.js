// The field lives in world coordinates. A radial projection curves the entire
// field, including the texture inside each tile. The globe has actual longitude,
// latitude, occlusion and a rotatable camera. Both use the same spring response.
const previewHeart=$('#previewHeart'),mapEl=$('#map'),lens=$('#lens'),mapReadout=$('#locate'),lensVideo=$('#lens video');
const packets=@@flow.json@@;
const clamp=(x,a,b)=>Math.max(a,Math.min(b,x)),mix=(a,b,s)=>a+(b-a)*s;
const PI=Math.PI,TAU=2*PI;
const cubic=t=>t*t*(3-2*t);
const noise=(i)=>{let n=Math.imul(i+37823,0x45d9f3b);n=Math.imul(n^n>>>16,0x45d9f3b);return ((n^n>>>16)>>>0)/4294967296};
const mapActive=()=>isMap&&!mapPanel.hidden&&!current&&!document.hidden;
const universe=looks.map((x,i)=>({
 x,tex:x.id,i,salt:noise(i+40),rng:noise(i+520),phase:TAU*noise(i+971),fx:.5,
 px:0,py:0,gx:0,gy:0,gz:-1,ax:1,ay:0,bx:0,by:1,c:1,s:0,skew:1,w:1,h:1,rr:.11,
 alpha:0,dim:1,bend:0,wx:0,wy:0,ww:1,wh:1,spin:0,lat:0,lon:0,cx:0,cy:0,z:0,
 dx:0,dy:0,vx:0,vy:0,roll:0,vr:0,rise:0,velocity:0,lift:0,touch:0,last:null,
 screenW:0,screenH:0,awake:false,sequence:0,group:null,offset:0
}));
const nodesById=new Map(universe.map(n=>[n.x.id,n]));
let mw=0,mh=0,mx=0,my=0,ratio=1,invX=0,invY=0,base=1,mag=1,uMax=18,home=1,ox=0,oy=0;
let form='globe',motion=!reduced.matches,field=[],visible=[],groupings=[],bounds=null,aspectKey=0;
let orbRadius=0,orbit=0,elev=0,angularVelocity=0,tiltVelocity=0,globeSeat=1;
let lensDepth=.54,focal=Math.sqrt(1-lensDepth*lensDepth),twist=0,spring=0;
const centerScale=()=>focal/(1-lensDepth);
let anim=null,drawing=false,transition=0,transitionMs=1,previousTime=0,sceneTime=0,visited=false,inMotion=false;
let hovered=null,selected=null,focusNode=null,skimNode=null,hoverChange=0,lastAction=0,holdMotion=0,dragTime=0,seed=0;
let pointer={x:0,y:0,t:0,dx:0,dy:0,nx:0,ny:0,over:false},kickX=0,kickY=0,biasX=0,biasY=0,glanceX=0,glanceY=0;
const pointers=new Map();
// Distinguish the part of the screen a gesture is aimed at from the
// last cursor position. Wheel and touch both deliberately dismiss hover.
let detailAim=null;
function aimAt(x,y,ts){
 detailAim={x,y,t:ts,id:hitNode(x,y)?.tex}
}
let panStart=null,gesture=null,inertiaX=0,inertiaY=0,touchBlock=false;
const clamp01=t=>clamp(t,0,1);
// A handful of matches should all face the viewer, never sit on the far side.
const globe=()=>form==='globe'&&field.length>=24;
const safeTop=()=>mw<720?74:92;
const safeBottom=()=>mw<720?82:104;
function valueAt(x,y){return 1/Math.sqrt(1+(x*invX)**2+(y*invY)**2)}
function unbend(x,y){
 const dx=x-mx,dy=y-my,k=1/Math.sqrt(Math.max(.10,1-(dx*invX)**2-(dy*invY)**2));
 return [dx*k,dy*k]
}
function adjustForm(){
 for(const b of $$('[data-form]'))b.setAttribute('aria-pressed',b.dataset.form===form);
 document.body.dataset.surface=form;
 $('#resetMap').title=globe()?'Fit globe (0)':'Fit all (0)';
 const touch=matchMedia('(pointer: coarse)').matches;
 $('#hint').firstChild.nodeValue=globe()?'Drag to rotate ':'Drag to explore ';
 $('#hint').lastChild.nodeValue=motion&&!reduced.matches&&field.length>1?(touch?' Pinch to zoom · Hold to preview':' Scroll to zoom · Shake to shuffle'):(touch?' Pinch to zoom':' Scroll to zoom');
}
function switchForm(next,reset=true){
 form=next;adjustForm();hideLens();selected=null;closePickers();
 if(!isMap){changeMode(true);return}
 if(reset)mapArrange(true);
}
function mapSize(){
 if(!mapActive())return;
 // Back and Escape can restore the canvas while its parent is still scaling.
 // Use layout pixels so the return animation never becomes the new viewport.
 const w=mapEl.clientWidth,h=mapEl.clientHeight;
 if(!w||!h)return;
 const r=Math.min(3,devicePixelRatio||1,Math.sqrt(6800000/(w*h)));
 if(w===mw&&h===mh&&ratio===r)return;
 const first=!mw;mw=w;mh=h;mx=w*.5;my=h*.5;ratio=r;
 invX=1/Math.max(w*.78,h*.57);invY=1/Math.max(h*.91,w*.55);
 Surface.resize(Math.round(w*r),Math.round(h*r));
 if(visited&&!first){
  const prevMag=mag,prevOffset=[ox,oy];hideLens();computeLayout();
  mag=clamp(prevMag,1,uMax);[ox,oy]=prevOffset;avoidVoid();anim=null;repaint()
 }
}
function getBounds(nodes){
 let x0=1e6,y0=1e6,x1=-1e6,y1=-1e6;
 for(const t of nodes){
  x0=Math.min(x0,t.wx-t.ww*.51);x1=Math.max(x1,t.wx+t.ww*.51);
  y0=Math.min(y0,t.wy-t.wh*.51);y1=Math.max(y1,t.wy+t.wh*.51)
 }
 return {x0,x1,y0,y1,w:x1-x0,h:y1-y0,cx:(x1+x0)/2,cy:(y1+y0)/2}
}
const poolCache=new Map();
function packRegion(count,ratio=1,bubbles=false){
 let kind=bubbles?'bubbles':'drift',h=bubbles?1:.605;
 const q=clamp(Math.round((ratio*h)*20)/20,.33,3.25);
 const key=kind+'/'+q;
 let all=poolCache.get(key);
 if(!all){
  const row=packets[kind];
  all=[];
  for(let j=0;j<row.length;j+=3){
   let x=row[j]*.001,y=row[j+1]*.001,r=row[j+2]*.001;
   const a=x/Math.sqrt(q),b=y*Math.sqrt(q);
   all.push({x,y:y*h,w:r*2,h:r*2*h,d:Math.hypot(a,b)+r*.62,angle:Math.atan2(b,a),roll:noise((j+14)*7)})
  }
  all.sort((p,t)=>p.d-t.d);
  poolCache.set(key,all)
 }
 return all.slice(0,count)
}
function visuallySort(slots,items){
 const result=new Array(slots.length);
 const part=(ids,els)=>{
  if(ids.length<=1){if(ids.length)result[ids[0]]=els[0];return}
  let l=Infinity,r=-l,t=l,b=-l;
  for(const i of ids){let {x,y}=slots[i];l=Math.min(l,x);r=Math.max(r,x);t=Math.min(t,y);b=Math.max(b,y)}
  let dim=(r-l>=b-t)?0:1,key=dim?'y':'x';
  ids.sort((a,b)=>slots[a][key]-slots[b][key]);
  els.sort((a,b)=>a.x.visual.place[dim]-b.x.visual.place[dim]||a.i-b.i);
  const mid=els.length>>1;
  part(ids.slice(0,mid),els.slice(0,mid));part(ids.slice(mid),els.slice(mid))
 };
 part(slots.map((_,i)=>i),items.slice());
 return result
}
function arrangeSeats(dots,nodes){
 let ss=dots,collection=nodes;
 if(!scores&&!pivot){
  if(plan==='visual')collection=visuallySort(ss,nodes);
  if(plan==='colour'){
   const neutral=nodes.filter(n=>n.x.visual.hue>=360).length;
   const core=ss.slice(0,neutral),ring=ss.slice(neutral);
   ring.sort((a,b)=>(a.angle+TAU*1.306-a.d*.035)%TAU-(b.angle+TAU*1.306-b.d*.035)%TAU);
   ss=ring.concat(core)
  }
 }
 for(let i=0;i<nodes.length;i++){
  const t=collection[i],s=ss[i];
  t.wx=s.x;t.wy=s.y;t.ww=s.w*1.046;t.wh=s.h*1.046;
  t.spin=form==='bubbles'?0:(s.roll-.5)*.082
 }
}
function globeLayout(){
 const n=field.length;
 const rings=Math.max(1,Math.round(Math.sqrt(n*PI*.446))),den=Array.from({length:rings},(_,i)=>Math.sin(PI*(i+.5)/rings));
 lensDepth=clamp((n-26)/245,.12,.545);focal=Math.sqrt(1-lensDepth*lensDepth);
 const sum=den.reduce((a,b)=>a+b,0);let k=0,acc=0;
 const loc=[];
 for(let j=0;j<rings;j++){
  acc+=den[j];
  const nCol=Math.round(n*acc/sum)-k,lat=PI*((j+.5)/rings-.5);
  if(!nCol)continue;
  for(let i=0;i<nCol;i++){
   const lon=(i+(j%2)*.46+.23*Math.sin(j*2.1))*TAU/nCol;
   loc.push({lat,lon,x:Math.sin(lon)*Math.cos(lat),y:Math.sin(lat),depth:Math.cos(lon)*Math.cos(lat),w:Math.cos(lat)*TAU/nCol*.945,h:PI/rings*.91});
   k++;
  }
 }
 if(!pivot&&(plan==='colour'||plan==='name'||(plan in kinds)))loc.sort((a,b)=>a.lon-b.lon);
 else loc.sort((a,b)=>b.depth-a.depth);
 for(let i=0;i<n;i++){
  let z=loc[i],t=field[i];
  t.lon=z.lon;t.lat=z.lat;t.ww=z.w;t.wh=z.h;t.spin=0;
 }
 base=Math.max(30,Math.min(mw*(mw<620?.456:.43),(mh-82-(terms.value||subset||!$('#labels').hidden?65:0))*.435));
 globeSeat=Math.min(1,TAU/Math.sqrt(n*8.3));
 // At the front of the globe the camera magnifies a tile as well.
 const wide=loc.map(t=>Math.max(t.w,t.h*16/9)).sort((a,b)=>a-b)[Math.floor(n*.95)];
 const natural=1200/(base*centerScale()*wide*ratio);
 uMax=Math.max(1,Math.min(natural,30,Math.max(2,mw*.92/(globeSeat*base*centerScale()*.72))));home=1;
}
function computeLayout(){
 if(!field.length)return;
 for(let i=0;i<field.length;i++){
  const n=field[i];n.group=null;n.tex=n.x.id+(viewingExample(n.x)?'+':'');n.sequence=i
 }
 groupings=[];
 if(globe()){
  globeLayout();bounds=null
 }else{
  const aspect=mw/Math.max(186,mh-130);
  if(!bundleGroups(aspect)){
   const dots=packRegion(field.length,aspect,form==='bubbles');
   arrangeSeats(dots,field)
  }
  bounds=getBounds(field);
  const vw=Math.max(90,mw-50),vh=Math.max(90,mh-safeTop()-safeBottom()-(terms.value?38:0));
  base=Math.max(1,Math.min(vw/bounds.w,vh/bounds.h,Math.min(232,mw*.38)));
  if(field.length<=6){
   const largest=Math.max(...field.map(t=>t.ww));
   base=Math.min(vw/bounds.w,vh/bounds.h,Math.min(610,mw*.85)/largest)
  }
  // Derive zoom from the authored film and the actual crops. The old
  // 520 CSS-pixel *unit* could stretch one bubble to 5,900 source pixels.
  if(groupings.length)base=1;
  const spans=field.map(t=>Math.max(t.ww,t.wh*16/9)*ratio).sort((a,b)=>a-b);
  const large=spans[Math.floor(.90*spans.length)];
  const target=Math.sqrt(mw*mh/(form==='bubbles'?168:106))*(mw<675?1.18:1);
  const unit=Math.min(clamp(target,54,168),mw*.214,635/large);
  home=groupings.length?1:clamp(unit/base,1,52);
  uMax=clamp(1320/(base*large),home,95)
 }
 placeLabels();
}
function rememberPositions(){
 const ts=performance.now();
 for(const t of universe){
  if(t.awake&&t.alpha>.01)t.last={x:t.px,y:t.py,w:t.w*Math.hypot(t.ax,t.ay),h:t.h*Math.hypot(t.bx,t.by),rr:t.rr,dim:t.dim,a:t.alpha,ang:Math.atan2(t.ay,t.ax),b:t.bend,org:t.gx,ord:t.gy,n:t.gz};
  else t.last=null;
  t.awake=false;t.rise=0;t.velocity=0;t.lift=0;t.touch=0;t.dx=t.dy=t.vx=t.vy=t.roll=t.vr=0
 }
 return ts
}
function mapArrange(reset=true,shuffle=false){
 if(!mapActive())return;
 mapSize();if(!mw)return;
 const old=visited,oldFlow=field;
 if(old&&!reset&&!shuffle&&field.length===arranged.length&&field.every((t,i)=>t.x===arranged[i])){repaint();return}
 const ts=rememberPositions();
 const previousGlobe=globe();
 clearMotion();hideLens();selected=null;focusNode=null;
 field=arranged.map(x=>nodesById.get(x.id));
 adjustForm();
 computeLayout();
 if(reset||!old||previousGlobe!==globe()){
  const focused=!!scores||pivot||subset||classics||[...choice.values()].some(v=>v.size);
  const fit=focused||groupings.length||['visual','colour','bright','name','scale'].includes(plan)||canvasRoute&&location.hash==='#canvas';
  if(!globe()){
   mag=fit?1:home;
   ox=fit?bounds.cx:0;oy=fit?bounds.cy:0
  }else{mag=home;orbit=0;elev=pivot||plan==='number'||plan==='shuffle'?field[0]?.lat||0:0}
 }else{mag=clamp(mag,1,uMax)}
 avoidVoid();
 transition=(!reduced.matches&&motion)?ts:0;
 transitionMs=old?(terms.value?385:865):555;inMotion=!!transition;
 visited=true;lastAction=ts;previousTime=0;
 Surface.prime();
 repaint()
}
function clearMotion(){anim=null;transition=0;inMotion=false;inertiaX=inertiaY=angularVelocity=tiltVelocity=0}
function mapExit(){
 clearMotion();hideLens();visited=false;selected=null;panStart=gesture=null;pointers.clear()
}
function mapReturn(id){
 if(!mapActive())return;
 mapSize();hideLens();selected=null;lastAction=performance.now();
 const t=nodesById.get(id);if(t&&field.includes(t)&&(!t.awake||t.px<10||t.px>mw-10||t.py<10||t.py>mh-10))bringTo(t,false);
 mapEl.focus({preventScroll:true});repaint()
}
function avoidVoid(){
 if(globe()){elev=clamp(elev,-PI/2+.004,PI/2-.004);return}
 if(!bounds)return;
 if(mag<=1.002){ox=bounds.cx;oy=bounds.cy;return}
 const q=base*mag;
 const padX=Math.min(bounds.w*.475,mw*.265/q),padY=Math.min(bounds.h*.475,mh*.265/q);
 ox=clamp(ox,bounds.x0+padX,bounds.x1-padX);
 oy=clamp(oy,bounds.y0+padY,bounds.y1-padY);
 if(mag>1.12&&!groupings.length&&field.length>15){
  const a=(ox-bounds.cx)/(bounds.w*.493),b=(oy-bounds.cy)/(bounds.h*.493),r=Math.hypot(a,b);
  if(r>1){ox=bounds.cx+(ox-bounds.cx)/r;oy=bounds.cy+(oy-bounds.cy)/r}
 }
}
function repaint(){
 if(!mapActive()||drawing)return;
 drawing=true;requestAnimationFrame(frameMap);
}
// Largest stretch of the projected texture, accounting for crop, shear
// and the actual display scale. Use the same value for drawing and loading.
function projectedPixels(t){
 const a=t.ax,b=t.ay,c=t.bx,d=t.by,k=a*d-b*c,s=a*a+b*b+c*c+d*d;
 return Math.max(t.w,t.h*16/9)*Math.sqrt((s+Math.sqrt(Math.max(0,s*s-4*k*k)))*.5)*ratio
}
function basis(t){
 // Jacobian of the curved projection for precise pointing and canvas fallback.
 let a=1,b=0,c=0,d=1;
 const g=t.bend;
 if(t.gz>-.5){
  a=mix(1,t.a11,g);b=t.a21*g;c=t.a12*g;d=mix(1,t.a22,g)
 }else{
  const x=t.gx,y=t.gy,f=valueAt(x,y),m=f*f*f*g;
  a=mix(1,f,g)-m*(x*invX)**2;d=mix(1,f,g)-m*(y*invY)**2;b=-m*x*y*invX*invX;c=-m*x*y*invY*invY
 }
 t.ax=a*t.c+c*t.s;t.ay=b*t.c+d*t.s;t.bx=(-a*t.s+c*t.c)*t.skew;t.by=(-b*t.s+d*t.c)*t.skew;
 t.demand=projectedPixels(t);
 // Soften the final few percent of the zoom instead of over-stretching
 // the source in a circular crop, a front-facing tile or a shuffle.
 if(t.demand>944&&t.lift<.9){
  const capped=1024-80*Math.exp((944-t.demand)/80);
  t.w*=capped/t.demand;t.h*=capped/t.demand;t.demand=capped
 }
 t.screenW=Math.abs(t.ax*t.w)+Math.abs(t.bx*t.h);t.screenH=Math.abs(t.ay*t.w)+Math.abs(t.by*t.h)
}
function frameMap(time){
 drawing=false;
 if(!mapActive()||!mw)return;
 const dt=previousTime?clamp((time-previousTime)*.001,.001,.0333):.016;previousTime=time;
 const flowing=motion&&!reduced.matches,now=time*.001;
 if(flowing)sceneTime+=dt;
 ballStep(dt,flowing);
 moveCamera(time,dt);
 const oldAimX=glanceX,oldAimY=glanceY;
 const ease=1-Math.exp(-5*dt);
 const respond=flowing&&!panStart&&pointer.over;
 glanceX+=((respond?pointer.nx:0)-glanceX)*ease;
 glanceY+=((respond?pointer.ny:0)-glanceY)*ease;
 const q=mag*base,free=!globe(),wave=(free&&flowing)?Math.min(1,.14+Math.max(0,mag-1)*.5):0;
 const phase=transition?clamp01((time-transition)/transitionMs):1;
 const entering=transitionMs===555,shift=cubic(phase);
 if(phase>=1){transition=0;inMotion=false}
 const lightWind=wave*clamp(q/88,.3,1.45);
 const sx=glanceX*lightWind,sy=glanceY*lightWind;
 // Slow the idle movement without changing playback or dragging speed.
 // At close range the projection magnifies every oscillation as well.
 const axis=sceneTime*(free?1:.88),bloom=pulsePhase(time);
 const mixing=transition&&transition===shuffleAt;
 const springScale=clamp(1.28/mag,.10,1),readyHover=!!(focusNode||skimNode);
 const sway=.88*springScale;
 const cr=Math.cos(elev),sr=Math.sin(elev);
 orbRadius=globe()?q:100;
 // Soft torsion lets the caps lag the equator during a flick. It dies
 // out independently so the tiles settle without changing the pick ray.
 if(!free&&flowing){
  const aim=clamp(-angularVelocity*.043,-.14,.14);
  spring+=dt*((aim-twist)*132-16*spring);twist+=spring*dt
 }else twist=spring=0;
 const cx=mx,cy=my+(mag<1.2&&terms.value?18:0);
 let settle=false,hot=focusNode,warm=0;
 // Compute the unperturbed surface first. A swell is shared by nearby pieces.
 for(const t of field){
  const engaged=t===hot;
  const touchTarget=skimNode===t&&!engaged?1:0;
  if(Math.abs(touchTarget-t.touch)>.002){
   t.touch=flowing?mix(t.touch,touchTarget,1-Math.exp(-dt*(touchTarget?26:16))):touchTarget;settle=true
  }else t.touch=touchTarget;
  let lift=t.rise,target=engaged?1:0;
  if(Math.abs(lift-target)>.0004||Math.abs(t.velocity)>.004){
   if(flowing){
    const a=Math.min(1/60,dt*.5);
    for(let h=0;h<2;h++){
     const v=(target-lift)*(engaged?368:259)-t.velocity*(engaged?31:25);
     t.velocity+=a*v;lift+=a*t.velocity
    }
    settle=true
   }else{lift=target;t.velocity=0}
  }else{lift=target;t.velocity=0}
  t.rise=lift;t.lift=clamp01(lift);
  let w=t.ww*q,h=t.wh*q,angle=t.spin,bend=1;
  let x,y,shade=1,alpha=1,rad=form==='bubbles'?1:clamp(18/(h+64),.075,.19);
  if(free){
   let dx=(t.wx-ox)*q,dy=(t.wy-oy)*q;
   const m=(.61+t.salt*.64);
   const tx=axis*.86+t.phase;
   dx+=lightWind*(10*Math.sin(axis*.53+t.wy*.32)+3*m*Math.cos(tx+t.wx))-(t.ww*5+10)*sx;
   dy+=lightWind*(8*Math.cos(axis*.67+t.wx*.29)+3*m*Math.sin(tx*.8+t.wy*.8))-(t.ww*4+10)*sy;
   if(flowing&&(shakeEnergy>.01||mixing)){
    const energy=Math.min(1,shakeEnergy),lateral=Math.min(74,w);
    dx+=lateral*(bloom*.22*Math.sin(tx)+.19*eddyX*m+.23*energy*Math.cos(tx*3));
    dy+=lateral*(bloom*.25*Math.cos(tx)+.19*eddyY*m+.23*energy*Math.sin(tx*3));
   }
   const f=valueAt(dx,dy);
   t.gx=dx;t.gy=dy;t.gz=-1;
   x=cx+dx*f;y=cy+dy*f;
   shade=clamp(.985-.97*(1-f)+.012*t.ww,.4,1);
   if(flowing){
    let breath=1+.018*wave*Math.sin(t.phase+axis*1.1);
    w*=breath;h*=breath;angle+=wave*(.026*Math.cos(tx*.92)+sy*.019-sx*.012)
   }
  }else{
   // Project an exact patch of latitude / longitude. These partial
   // derivatives are shared with picking and the 2D fallback renderer.
   const skew=Math.sin(t.lat-elev);
   const rate=.82+t.rng*.64;
   const clock=axis*rate+t.phase;
   const drift=(.020*Math.sin(axis*.94+5.3*t.lat)+.010*Math.cos(axis*1.34+7.5*t.lat)+.012*glanceX*skew)/mag;
   const satellite=Math.sin(clock*1.69), lateral=Math.cos(clock*1.25+t.phase);
   const bob=Math.sin(axis*1.37+t.lon*3+t.lat*4), ripple=Math.cos(axis*1.5+t.lon*2-t.lat*4.1);
   const co0=Math.cos(t.lat),energy=shakeEnergy*springScale;
   const slip=(.07*(t.salt-.5)+sway*(.082*lateral+.094*bob+.047*eddyX*satellite))*t.ww/Math.max(co0,.25);
   const lat=clamp(t.lat+t.wh*(.14*(t.rng-.5)+sway*(.25*ripple+.10*satellite+.16*eddyY*lateral)),-1.562,1.562);
   const u=t.lon+orbit+twist*skew*skew+drift+slip;
   const co=Math.cos(lat),l=Math.sin(lat),a=Math.sin(u),b=Math.cos(u),v=b*co;
   const nx=a*co,ny=l*cr-v*sr,nz=v*cr+l*sr;
   const k=1/(1-lensDepth*nz),f=k*focal,edge=(nz-lensDepth)*k;
   // A small standing wave moves across neighbours. Independent radial travel
   // gives the limb of the ball its broken, lively silhouette.
   const rim=1-clamp01(edge);
   const tide=.36*bob+.25*ripple+.39*satellite;
   const loose=rim*rim*(.48+.56*t.rng),spread=1+Math.abs(nx)*.48;
   const radial=1+springScale*(.028*tide+loose*spread*(.100*tide+.195*(t.salt-.39)+.069*lateral)+bloom*(.34+t.salt*.34));
   const scale=.888+.126*(t.rng-.5)+sway*(.048*satellite+.052*tide);
   const recoil=energy*(1+.4*satellite);
   const jitter=Math.sin(clock*3.75);
   t.gx=u;t.gy=lat;t.gz=co;t.z=nz+.034*(t.salt-.5);
   const dx=-a*cr*k*lensDepth,dy=(-l*b*cr+co*sr)*k*lensDepth;
   t.a11=f*(b+nx*dx);t.a21=f*(a*sr+ny*dx);
   t.a12=f*(-l*a+nx*dy);t.a22=f*(co*cr+l*b*sr+ny*dy);
   const inertia=.08+.30*t.salt+.15*rim;
   x=cx+nx*q*f*radial+w*springScale*(inertia*-eddyX+.44*recoil*jitter);
   y=cy+ny*q*f*radial+h*springScale*(inertia*-eddyY+.53*recoil*Math.cos(clock*4.5));
   alpha=clamp01((edge+.33)/.416);
   shade=clamp(.51+.54*clamp01(edge)+.083*tide,.37,1);
   const salt=(t.salt-.5);
   angle+=springScale*(.115*salt+.054*lateral+.19*rim*satellite+recoil*.33*jitter+eddyY*.084*inertia);
   // Let tiles peel away from the tangent at grazing angles, instead of
   // vanishing edge-on. The same bend factor feeds projection and hit-testing.
   bend=clamp(.91-rim*rim*(.415+.1*t.salt)-.10*recoil,.32,1);
   w*=scale;h*=scale;
   rad=clamp(.20+rim*.30+.07*salt,.15,.54)
  }
  t.skew=1;t.bend=bend;
  t.landing=phase<1&&free?Math.max(w,h*16/9)*ratio*valueAt(t.gx,t.gy):0;
  if(phase<1){
   const lag=mixing?0:t.salt*.13;
   const k=clamp01((phase-lag)/(1-lag));
   const v=mixing?1-(1-k)**3:1-(1-k)**3*(1+1.85*k);
   const old=t.last;
   if(old){
    const turn=Math.sin(k*PI)*(mixing?whirl*(.12+t.rng*.087):(.085+t.rng*.11));
    const dx=x-old.x,dy=y-old.y;
    x=old.x+v*dx-turn*dy;y=old.y+v*dy+turn*dx;
    w=mix(old.w,w,v)*(1-.24*Math.sin(PI*k));h=mix(old.h,h,v)*(1-.24*Math.sin(PI*k));
    alpha=mix(old.a,alpha,v);shade=mix(old.dim,shade,v);rad=mix(old.rr,rad,v);angle=mix(old.ang,angle,v)+turn;
    t.bend=v*bend
   }else{
    let kick=1-(1-k)**3*(1-1.5*k);
    const r=mixing?1.25:entering?.86:.51;
    x=mix(mx,x,r+(1-r)*kick);y=mix(my,y,r+(1-r)*kick);
    w*=.35+.65*kick;h*=.35+.65*kick;alpha*=Math.min(1,k*3.7);
   }
  }
  t.cx=x;t.cy=y;t.w=w;t.h=h;t.angle=angle;t.rr=rad;t.alpha=alpha;t.dim=shade;
  if(engaged)warm=t.lift
 }
 // Inflate the hovered tile in place. Spread the surrounding pieces by
 // distance from its original footprint and use a damped spring on release.
 let focusW=0,focusH=0,fx=0,fy=0,extent=0;
 if(hot){
  const baseW=hot.w*(free?1:Math.min(centerScale(),Math.sqrt(Math.abs(hot.a11*hot.a22-hot.a12*hot.a21))));
  focusW=Math.min(1024/ratio,mw*.86,Math.max(112,(mh-162)*1.7778),Math.max(Math.min(355,mw*.232),Math.min(280,mw*.63),baseW*1.055));
  focusH=focusW*.5625;
  fx=clamp(hot.cx,focusW*.5+11,mw-focusW*.5-11);fy=clamp(hot.cy,focusH*.5+Math.min(72,mh*.13),mh-focusH*.5-Math.min(84,mh*.15));
  extent=Math.max(0,(focusW-baseW*.88)*.49)
 }
 visible.length=0;
 const step=dt*.5,hasWake=respond&&(Math.abs(kickX)+Math.abs(kickY)>.03);
 for(const t of field){
  let dx=0,dy=0,tilt=0,shrink=0;
  const focus=t===hot;
  let x=t.cx,y=t.cy,w=t.w,h=t.h,angle=t.angle;
  if(hot&&!focus&&t.alpha>.02){
   const ax=x-hot.cx,ay=(y-hot.cy)*1.48;
   const r=Math.max(2,Math.sqrt(Math.sqrt(ax**4+ay**4)));
   const envelope=clamp01(1-Math.max(0,r-hot.w*.47)/(focusW*1.43));
   const f=envelope*envelope*(free?.85:.46)*Math.min(1,warm*1.7);
   dx=extent*ax/r*f+(fx-hot.cx)*f;
   dy=(extent*.62+7)*ay/r*f+(fy-hot.cy)*f;
   tilt=.04*ax/r*f;
   shrink=.12*f*warm;
   t.dim*=1-.17*f*warm
  }
  if(hasWake&&!focus){
   const ax=x-pointer.x,ay=y-pointer.y;
   const reach=clamp01(1-(ax*ax+ay*ay)/122500);
   if(reach>0){
    const f=reach*reach*(free?1:.66*springScale);
    dx+=f*(kickX*.47+ax*.053);dy+=f*(kickY*.52+ay*.064);
    tilt+=f*(kickY*ax-kickX*ay)*.000014
   }
  }
  if(flowing){
   if(Math.abs(dx-t.dx)+Math.abs(dy-t.dy)+Math.abs(t.vx)+Math.abs(t.vy)+Math.abs(tilt-t.roll)+Math.abs(t.vr)>.006){
    for(let h=0;h<2;h++){
     t.vx+=step*((dx-t.dx)*225-t.vx*18);t.dx+=t.vx*step;
     t.vy+=step*((dy-t.dy)*225-t.vy*18);t.dy+=t.vy*step;
     t.vr+=step*((tilt-t.roll)*178-t.vr*13);t.roll+=t.vr*step;
    }
    settle=true
   }
  }else{t.dx=dx;t.dy=dy;t.roll=tilt;t.vx=t.vy=t.vr=0}
  x+=t.dx;y+=t.dy;angle+=t.roll;
  if(focus){t.fw=focusW;t.fh=focusH;t.tx=fx-hot.cx;t.ty=fy-hot.cy}
  if(t.lift>.0001&&t.fw){
   x+=t.tx*t.lift;y+=t.ty*t.lift;
   w=mix(w,t.fw,t.rise);h=mix(h,t.fh,t.rise);
   t.rr=mix(t.rr,.097,t.lift);angle*=1-t.lift;t.bend*=1-t.lift;t.dim=mix(t.dim,1,t.lift)
  }
  const inset=(1-shrink)*(1+.066*t.touch);
  t.px=x;t.py=y;t.w=w*inset;t.h=h*inset;t.c=Math.cos(angle);t.s=Math.sin(angle);
  t.dim=mix(t.dim,1,t.touch*.51);
  t.awake=false;
  if(t.alpha<=.008||x+w*1.75<0||x-w*1.75>mw||y+h*2<0||y-h*2>mh)continue;
  basis(t);
  if(x+t.screenW*.74<0||x-t.screenW*.74>mw||y+t.screenH*.76<0||y-t.screenH*.76>mh)continue;
  t.awake=true;
  if(!focus)visible.push(t);
 }
 kickX*=Math.exp(-11*dt);kickY*=Math.exp(-11*dt);
 visible.sort(free?(a,b)=>a.lift-b.lift||a.touch-b.touch||a.w-b.w:(a,b)=>a.lift-b.lift||a.touch-b.touch||a.z-b.z);
 if(hot?.awake)visible.push(hot);
 Surface.paint(visible,time);
 renderLabels(time);updateHover(time);
 $('#minus').disabled=mag<1.001;$('#plus').disabled=mag>uMax-.001;
 if(flowing||inMotion||anim||inertiaX||inertiaY||angularVelocity||tiltVelocity||settle||Math.abs(glanceX-oldAimX)>.00005||Math.abs(glanceY-oldAimY)>.00005)repaint();
}
const mapObserver=new ResizeObserver(mapSize);
mapObserver.observe(mapPanel);

// Zoom around the content under the pointer. The world is stationary while
// dragging, with a short, interruptible coast on release.
const hintEl=$('#hint'),motionEl=$('#motion');
function dismissHint(){if(!hintEl.hidden)hintEl.style.opacity=0}
setTimeout(dismissHint,6100);
let shotDelay=0,previewKey='',hoverTimer=0,pointerFast=0,restX=0,restY=0;
const dwellTime=235;
@@bounce.js@@
function hitNode(x,y,skip=null){
 for(let i=visible.length-1;i>=0;i--){
  const n=visible[i];
  if(n===skip||n.alpha<.43||!n.awake)continue;
  const dx=x-n.px,dy=y-n.py;
  if(Math.abs(dx)>n.screenW*.58||Math.abs(dy)>n.screenH*.64)continue;
  const det=n.ax*n.by-n.ay*n.bx;
  if(det<.04)continue;
  const u=Math.abs((dx*n.by-dy*n.bx)/det),v=Math.abs((dy*n.ax-dx*n.ay)/det);
  const rad=.5*n.rr*Math.min(n.w,n.h),qx=u-n.w*.5,qy=v-n.h*.5;
  if(qx>0||qy>0)continue;
  if(qx>-rad&&qy>-rad&&(qx+rad)**2+(qy+rad)**2>rad*rad)continue;
  return n
 }
 return null
}
function locateMap(x,y){return hitNode(x,y)?.x}
function stopLens(){
 clearTimeout(shotDelay);lens.hidden=true;mapReadout.hidden=true;previewHeart.hidden=true;
 if(previewKey){lensVideo.pause();detach(lensVideo);previewKey=''}
}
function hideLens(){
 clearTimeout(hoverTimer);
 if(focusNode||hovered||previewKey||skimNode){
  skimNode=hovered=focusNode=null;stopLens();mapEl.style.cursor='';repaint()
 }
}
function illuminate(t){
 if(!t||t===focusNode)return;
 clearTimeout(hoverTimer);
 stopLens();dismissHint();skimNode=null;focusNode=t;hovered=t.x.id;hoverChange=performance.now();
 mapEl.style.cursor='pointer';
 const x=t.x;
 mapReadout.innerHTML='<span class="num">'+fmt(x.number)+'</span><span>'+safe(x.style)+'</span>';
 shotDelay=setTimeout(()=>{
  if(focusNode!==t||current||!mapActive()||!motion||reduced.matches)return;
  previewKey=t.tex;lensVideo.muted=true;
  attach(lensVideo,x,viewingExample(x),()=>{
   if(!viewingExample(x))lensVideo.currentTime=Surface.clock(x);
   lensVideo.play().catch(()=>{})
  })
 },0);
 repaint()
}
lensVideo.onplaying=()=>repaint();
function updateHover(ts){
 const t=focusNode;if(!t)return;
 if(!t.awake||t.lift<.76){mapReadout.hidden=true;lens.hidden=true;previewHeart.hidden=true;return}
 const x=t.px-t.w/2,y=t.py-t.h/2;
 if(previewHeart.hidden){
  useMark(previewHeart,t.x.id);previewHeart.hidden=false;
 }
 // Keep a single accessible target above the native video or its still.
 // No overlay or hit boxes are created for the hundreds of other tiles.
 previewHeart.style.transform='translate3d('+Math.round(x+t.w-8)+'px,'+Math.round(y+8)+'px,0) translateX(-100%)';
 const tr='translate3d('+x+'px,'+y+'px,0)';
 if(t.lift>.93&&previewKey===t.tex&&lensVideo.readyState>=2&&!lensVideo.paused){
  if(lens.hidden){
   lens.hidden=false;lens.style.width='1024px';lens.style.height='576px';lens.style.borderRadius='28px';
   if(motion)lens.animate([{opacity:0},{opacity:1}],{duration:135,easing:'ease-out'})
  }
  lens.style.transform=tr+' scale('+(t.w/1024)+')'
 }
 mapReadout.hidden=false;mapReadout.style.transform='translate3d('+t.px+'px,'+(y+t.h-1)+'px,0) translate(-50%,-100%)';
 mapReadout.style.opacity=clamp01((t.lift-.78)*5);mapReadout.style.width=t.w+'px';
}
function hoverAt(ts){
 if(!pointer.over||panStart||gesture||current||!mapActive()||!ordering.hidden||!sections.hidden||!$('#menu').hidden||$('#help').open)return;
 if(anim||ts<holdMotion||inMotion&&ts-transition<transitionMs*.68){
  clearTimeout(hoverTimer);hoverTimer=setTimeout(()=>hoverAt(performance.now()),70);return
 }
 const t=hitNode(pointer.x,pointer.y);
 if(focusNode===t&&t)return;
 if(!t){hideLens();return}
 if(skimNode===t&&Math.hypot(pointer.x-restX,pointer.y-restY)<9)return;
 if(focusNode)hideLens();
 clearTimeout(hoverTimer);
 skimNode=t;restX=pointer.x;restY=pointer.y;lastAction=ts;mapEl.style.cursor='pointer';
 // A pass over the sphere should never launch a film. Only a deliberate
 // pause inside the same silhouette promotes a glint into a screening.
 hoverTimer=setTimeout(()=>{
  if(skimNode!==t||!pointer.over||!mapActive()||anim||panStart||pointers.size||!ordering.hidden||!sections.hidden||!$('#menu').hidden||$('#help').open)return;
  if(hitNode(pointer.x,pointer.y)===t)illuminate(t);else hideLens()
 },dwellTime);
 repaint()
}
const toMag=v=>clamp(v,1,uMax);
function cameraTo(z,x,y,ms=420,u=orbit,v=elev){
 z=toMag(z);
 if(z<1.001&&!globe()){x=bounds.cx;y=bounds.cy}
 hideLens();clearMotion();dismissHint();
 const ts=performance.now();lastAction=ts;
 if(!motion||reduced.matches||!ms){
  mag=z;ox=x;oy=y;orbit=u;elev=v;avoidVoid();holdMotion=ts+60
 }else{
  anim={from:mag,tx:x,ty:y,sx:ox,sy:oy,z,t:ts,ms,a:orbit,b:elev,u,v};holdMotion=ts+ms
 }
 repaint()
}
function focusZoom(f,x=mx,y=my,ms=340){
 if(!mapActive())return;
 aimAt(x,y,performance.now());
 const z=toMag((anim?anim.z:mag)*f),[dx,dy]=unbend(x,y);
 const delta=(1/mag-1/z)/base;
 if(globe()){
  const warp=(coord,m)=>{const q=clamp(coord/(base*m),-.993,.993),a=q*lensDepth/focal;return Math.asin(clamp(q/(focal*Math.hypot(1,a)),-1,1))-Math.atan(a)};
  cameraTo(z,ox,oy,ms,orbit+warp(x-mx,z)-warp(x-mx,mag),elev+warp(y-my,mag)-warp(y-my,z))
 }else cameraTo(z,ox+dx*delta,oy+dy*delta,ms)
}
function moveCamera(ts,dt){
 if(panStart||gesture)return;
 if(anim){
  const t=clamp01((ts-anim.t)/anim.ms),f=1-(1-t)**3;
  mag=Math.exp(mix(Math.log(anim.from),Math.log(anim.z),f));
  const p=Math.abs(anim.z-anim.from)<1e-7?f:(1/anim.from-1/mag)/(1/anim.from-1/anim.z);
  ox=mix(anim.sx,anim.tx,p);oy=mix(anim.sy,anim.ty,p);
  orbit=mix(anim.a,anim.u,p);elev=mix(anim.b,anim.v,p);
  avoidVoid();if(t>=1)anim=null
 }else if(inertiaX||inertiaY||angularVelocity||tiltVelocity){
  const d=Math.exp(-(globe()?3.55:5.9)*dt);
  ox-=inertiaX*dt;oy-=inertiaY*dt;orbit+=angularVelocity*dt;elev-=tiltVelocity*dt;
  inertiaX*=d;inertiaY*=d;angularVelocity*=d;tiltVelocity*=d;
  if((Math.abs(inertiaX)+Math.abs(inertiaY)+Math.abs(angularVelocity)+Math.abs(tiltVelocity))*base*mag<4)inertiaX=inertiaY=angularVelocity=tiltVelocity=0;
  avoidVoid()
 }else if(globe()&&motion&&!reduced.matches&&!focusNode&&!skimNode&&ts-lastAction>510){
  orbit+=.060*dt/mag*clamp01((ts-lastAction-510)/820)
 }
}
function bringTo(t,animated=true){
 if(!t)return;
 let d=-(orbit+t.lon);d-=Math.round(d/TAU)*TAU;
 cameraTo(Math.max(mag,Math.min(home,mw*.38/t.ww/base)),t.wx,t.wy,animated?390:0,orbit+d,t.lat)
}
function fitMap(){if(mapActive())cameraTo(1,bounds?.cx||0,bounds?.cy||0,590)}
function pointerUpdate(e){
 const ts=performance.now(),dx=e.clientX-pointer.x,dy=e.clientY-pointer.y,dt=Math.max(6,ts-pointer.t);
 if(pointer.over&&dt<170&&motion&&!panStart){
  kickX=clamp(kickX+dx*.25,-36,36);kickY=clamp(kickY+dy*.25,-36,36);
  if(Math.hypot(dx,dy)>2.1*dt)pointerFast=ts+48
 }
 pointer.t=ts;pointer.x=e.clientX;pointer.y=e.clientY;
 pointer.nx=clamp((pointer.x-mx)/mx,-1,1);pointer.ny=clamp((pointer.y-my)/my,-1,1);pointer.over=e.pointerType!=='touch';
}
function twoTouch(){
 const [a,b]=pointers.values();
 return {d:Math.max(3,Math.hypot(a.x-b.x,a.y-b.y)),x:(a.x+b.x)*.5,y:(a.y+b.y)*.5}
}
function beginPan(p,ts,target){
 detailAim=null;
 panStart={x:p.x,y:p.y,time:ts,hx:p.x,hy:p.y,drag:false,target};
 dragTime=ts;
}
mapEl.addEventListener('pointerdown',e=>{
 if(current||e.button!==0)return;
 e.preventDefault();mapEl.focus({preventScroll:true});mapEl.setPointerCapture(e.pointerId);
 pointerUpdate(e);dismissHint();selected=null;lastAction=performance.now();clearMotion();
 clearTimeout(hoverTimer);skimNode=null;
 let p={x:e.clientX,y:e.clientY};pointers.set(e.pointerId,p);
 if(pointers.size===1){
  touchBlock=false;
  const tile=hitNode(p.x,p.y);
  if(e.pointerType==='touch'&&focusNode&&focusNode!==tile)hideLens();
  beginPan(p,lastAction,tile);
  if(tile&&e.pointerType==='touch'){
   const start=panStart;
   hoverTimer=setTimeout(()=>{
    if(panStart!==start||start.drag||pointers.size!==1||!mapActive())return;
    start.peek=true;selected=tile;illuminate(tile)
   },330)
  }
 }else{
  touchBlock=true;gesture=twoTouch();panStart=null;hideLens()
 }
});
function dragCamera(p,q,z=mag){
 const a=unbend(p.x,p.y),b=unbend(q.x,q.y);
 if(globe()){
  const r=base*Math.sqrt(mag*z)*centerScale();
  orbit+=(q.x-p.x)/r*1.21;elev-=(q.y-p.y)/r*1.17
 }else{
  ox+=a[0]/(mag*base)-b[0]/(z*base);
  oy+=a[1]/(mag*base)-b[1]/(z*base)
 }
 mag=z;avoidVoid()
}
mapEl.addEventListener('pointermove',e=>{
 if(current)return;
 const ts=performance.now(),x=e.clientX,y=e.clientY;pointerUpdate(e);
 if(!pointers.has(e.pointerId)){
  if(e.pointerType!=='touch'&&!e.buttons){
   selected=null;
   if(inertiaX||inertiaY)clearMotion();
   if(angularVelocity||tiltVelocity){
    const speed=(Math.abs(angularVelocity)+Math.abs(tiltVelocity))*base*mag*centerScale();
    if(speed>42){pointer.over=false;return}
    angularVelocity=tiltVelocity=0
   }
   if(Math.abs(pointer.nx)>.016||Math.abs(pointer.ny)>.016)dismissHint();
   hoverAt(ts)
  }
  repaint();return
 }
 lastAction=ts;
 pointers.set(e.pointerId,{x,y});
 if(gesture&&pointers.size>=2){
  const next=twoTouch();aimAt(next.x,next.y,ts);dragCamera(gesture,next,toMag(mag*next.d/gesture.d));gesture=next;repaint();return
 }
 const start=panStart;if(!start)return;
 if(!start.drag){
  if(Math.hypot(x-start.x,y-start.y)<5)return;
  start.drag=true;mapEl.classList.add('travelling');hideLens()
 }
 const dt=clamp((ts-dragTime)*.001,.006,.054),kx=(x-start.hx)/dt,ky=(y-start.hy)/dt;
 dragTime=ts;
 const k=Math.min(1,3250/Math.max(1,Math.hypot(kx,ky)))/(base*mag);
 traceShake(start,x,y,ts,x-start.hx,y-start.hy,dt);
 if(globe()){
  angularVelocity=mix(angularVelocity,1.19*kx*k/centerScale(),.48);tiltVelocity=mix(tiltVelocity,1.17*ky*k/centerScale(),.48)
 }
 else{inertiaX=mix(inertiaX,kx*k,.48);inertiaY=mix(inertiaY,ky*k,.48)}
 dragCamera({x:start.hx,y:start.hy},{x,y});start.hx=x;start.hy=y;repaint()
});
function endGesture(e){
 if(!pointers.delete(e.pointerId))return;
 let now=performance.now();lastAction=now;
 if(pointers.size>=2){gesture=twoTouch();return}
 if(pointers.size===1){gesture=null;beginPan(pointers.values().next().value,now,null);return}
 const start=panStart;panStart=gesture=null;mapEl.classList.remove('travelling');
 $('#mix').classList.remove('charged');
 if(!start||start.shuffle||e.type!=='pointerup'||now-dragTime>75||!motion||reduced.matches)inertiaX=inertiaY=angularVelocity=tiltVelocity=0;
 pointer.over=false;holdMotion=now+115;repaint();
 if(!touchBlock&&start&&!start.peek&&!start.drag&&e.type==='pointerup'&&Math.hypot(e.clientX-start.x,e.clientY-start.y)<6){
  const t=start.target;if(t)enter(t.x.id,false)
 }
}
for(const name of ['pointerup','pointercancel','lostpointercapture'])mapEl.addEventListener(name,endGesture);
// Open on pointerup for low latency. Suppress the later compatibility click,
// which would otherwise land on the player that just appeared under a finger.
mapEl.addEventListener('touchend',e=>{if(e.cancelable)e.preventDefault()},{passive:false});
mapEl.addEventListener('pointerleave',e=>{
 if(e.relatedTarget===previewHeart||previewHeart.contains(e.relatedTarget))return;
 pointer.over=false;if(!selected&&!panStart)hideLens()
});
previewHeart.addEventListener('pointerleave',e=>{
 if(e.pointerType!=='touch'&&e.relatedTarget!==mapEl&&!selected&&!panStart){pointer.over=false;hideLens()}
});
previewHeart.onclick=e=>{
 e.stopPropagation();
 if(focusNode&&mapActive())toggle(focusNode.x.id)
};
mapEl.addEventListener('contextmenu',e=>{if(e.pointerType==='touch'||pointers.size)e.preventDefault()});
mapPanel.addEventListener('wheel',e=>{
 if(!mapActive())return;
 e.preventDefault();if(gesture||panStart)return;
 pointer.over=false;selected=null;
 const dy=e.deltaY*(e.deltaMode===1?17:e.deltaMode===2?mh:1);
 focusZoom(Math.exp(clamp(-dy*(e.ctrlKey?.009:.0027),-.86,.86)),e.clientX,e.clientY,175)
},{passive:false});
function changeMotion(on){
 motion=on;const title=(on?'Pause':'Resume')+' motion';
 motionEl.innerHTML=icon(on?'pause':'play');motionEl.title=title+' (Space)';motionEl.setAttribute('aria-label',title);motionEl.setAttribute('aria-pressed',on);
 if(!on){hideLens();clearMotion();kickX=kickY=0}repaint()
}
function fullMap(){
 if(document.fullscreenElement)document.exitFullscreen().catch(()=>{});
 else document.documentElement.requestFullscreen?.().catch(()=>say('Fullscreen is unavailable.'))
}
function mapKeys(e,k){
 if(k==='escape'){if(selected||focusNode){selected=null;hideLens()}else fitMap();return true}
 if(!sections.hidden||!ordering.hidden||!$('#menu').hidden)return false;
 if((k==='enter'||k===' ')&&e.target.closest('button,a'))return false;
 let t=focusNode||selected||hitNode(mx,my);
 if(!t)for(const n of visible)if(!t||Math.hypot(n.px-mx,n.py-my)<Math.hypot(t.px-mx,t.py-my))t=n;
 if(k.startsWith('arrow')){
  e.preventDefault();mapEl.focus({preventScroll:true});
  const ax=k==='arrowright'?1:k==='arrowleft'?-1:0,ay=k==='arrowdown'?1:k==='arrowup'?-1:0;
  let best=Infinity,next=null;
  if(t&&(selected||focusNode))for(const n of visible){
   if(n===t||n.alpha<.6)continue;
   const dx=n.px-t.px,dy=n.py-t.py,run=dx*ax+dy*ay;
   if(run<8)continue;const score=run+2.6*Math.abs(dy*ax-dx*ay);
   if(score<best){best=score;next=n}
  }
  selected=next||t;
  if(selected){pointer.over=false;illuminate(selected)}
  return true
 }
 if((k==='b'||k==='s')&&t){if(!e.repeat)toggle(t.x.id);e.preventDefault();return true}
 if(k==='enter'&&t){e.preventDefault();enter(t.x.id,false);return true}
 const cb={' ':()=>changeMotion(!motion),'0':fitMap,'+':()=>focusZoom(1.45),'=':()=>focusZoom(1.45),'-':()=>focusZoom(1/1.45),'f':fullMap,'1':()=>switchForm('globe'),'2':()=>switchForm('bubbles'),'3':()=>switchForm('drift')};
 if(cb[k]){e.preventDefault();cb[k]();return true}
 return false
}
$('#plus').onclick=()=>focusZoom(1.52);$('#minus').onclick=()=>focusZoom(1/1.52);$('#resetMap').onclick=fitMap;
motionEl.onclick=()=>changeMotion(!motion);$('#room').onclick=fullMap;
for(const b of $$('[data-form]'))b.onclick=()=>switchForm(b.dataset.form);
$('#origin').onclick=()=>{clearAll();isMap=true;canvasRoute=false;form='globe';filter(false)};
// Start on contact. A held pointer deals repeatedly. Keyboard and assistive
// clicks still deal once and the compatibility click never adds a spin.
const mixButton=$('#mix');
let repeatMix=0,mixPointer=null;
function endMix(e){
 if(e?.pointerId!=null&&e.pointerId!==mixPointer)return;
 clearTimeout(repeatMix);mixPointer=null;mixButton.classList.remove('charged')
}
mixButton.onpointerdown=e=>{
 if(e.button!==0||!e.isPrimary)return;
 mixPointer=e.pointerId;mixButton.setPointerCapture(e.pointerId);
 newShuffle();
 if(!motion||reduced.matches)return;
 const again=()=>{
   if(mixPointer===null||!mapActive()||!motion||reduced.matches||document.hidden)return endMix();
   mixButton.classList.add('charged');newShuffle(true);
   repeatMix=setTimeout(again,440)
 };
 repeatMix=setTimeout(again,505)
};
for(const k of ['pointerup','pointercancel','lostpointercapture'])mixButton.addEventListener(k,endMix);
window.addEventListener('blur',()=>endMix());
mixButton.onclick=e=>{if(e.detail===0)newShuffle()};
reduced.addEventListener?.('change',()=>changeMotion(!reduced.matches));changeMotion(motion);
@@islands.js@@

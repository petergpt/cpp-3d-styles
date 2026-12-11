// Predict the next view. Keep a small set of films in phase with the
// mosaic as the camera moves, including while a wheel or pinch is active.
const closeups=new Map(),detailTextures=[],unavailable=new Set();
// WebGL2 only promises sixteen texture units. Draw more than twelve
// active films in ordered batches, leaving the other units for the atlas.
const slots=12,bindings=[],filmLimit=28;
function bindDetail(index){
 const i=index%slots;
 gl.activeTexture(gl.TEXTURE3+i);
 if(bindings[i]===index)return;
 if(!detailTextures[index]){
  const tex=detailTextures[index]=gl.createTexture();
  gl.bindTexture(gl.TEXTURE_2D,tex);
  gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_WRAP_S,gl.CLAMP_TO_EDGE);
  gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_WRAP_T,gl.CLAMP_TO_EDGE);
  gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_MIN_FILTER,gl.LINEAR_MIPMAP_LINEAR);
  gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_MAX_LEVEL,3);
  gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_MAG_FILTER,gl.LINEAR);
  gl.texImage2D(gl.TEXTURE_2D,0,gl.RGBA,1,1,0,gl.RGBA,gl.UNSIGNED_BYTE,null)
 }else gl.bindTexture(gl.TEXTURE_2D,detailTextures[index]);
 bindings[i]=index
}
function drawFilms(list,curved){
 let used=0,start=0;
 const flush=end=>{
   gl.bufferSubData(gl.ARRAY_BUFFER,0,layers,start*24,(end-start)*24);
   gl.drawElementsInstanced(gl.TRIANGLES,curved?triangles:6,gl.UNSIGNED_SHORT,curved?0:triangles*2,end-start);
   start=end;used=0
 };
 for(let i=0;i<list.length;i++){
  const index=list[i].filmUnit;
  if(index<0)continue;
  const bit=1<<(index%slots);
  if(used&bit)flush(i);
  if(bindings[index%slots]!==index)bindDetail(index);
  used|=bit
 }
 flush(list.length)
}
let reconsider=0,detailTime=0,misses=0,throttleUntil=0,lastZoom=1,zoomSpeed=0;
function discard(el){
 if(!el)return;
 el.onloadedmetadata=el.onerror=el.onplaying=null;
 el.pause();el.removeAttribute('src');el.load()
}
function playhead(x){
 const slot=closeups.get(x.id);
 if(slot?.arrived&&slot.el.readyState>=2)return slot.el.currentTime;
 return filmReady&&video&&!viewingExample(x)?(video.currentTime+x.poster/24)%6:0
}
function prepareDetails(){
 for(let i=0;i<slots;i++){
  bindDetail(i);
  gl.uniform1i(gl.getUniformLocation(program,'near'+i),3+i);
 }
 gl.activeTexture(gl.TEXTURE2)
}
function releaseDetail(p,failed=false){
 const {el,id,blob}=p;
 if(closeups.get(id)!==p)return;
 closeups.delete(id);
 if(failed)unavailable.add(id);
 discard(el);
 if(blob)URL.revokeObjectURL(blob)
}
function stopDetails(){
 for(const p of closeups.values())releaseDetail(p);
 reconsider=detailTime=misses=zoomSpeed=0;lastZoom=mag
}
function beginDetail(p,source){
 const {el,x}=p;
 el.onerror=()=>releaseDetail(p,true);
 el.onloadedmetadata=()=>{
  if(closeups.get(p.id)!==p)return;
  el.currentTime=(video.currentTime+x.poster/24)%6;
  el.play().catch(()=>releaseDetail(p,true))
 };
 el.src=source
}
function movieElement(){
 const el=document.createElement('video');
 el.loop=true;el.muted=true;el.defaultMuted=true;el.playsInline=true;
 el.preload='auto';el.disablePictureInPicture=true;
 return el
}
function requestDetail(x,ts){
 const id=x.id;
 const el=movieElement();
 let unit=0;
 const used=new Set(Array.from(closeups.values(),p=>p.unit));
 while(used.has(unit))unit++;
 const p={x,id,el,unit,arrived:0,frame:-1,lastCheck:0,born:ts};
 closeups.set(id,p);
 clip(x).then(blob=>{
  if(closeups.get(id)===p)beginDetail(p,p.blob=URL.createObjectURL(blob));
 },()=>releaseDetail(p,true))
}
function updateDetails(list,ts){
 if(!filmReady||!running||lingering||!reel?.closeups&&!full?.closeups)return;
 if(!mapActive()||!list.length||budgetData){
  if(closeups.size)stopDetails();return
 }
 // Queue before the camera arrives. Don't demote a decoding clip simply
 // because a pinch or an outward wheel stroke is still in progress.
 const zoom=anim?Math.max(mag,anim.z):mag;
 if(detailTime&&ts-detailTime>25&&ts-detailTime<150)misses+=1;
 else misses=Math.max(0,misses-.155);
 detailTime=ts;
 if(misses>=7){throttleUntil=ts+4200;misses=0}
 if(ts>=reconsider){
  const slow=ts<throttleUntil||bandwidth<2800;
  const wide=globe()&&field.length>240&&zoom<1.04;
  const fast=hosted&&bandwidth>14500&&(navigator.hardwareConcurrency||8)>=8;
  const cap=flat?3:slow?5:compactDevice?7:wide&&bandwidth<17000?6:fast&&!globe()?filmLimit:slots;
  const candidates=[];
  const elapsed=clamp(ts-reconsider+54,15,170);
  zoomSpeed=.48*zoomSpeed+.52*Math.log(zoom/lastZoom)/elapsed;
  lastZoom=zoom;
  const push=clamp(zoom/mag*Math.exp(zoomSpeed*330),1,2.4);
  const aim=detailAim&&ts-detailAim.t<860?detailAim:null;
  const ahead=transition?0:hosted&&bandwidth<17000?310:116;
  const threshold=slow?Math.max(185,reel.w):compactDevice?137:Math.max(125,reel.w*.74);
  for(const t of list){
   if(t.tex!==t.x.id||t.alpha<.58||unavailable.has(t.tex))continue;
   const present=closeups.get(t.tex);
   const d=Math.max(t.demand,t.landing||0);
   const cx=t.px/mw,cy=t.py/mh;
   const dt=ts-t.lastSample;
   let vx=0,vy=0;
   if(dt>0&&dt<230){
    vx=(cx-t.prevCX)/dt;vy=(cy-t.prevCY)/dt
   }
   t.lastSample=ts;t.prevCX=cx;t.prevCY=cy;
   if(cx<-.14||cx>1.14||cy<-.23||cy>1.23)continue;
   const pointed=t===focusNode||t===skimNode&&ts-lastAction>90||aim?.id===t.tex;
   if(!pointed&&d*push<threshold*(present?.85:1))continue;
   if(!pointed&&wide&&d<reel.w*.94&&(compactDevice||slow))continue;
   const x=cx-.5,y=(cy-.5)*mh/mw;
   const dist=x*x+y*y;
   const xx=x+clamp(vx*ahead,-.46,.46),yy=y+clamp(vy*ahead,-.46,.46)*mh/mw;
   const pred=xx*xx+yy*yy;
   const focus=aim?1/(1+56*(((t.px-aim.x)/mw)**2+((t.py-aim.y)/mw)**2)):0;
   const weight=globe()?17:4.2;
   const score=(pointed?1e6:0)+d*(present?(ts-present.born<370?1.17:1.062):1)*
     (.26/(1+weight*dist)+.42/(1+weight*pred)+.32*Math.min(1,d/reel.w)+.61*focus);
   candidates.push({t,score,d,dist,pred})
  }
  candidates.sort((u,v)=>v.score-u.score);
  // Extra slots are for films the base sheet cannot resolve. On a fast
  // device fill these only after the first screenful is ready.
  const targets=candidates.slice(0,cap).filter((c,i)=>i<slots||c.d*push>reel.w*1.045);
  for(const p of closeups.values())if(!targets.some(c=>c.t.tex===p.id))releaseDetail(p);
  let loaded=0;
  for(let i=0;i<targets.length;i++){
   const c=targets[i],p=closeups.get(c.t.tex);
   if(!p){
    if(i>=slots&&(transition||panStart||Math.abs(zoomSpeed)>.00055))continue;
    if(loaded<(slow?1:compactDevice||i>=slots?3:6)){
     requestDetail(c.t.x,ts);loaded++
    }
   }
  }
  reconsider=ts+(loaded?24:wide&&!panStart?95:54)
 }
 for(const p of closeups.values()){
  const el=p.el;
  if(el.readyState<2||el.seeking||el.paused)continue;
  if(ts-p.lastCheck>650){
   p.lastCheck=ts;
   const target=(video.currentTime+p.x.poster/24)%6;
   const delta=(target-el.currentTime+9)%6-3;
   // Repeatedly seeking an overloaded decoder can prevent its first
   // texture from ever arriving. Present first, then gently correct phase.
   if(p.arrived&&Math.abs(delta)>.38&&(!p.nudged||ts-p.nudged>2700)){p.nudged=ts;el.currentTime=target;continue}
   el.playbackRate=clamp(1+delta*.7,.92,1.08)
  }
  const index=Math.floor(el.currentTime*24);
  if(index===p.frame)continue;
  p.frame=index;
  if(gl){
   try{
    bindDetail(p.unit);
    gl.texImage2D(gl.TEXTURE_2D,0,gl.RGBA,gl.RGBA,gl.UNSIGNED_BYTE,el)
    gl.generateMipmap(gl.TEXTURE_2D)
   }catch{releaseDetail(p,true);continue}
  }
  if(!p.arrived)p.arrived=ts
 }
}

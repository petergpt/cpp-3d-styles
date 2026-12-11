const playerEl=$('#player'),screening=$('#screening'),veil=$('#veil'),liftOff=$('#takeoff');
const wallEl=$('#wall'),copyButton=$('#agentCopy');
const filmCase=$('#filmCase');
let launchPoint=null,launchTime=0,hasStill=false,flying=[],flightToken=0,closing=false,copyTimer=0;
function updateCopyButton(ok){
 clearTimeout(copyTimer);
 copyButton.classList.toggle('copied',ok);
 copyButton.setAttribute('aria-label',ok?'Recipe copied':'Copy recipe');
 copyButton.innerHTML=icon(ok?'check':'copy')+'<span>'+(ok?'Copied':'Copy recipe')+'</span>';
 if(ok)copyTimer=setTimeout(()=>updateCopyButton(false),1900)
}
function originBox(id){
 if(!isMap){
  const r=$('.tile[data-id="'+id+'"] .art')?.getBoundingClientRect();
  if(!r||r.y>innerHeight||r.bottom<0)return null;
  return {x:r.left+r.width/2,y:r.top+r.height/2,a:r.width,b:0,c:0,d:r.height}
 }
 const t=nodesById.get(id);
 if(!t?.awake||t.alpha<.12||t.px<0||t.px>mw||t.py<0||t.py>mh)return null;
 return {x:t.px,y:t.py,a:t.w*t.ax,b:t.w*t.ay,c:t.h*t.bx,d:t.h*t.by,r:t.rr}
}
function rememberTile(id){
 finishFlight();launchPoint=originBox(id);launchTime=0;hasStill=false;
 if(!launchPoint||reduced.matches)return;
 const ctx=liftOff.getContext('2d');
 try{
  const img=!isMap?$('.tile[data-id="'+id+'"] .art .ready'):focusNode?.x.id===id&&!lens.hidden?lensVideo:null;
  if(img&&img.readyState>=2){
   ctx.drawImage(img,0,0,liftOff.width,liftOff.height);hasStill=true;launchTime=img.currentTime
  }else if(isMap&&motion){
   hasStill=!!Surface.still?.(id,liftOff);
   if(hasStill)launchTime=Surface.clock(byId.get(id))
  }
 }catch{}
}
function fly(el,frames,ms,options={}){
 const a=el.animate(frames,{duration:ms,fill:'both',easing:'cubic-bezier(.2,.83,.22,1)',...options});
 flying.push(a);return a
}
function finishFlight(){
 flightToken++;closing=false;
 for(const a of flying)a.cancel();flying=[];liftOff.hidden=true;
}
function backdrop(on){
 const factor=globe()&&isMap?1.082:1.04;
 wallEl.style.setProperty('--step-in',String(factor));
 wallEl.classList.toggle('receding',on)
}
function intoFrame(box,rect){
 if(!box)return 'translate3d(0,8px,0) scale(.96)';
 const {x,y,a,b,c,d}=box;
 const xx=(x-(a+c)*.5-rect.left),yy=(y-(b+d)*.5-rect.top);
 return 'matrix('+[a/rect.width,b/rect.width,c/rect.height,d/rect.height,xx,yy].join(',')+')'
}
const transport=['#player header','#player .ctrl'],satellites=['#return','#prev','#next','#counter'];
function surround(rect,box){
 const rim=Math.min(rect.height/2,(box?.r??.105)*rect.height*.5);
 const cropped=Math.max(0,filmCase.offsetHeight-rect.height);
 const cover='inset(0 0 '+cropped+'px 0 round '+rim+'px)';
 // The boundary moves off the case in the final beat to uncover the shadow.
 return [cover,'inset(0 0 0 0 round 16px)','inset(-150px round 16px)']
}
function openScreen(id){
 const from=launchPoint;launchPoint=null;
 if(playerEl.hidden)return;
 const key=++flightToken;closing=false;
 playerEl.focus({preventScroll:true});backdrop(true);
 if(reduced.matches)return;
 const film=$('#stage').getBoundingClientRect(),live=!!(from&&hasStill&&!comparing);
 const run=from?550:280;
 const edge=surround(film,from);
 const path=from?[
   {transform:intoFrame(from,film),offset:0,easing:'cubic-bezier(.28,.65,.18,1)'},
   {transform:'matrix(1.008,0,0,1.008,'+(-.004*film.width)+','+(-.007*film.height)+')',offset:.78,easing:'ease-in-out'},
   {transform:'matrix(1,0,0,1,0,0)'}
 ]:[{transform:intoFrame(null,film)},{transform:'none'}];
 fly(veil,[{opacity:0},{opacity:1}],run*.85,{easing:'ease-in-out'});
 const main=fly(screening,path,run,{easing:from?'linear':'ease-out'});
 if(from){
  // The film detaches first and travels along the same path as its texture.
  // Open the space for the title once it is almost at viewing distance.
  fly(filmCase,[{clipPath:edge[0]},{clipPath:edge[0],offset:.25},
   {clipPath:edge[1],offset:.69,easing:'ease-out'},{clipPath:edge[2]}],run,{easing:'linear'})
 }else fly(screening,[{opacity:0},{opacity:1}],run*.7);
 if(live){
  liftOff.hidden=false;Object.assign(liftOff.style,{left:film.x+'px',top:film.y+'px',width:film.width+'px',height:film.height+'px'});
  fly(liftOff,path,run,{easing:'linear'});
  fly(liftOff,[{opacity:1,borderRadius:((from.r??.105)*film.height*.5)+'px'},{opacity:1,offset:.065},
   {opacity:0,offset:.30,borderRadius:'18px'},{opacity:0}],run,{easing:'linear'});
 }
 for(const sel of transport)fly($(sel),[{opacity:0,transform:'translateY(-11px)'},{opacity:1,transform:'none'}],run*.46,{delay:run*(sel.endsWith('ctrl')?.33:.48)});
 for(const sel of satellites)fly($(sel),[{opacity:0,transform:'scale(.9)'},{opacity:1,transform:'scale(1)'}],run*.34,{delay:run*.62});
 main.onfinish=()=>{if(key===flightToken)finishFlight()}
}
function closeScreen(){
 if(!current||closing)return;
 if(reduced.matches||document.fullscreenElement===playerEl){leave();return}
 const box=originBox(current),interrupted=flying.length>0;
 const start=interrupted?getComputedStyle(screening).transform:'none';
 const fade=interrupted?getComputedStyle(veil).opacity:1;
 const shape=interrupted?getComputedStyle(filmCase).clipPath:'none';
 finishFlight();closing=true;
 const key=flightToken;
 backdrop(false);
 const rect=$('#stage').getBoundingClientRect(),end=intoFrame(box,rect),edge=surround(rect,box);
 const run=box?(interrupted?285:385):185;
 const out=fly(screening,[{transform:start},{transform:end}],run,{easing:'cubic-bezier(.42,.02,.21,1)'});
 const visibility=box?[{opacity:1},{opacity:1,offset:.68},{opacity:0}]:[{opacity:1},{opacity:0}];
 fly(screening,visibility,run,{easing:'linear'});
 if(box)fly(filmCase,[{clipPath:shape==='none'?edge[2]:shape},{clipPath:edge[1],offset:.21},{clipPath:edge[0]}],run*.69,{easing:'ease-in-out'});
 fly(veil,[{opacity:fade},{opacity:0}],run,{easing:'ease-in-out'});
 for(const s of [...satellites,...transport])fly($(s),[{opacity:interrupted?0:1},{opacity:0}],run*.35);
 out.onfinish=()=>{if(key===flightToken)leave()}
}
veil.addEventListener('click',()=>closeScreen());
playerEl.addEventListener('click',e=>{if(e.target===playerEl)closeScreen()});
playerEl.addEventListener('keydown',e=>{
 if(e.key!=='Tab')return;
 const list=$$('#player button:not(:disabled),#player input,#player summary,#player a[href],#player textarea').filter(el=>el.getClientRects().length>0);
 if(!list.length)return;
 const first=list[0],last=list[list.length-1],item=document.activeElement;
 if(e.shiftKey&&(item===first||item===playerEl)){e.preventDefault();last.focus()}
 if(!e.shiftKey&&item===last){e.preventDefault();first.focus()}
});

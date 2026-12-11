// Each film is tethered to a seat on the sphere. The camera turns as a unit,
// while the films can travel along the surface or bounce away from it.
let shakeEnergy=0,eddyX=0,eddyY=0,whirl=0,shuffleAt=-1e5;
const appearances=new Map();
let deal=0;
function newShuffle(shaken=false){
 if(!arranged.length)return;
 const round=++deal;
 // Prefer clips which haven't had a turn at the front yet, then the least
 // recently visible ones. No change to library numbers or active filters.
 for(const t of visible){
  if(t.awake&&t.alpha>.47)appearances.set(t.x.id,round+(t.z>.8?.5:0));
 }
 const pockets=wantsClusters(),keepShape=!!pivot||pockets;
 const order=new Map();
 for(const x of arranged){
  const key=pockets?facet(x,plan):'';
  if(!order.has(key))order.set(key,[]);
  order.get(key).push(x)
 }
 randomKeys=new Map(looks.map(x=>[x.id,(appearances.get(x.id)||0)+Math.random()*.44]));
 const fresh=(a,b)=>randomKeys.get(a.id)-randomKeys.get(b.id);
 // Keep each pocket intact. Put unseen films where the user is looking,
 // even if the camera is close to a pole or panned well off centre.
 const deck=[];
 for(const group of order.values()){
  const seats=group.map((x,i)=>{
   const t=nodesById.get(x.id);
   const d=t.awake&&t.alpha>.47?Math.hypot(t.px-mx,t.py-my):Infinity;
   return {i,d}
  }).sort((a,b)=>a.d-b.d);
  const pool=group.slice().sort(fresh);
  const dest=[];
  for(let i=0;i<pool.length;i++)dest[seats[i].i]=pool[i];
  if(pool.length>1&&dest.every((x,i)=>x===group[i]))dest.unshift(dest.pop());
  deck.push(...dest)
 }
 if(!keepShape)plan='shuffle';
 deck.forEach((x,i)=>randomKeys.set(x.id,i));
 closePickers();dismissHint();
 if(mapActive()){
  arranged=deck;detailAim=null;
  mapArrange(false,true);
  if(!keepShape)mergeFilters()
 }else redraw();
 if(canvasRoute)saveScope();
 if(motion&&!reduced.matches&&isMap){
  shuffleAt=performance.now();whirl=(round%2===1?1:-1);
  transition=shuffleAt;transitionMs=shaken?420:520;inMotion=true;
  shakeEnergy=Math.max(shakeEnergy,shaken?.78:.56);
  holdMotion=shuffleAt+transitionMs*.77;
  const spin=$('#mix svg');
  spin.getAnimations().forEach(a=>a.cancel());
  spin.animate([{transform:'rotate(0deg)'},{transform:'rotate(385deg)',offset:.78},{transform:'rotate(360deg)'}],{duration:580,easing:'cubic-bezier(.3,.64,.19,1)'})
 }
}
// A shake is a deliberate back-and-forth drag. No hardware sensor access.
function traceShake(p,x,y,ts,dx,dy,dt){
 if(!motion||reduced.matches||gesture||touchBlock||arranged.length<2)return;
 const scale=clamp(Math.min(mw,mh)*.058,30,62);
 const momentum=Math.min(1,.014/dt);
 eddyX=clamp(eddyX+dx*momentum/scale,-1.5,1.5);
 eddyY=clamp(eddyY+dy*momentum/scale,-1.5,1.5);
 if(p.axis===undefined||ts-p.turn>255){
  p.ax=p.hx;p.ay=p.hy;p.axis=0;p.turn=ts;p.flips=0;p.dir=0;p.far=0
 }
 const ax=x-p.ax,ay=y-p.ay;
 if(!p.axis){
  if(Math.max(Math.abs(ax),Math.abs(ay))<scale)return;
  p.axis=Math.abs(ax)>Math.abs(ay)?1:2;
  p.far=p.axis===1?x:y;p.dir=Math.sign(p.axis===1?ax:ay);p.turn=ts;return
 }
 const at=p.axis===1?x:y,delta=(at-p.far)*p.dir;
 if(delta>0){p.far=at;return}
 if(delta>-scale)return;
 p.dir*=-1;p.far=at;p.turn=ts;p.flips++;
 shakeEnergy=Math.min(1.4,shakeEnergy+.61);
 if(p.flips>=2&&(!p.shuffle||ts-p.shuffle>=295)){
  p.shuffle=ts;p.flips=0;$('#mix').classList.add('charged');
  newShuffle(true)
 }
}
function ballStep(dt,flowing){
 if(!flowing){eddyX=eddyY=shakeEnergy=0;shuffleAt=-1e5;return}
 const d=Math.exp(-7*dt);
 eddyX*=d;eddyY*=d;shakeEnergy*=Math.exp(-3*dt);
}
function pulsePhase(time){
 const f=(time-shuffleAt)*.001;
 if(f>1.18||f<0||!motion||reduced.matches)return 0;
 return Math.sin(f*8.52)*Math.exp(-f*3.55);
}

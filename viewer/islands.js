// Lay out each semantic group in its own pocket. Every film appears once,
// even when filters can find it by several different subjects.
const islandsEl=$('#islands');
const centredSize=nodes=>Math.min(mw*.74,650)/Math.max(1,Math.sqrt(nodes.reduce((n,t)=>n+t.ww**2,0)/nodes.length));
const wantsClusters=()=>!pivot&&(clusters.includes(plan)||plan==='camera');
function bundleGroups(aspect){
 if(!wantsClusters())return false;
 const groups=new Map();
 for(const t of field){
  const name=facet(t.x,plan);
  if(!groups.has(name))groups.set(name,{name,nodes:[]});
  groups.get(name).nodes.push(t)
 }
 if(groups.size<2)return false;
 groupings=Array.from(groups.values());
 // Split the available rectangle proportionally, reserving a little room
 // for short groups so their names stay readable on a narrow screen.
 const w=Math.max(225,mw-(mw<700?10:60));
 const h=Math.max(166,mh-safeTop()-safeBottom()-(terms.value?36:0));
 const bubble=form==='bubbles';
 const total=items=>items.reduce((s,g)=>s+g.mass,0);
 for(const g of groupings)g.mass=.61*Math.sqrt(g.nodes.length*groups.size/field.length)+.39;
 function divide(items,x,y,a,b){
  if(items.length===1){
   const g=items[0],nodes=g.nodes;
   const ribbon=clamp(b*.25,17,mw<660?25:33),left=clamp(a*.028,4,15);
   const width=Math.max(24,a-2*left),height=Math.max(20,b-ribbon-4);
   arrangeSeats(packRegion(nodes.length,width/height,bubble),nodes);
   const f=getBounds(nodes);
   const scale=Math.min(width/f.w,height/f.h,Math.min(211,mw*.31));
   const ax=x+a/2,ay=y+ribbon+height*.5;
   for(const t of nodes){
    t.wx=ax+(t.wx-f.cx)*scale;
    t.wy=ay+(t.wy-f.cy)*scale;
    t.ww*=scale;t.wh*=scale;t.group=g
   }
   const box=getBounds(nodes);
   Object.assign(g,box,{space:a,tx:ax,ty:box.y0-ribbon*.48});
   return
  }
  const sum=total(items);
  let best=1,cost=Infinity,f=.5,up=false,m=0;
  for(let j=1;j<items.length;j++){
   m+=items[j-1].mass;
   const fract=m/sum;
   for(const along of [true,false]){
    const target=mw<700?1.14:1.48;
    const loss=(e,n)=>{
     const ratio=along?a*e/b:a/(b*e);
     const r=Math.log(ratio/target);
     const rows=clamp(Math.round(Math.sqrt(n*target/ratio)),1,n);
     const cols=n/rows;
     const h=along?b/rows:b*e/rows,w=along?a*e/cols:a/cols;
     return .08*r*r+Math.abs(Math.log(w/h/target))*.59+
      (cols-Math.floor(cols)>.001?.095:0)+Math.max(0,Math.min(120,mw/3)-w)*.14
    };
    const c=loss(fract,j)+loss(1-fract,items.length-j)+.26*Math.abs(.5-fract);
    if(c<cost){cost=c;best=j;f=fract;up=along}
   }
  }
  divide(items.slice(0,best),x,y,up?a*f:a,up?b:b*f);
  divide(items.slice(best),x+(up?a*f:0),y+(up?0:b*f),up?a*(1-f):a,up?b:b*(1-f))
 }
 divide(groupings,-w/2,-h/2,w,h);
 return true
}
function placeLabels(){
 islandsEl.replaceChildren();
 for(const g of groupings){
  const el=g.label=document.createElement('button');
  el.type='button';el.className='islandTag';
  el.innerHTML='<span>'+safe(g.name)+'</span><small>'+g.nodes.length+'</small>';
  el.title='Zoom to '+g.name+' · '+g.nodes.length;
  el.setAttribute('aria-label','Zoom to '+g.name+', '+g.nodes.length+' styles');
  el.onpointerenter=()=>{if(!panStart){pointer.over=false;hideLens()}};
  el.onclick=()=>{
   const z=clamp(Math.min(mw*.81/g.w,(mh-safeTop()-safeBottom())*.92/g.h)/base,1,uMax);
   if(Math.abs(ox-g.cx)<g.w*.24&&Math.abs(oy-g.cy)<g.h*.24&&Math.abs(mag-z)<.09)fitMap();
   else cameraTo(z,g.cx,g.cy-11/(base*z),540)
  };
  el.addEventListener('wheel',e=>{e.preventDefault();focusZoom(Math.exp(clamp(-e.deltaY*.0027,-.8,.8)),e.clientX,e.clientY,185)},{passive:false});
  islandsEl.append(el);
 }
}
function renderLabels(ts){
 if(!groupings.length)return;
 const p=transition&&transition!==shuffleAt?clamp01(((ts-transition)/transitionMs-.39)*2.6):1;
 const q=mag*base;
 for(const g of groupings){
  const dx=(g.tx-ox)*q,dy=(g.ty-oy)*q,f=valueAt(dx,dy);
  const x=mx+dx*f,y=my+dy*f+(mag<1.2&&terms.value?18:0);
  let vis=p*clamp01((mh-safeBottom()*.51-y)/25)*clamp01((y-safeTop()*.53)/22);
  vis*=clamp01((mw+19-x)/40)*clamp01((x+19)/40);
  if(focusNode?.awake&&Math.abs(x-focusNode.px)<focusNode.w*.55+78&&Math.abs(y-focusNode.py)<focusNode.h*.55+14)vis*=1-focusNode.lift;
  const node=g.label;
  if(!vis){if(!node.hidden)node.hidden=true;continue}
  node.hidden=false;
  const z=clamp(mag*.97,.97,1.08);
  const move='translate3d('+x.toFixed(2)+'px,'+(y+6*(1-p)).toFixed(2)+'px,0) translate(-50%,-50%) scale('+z.toFixed(3)+')';
  if(g.last!==move){node.style.transform=move;g.last=move}
  if(g.opacity!==vis){node.style.opacity=vis;node.style.pointerEvents=vis<.6?'none':'';g.opacity=vis}
 }
}

// Magnify the same point of both original pictures, in image rather than page coordinates.
const glass=(()=>{
 const box=$('#picture'),other=$('#alternate'),pair=$('#pair'),button=$('#magnify');
 const clamp=(x,a,b)=>Math.max(a,Math.min(b,x)),points=new Map();
 let zoom=1,cx=.5,cy=.5,start,block=0;
 function frame(el){
  const r=el.getBoundingClientRect(),w=Math.min(r.width,r.height*16/9),h=w*9/16;
  return {w,h,x:r.left+r.width/2,y:r.top+r.height/2}
 }
 function paint(){
  const z=zoom,active=z>1.001;
  cx=clamp(cx,.5/z,1-.5/z);cy=clamp(cy,.5/z,1-.5/z);
  for(const [el,vid] of [[box,v],[other,alt]]){
   const {w,h}=frame(el);
   if(w<=0||h<=0||!active){
    el.style.clipPath=vid.style.transform='';
    continue
   }
   el.style.clipPath='inset('+(el.clientHeight-h)/2+'px '+(el.clientWidth-w)/2+'px)';
   vid.style.transform='translate3d('+(w*z*(.5-cx))+'px,'+(h*z*(.5-cy))+'px,0) scale('+z+')';
  }
  if(button.getAttribute('aria-pressed')!==String(active)){
   pair.classList.toggle('magnified',active);
   button.setAttribute('aria-pressed',active);
   button.innerHTML=icon(active?'shrink':'enlarge');
   button.setAttribute('aria-label',active?'Reset zoom':'Zoom in');
  }
  button.title=active?'Reset zoom (Z) · '+z.toFixed(1)+'×':'Zoom in (Z) · Drag to pan';
 }
 function reset(){zoom=1;cx=cy=.5;points.clear();start=null;paint()}
 function adjust(level,x=0,y=0){
  const nz=clamp(level,1,5);
  cx+=x/zoom-x/nz;cy+=y/zoom-y/nz;zoom=nz;paint()
 }
 function toggle(){if(zoom>1.001)reset();else adjust(2.5)}
 button.onclick=toggle;
 function geometry(){
  const [a,b]=points.values();
  return b?{x:(a.x+b.x)/2,y:(a.y+b.y)/2,d:Math.max(1,Math.hypot(a.x-b.x,a.y-b.y))}:{...a,d:0}
 }
 function begin(el,screen){
  start={...geometry(),el,r:frame(el),cx,cy,zoom,screen,moved:false};
 }
 for(const el of [box,other]){
  el.addEventListener('wheel',e=>{
   if(!current||!e.deltaY)return;
   const {w,h,x,y}=frame(el);
   if(!w||!h)return;
   e.preventDefault();
   adjust(zoom*Math.exp(-e.deltaY*(e.deltaMode ? .15 : e.ctrlKey ? .018 : .003)),clamp((e.clientX-x)/w,-.5,.5),clamp((e.clientY-y)/h,-.5,.5))
  },{passive:false});
  el.addEventListener('pointerdown',e=>{
   if(e.button!==0||e.target.closest('#broken')||points.size>=2)return;
   if(start&&start.el!==el)return;
   if(!points.size)block=0;
   points.set(e.pointerId,{x:e.clientX,y:e.clientY});
   el.setPointerCapture(e.pointerId);
   begin(el,current)
  });
  el.addEventListener('pointermove',e=>{
   if(!start||!points.has(e.pointerId)||start.screen!==current)return;
   points.set(e.pointerId,{x:e.clientX,y:e.clientY});
   const a=start,p=geometry(),r=a.r;
   if(!a.moved&&!a.d&&Math.hypot(a.x-p.x,a.y-p.y)<4)return;
   a.moved=true;block=performance.now()+550;
   if(!a.d&&a.zoom<=1)return;
   zoom=clamp(a.d?a.zoom*p.d/a.d:a.zoom,1,5);
   cx=a.cx+(a.x-r.x)/r.w/a.zoom-(p.x-r.x)/r.w/zoom;
   cy=a.cy+(a.y-r.y)/r.h/a.zoom-(p.y-r.y)/r.h/zoom;paint()
  });
  function end(e){
   if(!points.has(e.pointerId))return;
   const a=start;
   points.delete(e.pointerId);
   if(a?.moved||a?.d)block=performance.now()+550;
   if(points.size){begin(el,current);start.noSwipe=true;return}
   start=null;
   if(e.type!=='pointerup'||!a||a.noSwipe||a.d||!a.moved||a.zoom>1||a.screen!==current)return;
   const dx=e.clientX-a.x,dy=e.clientY-a.y;
   if(e.pointerType==='touch'&&Math.abs(dx)>55&&Math.abs(dx)>1.25*Math.abs(dy))go(dx>0?-1:1)
  }
  for(const type of ['pointerup','pointercancel','lostpointercapture'])el.addEventListener(type,end);
  el.addEventListener('click',e=>{
   if(e.detail&&performance.now()<block){e.preventDefault();e.stopImmediatePropagation()}
  },true)
 }
 const resize=new ResizeObserver(()=>{if(current&&zoom>1)paint()});
 resize.observe(box);resize.observe(other);
 return {reset,toggle,adjust,level:()=>zoom};
})();

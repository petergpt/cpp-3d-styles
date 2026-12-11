const terms=$('#query'), sections=$('#facets'), ordering=$('#sorts'), holder=$('#grid'), mapPanel=$('#cloud');
const quick={simple:'Simple'};
const choice=new Map([...Object.keys(quick),...Object.keys(kinds)].map(k=>[k,new Set()]));
const prefs='nightShift:style-auditions:layout:1';
let arranged=[],plan='number',pivot=null,isMap=true,randomKeys=new Map(),resultFrame=0,scores=null,panelsOpen=false,focusAfter=null;
const reduced=matchMedia('(prefers-reduced-motion:reduce)');

const collection=()=>arranged;
const classicGroups={'painting':'Painting','design':'Design','animation':'Animation','cinema':'Cinematography','traditions':'World traditions'};
let selectedGroup='',canvasRoute=false;
const inGroup=x=>!classics||!!x.classic&&(!selectedGroup||x.classic.category===classicGroups[selectedGroup]);
// Keep older, bookmarked collection links reachable as removable filters.
function scope(){
 const selected=Object.keys(quick).filter(k=>choice.get(k).size);
 if(!classics&&!subset&&selected.length)return '#'+selected.join('/');
 return classics?'#classics'+(selectedGroup?'/'+selectedGroup:''):subset?'#saved':canvasRoute&&isMap?'#canvas'+(plan==='number'?'':'/'+plan):''
}
function saveScope(){
 if(!current&&location.hash!==scope())history.replaceState(null,'',location.href.split('#')[0]+scope())
}
function scopeFromLink(){
 if(location.hash===scope()||byId.has(location.hash.slice(1)))return false;
 if(/^#(?:simple|new)(?:\/(?:simple|new))?$/.test(location.hash)){
  clearAll();classics=false;subset=false;selectedGroup='';canvasRoute=false;
  // Earlier releases linked to #new. Retire that scope, retaining Simple on combined links.
  if(location.hash.slice(1).split('/').includes('simple'))choice.get('simple').add(quick.simple);
  if(location.hash.includes('new'))saveScope();
  return true
 }
 for(const k of Object.keys(quick))choice.get(k).clear();
 const requested=location.hash.match(/^#canvas(?:\/([a-z]+))?$/);
 if(requested){
  clearAll();canvasRoute=true;isMap=true;classics=false;subset=false;selectedGroup='';
  if(Object.hasOwn(orders,requested[1]))plan=requested[1];
  if(requested[1]==='collection')plan='look';
  if(!requested[1]||clusters.includes(plan)||['visual','colour'].includes(plan))form='drift';
  if(plan==='shuffle')randomKeys=new Map(looks.map(x=>[x.id,Math.random()]));
  return true
 }
 const result=location.hash.match(/^#classics(?:\/([a-z]+))?$/);
 if(result&&looks.some(x=>x.classic)){
  classics=true;subset=false;
  selectedGroup=Object.hasOwn(classicGroups,result[1])&&looks.some(x=>x.classic?.category===classicGroups[result[1]])?result[1]:'';
 }else if(!location.hash||location.hash==='#saved'){
  subset=location.hash==='#saved';classics=false;selectedGroup='';
 }else return false;
 return true
}
const shortNames=matchMedia('(max-width:675px)');
function searchWidth(){terms.placeholder='Search'}
shortNames.addEventListener?.('change',searchWidth);searchWidth();
const tonalities={Red:'#de5940',Orange:'#ee913a',Gold:'#edc34e',Green:'#89ae6c',Teal:'#53bbb2',Blue:'#689bea',Violet:'#9c84d8',Pink:'#e785aa',Neutral:'#bcbeb8'};
function listFacets(){
 const shortcuts=document.createElement('div');shortcuts.className='quickChoices';
 for(const [k,val] of Object.entries(quick)){
  if(!looks.some(x=>facet(x,k)))continue;
  const row=document.createElement('div');row.className='facetLine';row.dataset.facet=k;
  row.innerHTML='<button type="button" aria-pressed="false" data-val="'+val+'">'+val+'<small></small></button>';
  shortcuts.append(row)
 }
 if(shortcuts.childElementCount)$('#facetChoices').prepend(shortcuts);
 for(const [k,name] of Object.entries(kinds)){
  let values=Array.from(new Set(looks.flatMap(x=>facetValues(x,k))));
  let preset=k==='colour'?colours:k==='scale'?scales:null;
  let counts=new Map(values.map(y=>[y,looks.filter(x=>facetValues(x,k).includes(y)).length]));
  values.sort((a,b)=>preset?preset.indexOf(a)-preset.indexOf(b):a.localeCompare(b,'en'));
  const row=document.createElement('section');row.className='facetLine';row.dataset.facet=k;
  row.innerHTML='<h3>'+name+'</h3><div>'+values.map(y=>'<button type="button" aria-pressed="false" data-val="'+safe(y)+'">'+(k==='colour'?'<span class="chip" style="background:'+tonalities[y]+'"></span>':'')+safe(y)+'<small>'+counts.get(y)+'</small></button>').join('')+'</div>';
  if(['look','subject','mood','colour'].includes(k))$('#technical').before(row);
  else $('#technical').append(row);
 }
}
function updateFacets(){
 let pool=looks.filter(x=>(!subset||marks.has(x.id))&&inGroup(x)&&(!scores||scores.has(x.id)));
 for(const row of $$('.facetLine')){
  const k=row.dataset.facet, available=pool.filter(x=>matches(x,k)),counts=new Map();
  for(const x of available)for(const word of facetValues(x,k))counts.set(word,(counts.get(word)||0)+1);
  for(const b of row.querySelectorAll('button')){
   let y=b.dataset.val,active=choice.get(k).has(y),n=counts.get(y)||0;
   b.setAttribute('aria-pressed',active);b.disabled=n===0&&!active;
   b.querySelector('small').textContent=n;b.setAttribute('aria-label',y+', '+n+' styles');
  }
 }
}
function refine(k,y){
 let g=choice.get(k);g.has(y)?g.delete(y):g.add(y);
 redraw();if(Object.hasOwn(quick,k))saveScope()
}
function matches(x,besides=''){
 for(const [k,g] of choice)if(k!==besides&&g.size&&!facetValues(x,k).some(y=>g.has(y)))return false;
 return true
}
function closePickers(except=''){
 if(except!=='facets'){sections.hidden=true;$('#facetButton').setAttribute('aria-expanded',false)}
 if(except!=='sorts'){ordering.hidden=true;$('#sortButton').setAttribute('aria-expanded',false)}
 if(except!=='menu')menu(false)
}
function openFacets(on){
 closePickers(on?'facets':'');sections.hidden=!on;
 $('#facetButton').setAttribute('aria-expanded',on);
 if(on){hideLens();updateFacets()}
}
function makeOrders(){
 const column=(name,keys)=>'<div><h3>'+name+'</h3>'+keys.map(k=>'<button data-sort="'+k+'">'+orders[k]+icon('check')+'</button>').join('')+'</div>';
 ordering.innerHTML=column('Group by',[...clusters,'camera'])+column('Order by',['number','name','visual','colour','bright','scale','speed','calm']);
}
function mergeFilters(){
 let n=0,div=$('#labels');div.replaceChildren();
 const pill=(text,cb)=>{
  let e=document.createElement('button');e.innerHTML=safe(text)+icon('close');e.setAttribute('aria-label','Remove '+text);e.onclick=cb;div.append(e)
 };
 if(pivot)pill('Like '+fmt(pivot.number)+' · '+pivot.style,()=>{pivot=null;redraw()});
 if(classics){n++;pill(classicGroups[selectedGroup]||'Art & design',()=>filter(false))}
 for(const [k,vals] of choice)for(const val of vals){n++;pill(val,()=>refine(k,val))}
 div.hidden=!n&&!pivot;
 if(n>1){let all=document.createElement('button');all.textContent='Clear filters';all.onclick=clearFacets;div.append(all)}
 $('#nFilters').hidden=n===0;$('#nFilters').textContent=n;$('#facetButton').classList.toggle('applied',n>0);
 $('#resetFacets').disabled=!n;
 $('#erase').hidden=!terms.value;
 const button=$('#sortButton');
 const label=pivot?'Closest first':(scores&&plan==='number'?'Best match':plan==='number'||plan==='shuffle'?'Group by':orders[plan]);
 button.querySelector('span').textContent=label;
 button.setAttribute('aria-label','Group and sort styles. '+label);button.title='Group and sort styles';
 for(const el of $$('#sorts button'))el.setAttribute('aria-pressed',!pivot&&el.dataset.sort===plan);
}
function arrange(){
 scores=resultScores(terms.value);
 arranged=looks.filter(x=>(!subset||marks.has(x.id))&&inGroup(x)&&(!scores||scores.has(x.id))&&matches(x));
 const dist=pivot?new Map(arranged.map(x=>[x.id,neighborScore(x,pivot)])):null;
 arranged.sort((x,y)=>(dist?dist.get(y.id)-dist.get(x.id):scores&&plan==='number'?scores.get(y.id)-scores.get(x.id):byOrder(plan,x,y))||x.number-y.number);
 if(pivot)arranged=arranged.slice(0,Math.max(12,Math.round(Math.sqrt(looks.length)*1.4)));
}
function updateCounts(){
 showStorage();
 const n=arranged.length;
 $('#every span').textContent=looks.length;$('#saved span').textContent=looks.filter(x=>marks.has(x.id)).length;
 $('#every').setAttribute('aria-pressed',!subset);$('#saved').setAttribute('aria-pressed',subset);$('#saved span').hidden=!marks.size;
 $('#saved').setAttribute('aria-label','Bookmarks, '+$('#saved span').textContent);
 const refined=classics||n!==(subset?looks.filter(x=>marks.has(x.id)).length:looks.length);
 $('#resultCount').textContent=refined?(n===1?'1 style':n+' styles'):'';
 $('#useFacets').textContent='Show '+n+(n===1?' style':' styles');
 $('#allPlay').disabled=!n;$('#allPlay').lastChild.nodeValue=refined?'Play '+n:subset?'Play saved':'Play all';
 $('#return span').textContent=isMap?'All styles':subset?'Bookmarks':refined?'Results':'Index';
 $('#listMode').setAttribute('aria-pressed',!isMap);$('#mapMode').setAttribute('aria-pressed',isMap);
 if(isMap&&n)repaint();
}
function tile(x){
 const e=document.createElement('article');e.className='tile';e.dataset.id=x.id;
 const second=viewingExample(x);
 e.innerHTML='<a href="#'+(second?'examples/':'')+x.id+'"><span class="art"><img width="544" height="306" decoding="async" loading="lazy" alt="" src="'+imagePath(x)+'"></span><span class="cap"><span class="num">'+fmt(x.number)+'</span><span>'+safe(x.style)+'</span></span></a><button class="book">'+icon('bookmark')+'</button>';
 const a=e.firstChild,b=e.lastChild;useMark(b,x.id);
 const description=second?x.other.title+'. '+x.other.note:x.description;
 a.querySelector('img').alt=description||'';
 a.setAttribute('aria-label',fmt(x.number)+' · '+x.style);
 if(description)a.setAttribute('aria-description',description);
 b.onclick=()=>toggle(x.id);
 a.onpointerenter=event=>{if(event.pointerType==='mouse'&&!reduced.matches&&sections.hidden&&ordering.hidden)peek(a.firstChild,x)};
 a.onpointerleave=stopPreview;
 a.onfocus=()=>{if(a.matches(':focus-visible')&&!current&&!reduced.matches)peek(a.firstChild,x)};
 a.onblur=stopPreview;
 a.onclick=f=>{if(f.metaKey||f.ctrlKey||f.shiftKey)return;f.preventDefault();enter(x.id,false)};
 return e
}
const made=new Map();
function draw(reset=true){
 stopPreview();arrange();mergeFilters();updateCounts();
 if(!sections.hidden)updateFacets();
 const n=arranged.length, inMap=isMap&&n>0;
 holder.hidden=inMap;mapPanel.hidden=!inMap;document.body.classList.toggle('mapping',inMap);
 if(!n){
  mapExit();
  const noMarks=subset&&!looks.some(x=>marks.has(x.id));
  holder.innerHTML='<div id="empty">'+icon(noMarks?'bookmark':'search')+'<h3>'+(noMarks?'Your bookmarks':'No matching styles')+'</h3><p>'+(noMarks?'Use the heart on a style to save it here.':'Try a shorter search or clear a filter.')+'</p><button id="backAll">Browse all styles</button></div>';
  $('#backAll').onclick=()=>{clearAll();filter(false)};return
 }
 if(inMap){holder.replaceChildren();mapArrange(reset);return}
 mapExit();
 const frag=document.createDocumentFragment();
 let group='';
 for(const x of arranged){
  if(wantsClusters()&&group!==facet(x,plan)){
   const title=document.createElement('h2');title.className='indexHeading';title.textContent=group=facet(x,plan);frag.append(title)
  }
  const key=viewingExample(x)?x.id+'-second':x.id;
  let e=made.get(key);
  if(!e){e=tile(x);made.set(key,e)}
  else useMark(e.lastChild,x.id);
  frag.append(e)
 }
 holder.replaceChildren(frag)
}
function clearFacets(){for(const a of choice.values())a.clear();classics=false;selectedGroup='';redraw();saveScope()}
function clearAll(){for(const a of choice.values())a.clear();terms.value='';pivot=null;plan='number'}
function redraw(top=true){
 cancelAnimationFrame(resultFrame);
 if(top)window.scrollTo(0,0);
 draw(top)
}
function filter(s,c=false){subset=s;classics=c;selectedGroup='';closePickers();redraw();saveScope()}
function changeMode(on){
 isMap=on;closePickers();redraw();
 if(canvasRoute)saveScope();
 try{localStorage.setItem(prefs,isMap?'canvas':'grid')}catch{}
}
function similar(x){
 leave();clearAll();subset=false;classics=false;selectedGroup='';pivot=x;redraw();if(!byId.has(location.hash.slice(1)))saveScope()
}
function restoreBrowse(){
 isMap=location.hash!=='#index';
 listFacets();makeOrders();scopeFromLink();draw()
}
function focusOn(old){
 if(isMap&&arranged.length){mapReturn(old);return}
 const link=$('.tile[data-id="'+old+'"] a');
 if(link){link.focus({preventScroll:true});link.closest('.tile').scrollIntoView({block:'nearest'});stopPreview()}
}
function browseKeys(e,k){
 if(e.target===terms){
  if(k==='escape'){if(terms.value){terms.value='';redraw()}else terms.blur();e.preventDefault()}
  if(k==='enter'&&arranged.length){e.preventDefault();terms.blur();enter(arranged[0].id,false)}
  return
 }
 if(k==='escape'&&(!sections.hidden||!ordering.hidden)){closePickers();return}
 if(k==='/'){e.preventDefault();closePickers();terms.focus({preventScroll:true});terms.select();return}
 if(k==='j'){e.preventDefault();if(!e.repeat)newShuffle();return}
 if(k==='m'||k==='g'){e.preventDefault();changeMode(k==='m');return}
 if(isMap&&arranged.length&&mapKeys(e,k))return;
 const anchor=e.target.closest('.tile')||$('.tile:hover');
 if(anchor&&(k==='b'||k==='s')){toggle(anchor.dataset.id);e.preventDefault()}
}
$('#every').onclick=()=>{if(!subset)for(const k of Object.keys(quick))choice.get(k).clear();filter(false)};$('#saved').onclick=()=>filter(true);
$('#allPlay').onclick=()=>{if(arranged.length)enter(arranged[0].id,true)};
$('#listMode').onclick=()=>changeMode(false);$('#mapMode').onclick=()=>changeMode(true);
$('#sortButton').onclick=()=>{
 let on=ordering.hidden;closePickers(on?'sorts':'');ordering.hidden=!on;
 $('#sortButton').setAttribute('aria-expanded',on);stopPreview();hideLens();
};
ordering.onclick=e=>{
 const b=e.target.closest('button');if(!b)return;
 plan=b.dataset.sort;pivot=null;dismissHint();
 if(plan==='shuffle'){newShuffle();return}
 if(isMap){
  if(form==='globe'&&(wantsClusters()||['visual','colour'].includes(plan)))form='drift';
  else if(form==='drift'&&plan==='number'&&groupings.length)form='globe'
 }
 closePickers();redraw();if(canvasRoute)saveScope()
};
$('#facetButton').onclick=()=>{stopPreview();openFacets(sections.hidden)};
sections.onclick=e=>{
 const b=e.target.closest('[data-val]');
 if(b)refine(b.closest('.facetLine').dataset.facet,b.dataset.val);
};
$('#resetFacets').onclick=clearFacets;$('#useFacets').onclick=()=>openFacets(false);
terms.onfocus=()=>closePickers();
$('#searchBox').onclick=e=>{if(!e.target.closest('button'))terms.focus()};
terms.oninput=()=>{
 pivot=null;cancelAnimationFrame(resultFrame);
 resultFrame=requestAnimationFrame(()=>redraw())
};
$('#erase').onclick=()=>{terms.value='';terms.focus();redraw()};
document.addEventListener('pointerdown',e=>{
 if(e.target.closest('#facets,#facetButton,#sortBox,.more'))return;
 closePickers()
});
window.addEventListener('scroll',()=>{if(!isMap)stopPreview()},{passive:true});

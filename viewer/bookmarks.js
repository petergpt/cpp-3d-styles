// Stable production IDs survive sorting, new releases and older downloads.
// Local and personal collections never migrate into each other silently.
const personal=document.documentElement.hasAttribute('data-personal');
const validKey=s=>typeof s==='string'&&/^\d{2,6}[a-d]$/.test(s);
let owner='',storageMode=personal?'loading':'browser',legacy=new Set(),busy=Promise.resolve();
const bookPending=new Set();
const readLocal=()=>{
 try{
  const a=JSON.parse(localStorage.getItem(storeKey)||'[]');
  if(Array.isArray(a))return new Set(a.filter(validKey));
 }catch{}
 return null
};
function saveLocal(){
 try{
  localStorage.setItem(storeKey,JSON.stringify([...marks]));
  return true
 }catch{return false}
}
function labelStorage(){
 return ({account:'Private to your account here',browser:'Only in this browser',loading:'Checking bookmarks…',
  session:'Only in this tab · Download to keep',offline:'Account unavailable · Download to keep'})[storageMode]
}
function useMark(e,id){
 const has=marks.has(id),working=bookPending.has(id);
 const label=(has?'Remove bookmark for ':'Bookmark ')+byId.get(id).style;
 e.setAttribute('aria-pressed',has);
 e.setAttribute('aria-label',label);
 e.title=label+' (B) · '+labelStorage();
 e.setAttribute('aria-busy',String(working))
}
function showStorage(){
 const msg=labelStorage(),n=[...legacy].filter(id=>!marks.has(id)).length;
 $('#bookTools').hidden=!subset;
 $('#bookInfo').textContent=msg;
 $('#saved').title='Bookmarks · '+msg;
 $('#loadOld').hidden=storageMode!=='account'||!n;
 $('#loadOld').textContent='Add '+n+' from this browser';
 $('#downloadMarks').disabled=$('#export').disabled=!marks.size;
}
function counts(){updateCounts()}
function refreshHearts(){
 if(focusNode&&!previewHeart.hidden)useMark(previewHeart,focusNode.x.id);
 if(current)useMark($('#saveCurrent'),current)
}
function refreshMarks(){
 refreshHearts();
 for(const el of $$('.tile .book'))useMark(el,el.closest('.tile').dataset.id);
 if(subset&&!current)draw(false);else{counts();if(isMap)repaint()}
}
function say(t,download=false){
 clearTimeout(toastClock);const bar=$('#toast');
 bar.textContent=t;
 if(download){const btn=document.createElement('button');btn.textContent='Download bookmarks';btn.onclick=()=>downloadBookmarks(download===true?[]:download);bar.append(btn)}
 bar.hidden=false;toastClock=setTimeout(()=>bar.hidden=true,download?10000:2650)
}
function enqueueBook(fn){
 busy=busy.then(fn,fn).catch(()=>say('Could not update bookmarks.',marks.size>0));return busy
}
async function account(op='',ids=[]){
 const timer=new AbortController(),alarm=setTimeout(()=>timer.abort(),7000);
 try{
  const res=await fetch('/api/bookmarks',{cache:'no-store',credentials:'same-origin',redirect:'error',signal:timer.signal,
    ...(op?{method:'POST',headers:{'Content-Type':'application/json','X-Bookmark-Owner':owner},body:JSON.stringify({op,ids})}:{})});
  if(!res.ok)throw Object.assign(new Error(),{status:res.status});
  const o=await res.json();
  if(!/^[a-f0-9]{64}$/.test(o.owner)||!Array.isArray(o.ids)||!o.ids.every(validKey))throw Error();
  if(op&&o.owner!==owner)throw Object.assign(new Error(),{status:409});
  owner=o.owner;storageMode='account';marks=new Set(o.ids)
 }finally{clearTimeout(alarm)}
}
async function readAccount(){
 const formerOwner=owner,previous=storageMode,old=[...marks].join(' ');
 try{
  await account();
  // A fresh login may replace this tab's previous user.
  if(formerOwner&&owner!==formerOwner){
   $('#toast').hidden=true;
   if(current&&subset)leave()
  }
 }catch(e){
  if(e.status===401||e.status===403){owner='';marks.clear()}
  storageMode='offline'
 }
 if(storageMode!==previous||old!==[...marks].join(' '))refreshMarks()
}
function restore(){
 const saved=readLocal();
 if(personal){
  legacy=saved||new Set();
  enqueueBook(readAccount)
 }else if(saved){marks=saved;storageMode='browser'}
 else storageMode='session'
}
let changedHere=false;
async function commitMarks(op,ids,importing=false){
 const removing=op==='remove',start=marks.size;
 if(personal&&owner){
  try{
   await account(op,ids);
  }catch(e){
   if([401,403,409].includes(e.status)){
    owner='';marks.clear();storageMode='loading';refreshMarks();
    await readAccount();say('Account changed. Check your bookmarks and try again.');return
   }
   // Don't suggest that a failed removal was accepted remotely.
   storageMode='offline';
   refreshMarks();
   say(removing?'Couldn’t remove this bookmark. Try again.':'Couldn’t save to your account.',removing?false:ids);return
  }
 }else{
  for(const id of ids)removing?marks.delete(id):marks.add(id);
  if(!personal)storageMode=saveLocal()?'browser':'session';
  else{storageMode='offline';changedHere=true}
 }
 refreshMarks();
 if(['session','offline'].includes(storageMode)){
  say('This tab only.',!!marks.size);return
 }
 const place=personal?' to your account':' in this browser';
 const total=Math.max(0,marks.size-start);
 say(importing?(total?total+' bookmark'+(total===1?'':'s')+' added'+place:'Already bookmarked'):
  removing?'Bookmark removed':'Saved'+place)
}
function changeMarks(op,ids,importing=false){
 if(!ids.length)return;
 ids=ids.filter(id=>!bookPending.has(id));
 if(!ids.length)return;
 for(const id of ids)bookPending.add(id);
 refreshHearts();
 return enqueueBook(async()=>{
  try{await commitMarks(op,ids,importing)}
  finally{for(const id of ids)bookPending.delete(id);refreshHearts();
   for(const el of $$('.tile .book[aria-busy=true]'))useMark(el,el.closest('.tile').dataset.id)}
 })
}
function toggle(id){
 if(!id||bookPending.has(id))return;
 if(storageMode==='loading'){say('Checking your bookmarks. Try again in a moment.');return}
 return changeMarks(marks.has(id)?'remove':'add',[id])
}
function downloadBookmarks(extra=[]){
 if(!marks.size&&!extra.length)return;
 const out={format:exportType,saved:[...new Set([...marks,...extra])].map(id=>{
   const x=byId.get(id);
   return x?{id,number:x.number,style:x.style,sha256:x.sha256,recipe:brief(x)}:{id}
 })};
 const url=URL.createObjectURL(new Blob([JSON.stringify(out,null,2)],{type:'application/json'}));
 const a=document.createElement('a');a.download='C++ 3D Styles - Bookmarks.json';a.href=url;a.click();
 setTimeout(()=>URL.revokeObjectURL(url),5000)
}
$('#loadOld').onclick=()=>changeMarks('add',[...legacy].filter(id=>!marks.has(id)),true);
$('#downloadMarks').onclick=$('#export').onclick=()=>downloadBookmarks();
$('#import').onclick=()=>$('#file').click();
$('#file').onchange=async e=>{
 try{
  const file=e.target.files[0];if(!file)return;
  const o=JSON.parse(await file.text());
  if(o.format!==exportType||!Array.isArray(o.saved))throw Error();
  const ids=[...new Set(o.saved.map(m=>m?.id).filter(validKey))];
  if(ids.length>4096)throw Error();
  if(!ids.length){say('This file has no bookmarks.');return}
  await changeMarks('add',ids,true)
 }catch{say('Choose a bookmarks JSON file.')}finally{e.target.value=''}
};
window.addEventListener('storage',e=>{
 if(e.key!==storeKey&&e.key!==null)return;
 if(personal){legacy=readLocal()||new Set();showStorage()}
 else if(storageMode==='browser'){restore();refreshMarks()}
});
if(personal){
 const check=()=>{if(!document.hidden&&!changedHere)enqueueBook(readAccount)};
 window.addEventListener('pageshow',e=>{if(e.persisted)check()});
 document.addEventListener('visibilitychange',check)
}

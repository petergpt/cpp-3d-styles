function directions(x){
 const r=x.recipe;
 return [['Form',r.form],['Surface',r.surface],['Light and camera',r.optics],['Movement',r.timing]]
}
function brief(x){
 const r=x.recipe,n=fmt(x.number);
 const srcLink=x.entry?[x.entry.main,x.entry.start].filter(Boolean).join(' → '):r.source;
 return [
  'Use the visual language of '+x.style+' (C++ 3D Styles #'+n+') for my brief. Apply these techniques to the new subject and keep its own story and timing.',
  x.classic?.direction||r.signature,'',
  ...directions(x).map(([k,v])=>k+' — '+v),
  '',
  'Reference scene — '+x.action,
  'Check the result — '+(x.risk||r.check),
  'Build real geometry, lighting and motion in C++. Check the silhouettes, contacts and reflections both in motion and on still frames.',
  '',
  'In the cpp-3d-styles repository use python3 styles.py code '+x.number+' for the entry points or python3 styles.py extract '+x.number+' ./study-'+x.number+' for editable C++. Inside the skill, use scripts/styles.py instead. The downloaded C++ works separately.',
  srcLink?'With the C++ source, start at src/'+x.id.slice(0,-1)+'/ — '+srcLink+'.':'',
  x.entry?x.entry.keep+' '+x.entry.change:''
 ].join('\n').trim()
}
async function copyBrief(x){
 const value=brief(x);
 let ok=false;
 if(navigator.clipboard){try{await navigator.clipboard.writeText(value);ok=true}catch{}}
 if(!ok){
  const button=document.activeElement;
  const a=document.createElement('textarea');a.value=value;a.readOnly=true;a.rows=6;
  a.setAttribute('aria-label','Agent brief');a.style='position:fixed;inset:0 auto auto 0;width:2px;height:2px;opacity:0';
  $('#player').append(a);a.focus({preventScroll:true});a.select();try{ok=document.execCommand('copy')}catch{}
  if(ok){a.remove();button?.focus?.({preventScroll:true})}
  else{a.removeAttribute('style');details(true);$('#shareLine').after(a);a.focus();a.select()}
 }
 if(ok){
  if(current===x.id)updateCopyButton(true)
 }else say('Your brief is selected. Copy the text.')
}
function takeRecipe(x){
 const {id,number,style,title,collection,action,mechanism,risk,control,transfer,sha256,recipe}=x;
 const out={id,number,style,title,collection,action,mechanism,risk,control,transfer,sha256,frameRate:24,frames:144,recipe};
 if(x.description)out.posterDescription=x.description;
 if(x.entry)out.entry=x.entry;
 if(x.other)out.other=x.other;
 if(x.classic)out.tradition={name:x.classic.tradition,category:x.classic.category,aliases:x.classic.aliases,direction:x.classic.direction};
 const a=document.createElement('a');
 a.download='Style '+number+' - '+style.replace(/[^a-z0-9 -]/gi,'')+'.json';
 a.href=URL.createObjectURL(new Blob([JSON.stringify(out,null,2)+'\n'],{type:'application/json'}));a.click();
 setTimeout(()=>URL.revokeObjectURL(a.href),4000)
}
function viewerNotes(x){
 const r=x.recipe,row=([k,v])=>'<h4>'+safe(k)+'</h4><p>'+safe(v)+'</p>';
 const source=$('#sources').hidden?'':'<a id="buildStudy" href="viewer/media/builds/'+x.id+'.zip" download="Style '+x.number+' - C++.zip">'+icon('down')+' C++ source</a>';
 $('#copy').innerHTML='<h3>Recipe</h3><p>'+safe(x.classic?.direction||r.signature)+'</p>'+
   directions(x).map(row).join('')+
   '<div id="shareLine" class="links">'+source+'<button id="takeRecipe">'+icon('down')+' Recipe JSON</button></div>';
 $('#notes').scrollTop=0;
 $('#takeRecipe').onclick=()=>takeRecipe(x)
}

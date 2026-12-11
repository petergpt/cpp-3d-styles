// Retain one tiny texture per film. Stream a bounded number of high-detail
// surfaces into an LRU cache. One instanced draw regardless of visible count.
const surfaceData=@@TEXTURES@@;
const Surface=(()=>{
 const hosted=false; // The downloadable viewer always carries self-contained script packs.
 const pages=new Map(),loading=new Set(),small=new Map(),sharp=new Map(),waiting=new Set(),failed=new Set();
 const ready=[],wanted=new Set(),interest=new Map(),priority=[];
 const budgetData=!!(navigator.connection?.saveData||/^(slow-2g|2g)$/.test(navigator.connection?.effectiveType));
 // A split-screen Retina desktop has the same pixels as a wide one.
 const compactDevice=(navigator.deviceMemory||8)<4||(navigator.hardwareConcurrency||8)<4||
   !!(navigator.userAgentData?.mobile??/iPhone|iPod|Android.+Mobile/i.test(navigator.userAgent));
 const dense=!!(surfaceData.first&&!budgetData&&(!compactDevice||devicePixelRatio>=1.25));
 const posterPack=dense?surfaceData.first:surfaceData.pack;
 const pack=hosted&&posterPack,posterW=posterPack?.w||160,posterH=posterPack?.h||90;
 let offsets=null,payload=null,received=0,streaming=false,mipped=false;
 const lowSlots=new Map(looks.map((x,i)=>[x.id,i]));
 const context2d=document.createElement('canvas');
 const layers=new Float32Array((looks.length+24)*24),available=[];
 const maxSharp=compactDevice?48:104;
 const maxNative=compactDevice?9:28,prints=new Map(),largeKeys=new Set(),localImages=new Map();
 let flatScale=1,flatCost=0,flatTimer=0,refine=false;
 let canvas=mapEl,gl=null,flat=null,program,texA,texB,verts,view,curve,eye,triangles,started=false,frameID=0;
 const rgb=x=>{let c=parseInt(x.visual.palette[0].slice(1),16);return[(c>>16)/255,(c>>8&255)/255,(c&255)/255]};
 const packed=new Map(looks.map(x=>[x.id,rgb(x)]));
 // One video decoder supplies the whole field. Its clock is independent of
 // the camera. Only a newly presented video frame needs a GPU upload.
 const full=surfaceData.motion;
 const tiers=[full,full?.clear,full?.standard,full?.mobile].filter(Boolean);
 let reel=budgetData?(full?.mobile||full):compactDevice?(full?.standard||full):full;
 let testingSpeed=!!(hosted&&pack&&full?.mobile&&reel!==full.mobile),speedTimer=0,bandwidth=Infinity;
 let video=null,filmTexture=null,filmCanvas=null,filmContext=null,filmURL='',mediaURL='';
 let running=false,filmReady=false,filmDirty=false,suspended=false,blocked=false,problem='';
 let filmStart=0,callback=0,lastEvent=0,attempt=0,watching=false,wake=null,transport='',decoding=false;
 let movieFrames=0,uploads=0,drawn=0,presented=-1,lastTime=-1,lingering=null,lingerTimer=0,lastList=[];
 let mipLevels=0;
 const canRun=()=>!!reel&&!suspended&&!document.hidden&&motion&&!reduced.matches&&(!!lingering||mapActive()&&field.length>0);
 function configureFilm(){
   gl.activeTexture(gl.TEXTURE2);
   const r=reel||{cols:1,rows:1,w:1,h:1};
   // Never average across a neighbouring film when downsampling the reel.
   const aligned=r.w|r.h;
   mipLevels=aligned%8===0?3:aligned%4===0?2:aligned%2===0?1:0;
   gl.uniform4f(gl.getUniformLocation(program,'grid'),r.cols,r.rows,r.w,r.h);
   gl.uniform1f(gl.getUniformLocation(program,'levels'),mipLevels);
   gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_MIN_FILTER,mipLevels?gl.LINEAR_MIPMAP_LINEAR:gl.LINEAR);
   gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_MAX_LEVEL,mipLevels)
 }
 function bestStream(rate){
   const limit=gl?gl.getParameter(gl.MAX_TEXTURE_SIZE):4096;
   return tiers.slice(tiers.indexOf(reel)).find(r=>r.cols*r.w<=limit&&r.rows*r.h<=limit&&r.bytes<=rate*6800&&(gl||r===full.mobile))||full?.mobile||reel
 }
 function selectStream(rate){
   if(!testingSpeed)return;
   testingSpeed=false;clearTimeout(speedTimer);bandwidth=rate;
   reel=bestStream(rate);
   if(gl&&filmTexture)configureFilm();
   syncFilm()
 }
 function prepareFilm(){
   filmTexture=gl.createTexture();gl.activeTexture(gl.TEXTURE2);gl.bindTexture(gl.TEXTURE_2D,filmTexture);
   gl.uniform1i(gl.getUniformLocation(program,'reel'),2);
   configureFilm();
   gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_WRAP_S,gl.CLAMP_TO_EDGE);
   gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_WRAP_T,gl.CLAMP_TO_EDGE);
   gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_MAG_FILTER,gl.LINEAR);
   gl.texImage2D(gl.TEXTURE_2D,0,gl.RGBA,1,1,0,gl.RGBA,gl.UNSIGNED_BYTE,null)
 }
 function stopFilm(){
   stopDetails();
   running=false;attempt++;
   if(callback){video.cancelVideoFrameCallback?.(callback);callback=0}
   if(video&&!video.paused)video.pause()
 }
 function failFilm(reason){
   stopFilm();filmReady=false;problem=reason;
   if(mediaURL){URL.revokeObjectURL(mediaURL);mediaURL=''}
   // A browser may support H.264 while rejecting a particular frame size.
   // Retire the failed decoder completely before trying the next resolution.
   const lower=tiers[tiers.indexOf(reel)+1];
   if(lower){
    if(video){
     video.onerror=video.onplaying=video.onpause=video.onloadeddata=null;
     video.removeAttribute('src');video.load();video=null
    }
    reel=lower;problem=filmURL='';blocked=filmDirty=false;
    lastTime=presented=-1;filmCanvas=filmContext=null;
    if(gl&&filmTexture)configureFilm();
    queueMicrotask(syncFilm)
   }
   repaint()
 }
 function nextFrame(){
   if(!running||callback||!video.requestVideoFrameCallback)return;
   callback=video.requestVideoFrameCallback((now,meta)=>{
    callback=0;
    if(!canRun()){stopFilm();return}
    movieFrames++;lastEvent=now;
    if(meta.mediaTime!==presented){presented=meta.mediaTime;filmDirty=true}
    if(lingering&&!mapActive())paint(lingering,now);else repaint();
    nextFrame()
   })
 }
 function playFilm(){
   if(!running||!filmURL||problem||blocked)return;
   if(!video.hasAttribute('src'))video.src=filmURL;
   const ticket=++attempt;
   lastEvent=performance.now();nextFrame();
   video.play().catch(e=>{
    if(!running||ticket!==attempt)return;
    if(e.name==='NotAllowedError'||e.name==='AbortError'){
     stopFilm();blocked=true;repaint()
    }else failFilm('playback')
   })
 }
 async function receiveFilm(bits){
   if(transport!=='script'||decoding||filmURL)return;
   decoding=true;
   try{
    // Chunk boundaries are multiples of four. Yield between batches to keep
    // input responsive even with a large offline movie and an older decoder.
    const parts=[],step=1048576;
    let start=performance.now();
    for(let i=0;i<bits.length;i+=step){
     if(!running)await new Promise(resolve=>{wake=resolve});
     parts.push(bytes(bits.slice(i,i+step)));
     if(performance.now()-start>2.5){
      if(globalThis.scheduler?.yield)await scheduler.yield();
      else await new Promise(resolve=>setTimeout(resolve,0));
      start=performance.now()
     }
    }
    mediaURL=URL.createObjectURL(new Blob(parts,{type:'video/mp4'}));
    filmURL=mediaURL;playFilm()
   }catch{failFilm('offline video')}finally{decoding=false}
 }
 function loadFilm(){
   reel=bestStream(Infinity);
   video=document.createElement('video');
   video.muted=true;video.defaultMuted=true;video.playsInline=true;video.loop=true;
   video.preload='auto';video.disablePictureInPicture=true;
   video.onerror=()=>failFilm('video '+(video.error?.code||'unavailable'));
   video.onloadeddata=()=>{filmDirty=true;if(running)repaint()};
   video.onplaying=()=>{if(!canRun()){stopFilm();return}nextFrame();repaint()};
   video.onpause=()=>{
    if(running&&video.paused&&canRun()){stopFilm();blocked=true;repaint()}
   };
   if(!hosted&&reel.page){
    transport='script';
    const page=document.createElement('script');
    window.atlasMotion=receiveFilm;
    page.src=reel.page;page.async=true;
    page.onload=page.onerror=()=>{
     page.remove();if(!decoding&&!filmURL&&!problem)failFilm('missing offline video')
    };
    document.head.append(page)
   }else{
    transport=hosted?'http':'file';filmURL=reel.url;playFilm()
   }
 }
 function syncFilm(){
   if(!reel||!started||problem||testingSpeed)return;
   if(!canRun()){if(running)stopFilm();return}
   if(running||blocked)return;
   running=true;
   if(wake){const resume=wake;wake=null;resume()}
   if(!video)loadFilm();else if(filmURL)playFilm()
 }
 function watchFilm(){
   if(!reel||watching||!started)return;
   watching=true;
   const watch=new MutationObserver(syncFilm);
   for(const el of [mapPanel,document.getElementById('player'),document.getElementById('motion')]){
    if(el)watch.observe(el,{attributes:true,attributeFilter:['hidden','aria-pressed']})
   }
   const retry=()=>{if(blocked){blocked=false;syncFilm()}};
   document.addEventListener('pointerdown',retry,true);
   document.addEventListener('keydown',retry,true);
   document.addEventListener('visibilitychange',syncFilm);
   reduced.addEventListener?.('change',syncFilm);
   window.addEventListener('pagehide',e=>{
    suspended=true;stopFilm();
    if(!e.persisted&&mediaURL)URL.revokeObjectURL(mediaURL)
   });
   window.addEventListener('pageshow',()=>{suspended=false;syncFilm()})
 }
 function hold(id){
   clearTimeout(lingerTimer);lingering=null;
   if(id&&running&&filmReady&&lastList.length){
    lingering=lastList.slice();
    lingerTimer=setTimeout(()=>{lingering=null;syncFilm()},400)
   }
   syncFilm()
 }
 function refreshFilm(time){
   if(!reel)return;
   watchFilm();syncFilm();
   if(!running||!video||video.readyState<2||video.seeking)return;
   // Some engines stop delivering callbacks for detached videos. Check the
   // playback clock only if several consecutive frames have gone missing.
   if(!video.requestVideoFrameCallback||time-lastEvent>3000/(reel.fps||24)){
    const now=Math.floor(video.currentTime*(reel.fps||24));
    if(now!==lastTime){lastTime=now;filmDirty=true;movieFrames++}
   }
   if(!filmDirty&&filmReady)return;
   const w=video.videoWidth,h=video.videoHeight;
   if(w!==reel.cols*reel.w||h!==reel.rows*reel.h){failFilm('video dimensions');return}
   try{
    if(gl){
     gl.activeTexture(gl.TEXTURE2);
     gl.texImage2D(gl.TEXTURE_2D,0,gl.RGBA,gl.RGBA,gl.UNSIGNED_BYTE,video);
     if(mipLevels)gl.generateMipmap(gl.TEXTURE_2D);
     if(!filmReady&&gl.getError()!==gl.NO_ERROR)throw Error('video texture')
    }else{
     if(!filmCanvas){
      filmCanvas=document.createElement('canvas');filmCanvas.width=w;filmCanvas.height=h;
      filmContext=filmCanvas.getContext('2d',{alpha:false})
     }
     filmContext.drawImage(video,0,0)
    }
    if(!filmReady)filmStart=time;
    filmReady=true;filmDirty=false;uploads++
   }catch(e){
    if(gl&&e.name==='SecurityError'){fallback(e);filmDirty=true;repaint()}
    else failFilm('upload')
   }
 }
 function still(key,target){
   if(!filmReady||!video||video.readyState<2||!mapActive()||!target?.width||!target.height)return false;
   const slot=lowSlots.get(key);
   if(slot==null||!lastList.some(t=>t.tex===key&&t.alpha>.01))return false;
   const source=flat?filmCanvas:video;
   if(!source)return false;
   try{
    const context=target.getContext('2d');if(!context)return false;
    context.save();
    try{
     context.resetTransform();context.globalAlpha=1;
     const fine=closeups.get(key);
     if(fine?.arrived&&fine.el.readyState>=2)context.drawImage(fine.el,0,0,target.width,target.height);
     else context.drawImage(source,(slot%reel.cols)*reel.w+1,Math.floor(slot/reel.cols)*reel.h+1,reel.w-2,reel.h-2,0,0,target.width,target.height)
    }finally{context.restore()}
    return true
   }catch{return false}
 }
 function videoReport(){
   if(!reel)return null;
   return {source:transport,ready:filmReady,running,blocked,error:problem,decoding,frames:movieFrames,uploads,
    time:video?.currentTime||0,fps:reel.fps,cells:drawn,width:reel.w,held:!!lingering,close:[...closeups.keys()]}
 }
 @@closeups.js@@
 const V=`#version 300 es
 precision highp float;
 layout(location=0) in vec4 pos;
 layout(location=1) in vec4 axes;
 layout(location=2) in vec4 effect;
 layout(location=3) in vec4 tex;
 layout(location=4) in vec4 tint;
 layout(location=5) in vec4 anchor;
 layout(location=6) in vec2 coord;
 uniform vec2 viewport;
 uniform vec3 lens;
 uniform vec4 perspective;
 out vec2 local;
 out float front;
 flat out vec4 size;
 flat out vec4 sheet;
 flat out vec4 ops;
 flat out vec4 colour;
 vec2 project(vec2 p){
   return p*inversesqrt(1.+dot(p*lens.xy,p*lens.xy));
 }
 vec3 globePoint(vec2 angles){
   float r=cos(angles.y), h=sin(angles.y), z=r*cos(angles.x);
   float w=h*perspective.x-z*perspective.y;
   float d=z*perspective.x+h*perspective.y;
   float f=perspective.w*lens.z/(1.-perspective.z*d);
   return vec3(f*vec2(r*sin(angles.x),w),d-perspective.z);
 }
 void main(){
    float pad=clamp(pos.w*.14,1.75,33.);
    local=coord*(pos.zw*.5+pad);
    vec2 offset=mat2(axes.xy,axes.zw)*local;
    vec2 bent;
    front=1.;
    if(anchor.z==0.)bent=offset;
    else if(anchor.w>-.5){
      vec2 da=offset/vec2(max(.012,anchor.w)*lens.z,lens.z);
      vec3 vertex=globePoint(anchor.xy+da);
      bent=vertex.xy-globePoint(anchor.xy).xy;
      front=mix(1.,vertex.z,anchor.z);
    }else{
      bent=project(anchor.xy+offset)-project(anchor.xy);
    }
    vec2 xy=(pos.xy+mix(offset,bent,anchor.z))/viewport;
    gl_Position=vec4(xy.x*2.-1.,1.-xy.y*2.,0.,1.);
    size=vec4(pos.zw*.5,pad,0.);
    sheet=tex;
    ops=effect;
    colour=tint;
 }`;
 let lanes=1;
 const fragment=()=>`#version 300 es
 precision highp float;
 precision highp sampler2DArray;
 in vec2 local;
 in float front;
 flat in vec4 size;
 flat in vec4 sheet;
 flat in vec4 ops;
 flat in vec4 colour;
 uniform sampler2DArray prints;
 uniform sampler2DArray detail;
 uniform highp sampler2D reel;
 uniform highp sampler2D ${Array.from({length:slots},(_,i)=>'near'+i).join(',')};
 uniform vec4 grid;
 uniform float levels;
 out vec4 frag;
 void main(){
   vec2 halfSize=size.xy;
   float radius=ops.x*min(halfSize.x,halfSize.y);
   vec2 d=abs(local)-(halfSize-radius);
   float sd=length(max(d,vec2(0)))+min(max(d.x,d.y),0.)-radius;
   float aa=max(.24,.62*fwidth(sd));
   float edge=1.-smoothstep(-aa,aa,sd);
   vec2 per=local/halfSize;
   vec2 crop=vec2(min(1.,halfSize.x/(halfSize.y*1.77777778)),min(1.,halfSize.y*1.77777778/halfSize.x));
   vec2 coords=(per*.5+.5)*crop+(1.-crop)*vec2(ops.w,.5);
   vec2 dx=dFdx(coords),dy=dFdy(coords);
   float fade=1.-smoothstep(0.,size.z,max(0.,sd));
   float shade=(.15+.18*clamp(per.y+.33,0.,1.))*fade*fade;
   float opacity=ops.y*colour.a*smoothstep(-.008,.035,front);
   if(edge<.001){
     if(shade<.005)discard;
     frag=vec4(0.,0.,0.,shade*opacity);return;
   }
   vec3 col=colour.rgb;
   if(sheet.x>=0. && sheet.w<.999){
     // Older phones may only expose 256 array layers. Pack across a row
     // there and keep half a texel of the coarsest mip inside the cell.
     ${lanes===1?'col=textureGrad(prints,vec3(coords,sheet.x),dx,dy).rgb;':`
       const float n=${lanes}.;
       const float gutter=4./${posterW}.;
       vec3 uvw=vec3((mod(sheet.x,n)+clamp(coords.x,gutter,1.-gutter))/n,coords.y,floor(sheet.x/n));
       col=textureGrad(prints,uvw,dx*vec2(1./n,1.),dy*vec2(1./n,1.)).rgb;
     `}
   }
   if(sheet.y< -2.5){
     ${Array.from({length:slots},(_,i)=>(i?'else ':'')+(i===slots-1?'':'if(sheet.y> -'+(3.5+i)+')')+' col=textureGrad(near'+i+',coords,dx*.76,dy*.76).rgb;').join('\n')}
   }else if(sheet.y< -1.5){
     vec2 tile=vec2(mod(sheet.x,grid.x),floor(sheet.x/grid.x));
     float footprint=max(length(dx*grid.zw),length(dy*grid.zw));
     float lod=clamp(log2(max(1.,footprint))-.29,0.,levels);
     // Clamp to the interior of this film even at the coarsest sampled mip.
     vec2 pad=vec2(clamp(footprint,1.3,max(1.3,exp2(levels)*.51)))/grid.zw;
     vec2 uv=(tile+clamp(coords,pad,1.-pad))/grid.xy;
     vec3 movie=textureLod(reel,uv,lod).rgb;
     // Recover local contrast only on magnified samples. All four taps
     // stay inside this film; a clamp prevents halos on high-contrast edges.
     if(footprint<1.18){
       vec2 px=1./(grid.xy*grid.zw);
       vec3 l=textureLod(reel,uv-vec2(px.x,0.),0.).rgb;
       vec3 r=textureLod(reel,uv+vec2(px.x,0.),0.).rgb;
       vec3 a=textureLod(reel,uv-vec2(0.,px.y),0.).rgb;
       vec3 b=textureLod(reel,uv+vec2(0.,px.y),0.).rgb;
       vec3 band=movie-(l+r+a+b)*.25;
       movie+=clamp(band,-.071,.071)*(.88-.62*smoothstep(.34,1.18,footprint));
     }
     col=mix(col,movie,sheet.w);
   }else if(sheet.y>=0.){
     vec3 fine=textureGrad(detail,vec3(coords,sheet.y),dx,dy).rgb;
     col=mix(col,fine,sheet.w);
   }
   col*=ops.z;
   float rim=(1.-smoothstep(.0,1.18,-sd))*(.045+.10*pow(max(0.,.56-.39*per.y-.14*per.x),2.));
   col=mix(col,vec3(1.),rim);
   if(ops.x>.5){
     float fres=pow(min(1.,length(per)),8.);
     col+=fres*(.067-.041*per.y)*ops.x;
   }
   if(sheet.z>0.){
     float r=min(halfSize.y*.36,clamp(halfSize.y*.16,2.75,8.));
     vec2 q=local-vec2(1.,-1.)*max(vec2(0.),halfSize-.30*radius-1.76*r);
     vec2 p=vec2(abs(q.x),q.y)-vec2(.46,-.33)*r;
     float heart=(p.y<p.x?length(p):.707107*(p.x+p.y))-.54*r;
     col=mix(col,vec3(.053,.053,.07),.78*(1.-smoothstep(1.4*r-aa,1.4*r+aa,length(q))));
     col=mix(col,vec3(1.,.837,.478),1.-smoothstep(-aa,aa,heart));
   }
   frag=vec4(col*edge,edge+shade*(1.-edge))*opacity;
 }`;
 function shader(type,source){
   const obj=gl.createShader(type);
   gl.shaderSource(obj,source);gl.compileShader(obj);
   if(!gl.getShaderParameter(obj,gl.COMPILE_STATUS))throw Error(gl.getShaderInfoLog(obj));
   gl.attachShader(program,obj);gl.deleteShader(obj)
 }
 function allocate(unit,w,h,depth,mip){
   const t=gl.createTexture();gl.activeTexture(gl.TEXTURE0+unit);gl.bindTexture(gl.TEXTURE_2D_ARRAY,t);
   gl.texStorage3D(gl.TEXTURE_2D_ARRAY,mip,gl.RGBA8,w,h,depth);
   gl.texParameteri(gl.TEXTURE_2D_ARRAY,gl.TEXTURE_MIN_FILTER,gl.LINEAR);
   gl.texParameteri(gl.TEXTURE_2D_ARRAY,gl.TEXTURE_MAG_FILTER,gl.LINEAR);
   gl.texParameteri(gl.TEXTURE_2D_ARRAY,gl.TEXTURE_WRAP_S,gl.CLAMP_TO_EDGE);
   gl.texParameteri(gl.TEXTURE_2D_ARRAY,gl.TEXTURE_WRAP_T,gl.CLAMP_TO_EDGE);
   gl.uniform1i(gl.getUniformLocation(program,unit?'detail':'prints'),unit);
   return t
 }
 function start(){
   if(!flat)try{
    if(!gl)gl=canvas.getContext('webgl2',{alpha:true,antialias:false,stencil:false,depth:false,powerPreference:'low-power',premultipliedAlpha:true});
    if(!gl)throw Error('Using the 2D renderer');
    lanes=Math.ceil(looks.length/gl.getParameter(gl.MAX_ARRAY_TEXTURE_LAYERS));
    if(lanes*posterW>gl.getParameter(gl.MAX_TEXTURE_SIZE))throw Error('Using the 2D renderer');
    program=gl.createProgram();shader(gl.VERTEX_SHADER,V);shader(gl.FRAGMENT_SHADER,fragment());gl.linkProgram(program);
    if(!gl.getProgramParameter(program,gl.LINK_STATUS))throw Error(gl.getProgramInfoLog(program));
    gl.useProgram(program);
    verts=gl.createBuffer();gl.bindBuffer(gl.ARRAY_BUFFER,verts);gl.bufferData(gl.ARRAY_BUFFER,layers.byteLength,gl.DYNAMIC_DRAW);
    for(let i=0;i<6;i++){gl.enableVertexAttribArray(i);gl.vertexAttribPointer(i,4,gl.FLOAT,false,96,i*16);gl.vertexAttribDivisor(i,1)}
    const X=10,Y=6,mesh=[],indices=[];
    for(let y=0;y<=Y;y++)for(let x=0;x<=X;x++){
     mesh.push(x/X*2-1,y/Y*2-1);
     if(x*y){let i=y*(X+1)+x;indices.push(i-X-2,i-X-1,i,i,i-1,i-X-2)}
    }
    triangles=indices.length;
    // The planar layouts only need two triangles per tile.
    indices.push(0,X,(X+1)*(Y+1)-1,(X+1)*(Y+1)-1,(X+1)*Y,0);
    gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER,gl.createBuffer());
    gl.bufferData(gl.ELEMENT_ARRAY_BUFFER,new Uint16Array(indices),gl.STATIC_DRAW);
    gl.bindBuffer(gl.ARRAY_BUFFER,gl.createBuffer());gl.bufferData(gl.ARRAY_BUFFER,new Float32Array(mesh),gl.STATIC_DRAW);
    gl.enableVertexAttribArray(6);gl.vertexAttribPointer(6,2,gl.FLOAT,false,8,0);
    gl.bindBuffer(gl.ARRAY_BUFFER,verts);
    view=gl.getUniformLocation(program,'viewport');
    curve=gl.getUniformLocation(program,'lens');
    eye=gl.getUniformLocation(program,'perspective');
    gl.enable(gl.BLEND);gl.blendFunc(gl.ONE,gl.ONE_MINUS_SRC_ALPHA);gl.disable(gl.DEPTH_TEST);
    texA=allocate(0,posterW*lanes,posterH,Math.ceil(looks.length/lanes),4);
    // The live field rarely needs the larger static textures. Share the
    // existing array until there is an actual request, saving 35.6 MiB.
    gl.uniform1i(gl.getUniformLocation(program,'detail'),0);
    prepareFilm();
    prepareDetails();
    if(gl.getError()!==gl.NO_ERROR)throw Error('Texture allocation');
    mapEl.dataset.backend='webgl2';
   }catch(e){fallback(e)}
   available.length=0;
   for(let i=maxSharp-1;i>=0;--i)available.push(i);
   started=true
 }
 function fallback(e){
   if(flat)return;
   stopDetails();
   if(e)console.info('Gallery:',e.message||e);
   if(gl&&!gl.isContextLost()){
    for(const tex of detailTextures)if(tex)gl.deleteTexture(tex);
    gl.deleteTexture(texA);gl.deleteTexture(texB);gl.deleteTexture(filmTexture);gl.deleteProgram(program)
   }
   filmReady=false;filmDirty=true;
   mapEl.style.opacity='0';
   flat=context2d.getContext('2d',{alpha:true});gl=null;context2d.id='ink';
   context2d.setAttribute('aria-hidden','true');mapEl.after(context2d);
   context2d.width=mapEl.width;context2d.height=mapEl.height;canvas=context2d;mapEl.dataset.backend='canvas2d';
   prints.clear();sharp.clear();small.clear();pages.clear();failed.clear();available.length=0;
   for(let i=maxSharp-1;i>=0;--i)available.push(i)
 }
 mapEl.addEventListener('webglcontextlost',event=>{
   event.preventDefault();if(!flat){fallback();repaint()}
 });
 function resize(w,h){
   if(!started){if(hosted)prime();start()}
   flatScale=1;flatCost=0;
   if(canvas.width!==w||canvas.height!==h){canvas.width=w;canvas.height=h}
   if(gl)gl.viewport(0,0,w,h)
 }
 // file: pages can load sibling scripts, but sibling images taint WebGL.
 // HTTP keeps the original WebPs, with one streamed request for the micros.
 function requestPage(idx){
   if(idx==null||pages.has(idx)||loading.has(idx)||flat||hosted)return;
   if(idx&&loading.size>=3)return;
   const page=document.createElement('script');loading.add(idx);
   page.src=idx===0&&dense?posterPack.page:surfaceData.urls[idx];page.async=true;page.fetchPriority=idx?'low':'high';
   page.onload=page.onerror=()=>{
    loading.delete(idx);page.remove();
    if(!flat&&!pages.has(idx)){
     if(!idx)fallback();else pages.set(idx,null)
    }
    repaint()
   };
   document.head.append(page)
 }
 window.atlasPage=(id,bits)=>{if(!flat&&!hosted)pages.set(id,bits)};
 async function readPack(){
   streaming=true;
   // Measure throughput separately from first-byte latency. A cold server
   // connection alone should never pin a fast device to the mobile reel.
   if(testingSpeed)speedTimer=setTimeout(()=>selectStream(compactDevice?4500:9700),3500);
   try{
    offsets=new Uint32Array(looks.length+1);
    for(let i=0;i<looks.length;i++)offsets[i+1]=offsets[i]+pack.sizes[i];
    payload=new Uint8Array(offsets[looks.length]);
    const response=await fetch(pack.url,{priority:'high'});
    if(!response.ok)throw Error('Micro pack');
    if(response.body?.getReader){
     const reader=response.body.getReader();
     let firstTime=0,firstSize=0;
     for(;;){
      const {value,done}=await reader.read();if(done)break;
      payload.set(value,received);received+=value.byteLength;
      if(testingSpeed){
       if(!firstTime){
        firstTime=performance.now();firstSize=received;
        clearTimeout(speedTimer);
        speedTimer=setTimeout(()=>selectStream((received-firstSize)/Math.max(1,performance.now()-firstTime)),1350)
       }else if(received-firstSize>=393216){
        const bytes=received-firstSize,elapsed=Math.max(.1,performance.now()-firstTime);
        // Don't let one main-thread stall at startup lock a fast connection
        // into the small rendition. Allow another sample for borderline rates.
        if(bytes/elapsed*6000>=reel.bytes*1.25 || elapsed>=140 || bytes>=1450000)
          selectStream(bytes/elapsed)
       }
      }
      repaint()
     }
    }else{
     payload=new Uint8Array(await response.arrayBuffer());received=payload.length
    }
    if(received!==offsets[looks.length])throw Error('Incomplete micro pack')
   }catch{
    // Static hosts may omit binary packs. The ordinary WebPs still work.
    payload=null
   }finally{selectStream(Infinity);streaming=false;repaint()}
 }
 function prime(){
   if(!hosted)requestPage(0);
   else if(pack&&!offsets)readPack();
   if(reel&&started){watchFilm();syncFilm()}
 }
 function claim(){
   if(available.length)return available.pop();
   let best=Infinity,t=null,id;
   for(const [key,s] of sharp){
    if(!wanted.has(key)&&s.used<best){best=s.used;t=s;id=key}
   }
   if(!t)return -1;
   sharp.delete(id);t.image?.close?.();
   return t.slot
 }
 function bytes(encoded){
   if(Uint8Array.fromBase64)return Uint8Array.fromBase64(encoded);
   const text=atob(encoded),data=new Uint8Array(text.length);
   for(let i=0;i<text.length;i++)data[i]=text.charCodeAt(i);
   return data
 }
 async function decode(data,url,type='image/webp'){
   if(data||hosted){
    let blob;
    if(data)blob=new Blob([data],{type});
    else{
     const response=await fetch(url);
     if(!response.ok)throw Error('Missing tile');
     blob=await response.blob()
    }
    // Uploading HTMLImageElement directly can synchronously decode the image
    // again inside texSubImage3D, even after awaiting img.decode().
    if(typeof createImageBitmap==='function')try{return await createImageBitmap(blob)}catch{}
    url=URL.createObjectURL(blob)
   }
   const img=new Image();img.decoding='async';
   try{
    await new Promise((ok,no)=>{img.onload=ok;img.onerror=no;img.src=url});
    return img
   }finally{if(url.startsWith('blob:'))URL.revokeObjectURL(url)}
 }
 if(!hosted)window.atlasStill=(id,data)=>localImages.get(id)?.(data);
 function nativeImage(x){
   if(hosted||flat)return decode(null,x.image);
   return new Promise((resolve,reject)=>{
     const script=document.createElement('script');
     localImages.set(x.id,str=>resolve(decode(bytes(str),'','image/jpeg')));
     script.async=true;script.src='viewer/media/tiles/native/'+x.id+'-'+x.posterHash.slice(0,14)+'.js';
     script.onload=script.onerror=()=>{
        localImages.delete(x.id);script.remove();reject(Error('Native still unavailable'))
     };
     document.head.append(script)
   })
 }
 // Native-size covers bridge the gap even during a large, fast shuffle.
 // Keep them in a small separate LRU, sharing the close-up draw batches.
 function storePrint(key,image){
   if(!largeKeys.has(key)){image.close?.();return}
   let unit=filmLimit+prints.size;
   if(prints.size>=maxNative){
    let oldest=null,victim;
    for(const [id,p] of prints){
      if(!largeKeys.has(id)&&(!oldest||oldest.used>p.used)){oldest=p;victim=id}
    }
    if(!oldest){image.close?.();return}
    prints.delete(victim);oldest.image?.close?.();unit=oldest.unit
   }
   if(gl){
    bindDetail(unit);
    gl.texImage2D(gl.TEXTURE_2D,0,gl.RGBA,gl.RGBA,gl.UNSIGNED_BYTE,image);
    gl.generateMipmap(gl.TEXTURE_2D);
    image.close?.()
   }
   prints.set(key,{unit,used:frameID,image:flat?image:null})
 }
 function fetchTile(x,key,fine){
   const cache=fine?sharp:small,need=(fine?'+':'-')+key;
   if(cache.has(key)||waiting.has(need)||failed.has(need))return;
   const slot=lowSlots.get(x.id);
   let data;
   if(!hosted&&gl){
    const idx=fine?surfaceData.lookup[key]:0;
    if(idx!=null&&!pages.has(idx)){requestPage(idx);return}
    const bits=pages.get(idx)?.[key];
    if(!bits){failed.add(need);return}
    try{data=bytes(bits)}catch{failed.add(need);return}
   }else if(!fine&&payload){
    if(received<offsets[slot+1])return;
    data=payload.subarray(offsets[slot],offsets[slot+1])
   }
   const url=fine?(key===x.id?x.visual.tile:x.other.tile):dense?x.visual.tile:x.visual.mini;
   waiting.add(need);
   let task=decode(data,url);
   if(data&&hosted)task=task.catch(()=>decode(null,url));
   task.then(async image=>{
    if(!fine&&gl&&image.width!==posterW){
     const original=image;
     image=await createImageBitmap(original,{resizeWidth:posterW,resizeHeight:posterH,resizeQuality:'high'});
     original.close?.()
    }
    ready.push({key,fine,need,image,slot});repaint()
   }).catch(()=>{waiting.delete(need);failed.add(need);repaint()})
 }
 function upload(){
   if(!ready.length)return;
   const start=performance.now();
   while(ready.length){
    const tile=ready.shift(),{key,fine,need,image}=tile;
    waiting.delete(need);
    if(tile.native){
     try{storePrint(key,image)}catch{image.close?.();failed.add(need)}
     if(performance.now()-start>1.7)break;
     continue
    }
    if(fine&&!wanted.has(key)){image.close?.();continue}
    let slot=fine?claim():tile.slot;
    if(slot<0){image.close?.();continue}
    if(gl)try{
     if(fine&&!texB){
      texB=allocate(1,544,306,maxSharp,1);
      if(gl.getError()!==gl.NO_ERROR)throw Error('Detail allocation')
     }
     gl.activeTexture(fine?gl.TEXTURE1:gl.TEXTURE0);
     gl.texSubImage3D(gl.TEXTURE_2D_ARRAY,0,fine?0:(slot%lanes)*posterW,0,fine?slot:Math.floor(slot/lanes),fine?544:posterW,fine?306:posterH,1,gl.RGBA,gl.UNSIGNED_BYTE,image)
    }catch(e){fallback(e);if(fine)slot=claim()}
    (fine?sharp:small).set(key,{slot,used:frameID,image:flat?image:null,born:start});
    if(!flat)image.close?.();
    if(performance.now()-start>1.7)break
   }
   if(gl&&!mipped&&small.size===looks.length){
    // Build once, never regenerate layers during pan or zoom.
    gl.activeTexture(gl.TEXTURE0);gl.generateMipmap(gl.TEXTURE_2D_ARRAY);
    gl.texParameteri(gl.TEXTURE_2D_ARRAY,gl.TEXTURE_MIN_FILTER,gl.LINEAR_MIPMAP_LINEAR);
    mipped=true
   }
 }
 // Reserve sharp slots for the most visible tiles, keeping a little hysteresis
 // at the boundary. A brief dwell avoids decoding whole rows during a fling.
 function choose(list,time){
   priority.length=0;wanted.clear();largeKeys.clear();
   const ahead=anim?clamp(anim.z/mag,1,2.2):clamp(Math.exp(zoomSpeed*145),1,1.65);
   for(const t of list){
    const key=t.tex,alternate=key!==t.x.id;
    const width=Math.max(t.demand??=projectedPixels(t),t.landing||0);
    if(!alternate&&width<posterW*(filmReady?.79:.95))continue;
    const x=(t.px/mw-.5),y=(t.py/mh-.5);
    const focus=t.lift>.1;
    const score=focus?2e6:alternate?1e6:width*(sharp.has(key)?1.09:1)/(1+2.5*(x*x+y*y));
    let p=interest.get(key);
    if(!p){p={};interest.set(key,p)}
    const newArrival=p.frame!==frameID-1;
    const fast=!newArrival&&(t.px-p.x)**2+(t.py-p.y)**2>Math.max(5,time-p.time)**2*2.25;
    if(newArrival)p.since=time;
    p.frame=frameID;p.node=t;p.score=score;
    p.native=!alternate&&!budgetData&&width*ahead>478&&!!t.x.image;
    p.x=t.px;p.y=t.py;p.time=time;
    p.delay=alternate||focus||transition||width>=posterW?0:fast?18:38;
    priority.push(p)
   }
   priority.sort((a,b)=>b.score-a.score);
   if(priority.length>maxSharp-4)priority.length=maxSharp-4;
   for(const p of priority){
    wanted.add(p.node.tex);
    if(p.native&&largeKeys.size<maxNative)largeKeys.add(p.node.tex)
   }
 }
 function bake(list,time){
   if(hosted&&pack&&!offsets)prime();
   if(!priority.length&&small.size===looks.length)return;
   // Blob creation and dispatch still use the main thread. Defer the rest
   // when this frame has already spent its share of the decode budget.
   const clock=performance.now();
   let n=0;
   for(const key of largeKeys){
    if(n>=4||waiting.size>=12)break;
    const need='!'+key;
    if(prints.has(key)||waiting.has(need)||failed.has(need))continue;
    const playing=closeups.get(key);
    if(playing?.arrived&&playing.el.videoWidth>=1024)continue;
    const x=interest.get(key).node.x;
    waiting.add(need);n++;
    nativeImage(x).then(image=>{
     ready.push({native:true,image,key,need});repaint()
    }).catch(()=>{waiting.delete(need);failed.add(need);repaint()})
   }
   for(const p of priority){
    const t=p.node,key=t.tex;
    if(sharp.has(key)||failed.has('+'+key)||prints.has(key)&&t.demand>490)continue;
    if(time-p.since<p.delay){repaint();continue}
    if(n>=8||waiting.size>=16||(n&&performance.now()-clock>1.35))break;
    fetchTile(t.x,key,true);
    if(!failed.has('+'+key))n++
   }
   if(small.size===looks.length)return;
   for(let i=list.length-1;i>=0&&waiting.size<42;--i){
    const x=list[i].x;
    if(!small.has(x.id))fetchTile(x,x.id,false);
    if(waiting.size&&waiting.size%4===0&&performance.now()-clock>2.25)return
   }
   if(((!hosted&&gl)||payload)&&list.length)for(const x of looks){
    if(waiting.size>=42)break;
    if(!small.has(x.id))fetchTile(x,x.id,false);
    if(waiting.size&&waiting.size%4===0&&performance.now()-clock>2.25)return
   }
 }
 function draw2d(t,a,b,index,cut){
   const f=flat,w=t.w,h=t.h,cover=b?.image||a?.image;
   const sx=canvas.width/mw,sy=canvas.height/mh;
   f.setTransform(sx*t.ax,sy*t.ay,sx*t.bx,sy*t.by,t.px*sx,t.py*sy);
   const radius=Math.min(w,h)*.5*t.rr;
   const fast=(filmReady||flatScale<1)&&t.bend<.995&&!refine;
   f.globalAlpha=t.alpha*(fast?t.dim:1);
   if(radius*sx>1.5){f.save();f.beginPath();f.roundRect(-w/2,-h/2,w,h,radius);f.clip()}
   if(cut){
    const image=cut.el,ww=image.videoWidth,hh=image.videoHeight;
    const cx=Math.min(1,w/h*.5625),cy=Math.min(1,h/w*16/9);
    f.drawImage(image,(1-cx)*t.fx*ww,(1-cy)*.5*hh,ww*cx,hh*cy,-w/2,-h/2,w,h)
   }else if(index>=0){
    const cw=reel.w,ch=reel.h,cropX=Math.min(1,w/h*.5625),cropY=Math.min(1,h/w*16/9);
    const left=(index%reel.cols+(1-cropX)*t.fx)*cw,top=(Math.floor(index/reel.cols)+(1-cropY)*.5)*ch;
    f.drawImage(filmCanvas,left+1,top+1,Math.max(1,cw*cropX-2),Math.max(1,ch*cropY-2),-w/2,-h/2,w,h)
   }else if(cover){
    const source=Math.min(1,w/h*.5625),height=Math.min(1,h/w*16/9),x=cover.naturalWidth||cover.width,y=cover.naturalHeight||cover.height;
    f.drawImage(cover,(1-source)*t.fx*x,(1-height)*.5*y,x*source,y*height,-w/2,-h/2,w,h)
   }else{f.fillStyle=t.x.visual.palette[0];f.fillRect(-w/2,-h/2,w,h)}
   if(!fast&&t.dim<.986){f.globalAlpha=t.alpha*(1-t.dim);f.fillStyle='#060607';f.fillRect(-w/2,-h/2,w,h);f.globalAlpha=t.alpha}
   if(marks.has(t.x.id)&&(t!==focusNode||t.lift<.76)){
    const r=Math.min(h*.18,clamp(h*.08,2.75,8)),offset=.30*radius+1.76*r;
    f.save();f.translate(Math.max(0,w*.5-offset),-Math.max(0,h*.5-offset));f.scale(r,r);
    f.fillStyle='#0d0d12c7';f.beginPath();f.arc(0,0,1.4,0,Math.PI*2);f.fill();
    f.fillStyle='#ffd580';f.beginPath();f.moveTo(0,.89);
    f.bezierCurveTo(-.22,.65,-1,.05,-1,-.33);
    f.bezierCurveTo(-1,-.91,-.32,-1.08,0,-.60);
    f.bezierCurveTo(.32,-1.08,1,-.91,1,-.33);
    f.bezierCurveTo(1,.05,.22,.65,0,.89);f.fill();f.restore()
   }
   if(radius*sx>1.5)f.restore()
 }
 function paint(list,time){
   if(!started)start();
   frameID++;
   if(!lingering)lastList=list;
   refreshFilm(time);
   drawn=0;
   const fadeIn=filmReady?(running?clamp((time-filmStart)/115,0,1):1):0;
   choose(list,time);
   updateDetails(list,time);
   upload();
   let begin=0;
   if(flat){
    // Keep accelerated 2D at native resolution. Scale back only if the CPU
    // repeatedly spends the frame budget in drawImage and clip operations.
    if(flatCost>10){
     flatScale=Math.max(.45,flatScale*Math.sqrt(7.6/flatCost));flatCost=0
    }
    const pixels=mw*mh*ratio*ratio;
    const changing=flatScale<1&&list.length>115&&list.some(t=>t.bend<.998&&!t.lift);
    const normal=Math.min(1,Math.max(Math.sqrt(1250000/pixels),flatScale));
    // Software compositing runs after drawImage returns, outside flatCost.
    // Limit it to about 1.4 MP during playback, then refine when paused.
    const scale=refine?1:Math.min(normal*(changing?.78:1),filmReady?Math.sqrt(1400000/pixels):1);
    // Give a still, paused image its full resolution after the gesture.
    if(flatTimer){clearTimeout(flatTimer);flatTimer=0}
    if(scale<1&&typeof motion!=='undefined'&&!motion){
     flatTimer=setTimeout(()=>{refine=true;repaint()},190)
    }
    const w=Math.round(mw*ratio*scale),h=Math.round(mh*ratio*scale);
    if(canvas.width!==w||canvas.height!==h){canvas.width=w;canvas.height=h}
    begin=performance.now();flat.resetTransform();flat.clearRect(0,0,canvas.width,canvas.height)
   }
   let j=0,curved=false,fresh=0;
   for(const t of list){
    const x=t.x,p=packed.get(x.id);
    const lo=small.get(x.id),hi=sharp.get(t.tex);
    if(hi)hi.used=frameID;
    if(t.bend)curved=true;
    const moving=filmReady&&t.tex===x.id;
    const extra=moving&&closeups.size?closeups.get(x.id):null;
    // Do not drop to a tiny movie during a seek or use a heavily
    // magnified cell while its native-size decoder is still starting.
    const big=t.demand>490&&prints.get(t.tex);
    if(big)big.used=frameID;
    const cut=extra?.arrived&&(gl||extra.el.readyState>=2)&&(!big||extra.el.videoWidth*1.10>=t.demand)?extra:null;
    const limit=reel?.w||posterW;
    const guarded=moving&&!cut&&!!(big||hi||lo&&posterW>limit)&&
      t.demand>limit*(t.guarded?1.01:1.085);
    t.guarded=guarded;
    const slot=moving&&!guarded?lowSlots.get(x.id):-1;
    if(slot>=0)drawn++;
    if(flat){draw2d(t,lo,big||hi,slot,cut);continue}
    const blend=hi&&t.tex===x.id&&!guarded?clamp((t.demand-144)/58,0,1):1;
    const fade=lo&&hi?(guarded||hi.born<=lo.born?1:clamp((time-hi.born)/74,0,1))*blend:hi?1:0;
    const birth=lo&&hi?Math.min(lo.born,hi.born):(lo||hi)?.born;
    const intro=birth===undefined?1:clamp((time-birth)/120,0,1);
    if(slot<0&&((hi&&fade<blend)||intro<1))fresh++;
    layers[j++]=t.px;layers[j++]=t.py;layers[j++]=t.w;layers[j++]=t.h;
    layers[j++]=t.c;layers[j++]=t.s;layers[j++]=-t.s*t.skew;layers[j++]=t.c*t.skew;
    layers[j++]=t.rr;layers[j++]=t.alpha;layers[j++]=t.dim;layers[j++]=t.fx;
    t.filmUnit=cut?cut.unit:big?big.unit:-1;
    layers[j++]=slot>=0?slot:lo?lo.slot:-1;layers[j++]=t.filmUnit>=0?-3-t.filmUnit%slots:slot>=0?-2:fade?hi.slot:-1;
    layers[j++]=marks.has(x.id)&&(t!==focusNode||t.lift<.76)?1:0;layers[j++]=t.filmUnit>=0?1:slot>=0?(lo?fadeIn:1):fade;
    layers[j++]=p[0];layers[j++]=p[1];layers[j++]=p[2];layers[j++]=slot>=0||big?1:(lo||hi)?.23+.77*intro:.07;
    layers[j++]=t.gx;layers[j++]=t.gy;layers[j++]=t.bend;layers[j++]=t.gz;
   }
   if(gl){
    gl.clearColor(0,0,0,0);gl.clear(gl.COLOR_BUFFER_BIT);
    gl.uniform2f(view,mw,mh);
    gl.uniform3f(curve,invX,invY,orbRadius);
    gl.uniform4f(eye,Math.cos(elev),Math.sin(elev),lensDepth,focal);
    if(j){
     drawFilms(list,curved)
    }
   }
   if(flat){if(!refine)flatCost=flatCost*.48+(performance.now()-begin)*.52;refine=false}
   bake(list,time);
   if(fresh||ready.length)repaint()
 }
 function report(){return {gpu:!!gl,small:small.size,detail:sharp.size,native:prints.size,loaded:pages.size,pending:waiting.size+loading.size+Number(streaming),failures:failed.size,frames:frameID,motion:videoReport()}}
 return {paint,resize,report,prime,hold,still,clock:playhead}
})();

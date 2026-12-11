// Offline search uses the short recipe, method and visual attributes of each film.
const scenes=@@SCENES@@;
const kinds={look:'Visual style',subject:'Subject',mood:'Mood',colour:'Colour',family:'Technique',camera:'Camera',light:'Lighting',scale:'Scale',movement:'Movement'};
const scales=['Microscopic','Macro','Intimate','Room','Street','Landscape','Monumental','Cosmic'];
const colours=['Red','Orange','Gold','Green','Teal','Blue','Violet','Pink','Neutral'];
const clusters=['look','subject','mood','movement','family','light'];
const orders={...kinds,number:'Library order',name:'Name A–Z',latest:'Newest first',visual:'Visual similarity',colour:'Colour wheel',bright:'Light to dark',scale:'Small to vast',speed:'Most movement',calm:'Least movement',shuffle:'Shuffle'};
const synonyms=[
 'coloured colored colourful colorful','dots dotted dot stipple stippled stippling','hardboiled hardboil','stopframe stopmotion stopmotionanimation','block blocky blocks cubic cubes','school swarm flock murmurations murmuration shoal swarming','heat hot heated thermal','slice sliced slicing slices','strobe strobes strobing stroboscopic','interchangeable swap swapping replace replacing replacement swapped','frozen freeze freezing','pixel pixelated pixels','pins pin pinboard','colour coloration colouration coloring colourization colouring','reflective mirror reflection reflections','filmstrip filmstock celluloid','modelling modeling','sculpture sculpted sculptural sculpting','jar jars pot pots vase vases','portrait portraits portraiture','airflow aerodynamics aerodynamic','sparkles sparkly glitter glittering sparkling shimmer shimmering','layers layered layering','spinning spin spins twirl twirls twirling','flat planar','seaside coastline coast shore','woodcarving woodcarved woodcut','gunmetal chrome steel metallic',
 'watercolour watercolor watercolors watercolours','grayscale greyscale monochromatic monochrome','coloured colored colour color chromatic','colours colors colourful colorful polychrome','wave waves breakers breaker surf','flood swell surge wave','beams beam shaft shafts rays ray','oils oil','sand sandy silica','ceramic pottery ceramics stoneware porcelain','textures texture tactile grain grainy','animation animated animations','hyperreal realistic photorealistic photoreal photorealism hyperrealistic','cinema cinematic cinematography','expressionism expressionist expressionistic','futurism futurist','cubist cubism','risograph riso','woodblock woodcut ukiyo','3d cgi','steampunk brass gear clockwork','underwater submerged marine ocean aquatic','text lettering letters type typography typographic','skyscraper tower building architecture','paperfolding origami','climb climber climbing','fingers grip hand hands','photography photograph photo','classic classical classics','slow calm quiet serene','flow flowing fluid liquid','car automotive vehicle automobile','forests forest trees woodland woods','steam mist haze','rain rainy wet raindrops','portrait face portraits','ship oceanliner liner steamship','neon cyberpunk','stopmotion stopframe stopaction', 'waterline waterlevel meniscus', 'mirrored reflective', 'shiny gleaming glossy polished', 'fabric dress fashion gown cloth garment couture', 'stripe stripes striped bands', 'yarn wool knit knitted knitwear knits', 'metallic metal metalwork', 'micro extreme macro closeup', 'flow fluid liquid flowing', 'transparent translucent seethrough', 'timelapse hyperlapse',
 'bauhaus bauhast bauhuas bauhous bahaus','impressionist impressionistic impressionism impresionist impresionism','playdoh playdough playgoud modelling plasticine claymation','copper bronze brass patina', 'photographic photoreal realistic photorealistic photorealism hyperrealism hyperreal', 'painting paint painterly brush strokes impasto', 'fabric textiles textile cloth woven weave dress garments', 'optical optics lens focus', 'glass vitreous stained cathedral', 'fog mist haze misty foggy vapour', 'translucent transparency transparent transmission transmitted',
 'sunset dusk twilight evening sundown', 'candy sweet sweets caramel', 'ink inked calligraphy', 'sumie sumi shuimo shanshui', 'backlit backlight backlighting silhouette', 'gold goldens yellow golden amber', 'rain rainfall rainy wet puddles', 'blue azure cobalt navy', 'sky air aerial flight fly flying', 'cyan turquoise teal aqua', 'violet lilac purple', 'grey gray monochrome neutral greyscale grayscale', 'city town street architecture urban', 'stopmotion stopframe puppet puppets puppetry clay plasticine claymation',
 'swimming swimmer swim underwater pool diving', 'ocean water sea marine aquatic waves underwater', 'puppy dog hound dogs canine', 'cutting paper papercraft origami quilling cutouts', 'threads yarn embroidery crochet knit knitted knitting wool', 'macro tiny closeup detail', 'print printed printmaking etching engraved engraving', 'reflective reflection reflections mirror mirrored', 'light glow glowing luminous lit illumination', 'warm firelight flame fire embers', 'dream dreamlike ethereal dreamy', 'tender sweet gentle soft', 'fun funny playful comedy mischievous', 'speed speedy fast fastmoving kinetic racing', 'space cosmic planet planets solar universe', 'electricity electric lightning spark', 'flowers floral bloom petals blossom', 'wood wooden timber carved carving', 'photography photographic camera lens', 'change transformation transform morph', 'horse horses equine', 'bee bees honeybee', 'goldfish fish', 'ox buffalo bison bull', 'animal animals wildlife fauna', 'cloth gown fashion couture dress'
];
const ignore=new Set('3d a about all allow am an and anyone are as build by can clip come could create do each especially every feel feeling feels film find for from get give go had has how i id if im in into is it its just kind lets like look looking looks make makes me more movie my need not now of on only or our over please pretty put really render rendered rendering scene see should show so some something style styles such take than that the their them themselves then there these thing this to until us use using very video want wanting we when where whole whose why with would you your'.split(' '));
const simplify=s=>String(s||'').normalize('NFKD').replace(/[\u0300-\u036f]/g,'').replace(/['’]/g,'').toLowerCase().replace(/play[ -]+doh/g,'playdoh').replace(/play[ -]+dough/g,'playdough').replace(/stop[ -]+motion/g,'stopmotion').replace(/close[ -]+up/g,'closeup').replace(/time[ -]+lapse/g,'timelapse').replace(/sumi[ -]+e\b/g,'sumie').replace(/[^a-z0-9]+/g,' ').trim();
function words(s){return simplify(s).split(' ').filter(x=>x.length>1&&!ignore.has(x))}
const alias=new Map();
for(const g of synonyms){const a=g.split(' ');for(const w of a)alias.set(w,new Set([...(alias.get(w)||[]),...a]))}
function facet(x,k){
 switch(k){
  case 'simple':return x.simple?'Simple':'';
  case 'look':return scenes[x.id].look;
  case 'subject':return scenes[x.id].subjects[0];
  case 'colour':return x.visual.colour;
  case 'collection':return x.collection;
  default:return x.recipe[k]
 }
}
const facetValues=(x,k)=>k==='subject'?scenes[x.id].subjects:[facet(x,k)];
const tokenIndex=new Map(),frequency=new Map(),phraseIndex=new Map();
const differentScene=new Set();
const viewingExample=x=>!!x?.other&&differentScene.has(x.id);
function imagePath(x,mini=false){
 if(viewingExample(x))return x.other.tile+'?v='+x.other.sha256.slice(0,12);
 return (mini?x.visual.mini:x.visual.tile)+'?v='+x.posterHash
}
for(const x of looks){
 const r=x.recipe,m=new Map();
 if(x.other?.terms){
  for(const t of [...x.other.terms,x.other.title]){
   const key=simplify(t);
   if(!phraseIndex.has(key))phraseIndex.set(key,[]);
   phraseIndex.get(key).push([x.id,25,true])
  }
 }
 for(const [phrases,weight] of [[[x.style],x.classic?110:78],[x.classic?.aliases||[],82],[x.styleAliases||[],75],[[x.title],23],[r.tags,27],[x.terms||[],29],[x.language||[],19]]){
  for(const raw of phrases){
   const key=simplify(raw);
   if(!key||(!key.includes(' ')&&weight<70)||(key.length<4&&weight<70))continue;
   if(!phraseIndex.has(key))phraseIndex.set(key,[]);
   phraseIndex.get(key).push([x.id,weight])
  }
 }
 for(const [s,n] of [[x.style,11],[x.classic?.aliases.join(' ')||'',10],[(x.terms||[]).join(' '),8.5],[r.tags.join(' '),8],[x.classic?'classical classic classics '+x.classic.category:'',7],[x.title,6],[Object.keys(kinds).map(k=>facet(x,k)).join(' '),6],[r.signature,5],[x.action,4],[x.mechanism,3],[r.form+' '+r.surface+' '+r.optics,1.5],[r.timing,1.3]]){
  for(const w of words(s))if(!m.has(w))m.set(w,n)
 }
 for(const w of words((x.language||[]).join(' ')))m.set(w,Math.max(5.7,m.get(w)||0));
 for(const w of words(x.description||''))m.set(w,Math.max(4.8,m.get(w)||0));
 for(const w of words(x.other?.terms?.join(' ')||''))m.set(w,Math.max(6.8,m.get(w)||0));
 for(const w of words(scenes[x.id].subjects.join(' ')))if(!m.has(w))m.set(w,4.5);
 for(const w of words((x.styleAliases||[]).join(' ')))m.set(w,Math.max(8,m.get(w)||0));
 const norm=simplify(x.style);tokenIndex.set(x.id,{m,norm,title:simplify(x.title),aliases:[...(x.classic?.aliases||[]),...(x.styleAliases||[])].map(simplify)});
 for(const t of m.keys())frequency.set(t,(frequency.get(t)||0)+1)
}
const vocab=[...frequency.keys()].sort();
// Suggest full names here. Never correct IDs or select files by approximation.
function oneEdit(a,b){
 if(a.length>b.length)[a,b]=[b,a];
 if(b.length-a.length>1)return false;
 let i=0;while(i<a.length&&a[i]===b[i])i++;
 if(a.length<b.length)return a.slice(i)===b.slice(i+1);
 if(i===a.length)return false;
 return a.slice(i+1)===b.slice(i+1)||
    (i+1<a.length&&a[i]===b[i+1]&&a[i+1]===b[i]&&a.slice(i+2)===b.slice(i+2))
}
const named=[...phraseIndex].flatMap(([name,rows])=>rows.filter(([,weight])=>weight>=70).map(([id])=>[name,name.replaceAll(' ',''),id]));
function nearNames(text){
 if(text.length<5||text.length>80||frequency.has(text)||alias.has(text)||phraseIndex.has(text))return [];
 const compact=text.replaceAll(' ',''),exact=new Set(),near=new Set();
 for(const [name,tight,id] of named){
  if(tight===compact)exact.add(id);
  else if(oneEdit(name,text)||oneEdit(tight,compact))near.add(id)
 }
 const hits=exact.size?exact:near;
 return hits.size<=2?hits:[]
}
function prefixes(t){
 let lo=0,hi=vocab.length;
 while(lo<hi){const mid=(lo+hi)>>1;if(vocab[mid]<t)lo=mid+1;else hi=mid}
 const hits=[];
 for(;lo<vocab.length&&vocab[lo].startsWith(t);lo++)hits.push(vocab[lo]);
 return hits.sort((a,b)=>frequency.get(b)-frequency.get(a)).slice(0,26)
}
function resultScores(query){
 const onlySimple=/\bsimple\b/i.test(query);
 if(onlySimple){
  const q=query.replace(/\bsimple\b/ig,' ').trim();
  const hits=scoreStyles(q);
  return new Map(looks.filter(x=>x.simple&&(!hits||hits.has(x.id))).map(x=>[x.id,hits?.get(x.id)||1]))
 }
 return scoreStyles(query)
}
function scoreStyles(query){
 differentScene.clear();
 const text=query.trim(), narrow=text.match(/^(?:style\s*)?#?\s*(\d{1,3})$/i);
 const ids=new Map();
 if(narrow){for(const x of looks)if(x.number===+narrow[1])ids.set(x.id,99);return ids}
 if(byId.has(text.toLowerCase())){ids.set(text.toLowerCase(),99);return ids}
 let needle=simplify(text),terms=Array.from(new Set(words(needle))).slice(0,40);
 const bonus=new Map(),parts=needle.split(' ').slice(0,70);
 for(let j=0;j<parts.length;j++)for(let k=j+1;k<=Math.min(parts.length,j+7);k++){
  const key=parts.slice(j,k).join(' ');
  for(const [id,weight,additional] of phraseIndex.get(key)||[]){
   if(additional)differentScene.add(id);
   const explicit=weight>=70&&(needle.includes('style of '+key)||needle.includes('look of '+key));
   const v=weight*(1+.76*(k-j-1))*(weight>=27&&weight<=29?1.65:1)*(terms.length>5&&j===0?1.4:1);bonus.set(id,Math.max(bonus.get(id)||0,v+(explicit?420:0)))
  }
 }
 if(!terms.length)return bonus.size?bonus:null;
 for(const id of nearNames(needle))bonus.set(id,900);
 const candidates=terms.map((t,index)=>{
  const expanded=new Map([[t,1]]);
  if(t.endsWith('s')&&t.length>3)expanded.set(t.slice(0,-1),.91);else expanded.set(t+'s',.91);
  if(t.length>=3)for(const f of prefixes(t))if(!expanded.has(f))expanded.set(f,.72);
  for(const w of alias.get(t)||[])if(!expanded.has(w))expanded.set(w,.5);
  return Array.from(expanded,([v,w])=>[v,w*Math.min(3.3,1+.48*Math.log((looks.length+2)/((frequency.get(v)||0)+2))),terms.length>5&&index<3&&t===v])
 });
 let high=0,peak=0;
 for(const x of looks){
  const {m,norm,title,aliases}=tokenIndex.get(x.id),weights=[];
  for(const variants of candidates){
   let point=0;
   for(const [t,val,lead] of variants){
    const w=m.get(t)||0;
    if(w)point=Math.max(point,w*val*(lead&&w>=8?1.35:1))
   }
   if(point)weights.push(point)
  }
  weights.sort((a,b)=>b-a);
  const hits=weights.length;
  let score=weights.reduce((a,b,k)=>a+b*(k<3?1:Math.pow(.52,k-2)),0)*(1+.46*Math.min(3,hits))+(bonus.get(x.id)||0);
  if(norm===needle)score=1000000;
  else if(aliases?.includes(needle)||title===needle)score=500000;
  else if((' '+norm).includes(' '+needle))score+=46;
  if(hits||bonus.has(x.id)||score>=500000){high=Math.max(high,hits);if(score<500000)peak=Math.max(peak,score);ids.set(x.id,[score,hits])}
 }
 for(const [id,[s,h]] of ids){
  const b=bonus.get(id)||0;
  const few=h<Math.min(high,Math.max(1,Math.ceil(terms.length*.67)));
  if(s<500000&&b<70&&((few&&s<peak*.48)||s<peak*.095))ids.delete(id);
  else ids.set(id,s)
 }
 return ids;
}
function neighborScore(x,anchor){
 if(x.id===anchor.id)return 999;
 const a=anchor.recipe,b=x.recipe;
 let score=0;
 for(const [k,w] of Object.entries({look:4,family:5,subject:1.5,mood:1.5,light:1.5,camera:.9,scale:1.5,movement:1,colour:1.5}))if(facet(x,k)===facet(anchor,k))score+=w;
 for(const [w,z] of tokenIndex.get(anchor.id).m){
  let other=tokenIndex.get(x.id).m.get(w);
  if(other&&Math.min(z,other)>1)score+=Math.min(z,other)*.12*Math.log((looks.length+1)/(frequency.get(w)+1))
 }
 const rank=(anchor.visual.near||[]).indexOf(x.id);
 if(rank>=0)score+=8-.42*rank;
 score-=Math.abs(x.visual.brightness-anchor.visual.brightness)/40;
 return score
}
function byOrder(k,x,y){
 const a=x.visual,b=y.visual;
 switch(k){
  case 'name':return x.style.localeCompare(y.style,'en',{sensitivity:'base'});
  case 'latest':return (y.added||y.number)-(x.added||x.number);
  case 'visual':return (a.path??x.number)-(b.path??y.number);
  case 'colour':return a.hue-b.hue||b.saturation-a.saturation;
  case 'bright':return b.brightness-a.brightness;
  case 'speed':return b.motion-a.motion;
  case 'calm':return a.motion-b.motion;
  case 'scale':return scales.indexOf(x.recipe.scale)-scales.indexOf(y.recipe.scale);
  case 'shuffle':return randomKeys.get(x.id)-randomKeys.get(y.id);
  default:if(k in kinds)return facet(x,k).localeCompare(facet(y,k),'en');
  return x.number-y.number
 }
}

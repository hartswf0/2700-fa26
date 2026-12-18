'use strict';
const $=s=>document.querySelector(s),all=s=>[...document.querySelectorAll(s)];
const shots={
  letter:{start:1294,count:60,first:11,title:'One wing too many',scene:'press',body:$('#explain').textContent},
  landing:{start:1569,count:30,first:13,title:'The extra loop',scene:'landing',body:'Watch the red dot as it reaches the landing. Two drawings used to overlap in the socket. In the release, the moving curl comes to rest and stays there.'}
};
const wheel=$('#wheel'),roll=$('#roll'),orig=$('#proof'),fix=$('#release');
const pad=n=>String(n).padStart(2,'0');
let shot='letter',clock=0,preloaded={};
function draw(n){
  const f=shots[shot].start+576+n;
  wheel.value=n;
  const tc=[Math.floor(f/1440),Math.floor(f/24)%60,f%24].map(pad).join(':');
  $('#counter').textContent=tc;
  wheel.setAttribute('aria-valuetext',tc+' · frame '+(n+1)+' of '+shots[shot].count);
  for(const c of [orig,fix]){
    const source=shot+'-'+c.id+'-'+Math.floor(n/15)+'.webp';
    c.style.backgroundImage='url('+source+')';
    c.style.backgroundPosition=(n%5*25)+'% '+(Math.floor(n%15/5)*50)+'%';
    c.setAttribute('aria-label',(c===orig?'First cut':'Release')+' of the '+shots[shot].scene+' at '+tc);
  }
}
function warm(){
 for(const id of ['proof','release']){
  for(let j=0;j<shots[shot].count/15;j++){
   const src=shot+'-'+id+'-'+j+'.webp';
   if(!preloaded[src]){const im=new Image();preloaded[src]=im;im.src=src}
  }
 }
}
function haltFrames(){
  if(clock)clearInterval(clock);
  clock=0;roll.textContent='Play at ⅓ speed';roll.classList.remove('stop');
}
function setShot(key){
 haltFrames();shot=key;const k=shots[shot];
 all('[data-shot]').forEach(b=>b.setAttribute('aria-pressed',String(b.dataset.shot===shot)));
 $('#problem').textContent=k.title;
 $('#explain').textContent=k.body;
 wheel.max=k.count-1;
 draw(k.first);warm();
}
all('[data-shot]').forEach(b=>b.onclick=()=>setShot(b.dataset.shot));
wheel.oninput=()=>{haltFrames();warm();draw(+wheel.value)};
wheel.onpointerdown=()=>{haltFrames();warm()};
roll.onclick=()=>{
 if(clock){haltFrames();return}
 warm();if(+wheel.value>=+wheel.max)draw(0);
 clock=setInterval(()=>{draw((+wheel.value+1)%shots[shot].count)},125);
 roll.textContent='Pause';roll.classList.add('stop');
};

if(window.IntersectionObserver){
 const obs=new IntersectionObserver(entries=>{if(entries[0].isIntersecting){warm();obs.disconnect()}},{rootMargin:'300px'});
 obs.observe(wheel);
 const view=new IntersectionObserver(entries=>{for(const e of entries)if(!e.isIntersecting&&e.target===roll)haltFrames()});
 view.observe(roll);
}
const span=$('#span'),listen=$('#listen'),note=$('#soundnote'),help=note.textContent;
const tracks=['Two-notes','Birds','Mechanisms','Places','Chamber'].map((name,i)=>{
 const row=document.createElement('div'),title=['Two notes','Birds','Mechanisms','Air and voices','Chamber score'][i];
 row.className='trackrow';
 row.innerHTML='<button class="part"><i></i><b>'+title+'</b></button><button class="solo" aria-label="Solo '+title+'">Solo</button>';
 $('#stems').append(row);
 let [part,solo]=row.querySelectorAll('button');
 part.onclick=()=>{
  if(alone!==null){tracks.forEach((t,k)=>{t.on=(k===alone)}); alone=null}
  tracks[i].on=!tracks[i].on;update();
 };
 solo.onclick=()=>{alone=alone===i?null:i;update()};
 return {name,part,solo,on:true};
});
let alone=null,ac=null,loading=null,started=0,base=0,playing=false,job=0,anim=0;
function update(){
 tracks.forEach((t,i)=>{
  const audible=alone===null?t.on:i===alone;
  t.part.setAttribute('aria-pressed',String(audible));
  t.solo.setAttribute('aria-pressed',String(alone===i));
  if(t.bus)t.bus.gain.setTargetAtTime(audible?(alone===i?1.9:1.28):0,ac.currentTime,.012);
 });
}
$('#reset').onclick=()=>{alone=null;tracks.forEach(t=>t.on=true);update()};
update();
function prepare(){
 if(!ac){
  ac=new (window.AudioContext||window.webkitAudioContext)();
  const safe=ac.createDynamicsCompressor();
  safe.threshold.value=-5;safe.knee.value=6;safe.ratio.value=12;safe.attack.value=.002;safe.release.value=.16;
  safe.connect(ac.destination);
  tracks.forEach(t=>{t.bus=ac.createGain();t.bus.connect(safe)});update();
 }
 if(!loading)loading=Promise.all(tracks.map(async t=>{
  const file=await fetch(t.name+'.m4a');if(!file.ok)throw Error('track');
  t.buf=await ac.decodeAudioData(await file.arrayBuffer());
 })).catch(e=>{loading=null;throw e});
 return Promise.all([ac.resume(),loading]);
}
function cursor(){return (base+Math.max(0,ac.currentTime-started))%12}
function sync(){
 if(!playing)return;
 const now=cursor();
 let delta=now-span.currentTime;
 if(delta>6)delta-=12;else if(delta< -6)delta+=12;
 if(!span.seeking&&Math.abs(delta)>.1)span.currentTime=now;
 $('#progress').style.transform='scaleX('+now/12+')';
 anim=requestAnimationFrame(sync);
}
function pauseMix(){
 ++job;cancelAnimationFrame(anim);span.pause();
 if(playing){base=cursor();playing=false;}
 for(const t of tracks)if(t.source){t.source.stop();t.source.disconnect();t.source=null}
 if(ac&&ac.state==='running')ac.suspend().catch(()=>{});
 listen.textContent='Play loop';listen.classList.remove('stop');listen.disabled=false;
}
listen.onclick=async()=>{
 if(playing){pauseMix();return}
 const token=++job;
 listen.textContent='Loading…';listen.disabled=true;note.textContent=help;
 try{
  span.muted=true;
  const sound=prepare();
  await Promise.all([sound,span.play()]);
  if(token!==job)return;
  span.currentTime=base;
  started=ac.currentTime+.035;
  for(const t of tracks){
   const src=ac.createBufferSource();
   src.buffer=t.buf;src.loop=true;src.loopStart=0;src.loopEnd=12;src.connect(t.bus);
   src.start(started,base);t.source=src;
  }
  playing=true;sync();
  listen.disabled=false;listen.classList.add('stop');listen.textContent='Pause';
 }catch(e){
  if(token===job){pauseMix();note.innerHTML='The mixer could not load. Try again or <a href="#making@82.5">hear the layers in the making of</a>.'}
 }
};
document.addEventListener('visibilitychange',()=>{if(document.hidden){pauseMix();haltFrames()}});
window.addEventListener('pagehide',()=>{pauseMix();haltFrames()});
const reader=document.createElement('dialog');
reader.className='reader';reader.setAttribute('aria-label','Studio notes');
reader.innerHTML='<div class="chrome"><a class="mono" download>Save notes</a><button class="close" autofocus>Close <span aria-hidden="true">×</span></button></div><article></article>';
document.body.append(reader);

reader.querySelector('button').onclick=()=>reader.close();
all('a[href$=".md"]').forEach(a=>a.onclick=async ev=>{
 if(ev.ctrlKey||ev.shiftKey||ev.metaKey||ev.altKey)return;
 ev.preventDefault();haltFrames();pauseMix();
 const page=reader.querySelector('article');
 page.textContent='Opening…';reader.querySelector('a').href=a.href;reader.showModal();
 try{
  const source=await fetch(a.href);if(!source.ok)throw Error('text');
  const prose=await source.text();
  page.replaceChildren();
  for(const line of prose.split(/\n\s*\n/)){
   const el=document.createElement(line.startsWith('#')?'h3':'p');
   el.textContent=line.replace(/^#+\s*/,'').replace(/\*+/g,'').replace(/\[([^\]]+)\]\([^)]+\)/g,'$1');
   page.append(el);
  }
  page.scrollTop=0;
 }catch{page.textContent='The note could not be displayed. Use Save notes to open a local copy.'}
});


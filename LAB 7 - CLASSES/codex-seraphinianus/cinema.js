'use strict';
const direct=document.body.dataset.format==='mp4';
const reels={
 screen:{name:'Reply',seconds:234,dir:direct?null:'open',avc:'64001f',file:'screen.mp4',lead:5,next:'making',end:'The making of Reply · 1:48'},
 preface:{name:"The Bird’s Name",seconds:24,file:"preface.mp4",next:"reply",end:"Play Reply · 3:14"},
 reply:{name:'Reply',seconds:194,dir:direct?null:'film',avc:'64001f',file:'reply.mp4',next:'making',end:'The making of Reply · 1:48'},
 making:{name:'The Third Letter',seconds:108,dir:direct?null:'making',avc:'640020',file:'letter.mp4',next:'crossing',end:'Crossing · 0:18'},
 crossing:{name:'Crossing',seconds:18,file:'crossing.mp4',next:'knot',end:'Knot + Span · 0:10'},
 knot:{name:'Knot + Span',seconds:10,file:'knot.mp4',next:'reply',end:'Reply · 3:14'}
};
const movie=$('#movie'),bar=$('#transport'),statusBox=$('#notice'),resume=$('#resume');
let current='title',prior='title',active=null,detach=null,playingBefore=false,fade=0;
function address(id){history.replaceState(null,'',id==='title'?location.pathname+location.search:'#'+id)}
function inform(message,action='',fn=null){
 statusBox.hidden=!message;$('#notice p').textContent=message;
 resume.hidden=!action;resume.textContent=action;resume.onclick=fn;
}
function wake(){
 if(current!=='stage')return;
 clearTimeout(fade);bar.classList.remove('sleep');
 if(!movie.paused)fade=setTimeout(()=>bar.classList.add('sleep'),2500);
}
function view(id){
 current=id;
 for(const p of all('main > section'))p.hidden=p.id!==id;
 const el=document.getElementById(id);el.scrollTop=0;
 if(id==='workshop')setShot(shot);
 if(id!=='stage'){
   el.tabIndex=-1;el.focus({preventScroll:true});el.style.outline='none';
 }
}
function clean(){
 clearTimeout(fade);if(detach)detach();detach=null;active=null;inform('');
}
// The same lettering, placed three ways. Only its position changes.
const descriptions=[
 'Under the bird, the marks might name a species.',
 'Under the spool, the very same marks might tell you the weight of the thread.',
 'Under both, they could describe a habit. This bird lines her nest with blue thread.'
];
const relocate=$('#relocate'),reading=$('#interpretation');
let worldFrom='title',worldScroll=0,worldFocus=null;
function positionCaption(i){
 relocate.dataset.position=String(i);
 reading.textContent=descriptions[i];
}
relocate.onclick=()=>positionCaption((Number(relocate.dataset.position)+1)%3);
function leaveWorld(){
 panel(worldFrom);
 document.getElementById(worldFrom).scrollTop=worldScroll;
 if(worldFocus?.isConnected)worldFocus.focus({preventScroll:true});
}
$('#worldback').onclick=leaveWorld;
function panel(id){
 if(id===current)return;
 haltFrames();pauseMix();
 if(id==='worldtext'){
   worldFrom=['contents','credits','title','end'].includes(current)?current:'title';
   worldScroll=document.getElementById(worldFrom).scrollTop;
   worldFocus=document.activeElement.closest('[data-panel="worldtext"]');
   $('#worldback').textContent={contents:'Contents',title:'Titles',credits:'Credits',end:'Back'}[worldFrom];
   if(current==='title'||current==='end')prior=current;
   positionCaption(0);
 }
 if(id==='contents'){
   if(current==='stage'){playingBefore=!movie.paused;movie.pause();prior='stage'}
   if(current==='title'||current==='end')prior=current;
 }
 if(id==='title'){clean();prior='title';playingBefore=false}
 if(current==='stage'&&id!=='stage')leaveFull();
 view(id);address(id);
 if(id==='stage'){
   address(active);wake();
   if(playingBefore)movie.play().catch(()=>{});
 }
}
function playFilm(id,at=0){
 if(!Object.hasOwn(reels,id))return;
 const r=reels[id];at=Math.max(0,Math.min(Number(at)||0,r.seconds-.18));
 haltFrames();pauseMix();clean();
 active=id;$('#now').textContent=r.name;syncTitle(at);
 movie.setAttribute('aria-label',r.name);view('stage');
 address(id+(at?'@'+at:''));wake();
 const delay=setTimeout(()=>{if(current==='stage'&&active===id&&movie.readyState<3&&statusBox.hidden)inform('Loading '+r.name+'…')},1200);
 const showWait=msg=>{clearTimeout(delay);inform(msg)};
 const failed=()=>{clearTimeout(delay);inform('This film could not load.','Try again',()=>playFilm(id,movie.currentTime||at))};
 function ready(running){
   clearTimeout(delay);
   if(running)inform('');
   else inform(r.name,'Play',()=>movie.play().catch(failed));
 }
 const leave=mountReel(movie,r,at,failed,showWait,ready);
 detach=()=>{clearTimeout(delay);leave()};
}
function syncTitle(t){
 const opening=active==='screen'&&t<40;
 $('#now').hidden=opening;
 $('#skip').hidden=!opening;
}
movie.addEventListener('timeupdate',()=>syncTitle(movie.currentTime));
$('#skip').onclick=()=>{
 if(active==='screen'){
   if(movie.readyState)movie.currentTime=40.084;
   else playFilm('screen',40);
   movie.focus();wake();
 }
};
function leaveFull(){
 if(document.fullscreenElement)document.exitFullscreen().catch(()=>{});
 else if(movie.webkitDisplayingFullscreen)movie.webkitExitFullscreen();
}
function full(){
 if(current!=='stage')return;
 if(document.fullscreenElement||movie.webkitDisplayingFullscreen)leaveFull();
 else if($('#stage').requestFullscreen)$('#stage').requestFullscreen().catch(()=>{});
 else if(movie.webkitEnterFullscreen)movie.webkitEnterFullscreen();
}
function route(){
 const [id,when]=location.hash.slice(1).split('@');
 if(Object.hasOwn(reels,id)){playFilm(id,+when||0);return}
 if(['contents','book','credits','workshop','sound','title','worldtext'].includes(id)){
   if(current==='stage'&&id!=='contents'){playingBefore=!movie.paused;movie.pause();prior='stage'}
   panel(id);
 }else if(current!=='title')panel('title');
}
movie.addEventListener('ended',()=>{
 if(!active||current!=='stage')return;
 leaveFull();const id=active,r=reels[id];
 $('#end-title').textContent=r.name;
 $('#entry').hidden=id!=='reply'&&id!=='screen';
 $('#coda').hidden=id!=='reply'&&id!=='screen';
 $('#next-label').textContent=r.end;
 $('#next-film').onclick=()=>playFilm(r.next);
 $('#again').onclick=()=>playFilm(id);
 view('end');address('title');
});
movie.addEventListener('playing',()=>{if(current!=='stage')movie.pause();else wake()});
for(const typ of ['pointermove','pointerdown','focusin','keydown'])$('#stage').addEventListener(typ,wake);
for(const typ of ['pause','seeking','play'])movie.addEventListener(typ,wake);
all('[data-film]').forEach(b=>b.onclick=()=>playFilm(b.dataset.film,b.dataset.at));
all('[data-panel]').forEach(b=>b.onclick=()=>{
 if(b.dataset.press)shot=b.dataset.press;
 panel(b.dataset.panel);
});
function closePanel(){
 if(current==='worldtext'){leaveWorld();return}
 if(current==='contents')panel(prior==='stage'&&!active?'title':prior);
 else if(current==='end'||current==='stage')panel('title');
 else if(current!=='title')panel('contents');
}
$('[data-back]').onclick=closePanel;
document.addEventListener('keydown',e=>{
 if(e.defaultPrevented||e.ctrlKey||e.metaKey||e.altKey||reader.open)return;
 const k=e.key.toLowerCase();
 if(k==='escape'){if(!document.fullscreenElement){e.preventDefault();closePanel()}return}
 if(k==='c'){e.preventDefault();if(current==='contents')closePanel();else panel('contents');return}
 if(e.target.matches('input,button,a,summary')&&(k===' '||k==='enter'||k.includes('arrow')))return;
 if(current==='title'&&[' ','enter'].includes(k)){e.preventDefault();playFilm('screen');return}
 if(current!=='stage')return;
 if(k==='f'){e.preventDefault();full();return}
 if(k===' '){
   e.preventDefault();movie.paused?movie.play().catch(()=>{}):movie.pause();
 }else if(k==='arrowright'||k==='arrowleft'){
   e.preventDefault();
   movie.currentTime=Math.max(0,Math.min(reels[active].seconds-.1,movie.currentTime+(e.shiftKey?60:10)*(k==='arrowright'?1:-1)));
 }else if(/^[0-9]$/.test(k)){e.preventDefault();movie.currentTime=reels[active].seconds*(+k)/10}
 else if(k==='['||k===']'){
   const list=Object.keys(reels),item=list[list.indexOf(active)+(k===']'?1:-1)];
   if(item)playFilm(item);
 }
 wake();
},true);
window.addEventListener('hashchange',route);
window.addEventListener('pagehide',()=>{if(active)movie.pause()});
route();

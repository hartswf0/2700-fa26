// Both long films are H.264/AAC fragmented MP4. Use HLS where supported.
// Other browsers keep the next two fragments warm and fetch the requested
// fragment first on a seek. The files stay on the same origin as the player.
'use strict';
function mountReel(video,reel,start,onError,onWait,onReady){
  let dead=false,media=null,objectUrl=null,buffer=null,inFlight=null,read=false;
  let fallback=false,attemptedNative=false,newStart=start;
  const events=new AbortController(), pieces=new Map();
  const n=Math.ceil(reel.seconds/8);
  const mp4='video/mp4; codecs="avc1.'+reel.avc+', mp4a.40.2"';
  const address=i=>reel.dir+'/'+(i<0?'init.mp4':String(i).padStart(2,'0')+'.m4s');
  const watch=(node,event,fn)=>node.addEventListener(event,fn,{signal:events.signal});
  function source(url){
    video.src=url;
    video.load();
    video.play().catch(e=>{
      if(dead||e.name==='AbortError')return;
      if(e.name==='NotAllowedError')onReady(false);
      else if(!video.error)onError();
    });
  }
  function release(){
    if(inFlight)inFlight.abort();
    if(objectUrl)URL.revokeObjectURL(objectUrl);
    objectUrl=null;buffer=null;media=null;
  }
  async function fetchPart(i,signal){
    if(pieces.has(i))return pieces.get(i);
    for(let retry=0;;retry++){
      try{
        const response=await fetch(address(i),{signal});
        if(!response.ok)throw Error('Media '+response.status);
        const bytes=await response.arrayBuffer();
        if(bytes.byteLength<128)throw Error('Incomplete media');
        if(!signal.aborted)pieces.set(i,bytes);
        return bytes;
      }catch(err){
        if(retry>=2||signal.aborted||dead)throw err;
        await new Promise(resolve=>setTimeout(resolve,500*(retry+1)));
      }
    }
  }
  async function combine(){
    if(dead||fallback)return;
    fallback=true;
    release();
    onWait('Loading the film…');
    const control=inFlight=new AbortController();
    try{
      const data=[await fetchPart(-1,control.signal)];
      for(let i=0;i<n;i+=3){
        if(dead)return;
        data.push(...await Promise.all([i,i+1,i+2].filter(j=>j<n).map(j=>fetchPart(j,control.signal))));
        if(dead)return;
        onWait('Loading the film · '+Math.round((data.length-1)*100/n)+'%');
      }
      if(!dead){
        objectUrl=URL.createObjectURL(new Blob(data,{type:'video/mp4'}));
        pieces.clear();source(objectUrl);
      }
    }catch(e){if(!dead)onError()}
  }
  function supported(){
    return window.MediaSource && MediaSource.isTypeSupported(mp4);
  }
  function stream(){
    const ms=media=new MediaSource();
    watch(ms,'sourceopen',async()=>{
      if(media!==ms||fallback||dead||buffer)return;
      const added=new Set();
      let busy=false,last=-1;
      const index=()=>Math.min(n-1,Math.floor(Math.max(0,video.currentTime-.08)/8));
      let primed=false;
      function arrived(i){
        if(dead||fallback)return;
        if(i>=0){
          added.add(i);
        }
      }
      function pump(){
        if(dead||fallback||!buffer||buffer.updating||media.readyState==='closed')return;
        const at=primed?index():Math.min(n-1,Math.floor(newStart/8));
        if(busy){
          if(last>=0&&Math.abs(last-at)>3&&!added.has(at))inFlight.abort();
          return;
        }
        let i=at;
        while(i<n&&added.has(i))i++;
        // A jump can leave earlier fragments unseen. Once the rest of this
        // viewing range is buffered, release the final audio and video frames.
        // A seek back into a gap reopens the stream on the next append.
        if(i>=n){
          if(media.readyState==='open')try{media.endOfStream()}catch{}
          return;
        }
        if(i>at+2)return;
        load(i);
      }
      async function load(i){
        busy=true;last=i;
        const c=inFlight=new AbortController();
        try{
          const bytes=await fetchPart(i,c.signal);
          if(dead||fallback||c.signal.aborted)return;
          await new Promise((resolve,reject)=>{
            let ok=()=>{if(!dead&&!fallback)buffer.removeEventListener('error',fail);resolve()};
            let fail=()=>reject(Error('Cannot append'));
            buffer.addEventListener('updateend',ok,{once:true});
            buffer.addEventListener('error',fail,{once:true});
            buffer.appendBuffer(bytes);
          });
          if(dead||fallback)return;
          if(i===-1){media.duration=reel.seconds+.084}
          else if(!primed){
            primed=true;
            if(newStart>0)video.currentTime=newStart+.083;
          }
          arrived(i);
        }catch(e){
          if(dead||fallback)return;
          if(!c.signal.aborted){combine();return}
        }finally{
          busy=false;
          if(!dead&&!fallback)pump();
        }
      }
      try{
        buffer=media.addSourceBuffer(mp4);
        watch(video,'seeking',pump);watch(video,'timeupdate',pump);
        watch(video,'waiting',pump);
        await load(-1);
      }catch{combine()}
    });
    objectUrl=URL.createObjectURL(ms);source(objectUrl);
  }
  watch(video,'playing',()=>onReady(true));
  watch(video,'loadedmetadata',()=>{
    if(!media&&newStart>0)video.currentTime=newStart;
  });
  watch(video,'error',()=>{
    if(dead)return;
    if(!reel.dir||fallback){onError();return}
    newStart=video.currentTime||newStart;
    if(attemptedNative&&!media&&supported())stream();
    else combine();
  });
  if(!reel.dir)source(reel.file);
  else if(video.canPlayType('application/vnd.apple.mpegurl')){
    attemptedNative=true;source(reel.dir+'/stream.m3u8');
  }else if(supported())stream();
  else combine();
  return ()=>{
    dead=true;events.abort();video.pause();
    release();pieces.clear();video.removeAttribute('src');video.load();
  };
}
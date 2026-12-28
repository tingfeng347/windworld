// Capture the game's own Web Audio graph against the fixed movie clock.
// This adapter lives only in the recorder page. Shader readback, loading
// maps and staging a shot must take zero time in the soundtrack.
const fs=require('node:fs');
const path=require('node:path');
const {execFileSync,spawnSync}=require('node:child_process');
const assert=require('node:assert/strict');

function offlineGraph({seconds,sampleRate}){
  const samples=Math.round(seconds*sampleRate);
  let at=0,ctx=null,offset=0,buffer,loops=0,events=0;
  window.AudioContext=class extends OfflineAudioContext{
    constructor(){super(2,samples,sampleRate);ctx=this}
    get currentTime(){return at}
    resume(){return Promise.resolve()}
    createBufferSource(){
      const player=super.createBufferSource();
      const start=player.start.bind(player);
      player.start=()=>{
        if(player.loop)loops++;
        else events++;
        start(at);
      };
      return player;
    }
  };
  // update() usually throttles itself on wall time. The recorder ticks
  // it exactly once a simulated frame, including frames skipped in proofs.
  const update=soundscape.update;
  soundscape.update=()=>{};
  window.locationSound={
    async cut(){
      if(soundscape.enabled)await soundscape.toggle();
    },
    async roll(name){
      await soundscape.toggle();
      if(!ctx||soundscape.failed||soundscape.silent)throw Error('Could not prepare location sound');
      if(view.watch?.mate)soundscape.companion('observe');
      if(name==='crane'||name==='courier')soundscape.flight();
      update(true);
    },
    step(dt){
      offset+=dt;at=min(seconds,offset);
      update(true);
    },
    async mix(){
      if(abs(at-seconds)>.0001)throw Error('Sound and picture clocks diverged: '+at+' vs '+seconds);
      buffer=await ctx.startRendering();
      return {samples,sampleRate,seconds,loops,events};
    },
    read(index,n){
      const left=buffer.getChannelData(0),right=buffer.getChannelData(1);
      const pcm=new Float32Array(n*2);
      for(let i=0;i<n;i++){pcm[2*i]=left[index+i];pcm[2*i+1]=right[index+i]}
      const bytes=new Uint8Array(pcm.buffer);
      if(bytes.toBase64)return bytes.toBase64();
      let s='';
      for(let i=0;i<bytes.length;i+=4096)s+=String.fromCharCode(...bytes.subarray(i,i+4096));
      return btoa(s);
    }
  };
}

async function finish(page,folder,movie){
  const stats=await page.evaluate(()=>locationSound.mix());
  const file=path.join(folder,'reel.f32'),mix=path.join(folder,'reel.m4a');
  const fd=fs.openSync(file,'w');
  try{
    const block=192000;
    for(let i=0;i<stats.samples;i+=block){
      const n=Math.min(block,stats.samples-i);
      const data=await page.evaluate(([i,n])=>locationSound.read(i,n),[i,n]);
      fs.writeFileSync(fd,Buffer.from(data,'base64'));
    }
  }finally{fs.closeSync(fd)}
  assert.equal(fs.statSync(file).size,stats.samples*8);
  const args=['-nostdin','-y','-hide_banner','-f','f32le','-ar',String(stats.sampleRate),'-ac','2','-i',file];
  const fades='afade=t=in:d=0.12,afade=t=out:st='+Math.max(0,stats.seconds-1.14)+':d=1.14';
  const measure=spawnSync('ffmpeg',[...args,'-af',fades+',ebur128=peak=true:framelog=verbose','-f','null','-'],{encoding:'utf8'});
  assert.equal(measure.status,0,measure.stderr);
  const summary=measure.stderr.split('Summary:').at(-1);
  stats.loudness=Number(summary.match(/I:\s+([\d.\-]+) LUFS/)?.[1]);
  stats.peak=Number(summary.match(/Peak:\s+([\d.\-]+) dBFS/)?.[1]);
  assert(Number.isFinite(stats.loudness+stats.peak),'Silent or invalid audio: '+summary);
  // One constant gain leaves close/loud sounds and distant ambience in
  // proportion. Avoid pushing a single footstep into the codec ceiling.
  stats.gain=Number(Math.min(-19-stats.loudness,-1.6-stats.peak,18).toFixed(2));
  execFileSync('ffmpeg',[...args,'-loglevel','error','-af',fades+',volume='+stats.gain+'dB',
    '-c:a','aac','-b:a','192k',mix]);
  if(movie){
    const final=path.join(folder,'reel.sound.mp4');
    execFileSync('ffmpeg',['-loglevel','error','-y','-i',movie,'-i',mix,'-map','0:v','-map','1:a','-c','copy','-movflags','+faststart',final]);
    const streams=JSON.parse(execFileSync('ffprobe',['-v','error','-show_streams','-of','json',final])).streams;
    assert.equal(streams.length,2);
    assert.equal(streams[1].codec_name,'aac');assert.equal(+streams[1].sample_rate,stats.sampleRate);
    assert.equal(streams[1].channels,2);
    for(const s of streams)assert(Math.abs(+s.duration-stats.seconds)<.025,'Unexpected duration '+s.duration);
    execFileSync('ffmpeg',['-v','error','-xerror','-i',final,'-f','null','-']);
    fs.renameSync(final,movie);
  }
  fs.unlinkSync(file);
  return stats;
}
module.exports={offlineGraph,finish};

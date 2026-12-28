// Record four typical approaches, stops and openings through the exported
// game's mixer. All gains are measured before any movie normalisation.
const fs=require('node:fs');
const path=require('node:path');
const {pathToFileURL}=require('node:url');
const assert=require('node:assert/strict');
const {offlineGraph}=require('./location-audio.cjs');
const root=path.resolve(__dirname,'../..');
const build=path.join(root,'build/wayfarer');
const {chromium}=require(require.resolve('playwright-core',{paths:[build,__dirname]}));
const game=path.resolve(process.argv[2]||path.join(root,'out/wayfarer/index.html'));
const folder=path.resolve(process.argv[3]||path.join(build,'mix'));
const sampleRate=48000,duration=10;
const dB=v=>Number((20*Math.log10(Math.max(1e-7,v))).toFixed(2));
function measure(buf,a,b){
  let peak=0,sum=0,n=0;
  for(let j=Math.round(a*sampleRate)*8;j<Math.round(b*sampleRate)*8;j+=4){
    const v=buf.readFloatLE(j);
    assert(Number.isFinite(v));
    peak=Math.max(Math.abs(v),peak);sum+=v*v;n++;
  }
  return {peak:dB(peak),rms:dB(Math.sqrt(sum/n))};
}
(async()=>{
  const browser=await chromium.launch({channel:'chrome',headless:true});
  const errors=[];
  try{
    const p=await browser.newPage({viewport:{width:1088,height:612},offline:true});
    p.on('pageerror',e=>errors.push(e.message));
    p.on('console',m=>{if(m.type()==='error')errors.push(m.text())});
    await p.addInitScript(()=>{
      const request=window.requestAnimationFrame.bind(window);
      window.requestAnimationFrame=f=>f.name==='frame'?0:request(f);
    });
    await p.goto(pathToFileURL(game).href);
    await p.waitForFunction(()=>typeof dead!=='undefined'&&(dead||document.querySelector('#error').hidden),
      null,{timeout:60000,polling:65});
    assert(!await p.evaluate(()=>dead));
    if(await p.locator('#startGame').isVisible()){
      await p.locator('#startGame').click();
      await p.waitForFunction(()=>!busy&&!foyer.shown,null,{polling:85});
    }
    await p.evaluate(offlineGraph,{seconds:4*duration,sampleRate});
    const at=[];
    for(let i=0;i<4;i++){
      const start=await p.evaluate(async i=>{
        if(region!==i)await change(i,false,true,false);
        enter(i,true,false);
        options.volume=1;
        visit([27,26,25,24][i]);
        await locationSound.roll('circuit');
        let mark;
        for(let frame=0;frame<600;frame++){
          if(frame===120)visit(28);
          if(frame===175)beginCourt();
          if(frame===250||frame===300)courtControl(' ');
          tick(1/60);
          if(view.watch?.awake&&mark===undefined)mark=frame/60;
          locationSound.step(1/60);
        }
        await locationSound.cut();
        return mark;
      },i);
      assert(start>5&&start<6.8,'Failed to open figure '+i+' at '+start);
      at.push(i*duration+start);
    }
    const stats=await p.evaluate(()=>locationSound.mix());
    const blocks=[];
    for(let i=0;i<stats.samples;i+=sampleRate){
      blocks.push(Buffer.from(await p.evaluate(([i,n])=>locationSound.read(i,n),[i,sampleRate]),'base64'));
    }
    const buf=Buffer.concat(blocks);
    const mix=at.map((t,i)=>({
      approach:measure(buf,i*duration+.3,i*duration+2),
      rings:measure(buf,t-.58,t),
      figure:measure(buf,t,t+2.7),
      ambience:measure(buf,t+3.18,t+4.01)
    }));
    const result={game,stats,mix,units:'dBFS',overall:measure(buf,0,40)};
    fs.mkdirSync(folder,{recursive:true});
    fs.writeFileSync(path.join(folder,'court-mix.f32'),buf);
    fs.writeFileSync(path.join(folder,'court-mix.json'),JSON.stringify(result,null,2));
    console.log(JSON.stringify(result));
    assert.deepEqual(errors,[]);
    assert(stats.loops>=12&&stats.events>=10);
    assert(result.overall.peak<-.3,'Insufficient peak headroom');
    for(const shot of mix){
      assert(shot.ambience.rms>-64&&shot.rings.peak>shot.ambience.peak);
      assert(shot.figure.peak>shot.ambience.peak);
    }
  }finally{await browser.close()}
})().catch(e=>{console.error(e);process.exitCode=1});

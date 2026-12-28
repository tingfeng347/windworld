// Offline viewfinder regression. Advance to fixed poses, freeze time and
// use the real shutter and browser download for each crop and render style.
'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),crypto=require('node:crypto');
const path=require('node:path'),{pathToFileURL}=require('node:url');
const root=path.resolve(__dirname,'../..');
const driver=require(require.resolve('playwright-core',{paths:[path.join(root,'build/wayfarer'),__dirname]}));
const [file,channel='chrome',out='prints',kind='normal']=process.argv.slice(2);
const report={sha256:crypto.createHash('sha256').update(fs.readFileSync(file)).digest('hex'),
  channel,kind,errors:[],prints:[]};
fs.mkdirSync(out,{recursive:true});
async function pose(id){
  if(photo)stopPhoto();
  const surface=id>=8?'field':id>=4;
  await change(id%4,false,true,surface);
  if(dead||busy)throw Error('scene change '+id);
  enter(region,true,surface);clock=10.23;
  if(terrain.inside)study();else startWalk([2,4,5,4][region]);
  for(let i=0;i<138;i++)tick(.01);
  render();startPhoto();
}
async function exposeFrame(){
  let steps=0,created=0,destroyed=0,live=0;
  const draw=gpu.draw,texture=gpu.texture;
  const state=()=>[clock,...hero.p,view.rot,view.tilt,...photo.eye,photo.q,photo.tilt,photo.yaw];
  const progressive=typeof printTask!=='undefined';
  const before=state(),expected=progressive&&realistic&&roomForCache()&&canvas.width*canvas.height<=6500000;
  const started=progressive&&printTask?printTask.step:0;
  const dims=cropFrame(canvas.width,canvas.height,photo.crop).slice(2);
  gpu.draw=function(info,...args){if(info[2]==='develop')steps++;return draw.call(gpu,info,...args)};
  gpu.texture=function(...args){
    const t=texture(...args);created++;live++;
    const release=t.texture.destroy.bind(t.texture);
    t.texture.destroy=()=>{destroyed++;live--;release()};
    return t;
  };
  try{
    if(!captureQueued)throw Error('shutter not pressed');
    const start=performance.now();
    render();
    if(device)await device.queue.onSubmittedWorkDone();
    if(dead||captureQueued)throw Error('camera stopped');
    const kept=progressive&&printTask?printTask.frames.filter(Boolean).length:0;
    if(kept!==(expected?1:0)||live!==(expected&&started<2?1:0))
      throw Error('unexpected photo buffers '+[live,created,destroyed,kept,started]);
    return {name:terrain.name||names[region],steps,started,created,destroyed,expected,dims,
      canvas:[canvas.width,canvas.height],buffer:[screenW,screenH],before,after:state(),
      profile:Array.from(uniforms.slice(0,16)),ms:performance.now()-start};
  }finally{gpu.draw=draw;gpu.texture=texture}
}
async function main(){
  const native=['webkit','firefox'].includes(channel);
  const browser=await driver[native?channel:'chromium'].launch({headless:true,...(native?{}:{channel:'chrome'})});
  try{
    report.version=browser.version();
    const p=await browser.newPage({offline:true,viewport:{width:1096,height:628},acceptDownloads:true});
    p.setDefaultTimeout(60000);
    p.on('pageerror',e=>report.errors.push(e.message.slice(0,500)));
    p.on('console',e=>{if(e.type()==='error')report.errors.push(e.text().slice(0,550))});
    await p.addInitScript(kind=>{
      const frame=requestAnimationFrame.bind(window);
      window.requestAnimationFrame=f=>f.name==='frame'?0:frame(f);
      let r=10831;Math.random=()=>{r=Math.imul(1664525,r)+1013904223;return (r>>>0)/4294967296};
      if(kind==='small')Object.defineProperty(navigator,'deviceMemory',{value:2});
    },kind);
    const url=pathToFileURL(path.resolve(file));
    if(channel==='gl')url.searchParams.set('renderer','webgl');
    await p.goto(url.href);
    await p.waitForFunction(()=>typeof dead!=='undefined'&&(dead||!busy&&document.querySelector('#error').hidden));
    if(await p.evaluate(()=>dead))throw Error(await p.locator('#error').innerText());
    report.renderer=await p.evaluate(()=>document.documentElement.dataset.renderer);
    await p.locator('#startGame').click();
    await p.waitForFunction(()=>!busy&&!foyer.shown);
    async function shoot(id,style='balanced',crop=0,blur=0){
      await p.evaluate(({style,crop,blur})=>{
        photo.crop=crop;photo.aperture=blur;photo.locked=false;photo.measure=!!blur;photo.ev=blur ? .27 : 0;
        realistic=style!=='ascii';realMix=Number(realistic);
        const f=style==='high'?2:style==='low'?0:1;
        if(fidelity!==f){fidelity=f;resize()}
        frameCrop();render();
      },{style,crop,blur});
      const name=[String(id).padStart(2,'0'),style,crop,blur].join('-')+'.png';
      const [download,r]=await Promise.all([p.waitForEvent('download'),(async()=>{
        await p.keyboard.press('x');
        return p.evaluate(exposeFrame);
      })()]);
      await download.saveAs(path.join(out,name));
      const bytes=fs.readFileSync(path.join(out,name));
      assert(bytes.length>22000&&bytes.subarray(1,4).toString()==='PNG',name);
      assert.deepEqual([bytes.readUInt32BE(16),bytes.readUInt32BE(20)],r.dims);
      assert.deepEqual(r.before,r.after,'camera moved during '+name);
      assert.equal(r.steps,r.expected?4-r.started:0);
      assert.equal(r.created,r.expected?Math.max(0,2-r.started):0);
      report.prints.push({fileName:name,bytes:bytes.length,...r});
      console.log(name,r.steps,bytes.length);
    }
    for(const id of (channel==='chrome'&&kind==='normal'?[0,1,2,3,4,5,6,7,8,9,10,11]:[0,2])){
      await p.evaluate(pose,id);
      await shoot(id);
      if(!id){
        await shoot(id,'low',1);
        await shoot(id,'high');
        await shoot(id,'balanced',2,.6);
        await shoot(id,'balanced',3);
        await shoot(id,'high',4);
        await shoot(id,'ascii',4);
      }
    }
    assert.deepEqual(report.errors,[]);
    report.passed=true;
  }finally{
    fs.writeFileSync(path.join(out,'report.json'),JSON.stringify(report,null,2)+'\n');await browser.close();
  }
}
main().catch(e=>{console.error(e);process.exitCode=1});

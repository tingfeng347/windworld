// Cold switches are compared with returns between real surfaces, chambers
// and fields. Only the measurements disable the frame scheduler.
'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),crypto=require('node:crypto');
const path=require('node:path'),{pathToFileURL}=require('node:url');
const root=path.resolve(__dirname,'../..');
const driver=require(require.resolve('playwright-core',{paths:[path.join(root,'build/wayfarer'),__dirname]}));
const [src,engine='chrome',output='transitions.json',kind='normal']=process.argv.slice(2);
const game=path.resolve(src),report={sha256:crypto.createHash('sha256').update(fs.readFileSync(game)).digest('hex'),
  engine,kind,errors:[],trips:[]};
async function visitPair({from,to,repeat}){
  const drain=async()=>{
    if(device)return device.queue.onSubmittedWorkDone();
    // A command flush alone can return before the GPU is done on WebGL.
    const gl=gpu.gl,sync=gl.fenceSync(gl.SYNC_GPU_COMMANDS_COMPLETE,0);
    if(!sync)throw Error('unable to fence the arrival frame');
    gl.flush();
    const end=performance.now()+30000;
    try{
      for(;;){
        const state=gl.clientWaitSync(sync,0,0);
        if(state===gl.ALREADY_SIGNALED||state===gl.CONDITION_SATISFIED)return;
        if(state!==gl.TIMEOUT_EXPIRED||performance.now()>end)throw Error('arrival frame did not complete');
        await new Promise(r=>setTimeout(r,0));
      }
    }finally{gl.deleteSync(sync)}
  };
  const area=id=>id>=8?'field':id>=4;
  const move=async id=>{
    const t=performance.now();
    await change(id%4,false,false,area(id));
    const prepared=performance.now()-t;
    if(dead||busy||region!==id%4||terrain!==chapterMap(id%4,area(id)))throw Error('arrival '+id);
    if(model.world&&model.world!==terrain)throw Error('wrong mesh');
    const stale=!!(model.cast||model.canopy);
    render();await drain();
    return {id,prepared,presented:performance.now()-t,stale,name:terrain.name||names[region]};
  };
  if(terrain!==chapterMap(from%4,area(from)))await move(from);
  const places=[terrain],resources=[model];
  const saved=hero.p.slice(),range=model.castCamera(saved,[saved[0],saved[1]+2,saved[2]+5]);
  const results=[];
  for(let j=0;j<repeat;j++){
    const i=1-j%2,next=i?to:from;
    const run=await move(next);
    if(run.stale)throw Error('stale shadows when returning to '+run.name);
    run.reused=model===resources[i];results.push(run);
    if(j===0){resources.push(model);places.push(terrain)}
    if(terrain!==places[i])throw Error('map identity changed');
    if(!i){
      if(length3(hero.p,saved)>1e-3)throw Error('drift in position on return');
      if(model.castCamera(saved,[saved[0],saved[1]+2,saved[2]+5])!==range)throw Error('camera index changed');
    }
  }
  return results;
}
async function run(){
  const native=['webkit','firefox'].includes(engine);
  const b=await driver[native?engine:'chromium'].launch({headless:true,...(native?{}:{channel:'chrome'})});
  try{
    report.browser=b.version();
    const p=await b.newPage({offline:true,viewport:{width:1280,height:720}});
    p.setDefaultTimeout(90000);
    p.on('pageerror',e=>report.errors.push(e.message.slice(0,600)));
    p.on('console',e=>{if(e.type()==='error')report.errors.push(e.text().slice(0,600))});
    await p.addInitScript(kind=>{
      const frame=requestAnimationFrame.bind(window);
      window.requestAnimationFrame=f=>f.name==='frame'?0:frame(f);
      if(kind==='small')Object.defineProperty(navigator,'deviceMemory',{value:2});
    },kind);
    const url=pathToFileURL(game);
    if(engine==='gl')url.searchParams.set('renderer','webgl');
    await p.goto(url.href);
    await p.waitForFunction(()=>typeof dead!=='undefined'&&(dead||!busy&&document.querySelector('#error').hidden));
    await p.locator('#startGame').click();
    await p.waitForFunction(()=>!busy&&!foyer.shown);
    Object.assign(report,await p.evaluate(()=>({renderer:document.documentElement.dataset.renderer,
      memory:navigator.deviceMemory,coarse:matchMedia('(pointer:coarse)').matches,cache:typeof returnModel!=='undefined'})));
    assert.equal(report.renderer,engine==='gl'||engine==='firefox'?'webgl2':'webgpu');
    const canReuse=report.cache&&(report.memory?report.memory>4:!report.coarse);
    for(const i of [0,1,2,3]){
      for(const j of [i+4,i+8]){
        const batch=await p.evaluate(visitPair,{from:i,to:j,repeat:6});
        for(const run of batch.slice(1))assert.equal(run.reused,canReuse,run.name);
        report.trips.push(batch);
      }
    }
    report.allocations=await p.evaluate(()=>{
      const old=gpu.texture;let allocations=0;
      gpu.texture=function(...args){allocations++;return old(...args)};
      const check=f=>{allocations=0;f();resize();return allocations};
      try{
        const steady=check(()=>{}),ascii=check(()=>quality=1.32),real=check(()=>fidelity=2);
        return {steady,ascii,real};
      }finally{gpu.texture=old}
    });
    if(report.cache){
      assert.equal(report.allocations.steady,0);assert.equal(report.allocations.ascii,3);
      report.background=await p.evaluate(()=>{
        const before=!!returnModel;
        Object.defineProperty(document,'hidden',{value:true,configurable:true});
        try{document.dispatchEvent(new Event('visibilitychange'))}finally{delete document.hidden}
        return {before,after:!!returnModel};
      });
      assert.deepEqual(report.background,{before:canReuse,after:false});
    }
    const samples=report.trips.flatMap(b=>b.slice(1));
    const median=key=>{const v=samples.map(r=>r[key]).sort((a,b)=>a-b);return (v[v.length/2]+v[v.length/2-1])/2};
    report.repeats={count:samples.length,prepared:median('prepared'),presented:median('presented')};
    assert.deepEqual(report.errors,[]);
    report.passed=true;
    console.log('OK',engine,kind,report.repeats,report.allocations);
  }finally{
    fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n');
    await b.close();
  }
}
run().catch(e=>{console.error(e);process.exitCode=1});

// Exercise the original requestAnimationFrame loop and its pending-frame
// budget in an isolated offline copy. Count actual frame submissions, not
// just browser animation callbacks. Frame pacing includes CPU and GPU stalls;
// it does not measure monitor scanout or promise a rate on other hardware.
const path=require('node:path'),fs=require('node:fs'),os=require('node:os');
const {pathToFileURL}=require('node:url'),{createHash}=require('node:crypto');
const assert=require('node:assert/strict');
const root=path.resolve(__dirname,'../..'),dir=path.join(root,'build/wayfarer');
const driver=require(require.resolve('playwright-core',{paths:[dir,__dirname]}));
const args=process.argv.slice(2);
function value(key,base){
  const i=args.indexOf(key);
  return i<0?base:args[i+1];
}
const game=path.resolve(value('--file',path.join(root,'out/wayfarer/index.html')));
const out=path.resolve(value('--out',path.join(dir,'pacing.json')));
const [width,height]=value('--size','1440x810').split('x').map(Number);
const duration=Number(value('--ms',2400));
const serial=args.includes('--serial'),steps=Number(value('--frames',60));
assert(Number.isSafeInteger(steps)&&steps>=12);
const profile=args.includes('--gpu');
const channel=value('--channel','chrome'),renderer=value('--renderer',channel==='firefox'?'gl':'gpu');
assert(['chrome','webkit','firefox'].includes(channel)&&['gl','gpu'].includes(renderer));
assert(!profile||renderer==='gpu','timestamps require WebGPU');
assert(!profile||serial&&steps<=64,'--gpu requires --serial and at most 64 frames');
const scenes=value('--scenes','0,1,2,3,4,5,6,7,8,9,10,11').split(',').map(Number);
const modes=value('--modes','balanced,ascii,low,high').split(',');
const settings={low:0,balanced:1,high:2,ascii:1};
assert(modes.every(key=>key in settings));
assert(scenes.every(i=>Number.isInteger(i)&&i>=0&&i<12));
assert(width>0&&height>0&&duration>=500);
const report={file:game,size:fs.statSync(game).size,viewport:[width,height],ms:duration,created:new Date(),channel,renderer,
  measurement:serial?'frame with queue drain':'submissions in live animation loop',
  cpu:os.cpus()[0].model,platform:process.platform,loadAtStart:os.loadavg(),loads:[],samples:[],errors:[]};
async function measure({mode,qualityLevel,duration,serial,steps,profile}){
  if(dead||busy)throw Error(document.querySelector('#error').textContent);
  const indoor=!!terrain.inside;
  enter(region,true,typeof areaOf==='function'?areaOf():indoor);
  if(serial)clock=6.1;
  realistic=mode!=='ascii';realMix=Number(realistic);
  if(fidelity!==qualityLevel){fidelity=qualityLevel;resize()}
  if(indoor)study();
  else startWalk([2,4,5,4][region]);
  for(let i=0;i<138;i++)tick(.01);
  const next=()=>new Promise(requestAnimationFrame);
  const drain=async()=>{
    if(device)return device.queue.onSubmittedWorkDone();
    // WebGL finish/flush alone does not establish a portable completion
    // time. Yield between polls. Serial timings include this polling delay.
    const gl=gpu.gl,sync=gl.fenceSync(gl.SYNC_GPU_COMMANDS_COMPLETE,0);
    if(!sync)throw Error('unable to fence the frame');
    gl.flush();
    const until=performance.now()+30000;
    try{
      for(;;){
        const state=gl.clientWaitSync(sync,0,0);
        if(state===gl.ALREADY_SIGNALED||state===gl.CONDITION_SATISFIED)break;
        if(state===gl.WAIT_FAILED||performance.now()>=until)throw Error('WebGL sync failed');
        await new Promise(r=>setTimeout(r,1));
      }
    }finally{gl.deleteSync(sync)}
    if(gl.isContextLost()||gl.getError()!==gl.NO_ERROR)throw Error('invalid WebGL frame');
  };
  const shot=async()=>{
    tick(1/120);tick(1/120);
    render();
    await drain();
  };
  await drain();
  for(let i=0;i<14;i++)await (serial?shot():next());
  await drain();
  const prior=render,starts=[],cost=[],visibility=[],elapsed=[],mirrored=[];
  let callbacks=0,end=0;
  // Timestamp writes can change tile merging. Keep profiling opt-in and
  // resolve everything only once after the last measured frame.
  const markers=[],savedPass=profile&&GPUCommandEncoder.prototype.beginRenderPass,draw=gpu.draw;
  let query,offset=0,first=false;
  if(profile){
    query=device.createQuerySet({type:'timestamp',count:2048});
    GPUCommandEncoder.prototype.beginRenderPass=function(opts){
      const timestampWrites={querySet:query,beginningOfPassWriteIndex:offset++,endOfPassWriteIndex:offset++};
      first=true;
      return savedPass.call(this,{...opts,timestampWrites});
    };
    gpu.draw=function(info,...args){
      if(first){
        const name=info[2]==='atmosphere'&&args[1][0][1]===mirrorParams?'reflection':info[2]||info[1];
        markers.push([name,offset-2,starts.length]);
        first=false;
      }
      draw.call(gpu,info,...args);
    };
  }
  const begin=performance.now();
  render=function(){
    const a=performance.now();
    prior();
    starts.push(a);
    cost.push(performance.now()-a);
    const groups=model.batches.groups,base=groups[0]?.at??model.count;
    let main=model.batches.submitted?.main??base,mirror=model.batches.submitted?.mirror??base;
    for(const g of groups){
      main+=g.visible*g.count+(g.coarse||0)*(g.far?.[2]||0);
      mirror+=(g.reflected??g.size)*g.count+(g.echoes||0)*(g.far?.[2]||0);
    }
    visibility.push(main/3);
    mirrored.push(uniforms[47]?mirror/3:0);
  };
  try{
    do{
      if(dead||document.hidden)throw Error('Lost view in '+mode);
      if(!serial){await next();callbacks++}
      end=performance.now();
      const progress=serial?starts.length/steps:(end-begin)/duration;
      const turn=.398*sin(PI*progress);
      if(view.watch){
        view.watch.touring=false;
        view.watch.yaw=relics[region].orbit[0]+turn;
      }else{
        view.yaw=turn;freeLookUntil=clock+1;
      }
      if(serial){
        const start=performance.now();
        await shot();
        end=performance.now();
        elapsed.push(end-start);
      }
    }while(serial?starts.length<steps:end-begin<duration);
  }finally{
    render=prior;
    if(profile){GPUCommandEncoder.prototype.beginRenderPass=savedPass;gpu.draw=draw}
  }
  await drain();
  if(starts.length<3)throw Error('Insufficient frame samples');
  const dt=(serial?elapsed:starts.slice(1).map((s,k)=>s-starts[k])).sort((a,b)=>a-b);
  const round=v=>Math.round(v*100)/100;
  const pct=(xs,q)=>round(xs[Math.floor((xs.length-1)*q)]);
  const frames=starts.length;
  let passes;
  if(profile){
    const size=offset*8;
    const dest=device.createBuffer({size,usage:GPUBufferUsage.QUERY_RESOLVE|GPUBufferUsage.COPY_SRC});
    const read=device.createBuffer({size,usage:GPUBufferUsage.COPY_DST|GPUBufferUsage.MAP_READ});
    const encoder=device.createCommandEncoder();
    encoder.resolveQuerySet(query,0,offset,dest,0);
    encoder.copyBufferToBuffer(dest,0,read,0,size);
    device.queue.submit([encoder.finish()]);
    await read.mapAsync(GPUMapMode.READ);
    const times=new BigUint64Array(read.getMappedRange());
    // Tile GPUs overlap the start timestamps of different passes. Report
    // advances of the completion frontier, not summed per-pass durations.
    // The first draw names each pass. Several passes can share the same name.
    const series={},span=Array(frames).fill(0);
    let prev=-1,latest=0n;
    for(const [key,i,j] of markers){
      if(prev!==j){latest=times[i];prev=j}
      const ms=Math.max(0,Number(times[i+1]-latest)*1e-6);
      if(times[i+1]>latest)latest=times[i+1];
      (series[key]??=Array(frames).fill(0))[j]+=ms;
      span[j]+=ms;
    }
    passes={spanMs:pct(span.sort((a,b)=>a-b),.5),completionAdvancesMs:{}};
    for(const [key,samples] of Object.entries(series))
      passes.completionAdvancesMs[key]=pct(samples.sort((a,b)=>a-b),.5);
    read.unmap();read.destroy();dest.destroy();query.destroy();
  }
  return {world:terrain.name||names[region],style:mode,frames,callbacks,passes,
    path:realMix?(typeof visibleMap!=='undefined'&&visibleMap?'surface':'depth'):'ascii',
    camera:serial?Array.from(uniforms.slice(0,16)):undefined,
    ms:round(end-begin),fps:round(serial?frames*1000/(end-begin):(frames-1)*1000/(starts.at(-1)-starts[0])),
    medianMs:pct(dt,.5),p95Ms:pct(dt,.95),maxMs:round(dt.at(-1)),
    over50Ms:dt.filter(x=>x>50).length,cpuMedianMs:pct(cost.sort((a,b)=>a-b),.5),
    mainTriangles:Math.round(visibility.reduce((v,n)=>v+n,0)/frames),
    reflectionTriangles:Math.round(mirrored.reduce((v,n)=>v+n,0)/frames),
    buffer:realistic?[screenW,screenH]:[cols,rows],display:[canvas.width,canvas.height]};
}
const baseline=value('--against','');
const runs=Number(value('--runs',baseline?2:1));
assert(Number.isInteger(runs)&&runs>0);
assert(!baseline||serial,'Use --serial for interleaved comparisons to prevent competing frame loops');
async function openBuild(b,file,build){
  const p=await b.newPage({viewport:{width,height},offline:true,deviceScaleFactor:1});
  p.on('console',m=>{if(m.type()==='error')report.errors.push(m.text().slice(0,470))});
  p.on('pageerror',e=>report.errors.push(e.message));
  p.on('request',r=>{if(/^https?:/.test(r.url()))report.errors.push(r.url())});
  // A second run mode presents exactly the same camera path to each build.
  // Wait for the GPU after each frame. These numbers cannot be interpreted
  // as a display refresh rate or compared with live submission counts.
  if(profile)await p.addInitScript(()=>{
    const request=GPUAdapter.prototype.requestDevice;
    GPUAdapter.prototype.requestDevice=function(desc={}){
      if(!this.features.has('timestamp-query'))throw Error('timestamp-query unavailable');
      return request.call(this,{...desc,requiredFeatures:['timestamp-query']});
    };
  });
  if(serial)await p.addInitScript(()=>{
    const raf=window.requestAnimationFrame.bind(window);
    window.requestAnimationFrame=f=>f.name==='frame'?0:raf(f);
  });
  const start=Date.now();
  const url=pathToFileURL(file);
  if(renderer==='gl')url.searchParams.set('renderer','webgl');
  await p.goto(url.href);
  await p.waitForFunction(()=>typeof dead!=='undefined'&&(dead||!busy&&document.querySelector('#error').hidden),null,{timeout:60000});
  const state=await p.evaluate(()=>[document.documentElement.dataset.renderer,dead?errBox.textContent:'']);
  assert.equal(state[1],'');
  assert.equal(state[0],renderer==='gl'?'webgl2':'webgpu');
  if(await p.locator('#startGame').isVisible()){
    await p.locator('#startGame').click();
    await p.waitForFunction(()=>!busy&&!foyer.shown,null,{polling:85});
  }
  return {p,build,file,bootMs:Date.now()-start,size:fs.statSync(file).size,
    sha256:createHash('sha256').update(fs.readFileSync(file)).digest('hex')};
}
async function switchMap(n){
  const indoor=n>=4&&n<8,field=n>=8,started=performance.now();
  await change(n%4,false,true,field?'field':indoor);
  if(dead||busy||!!terrain.inside!==indoor||!!terrain.open!==field||region!==n%4)throw Error('failed to load '+n);
  return {world:terrain.name||names[region],loadMs:Math.round(performance.now()-started)};
}
async function benchmark(){
  const b=await (channel==='chrome'?driver.chromium:driver[channel]).launch({
    headless:true,...(channel==='chrome'?{channel}:{})});
  try{
    report.browser=b.version();
    if(channel==='chrome')report.chrome=report.browser;
    if(serial){report.steps=steps;delete report.ms}
    const active=await openBuild(b,game,'candidate');
    const builds=baseline?[await openBuild(b,path.resolve(baseline),'baseline'),active]:[active];
    report.bootMs=active.bootMs;
    report.graphics=await active.p.evaluate(()=>device?[device.adapterInfo?.architecture,device.adapterInfo?.vendor]:
      [gpu.gl.getParameter(gpu.gl.VERSION),gpu.gl.getParameter(gpu.gl.RENDERER)]);
    report.builds=builds.map(({p,...details})=>details);
    for(const id of scenes){
      for(const {p,build} of builds){
        const load=await p.evaluate(switchMap,id);
        report.loads.push({...load,build});
      }
      for(const mode of modes)for(let run=0;run<runs;run++){
        let reference;
        for(const {p,build} of (run%2?builds.slice().reverse():builds)){
          if(baseline)await p.bringToFront();
          const entry=await p.evaluate(measure,{mode,qualityLevel:settings[mode],duration,serial,steps,profile});
          report.samples.push({...entry,build,run});
          if(baseline){
            const pose=[entry.world,entry.frames,entry.camera,entry.buffer,entry.display];
            if(reference)assert.deepEqual(pose,reference,'matching camera, frame count and dimensions for '+id+' '+mode);
            else reference=pose;
          }
          console.log(build,entry.world,mode,entry.medianMs,entry.p95Ms,'ms (median, p95)',
            serial?'queue drained':entry.fps+' submissions/s');
        }
      }
    }
    assert.deepEqual(report.errors,[]);
    report.complete=true;
  }finally{
    await b.close();
    report.loadAtEnd=os.loadavg();
    fs.mkdirSync(path.dirname(out),{recursive:true});
    fs.writeFileSync(out,JSON.stringify(report,null,2)+'\n');
  }
}
benchmark().catch(e=>{console.error(e);process.exitCode=1});

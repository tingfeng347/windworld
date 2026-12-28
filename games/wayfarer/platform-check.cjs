// A separate browser profile per run. Exercise the public launch UI without
// creating, deleting or reading any of the user's actual saves.
'use strict';
const assert=require('node:assert/strict'),path=require('node:path'),fs=require('node:fs');
const {pathToFileURL}=require('node:url'),crypto=require('node:crypto');
const root=path.resolve(__dirname,'../..'),build=path.join(root,'build/wayfarer');
const driver=require(require.resolve('playwright-core',{paths:[build,__dirname]}));
function option(k,fallback){
  const i=process.argv.indexOf('--'+k);return i<0?fallback:process.argv[i+1];
}
const channel=option('channel','chrome'),mode=option('renderer','auto'),mobile=process.argv.includes('--touch');
const game=path.resolve(option('file',path.join(root,'out/wayfarer/index.html')));
const out=path.resolve(option('out',path.join(build,'platform-'+channel+'-'+mode+(mobile?'-touch':''))));
const hash=bytes=>crypto.createHash('sha256').update(bytes).digest('hex');
const report={game,sha256:hash(fs.readFileSync(game)),channel,mode,mobile,host:process.platform+'-'+process.arch,
  checks:[],pictures:[],errors:[],requests:[],warnings:[]};
fs.mkdirSync(out,{recursive:true});
const pass=(name,details)=>{report.checks.push({name,details});console.log('OK',name,details??'')};
async function comparePhoto(p,download){
  const bytes=fs.readFileSync(await download.path()),filename=download.suggestedFilename();
  const result=await p.evaluate(async raw=>{
    const source=document.querySelector('.proof img');
    await source.decode();
    const copy=new Image();
    copy.src='data:image/'+(raw.startsWith('iVBOR')?'png':raw.startsWith('/9j/')?'jpeg':'webp')+';base64,'+raw;
    await copy.decode();
    const w=source.naturalWidth,h=source.naturalHeight;
    if(w!==copy.naturalWidth||h!==copy.naturalHeight)throw Error('photo size changed');
    const frame=document.createElement('canvas');
    frame.width=w;frame.height=h;
    const ctx=frame.getContext('2d',{alpha:false,willReadFrequently:true});
    const pixels=img=>{ctx.drawImage(img,0,0);return ctx.getImageData(0,0,w,h).data};
    const a=pixels(source),b=pixels(copy);
    let changed=0;
    for(let i=0;i<a.length;i++)if(a[i]!==b[i])changed++;
    return {w,h,changed,original:source.src.split(',')[1]===raw,source:source.src.split(';')[0].slice(11)};
  },bytes.toString('base64'));
  assert.equal(result.changed,0);
  const ext=result.source==='jpeg'?'jpg':channel==='firefox'?'png':'webp';
  assert(filename.endsWith('.'+ext),filename);
  if(ext==='png')assert.equal(bytes.readUInt32BE(0),0x89504e47);
  else assert(result.original);
  return {...result,filename,bytes:bytes.length};
}
// Track only the storage textures used by the WebGL vertex/instance path.
// No getParameter calls in the submit loop and no changes to the upload.
function trackVectorUploads(){
  const gl=WebGL2RenderingContext.prototype,bind=gl.bindTexture,allocate=gl.texStorage2D,write=gl.texSubImage2D;
  const sizes=new WeakMap(),active=new WeakMap();
  const counts=window.vectorUploads={packed:0,float:0,partial:0};
  gl.bindTexture=function(target,texture){
    if(target===this.TEXTURE_2D)active.set(this,texture);
    return bind.apply(this,arguments);
  };
  gl.texStorage2D=function(target,levels,format,w,h){
    if(target===this.TEXTURE_2D&&(format===this.RGB32UI||format===this.RGBA32F))
      sizes.set(active.get(this),{w,h,format});
    return allocate.apply(this,arguments);
  };
  gl.texSubImage2D=function(target,level,x,y,w,h){
    const key=active.get(this),data=sizes.get(key);
    if(data&&target===this.TEXTURE_2D){
      sizes.delete(key);
      counts[data.format===this.RGB32UI?'packed':'float']++;
      if(x||y||level||w!==data.w||h!==data.h)counts.partial++;
    }
    return write.apply(this,arguments);
  };
}
async function run(){
  const native=['firefox','webkit'].includes(channel);
  const browser=await driver[native?channel:'chromium'].launch({headless:true,...(native?{}:{channel})});
  report.browser=browser.version();
  try{
    const ctx=await browser.newContext({offline:true,acceptDownloads:true,hasTouch:mobile,
      viewport:mobile?{width:390,height:844}:{width:1120,height:672}});
    const p=await ctx.newPage();
    if(channel==='firefox'||mode==='gl')await p.addInitScript(trackVectorUploads);
    p.setDefaultTimeout(63000);
    p.on('pageerror',e=>report.errors.push(e.message.slice(0,480)));
    p.on('console',m=>{
      if(m.type()==='error')report.errors.push(m.text().slice(0,540));
      else if(m.type()==='warning'&&report.warnings.length<12)report.warnings.push(m.text().slice(0,230));
    });
    p.on('request',r=>{if(/^https?:|^wss?:/.test(r.url()))report.requests.push(r.url())});
    p.on('crash',()=>report.errors.push('browser crash'));
    const url=pathToFileURL(game);if(mode==='gl')url.searchParams.set('renderer','webgl');
    const ev=(f,v)=>p.evaluate(f,v),key=k=>p.keyboard.press(k),wait=(f,a)=>p.waitForFunction(f,a);
    const tap=async v=>{const l=typeof v==='string'?p.locator(v):v;await l[mobile?'tap':'click']()};
    async function healthy(){
      const status=await ev(()=>({dead,text:document.querySelector('#error').textContent,
        code:gpu?.gl?.getError()||0,renderer:document.documentElement.dataset.renderer}));
      assert.equal(status.dead,false,status.text);assert.equal(status.code,0);
      report.renderer=status.renderer;
      if(mode==='gl')assert.equal(status.renderer,'webgl2');
      if(mode==='gpu')assert.equal(status.renderer,'webgpu');
    }
    const stable=async()=>{
      // A full queue can be replenished on every RAF. Wait for the frame
      // carrying the last style change, then its completion on that device.
      await wait(()=>dead||(!busy&&!refreshScene&&realMix===Number(realistic)));
      await ev(async()=>{
        if(dead)return;
        const renderer=gpu;
        if(device)await device.queue.onSubmittedWorkDone();
        else{
          const gl=gpu.gl,sync=gl.fenceSync(gl.SYNC_GPU_COMMANDS_COMPLETE,0);
          if(!sync)throw Error('unable to fence a platform screenshot');
          const until=performance.now()+30000;
          try{
            gl.flush();
            for(;;){
              const state=gl.clientWaitSync(sync,0,0);
              if(state===gl.ALREADY_SIGNALED||state===gl.CONDITION_SATISFIED)break;
              if(state!==gl.TIMEOUT_EXPIRED||performance.now()>until)throw Error('platform frame stalled');
              await new Promise(r=>setTimeout(r,5));
            }
          }finally{gl.deleteSync(sync)}
        }
        if(renderer!==gpu)throw Error('renderer changed during screenshot');
        await new Promise(r=>requestAnimationFrame(()=>requestAnimationFrame(()=>r())));
      });
      await healthy();
    };
    const shot=async name=>{
      await stable();
      const bytes=await p.screenshot({type:'jpeg',quality:87,path:path.join(out,name+'.jpg')});
      assert.ok(bytes.length>9600,name+' is nearly blank');
      report.pictures.push({name,size:bytes.length,sha256:hash(bytes)});
    };
    const boot=async(reload=false)=>{
      if(reload)await p.reload();else await p.goto(url.href);
      await wait(()=>typeof dead!=='undefined'&&(dead||document.querySelector('#error').hidden));
      await healthy();assert(await p.locator('#startGame').isVisible());
    };
    const start=async()=>{
      await tap('#startGame');await wait(()=>!busy&&!foyer.shown&&clock>.1);await stable();
    };
    const home=async()=>{
      await tap('#bag');await wait(()=>book==='settings'&&paused);
      const pose=await ev(()=>[clock,...hero.p,hero.a]);await p.waitForTimeout(135);
      assert.deepEqual(await ev(()=>[clock,...hero.p,hero.a]),pose);
      await tap('.homeButton');await wait(()=>foyer.shown&&book==='title'&&!busy&&!foyer.pending);
    };
    const beginning=Date.now();await boot();
    pass('title ready',report.renderer+' in '+(Date.now()-beginning)+'ms');
    await shot('00-title');
    assert.equal(await ev(()=>localStorage.getItem(originalKey)),null);
    await tap('#frontStyle');await shot('01-title-type');await tap('#frontStyle');
    await tap('#frontPrefs');await tap('#frontActions .back');await stable();
    const onChart=()=>wait(()=>skyChart?.camera&&skyChart.cast===gpu&&chartGPU?.owner===gpu&&
      skyChart.focus===(skyChart.index<0?0:1)&&!reconnecting);
    const loseGL=async()=>{
      await ev(()=>{const loss=gpu.gl.getExtension('WEBGL_lose_context');loss.loseContext();setTimeout(()=>loss.restoreContext(),640)});
      await wait(()=>!!reconnecting);await wait(()=>dead||(!reconnecting&&!busy));await stable();
    };
    const titleRecord=await ev(()=>JSON.stringify(localStorage));
    await tap('#freeRoam');await onChart();await shot('01-chart');
    await tap('[data-district="0"]');await onChart();
    assert.equal(await ev(()=>skyChart.index),0);
    await tap('#chartStyle');await wait(()=>realMix===0);await shot('01-chart-type');
    const restoreGL=report.renderer==='webgl2'&&await ev(()=>!!gpu.gl.getExtension('WEBGL_lose_context'));
    if(restoreGL){
      await loseGL();await onChart();
      assert.equal(await ev(()=>skyChart.index===0&&realMix===0),true);
      pass('WebGL context restored on the active ASCII star chart');
    }
    await tap('#chartStyle');await wait(()=>realMix===1);
    const [x,y,j]=await ev(()=>{
      const s=skyChart,i=s.index;
      for(const [j,site] of worlds[i].sites.entries()){
        const [x,y]=projectChart(s.camera,chartInWorld(i,site.p)).map(Math.round);
        if(document.elementFromPoint(x,y)?.id==='chartWindow'&&chartHit(x,y)?.j===j)return [x,y,j];
      }
      throw Error('No selectable lamp in snow region');
    });
    if(mobile)await p.touchscreen.tap(x,y);else await p.mouse.click(x,y);
    await wait(j=>skyChart.site===j,j);await shot('01-chart-snow');
    assert.equal(await ev(()=>skyChart.site),j);
    await tap('#chartAcross');await onChart();await tap('#chartBack');await stable();
    assert.equal(await ev(()=>JSON.stringify(localStorage)),titleRecord);
    pass('title chart, dual styles, single-tap site selection and cancellation');
    if(!mobile&&await p.locator('#frontFull').isVisible()){
      await tap('#frontFull');await wait(()=>!!(document.fullscreenElement||document.webkitFullscreenElement));
      await tap('#frontFull');await wait(()=>!(document.fullscreenElement||document.webkitFullscreenElement));
      pass('enter and leave fullscreen');
    }
    await start();await shot('02-snow');
    assert.equal(await ev(()=>storeKey===originalKey&&region===0&&storageOK),true);
    const old=await ev(()=>hero.p);await p.keyboard.down('w');await p.waitForTimeout(650);await p.keyboard.up('w');
    assert.notDeepEqual(await ev(()=>hero.p),old);
    if(mobile)await key('n');else await tap('#sound');
    await wait(()=>soundscape.enabled||document.getElementById('sound').disabled);
    await p.waitForTimeout(760);assert.equal(await ev(()=>soundscape.enabled),true);
    if(mobile)await key('n');else await tap('#sound');
    pass('walking and environmental audio');
    await key('o');await wait(()=>terrain.open&&!busy);
    await ev(()=>visit(terrain.subjects[0].id));
    await key('e');await wait(()=>!!photo?.subject);await key('Space');
    await wait(()=>!document.querySelector('#savePrint').disabled);
    await tap('#savePrint');await wait(()=>!photo||!!document.querySelector('#cameraNotice').textContent);
    const print=await ev(async()=>{
      const f=prints[0][terrain.subjects[0].id];
      if(!f)return {problem:document.querySelector('#cameraNotice').textContent};
      const img=new Image();img.src=f.src;await img.decode();
      return {codec:f.src.split(';')[0],ok:checkPrint(f),w:img.naturalWidth,h:img.naturalHeight};
    });
    assert.ok(print.ok&&print.w>0&&print.h>0,JSON.stringify(print));
    // Open the actual album in a short window. A download event alone can
    // conceal an empty file or a downscaled/re-encoded photo.
    const viewport=p.viewportSize();
    await key('q');await wait(()=>!!document.querySelector('.contact'));
    await p.setViewportSize({width:533,height:360});
    await tap('.contact button:first-child');
    await tap('.proof .enlarge');
    const saves=[];
    for(const scope of ['.lightbox','.proof']){
      const [file]=await Promise.all([p.waitForEvent('download'),tap(p.locator(scope).getByText('保存照片',{exact:true}))]);
      const result=await comparePhoto(p,file);
      assert.deepEqual([result.w,result.h],[print.w,print.h]);
      saves.push(result);
      if(scope==='.lightbox'){
        await tap(p.locator(scope).getByText('返回相簿',{exact:true}));
        await wait(()=>!document.querySelector('.lightbox'));
      }
    }
    await p.setViewportSize(viewport);await key('Escape');await wait(()=>!book);
    pass('both album downloads match the stored pixels on a short screen',saves);
    const record=await ev(()=>{save();return [region,...hero.p,travelLog().lit,view.yaw,view.pitch]});
    await home();
    const digest=async()=>hash(JSON.stringify(await ev(()=>[localStorage.getItem(originalKey),
      localStorage.getItem(originalKey+'.photos.'+foyer.slots[0].sheet)])));
    const initial=await digest();
    await boot(true);
    assert.equal(await digest(),initial);
    await start();
    assert.deepEqual(await ev(()=>[region,...hero.p,travelLog().lit,view.yaw,view.pitch]),record);
    pass('title does not rewrite journal, exact pose, photo and reload',print);
    await home();const original=await digest();
    await tap('#slotList');await shot('03-slots');
    await tap('[data-slot="1"]');await wait(()=>!busy&&!foyer.shown);
    assert.equal(await ev(()=>region===0&&!areaOf()&&travelLog().lit===0&&storeKey===saveKeyFor(1)),true);
    await key('3');await wait(()=>!busy&&region===2);
    const next=await ev(()=>{visit(terrain.sites.findIndex(s=>s.action));interact();save();return travelLog().lit});
    assert.ok(next);
    await home();await tap('#slotList');await tap('[data-slot="1"]');
    await tap(p.getByText('重新开始',{exact:true}));await tap(p.getByText('保留原进度',{exact:true}));
    await tap(p.getByText('继续旅程',{exact:true}));await wait(()=>!foyer.shown&&!busy);
    assert.equal(await ev(()=>travelLog().lit),next);
    await boot(true);await start();
    assert.equal(await ev(()=>travelLog().lit),next);
    assert.equal(await digest(),original);
    await home();await tap('#slotList');await tap('[data-slot="0"]');await tap(p.getByText('继续旅程',{exact:true}));
    await wait(()=>!foyer.shown&&!busy);
    assert.deepEqual(await ev(()=>[region,...hero.p,travelLog().lit,view.yaw,view.pitch]),record);
    pass('independent slots including return, cancellation, restart and last active slot');
    if(restoreGL){
      await loseGL();
      assert.deepEqual(await ev(()=>[region,...hero.p,travelLog().lit,view.yaw,view.pitch]),record);
      await shot('04-restored');
      pass('WebGL context restored without losing position or photograph');
    }
    if(!process.argv.includes('--launch-only')){
      if(mobile)await p.setViewportSize({width:852,height:393});
      for(let i=0;i<4;i++){
        for(const [area,suffix] of [[false,'surface'],[true,'inner'],['field','field']]){
          await ev(async([i,a])=>{await change(i,false,true,a);if(!realistic)command('t')},[i,area]);
          await wait(([i,a])=>!busy&&region===i&&areaOf()===a,[i,area]);
          const name=await ev(()=>terrain.name||names[region]);
          await shot('view-'+i+'-'+suffix+'-real');
          await tap('#style');await shot('view-'+i+'-'+suffix+'-ascii');
          await tap('#atlas');await wait(()=>view.blend>.92);
          await ev(()=>{if(!groundAt(terrain,...hero.p))throw Error('invalid ground')});
          await tap('#atlas');await wait(()=>view.blend<.05);
          pass(name+' dual rendering and 3D map');
        }
      }
      await key('t');await stable();
      await key('8');await wait(()=>!!festival&&!busy);
      await shot('05-paper');await key('Space');await wait(()=>festival.air);
      await p.waitForTimeout(660);await shot('06-sky');await key('t');await shot('07-sky-type');
      await key('Escape');await wait(()=>!festival&&!busy);
      await key('0');await wait(()=>book==='journey');await shot('08-lamp');
      await key('Escape');await wait(()=>!book);pass('festival and lamp shaders');
    }
    if(report.renderer==='webgl2'&&(channel==='firefox'||mode==='gl')){
      const counts=await ev(()=>window.vectorUploads);
      assert(counts.packed>0&&counts.float>0);assert.equal(counts.partial,0);
      pass('first WebGL mesh and instance uploads cover their allocations',counts);
    }
    assert.deepEqual(report.errors,[]);assert.deepEqual(report.requests,[]);
    pass('offline, no uncaught errors');report.passed=true;
  }finally{await browser.close()}
}
run().catch(e=>{console.error(e);report.errors.push(e.stack);process.exitCode=1}).finally(()=>{
  fs.writeFileSync(path.join(out,'report.json'),JSON.stringify(report,null,2));
});

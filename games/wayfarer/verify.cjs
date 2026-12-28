// Integration checks on the exported player in a temporary local Chrome
// profile. Keep this independent of the user's browser session and progress.
const fs=require('node:fs');
const path=require('node:path');
const {pathToFileURL}=require('node:url');
const assert=require('node:assert/strict');
const root=path.resolve(__dirname,'../..');
const build=path.join(root,'build/wayfarer');
const {chromium}=require(require.resolve('playwright-core',{paths:[build,__dirname]}));
const args=process.argv.slice(2);
function value(key,otherwise){
  const i=args.indexOf(key);
  return i<0?otherwise:args[i+1];
}
const game=path.resolve(value('--file',path.join(root,'out/wayfarer/index.html')));
const folder=path.resolve(value('--out',path.join(build,'verification')));
const url=pathToFileURL(game).href;
fs.mkdirSync(folder,{recursive:true});
const report={game,size:fs.statSync(game).size,
  sha256:require('node:crypto').createHash('sha256').update(fs.readFileSync(game)).digest('hex'),
  checks:[],errors:[],requests:[],regions:[],photos:[]};
function pass(name,details){
  console.log('OK',name,details??'');
  report.checks.push({name,details});
}
let browser;
async function launchPage(config={},expectedError=null){
  const p=await browser.newPage({viewport:{width:1366,height:768},deviceScaleFactor:1,
    offline:true,acceptDownloads:true,...config});
  p.setDefaultTimeout(10000);
  p.on('console',m=>{
    if(m.type()==='error'&&!expectedError?.(m.text()))report.errors.push(m.text().slice(0,500));
  });
  p.on('pageerror',e=>report.errors.push(e.stack?.slice(0,800)||e.message));
  p.on('request',r=>{if(/^(https?|wss?):/.test(r.url()))report.requests.push(r.url())});
  p.on('crash',()=>report.errors.push('renderer crash'));
  await p.goto(url);
  await ready(p);
  return p;
}
async function ready(p){
  await p.waitForFunction(()=>typeof dead!=='undefined'&&(dead||document.querySelector('#error').hidden),
    null,{timeout:23000});
  const fail=await p.evaluate(()=>dead?document.querySelector('#error').textContent:'');
  assert.equal(fail,'');
  if(await p.locator('#startGame').isVisible())await p.locator('#startGame').click();
  await p.waitForFunction(()=>!busy&&!document.getElementById('foyer')?.matches(':not([hidden])')&&clock>.1);
}
// Return a centerline location visible between the HTML labels. Use true
// mouse/touch input in the test so a pan or pinch cannot masquerade as a tap.
function openPoint(){
  for(const e of terrain.paths)for(const f of [.5,.35,.65]){
    const m=bookmark(terrain,[e.a,e.b,f]);
    if(!m)continue;
    const xy=projectToMap(m.p,uniforms);
    if(!xy)continue;
    const [x,y]=xy.map(Math.round);
    if(document.elementFromPoint(x,y)!==canvas)continue;
    const pin=findRoad(x,y,uniforms,touching?13:6)?.mark;
    if(pin?.e===e&&!groundAt(terrain,...pin.p).item.site)return [x,y,pin.p];
  }
}
// Exercise a genuine GPUDevice loss on fresh, disposable profiles. The
// checks retain references to prove no navigation or page reload occurred.
async function deviceRecovery(){
  const p=await launchPage();
  const reloads=[];
  p.on('framenavigated',f=>{if(f===p.mainFrame())reloads.push(f.url())});
  const verifyRebuild=async (p,mode)=>{
    const row=await p.evaluate(async kind=>{
      if(kind==='foot'){
        tracks.press(hero.p,hero.a,1);
        view.yaw=.293;view.pitch=.214;
      }
      const old=device,w=terrain,ch=travelLog(),a=hero,v=view,finds=ch.found;
      const style=realistic,spot=hero.p.slice(),frame=photo,plate=tracks.texture,mesh=model.mesh;
      const films=photo&&[...photo.eye,photo.q,photo.yaw,photo.tilt,photo.ev];
      const n=tracks.update()[3],previousPhase=clock;
      old.destroy();await old.lost;await reconnecting;
      if(dead)throw Error(errBox.innerText);
      if(busy||!errBox.hidden||device===old||model.mesh===mesh||tracks.texture===plate)
        throw Error('old resource present');
      if(w!==terrain||ch!==travelLog()||a!==hero||v!==view||style!==realistic||finds!==ch.found||
        length3(spot,hero.p)>.001||tracks.update()[3]!==n)throw Error('lost simulation state');
      if(kind==='foot'&&(view.yaw!==.293||view.pitch!==.214||!n))throw Error('view reset');
      if(kind==='atlas'&&(!view.survey||view.layer!==2))throw Error('atlas reset');
      if(kind==='photo'&&(photo!==frame||clock!==previousPhase||
        JSON.stringify(films)!==JSON.stringify([...photo.eye,photo.q,photo.yaw,photo.tilt,photo.ev])))throw Error('camera reset');
      if(kind==='guide'&&(view.mate.mode!=='trace'||!ch.seeking||style))throw Error('guide reset');
      render();
      // An empty backbuffer can still report success on an invalidated device.
      const scratch=document.createElement('canvas');scratch.width=96;scratch.height=54;
      const ctx=scratch.getContext('2d',{alpha:false});
      ctx.drawImage(canvas,0,0,96,54);
      const colors=new Set(new Uint32Array(ctx.getImageData(0,0,96,54).data.buffer)).size;
      await device.queue.onSubmittedWorkDone();
      if(colors<120||!model.cast)throw Error('empty render '+colors);
      return {kind,colors,footprints:n,world:terrain.name||names[region],style};
    },mode);
    await p.waitForFunction(()=>!busy&&!dead&&model.cast&&pending>=0&&pending<=2);
    report.restores.push(row);
  };
  report.restores=[];
  await verifyRebuild(p,'foot');
  await p.evaluate(()=>change(1,true,false,true));
  await p.waitForFunction(()=>!busy&&terrain.inside&&view.blend>.996);
  await p.evaluate(()=>selectLayer(2));
  await verifyRebuild(p,'atlas');
  await p.keyboard.press('m');
  await p.waitForFunction(()=>view.blend<.009);
  await p.evaluate(async()=>{
    const src=worlds[2].field.packed;
    const leaving=terrain,oldMesh=model,fromRegion=region,fromArea=areaOf();
    const inflate0=inflate;
    let did=false;
    inflate=async bytes=>{
      if(src===bytes&&!did){
        did=true;
        const old=device;
        old.destroy();await old.lost;
        if(!reconnecting)throw Error('lost while loading');
      }
      return inflate0(bytes);
    };
    try{await change(2,false,false,'field')}finally{inflate=inflate0}
    if(!did||dead||busy||region!==2||!terrain.open||model.count===0)throw Error('map transition abandoned');
    if(returnModel===oldMesh)throw Error('stale return mesh from a lost device');
    await change(fromRegion,false,false,fromArea);
    if(terrain!==leaving||model===oldMesh||model.owner!==gpu)throw Error('invalid mesh on return');
    render();await device.queue.onSubmittedWorkDone();
    await change(2,false,false,'field');
  });
  await p.waitForFunction(()=>model.cast&&!busy&&view.mate);
  assert.deepEqual(reloads,[]);
  await p.close();
  let refuse=false,notice=0;
  const q=await launchPage({hasTouch:true,viewport:{width:390,height:844}},s=>{
    if(refuse&&s.startsWith('Error: 暂时无法恢复画面。')){notice++;return true}
    return false;
  });
  await q.evaluate(async()=>{await change(0,false,false,'field');command('c');command('t')});
  await q.waitForFunction(()=>realMix===0&&view.mate.wait);
  await verifyRebuild(q,'guide');
  await q.keyboard.press('b');await q.waitForFunction(()=>!!photo);
  await verifyRebuild(q,'photo');
  await q.keyboard.press('b');await q.waitForFunction(()=>!photo);
  await q.locator('#style').tap();await q.waitForFunction(()=>realMix===1);
  await q.keyboard.press('g');await q.waitForFunction(()=>travelLog().found>=1,null,{timeout:20000});
  // Deliberately deny both replacement adapters. The existing journal
  // must be exportable on the error screen without any WebGPU operation.
  refuse=true;
  const before=await q.evaluate(async()=>{
    command('b');
    const before=snapshot();
    requestDevice=async()=>null;
    const last=device;last.destroy();await last.lost;await reconnecting;
    if(!dead||errBox.hidden||!soundscape.silent)throw Error('no recovery notice');
    return before;
  });
  const waiting=q.waitForEvent('download');
  await q.locator('#error button').first().tap();
  const copy=JSON.parse(fs.readFileSync(await (await waiting).path(),'utf8'));
  assert.deepEqual(copy,before,'emergency export changed the frozen journal');
  assert.equal(await q.evaluate(data=>!!validProfile(data,true),copy),true);
  assert.equal(notice,1);
  refuse=false;
  await Promise.all([q.waitForEvent('load'),q.locator('#error button').last().tap()]);
  await ready(q);
  assert.equal(await q.evaluate(()=>travelLog().found),before.chapters[0].field.found);
  assert.deepEqual(await q.evaluate(()=>hero.p),before.chapters[0].field.position.slice(0,3));
  await q.close();
  pass('two intentionally denied adapter requests, emergency export and exact position after reload');
  pass('GPU reset, live atlas, mid-transfer loss, touch guide handover and photo freeze',report.restores.length+1);
}
async function desktop(){
  const p=await launchPage();
  const ev=(fn,arg)=>p.evaluate(fn,arg),key=k=>p.keyboard.press(k),pause=ms=>p.waitForTimeout(ms);
  const wait=(fn,arg)=>p.waitForFunction(fn,arg);
  const shot=async name=>{
    // Let the compositor present the new world after a direct visit. A CPU
    // change alone can precede the WebGPU canvas by more than one frame.
    await ev(()=>new Promise(done=>requestAnimationFrame(()=>requestAnimationFrame(()=>requestAnimationFrame(()=>done())))));
    await p.screenshot({path:path.join(folder,name+'.png')});
  };
  const click=(base,title)=>p.locator(base).getByText(title,{exact:true}).first().click();
  const state=()=>ev(()=>[region,...hero.p,hero.a,view.yaw,view.pitch,view.distance,aim]);
  const swap=async real=>{await key('t');await wait(v=>realMix===Number(v),real)};
  const world=async i=>{
    await key(String(i+1));await wait(r=>!busy&&region===r,i);await pause(100);
  };
  const drag=async(x,y,dx,dy,button='left')=>{
    await p.mouse.move(x,y);await p.mouse.down({button});
    await p.mouse.move(x+dx,y+dy,{steps:8});await p.mouse.up({button});
  };
  const capture=async name=>{
    const event=p.waitForEvent('download');
    await key('x');
    const file=await event,dest=path.join(folder,name+'.png');
    await file.saveAs(dest);
    const data=fs.readFileSync(dest);
    assert.equal(data.subarray(1,4).toString(),'PNG');
    assert.ok(data.length>25000,'empty frame or failed export');
    const dims=await ev(()=>photo?cropFrame(canvas.width,canvas.height,photo.crop).slice(2):[canvas.width,canvas.height]);
    assert.deepEqual([data.readUInt32BE(16),data.readUInt32BE(20)],dims);
    report.photos.push({name:file.suggestedFilename(),dimensions:dims,size:data.length});
  };
  report.gpu=await ev(()=>[device.adapterInfo?.architecture,device.adapterInfo?.vendor,device.limits.maxTextureDimension2D]);
  const start=await state();
  await key('c');assert.equal(await ev(()=>view.watch),null,'an unfinished chapter cannot start the finale');
  assert.equal(start[0],0);
  await shot('start');
  await key('b');await wait(()=>photo!==null);
  const still=await ev(()=>[clock,...hero.p,view.rot,view.tilt]);
  await p.mouse.click(618,501);await wait(()=>photo.locked);
  await p.mouse.wheel(0,-123);await wait(()=>photo.q>photo.home.q);
  await key('g');await key('c');await key('c');
  await p.locator('#ev').fill('0.3');
  await wait(()=>photo.grid&&photo.crop===2&&uniforms[166]>.298);
  await shot('focus');await capture('photo-landscape');
  await p.keyboard.down('e');await wait(()=>photo.eye[1]>photo.home.eye[1]+.52);
  await p.keyboard.up('e');await drag(768,294,-141,0,'right');
  await drag(604,351,134,-61);await key('i');
  await wait(()=>photo.hide&&uniforms[26]===1);
  await key('c');await key('c');await capture('photo-portrait');
  await swap(false);await capture('photo-portrait-ascii');await swap(true);
  assert.deepEqual(await ev(()=>[clock,...hero.p,view.rot,view.tilt]),still);
  await key('r');assert.ok(await ev(()=>!photo.hide&&!photo.aperture&&photo.eye===photo.home.eye));
  await key('Escape');assert.equal(await ev(()=>photo),null);
  assert.deepEqual(await state(),start);
  pass('detached viewfinder, depth metering, exposure, frozen scene, landscape and portrait exports');
  await swap(false);assert.deepEqual(await state(),start);await shot('glyphs');
  const grid=await ev(()=>cols);
  await key('v');assert.ok(await ev(()=>cols)>grid);
  await key('v');assert.ok(await ev(()=>cols)<grid);await key('v');
  await swap(true);assert.deepEqual(await state(),start);
  const res=await ev(()=>screenW);
  await key('v');assert.ok(await ev(()=>screenW)>res);
  await key('v');assert.ok(await ev(()=>screenW)<res);await key('v');
  pass('three quality levels, three grid densities and unchanged pose across the dissolve');
  const audioCount=await ev(()=>Object.keys(recordings).length);
  assert.equal(audioCount,56);
  assert.ok(await ev(()=>!soundscape.enabled&&soundscape.silent));
  await key('n');await wait(n=>soundscape.ready===n&&!soundscape.silent,audioCount);
  await key('b');await wait(()=>photo&&soundscape.silent);
  await key('b');await wait(()=>!photo&&!soundscape.silent);
  await key('p');await wait(()=>paused&&soundscape.silent);
  await key('Escape');await wait(()=>!book&&!soundscape.silent);
  // Chromium headless keeps document.hasFocus() true in every target.
  // Exercise real blur/focus listeners and verify the same gate as playback.
  await ev(()=>window.dispatchEvent(new Event('blur')));
  assert.ok(await ev(()=>soundscape.silent));
  await ev(()=>window.dispatchEvent(new Event('focus')));
  await wait(()=>!soundscape.silent);
  await key('n');assert.ok(await ev(()=>!soundscape.enabled&&soundscape.silent));
  pass('offline decode, mute, camera, pause and simulated blur/focus for '+audioCount+' audio clips');
  await key('f');await wait(()=>view.fp>.99&&view.zoom<.2);await shot('first-person');
  await key('f');await wait(()=>view.fp<.01&&view.zoom>6);
  await drag(612,385,139,66);
  assert.ok(await ev(()=>view.yaw>.29&&view.pitch>.155));
  await key('r');await key('m');await wait(()=>view.survey&&view.blend>.99);
  const old=await ev(()=>[view.azimuth,view.elevation,...view.pan,view.range]);
  await drag(122,355,-54,83);await drag(124,392,47,-63,'right');
  await p.mouse.move(64,255);await p.mouse.wheel(0,-68);
  await wait(range=>view.range<range,old[5]);
  const after=await ev(()=>[view.azimuth,view.elevation,...view.pan,view.range]);
  for(const idx of [0,1,2,4,5])assert.notEqual(after[idx],old[idx]);
  await key('r');await wait(a=>Math.abs(view.rot-a)<.001,old[0]);
  await p.locator('.marker').filter({hasText:'极光观星台'}).click();
  await pause(200);await shot('route');
  const preview=await ev(()=>[picked,trailDistance(previewPath),length3(hero.p,terrain.sites[picked].p)]);
  assert.equal(preview[0],17);assert.ok(preview[1]>preview[2]);
  await click('#detail','沿路漫游');await wait(()=>autoWalk&&travelled>2&&view.blend<.01);
  await p.keyboard.down('w');await wait(()=>!autoWalk);await p.keyboard.up('w');
  assert.equal(await ev(()=>aim),17);
  await key('Space');assert.equal(await ev(()=>aim),-1);
  await key('Space');await key('g');await wait(()=>autoWalk);await key('g');
  assert.equal(await ev(()=>autoWalk),false);await key('r');
  pass('first/third person, map drag, right-drag, zoom, path preview and manual takeover',preview);
  await key('m');await wait(()=>view.blend>.9995);
  const [px,py,target]=await ev(openPoint);
  await p.mouse.click(px,py);await wait(()=>picked===MARK);
  assert.ok(await ev(p=>length3(p,previewMark.p)<.38,target));await shot('pinned-path');
  await click('#detail','沿路引导');await wait(()=>aim===MARK&&view.blend<.001);
  await p.reload();await ready(p);
  assert.ok(await ev(p=>aim===MARK&&length3(p,trailMark.p)<.38,target),'restore custom destination on reload');
  await key('p');await wait(()=>book==='settings');await key('Escape');
  assert.ok(await ev(()=>aim===MARK&&!book),'map pin survives settings');
  await key('g');await wait(()=>autoWalk&&travelled>1.21);
  await key('Space');await key('r');
  pass('click a bridge, restore its custom destination, walk and cancel');
  await key('u');await wait(()=>view.survey&&view.blend>.997&&previewMark!=null);
  const candidate=await ev(()=>previewMark.key);
  await p.locator('#newRoad').click();
  assert.notDeepEqual(await ev(()=>previewMark.key),candidate);
  await p.locator('#north').click();
  await wait(()=>Math.abs(view.rot)<.001);
  await shot('new-trail');
  await click('#detail','沿路漫游');await wait(()=>autoWalk);
  await ev(()=>{for(let k=0;autoWalk&&k<1500;k++)tick(.01);save()});
  const walked=await ev(()=>chapters[0].walked);
  assert.ok(Object.keys(walked).length);
  await p.reload();await ready(p);
  assert.deepEqual(await ev(()=>chapters[0].walked),walked);
  await key('m');await wait(()=>view.blend>.997);await shot('footpaths');
  await key('m');await key('r');
  pass('orientation, unwalked suggestions, live footpath coverage and reload');
  // Launch over the approach, freeze a shot and pin a route from the air.
  const groundPose=await state();
  const groundLog=()=>ev(()=>{const {seen,lit,walked,seal}=chapters[0];return {seen,lit,walked,seal,travelled}});
  const beforeScout=await groundLog();
  await key('z');await wait(()=>scout?.phase===1&&uniforms[191]>.94);
  await p.keyboard.down('Space');await wait(()=>scout.p[1]>hero.p[1]+13);
  await p.keyboard.down('w');await wait(()=>flat(scout.p,hero.p)>12);
  await p.keyboard.up('Space');await p.keyboard.up('w');
  await drag(820,466,101,102);
  await wait(()=>scout.rot>.44&&scout.pitch>.63&&hypot(...scout.velocity)<.16);
  await shot('crane');await swap(false);await shot('crane-ink');
  await key('f');await wait(()=>scout.zoom<.09&&uniforms[191]<.015);
  await shot('crane-eye');await swap(true);await p.mouse.wheel(0,870);
  await wait(()=>scout.range>1.2);
  await key('f');await key('f');await wait(()=>uniforms[191]>.93);
  await key('b');await wait(()=>photo&&!document.querySelector('#paperHUD').getClientRects().length);
  const frozen=await ev(()=>[clock,...scout.p]);await pause(173);
  assert.deepEqual(await ev(()=>[clock,...scout.p]),frozen);
  await key('i');await wait(()=>uniforms[191]===0);await key('b');
  await wait(()=>!photo&&scout.visible>.95);
  assert.deepEqual(await state(),groundPose);assert.deepEqual(await groundLog(),beforeScout);
  const pinGround=await ev(()=>closestTrail(terrain,scout.p).p);
  await key('e');await wait(()=>!scout&&view.survey&&view.blend>.999&&picked>=0);
  await shot('crane-mark');
  assert.ok(await ev(p=>length3(p,(previewMark||terrain.sites[picked]).p)<.1,pinGround));
  assert.deepEqual(await groundLog(),beforeScout);
  await p.locator('#launchScout').click();await wait(()=>scout?.phase===1&&view.blend<.01);
  await key('z');await wait(()=>!scout&&!view.survey);
  assert.deepEqual(await state(),groundPose);
  await key('z');await wait(()=>scout?.phase===1);await p.reload();await ready(p);
  assert.equal(await ev(()=>scout),null);
  assert.deepEqual(await state(),groundPose);
  pass('independent flight, glide, camera, dual rendering, map marker, return and reload');
  await key('j');await click('.notes','旧缆车站');await click('.page-actions','直接前往');await key('e');
  await wait(()=>bits[32]===16);await key('p');await shot('settings');
  const clock1=await ev(()=>clock);await pause(211);assert.equal(await ev(()=>clock),clock1);
  await click('.option','密');await click('.option','流畅');
  const download=p.waitForEvent('download');await click('.storage','导出游记');
  const saved=await download;const file=await saved.path();
  const data=JSON.parse(fs.readFileSync(file,'utf8'));
  assert.deepEqual(data.chapters[0].walked,walked);
  assert.deepEqual([data.region,data.quality,data.fidelity,data.chapters[0].lit],[0,1.32,0,16]);
  await key('Escape');await world(3);await key('j');await click('.notes','白帆号');
  await click('.page-actions','直接前往');await key('e');await key('p');
  const select=async file=>{
    const event=p.waitForEvent('filechooser');
    await click('.storage','导入游记');await (await event).setFiles(file);
  };
  await select({name:'invalid.json',mimeType:'application/json',buffer:Buffer.from('oops')});
  await wait(()=>document.querySelector('.storage p').textContent.startsWith('无法读取'));
  assert.equal(await ev(()=>region),3);
  await select(file);await click('.storage','确认载入');await wait(()=>!busy&&region===0);
  assert.deepEqual(await ev(()=>[waypoint,chapters[0].lit,chapters[3].lit]),[4,16,0]);
  await key('p');await click('.storage','恢复上次导入前的游记');await click('.storage','确认载入');
  await wait(()=>!busy&&region===3);
  assert.deepEqual(await ev(()=>[waypoint,chapters[0].lit,chapters[3].lit]),[5,16,32]);
  await key('p');await click('.option','均衡');await click('.option','中');await key('Escape');
  pass('pause, journal, file export, invalid input rejection, import and undo');
  await world(0);
  const pausedPose=await state();await p.reload();await ready(p);
  const resumed=await state();assert.equal(pausedPose.length,resumed.length);
  pausedPose.forEach((x,i)=>assert.ok(Math.abs(x-resumed[i])<1e-5,'restored pose'));
  pass('persistent traveler and viewpoint');
  await key('j');await click('.notes','极光观星台');await click('.page-actions','舆图定位');
  await p.locator('#detail').waitFor({state:'visible'});await click('#detail','沿路引导');
  await wait(()=>aim===17&&!view.survey);await key('r');
  for(let i=0;i<4;i++){
    await world(i);await key('r');
    // The fourth entry pier is already one of its two landing stages.
    if(await ev(()=>boarding()>=0)){
      await key('m');await wait(()=>view.survey&&view.blend>.97);
      await p.locator('#other .airline').click();
    }else{
      await key('y');await wait(()=>view.survey&&view.blend>.97&&picked>=0);
    }
    await p.locator('#detail .airline').click();
    await wait(()=>ride?.time>.37&&!view.survey);
    const stop=await ev(()=>ride.to);
    await key('r');await wait(()=>!ride&&boarding()>=0);await key('y');
    await wait(()=>ride?.to>=0);
    const mid=i===2?.442:i===3?.312:.435;
    await ev(t=>{while(ride.time<t*terrain.flight.duration)tick(.01)},mid);
    await key('m');await wait(()=>view.blend>.97);
    const saved=await ev(()=>ride.time);
    await drag(761,432,-91,59);assert.equal(await ev(()=>ride.time),saved,'flight pauses in atlas');
    await key('m');await wait(()=>view.blend<.05);
    await capture('ride-'+i);
    if(i===2){
      await key('b');const held=await ev(()=>ride.time);
      await key('h');await drag(520,294,-319,98);await pause(203);
      assert.equal(await ev(()=>ride.time),held);await key('b');
      await wait(t=>ride.time>t+.13,held);
      pass('moving the airborne camera leaves the carpet on its flight path');
    }
    await key('f');await wait(()=>view.fp>.98);
    const yaw=await ev(()=>view.yaw);await drag(681,412,-132,19);
    assert.notEqual(yaw,await ev(()=>view.yaw));
    await swap(false);await capture('ride-ink-'+i);
    if(!i){
      await p.reload();await ready(p);
      assert.ok(await ev(t=>ride.time>=t&&ride.to===15&&!ride.steer&&view.distance===0&&!realistic,saved));
    }
    await key('f');await swap(true);await key('y');
    assert.equal(await ev(()=>boarding()),stop);
    await key('y');await wait(()=>ride?.time>.1);
    await ev(()=>{const time=terrain.flight.duration-.05;while(ride.time<time)tick(.01)});
    await wait(()=>!ride);
    assert.equal(await ev(()=>otherStop(terrain.flight,boarding())),stop);
    pass('flight, snapshot, cockpit, map hold and return',await ev(()=>terrain.flight.name));
    await key('r');
    await key('m');await wait(()=>view.survey&&view.blend>.99);await shot('atlas-'+i);
    await swap(false);await shot('atlas-ink-'+i);await swap(true);
    await key('m');await wait(()=>view.blend<.002);
    const count=await ev(()=>terrain.sites.length);
    for(let k=0;k<count;k++){
      const q=await ev(id=>{
        visit(id);for(let it=0;it<164;it++)followView(.01);
        return {light:!!terrain.sites[id].action,zone,waypoint,
          valid:!!groundAt(terrain,...hero.p),label:terrain.sites[id].name};
      },k);
      assert.ok(q.valid&&q.zone===k,q.label);
      if(q.light){
        assert.equal(q.waypoint,k);await key('e');
        await wait(id=>has(bits[32],id)&&uniforms[63+4*id]>=0,k);
      }
      if(args.includes('--all-sites'))await shot('site-'+i+'-'+String(k).padStart(2,'0'));
    }
    // The keepsake remains at its historical site when new branches are
    // appended. Exercise its interaction explicitly, independently of order.
    const lampMask=await ev(()=>{
      visit(SEAL);
      if(waypoint!==SEAL||atCourt())throw Error('Cannot reach the keepsake');
      return bits[32];
    });
    await key('e');await wait(()=>has(bits[34],region)&&uniforms[175]>.36);
    await key('e');
    assert.equal(await ev(()=>bits[32]),lampMask);
    assert.ok(await ev(()=>validProfile(snapshot()).chapters[region].seal));
    const c=await ev(()=>({name:names[region],sites:terrain.sites.length,
      trails:terrain.paths.length,visited:bitCount(chapters[region].seen),
      lit:bitCount(chapters[region].lit),complete:bits[33]}));
    report.regions.push(c);
    assert.equal(c.sites,c.visited);assert.equal(c.complete,1);
    await ev(()=>visit(terrain.dial.site));
    await wait(()=>atInstrument());const beforeDial=await state();
    await key('l');assert.equal(await ev(()=>chapters[region].alternate),false);
    await key('e');await wait(()=>instrument?.opacity===1);
    await shot('dial-'+i);
    const oldRings=await ev(()=>chapters[region].rings);
    // Quarter turn with a pointer covers three of the twelve detents.
    await drag(812,384,-129,-129);
    const marks=await ev(()=>chapters[region].rings);
    assert.equal(marks[1],(oldRings[1]+3)%12);
    await swap(false);await shot('dial-ink-'+i);
    assert.deepEqual(await ev(()=>chapters[region].rings),marks);
    if(i===0){
      await p.reload();await ready(p);assert.deepEqual(await ev(()=>chapters[0].rings),marks);
      await key('e');await wait(()=>instrument?.opacity===1);
    }
    await key('1');await key('a');await key('d');await key('3');
    for(let j=0;j<3;j++)await key('Space');
    await wait(()=>instrument?.done);
    await swap(true);
    await wait(()=>uniforms[185]>1.7);await shot('aligned-'+i);
    await p.locator('#glassLight').click();await wait(()=>view.daylight>.83);
    await key('Escape');await wait(()=>instrument===null);
    assert.equal(await ev(()=>bits[32]),lampMask);
    const afterDial=await state();
    beforeDial.forEach((n,k)=>{
      const d=n-afterDial[k],angle=k===4||k===5;
      assert.ok(Math.abs(angle?Math.atan2(Math.sin(d),Math.cos(d)):d)<.0001,'unchanged traveler after glass');
    });
    await key('r');await wait(()=>view.daylight>.997);
    await shot('second-light-'+i);await swap(false);await shot('second-ink-'+i);await swap(true);
    pass('three glass rings, drag, ASCII clue, assist and second light',await ev(()=>terrain.dial.name));
    await ev(()=>visit(terrain.sight.site));
    const pose=await state();
    await key('q');await wait(()=>view.tracking>.988);
    await capture('creature-'+i);
    await swap(false);await capture('creature-ink-'+i);
    await drag(728,379,148,-39);await p.mouse.wheel(0,-85);await pause(226);
    assert.ok(await ev(()=>view.watch.range<view.watch.home));
    await key('q');await swap(true);assert.deepEqual(await state(),pose);
    await key('c');await wait(()=>view.watch?.sky&&view.tracking>.996);
    assert.equal(await ev(()=>view.watch.touring),i===3,'ending unlocked at 40 lights');
    await ev(()=>{view.watch.time=clock-4.36});
    await wait(()=>uniforms[156]>3.98);await capture('sky-'+i);
    await swap(false);await capture('sky-ink-'+i);await swap(true);
    if(i===3){
      await ev(()=>{view.watch.time=clock-8.15});await wait(()=>view.watch.section===1);
      await drag(728,379,78,20);assert.equal(await ev(()=>view.watch.touring),false);
    }
    await key('c');await wait(()=>view.tracking<.005);
    assert.deepEqual(await state(),pose);
    pass('navigation, discoveries, creature and sky photographs',c);
  }
  await p.reload();await ready(p);
  assert.deepEqual(await ev(()=>chapters.map(ch=>bitCount(ch.lit))),[9,10,11,10]);
  assert.ok(await ev(()=>chapters.every(ch=>ch.revealed&&ch.alternate&&ch.rings.every(r=>r===0))));
  for(let i=0;i<4;i++){
    await world(i);
    await wait(()=>bits[33]===1&&terrain.sites.every((s,k)=>!s.action||uniforms[63+4*k]>=0));
  }
  await key('h');assert.equal(await ev(()=>hidden),true);await key('h');await key('j');
  await shot('complete-journal');
  assert.equal(await ev(()=>bits[34]),15);
  assert.equal(await p.locator('.stamps .owned').count(),4);
  await p.locator('.stamps button').nth(1).click();
  assert.ok(await p.locator('.notes .chosen').innerText().then(s=>s.includes('菌丝摇篮')));
  await p.locator('.stamps button').nth(3).click();
  await shot('souvenirs');
  pass('all four wearable keepsakes, independent light counts, journal and reload');
  await click('.catalog','四境同辉');await wait(()=>view.watch?.touring);
  await ev(()=>{view.watch.time=clock-32.5});
  await wait(()=>view.watch.section===4&&!view.watch.touring);
  await key('Escape');assert.equal(await ev(()=>view.watch),null);await key('j');
  pass('replay, manual interruption and return from the complete four-region epilogue');
  for(const [width,height] of [[1920,1080],[1024,640],[812,575],[390,844]]){
    await p.setViewportSize({width,height});
    await pause(100);
    assert.ok(await ev(()=>document.querySelector('#panel').scrollWidth<=innerWidth+1));
  }
  await p.close();
  pass('all four progress masks after reopening and responsive journal widths');
}

// Find an actual empty patch of terrain inside the viewport, not just the
// midpoint of a trail. Send a pointer event through all HUD hit targets.
function freeGround(){
  let best=null,d=Infinity;
  const step=innerWidth>530?12:5;
  for(let y=145;y<innerHeight-68;y+=step)for(let x=95;x<innerWidth-91;x+=step){
    if(document.elementFromPoint(x,y)!==canvas)continue;
    const mark=pickField(x,y,uniforms)?.mark;
    if(!mark||!groundAt(terrain,...mark.p)?.item.field)continue;
    const dist=length3(hero.p,mark.p);
    if(dist>=d||dist<3.45||findRoad(x,y,uniforms,touching?13:6))continue;
    best=[x,y,mark.p];d=dist;
  }
  return best;
}
// Exercise actual doorways by walking through them, then operate the
// bench in both renderers. An instant visit alone cannot verify clearance.
async function workshops(touch=false){
  const p=await launchPage(touch?{viewport:{width:390,height:844},hasTouch:true,isMobile:true}:undefined);
  p.setDefaultTimeout(23000);
  const wait=(f,a)=>p.waitForFunction(f,a),ev=(fn,a)=>p.evaluate(fn,a);
  const key=k=>p.keyboard.press(k),pause=t=>p.waitForTimeout(t);
  const shot=async label=>{
    await pause(167);
    await p.screenshot({path:path.join(folder,(touch?'touch-room-':'room-')+label+'.jpg'),quality:91});
  };
  const session=touch?await p.context().newCDPSession(p):null;
  const fire=(type,touchPoints=[])=>session.send('Input.dispatchTouchEvent',{type,touchPoints});
  const clear=async()=>{
    const errors=await ev(()=>Array.from(document.querySelectorAll('#workbench button')).flatMap(b=>{
      const r=b.getBoundingClientRect(),x=(r.left+r.right)*.5,y=(r.top+r.bottom)*.5;
      if(!r.width||!r.height)return [];
      return r.left>=-1&&r.top>=-1&&r.right<=innerWidth+1&&r.bottom<=innerHeight+1&&
        b.contains(document.elementFromPoint(x,y))?[]:[b.id||b.textContent];
    }));
    assert.deepEqual(errors,[],'overlapped workshop controls');
  };
  if(!touch){
    await key('n');await wait(()=>soundscape.ready===Object.keys(recordings).length&&!soundscape.silent);
  }
  const details=[];
  for(let i=0;i<4;i++){
    await ev(async i=>{await change(i,false,true,'field')},i);
    await wait(i=>!busy&&terrain.open&&region===i&&terrain.shelter,i);
    const info=await ev(()=>{
      const w=terrain,r=w.shelter,n=w.sites[r.id];
      const e=w.paths.find(e=>e.b===r.id);
      const edge=p=>shelterEdge(r,p[0],p[2]);
      const a=e.line.find(pt=>edge(pt)<2.17);
      const b=e.line.find(pt=>edge(pt)<-1.71);
      if(!a||!b||edge(a)<.7)throw Error('invalid starting reference outside '+n.name);
      putTraveler(a,atan2(b[0]-a[0],a[2]-b[2]),.071,5.67);
      return {name:n.name,from:w.sites[e.a].name,id:r.id,origin:hero.p.slice(),label:deskName()};
    });
    if(!touch){
      await wait(()=>Math.abs(uniforms[20]-hero.p[0])<.02);
      await shot(i+'-door');
      await p.keyboard.down('w');
      try{await wait(()=>atWorkshop()&&shelterEdge(terrain.shelter,hero.p[0],hero.p[2])< -1.57)}
      finally{await p.keyboard.up('w')}
      const moved=await ev(from=>flat(hero.p,from),info.origin);
      assert.ok(moved>2,'door crossed');
      await shot(i+'-walk');
      await p.keyboard.down('s');
      try{await wait(()=>shelterEdge(terrain.shelter,hero.p[0],hero.p[2])>.76)}
      finally{await p.keyboard.up('s')}
      assert.ok(await ev(()=>!atWorkshop()));
      await ev(()=>{startWalk(terrain.shelter.id)});
      await wait(()=>!autoWalk&&atWorkshop());
      assert.ok(await ev(()=>flat(terrain.sites[waypoint].p,hero.p)<.43),'guided approach to desk');
    }
    await ev(()=>{visit(terrain.shelter.id);for(let j=0;j<145;j++)followView(.01)});
    await wait(()=>atWorkshop()&&groundAt(terrain,...hero.p));
    const start=await ev(()=>[...hero.p,view.yaw,view.pitch,view.distance]);
    if(touch){
      await p.setViewportSize([{width:320,height:640},{width:390,height:844},{width:844,height:390},{width:390,height:844}][i]);
      await p.locator('#touchAction').tap();
    }else{
      await shot(i+'-arrival');
      await key('f');await wait(()=>view.fp>.99);
      await key('f');await wait(()=>view.fp<.01);
      await key('e');
    }
    await wait(()=>desk?.opacity===1&&uniforms[165]>.99&&!$('#workbench').hidden);
    await clear();await shot(i+'-desk');
    if(touch){
      const b=await p.locator('#deskHold').boundingBox();
      const t={x:b.x+b.width*.5,y:b.y+b.height*.5,id:11};
      await fire('touchStart',[t]);
      try{await wait(()=>desk?.value>.15)}
      finally{await fire('touchEnd')}
      await pause(267);
      const stopped=await ev(()=>desk.value);
      await pause(197);assert.equal(await ev(()=>desk.value),stopped);
      assert.ok(stopped<1,'lifting finger pauses progress');
      await p.locator('#deskMode').tap();await wait(()=>realMix===0);
      await shot(i+'-ascii');
      await fire('touchStart',[t]);
      try{await wait(()=>desk?.finished!=null)}
      finally{await fire('touchEnd')}
    }else{
      await key('Escape');await wait(()=>!desk);
      assert.ok(await ev(()=>!travelLog().letter));
      await key('e');await wait(()=>desk?.opacity===1);
      // Four different gestures on the rendered objects.
      const send=async(x,y)=>p.mouse.move(x,y,{steps:6});
      await p.mouse.move(i===3?846:680,i===0?245:373);await p.mouse.down();
      if(i===0)await send(680,506);
      if(i===1)await send(390,379);
      if(i===2){
        await send(952,380);await send(1220,382);
        assert.equal(await ev(()=>desk.goal),.25,'one swipe weaves a single row');
        for(const x of [623,949,627])await send(x,380);
      }
      if(i===3)for(let n=1;n<=15;n++)await send(683+163*Math.cos(n*.47),384+163*Math.sin(n*.47));
      await p.mouse.up();await wait(()=>desk?.finished!=null);
    }
    await pause(733);
    assert.ok(await ev(()=>!$('#letter').hidden&&desk?.finished!=null),'pointer release cannot replay the finished desk');
    await clear();await shot(i+'-letter');
    assert.ok(await ev(()=>travelLog().letter&&!travelLog().lit&&storageOK&&
      validProfile(snapshot()).chapters[region].field.letter&&$('#letterLine').textContent===letters[region].line));
    if(touch){
      await p.locator('#deskMode').tap();await wait(()=>realMix===1);
      await p.locator('#letter [data-desk="e"]').tap();
    }else{
      await key('r');await wait(()=>desk?.value===0);
      await key('t');await wait(()=>realMix===0);
      await key('Enter');await wait(()=>desk?.value>=.25);
      await shot(i+'-ascii');await wait(()=>desk.finished!=null);
      await key('t');await wait(()=>realMix===1);await key('e');
    }
    await wait(()=>!desk);
    const after=await ev(()=>[...hero.p,view.yaw,view.pitch,view.distance]);
    assert.deepEqual(after.slice(0,3),start.slice(0,3),'no room teleport');
    if(!touch){
      await key('q');await wait(()=>book==='journal'&&!!$('.readLetter'));
      await p.locator('.readLetter').click();
      await wait(()=>$('.proof .letterText')?.textContent===letters[region].line);
      await shot(i+'-album');
      await p.locator('.printActions .watch').click();
      await wait(()=>desk?.opacity===1);await key('Escape');await wait(()=>!desk);
    }
    details.push({...info,distanceMoved:await ev(()=>flat(hero.p,terrain.sites[waypoint].p))});
    pass(touch?'touch hold, lift, ASCII, letter and return':'doorway, autowalk, gesture, camera, ASCII and letter',info.name);
  }
  await p.reload();await ready(p);
  assert.ok(await ev(()=>terrain.open&&region===3&&atWorkshop()&&chapters.every(ch=>ch.field.letter)));
  if(touch)report.touchWorkshops=details;
  else report.workshops=details;
  await p.close();
}


// Run with the real input handlers and renderer. Fast-forwarding here
// uses tick(), including every route check and physical ground contact.
async function trailmates(touch=false){
  const p=await launchPage(touch?{viewport:{width:390,height:830},hasTouch:true,isMobile:true}:{});
  const ev=f=>p.evaluate(f);
  const wait=f=>p.waitForFunction(f,null,{timeout:17000});
  const key=k=>p.keyboard.press(k);
  const nav=(k,button)=>touch?p.locator(button).tap():key(k);
  const input=name=>touch?p.locator(name).tap():p.locator(name).click();
  const shot=async label=>{
    await p.waitForTimeout(170);
    await p.screenshot({path:path.join(folder,(touch?'thumb-':'')+'guide-'+label+'.jpg'),quality:91});
  };
  const records=[];
  for(let i=0;i<4;i++){
    if(touch){
      const [width,height]=[[320,690],[390,844],[844,390],[375,730]][i];
      await p.setViewportSize({width,height});
    }
    await p.evaluate(async i=>{
      await change(i,false,false,'field');
      if(document.querySelector('#ui').classList.contains('off'))reveal();
    },i);
    await wait(()=>!busy&&terrain.open&&view.mate&&uniforms[203]===1&&uniforms[mateStart+18]>.93);
    if(touch)await ev(()=>enableTouch());
    await wait(()=>!$('#guideMate').hidden&&!$('#seeMate').hidden);
    assert(await ev(()=>['#seeMate','#guideMate','#viewRelic','#leaveVault'].every(s=>{
      const el=$(s),r=el.getBoundingClientRect();
      return r.left>=0&&r.right<=innerWidth+.1&&el.contains(document.elementFromPoint(r.x+r.width*.5,r.y+r.height*.5));
    })),'Unreachable field tool');
    if(!touch&&!i){
      await key('n');await wait(()=>soundscape.ready===Object.keys(recordings).length&&!soundscape.silent);
    }
    await nav('y','#seeMate');
    await wait(()=>view.watch?.mate&&view.tracking>.998&&uniforms[59]>.993);
    const before=await ev(()=>[...hero.p,view.rot,view.zoom]);
    if(!touch){
      await p.mouse.move(612,356);await p.mouse.down();
      await p.mouse.move(851,403,{steps:6});await p.mouse.up();await p.mouse.wheel(0,-146);
      await p.waitForFunction(v=>Math.abs(angle(view.rot-v[3]))>.08&&view.zoom<v[4]-.033,before);
      await key('y');await wait(()=>!view.watch&&view.tracking<.005);
      await key('y');await wait(()=>view.watch?.mate&&view.tracking>.998);
    }
    await shot(i+'-portrait');
    await nav('t','#style');await wait(()=>!realistic&&realMix<.001);
    await shot(i+'-ascii');
    if(!touch){
      await key('b');await wait(()=>photo?.hide&&uniforms[164]===1&&uniforms[3]===Math.fround(clock));
      const frozen=await ev(()=>Array.from(uniforms.slice(mateStart,mateStart+24)));
      await p.waitForTimeout(184);
      assert.deepEqual(await ev(()=>Array.from(uniforms.slice(mateStart,mateStart+24))),frozen);
      const [file]=await Promise.all([p.waitForEvent('download'),key('x')]);
      assert.match(file.suggestedFilename(),/ASCII.*png/);
      await key('Escape');await wait(()=>!photo&&view.watch?.mate);
    }
    await nav('t','#style');await wait(()=>realistic&&realMix>.999);
    await nav('y','#seeMate');await wait(()=>!view.watch&&view.tracking<.003);
    await nav('c','#guideMate');
    await wait(()=>view.mate.mode==='trace'&&view.mate.goal);
    await ev(()=>{for(let k=0;k<222;k++)tick(.016)});
    await wait(()=>view.mate.wait&&uniforms[mateStart+23]>.89);
    assert.deepEqual(await ev(()=>hero.p),before.slice(0,3));
    await shot(i+'-waiting');
    await nav('g','#touchGo');await wait(()=>view.mate.cruise&&(autoWalk||travelLog().found>0));
    await ev(()=>{for(let k=0;k<860&&travelLog().found===0;k++)tick(.016);save()});
    assert.equal(await ev(()=>travelLog().found),1);
    if(!touch){
      await p.reload();await ready(p);
      assert(await ev(()=>terrain.open&&travelLog().found===1&&view.mate.mode==='trace'&&!autoWalk&&!view.mate.cruise));
      await key('m');await wait(()=>view.blend>.941);
      const point=await ev(()=>view.mate.p.slice());
      await ev(()=>{for(let n=0;n<125;n++)tick(.016)});
      assert.deepEqual(await ev(()=>view.mate.p),point);
      await key('m');await wait(()=>view.blend<.007);
    }
    await nav('q','#viewRelic');await wait(()=>book==='journal'&&$('#panel .readTale'));
    await input('.readTale');
    await wait(()=>$('#panel .companionActions')?.children.length===2);
    await shot(i+'-entry');
    if(touch)await ev(()=>{view.mate.cruise=false;autoWalk=false});
    await input('.companionActions button:last-child');
    await wait(()=>!book&&view.mate.cruise);
    await ev(()=>{for(let k=0;k<3160&&travelLog().found<3;k++)tick(.016);save()});
    await wait(()=>travelLog().found===3&&!view.mate.mode&&aim===-1&&!autoWalk);
    const result=await ev(()=>({name:rambles[region].name,count:travelLog().found,profile:validProfile(snapshot(),true).chapters[region].field.found}));
    assert.equal(result.count,result.profile);
    await nav('q','#viewRelic');await wait(()=>book==='journal');
    await input('.readTale');
    assert(await ev(()=>$('.proof .letterText').textContent===rambles[region].memory));
    await shot(i+'-memory');
    await key('Escape');await wait(()=>!book);
    if(!touch){
      await ev(()=>{const s=terrain.sites[0];followMark(fieldPin(terrain,s.p[0],s.p[2]))});
      await key('c');await wait(()=>view.mate.mode==='pin'&&flat(view.mate.goal,trailMark.p)<.001);
      await key('g');await wait(()=>autoWalk);
      await ev(()=>{for(let k=0;k<4200&&autoWalk;k++)tick(.018)});
      await wait(()=>!autoWalk&&!view.mate.mode&&flat(hero.p,terrain.sites[0].p)<.06);
    }
    records.push(result);pass((touch?'touch ':'')+'guide, orbit, ASCII, follow, album and story',result.name);
  }
  assert(await ev(()=>chapters.every(c=>c.field.found===3)));
  report[touch?'touchGuides':'guides']=records;
  await p.close();
}

async function fields(){
  let p=await launchPage();
  p.setDefaultTimeout(19000);
  const ev=(fn,arg)=>p.evaluate(fn,arg),key=k=>p.keyboard.press(k),pause=ms=>p.waitForTimeout(ms);
  const wait=(fn,arg)=>p.waitForFunction(fn,arg);
  const click=(sel,text)=>p.locator(sel).getByText(text,{exact:true}).click();
  const shot=async name=>{
    await pause(180);
    await p.screenshot({path:path.join(folder,'field-'+name+'.jpg'),quality:89});
  };
  const launch=await ev(()=>snapshot());
  const snaps=[];
  let replaced;
  for(let i=0;i<4;i++){
    await key(String(i+1));await wait(i=>!busy&&region===i&&!areaOf(),i);
    const source=await ev(()=>{visit(terrain.fieldGate);return [terrain.field.name,terrain.sites[waypoint].name,hero.p.slice()]});
    assert.ok(await ev(()=>atDoor()&&!terrain.sites[waypoint].action),'open field has a distinct entrance');
    await key('e');await wait(()=>!busy&&terrain.open&&atDoor()&&uniforms[203]===1);
    const id=await ev(()=>terrain.name);
    assert.equal(id,source[0]);
    await shot(i+'-entry');
    await p.keyboard.down('w');await pause(570);await p.keyboard.up('w');
    assert.ok(await ev(()=>flat(hero.p,terrain.sites[0].p)>.5),'manual walk from '+id);
    await key('f');await wait(()=>view.fp>.9);
    await shot(i+'-first-person');
    await key('f');await wait(()=>view.fp<.05);
    await key('m');await wait(()=>view.blend>.998&&uniforms[29]>.995&&!$('#trailTools').hidden);
    await shot(i+'-atlas');
    assert.ok(await ev(()=>{
      const {mask}=terrain.nav;
      for(let u=0;u<mask.length;u+=13){
        if(!mask[u])continue;
        const p=projectToMap(cellPoint(terrain,u),uniforms);
        if(!p||p[0]<0||p[1]<0||p[0]>innerWidth||p[1]>innerHeight)return false;
      }
      return true;
    }),'atlas covers walkable field');
    const yaw=await ev(()=>view.azimuth);
    await p.mouse.move(636,326);await p.mouse.down();await p.mouse.move(755,359,{steps:9});await p.mouse.up();
    assert.ok(await ev(yaw=>abs(view.azimuth-yaw)>.14,yaw));
    await key('r');await pause(760);
    const point=await ev(freeGround);
    assert.ok(point,'find free ground in '+id);
    await p.mouse.click(point[0],point[1]);
    await wait(()=>picked===MARK&&previewMark?.field);
    assert.ok(await ev(mark=>length3(previewMark.p,mark)<.32,point[2]));
    await click('#detail','沿路引导');
    await wait(()=>aim===MARK&&!view.survey&&trailMark.field&&view.blend<.04);
    await ev(()=>save());
    if(i===0){
      await p.reload();await ready(p);
      assert.ok(await ev(()=>terrain.open&&aim===MARK&&trailMark.field),'saved free ground pin');
    }
    await key('g');
    await wait(()=>!autoWalk&&aim===-1);
    assert.ok(await ev(mark=>length3(hero.p,mark)<.55,point[2]),id+' unmarked ground arrival');
    const landing=await ev(()=>hero.p.slice());
    await key('o');await wait(()=>!busy&&!areaOf());
    assert.ok(await ev(pos=>length3(pos,hero.p)<.025,source[2]));
    await key('m');await wait(()=>view.blend>.994&&!$('#other .expanse').hidden);
    await p.locator('#other .expanse').click();
    await wait(()=>picked===terrain.fieldGate&&!$('#detail').hidden);
    await p.locator('#detail .passage').click();
    await wait(()=>!busy&&terrain.open&&!view.survey);
    assert.ok(await ev(pos=>length3(pos,hero.p)<.022,landing));
    await key('l');await wait(()=>uniforms[187]<.055);
    await shot(i+'-alternate');
    await key('l');await wait(()=>uniforms[187]>.951);
    await key('z');await wait(()=>!!scout);
    await p.keyboard.down('Space');await pause(330);await p.keyboard.up('Space');
    await key('z');await wait(()=>!scout);
    pass('free movement, orbit, field pin, layer return, daylight and scouting',id);
    const count=await ev(()=>terrain.sites.length);
    for(let k=0;k<count;k++){
      const state=await ev(k=>{
        visit(k);for(let n=0;n<175;n++)followView(.01);
        const site=terrain.sites[k];
        return {label:site.name,valid:zone===k&&!!groundAt(terrain,...hero.p),target:site.subject?.name};
      },k);
      assert.ok(state.valid,state.label);
      if(args.includes('--all-sites'))await shot(i+'-site-'+String(k).padStart(2,'0'));
      if(!state.target)continue;
      await key('e');await wait(()=>!!photo?.subject);
      if(snaps.length===0){
        await ev(()=>{photoLook(2.51,0);syncAssignment()});
        assert.ok(await ev(()=>$('#savePrint').disabled&&!!inspectPicture().tip));
        await key('Enter');await pause(110);
        assert.ok(await ev(()=>!!photo&&!travelLog().lit),'turned away does not count');
        await key('b');await wait(()=>!photo);await key('e');await wait(()=>!!photo?.subject);
      }
      if(snaps.length%2)await key('t');
      if(snaps.length===2||snaps.length===7)for(let n=0;n<4;n++)await key('c');
      await key('Space');await wait(()=>!$('#savePrint').disabled&&realMix===Number(realistic));
      assert.ok(await ev(()=>!inspectPicture().tip));
      await shot(i+'-compose-'+k);
      if(snaps.length%3===0)await p.locator('#savePrint').click();
      else await key('Enter');
      await wait(k=>!photo&&!!prints[region][k]&&has(travelLog().lit,k),k);
      const info=await ev(async k=>{
        const entry=prints[region][k];
        const img=new Image();
        img.src=entry.src;await img.decode();
        const c=document.createElement('canvas');c.width=48;c.height=36;
        const ctx=c.getContext('2d');ctx.drawImage(img,0,0,48,36);
        const pixels=ctx.getImageData(0,0,48,36).data;
        const brightness=Array.from({length:48*36},(_,j)=>pixels[4*j]+pixels[4*j+1]+pixels[4*j+2]);
        if(max(...brightness)-min(...brightness)<85)throw Error('blank photograph');
        return {id:k,area:terrain.name,title:terrain.sites[k].subject.name,length:entry.src.length,
          width:img.naturalWidth,height:img.naturalHeight,real:entry.real,ok:checkPrint(entry)&&storageOK};
      },k);
      assert.ok(info.ok,JSON.stringify(info));
      if(snaps.length===2||snaps.length===7)assert.ok(info.height>info.width);
      snaps.push(info);
      if(snaps.length===1){
        const old=await ev(k=>prints[region][k].src,k);
        await key('e');await key('Space');await key('Enter');
        await wait(()=>!!photo?.confirmUntil);
        await key('b');await wait(()=>!photo);
        assert.ok(await ev(old=>prints[region][1].src===old,old),'cancel retake preserves original');
        await key('e');await key('Space');await key('t');
        await key('Enter');await wait(()=>!!photo?.confirmUntil);
        await key('Enter');await wait(()=>!photo);
        assert.ok(await ev(old=>prints[region][1].src!==old&&!prints[region][1].real,old));
        replaced=true;
      }
      if(await ev(()=>!realistic)){await key('t');await wait(()=>realMix===1)}
    }
    await key('q');await wait(()=>book==='journal'&&$('#panel').dataset.page==='album');
    assert.equal(await ev(()=>$('.contact').querySelectorAll('img').length),3);
    await p.locator('.contact button').first().click();
    await shot(i+'-album');
    await p.locator('.proof .enlarge').click();
    await wait(()=>!!$('dialog[open]'));
    await key('Escape');await wait(()=>!$('dialog[open]'));
    assert.ok(await ev(()=>book==='journal'&&storageOK));
    const promise=p.waitForEvent('download');
    await click('.proof','保存照片');
    const print=await promise;
    assert.match(print.suggestedFilename(),/\.webp$/);
    assert.ok(fs.statSync(await print.path()).size>1000);
    await key('Escape');await wait(()=>!book);
    const field=await ev(()=>({name:terrain.name,sites:terrain.sites.length,visited:bitCount(travelLog().seen),
      trails:terrain.paths.length,recorded:bitCount(travelLog().lit),available:terrain.nav.mask.reduce((n,v)=>n+v,0)*.25}));
    assert.equal(field.visited,count);assert.equal(field.recorded,3);
    report.regions.push(field);pass('open field and photo album',field);
    if(i!==3){
      await ev(()=>visit(0));await key('e');await wait(()=>!busy&&!areaOf());
    }
  }
  assert.equal(snaps.length,12);assert.ok(replaced);report.fieldPhotos=snaps;
  await key('p');await wait(()=>book==='settings');
  const exportEvent=p.waitForEvent('download');
  await click('.file-tools','导出游记');
  const dump=await exportEvent,file=await dump.path();
  const profile=JSON.parse(fs.readFileSync(file,'utf8'));
  assert.ok(profile.open&&!profile.inside);
  assert.equal(profile.photos.reduce((n,page)=>n+Object.keys(page).length,0),12);
  await p.reload();await ready(p);
  assert.ok(await ev(photos=>terrain.open&&JSON.stringify(prints)===JSON.stringify(photos),profile.photos));
  assert.ok(await ev(()=>{
    const reject=src=>{const sample=snapshot();sample.photos[0][1]={src,real:true,night:false};
      try{validProfile(sample);return false}catch{return true}};
    return reject('https://invalid.local/picture')&&reject('data:image/svg+xml;base64,Zm9v')&&reject('data:image/webp;base64,'+'a'.repeat(100000));
  }));
  assert.ok(await ev(before=>{
    delete before.photos;delete before.open;
    for(const c of before.chapters)delete c.field;
    const result=validProfile(before);
    return result.chapters.every(c=>c.field.lit===0)&&!result.open;
  },launch),'old profile remains readable');
  // A reload fires the save-on-pagehide handler. Use a second, clean
  // browser context for a real transfer to a profile with no prior steps.
  const transfer=fs.readFileSync(file);
  await p.close();p=await launchPage();
  assert.ok(await ev(()=>!terrain.open&&!Object.keys(prints[3]).length));
  await key('p');await wait(()=>book==='settings');
  const pick=p.waitForEvent('filechooser');
  await click('.file-tools','导入游记');
  await (await pick).setFiles({name:'行灯记.json',mimeType:'application/json',buffer:transfer});
  await click('#panel','确认载入');await wait(()=>terrain.open&&!busy&&!book&&region===3);
  assert.ok(await ev(photos=>storageOK&&JSON.stringify(prints)===JSON.stringify(photos),profile.photos));
  assert.ok(await ev(()=>!!backupProfile()&&!backupProfile().open));
  const fileSize=transfer.length;await p.close();
  pass('12 decoded images, retake/cancel, download, old and current profiles, reload and file import',fileSize);
}

// Sample the actual overhead texture built by catchWater in the shipping
// renderer. A roof must have continuous overhead coverage above the room,
// and clear sky beyond the door. Use the same projection as falling drops.
async function inspectCeiling(){
  const h=terrain.shelter;
  const samples=[h.bench,h.center,terrain.sites[h.id].p,terrain.sites[0].p];
  for(let y=-2;y<=2;y++)for(let x=-2;x<=2;x++){
    samples.push([h.center[0]+x*.65,h.center[1],h.center[2]+y*.65]);
  }
  const code=shader+'\n@group(0) @binding(27) var<storage,read_write> probe:array<vec4f>;\n'+
   '@compute @workgroup_size(1) fn heightProbe(@builtin(global_invocation_id) i:vec3u){'+
   'probe[i.x].w=rainfallLimit(probe[i.x].xz)-probe[i.x].y;}';
  const program=device.createComputePipeline({layout:'auto',compute:{
    module:device.createShaderModule({code}),entryPoint:'heightProbe'}});
  const data=new Float32Array(samples.flatMap(p=>[...p,0]));
  const size=data.byteLength;
  const input=device.createBuffer({size,usage:GPUBufferUsage.STORAGE|GPUBufferUsage.COPY_SRC|GPUBufferUsage.COPY_DST});
  const read=device.createBuffer({size,usage:GPUBufferUsage.COPY_DST|GPUBufferUsage.MAP_READ});
  try{
    device.queue.writeBuffer(input,0,data);
    const bind=device.createBindGroup({layout:program.getBindGroupLayout(0),entries:[
      {binding:26,resource:shelterMap.texture.createView()},{binding:27,resource:{buffer:input}}]});
    const encoder=device.createCommandEncoder(),pass=encoder.beginComputePass();
    pass.setPipeline(program);pass.setBindGroup(0,bind);pass.dispatchWorkgroups(samples.length);pass.end();
    encoder.copyBufferToBuffer(input,0,read,0,size);
    device.queue.submit([encoder.finish()]);await read.mapAsync(GPUMapMode.READ);
    const result=new Float32Array(read.getMappedRange());
    const gaps=samples.map((_,i)=>result[i*4+3]);
    read.unmap();
    return {bench:gaps[0],center:gaps[1],player:gaps[2],entrance:gaps[3],minimum:Math.min(...gaps.slice(4))};
  }finally{read.destroy();input.destroy()}
}
async function weatherChecks(){
  const p=await launchPage();
  const key=k=>p.keyboard.press(k),ev=(fn,arg)=>p.evaluate(fn,arg);
  const wait=(fn,arg)=>p.waitForFunction(fn,arg);
  const image=async name=>{
    await ev(async()=>{until=0;await new Promise(requestAnimationFrame);await device.queue.onSubmittedWorkDone()});
    await p.screenshot({path:path.join(folder,'weather-'+name+'.jpg'),quality:91});
  };
  report.weather=[];
  await key('n');await wait(()=>soundscape.enabled&&soundscape.ready===Object.keys(recordings).length);
  for(let i=0;i<4;i++){
    await ev(async n=>{await change(n,false,true,'field')},i);
    await wait(n=>!busy&&terrain.open&&region===n,i);
    assert.equal(await ev(()=>weatherMode()),0);
    await key('5');
    await wait(()=>weatherMode()===1&&model.canopy&&uniforms.at(-4)>.89);
    const scene=await ev(()=>[terrain.name,frontNames[region]]);
    await ev(()=>visit([11,14,0,1][region]));await p.waitForTimeout(695);
    await image(i+'-trail');
    const gaps=await ev(inspectCeiling);
    for(const k of ['center','player','minimum'])assert.ok(gaps[k]>2.1,'roof gap '+i+' '+JSON.stringify(gaps));
    assert.ok(gaps.bench>1.16,'bench covered');
    await key('t');await wait(()=>realMix===0);await image(i+'-ink');
    await key('t');await wait(()=>realMix===1);
    await ev(()=>visit(terrain.shelter.id));await p.waitForTimeout(730);await image(i+'-inside');
    // The previous camera may still be in flight when a command is
    // acknowledged. Freeze comparisons start at the first exposed frame.
    await key('b');await wait(()=>photo&&uniforms[164]===1&&view.weather?.at===clock&&hero.mantle?.last===clock);
    const pose=()=>ev(()=>[clock,view.weather.force,...uniforms.slice(216)]);
    const snap=await pose();await p.waitForTimeout(320);assert.deepEqual(await pose(),snap,'weather frozen for exposure');
    await key('b');await wait(()=>!photo);
    await key('m');await wait(()=>view.blend>.94&&uniforms.at(-4)===0);
    await key('m');await wait(()=>view.blend<.01&&uniforms.at(-4)>.91);
    await key('5');await wait(()=>weatherMode()===2&&uniforms.at(-4)<.09);
    await key('5');await wait(()=>weatherMode()===0);
    await key('5');await wait(()=>weatherMode()===1);
    await ev(async n=>{await change(n,false,true,true)},i);
    await wait(()=>!busy&&terrain.inside&&uniforms.at(-4)===0&&uniforms.at(-3)===0);
    await ev(async n=>{await change(n,false,true,false)},i);
    await wait(()=>!busy&&!areaOf()&&uniforms.at(-4)>.99);
    await image(i+'-ridge');
    report.weather.push({scene,gaps});
    pass('weather, ceiling, ASCII, frozen photo, atlas, covered interior and return',scene.join(' '));
  }
  await key('p');await wait(()=>book==='settings');
  const choose=button=>p.locator('.option').getByText(button,{exact:true}).click();
  await choose('晴朗');await wait(()=>weatherMode()===2);await key('Escape');
  await p.reload();await ready(p);
  assert.deepEqual(await ev(()=>chapters.map(c=>c.weather)),[1,1,1,2]);
  assert.equal(await ev(()=>uniforms.at(-4)),0);
  await p.close();
  pass('local weather choices survive a reload without leaking between regions');
}

async function chambers(){
  const p=await launchPage();
  const key=k=>p.keyboard.press(k),wait=(fn,arg)=>p.waitForFunction(fn,arg);
  const ev=(fn,arg)=>p.evaluate(fn,arg);
  const shot=async name=>{
    await ev(async()=>{
      for(let k=0;k<3;k++){
        await new Promise(requestAnimationFrame);await device.queue.onSubmittedWorkDone();
      }
    });
    await p.screenshot({path:path.join(folder,'hall-'+name+'.png'),animations:'disabled'});
  };
  report.interiors=[];
  for(let i=0;i<4;i++){
    if(i){await key(String(i+1));await wait(index=>!busy&&!terrain.inside&&region===index,i)}
    const host=await ev(()=>terrain.sites[terrain.portal].name);
    await key('m');await wait(()=>view.blend>.997);
    await p.locator('#other .passage').click();
    assert.equal(await p.locator('#detail strong').textContent(),host);
    await p.locator('#detail button').getByText('直接前往',{exact:true}).click();
    await wait(()=>atDoor()&&view.blend<.004);
    const state=()=>ev(()=>[region,...hero.p,view.yaw,view.pitch,view.distance,chapters[region].lit,
                           chapters[region].seen,JSON.stringify(chapters[region].walked)]);
    const before=await state();
    await key('e');await wait(()=>!busy&&terrain.inside&&uniforms[196]===1);
    await ev(()=>{until=0;for(let k=0;k<120;k++)tick(.01)});
    await shot(i+'-start');
    await key('t');await wait(()=>realMix===0);
    await shot(i+'-glyphs');await key('t');await wait(()=>realMix===1);
    await key('f');await wait(()=>view.fp>.99);await shot(i+'-eye');await key('f');
    const checkpoint=await ev(()=>[...hero.p,view.yaw,view.pitch,view.distance,travelLog().seen,travelLog().lit]);
    await key('q');await wait(()=>view.watch?.relic&&view.tracking>.99);
    const relicName=await ev(()=>view.watch.name);
    assert.equal(await p.locator('#here').textContent(),relicName);
    const angle=await ev(()=>view.watch.yaw);
    await p.mouse.move(428,325);await p.mouse.down();await p.mouse.move(534,349,{steps:5});await p.mouse.up();
    await wait(start=>!view.watch.touring&&Math.abs(view.watch.yaw-start)>.08,angle);
    await p.mouse.wheel(0,-198);await wait(()=>view.watch.range<view.watch.home);
    await key('b');await wait(()=>!!photo);
    assert.ok((await p.locator('#sceneLabel').textContent()).includes(relicName));
    await key('b');await wait(()=>!photo);
    await key('q');await wait(()=>!view.watch&&view.tracking<.005);
    assert.deepEqual(await ev(()=>[...hero.p,view.yaw,view.pitch,view.distance,travelLog().seen,travelLog().lit]),checkpoint);
    await key('m');await wait(()=>view.blend>.995);await shot(i+'-map');
    const frame=()=>ev(()=>[view.azimuth,view.elevation,view.range,...view.pan]);
    const allLevels=await frame();
    for(let n=1;n<=3;n++){
      await key('i');await wait(k=>view.layer===k&&uniforms[199]===1&&
        Math.abs(uniforms[200]-([-220,...terrain.cuts][k-1]-.46))<.01,n);
      const shown=await ev(()=>terrain.sites.every((s,id)=>onLayer(s.p)||labels[id].hidden));
      assert.ok(shown,'hidden gallery does not leave a clickable label');
      assert.deepEqual(await frame(),allLevels,'floor change must not move the camera');
      await wait(()=>labels[terrain.sites.length].textContent==='你 · '+levelNames[layerAt(hero.p)]&&
        labels[terrain.sites.length].classList.contains('below')===!onLayer(hero.p));
      const hit=await ev(openPoint);
      assert.ok(hit,'visible centerline on floor '+n+' in chamber '+i);
      const [x,y]=hit;
      await p.mouse.click(x,y);await wait(()=>picked===MARK);
      assert.equal(await ev(()=>layerAt(previewMark.p)),n);
      if(n===1)await shot(i+'-lower');
      await key('Escape');await wait(()=>picked===-1);
    }
    await p.locator('#levels button').first().click();await wait(()=>view.layer===0);
    await key('m');await wait(()=>view.blend<.01);
    await key('u');await wait(()=>previewMark&&view.blend>.98);
    await p.locator('#detail').getByText('沿路漫游',{exact:true}).click();
    await wait(()=>autoWalk&&travelled>1);
    await ev(()=>{for(let k=0;autoWalk&&k<6200;k++)tick(.01)});
    assert.ok(await ev(()=>!autoWalk&&Object.keys(travelLog().walked).length>0));
    await key('r');await wait(()=>!busy&&terrain.inside&&atDoor()&&zone===0);
    await key('z');await wait(()=>scout?.phase===1);await key('z');await wait(()=>!scout);
    const count=await ev(()=>terrain.sites.length);
    for(let id=0;id<count;id++){
      const action=await ev(j=>{
        visit(j);for(let t=0;t<158;t++)tick(.01);
        if(zone!==j||!groundAt(terrain,...hero.p))throw Error('bad arrival '+terrain.name+'/'+j);
        return terrain.sites[j].action;
      },id);
      if(action){
        assert.equal(await ev(()=>waypoint),id);
        await wait(j=>[207,211,215].some(k=>uniforms[k]===j)&&uniforms[63+4*j]<0,id);
        if(args.includes('--all-sites'))await shot(i+'-find-'+id);
        await key('e');await wait(j=>has(bits[32],j),id);
        const traveled=await ev(j=>{
          const start=terrain.markers[j],end=relicFocus();
          const first=findPoint(j,-1,end),last=findPoint(j,3.4,end);
          const a=findPoint(j,1.65,end);
          return flat(first,start)<.001&&length3(a,start)>3&&length3(last,end)<.001;
        },id);
        assert.ok(traveled,'token reaches the relic');
      }
      if(args.includes('--all-sites'))await shot(i+'-site-'+String(id).padStart(2,'0'));
    }
    await wait(()=>uniforms[198]>2.5);await shot(i+'-awake');
    const summary=await ev(()=>({name:terrain.name,sites:terrain.sites.length,trails:terrain.paths.length,
                   visited:bitCount(travelLog().seen),items:bitCount(travelLog().lit),exterior:bitCount(chapters[region].lit)}));
    assert.equal(summary.visited,count);assert.equal(summary.items,3);assert.equal(summary.exterior,0);
    const where=await ev(()=>hero.p);
    await p.reload();await ready(p);
    assert.ok(await ev(p=>terrain.inside&&length3(p,hero.p)<.01&&uniforms[197]===3,where));
    await ev(()=>{clock+=137;until=0});
    await wait(()=>uniforms[198]>137&&Number.isFinite(uniforms[198]));
    await p.locator('#viewRelic').click();
    await wait(()=>view.watch?.relic&&view.tracking>.999);
    await ev(()=>{until=0;hidden=true;$('#ui').classList.add('off')});
    await shot(i+'-relic');
    await key('t');await wait(()=>realMix===0);await shot(i+'-relic-chars');
    await key('t');await wait(()=>realMix===1);
    await ev(()=>reveal());await key('q');
    await wait(()=>!view.watch&&view.tracking<.005);
    assert.deepEqual(await ev(()=>hero.p),where);
    pass('orbit, drag, zoom, photo, glyphs and continued motion after two minutes',relicName);
    await key('j');await wait(()=>book==='journal');
    assert.equal(await p.locator('.notes strong').count(),count);
    if(!i){
      await shot(i+'-journal');
      await p.locator('.catalog').getByText('手记',{exact:true}).click();
      assert.ok(await p.locator('.notes').getByText(host,{exact:true}).isVisible());
      await p.locator('.catalog').getByText('里境',{exact:true}).click();
    }
    await key('Escape');
    await key('k');await wait(()=>!busy&&!terrain.inside&&uniforms[196]===0);
    const after=await state();
    for(let j=0;j<before.length;j++){
      if(typeof before[j]==='string')assert.equal(before[j],after[j]);
      else assert.ok(Math.abs(before[j]-after[j])<.0001,'outside state survives portal');
    }
    await key('k');await wait(()=>!busy&&terrain.inside);assert.deepEqual(await ev(()=>hero.p),where);
    await p.locator('#leaveVault').click();await wait(()=>!busy&&!terrain.inside);
    report.interiors.push(summary);pass('threshold, map floors, routes, first person, crane, collect, journal and return',summary);
  }
  await p.close();
}


async function fingers(){
  const p=await launchPage({viewport:{width:390,height:844},hasTouch:true,isMobile:true,deviceScaleFactor:2});
  const session=await p.context().newCDPSession(p);
  const touch=(id,x,y)=>({id,x:Math.round(x),y:Math.round(y),radiusX:2,radiusY:2});
  const fire=(type,touchPoints=[])=>session.send('Input.dispatchTouchEvent',{type,touchPoints});
  const box=await p.locator('#stick').boundingBox();
  assert.ok(box);
  const start=touch(1,box.x+box.width/2,box.y+box.height/2),forward=touch(1,start.x,start.y-51);
  await fire('touchStart',[start]);
  assert.ok(await p.evaluate(()=>!pad.x&&!pad.z));
  await fire('touchMove',[touch(1,start.x,start.y-14)]);
  await p.waitForFunction(()=>pad.z<-.2&&pad.z>-.5&&travelled>.08);
  const rate=await p.evaluate(()=>{
    const t=clock,d=travelled;
    return new Promise(resolve=>{
      function read(){
        if(clock-t>.21)resolve((travelled-d)/(clock-t));
        else requestAnimationFrame(read);
      }
      read();
    });
  });
  assert.ok(rate>1&&rate<2.3,'gentle stick should move at partial pace, got '+rate);
  await fire('touchCancel');
  await p.waitForFunction(()=>!pad.x&&!pad.z&&!pad.boost);
  pass('partial stick pace and cancellation',rate);
  await fire('touchStart',[start]);await fire('touchMove',[forward]);
  await fire('touchStart',[forward,touch(2,290,320)]);
  await fire('touchMove',[forward,touch(2,345,260)]);
  await p.waitForFunction(()=>travelled>1&&view.yaw>.13);await fire('touchEnd');
  await p.waitForFunction(()=>!pad.x&&!pad.z&&fingers.size===0);
  await p.locator('#touchFp').tap();await p.waitForFunction(()=>view.fp>.97);
  await p.locator('#atlas').tap();await p.waitForFunction(()=>view.blend>.989);
  const range=await p.evaluate(()=>view.range);
  await fire('touchStart',[touch(1,110,300),touch(2,280,420)]);
  await fire('touchMove',[touch(1,60,245),touch(2,340,460)]);await fire('touchEnd');
  assert.ok(await p.evaluate(()=>view.range)<range);
  await p.waitForTimeout(845);
  assert.equal(await p.evaluate(()=>picked),-1,'two fingers must never select a trail');
  // A native tap on a label still has to select exactly once, after any pinch.
  const hitLabel=await p.evaluate(()=>{
    for(const [i,b] of labels.entries()){
      if(!b||i>=terrain.sites.length||b.hidden||b.classList.contains('dot'))continue;
      const box=b.getBoundingClientRect(),x=box.x+box.width/2,y=box.y+box.height/2;
      if(b.contains(document.elementFromPoint(x,y)))return [x,y,i];
    }
  });
  assert.ok(hitLabel,'no tappable label after pinch');
  await p.touchscreen.tap(hitLabel[0],hitLabel[1]);
  await p.waitForFunction(id=>picked===id,hitLabel[2]);await p.waitForTimeout(180);
  assert.equal(await p.evaluate(()=>picked),hitLabel[2]);
  await p.locator('#detail').getByText('收起').tap();
  pass('pinch across the map, then tap a site once',hitLabel[2]);
  const [x,y]=await p.evaluate(openPoint);
  await p.touchscreen.tap(x,y);
  await p.waitForFunction(()=>picked===MARK);
  await p.locator('#detail').getByText('收起').tap();
  await p.locator('#journal').tap();await p.locator('.notes').getByText('旧缆车站',{exact:true}).tap();
  await p.locator('.page-actions').getByText('直接前往',{exact:true}).tap();
  await p.locator('#touchAction').tap();await p.waitForFunction(()=>bits[32]===16);
  await p.waitForFunction(()=>view.blend<.002&&Math.abs(view.zoom-view.distance)<.12);
  await p.screenshot({path:path.join(folder,'portrait.png')});
  await p.locator('#camera').tap();await p.waitForFunction(()=>!!photo);
  await p.touchscreen.tap(193,423);await p.waitForFunction(()=>photo.locked);
  await p.locator('#cropFormat').tap();await p.locator('#ruleOfThirds').tap();
  assert.ok(await p.evaluate(()=>photo.crop===1&&photo.grid));
  await p.screenshot({path:path.join(folder,'portrait-camera.png')});
  await p.locator('#leaveCamera').tap();await p.waitForFunction(()=>!photo);
  await p.locator('#touchFly').tap();await p.waitForFunction(()=>ride?.time>.4);
  await p.locator('#touchFly').tap();await p.waitForFunction(()=>!ride&&boarding()===15);
  await p.locator('#touchFly').tap();await p.waitForFunction(()=>ride?.time>.2);
  await p.locator('#touchGuide').tap();await p.waitForFunction(()=>!ride&&boarding()===15);
  pass('touch boarding, skip, and return to departure');
  await p.locator('#journal').tap();
  await p.locator('.notes').getByText('回折坡',{exact:true}).tap();
  await p.locator('.page-actions').getByText('转景盘').tap();
  await p.waitForFunction(()=>instrument?.opacity===1);
  const oldRings=await p.evaluate(()=>chapters[0].rings);
  await fire('touchStart',[touch(1,271,422)]);
  await fire('touchMove',[touch(1,249,368)]);
  await fire('touchMove',[touch(1,195,346)]);
  await fire('touchEnd');
  assert.notDeepEqual(await p.evaluate(()=>chapters[0].rings),oldRings);
  await p.locator('#glassStyle').tap();await p.waitForFunction(()=>realMix===0);
  await p.screenshot({path:path.join(folder,'touch-dial.png')});
  await p.locator('#glass button[data-turn=e]').tap();
  await p.waitForFunction(()=>!instrument);
  pass('journal to dial, touch-drag a plate, switch renderers, return to traveler');
  await p.evaluate(()=>command('r'));
  const home=await p.evaluate(()=>hero.p);
  await p.locator('#touchScout').tap();await p.waitForFunction(()=>scout?.phase===1);
  const lift=await p.locator('#paperHUD [data-height="1"]').boundingBox();
  const up=touch(2,lift.x+lift.width/2,lift.y+lift.height/2);
  await fire('touchStart',[start,up]);await fire('touchMove',[forward,up]);
  await p.waitForFunction(()=>flat(scout.p,hero.p)>4&&scout.p[1]>hero.p[1]+6);
  await fire('touchEnd');
  await p.waitForFunction(()=>scout.lift===0&&pad.z===0);
  await p.locator('#paperStyle').tap();await p.waitForFunction(()=>realMix===1);
  await p.screenshot({path:path.join(folder,'touch-crane.png')});
  await p.locator('#paperView').tap();await p.waitForFunction(()=>scout.zoom<.35);
  await p.locator('#paperPin').tap();await p.waitForFunction(()=>!scout&&view.blend>.985&&picked>=0);
  assert.deepEqual(await p.evaluate(()=>hero.p),home);
  await p.locator('#atlas').tap();await p.waitForFunction(()=>view.blend<.008);
  pass('multi-touch crane ascent with thumbstick, first person, map pin and return');
  await p.setViewportSize({width:844,height:390});await p.waitForTimeout(370);
  await p.screenshot({path:path.join(folder,'landscape.png')});
  assert.equal(await p.evaluate(()=>document.documentElement.scrollWidth),844);
  await p.close();pass('touch emulation, simultaneous movement and look, pinch zoom, interaction');
}
async function touchFields(){
  const p=await launchPage({viewport:{width:390,height:844},hasTouch:true,isMobile:true,deviceScaleFactor:2});
  const wait=(f,a)=>p.waitForFunction(f,a),tap=s=>p.locator(s).tap(),ev=f=>p.evaluate(f);
  const shot=async title=>{
    await p.waitForTimeout(160);
    await p.screenshot({path:path.join(folder,'touch-field-'+title+'.jpg'),quality:84});
  };
  const unobscured=async selector=>{
    const errors=await p.evaluate(q=>Array.from(document.querySelectorAll(q)).flatMap(b=>{
      const r=b.getBoundingClientRect(),x=(r.left+r.right)*.5,y=(r.top+r.bottom)*.5;
      return !r.width||!r.height||b.contains(document.elementFromPoint(x,y))?[]:[b.id||b.textContent];
    }),selector);
    assert.deepEqual(errors,[],selector+' obscured '+JSON.stringify(errors));
  };
  await tap('#atlas');await wait(()=>view.blend>.994);
  for(const [width,height] of [[390,844],[320,640],[844,390],[390,844]]){
    await p.setViewportSize({width,height});await p.waitForTimeout(250);
    await shot(width+'-gates');
    await unobscured('#other button,#trailButtons button,#north,#launchScout');
  }
  await tap('#other .expanse');await wait(()=>picked===terrain.fieldGate);
  await p.locator('#detail button').getByText('直接前往',{exact:true}).tap();
  await wait(()=>atDoor()&&view.blend<.006);
  await tap('#touchAction');await wait(()=>terrain.open&&!busy);
  await tap('#viewRelic');await wait(()=>book==='journal'&&$('#panel').dataset.page==='album');
  for(const [width,height] of [[390,844],[844,390],[320,640]]){
    await p.setViewportSize({width,height});await p.waitForTimeout(230);
    assert.ok(await ev(()=>$('#panel').scrollWidth<=innerWidth+1),'album overflows '+width);
    await p.locator('.contact button').nth(1).tap();
    await shot(width+'-album');
    await tap('.printActions .watch');await wait(()=>photo?.subject?.id===6);
    await tap('#arrangePrint');await wait(()=>!$('#savePrint').disabled);
    await shot(width+'-compose');
    await unobscured('#studioTop button,#assign button,#lensControl button');
    if(width===390){
      await tap('#switchFilm');await wait(()=>!realMix);
    }
    await tap('#savePrint');
    if(width!==390){await wait(()=>!!photo?.confirmUntil);await tap('#savePrint')}
    await wait(()=>!photo&&!!prints[region][6]&&storageOK);
    assert.ok(await ev(()=>!prints[region][6].real));
    await shot(width+'-receipt');
    await tap('#lastPrint');await wait(()=>!!$('.proof .enlarge'));
    await shot(width+'-album-filled');
    assert.ok(await ev(()=>$('#panel').scrollWidth<=innerWidth+1),'gallery overflows '+width);
  }
  await tap('#panel .back');await tap('#leaveVault');await wait(()=>!busy&&!areaOf());
  await tap('#journal');await p.locator('.catalog').getByText('寻景相簿',{exact:true}).tap();
  await p.locator('.regions button').nth(2).tap();await tap('.printActions .watch');
  await wait(()=>terrain.open&&region===2&&!!photo?.subject);
  await tap('#leaveCamera');await wait(()=>!photo);
  await tap('#atlas');await wait(()=>view.blend>.994);
  await shot('souks');
  assert.ok(await ev(()=>!travelLog().lit&&bitCount(chapters[0].field.lit)===1));
  await p.close();pass('touch field gates, album, ASCII retake and cross-region camera at 320/390/844 CSS pixels');
}

async function fingerVault(){
  const p=await launchPage({viewport:{width:390,height:844},hasTouch:true,isMobile:true,deviceScaleFactor:2});
  const wait=f=>p.waitForFunction(f),tap=s=>p.locator(s).tap();
  await tap('#atlas');await wait(()=>view.blend>.99);
  await tap('#other .passage');await wait(()=>picked===terrain.portal);
  await p.locator('#detail button').getByText('直接前往',{exact:true}).tap();
  await wait(()=>atDoor()&&view.blend<.006);
  await tap('#touchAction');await wait(()=>terrain.inside&&!busy);
  const p0=await p.evaluate(()=>hero.p);
  await tap('#viewRelic');await wait(()=>view.watch?.relic&&view.tracking>.99);
  await tap('#touchFp');await wait(()=>!view.watch&&view.tracking<.005);
  assert.deepEqual(await p.evaluate(()=>hero.p),p0);
  for(const [width,height] of [[390,844],[844,390],[320,640]]){
    await p.setViewportSize({width,height});await p.waitForTimeout(210);
    assert.ok(await p.evaluate(()=>$('#touchAction').hidden&&!$('#prompt').textContent&& !$('#leaveVault').hidden),
      'one return control at an indoor threshold');
    await p.screenshot({path:path.join(folder,'touch-hall-'+width+'.png')});
    await tap('#atlas');await wait(()=>view.blend>.99);
    await p.locator('#levels').getByText('上层',{exact:true}).tap();
    await wait(()=>view.layer===3&&uniforms[199]===1&&Math.abs(view.zoom-view.range)<.12);
    assert.ok(await p.evaluate(()=>labels.slice(0,terrain.sites.length).some((b,i)=>
      !b.hidden&&!b.classList.contains('dot')&&!terrain.sites[i].action&&onLayer(terrain.sites[i].p))),
      'visible secondary label on the selected floor');
    await p.screenshot({path:path.join(folder,'touch-layer-'+width+'.png')});
    assert.ok(await p.evaluate(()=>document.documentElement.scrollWidth<=innerWidth));
    await p.locator('#levels').getByText('全层',{exact:true}).tap();
    await wait(()=>!view.layer&&uniforms[199]===0);
    await tap('#atlas');await wait(()=>view.blend<.006);
  }
  await tap('#leaveVault');await wait(()=>!terrain.inside&&!busy&&atDoor());
  await p.close();pass('touch entry, artifact orbit, floor selection and return at 320/390/844 CSS pixels');
}
(async()=>{
  try{
    browser=await chromium.launch({channel:'chrome',headless:true});
    report.browser=browser.version();
    const postOnly=args.includes('--post');
    const recoveryOnly=args.includes('--recovery'),journeyOnly=args.includes('--journey');
    const hallsOnly=args.includes('--interiors'),touchOnly=args.includes('--touch');
    const fieldsOnly=args.includes('--fields');
    const desksOnly=args.includes('--workshops');
    const controlsOnly=args.includes('--gamepad');
    const chartOnly=args.includes('--chart');
    if(chartOnly||args.includes('--all-sites')&&!hallsOnly&&!fieldsOnly&&!desksOnly){
      const session={browser,url,folder,report,pass};
      if(!touchOnly)await require('./chart-check.cjs')(session);
      await require('./chart-check.cjs')({...session,touch:true});
    }
    if(controlsOnly||args.includes('--all-sites')&&!hallsOnly&&!fieldsOnly&&!desksOnly&&!touchOnly)
      await require('./controller-check.cjs')({browser,url,folder,report,pass});
    const fairOnly=args.includes('--parade');
    if(fairOnly||args.includes('--all-sites')&&!hallsOnly&&!fieldsOnly&&!desksOnly){
      const session={launchPage,report,ready,pass,folder};
      if(!touchOnly)await require('./parade-check.cjs')(session);
      await require('./parade-check.cjs')({...session,touch:true});
    }
    const plannerOnly=args.includes('--itinerary');
    if(plannerOnly||args.includes('--all-sites')&&!hallsOnly&&!fieldsOnly&&!desksOnly){
      const session={launchPage,report,ready,pass,folder,openPoint};
      if(!touchOnly)await require('./planner-check.cjs')(session);
      await require('./planner-check.cjs')({...session,touch:true});
    }
    const courtsOnly=args.includes('--courts');
    if(courtsOnly||args.includes('--all-sites')&&!hallsOnly&&!fieldsOnly&&!desksOnly){
      const session={launchPage,report,ready,pass,folder};
      if(!touchOnly)await require('./court-check.cjs')(session);
      await require('./court-check.cjs')({...session,touch:true});
    }
    if(postOnly||args.includes('--all-sites')&&!hallsOnly&&!fieldsOnly&&!desksOnly){
      const session={launchPage,report,ready,pass,folder};
      if(!touchOnly)await require('./post-check.cjs')(session);
      await require('./post-check.cjs')({...session,touch:true});
    }
    if(journeyOnly||args.includes('--all-sites')&&!hallsOnly&&!touchOnly&&!desksOnly&&!fieldsOnly)
      await require('./trips.cjs')({launchPage,report,ready,pass,folder});
    if(recoveryOnly||args.includes('--all-sites')&&!hallsOnly&&!touchOnly)await deviceRecovery();
    if(!touchOnly&&(args.includes('--weather')||args.includes('--all-sites')&&!hallsOnly&&!fieldsOnly&&!desksOnly))await weatherChecks();
    const guidesOnly=args.includes('--guides');
    if(guidesOnly||args.includes('--all-sites')&&!hallsOnly&&!fieldsOnly&&!desksOnly){
      if(!touchOnly)await trailmates();
      await trailmates(true);
    }
    if(!chartOnly&&!controlsOnly&&!fairOnly&&!plannerOnly&&!courtsOnly&&!postOnly&&!guidesOnly&&!journeyOnly&&!recoveryOnly&&!args.includes('--weather')){
      if(!hallsOnly&&!fieldsOnly&&!desksOnly){
        if(!touchOnly)await desktop();
        await fingers();
      }
      if(!touchOnly&&!fieldsOnly&&!desksOnly)await chambers();
      if(!hallsOnly&&!fieldsOnly&&!desksOnly)await fingerVault();
      if(!hallsOnly&&!touchOnly&&!desksOnly)await fields();
      if(!hallsOnly&&!desksOnly)await touchFields();
      if(!hallsOnly&&!touchOnly)await workshops();
      if(!hallsOnly)await workshops(true);
    }
    assert.deepEqual(report.requests,[]);
    assert.deepEqual(report.errors,[]);
    pass('offline-only, no uncaught page/console/WebGPU errors');
    report.passed=true;
  }catch(error){
    console.error(error);
    report.errors.push(String(error));
    process.exitCode=1;
  }finally{
    if(browser)await browser.close();
    const file=path.join(folder,'report.json');
    fs.writeFileSync(file,JSON.stringify(report,null,2)+'\n');console.log(file);
  }
})();

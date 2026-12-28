// Record the shipping HTML with its original scene data, controls and shaders.
// A fixed game clock keeps camera motion smooth irrespective of GPU readback.
const fs=require('node:fs');
const path=require('node:path');
const {once}=require('node:events');
const {spawn,execFileSync}=require('node:child_process');
const {pathToFileURL}=require('node:url');
const assert=require('node:assert/strict');
const root=path.resolve(__dirname,'../..'),build=path.join(root,'build/wayfarer');
const {chromium}=require(require.resolve('playwright-core',{paths:[build,__dirname]}));
const args=process.argv.slice(2);
function value(key,fallback){
  const i=args.indexOf(key);
  return i<0?fallback:args[i+1];
}
const game=path.resolve(value('--file',path.join(root,'out/wayfarer/index.html')));
const folder=path.resolve(value('--out',path.join(build,'showcase')));
const proof=args.includes('--proof');
const sound=!args.includes('--silent');
const {offlineGraph,finish}=require('./location-audio.cjs');
const fps=30,width=Number(value('--width',proof?960:1920)),height=width*9/16;
const selected=value('--shots','').split(',').filter(Boolean);
const shots=[
  ['snow',0,6.4],['atlas',0,4.2],['rail',0,3.2],['hart',0,3.2],['ice',0,4.3,true],
  ['fox',0,3.63,'field'],['tracks',0,3.57,'field'],['iceberg',0,3.67,'field'],['threshold',0,4.7,'field'],['wax',0,2.7,'field'],
  ['pond',1,3.5],['glass',1,4.7],['moth',1,3.3],['library',1,4.1,true],
  ['lotus',1,3.9,'field'],['kingfisher',1,3.84,'field'],['heqing',1,3.43,'field'],['porcelain',1,3.74,'field'],
  ['market',2,3.2],['carpet',2,3.7],['sun',2,3.1],['clock',2,4.4,true],
  ['fountain',2,3.8,'field'],['calico',2,3.73,'field'],['dome',2,3.3,'field'],['tuya',2,3.53,'field'],['silk',2,4.1,'field'],
  ['balloon',3,4.2,'field'],['hare',3,3.63,'field'],['mill',3,3.6,'field'],['maidong',3,3.57,'field'],['grain',3,4,'field'],
  ['crane',3,5.1],['skiff',3,4.5,true],['whale',3,4.4],['sky',3,4.8],
  ['aji',0,3.87,'field'],['courier',0,5.47]
];
// A second short walk uses only the newly opened paths. Keep the longer
// courier cut available independently, with the original shot numbering.
const circuits=[
  ['chimes',0,4.28],['eaves',0,4.18],['fold-heron',0,8.63],
  ['trellis',1,3.84],['bower',1,4.31],['fold-lotus',1,8.38],
  ['arcade',2,4.24],['wheel',2,4.29],['fold-carp',2,8.33],
  ['port',3,4.36],['streamers',3,3.68],['fold-manta',3,8.54]
];
// This entire function is evaluated in a fresh, offline browser tab. The
// only output is the WebGPU canvas, with no DOM labels or menus composited.
function director(partial){
  function advance(dt){
    if(dt<=0)return;
    realMix=clamp(realMix+dt*(realistic?2.7:-2.7),0,1);
    while(dt>1e-8){const d=min(.01,dt);tick(d);dt-=d}
  }
  function stand(id){
    visit(id);advance(1.5);
  }
  function studyAnimal(){
    stand(terrain.sight.site);interact();study();advance(1.963);
  }
  function inventory(){
    for(const [id,s] of terrain.sites.entries())if(s.action){
      visit(id);interact();
    }
  }
  function rideAt(time){
    board(terrain.flight.from);advance(time+.51);
  }
  function walkField(id,dest,time,zoom,pitch,yaw){
    stand(id);
    if(zoom!==undefined)view.distance=zoom;
    if(pitch!==undefined)view.pitch=pitch;
    if(yaw!==undefined){view.yaw=yaw;hero.a=PI-yaw}
    advance(.95);
    if(dest!=null){startWalk(dest);freeLookUntil=clock+8}
    advance(time);
  }
  function table(){
    stand(terrain.shelter.id);interact();
    if(!desk)throw Error('Cannot start '+terrain.name);
    advance(.725);
  }
  function acquaintance(){
    mateView();advance(1.43);
  }
  async function reset(i,inside=false,weather=2){
    if(talk){leaveHost();advance(.604)}
    if(desk){deskCommand('e');advance(.68)}
    if(instrument){closeInstrument();advance(.85)}
    if(scout)foldScout();
    if(ride)disembark(false,true);
    if(region!==i||areaOf()!==inside)await change(i,false,true,inside);
    if(dead)throw Error($('#error').textContent);
    chapters[i].weather=weather;
    if(inside==='field'){
      chapters[i].field.found=0;chapters[i].field.seeking=false;
    }
    enter(i,true,inside);view.weather=null;realistic=true;realMix=1;
    advance(1.51);
  }
  function meet(){
    stand(terrain.shelter.id);meetHost();advance(.855);
    if(!talk||!waitingMail())throw Error('Missing letter at '+terrain.name);
  }
  function walkSpur(i,t,follow=false){
    // Move from the middle of the inlay to the open end of a real spur.
    // Keep movement on the actual deck so wind, chimes and footsteps
    // are recorded as they would be during play.
    const court=terrain.court,base=terrain.sites[court.site].p,point=court.bays[i].p;
    const a=atan2(point[0]-base[0],base[2]-point[2]);
    putTraveler(blend(base,point,t),a-(follow?.045:.477),follow?.086:.309,follow?5.21:9.38);
    advance(1.6);
    if(follow)keys.add('w');
  }
  function awaken(){
    chapters[region].unfolded=false;
    stand(28);interact();advance(1.17);
    if(!view.watch?.court||view.watch.awake)throw Error('Cannot start '+figures[region].name);
  }
  let scene,elapsed;
  window.setScene=async ([name,i,duration,inside=false])=>{
    await window.locationSound?.cut();
    // A single-shot preview can play through an omitted workshop off camera.
    // In the complete film every letter is made and delivered on screen.
    if(partial&&['aji','heqing','tuya','maidong'].includes(name)&&!waitingMail(i)){
      await reset(mailedFrom(i),'field');table();deskCommand('enter');advance(3);
      if(!travelLog().letter)throw Error('Could not prepare the letter');
    }
    const weather=['fox','tracks','wax','aji','heqing','lotus','kingfisher','porcelain','calico','dome','hare','mill'].includes(name)?1:2;
    if(name!=='atlas'||scene?.name!=='snow')await reset(i,inside,weather);
    const actions={
      chimes(){stand(24);realistic=false;realMix=0},
      eaves(){walkSpur(1,.283,true)},
      trellis(){stand(26)},
      bower(){walkSpur(0,.79)},
      arcade(){stand(24);realistic=false;realMix=0},
      wheel(){walkSpur(0,.834);view.distance=7.05;view.pitch=.231;advance(.941)},
      port(){stand(24)},
      streamers(){stand(27)},
      snow(){realistic=false;realMix=0;startWalk(2)},
      atlas(){
        if(scene?.name!=='snow'){stand(6);viewpoint();advance(.98)}
        autoWalk=false;
      },
      rail(){rideAt(4.15)},
      hart(){studyAnimal()},
      fox:acquaintance,
      tracks(){mateCommand();assistMate();advance(.716)},
      kingfisher:acquaintance,
      calico:acquaintance,
      hare:acquaintance,
      iceberg(){walkField(11,12,.52,5.8,-.018)},
      threshold(){walkField(1,16,.746,3.82,-.027,-terrain.shelter.yaw)},
      wax:table,heqing:meet,tuya:meet,maidong:meet,aji:meet,
      courier(){
        if(!partial&&mailBits()!==15)throw Error('Incomplete flight');
        liftScout();keys.add(' ');advance(2.22);keys.clear();
        scout.range=4.04;scout.tilt=.935;advance(1.36);
      },
      pond(){stand(5);startWalk(8);advance(.53)},
      glass(){stand(terrain.dial.site);startInstrument()},
      moth(){studyAnimal()},
      lotus(){walkField(14,15,.1,6.1,.06)},
      porcelain:table,
      market(){stand(1);startWalk(10);advance(.95)},
      carpet(){rideAt(10.7)},
      sun(){studyAnimal()},
      fountain(){walkField(0,1,.16,4.87,-.112,.094)},
      dome(){walkField(4,null,0,0,-.505,.892)},
      silk:table,
      balloon(){walkField(1,2,.05,5.5,-.239)},
      mill(){walkField(15,20,.36,6.3,-.273)},
      grain:table,
      crane(){liftScout();keys.add('w');keys.add(' ');scout.tilt=.197;advance(.53)},
      whale(){studyAnimal()},
      async sky(){
        for(let index=0;index<4;index++){
          await reset(index);inventory();
        }
        if(!allDone())throw Error('Incomplete sky chart');
        visit(16);epilogue();advance(.86);
      }
    };
    if(inside===true){
      inventory();study();advance(1.5);
    }else if(name.startsWith('fold-'))awaken();
    else await actions[name]();
    scene={name,duration,pitch:view.watch?.pitch??view.pitch,yaw:view.watch?.yaw??view.yaw,range:view.watch?.range??view.distance};
    await window.locationSound?.roll(name);
    elapsed=0;
  };
  window.seekShot=(frame,fps)=>{
    const {name,duration,yaw,range}=scene;
    while(elapsed<frame){
      const t=elapsed/fps,ratio=t/duration;
      const just=seconds=>elapsed===Math.round(seconds*fps);
      if(name==='snow'){
        if(just(1.56))command('t');
        if(just(4.73))viewpoint();
      }
      if(name==='atlas'){
        if(just(.39))survey(true);
        view.azimuth=1.25*ease(.11,duration+.29,t);
        view.elevation=1-.38*ease(.2,duration+.6,t);
      }
      if(desk&&just(.36))keys.add(' ');
      if(talk){
        talk.yaw=([-.23,.217,.194,-.248][region])*(ease(-.61,duration+.315,t)-.36);
        talk.zoom=(region>1?.871:.914)+.099*ease(-.51,duration+.142,t);
        if(just(.587))answerHost('deliver');
        if(name==='tuya'&&just(2.57))command('t');
      }
      if(name==='courier'){
        if(just(.46))keys.add('w');
        if(just(.82))keys.add(' ');
        if(just(3.29))keys.delete(' ');
        scout.yaw=yaw-.23*ease(.42,duration+.28,t);
        scout.tilt=.935-.82*ease(.31,duration-.22,t);
        scout.range=4.04+3.34*ease(.4,duration+.08,t);
      }
      if(name==='threshold'&&just(1.7))viewpoint();
      if(name==='calico'&&just(2.192))command('t');
      if(name==='dome')view.yaw=yaw+.503*(ratio-.4);
      if(name==='lotus'&&just(2.411))command('t');
      if(name==='silk'&&just(2.82))command('t');
      if(name==='mill')view.yaw=yaw-.143*ratio;
      if(name==='glass'&&(just(.88)||just(1.59)||just(2.42)))dialCommand(' ');
      if(name==='moth'&&just(1.9))command('t');
      if(name==='crane'){
        if(just(1.67))keys.delete(' ');
        scout.yaw=yaw+.67*ease(.13,duration+.51,t);
        scout.tilt=.197+.16*ease(2,duration,t);
        if(just(3.05))command('t');
      }
      const progress=ease(-.38,duration+.449,t);
      if(name==='eaves'){
        if(just(1.944))keys.clear();
        view.yaw=yaw+.31*ease(1.687,duration+.227,t);
        view.pitch=.086-.372*ease(1.45,duration+.197,t);
      }
      if(name==='chimes'||name==='arcade'){
        if(just(1.247))command('t');
        view.yaw=yaw+.123*(progress-.45);
        view.distance=range-1.92*progress;
      }
      if(name==='wheel'||name==='bower'){
        const wheel=name==='wheel';
        view.yaw=yaw-(wheel?.48:.829)*progress;
        view.pitch=scene.pitch+(wheel?.105:.239)*progress;
        view.distance=range+(wheel?1.057:2.57)*progress;
      }
      if(name==='port'||name==='streamers'||name==='trellis'){
        view.yaw=yaw+(name==='port'?-.251:.39)*(progress-.43);
        view.distance=range-.731*progress;
        if(name==='streamers'&&just(2.11))command('t');
      }
      if(view.watch?.court){
        const c=terrain.court,w=view.watch;
        if(!w.awake){
          w.yaw=yaw+angle(c.yaw-yaw)*ease(.09,1.829,t);
          w.pitch=mix(scene.pitch,c.pitch,ease(.427,2.08,t));
        }else{
          w.yaw=c.yaw+[.457,-.713,-.381,.631][region]*ease(4.21,duration+.396,t);
          w.pitch=c.pitch+[.167,.236,-.09,.314][region]*ease(3.84,duration+.148,t);
          w.magnify=1+[.296,.257,.194,.234][region]*ease(3.93,duration+.522,t);
        }
        if(just(region===2?6.42:5.94))command('t');
        if(region===3&&just(7.49))command('t');
      }else if(view.watch&&!view.watch.sky){
        const v=view.watch;v.touring=false;
        v.yaw=yaw+(v.mate?-.685:name==='sun'?-.367:v.relic?.491:.37)*ratio;
        v.range=range*(1-(v.mate?.17:name==='whale'?.018:.092)*ratio);
      }
      if(name==='clock'&&just(2.73))command('t');
      advance(1/fps);elapsed++;window.locationSound?.step(1/fps);
    }
  };
  window.takeFrame=([frame,fps,width,height,mode])=>{
    window.seekShot(frame,fps);
    render();
    if(dead)throw Error($('#error').textContent);
    const surface=window.reelCanvas??=document.createElement('canvas');
    if(surface.width!==width||surface.height!==height){surface.width=width;surface.height=height}
    const ctx=surface.getContext('2d',{alpha:false});
    ctx.imageSmoothingQuality='high';
    ctx.drawImage(canvas,0,0,width,height);
    return surface.toDataURL(mode,.985).split(',')[1];
  };
  fidelity=2;resize();
}
async function record(){
  const roll=args.includes('--circuits')?circuits:shots;
  assert(Number.isInteger(height)&&!(height%2)&&!(width%2));
  fs.mkdirSync(folder,{recursive:true});
  const browser=await chromium.launch({channel:'chrome',headless:true});
  let encoder,encoded;
  const errors=[],list=[];
  try{
    const p=await browser.newPage({viewport:{width,height},deviceScaleFactor:1,offline:true});
    p.on('pageerror',e=>errors.push(e.message));
    p.on('console',m=>{if(m.type()==='error')errors.push(m.text())});
    p.on('request',r=>{if(/^https?:/.test(r.url()))errors.push(r.url())});
    await p.addInitScript(()=>{
      const raf=window.requestAnimationFrame.bind(window);
      window.requestAnimationFrame=fn=>fn.name==='frame'?0:raf(fn);
    });
    await p.goto(pathToFileURL(game).href);
    await p.waitForFunction(()=>typeof dead!=='undefined'&&(dead||document.querySelector('#error').hidden),
                              null,{polling:100,timeout:65000});
    if(await p.locator('#error').isVisible())throw Error(await p.locator('#error').innerText());
    if(await p.locator('#startGame').isVisible()){
      await p.locator('#startGame').click();
      await p.waitForFunction(()=>!busy&&!foyer.shown,null,{polling:85});
    }
    await p.evaluate(director,selected.length>0);
    const expected=roll.filter(([n])=>!selected.length||selected.includes(n))
      .reduce((count,[,,t])=>count+Math.round(t*fps),0);
    assert(expected>0,'No shots selected');
    if(sound)await p.evaluate(offlineGraph,{seconds:expected/fps,sampleRate:48000});
    const output=path.join(folder,'reel.mp4');
    const tmp=path.join(folder,'reel.pending.mp4');
    if(!proof){
      encoder=spawn('ffmpeg',['-nostdin','-hide_banner','-loglevel','error','-y','-f','image2pipe',
        '-framerate',String(fps),'-vcodec','mjpeg','-i','pipe:0','-c:v','libx264','-threads','4',
        '-vf','scale=in_range=full:out_range=tv:out_color_matrix=bt709,format=yuv420p',
        '-colorspace','bt709','-color_range','tv','-color_trc','bt709','-color_primaries','bt709',
        '-crf','17','-preset','medium','-movflags','+faststart','-an',tmp],
        {stdio:['pipe','ignore','inherit']});
      encoder.stdin.on('error',e=>errors.push(e.message));
      encoded=once(encoder,'close');
    }
    let total=0;
    for(const [index,shot] of roll.entries()){
      const [name,i,duration]=shot;
      if(selected.length&&!selected.includes(name))continue;
      console.log('shot',index+1,name,total);
      const frames=Math.round(duration*fps);
      await p.evaluate(s=>setScene(s),shot);
      const proofFrames=[0,...[.29,.58,.81].map(t=>Math.floor(frames*t)),frames-1];
      const which=proof?proofFrames:Array.from({length:frames},(_,n)=>n);
      const prefix=String(index+1).padStart(2,'0')+'-'+name;
      for(const frame of which){
        const mode=proof?'image/png':'image/jpeg';
        const data=Buffer.from(await p.evaluate(a=>takeFrame(a),[frame,fps,width,height,mode]),'base64');
        await p.evaluate(()=>device.queue.onSubmittedWorkDone());
        if(errors.length)throw Error(errors.join('\n'));
        assert(data.length>4096,prefix+' empty frame '+frame);
        if(proofFrames.includes(frame)){
          const file=prefix+'-'+proofFrames.indexOf(frame)+(proof?'.png':'.jpg');
          fs.writeFileSync(path.join(folder,file),data);
        }
        if(encoder&&!encoder.stdin.write(data))await once(encoder.stdin,'drain');
        total++;
      }
      if(name.startsWith('fold-'))assert(await p.evaluate(()=>chapters[region].unfolded&&
          view.watch?.awake&&courtOpening()>.99),name+' did not unfold');
      if(['aji','heqing','tuya','maidong'].includes(name))
        assert(await p.evaluate(()=>talk?.page==='reply'&&!waitingMail()),name+' failed to receive letter');
      if(['wax','porcelain','silk','grain'].includes(name))
        assert(await p.evaluate(()=>desk?.finished!=null&&travelLog().letter),name+' workshop did not finish');
      if(sound)await p.evaluate(fps=>locationSound.step(1/fps),fps);
      list.push({name,region:i,seconds:frames/fps,frames});
    }
    assert(total>0,'No shots selected');
    if(encoder){
      encoder.stdin.end();
      const [code]=await encoded;
      assert.equal(code,0,'ffmpeg');
      const probe=JSON.parse(execFileSync('ffprobe',['-v','error','-show_streams','-of','json',tmp]));
      assert.equal(probe.streams.length,1);
      const stream=probe.streams[0];
      assert.equal(+stream.nb_frames,total);assert.equal(stream.width,width);assert.equal(stream.height,height);
      assert.equal(stream.pix_fmt,'yuv420p');assert.equal(stream.color_range,'tv');
      assert.equal(stream.color_space,'bt709');assert.equal(stream.r_frame_rate,fps+'/1');
    }
    const audio=sound?await finish(p,folder,encoder?tmp:null):null;
    if(audio)console.log('game audio',audio);
    if(encoder)fs.renameSync(tmp,output);
    const sha256=require('node:crypto').createHash('sha256').update(fs.readFileSync(game)).digest('hex');
    fs.writeFileSync(path.join(folder,'shots.json'),JSON.stringify({game,sha256,proof,fps,width,height,total,audio,shots:list},null,2));
    console.log('complete',total,folder);
  }finally{
    if(encoder&&!encoder.stdin.writableEnded)encoder.kill();
    await browser.close();
  }
}
module.exports={shots,circuits,director};
if(require.main===module)record().catch(e=>{console.error(e);process.exitCode=1});

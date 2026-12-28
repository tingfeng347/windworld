// No code below sets the persistence bit or camera answer. The solution
// is reached by a real drag (or finger stroke) and the optional help button.
const assert=require('node:assert/strict');
const path=require('node:path');
module.exports=async function courts({launchPage,ready,pass,report,folder,touch=false}){
  const p=await launchPage({hasTouch:touch,isMobile:touch,viewport:touch?{width:390,height:844}:{width:1440,height:810}});
  const wait=fn=>p.waitForFunction(fn,null,{timeout:24000});
  const key=k=>p.keyboard.press(k);
  const tap=sel=>touch?p.locator(sel).tap():p.locator(sel).click();
  await key('n');
  await wait(()=>soundscape.enabled&&soundscape.ready===Object.keys(recordings).length);
  assert(await p.evaluate(()=>['eave','catch','unfurl','dewdrop','fish','gust'].every(k=>!!recordings[k])));
  const prefix=touch?'touch-court':'court',facts=[];
  const image=async tag=>{
    await p.evaluate(async()=>{render();await device.queue.onSubmittedWorkDone()});
    await p.screenshot({path:path.join(folder,prefix+'-'+tag+'.jpg'),type:'jpeg',quality:93});
  };
  async function drag(dx,dy){
    const {width,height}=p.viewportSize();
    const x=width*.46-dx*.5,y=height*.47-dy*.5;
    if(!touch){
      await p.mouse.move(x,y);await p.mouse.down();
      await p.mouse.move(x+dx,y+dy,{steps:9});await p.mouse.up();
      return;
    }
    const cdp=await p.context().newCDPSession(p);
    const send=(type,points)=>cdp.send('Input.dispatchTouchEvent',{type,touchPoints:points});
    await send('touchStart',[{x,y,id:1}]);
    for(let j=1;j<=6;j++)await send('touchMove',[{x:x+j*dx/6,y:y+j*dy/6,id:1}]);
    await send('touchEnd',[]);await cdp.detach();
  }
  const interact=()=>touch?tap('#touchAction'):key('e');
  const leave=()=>touch?tap('#touchFp'):key('Escape');
  const hint=()=>touch?tap('#touchAction'):key('Space');
  const style=()=>touch?tap('#style'):key('t');
  for(let i=0;i<4;i++){
    if(touch){
      const [width,height]=[[390,844],[844,390],[320,640],[390,844]][i];
      await p.setViewportSize({width,height});
    }
    if(i)await p.evaluate(async i=>{await change(i,false,true)},i);
    if(!touch)await key('6');
    else{
      await tap('#atlas');await wait(()=>view.blend>.99);
      await p.evaluate(()=>{if(picked!==terrain.court.site)mapChoice(terrain.court.site)});
    }
    await wait(()=>view.blend>.99&&picked===terrain.court.site);
    const choice=p.locator('#detail button').getByText(i===0?'沿路漫游':'直接前往',{exact:true});
    if(touch)await choice.tap();else await choice.click();
    if(i===0){
      const ok=await p.evaluate(()=>{
        if(!autoWalk)return false;
        for(let n=0;n<7800&&autoWalk;n++)tick(1/60);
        return atCourt()&&!autoWalk;
      });
      assert(ok,'ground route should reach the observatory');
    }
    await wait(()=>!view.survey&&atCourt());
    const foot=await p.evaluate(()=>hero.p);
    await interact();
    await wait(()=>view.watch?.court&&view.tracking>.996);
    assert(!await p.evaluate(()=>view.watch.awake));
    await image(i+'-start');
    // Walk out or cancel before solving, and check the chapter hasn't advanced.
    if(!touch&&i===1){
      await p.keyboard.down('a');await wait(()=>!view.watch);await p.keyboard.up('a');
    }else await leave();
    await wait(()=>!view.watch&&view.tracking<.05);
    assert.equal(await p.evaluate(()=>raisedCount()),i);
    if(touch||i!==1)assert.deepEqual(await p.evaluate(()=>hero.p),foot);
    await interact();await wait(()=>view.watch?.court&&view.tracking>.991);
    const needed=await p.evaluate(()=>[angle(terrain.court.yaw-view.watch.yaw),terrain.court.pitch-view.watch.pitch]);
    if(i%2===0){
      const factor=touch?2.71/Math.min(...Object.values(p.viewportSize())):1;
      await drag(needed[0]/(touch?factor:.0058),needed[1]/(touch?factor:.0046));
    }else{
      await hint();
      assert(!await p.evaluate(()=>view.watch.awake));
      await hint();
    }
    await wait(()=>view.watch?.awake&&courtOpening()>.997);
    await image(i+'-awake');
    await style();await wait(()=>realMix<.002);
    await image(i+'-ascii');
    const poses=await p.evaluate(()=>{
      const c=terrain.court,[x,y,z]=c.p;
      // Compare near and far projections for 24 points round the rim.
      let worst=0;
      for(let j=0;j<24;j++){
        const phi=j*PI/12;
        const projected=[-c.depth,0,c.depth].map(d=>{
          const r=c.radius*(c.range-d)/c.range,h=r*sin(phi),l=r*cos(phi);
          const t=d*cos(c.pitch)-h*sin(c.pitch);
          const p=[x+l*cos(c.yaw)-t*sin(c.yaw),y+h*cos(c.pitch)+d*sin(c.pitch),z+l*sin(c.yaw)+t*cos(c.yaw)];
          return projectToMap(p,uniforms);
        });
        for(const q of projected.slice(1))worst=max(worst,hypot(q[0]-projected[0][0],q[1]-projected[0][1]));
      }
      return {name:terrain.sites[c.site].name,drift:worst,raised:raisedCount(),lit:chapters[region].lit};
    });
    assert.equal(poses.raised,i+1);assert.equal(poses.lit,0);
    assert(poses.drift<.1,'unrolled projection must align at subpixel precision '+poses.drift);
    facts.push(poses);
    if(!touch){
      await p.mouse.wheel(0,-197);await wait(()=>view.watch.magnify>1);
      await key('b');await wait(()=>!!photo);await key('Escape');await wait(()=>!photo);
    }
    await style();await wait(()=>realMix>.997);
    if(touch)await tap('#touchAction');else await key('r');
    await wait(()=>view.watch?.court&&!view.watch.awake&&courtOpening()===0);
    await leave();await wait(()=>!view.watch&&view.tracking<.001);
    assert.equal(await p.evaluate(()=>courtOpening()),1);
    await interact();await wait(()=>view.watch?.awake);await leave();
    pass(prefix+' perspective, activation, replay, and return',poses.name);
  }
  await p.evaluate(()=>save());
  await p.reload();await ready(p);
  const saved=await p.evaluate(()=>[raisedCount(),chapters.every(c=>c.lit===0),courtOpening()]);
  assert.deepEqual(saved,[4,true,1]);
  report[touch?'touchCourts':'courts']=facts;
  pass(prefix+' four separate activations persist across reload');
  await p.close();
};

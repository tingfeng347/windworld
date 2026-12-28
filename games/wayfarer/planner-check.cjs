// Keep the public controls and hit-testing in the loop. Only compress time
// once the traveler has actually set off, to avoid a real-time hike per map.
const assert=require('node:assert/strict');
const path=require('node:path');
module.exports=async function checkPlanner({launchPage,ready,report,folder,pass,openPoint,touch=false}){
  const p=await launchPage({hasTouch:touch,isMobile:touch,viewport:touch?{width:390,height:844}:{width:1440,height:810}});
  const wait=(fn,arg)=>p.waitForFunction(fn,arg,{timeout:19500});
  const key=k=>p.keyboard.press(k);
  const tap=selector=>touch?p.locator(selector).tap():p.locator(selector).click();
  const click=(x,y)=>touch?p.touchscreen.tap(x,y):p.mouse.click(x,y);
  const stops=()=>p.evaluate(()=>travelLog().course.stops);
  const progress=()=>p.evaluate(()=>travelLog().course.next);
  const visible=()=>wait(()=>view.planner&&view.blend>.997&&Math.abs(view.zoom-view.range)<.9&&!$('#courseBar').hidden);
  const run=()=>p.evaluate(()=>{
    const seen=[];
    for(let n=0;n<41000&&autoWalk;n++){
      const k=travelLog().course.next;
      if(k!==seen.at(-1))seen.push(k);
      tick(.025);
    }
    return {active:!!currentTour(),autoWalk,seen,next:travelLog().course.next,aim};
  });
  const proof=async name=>p.screenshot({path:path.join(folder,(touch?'finger-':'')+'plan-'+name+'.jpg'),quality:92,type:'jpeg'});
  const tag=touch?'touch itinerary':'itinerary';
  const open=async()=>{
    if(touch){await tap('#atlas');await wait(()=>view.survey&&view.blend>.983);await tap('#openTrip')}
    else await key('7');
    await visible();
  };
  const bounds=async()=>{
    const bad=await p.evaluate(()=>{
      const result=[];
      const nodes=['#courseBar','#courseRow','#courseStats','#courseBar .courseActions button','#courseBar .courseHead button','#levels button'];
      for(const n of document.querySelectorAll(nodes.join(','))){
        if(!n.getClientRects().length)continue;
        const {left,top,right,bottom,width,height}=n.getBoundingClientRect();
        if(left<-.5||top<-.5||right>innerWidth+.5||bottom>innerHeight+.5||n.tagName==='BUTTON'&&
          !n.disabled&&!n.contains(document.elementFromPoint(left+width/2,top+height/2)))result.push(n.id||n.innerText);
      }
      return result;
    });
    assert.deepEqual(bad,[],'overlap or clipping '+bad);
  };
  await key('6');await wait(()=>view.blend>.99&&picked===terrain.court.site);
  await tap('#detail .addStop');await visible();
  assert.deepEqual(await stops(),[28]);
  const label=await p.evaluate(()=>{
    for(const [i,e] of labels.entries()){
      if(!e||i>=terrain.sites.length||i===28||e.hidden||e.classList.contains('dot'))continue;
      const r=e.getBoundingClientRect(),x=r.x+r.width/2,y=r.y+r.height/2;
      if(e.contains(document.elementFromPoint(x,y)))return [x,y,i];
    }
  });
  assert.ok(label);
  if(!touch){
    const [x,y]=label,home=await p.evaluate(()=>view.azimuth);
    await p.mouse.move(x,y);await p.mouse.down();await p.mouse.move(x+70,y+28,{steps:6});await p.mouse.up();
    assert.equal((await stops()).length,1,'dragging over a label added it');
    assert(Math.abs(await p.evaluate(()=>view.azimuth)-home)>.27,'a label blocked the orbit gesture');
    await tap('#refit');await visible();
    await wait(()=>Math.abs(view.rot-view.azimuth)<.003&&Math.abs(view.tilt-view.elevation)<.003);
    const box=await p.locator('#markers button').nth(label[2]).boundingBox();
    await p.mouse.move(box.x+box.width/2,box.y+box.height/2);
    const start=await p.evaluate(()=>view.range);await p.mouse.wheel(0,-77);
    await wait(r=>view.range<r,start);
    await tap('#refit');await visible();
    await wait(()=>Math.abs(view.zoom-view.range)<.13);
  }
  // The refit eases its focus separately from the rotation and zoom. Use
  // the chosen label's live box after the orbit, not a stale screen point.
  const target=p.locator('#markers button').nth(label[2]);
  if(touch)await target.tap();else await target.click();
  await wait(()=>travelLog().course.stops.length===2);
  assert.deepEqual(await stops(),[28,label[2]]);
  const [x,y]=await p.evaluate(openPoint);
  await click(x,y);await wait(()=>travelLog().course.stops.length===3);
  const first=await stops();
  assert(Array.isArray(first[2]));
  assert.equal(await p.locator('#coursePins span').count(),1);
  await tap('#reverseTrip');assert.deepEqual(await stops(),first.slice().reverse());
  await tap('#undoTrip');assert.deepEqual(await stops(),first);
  await tap('#clearTrip');assert.equal((await stops()).length,0);
  await tap('#undoTrip');assert.deepEqual(await stops(),first);
  await tap('#courseRow [data-stop="1"] .removeStop');assert.equal((await stops()).length,2);
  if(touch)await tap('#undoTrip');else await key('Backspace');
  assert.deepEqual(await stops(),first);
  await tap('#exampleTrip');
  const base=await stops();
  const a=await p.locator('#courseRow .visitStop i').first().boundingBox();
  const b=await p.locator('#courseRow .visitStop i').nth(1).boundingBox();
  const from=a.x+a.width/2,to=b.x+b.width/2+13,yy=a.y+a.height/2;
  if(touch){
    const c=await p.context().newCDPSession(p);
    const fire=(type,x)=>c.send('Input.dispatchTouchEvent',{type,touchPoints:x==null?[]:[{id:1,x,y:yy}]});
    await fire('touchStart',from);
    for(let i=1;i<=7;i++)await fire('touchMove',from+(to-from)*i/7);
    await fire('touchEnd');await c.detach();
  }else{
    await p.mouse.move(from,yy);await p.mouse.down();await p.mouse.move(to,yy,{steps:10});await p.mouse.up();
  }
  assert.deepEqual(await stops(),[base[1],base[0],...base.slice(2)],'drag order');
  await tap('#undoTrip');assert.deepEqual(await stops(),base);
  await tap('#courseRow [data-stop="0"] .visitStop');
  await wait(()=>!view.fullAtlas&&view.range===57);
  await tap('#refit');await visible();
  await bounds();await proof('snow');
  await tap('#style');await wait(()=>realMix<.01);await proof('snow-ascii');
  await tap('#pauseTrip');await tap('#walkTrip');
  await wait(()=>!view.survey&&currentTour()&&autoWalk);
  const out=await run();
  assert.equal(out.next,1);assert.equal(out.autoWalk,false);assert(out.active);
  await p.reload();await ready(p);assert.equal(await progress(),1);
  assert(await p.evaluate(()=>!!currentTour()&&!autoWalk&&travelLog().course.halt));
  await open();await tap('#pauseTrip');await tap('#walkTrip');
  const done=await run();
  assert.equal(done.next,base.length);assert.equal(done.aim,-1);
  pass(tag+' label, road, reorder, undo, pause, load and continue',done.seen);
  await open();await tap('#guideTrip');
  assert(await p.evaluate(()=>!autoWalk&&!!currentTour()&&!view.survey));
  if(touch)await tap('#touchGuide');else await key('Space');
  await wait(()=>aim<0&&!currentTour());assert.deepEqual(await stops(),base);
  const lengths=[];
  for(let i=0;i<4;i++)for(const area of [false,true,'field']){
    if(i===0&&!area)continue;
    if(touch){
      const [width,height]=[[320,568],[844,390],[390,844],[667,375]][lengths.length%4];
      await p.setViewportSize({width,height});
    }
    await p.evaluate(async([i,a])=>{await change(i,false,false,a)},[i,area]);
    await open();
    assert.equal((await stops()).length,0,'routes belong to one map');
    await tap('#exampleTrip');await visible();
    if(area===true){
      await tap('#levels button:nth-child(3)');
      await wait(()=>view.layer===2);await bounds();await tap('#levels button:first-child');
    }
    await bounds();
    if(i===0||i===3&&area==='field')await proof(i+'-'+area);
    const facts=await p.evaluate(()=>{
      const {shape,dots}=view.planner;
      if(!dots.length||dots.length>1160||!shape.cost)throw Error('incomplete plan');
      return [tripIdea()[0],travelLog().course.stops.length,Math.round(shape.cost),Math.round(shape.climb)];
    });
    if(!touch&&area===true)await key('g');else await tap('#walkTrip');
    const end=await run();
    assert.equal(end.next,facts[1],facts[0]+' should finish');
    assert(!end.active&&!end.autoWalk&&end.aim===-1);
    lengths.push(facts);
  }
  await p.reload();await ready(p);
  const saved=await p.evaluate(()=>chapters.flatMap(ch=>[ch,ch.inner,ch.field]).map(c=>c.course?.stops.length||0));
  assert.equal(saved.filter(Boolean).length,12);
  report[touch?'fingerPlans':'plans']=lengths;
  pass(tag+' dozen maps, floors, guidance, full walks and independent records',saved);
  await p.close();
};

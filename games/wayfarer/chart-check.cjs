// End-to-end chart travel. Use public controls for selection and arrival.
// World projections are read only to choose safe tap coordinates in the 3D view.
'use strict';
const assert=require('node:assert/strict'),path=require('node:path');
module.exports=async function({browser,url,folder,report,pass,touch=false}){
  const viewport=touch?{width:390,height:844}:{width:1420,height:842};
  const p=await browser.newPage({offline:true,viewport,hasTouch:touch,isMobile:touch,deviceScaleFactor:1,acceptDownloads:true});
  const ev=(fn,v)=>p.evaluate(fn,v),wait=(fn,v)=>p.waitForFunction(fn,v);
  const click=selector=>touch?p.locator(selector).tap():p.locator(selector).click();
  const key=k=>p.keyboard.press(k);
  const tag=touch?'chart-touch-':'chart-mouse-';
  const snap=async label=>{
    await ev(async()=>{for(let j=0;j<2;j++){await new Promise(requestAnimationFrame);if(device)await device.queue.onSubmittedWorkDone()}});
    await p.screenshot({path:path.join(folder,tag+label+'.jpg'),type:'jpeg',quality:93});
  };
  const settle=()=>wait(()=>skyChart?.camera&&skyChart.cast===gpu&&skyChart.focus===(skyChart.index<0?0:1)&&
    skyChart.zoom===skyChart.lens&&skyChart.pan.every((v,i)=>v===skyChart.shift[i])&&abs(skyChart.yaw-skyChart.target)<.001&&abs(skyChart.pitch-skyChart.tilt)<.001);
  const choose=async i=>{
    await click('#chartLabels [data-district="'+i+'"]');
    await settle();
    assert.equal(await ev(()=>skyChart.index),i);
  };
  const launch=async()=>{
    await p.goto(url);await wait(()=>typeof dead!=='undefined'&&(dead||document.querySelector('#error').hidden));
    assert.equal(await ev(()=>dead),false);
  };
  p.setDefaultTimeout(35000);
  p.on('console',m=>{if(m.type()==='error')report.errors.push(m.text().slice(0,350))});
  p.on('pageerror',e=>report.errors.push(e.message));
  p.on('request',r=>{if(/^(https?|wss?):/.test(r.url()))report.requests.push(r.url())});
  const play=()=>ev(()=>[region,areaOf(),...hero.p,hero.a,view.distance,view.yaw,view.pitch,travelLog().lit,
    travelLog().seen,travelLog().found,!!view.survey,autoWalk,aim]);
  const open=async()=>{
    if(touch){await click('#satchel');await click('.chartDoor')}else await key('9');
    await settle();
  };
  const aim=async()=>{
    const xy=await ev(()=>{
      const s=skyChart,i=s.index;
      for(const [k,place] of worlds[i].sites.entries()){
        if(!place.action)continue;
        const [x,y]=projectChart(s.camera,chartInWorld(i,place.p)).map(Math.round);
        if(document.elementFromPoint(x,y)?.id!=='chartWindow'||chartHit(x,y)?.j!==k)continue;
        return [x,y,k];
      }
    });
    assert.ok(xy,'No unobscured 3D site');
    const [x,y,j]=xy;
    if(touch)await p.touchscreen.tap(x,y);else await p.mouse.click(x,y);
    await wait(k=>skyChart.site===k,j);
    assert.equal(await p.locator('#chartTarget').innerText(),await ev(k=>worlds[skyChart.index].sites[k].name,j));
    return j;
  };
  const arrived=async(i,k)=>wait(([i,k])=>!skyChart&&!busy&&!foyer.shown&&!book&&region===i&&
    terrain===chapterMap(i,chartLayers[k])&&!!groundAt(terrain,...hero.p),[i,k]);
  const stamps=[];
  try{
    await launch();
    const initial=await ev(()=>JSON.stringify(localStorage));
    await click('#freeRoam');await settle();await snap('overview');
    if(!touch){
      report.labelLayouts=[];
      // Exercise fixed sizes and exact orbital angles without animating
      // 1,728 separate GPU frames. Use the real DOM and CSS each time.
      for(const [width,height] of [[320,568],[390,844],[568,320],[844,390],[768,1024],[500,470],[740,435],[800,592],[1360,800]]){
        await p.setViewportSize({width,height});
        await wait(([w,h])=>innerWidth===w&&innerHeight===h,[width,height]);
        const layouts=await ev(checkLabels);
        assert.equal(layouts.issues,0,width+'x'+height+': '+layouts.qa.join(', '));
        report.labelLayouts.push({width,height,...layouts});
      }
      await p.setViewportSize(viewport);await key('r');await settle();
      pass(tag+'1728 label layouts clear the controls and each other');
    }
    await click('#chartStyle');await wait(()=>realMix===0);await snap('ascii');
    if(!touch){
      const camera=await ev(()=>[skyChart.yaw,skyChart.pitch,skyChart.zoom]);
      const rect=await p.locator('[data-district="0"]').boundingBox();
      await p.mouse.move(rect.x+rect.width*.5,rect.y+rect.height*.5);await p.mouse.down();await p.mouse.move(621,473,{steps:7});await p.mouse.up();
      await p.mouse.wheel(0,-170);await wait(()=>skyChart.zoom>1.183);
      await p.mouse.down({button:'right'});await p.mouse.move(603,488,{steps:3});await p.mouse.up({button:'right'});
      await settle();
      const pose=await ev(()=>[skyChart.yaw,skyChart.pitch,skyChart.zoom,...skyChart.pan,...skyChart.shift]);

      assert.ok(absDiff(pose[0],camera[0])>.3&&absDiff(pose[1],camera[1])>.08&&pose[3]<-12&&pose[4]>6);
      await snap('frame');await key('r');await settle();
    }else{
      const cd=await p.context().newCDPSession(p);
      const move=(type,coords)=>cd.send('Input.dispatchTouchEvent',{type,touchPoints:coords.map(([x,y],id)=>({x,y,id}))});
      await move('touchStart',[[128,393],[252,466]]);
      await move('touchMove',[[105,342],[307,489]]);
      await move('touchEnd',[]);await cd.detach();
      await wait(()=>skyChart.zoom>1.24);
      assert.ok(await ev(()=>skyChart.pan[0]>6&&skyChart.pan[1]<-7&&skyChart.index===-1));
      await click('#chartReset');await settle();
    }
    await click('#chartStyle');await wait(()=>realMix===1);
    // The tree canopy is directly above the library and far from the
    // nearest ground-level lamp. The actual model should be selectable.
    const [x,y]=await ev(()=>{
      const canopy=worlds[1].sites[19].p.slice();
      canopy[1]+=62;
      return projectChart(skyChart.camera,chartInWorld(1,canopy)).map(Math.round);
    });
    assert.equal(await ev(([x,y])=>document.elementFromPoint(x,y)?.id,[x,y]),'chartWindow');
    if(touch)await p.touchscreen.tap(x,y);else await p.mouse.click(x,y);
    await settle();assert.equal(await ev(()=>skyChart.index),1);
    await snap('grove');
    if(!touch){
      for(let j=0;j<7;j++)await key('=');
      await settle();
      await key(']');await settle();
      assert.equal(await ev(()=>skyChart.site),0);
      const pin=await p.locator('#chartTarget').boundingBox();
      assert.ok(pin&&pin.y>45&&pin.x>=0&&pin.y+pin.height<viewport.height&&pin.x+pin.width<viewport.width,JSON.stringify(pin));
      await key('[');await settle();
      assert.equal(await ev(()=>skyChart.site),29);
    }
    await click('#chartAcross');await settle();
    await click('#chartBack');
    assert.equal(await ev(()=>JSON.stringify(localStorage)),initial);
    assert.equal(await ev(()=>foyer.shown&&book==='title'&&!skyChart),true);
    pass(tag+'title, rotate, pan, zoom, modes, cancel preserves storage');
    await click('#freeRoam');await settle();await choose(0);
    const start=await aim();
    await snap('snow');await click('#chartTarget');await arrived(0,0);
    assert.equal(await ev(()=>zone),start);
    await key('e');await wait(i=>has(chapters[0].lit,i),start);
    await key('f');await wait(()=>view.fp>.99);
    const pose=await play();
    await open();await choose(2);await snap('city');
    if(!touch){
      const old=await ev(async()=>{
        const old=device;if(!old)return false;
        old.destroy();await old.lost;await reconnecting;
        return old!==device;
      });
      assert.equal(old,true,'WebGPU chart device rebind');
      await settle();await wait(()=>chartGPU.owner===gpu&&skyChart.cast===gpu);
      assert.equal(await ev(()=>skyChart.index),2);
      await key('h');await wait(()=>document.querySelector('#skyChart').classList.contains('quiet'));
      const dl=p.waitForEvent('download');
      await key('x');const file=await dl;
      assert.match(file.suggestedFilename(),/四境星图.*\.png$/);
      await key('h');await wait(()=>!skyChart.quiet);
    }
    await click('#chartBack');assert.deepEqual(await play(),pose);
    pass(tag+'site picking, exact return and camera preservation');
    for(let i=0;i<4;i++){
      for(let k=0;k<3;k++){
        await open();await choose(i);
        let expected=-1;
        if(k===0)expected=await aim();
        if(i===3&&k===0)await snap('air');
        await click('#chartAreas button:nth-child('+(k+1)+')');await arrived(i,k);
        if(k===0)assert.equal(await ev(()=>zone),expected);
        stamps.push(await ev(()=>({where:terrain.name||names[region],position:[...hero.p],on:bitCount(chapters[0].lit)})));
        assert.equal(stamps.at(-1).on,1);
      }
    }
    assert.equal(new Set(stamps.map(s=>s.where)).size,12);
    const last=await play();
    await launch();await click('#startGame');await arrived(3,2);assert.deepEqual(await play(),last);
    await open();await choose(0);
    if(touch)await click('#chartMap');else await key('m');
    await wait(()=>!skyChart&&!busy&&view.survey&&view.blend>.98);
    assert.equal(await ev(()=>region),0);await snap('survey');
    report[touch?'chartTouch':'chartMouse']=stamps;
    pass(tag+'four surfaces, four vaults, four fields, progress, reload and map handoff');
  }finally{await p.close()}
};
function absDiff(a,b){return Math.abs(a-b)}

function checkLabels(){
  const s={...skyChart,pan:[0,0]},qa=[];
  let n=0,issues=0;
  const id=x=>x.id||x.innerText.slice(0,2);
  const selector='.chartBand button,.chartBand h2,#chartLabels button,#chartNote';
  for(const zoom of [.58,1,1.7,2.82])for(const pitch of [.118,skyLayout().angle,.98,1.4])for(let j=0;j<12;j++){
    const yaw=Math.PI*j/6;
    s.camera=chartCamera({...s,yaw,pitch,zoom});chartLabels(s);
    const buttons=[...document.querySelectorAll(selector)].filter(el=>el.getClientRects().length);
    const conflicts=[],boxes=buttons.map(x=>x.getBoundingClientRect());
    n++;
    for(const [i,b] of boxes.entries()){
      if(b.left<-.1||b.top<-.1||b.right>innerWidth+.1||b.bottom>innerHeight+.1)conflicts.push(id(buttons[i])+' edge');
      for(let k=i+1;k<boxes.length;k++){
        const r=boxes[k];
        if(r.left+1<b.right&&r.right-1>b.left&&r.top+1<b.bottom&&r.bottom-1>b.top)
          conflicts.push(id(buttons[i])+'/'+id(buttons[k]));
      }
    }
    if(conflicts.length){issues++;for(const issue of conflicts)if(!qa.includes(issue))qa.push(issue)}
  }
  skyChart.labelPose=null;chartLabels(skyChart);
  return {n,issues,qa:qa.slice(0,5)}
}

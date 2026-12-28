// Rehearse a complete journey in a disposable local profile. Time is
// advanced in small simulation steps between stops. Collection and
// photographs still go through the normal interactions and render passes.
const assert=require('node:assert/strict');
const path=require('node:path');
module.exports=async function trips({launchPage,report,ready,pass,folder}){
  const p=await launchPage();
  const wait=fn=>p.waitForFunction(fn,null,{timeout:14000});
  const press=k=>p.keyboard.press(k);
  const capture=async name=>{
    await p.evaluate(async()=>{render();await device.queue.onSubmittedWorkDone()});
    await p.screenshot({path:path.join(folder,'lamp-'+name+'.jpg'),type:'jpeg',quality:92});
  };
  await p.locator('#count').click();
  await wait(()=>book==='journey'&&lampPose?.masks?.length===4);
  const stopped=await p.evaluate(()=>[clock,hero.p,view.yaw,view.pitch,travelLog().lit]);
  const checkFace=async i=>{
    await p.waitForFunction(n=>lampPose.side===n&&abs(lampPose.yaw-lampPose.direction)<.007,i);
    assert.equal(await p.locator('.itinerary .regions button.selected').innerText(),
      ['星落雪岭','灯芯古森','日轮古城','云帆群岛'][i]);
    assert.equal(await p.locator('.lamp-paths button').count(),8);
  };
  const clickJewel=async k=>{
    const point=await p.evaluate(k=>{
      // Independent front elevation of the jewel arc in model units.
      const b=$('#turntable').getBoundingClientRect();
      const scale=min(b.height/282,b.width/164)*lampPose.scale;
      const yaw=lampPose.yaw+lampPose.side*PI*.5+(options.still?0:.043*sin(lampPose.clock*.64));
      const tilt=lampPose.tilt,x=(k-3.5)*8.304,y=-50.08-6.73*(x/29.064)**2;
      const z=49.04*cos(yaw)-x*sin(yaw);
      const size=scale*646/(646-z*cos(tilt)-y*sin(tilt));
      return [b.x+b.width*.5+(x*cos(yaw)+49.04*sin(yaw))*size,
        b.y+b.height*.5-(y*cos(tilt)-z*sin(tilt))*size];
    },k);
    await p.mouse.click(...point);
    assert.equal(await p.evaluate(()=>lampPose.active),k,'click wrong jewel '+k);
  };
  await checkFace(0);
  await capture('snow');
  for(const k of [7,6,5,4,3,2,1,0])await clickJewel(k);
  const glass=p.locator('#turntable'),box=await glass.boundingBox();
  const x=box.x+.66*box.width,y=box.y+.5*box.height;
  await p.mouse.move(x,y);await p.mouse.down();
  await p.mouse.move(x-box.width*.42,y-32,{steps:7});await p.mouse.up();
  await checkFace(1);
  await p.mouse.wheel(0,-192);
  await wait(()=>lampPose.scale>1.36);
  await press('t');await wait(()=>realMix===0);
  await capture('leaves-ink');
  await wait(()=>abs(lampPose.scale-lampPose.zoom)<.009);
  for(const k of [7,0,4])await clickJewel(k);
  pass('all eight 3D jewels picked and zoomed ASCII endpoints selected');
  await press('3');await checkFace(2);
  await press('ArrowRight');await checkFace(3);
  await press('t');await wait(()=>realMix===1);
  await p.locator('.lamp-view .enlarge').click();
  await wait(()=>!!$('.close-lamp'));
  await capture('ship');
  await press('Escape');await wait(()=>book==='journey'&&!$('.close-lamp'));
  assert.deepEqual(await p.evaluate(()=>[clock,hero.p,view.yaw,view.pitch,travelLog().lit]),stopped);
  await p.evaluate(async()=>{
    const old=device;
    old.destroy();await old.lost;await reconnecting;
    if(dead||device===old||book!=='journey'||lampPose.side!==3)throw Error('lamp reset');
  });
  await capture('restored');
  await p.locator('.lamp-paths button').nth(3).click();await p.locator('.lamp-actions .locate').click();
  await wait(()=>!busy&&region===3&&terrain.inside&&view.survey&&picked>=0);
  assert.equal(await p.evaluate(()=>!!terrain.sites[picked].action),true);
  await press('0');await checkFace(3);
  await press('1');await checkFace(0);
  await p.locator('.lamp-paths button').nth(1).click();
  await p.locator('.lamp-actions .mark').click();
  await wait(()=>!busy&&region===0&&aim===terrain.dial?.site&&!view.survey&&!autoWalk);
  await press('0');await checkFace(0);await p.locator('.lamp-paths button').nth(6).click();
  await p.locator('.lamp-actions .read-notes').click();
  await wait(()=>book==='journal'&&$('.readTale')?.getAttribute('aria-pressed')==='true');
  await press('j');
  pass('turntable gestures, camera freeze, ASCII, restored GPU, cross-world atlas, directions and journal');
  const summary=[];
  for(let i=0;i<4;i++){
    for(const task of [0,1,2,3,4,5,6,7]){
      const result=await p.evaluate(async([i,k])=>{
        const events=[];
        const check=(ok,note)=>{if(!ok)throw Error(names[i]+' #'+k+': '+note+' (position '+hero.p+' waypoint '+waypoint+' aim '+aim+')')};
        const advance=(sec,continuing=()=>true)=>{
          const steps=Math.ceil(sec*50);
          for(let step=0;step<steps&&continuing();step++){tick(.02)}
        };
        for(let n=0;n<14;n++){
          showPanel('journey',i,k);
          const task=nextEntries(i)[k];
          check(lampPose.active===k,'selected entry changed');
          if(task.complete)break;
          const entry=$('.lamp-actions .primary');
          check(Number(entry.dataset.destination)===task.id,'destination mismatch');
          await entry.onclick();
          check(terrain===task.world&&!dead&&!busy&&!book,'unexpected destination scene');
          if(k===6){
            advance(175,()=>travelLog().found!==3);
            check(travelLog().found===3,'guide did not finish');
          }else{
            advance(210,()=>autoWalk);
            check(!autoWalk,'still walking');
            check(waypoint===task.id,'cannot interact at '+task.focus);
            if(!desk&&!instrument&&!photo&&!view.watch?.court&&!has(travelLog().lit,waypoint))command('e');
            if(k===1){
              check(instrument,'no instrument');advance(.91);
              for(let m=0;m<3;m++){command(' ');advance(.73)}
              advance(1.6);check(chapters[i].revealed,'missing daylight');
              command('e');advance(.91);
            }else if(k===7){
              check(view.watch?.court&&!view.watch.awake,'not at the three rings');advance(1.2);
              for(let n=0;n<2;n++){command(' ');advance(.73)}
              advance(2.43);check(view.watch.awake&&chapters[i].unfolded,'missing awakening');
              command('e');advance(.92);
            }else if(k===4){
              check(photo?.subject?.id===task.id,'no subject');
              command(' ');command('enter');
              realMix=Number(realistic);render();await device.queue.onSubmittedWorkDone();
              check(!photo&&prints[i][task.id]?.src,'missed photograph');
            }else if(k===5){
              check(desk,'no letter');advance(.78);
              command('enter');advance(8);
              check(travelLog().letter,'empty mailbox');
              command('e');advance(.82);
            }
          }
          const tally=journeyTally(i)[k];
          check(tally[0]>task.done,'progress failed');
          events.push([task.id,tally[0]]);
        }
        check(faceMask(i)&(1<<k),'jewel still dark');
        check(lampPose.masks[i]&(1<<k),'lamp is stale');
        closePanel();
        return events;
      },[i,task]);
      summary.push({region:i,task,events:result});
    }
    assert.equal(await p.evaluate(i=>faceMask(i),i),255);
    await press('0');await checkFace(i);await capture('complete-'+i);
    if(i===3){await press('t');await wait(()=>realMix===0);await capture('complete-ink')}
    await press('0');await wait(()=>!book);
    pass('eight completed pursuits and four-sided lantern',i+1);
  }
  report.journey=summary;
  assert.equal(summary.reduce((s,row)=>s+row.events.length,0),84);
  await p.reload();await ready(p);await press('0');
  assert.deepEqual(await p.evaluate(()=>lampPose.masks),[255,255,255,255]);
  assert.equal(await p.locator('.lamp-paths .lit').count(),8);
  await capture('reloaded');
  for(const k of [6,5,4,2,7,3,1,0]){
    await p.locator('.lamp-paths button').nth(k).click();
    await p.locator('.lamp-actions .primary').click();
    if(k===7){
      await wait(()=>view.watch?.court&&view.watch.awake);
      await press('Escape');await wait(()=>!view.watch);
    }else if(k>=4||k===2){
      await wait(()=>book==='journal');
      if(k===6)assert.match(await p.locator('.proof').innerText(),/追风的耳朵/);
      if(k===5)assert.equal(await p.locator('.readLetter').getAttribute('aria-pressed'),'true');
    }else if(k===3){
      await wait(()=>!!terrain.inside&&!!view.watch);
    }else if(k===1){
      await wait(()=>instrument?.done);
      await press('Escape');await wait(()=>!instrument);
    }else await wait(()=>!!view.watch?.sky);
    await press('0');await checkFace(3);
  }
  await p.close();
  pass('all 32 jewels after reload, 84 stops and eight replays');

  const phone=await launchPage({hasTouch:true,isMobile:true,viewport:{width:390,height:844}});
  await phone.locator('#journal').tap();
  await phone.locator('.folio-top button').filter({hasText:'旅程'}).tap();
  await phone.waitForFunction(()=>book==='journey');
  const cdp=await phone.context().newCDPSession(phone);
  const send=(type,touchPoints)=>cdp.send('Input.dispatchTouchEvent',{type,touchPoints});
  const tap=(x,y,id)=>({x,y,id});
  const r=await phone.locator('#turntable').boundingBox();
  const u=r.x+.72*r.width,v=r.y+.44*r.height;
  await send('touchStart',[tap(u,v,1)]);
  await send('touchMove',[tap(u-116,v+5,1)]);
  await send('touchEnd',[]);
  await phone.waitForFunction(()=>lampPose.side===1);
  await send('touchStart',[tap(u-91,v,2),tap(u-43,v,3)]);
  await send('touchMove',[tap(u-114,v,2),tap(u-13,v,3)]);
  await send('touchEnd',[]);
  await phone.waitForFunction(()=>lampPose.scale>1.6);
  for(const [width,height] of [[390,844],[320,568],[844,390],[740,540],[1024,768]]){
    await phone.setViewportSize({width,height});
    await phone.waitForFunction(w=>innerWidth===w,width);
    await phone.evaluate(()=>{refreshScene=true});
    const overflow=await phone.evaluate(()=>$('#panel').scrollWidth-$('#panel').clientWidth);
    assert(overflow<=1,'horizontal scroll '+width+'px by '+overflow);
    await phone.screenshot({path:path.join(folder,'lamp-mobile-'+width+'.jpg')});
  }
  await phone.setViewportSize({width:320,height:568});
  await phone.locator('.lamp-paths button').last().tap();
  await phone.locator('.lamp-actions .locate').tap();
  await phone.waitForFunction(()=>!busy&&region===1&&view.survey&&picked===terrain.court?.site);
  await phone.locator('#journal').tap();
  await phone.locator('.folio-top button').filter({hasText:'旅程'}).tap();
  await phone.locator('.lamp-paths button').nth(6).tap();
  await phone.locator('.lamp-actions .primary').tap();
  await phone.waitForFunction(()=>!busy&&region===1&&terrain.open&&view.mate.mode==='trace'&&view.mate.cruise);
  await phone.close();
  pass('touch turn, pinch, narrow and landscape viewports, guide launch');
};

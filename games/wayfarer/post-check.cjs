// Start with an empty journal and carry the four actual workshop letters.
// The player and guide share the normal outdoor navigation. We fast-forward
// only the walking steps, never grant an item or set a receipt flag.
const assert=require('node:assert/strict');
const path=require('node:path');
module.exports=async function checkPost({launchPage,ready,pass,report,folder,touch=false}){
  const viewport=touch?{width:390,height:844}:{width:1440,height:810};
  const p=await launchPage({hasTouch:touch,isMobile:touch,viewport});
  const wait=fn=>p.waitForFunction(fn,null,{timeout:18000});
  const key=k=>p.keyboard.press(k);
  const click=sel=>touch?p.locator(sel).tap():p.locator(sel).click();
  const prefix=touch?'finger-post':'post';
  const capture=async name=>{
    await p.evaluate(async()=>{render();await device.queue.onSubmittedWorkDone()});
    await p.screenshot({path:path.join(folder,prefix+'-'+name+'.jpg'),type:'jpeg',quality:92});
  };
  const deliveries=[];
  await p.evaluate(async()=>{
    await change(0,false,false,'field');
    visit(terrain.shelter.id);
    for(let j=0;j<152;j++)tick(.01);
  });
  await wait(()=>nearHost()&&!$('#askHost').hidden);
  assert.equal(await p.evaluate(()=>mailBits()),0);
  await click('#askHost');await wait(()=>talk?.fade===1);
  await click('#chatPrimary');await wait(()=>talk?.page==='story');
  await capture('fire');
  await click('#chatTask');
  for(let i=0;i<4;i++){
    await wait(()=>desk?.opacity===1&&!desk.closing);
    assert.equal(await p.evaluate(()=>region),i);
    if(touch){
      const hold=p.locator('#deskHold'),box=await hold.boundingBox();
      const cdp=await p.context().newCDPSession(p);
      const send=(type,touchPoints)=>cdp.send('Input.dispatchTouchEvent',{type,touchPoints});
      await send('touchStart',[{x:box.x+box.width*.5,y:box.y+box.height*.5,id:1}]);
      await wait(()=>desk?.finished!=null);
      await send('touchEnd',[]);await cdp.detach();
    }else{
      await key('Enter');await wait(()=>desk?.finished!=null);
    }
    assert.equal(await p.evaluate(()=>!!travelLog().letter&&!travelLog().delivered),true);
    await capture('letter-'+i);
    if(i===1){
      await click('#letter [data-desk="e"]');await wait(()=>!desk);
      await key('q');await wait(()=>book==='journal');
      await click('.readLetter');await capture('album');
      await click('.run-post');
    }else await click('#sendOn');
    const dest=(i+1)%4;
    await p.waitForFunction(n=>!busy&&region===n&&terrain.open&&!desk,dest);
    const walk=await p.evaluate(()=>{
      if(talk)return 0;
      let t=0;
      while(autoWalk&&t<190){tick(.02);t+=.02}
      if(!nearHost()||autoWalk)throw Error('short of '+letters[region].title+': '+hero.p);
      for(let i=0;i<65;i++)tick(.02);
      return +t.toFixed(2);
    });
    if(!await p.evaluate(()=>!!talk)){
      await wait(()=>!$('#askHost').hidden);
      await capture('arrival-'+dest);
      if(touch||i===1)await click('#askHost');else await key('Enter');
    }
    await wait(()=>talk?.page==='hello'&&talk?.fade===1);
    assert.equal(await p.locator('#chatPrimary').getAttribute('data-do'),'deliver');
    const here=await p.evaluate(()=>hero.p);
    if(touch){
      for(const [width,height] of [[320,568],[844,390],[390,844]]){
        await p.setViewportSize({width,height});
        await p.waitForFunction(w=>innerWidth===w,width);
        const layout=await p.evaluate(()=>Array.from($('#chat').querySelectorAll('button:not([hidden]),p,.chat-name')).map(a=>{
          const h=a.getBoundingClientRect();
          return [h.left,h.top,h.right,h.bottom];
        }));
        for(const [x,y,r,b] of layout)assert(x>-.5&&y>-.5&&r<=width+.5&&b<=height+.5,'overflow '+width+' '+layout);
        await capture('keeper-'+dest+'-'+width);
      }
    }else await capture('keeper-'+dest);
    await click('#chatMode');await wait(()=>!realistic&&realMix===0);
    await capture('ink-'+dest);await click('#chatMode');await wait(()=>realMix===1);
    if(i===0&&!touch){
      await key('Shift+Tab');assert.equal(await p.evaluate(()=>document.activeElement.id),'chatTask');
      await key('Tab');assert.equal(await p.evaluate(()=>document.activeElement.id),'chatMode');
      await p.mouse.move(469,325);await p.mouse.down();await p.mouse.move(584,397);await p.mouse.up();
      await p.mouse.wheel(0,-127);
      await wait(()=>talk.yaw<-.1&&talk.zoom>1.03);
      assert.equal(await p.evaluate(()=>touching),false);
      await key('r');await wait(()=>talk.zoom===1&&talk.yaw===0);
      await click('#chatMode');await wait(()=>realMix===0);await click('#chatMode');await wait(()=>realMix===1);
      await key('Enter');await wait(()=>talk?.page==='passing');
      await key('Escape');await wait(()=>!talk);
      assert.equal(await p.evaluate(()=>mailBits()),0);
      await key('Enter');await wait(()=>talk?.fade===1);
    }
    await click('#chatPrimary');await wait(()=>talk?.page==='passing'&&clock-talk.pass>.57);
    await capture('inflight-'+dest);
    await wait(()=>talk?.page==='reply');
    assert.deepEqual(await p.evaluate(()=>hero.p),here);
    assert.equal(await p.evaluate(()=>mailBits()),(2<<i)-1);
    await capture('receipt-'+dest);
    deliveries.push({from:i,to:dest,walk,reply:await p.locator('#chatText').innerText()});
    if(i<3)await click('#chatTask');
    else{
      await click('#chatPrimary');await wait(()=>talk?.page==='end');
      await capture('all');
      await click('#chatExit');await wait(()=>!talk);
    }
    pass(prefix+' letter, response and wing marking',i+1);
  }
  assert(deliveries.filter(e=>e.walk>0).length>=3);
  report[touch?'touchMail':'mail']=deliveries;
  await p.reload();await ready(p);
  assert.equal(await p.evaluate(()=>mailBits()),15);
  await click('#askHost');await wait(()=>talk?.fade===1);
  await click('#chatReceipt');await wait(()=>talk?.page==='reply');
  assert.equal(await p.locator('#chatText').innerText(),deliveries.at(-1).reply);
  await click('#chatExit');await wait(()=>!talk);
  const restored=await p.evaluate(()=>{
    const data=snapshot(),imported=validProfile(data,true);
    const count=s=>s.chapters.filter(ch=>ch.field.delivered).length;
    for(const ch of data.chapters)delete ch.field.delivered;
    const earlier=validProfile(data,true);
    data.chapters[0].field.letter=false;
    data.chapters[0].field.delivered=true;
    const inconsistent=validProfile(data,true);
    return [count(imported),count(earlier),count(inconsistent)];
  });
  assert.deepEqual(restored,[4,0,0]);
  await key('o');await wait(()=>!busy&&!terrain.open);
  await key('r');await key('z');await wait(()=>scout?.phase>.99);
  await p.evaluate(()=>{
    keys.add(' ');for(let n=0;n<275;n++)tick(.01);keys.clear();
    scout.range=4.13;scout.tilt=.724;
    for(let n=0;n<131;n++)tick(.01);
    render();
  });
  assert.equal(await p.evaluate(()=>bits[mateStart+32]),15);
  await capture('courier');
  await key('t');await wait(()=>realMix===0);await capture('courier-ink');
  await p.close();pass(prefix+' old and current profiles, replay, four quills in both modes');
};

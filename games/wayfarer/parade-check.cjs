const fs=require('node:fs');
const path=require('node:path');
const assert=require('node:assert/strict');

module.exports=async function checkParade({launchPage,ready,report,folder,pass,touch=false}){
  const p=await launchPage({hasTouch:touch,isMobile:touch,viewport:touch?{width:390,height:844}:{width:1440,height:810}});
  const wait=(fn,arg)=>p.waitForFunction(fn,arg,{timeout:26000});
  const key=k=>p.keyboard.press(k);
  const tap=selector=>touch?p.locator(selector).tap():p.locator(selector).click();
  const tag=touch?'finger-lamp':'brush-lamp';
  async function picture(name){
    await p.evaluate(async()=>{render();await device.queue.onSubmittedWorkDone()});
    await p.screenshot({path:path.join(folder,tag+'-'+name+'.jpg'),type:'jpeg',quality:94});
  }
  const penShape=[[.16,.7],[.33,.38],[.52,.62],[.68,.26],[.87,.69]];
  async function drag(line){
    if(touch){
      const session=await p.context().newCDPSession(p);
      const send=(type,q)=>session.send('Input.dispatchTouchEvent',{type,
        touchPoints:q?[{id:1,x:q[0],y:q[1],radiusX:1,radiusY:1}]:[]});
      await send('touchStart',line[0]);
      for(let i=1;i<line.length;i++){
        const [x,y]=line[i-1],[u,v]=line[i];
        for(let j=1;j<=5;j++)await send('touchMove',[x+(u-x)*j/5,y+(v-y)*j/5]);
      }
      await send('touchEnd');await session.detach();
    }else{
      await p.mouse.move(...line[0]);await p.mouse.down();
      for(const q of line.slice(1))await p.mouse.move(...q,{steps:5});
      await p.mouse.up();
    }
  }
  async function entry(){
    if(touch){
      await tap('#atlas');await wait(()=>view.survey&&view.blend>.996);
      await tap('#openFair');
    }else await key('8');
    await wait(()=>festival?.window&&!festival.dirty&&!busy&&!$('#skyFair').hidden);
  }
  async function layout(){
    const missed=await p.evaluate(()=>{
      const bad=[];
      if($('#ui').getClientRects().length||$('#other').getClientRects().length)bad.push('old controls under the light');
      for(const el of document.querySelectorAll('#skyFair button')){
        if(el.disabled||!el.getClientRects().length)continue;
        const b=el.getBoundingClientRect();
        const x=b.x+b.width/2,y=b.y+b.height/2;
        if(b.left<-.1||b.right>innerWidth+.1||b.top<0||b.bottom>innerHeight+.1||
            !el.contains(document.elementFromPoint(x,y)))bad.push(el.outerHTML);
      }
      return bad;
    });
    assert.deepEqual(missed,[]);
  }
  const facts=[];
  for(let i=0;i<4;i++){
    const from=[false,true,'field',false][i];
    if(touch){
      const [width,height]=[[390,844],[844,390],[320,568],[667,375]][i];
      await p.setViewportSize({width,height});
    }
    if(i)await p.evaluate(async([id,area])=>{await change(id,false,false,area)},[i,from]);
    const before=await p.evaluate(()=>[region,areaOf(),hero.p.slice(),view.yaw,view.distance]);
    await entry();await layout();
    assert.equal(await p.evaluate(()=>festival.sheet.print),i);
    assert(await p.evaluate(()=>!!festival.mask.find(v=>v>12)));
    if(i===0||i===3)await picture('paper-'+i);
    await tap('#fairClear');await wait(()=>!festival.dirty);
    assert(await p.evaluate(()=>festival.mask.every(v=>v===0)));
    const paper=await p.evaluate(()=>festival.window);
    const stroke=penShape.map(([x,y])=>[paper.left+paper.size*x,paper.top+paper.size*y]);
    await drag(stroke);
    await wait(()=>!festival.dirty&&festival.sheet.strokes.length===1);
    const result=await p.evaluate(()=>{
      const row=festival.sheet.strokes[0],bits=festival.mask.filter(v=>v>75).length;
      return [row.length,bits,row.slice(0,2),row.slice(-3,-1),snapshot().inside,snapshot().open];
    });
    assert(result[0]>=12&&result[1]>3000&&result[1]<38000,JSON.stringify(result));
    assert.equal(result[4],from===true);assert.equal(result[5],from==='field');
    for(const [which,n] of [[2,0],[3,4]]){
      for(const k of [0,1])assert(Math.abs(result[which][k]-1023*penShape[n][k])<21);
    }
    await tap('#fairUndo');await wait(()=>!festival.sheet.strokes.length);
    await drag(stroke);await wait(()=>!festival.dirty&&festival.sheet.strokes.length===1);
    await tap('#dyes button:nth-child(5)');
    if(i===0||i===2)await picture('ink-'+i);
    await tap('#fairMode');await wait(()=>realMix===+realistic);
    if(i===0||i===2)await picture('second-'+i);
    if(!i&&!touch){
      await p.evaluate(async()=>{
        const last=device;
        last.destroy();await last.lost;await reconnecting;
        if(device===last||dead)throw Error('lost lantern');
      });
      await wait(()=>!busy&&!festival.dirty&&festival.sheet.strokes.length===1);
      assert(await p.evaluate(()=>festival.mask.some(v=>v>200)));
    }
    if(touch)await tap('#letGo');else await key('Space');
    await wait(()=>festival.air&&festival.t>.25);
    await p.evaluate(()=>{for(let j=0;j<446;j++)tick(.02)});
    await tap('#fairPause');await wait(()=>festival.hold);
    await layout();await picture('inflight-'+i);
    const pose=await p.evaluate(()=>[clock,festival.t,festival.lamp.main.slice(),festival.rot,festival.range]);
    const w=p.viewportSize();
    await drag([[.33*w.width,.42*w.height],[.51*w.width,.54*w.height]]);
    await wait(r=>Math.abs(festival.rot-r)>.19,pose[3]);
    await tap('#fairLens');await wait(r=>festival.range>r*2,pose[4]);
    assert(await p.evaluate(a=>clock===a[0]&&festival.t===a[1]&&length3(festival.lamp.main,a[2])<.0001,pose));
    await tap('#fairPause');await wait(()=>!festival.hold);
    if(touch){
      const c=await p.context().newCDPSession(p);
      const send=(type,positions=[])=>c.send('Input.dispatchTouchEvent',{type,
        touchPoints:positions.map(([x,y],j)=>({id:j+1,x:x*w.width,y:y*w.height}))});
      await send('touchStart',[[.32,.43],[.6,.47]]);
      await send('touchMove',[[.27,.52],[.74,.55]]);await send('touchEnd');await c.detach();
      await wait(()=>hypot(...festival.offset)>.6&&festival.zoomAim<3.71);
    }else{
      await p.keyboard.down('d');await wait(()=>hypot(...festival.offset)>.43);await p.keyboard.up('d');
    }
    if(i===0){
      const pending=p.waitForEvent('download');
      await tap('#skyFair [data-fair=x]');
      const f=await pending;
      assert(f.suggestedFilename().includes('雪岭飞灯'));
      assert(fs.readFileSync(await f.path()).length>34000);
      await tap('#skyFair [data-fair=h]');await wait(()=>$('#skyFair').classList.contains('quiet'));
      if(touch)await p.touchscreen.tap(w.width/2,w.height/2);else await key('h');
      await wait(()=>!$('#skyFair').classList.contains('quiet'));
    }
    await tap('#airTools [data-fair=r]');await wait(()=>!festival.air);
    assert(await p.evaluate(()=>festival.sheet.flown&&festival.sheet.strokes.length===1&&festival.sheet.tint===4));
    if(i===2){
      await p.reload();await ready(p);
    }else{
      await tap('#fairClose');await wait(a=>!busy&&!festival&&areaOf()===a,from);
      if(touch){await wait(()=>view.survey);await tap('#atlas');await wait(()=>view.blend<.01)}
    }
    const after=await p.evaluate(()=>[region,areaOf(),hero.p.slice(),view.yaw,view.distance]);
    assert.equal(before[0],after[0]);assert.equal(before[1],after[1]);
    assert(Math.hypot(...before[2].map((v,j)=>v-after[2][j]))<.025);
    assert(Math.abs(before[3]-after[3])<.003&&Math.abs(before[4]-after[4])<.003);
    facts.push({world:i,points:result[0]/3,ink:result[1],from});
    pass(tag+' draw, launch, orbit, steer, hold, return',i);
  }
  await p.reload();await ready(p);
  const count=await p.evaluate(()=>chapters.filter(c=>c.silk?.flown&&c.silk.tint===4&&c.silk.strokes.length===1).length);
  assert.equal(count,4);
  report[touch?'fingerSilk':'silk']=facts;
  pass(tag+' four drawings on reload');
  await p.close();
};

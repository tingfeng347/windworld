// Measure the exported folios in a temporary browser profile, including an
// actual trip through the journal. The game file and the user's saves stay untouched.
'use strict';
const assert=require('node:assert/strict'),path=require('node:path'),fs=require('node:fs');
const {pathToFileURL}=require('node:url'),crypto=require('node:crypto');
const root=path.resolve(__dirname,'../..'),build=path.join(root,'build/wayfarer');
const driver=require(require.resolve('playwright-core',{paths:[build,__dirname]}));
const [file=path.join(root,'out/wayfarer/index.html'),channel='chrome',folder=path.join(build,'folios-'+channel)]=process.argv.slice(2);
const game=path.resolve(file),out=path.resolve(folder);
const report={sha256:crypto.createHash('sha256').update(fs.readFileSync(game)).digest('hex'),channel,
  checks:[],sizes:[],errors:[],requests:[]};
const pass=name=>{report.checks.push(name);console.log('OK',name)};
fs.mkdirSync(out,{recursive:true});

// Measure nested scroll areas too. The outer viewport alone cannot detect
// an action bar sliding below an overflow clip.
function measurePages({touch,side}){
  document.documentElement.classList.toggle('touch',touch);
  const result={width:innerWidth,height:innerHeight,side,touch,issues:[]};
  const el=s=>document.querySelector(s),box=s=>el(s).getBoundingClientRect();
  const top='.folio-top',issues=result.issues;
  let page;
  function check(ok,reason){if(!ok)issues.push(page+' '+reason)}
  function available(selector){
    for(const b of document.querySelectorAll(selector)){
      if(!b.getClientRects().length)continue;
      const r=b.getBoundingClientRect(),hit=document.elementFromPoint(r.x+r.width/2,r.y+r.height/2);
      check(b.contains(hit),b.innerText+' is occluded');
    }
  }
  function inside(selector){
    const r=box(selector),safe=box('#panel');
    check(r.width>0&&r.height>0&&r.left>=safe.left-1&&r.right<=safe.right+1&&
      r.top>=safe.top-1&&r.bottom<=safe.bottom+1,selector+' outside viewport');
  }
  for(page of ['lights','all','todo','vault','album','settings','help','journey']){
    const kind=['settings','help','journey'].includes(page)?page:'journal';
    showPanel(kind,side,-1,kind==='journal'?page:'lights');
    const bar=box(top);
    check(bar.width>innerWidth*.9&&bar.top<innerHeight*.05,'margins');
    check(el('#panel').scrollTop===0&&el('#panel').scrollHeight<=innerHeight+1,'outer scroll');
    for(const s of ['#panel','.folio',top,'.spread','.leaf','.folder','.notes','.itinerary','.page-lamp','.lamp-bar']){
      const n=el(s);if(n)check(n.scrollWidth<=n.clientWidth+1,s+' horizontal overflow '+(n.scrollWidth-n.clientWidth));
    }
    available('.folio-top button,.regions button,.catalog button');
    if(page==='settings'||page==='help')continue;
    if(page==='journey'){
      inside('.lamp-glass');inside('.lamp-actions');available('.lamp-bar button,.lamp-actions button');
      // A wrapped hint or a longer animal name must leave the actions usable.
      for(const row of document.querySelectorAll('.lamp-paths button')){
        row.click();
        check(row.classList.contains('chosen'),'journey selection');
        inside('.lamp-actions');
        available('.lamp-paths .chosen,.lamp-actions button');
      }
      continue;
    }
    inside('.drawing .frame');inside('.page-actions');available('.page-actions button,.compass-open');
    check(box('.folder .read').bottom<=box('.regions').top+1||box('.folder').right<=box('.regions').left+1||
      page==='album','map text overlaps tabs');
    if(page==='album'){
      inside('.proof');available('.contact button,.pictureRoute button,.pictureRoute select');
      continue;
    }
    const list=el('.notes'),viewport=box('.notes');
    if(page==='lights'){
      result.inset=Math.round(bar.left);result.map=Math.round(box('.drawing .frame').width);
      result.footer=Math.round(innerHeight-box('.page-actions').bottom);
      result.visible=[...list.children].filter(n=>n.getBoundingClientRect().bottom<=viewport.bottom+1&&
        n.getBoundingClientRect().top>=viewport.top-1).length;
    }
    if(!list.querySelector('button'))continue;
    for(const row of [list.lastElementChild,list.firstElementChild]){
      row.click();
      check(row.classList.contains('chosen'),'selection');
      available('.notes .chosen,.page-actions button');
    }
    if(page==='all'){
      const chart=box('.drawing .frame');
      for(const row of list.querySelectorAll('button')){
        row.click();available('.page-actions button');
        const after=box('.drawing .frame');
        check(Math.abs(after.top-chart.top)<.5&&Math.abs(after.left-chart.left)<.5,'moving compass');
      }
    }
  }
  return result;
}

// Exercise the same locations the player selects. Compare the trace on the
// folio with the full navigation result and retry after changing saves.
function measureRoutes(){
  let stops=0,segments=0,ground=0,closest=Infinity,extent=0;
  for(let i=0;i<worlds.length;i++){
    for(const [w,tab] of [[worlds[i],'all'],[worlds[i].inner,'vault'],[worlds[i].field,'album']]){
      const log=travelLog(i,w);
      const pos=w===terrain?hero.p:log.position?.slice(0,3)||w.sites[0].p;
      const ref=directions(w,pos);
      const [cx,cz,scale,west,north]=w.compass;
      const point=([x,y,z])=>[(x-west*y-cx)*scale,(z-north*y-cz)*scale];
      const line=pts=>'M'+pts.map(p=>point(p).map(v=>Math.round(v*1000)/1000).join(',')).join('L');
      for(const e of w.paths)for(const p of e.line)extent=Math.max(extent,Math.hypot(...point(p))+scale*e.w);
      for(const p of w.flight?.line||[])extent=Math.max(extent,Math.hypot(...point(p)));
      if(w.open){
        const {mask,n,half}=w.nav;
        if(west||north)throw Error('Field ground and trails must use the same plan view');
        for(let k=0;k<mask.length;k++)if(mask[k]){
          const x=k%n/2-half-cx,z=Math.floor(k/n)/2-half-cz;
          const farX=Math.max(Math.abs(x),Math.abs(x+.5)),farZ=Math.max(Math.abs(z),Math.abs(z+.5));
          extent=Math.max(extent,Math.hypot(farX,farZ)*scale);
          ground++;
        }
      }
      const check=(actual,expected)=>{if(actual!==expected)throw Error('Journal mismatch at '+i+' / '+tab)};
      showPanel('journal',i,-1,tab);
      const dots=document.querySelectorAll('.drawing .hit');
      check(dots.length,w.sites.length);
      check(document.querySelectorAll('.drawing image').length,w.open?1:0);
      const centers=Array.from(dots,n=>[n.cx.baseVal.value,n.cy.baseVal.value]);
      for(const [k,[x,y]] of centers.entries()){
        extent=Math.max(extent,Math.hypot(x,y));
        for(let n=0;n<k;n++)closest=Math.min(closest,Math.hypot(x-centers[n][0],y-centers[n][1]));
      }
      for(const [j,dot] of dots.entries()){
        // Dispatch to the browser's hit-test result. Sending an event to a
        // covered marker directly would silently pass on stacked floors.
        const box=dot.getBoundingClientRect(),clientX=box.x+box.width/2,clientY=box.y+box.height/2;
        const hit=document.elementFromPoint(clientX,clientY);
        if(hit!==dot)throw Error('Covered map stop '+w.sites[j].name+' in '+tab+' at '+clientX+','+clientY);
        hit.dispatchEvent(new MouseEvent('click',{bubbles:true,clientX,clientY}));
        const target=document.querySelector('.drawing .target');
        check(document.querySelectorAll('.drawing .target').length,1);
        check(target.getAttribute('cx'),dot.getAttribute('cx'));
        check(target.getAttribute('cy'),dot.getAttribute('cy'));
        check(document.querySelector('.drawing .thread').getAttribute('d'),line(ref.chains[j]));
        check(document.querySelector('.distance').textContent,'沿路 '+Math.round(ref.costs[j])+' m');
        stops++;
      }
      const original=log.walked;
      try{
        for(const mask of [-1,0x5555,0]){
          log.walked=Object.fromEntries(w.paths.map(r=>[r.hike.key,r.hike.all&mask]));
          showPanel('journal',i,-1,tab);
          const expected=w.paths.flatMap(r=>walkedSegments(log,r).map(line));
          const drawn=Array.from(document.querySelectorAll('.drawing .trail.known'),p=>p.getAttribute('d'));
          check(JSON.stringify(drawn),JSON.stringify(expected));
          segments+=drawn.length;
        }
      }finally{log.walked=original}
    }
  }
  showPanel('journal',region,-1,'lights');
  return {stops,segments,ground,closest,extent};
}

async function run(){
  const native=['firefox','webkit'].includes(channel);
  const b=await driver[native?channel:'chromium'].launch({headless:true,...(native?{}:{channel})});
  report.version=b.version();
  try{
    const p=await b.newPage({viewport:{width:1644,height:942},offline:true,hasTouch:true});
    p.setDefaultTimeout(90000);
    p.on('pageerror',e=>report.errors.push(e.message));
    p.on('console',m=>{if(m.type()==='error')report.errors.push(m.text().slice(0,240))});
    p.on('request',r=>{if(/^(https?|wss?):/.test(r.url()))report.requests.push(r.url())});
    const wait=(f,a)=>p.waitForFunction(f,a),key=k=>p.keyboard.press(k);
    const click=(s,t)=>p.locator(s).getByText(t,{exact:true}).click();
    const shot=async name=>{
      await p.mouse.move(1,1);
      await p.screenshot({path:path.join(out,name+'.png'),animations:'disabled'});
    };
    await p.goto(pathToFileURL(game).href);
    await wait(()=>typeof dead!=='undefined'&&(dead||document.querySelector('#error').hidden&&!document.querySelector('#snowCurtain')));
    assert.equal(await p.evaluate(()=>dead),false);
    report.renderer=await p.evaluate(()=>document.documentElement.dataset.renderer);
    await p.locator('#startGame').click();await wait(()=>!busy&&!foyer.shown&&clock>.1);
    for(const place of ['旧缆车站','蓝冰厅']){
      await key('j');await click('.notes',place);await click('.page-actions','直接前往');
      await key('e');await wait(name=>has(chapters[0].lit,terrain.sites.findIndex(s=>s.name===name)),place);
    }
    await key('j');await click('.notes','蓝冰厅');
    pass('Travel to two stops, light them and reopen the journal');
    await shot('journal');
    const full=p.locator('.folio-tools .fullScreen');
    if(await full.isVisible()){
      await full.click();await wait(()=>!!(document.fullscreenElement||document.webkitFullscreenElement));
      await click('.folio-top','设置与存档');
      assert.equal(await full.innerText(),'退出全屏');
      await full.click();await wait(()=>!(document.fullscreenElement||document.webkitFullscreenElement));
      pass('Enter fullscreen, switch tabs and leave fullscreen');
    }
    await click('.folio-top','设置与存档');await shot('settings');
    await click('.folio-top','操作');
    await p.locator('.manual span').last().scrollIntoViewIfNeeded();
    assert.ok(await p.evaluate(()=>document.querySelector('.leaf').scrollTop>0&&document.querySelector('#panel').scrollTop===0));
    await click('.folio-top','旅程');
    await wait(()=>lampPose?.node?.isConnected&&lampGPU.data[2]>0);
    await p.waitForTimeout(260);await shot('journey');
    await p.locator('.lamp-view .enlarge').click();await key('Escape');
    assert.equal(await p.locator('.itinerary').isVisible(),true);
    await click('.folio-top','游记');await click('.catalog','全部地点');
    const hit=p.locator('.drawing .hit').last();
    const name=await hit.getAttribute('aria-label');
    await hit.click();assert.equal(await p.locator('.notes .chosen strong').innerText(),name);
    await p.setViewportSize({width:390,height:844});
    await wait(()=>{const r=document.querySelector('.notes .chosen').getBoundingClientRect();
      return document.querySelector('.notes').contains(document.elementFromPoint(r.left+10,r.y+r.height/2))});
    await p.locator('.notes').getByText('蓝冰厅',{exact:true}).tap();await shot('portrait');
    await p.setViewportSize({width:844,height:390});await shot('landscape');
    await p.locator('.back').tap();assert.equal(await p.evaluate(()=>book),false);
    pass('Inner scroll, inspect lamp, click the map, resize with selection and return by touch');
    const sizes=[[1644,942],[1920,1080],[1440,900],[1280,720],[1024,768],[1024,640],[812,575],
      [768,1024],[820,1180],[600,960],[430,932],[390,844],[375,667],[360,740],[320,568],
      [932,430],[844,390],[740,360],[640,320],[568,320],[559,365],[533,360],[460,375],[459,375],[390,400]];
    for(const [width,height] of sizes){
      await p.setViewportSize({width,height});
      for(const side of [0,1,2,3]){
        const state=await p.evaluate(measurePages,{side,touch:width<1000||height<600});
        report.sizes.push(state);
        if(state.issues.length)console.log('issue',width,height,side,[...new Set(state.issues)].slice(0,10));
      }
    }
    const desktop=report.sizes[0];
    assert.ok(desktop.map>=454&&desktop.visible>=13&&desktop.inset<=40&&desktop.footer<=28);
    assert.ok(report.sizes.every(s=>!s.issues.length),'check dimensions in report.json');
    pass('Four regions and eight views across '+sizes.length+' window sizes');
    await p.setViewportSize({width:1280,height:720});
    report.routes=await p.evaluate(measureRoutes);
    assert.equal(report.routes.stops,275);
    assert.ok(report.routes.segments>0&&report.routes.ground>0);
    assert.ok(report.routes.extent<85&&report.routes.closest>8.9);
    pass('All compass targets pass hit testing. Roads, flights and open ground fit the ticks');
    pass('Map selection, route shape, distance and updated footprints in every region');
    for(const [width,height] of [[1280,720],[390,844],[844,390]]){
      await p.setViewportSize({width,height});
      for(const [index,pair] of [['0',['霜门','悬空雪桥']],['1',['旧墨池','悬空书签']]]){
        await p.evaluate(i=>showPanel('journal',i,-1,'vault'),Number(index));
        for(const site of pair){
          const mark=p.locator('.drawing .hit[aria-label="'+site+'"]');
          if(width===1280){
            await mark.hover();
            await wait(n=>document.querySelector('.map-name:not([hidden])')?.textContent===n,site);
            await mark.click();
          }else await mark.tap();
          await wait(n=>document.querySelector('.notes .chosen strong')?.textContent===n,site);
          assert.ok(await p.locator('.map-name').isHidden());
        }
      }
    }
    pass('Stacked bridge and bookcase stops respond to mouse and touch in both orientations');
    const open=p.locator('.compass-open'),chosen=()=>p.locator('.notes .chosen strong').innerText();
    await p.setViewportSize({width:1644,height:942});
    const prior=await chosen();
    await open.click();await key('ArrowRight');
    const next=await p.locator('.compass-choose strong').innerText();
    assert.notEqual(next,prior);
    await key('Escape');
    assert.equal(await chosen(),prior);
    assert.equal(await p.evaluate(()=>document.activeElement===document.querySelector('.compass-open')),true);
    await open.click();await key('ArrowRight');await key('Enter');
    assert.equal(await chosen(),next);
    await open.click();
    const label=p.locator('.compass-names text:not(.current)').first(),place=await label.textContent();
    await label.click();assert.equal(await chosen(),place);
    await open.click();await p.setViewportSize({width:390,height:844});
    await wait(()=>document.querySelector('.drawing .frame').getBoundingClientRect().width>310);
    const destination=p.locator('.compass-index button').last();
    const last=await destination.locator('strong').innerText();
    await destination.tap();
    assert.equal(await chosen(),last);
    assert.equal(await open.isVisible(),true);
    pass('Full compass on resize, keyboard preview, Escape, Enter, map labels and scrollable touch index');
    await open.tap();await key('ArrowLeft');
    const anchor=await p.locator('.compass-choose strong').innerText();
    await p.locator('.compass-locate').tap();
    await wait(name=>!book&&!busy&&view.survey&&terrain===worlds[1].inner&&
      terrain.sites[picked]?.name===name&&!document.querySelector('#detail').hidden,anchor);
    const floor=await p.evaluate(()=>levelNames[layerAt(terrain.sites[picked].p)]);
    assert(['下层','中层','上层'].includes(floor));
    assert.equal(await p.locator('#detail strong').innerText(),anchor+' · '+floor);
    await key('m');await wait(()=>!view.survey);
    pass('A preview in the reader opens the corresponding floor on the 3D map');
    // Several enlarged map points sit over the list and tabs in the page
    // behind the reader. Check the result after the whole touch sequence.
    await p.evaluate(()=>showPanel('journal',0,0,'vault'));
    for(const name of ['悬空雪桥','霜门','蓝晶滩','藏风穴']){
      await open.tap();
      await p.locator('.drawing .hit[aria-label="'+name+'"]').tap();
      await p.evaluate(()=>new Promise(r=>requestAnimationFrame(()=>requestAnimationFrame(r))));
      assert.equal(await p.evaluate(()=>document.querySelector('#panel').dataset.page),'vault');
      assert.equal(await chosen(),name);
    }
    pass('Touch on an enlarged stop never reactivates a row or tab underneath');
    report.destinations=[];
    for(const [width,height,id] of [[320,568,0],[844,390,28],[640,320,24],[390,400,3]]){
      await p.setViewportSize({width,height});
      await p.evaluate(id=>showPanel('journal',0,id,'all'),id);
      await open.tap();
      const name=await p.locator('.compass-choose strong').innerText();
      await p.locator('.compass-locate').tap();
      await wait(i=>!book&&!busy&&view.survey&&view.blend>.995&&terrain===worlds[0]&&picked===i&&
        labels[i].classList.contains('chosen')&&!labels[i].hidden&&!document.querySelector('#detail').hidden,id);
      const measureTarget=async()=>p.evaluate(async i=>{
        if(gpu.gl)gpu.gl.finish();else await device.queue.onSubmittedWorkDone();
        const mark=labels[i],panel=document.querySelector('#detail');
        const center=el=>{
          const b=el.getBoundingClientRect();
          return el.contains(document.elementFromPoint(b.x+b.width*.5,b.y+b.height*.5));
        };
        const a=mark.getBoundingClientRect(),b=panel.getBoundingClientRect();
        return {real:realistic,chosen:picked,title:panel.querySelector('strong').textContent,active:center(mark),
          controls:[...panel.querySelectorAll('button')].every(center),
          clear:a.bottom<=b.top||a.top>=b.bottom||a.right<=b.left||a.left>=b.right};
      },id);
      const before=await measureTarget();
      const views=[];
      for(const real of [before.real,!before.real,before.real]){
        if(views.length)await key('t');
        await wait(on=>view.survey&&realistic===on&&realMix===Number(on)&&uniforms[42]===Number(on),real);
        const where=await measureTarget();
        assert.equal(where.chosen,id);assert.equal(where.title,name);
        assert(where.active&&where.controls&&where.clear);
        if(views.length<2&&(width===320||width===844))await shot('destination-'+width+(real?'':'-ascii'));
        views.push(where);
      }
      report.destinations.push({width,height,id,...before,views});
      await key('m');await wait(()=>!view.survey);
    }
    pass('Portrait and landscape tour destinations and controls remain reachable in both styles and on return');
    // Simulate the CSS safe area, keeping the game camera and real buttons.
    // Exercise both sides of a rotation before returning to the journal.
    report.safeAreas=[];
    for(const [width,height,t,r,b,l] of [[393,852,59,0,34,0],[852,393,0,59,21,59],[460,375,0,0,0,0]]){
      await p.setViewportSize({width,height});
      const inset={t,r,b,l};
      await p.evaluate(inset=>{
        for(const [side,px] of Object.entries(inset))document.documentElement.style.setProperty('--cut-'+side,px+'px');
        showPanel('journal',0,0,'vault');
      },inset);
      await open.tap();await p.locator('.compass-locate').tap();
      await wait(()=>!book&&!busy&&view.survey&&view.blend>.995&&terrain===worlds[0].inner&&picked===0&&
        !document.querySelector('#detail').hidden&&!document.querySelector('#levels').hidden);
      const checkTools=async()=>p.evaluate(async({l,r,t,b})=>{
        await new Promise(ok=>requestAnimationFrame(()=>requestAnimationFrame(ok)));
        const problems=[],buttons=[];
        const selector='header nav button,#other button,#trailTools button,#levels button,#detail button,'+
          '#courseBar .courseHead button,#courseBar .courseActions button';
        for(const el of document.querySelectorAll(selector)){
          const box=el.getBoundingClientRect();
          if(!box.width||!box.height)continue;
          const label=el.id||el.textContent;
          buttons.push(label);
          if(box.left<l-1||box.top<t-1||box.right>innerWidth-r+1||box.bottom>innerHeight-b+1)problems.push(label+' inset');
          if(!el.disabled&&!el.contains(document.elementFromPoint((box.left+box.right)/2,(box.top+box.bottom)/2)))problems.push(label+' blocked');
        }
        return {buttons,problems};
      },inset);
      const target=await checkTools();
      assert.deepEqual(target.problems,[]);assert(target.buttons.includes('openTrip'));
      await p.locator('#openTrip').tap();
      await p.locator('#exampleTrip').tap();
      await wait(()=>view.planner&&document.querySelector('#courseRow').childElementCount>1);
      const plan=await checkTools();
      assert.deepEqual(plan.problems,[]);assert(plan.buttons.includes('walkTrip')&&plan.buttons.includes('全层'));
      report.safeAreas.push({width,height,inset,target,plan});
      await shot('planner-'+width);
      await p.locator('#closeTrip').tap();
      await wait(()=>!view.planner);await key('m');await wait(()=>!view.survey);
    }
    pass('Atlas controls and route editing respect simulated portrait and landscape safe areas');
    assert.deepEqual(report.errors,[]);assert.deepEqual(report.requests,[]);
    report.complete=true;
  }finally{
    fs.writeFileSync(path.join(out,'report.json'),JSON.stringify(report,null,2)+'\n');
    await b.close();
  }
}
run().catch(e=>{console.error(e);process.exitCode=1});

// Serve the exact game in three pieces. Keep the world data on the server
// until the title is visibly painted. This also tests slow mobile starts.
'use strict';
const fs=require('node:fs'),http=require('node:http'),path=require('node:path'),crypto=require('node:crypto');
const assert=require('node:assert/strict');
const root=path.resolve(__dirname,'../..'),build=path.join(root,'build/wayfarer');
const driver=require(require.resolve('playwright-core',{paths:[build,__dirname]}));
const [game=path.join(root,'out/wayfarer/index.html'),folder=path.join(build,'opening'),channel='chrome']=process.argv.slice(2);
const file=fs.readFileSync(game),cut=file.indexOf('<script>');
const first=file.indexOf('<picture class="snowRidge">');
assert.ok(cut>0&&cut<file.length*.09);
assert.ok(first>0&&first<64*1024&&first<cut);
let expose,finish;
const stalled=process.argv.includes('--stall');
const report={game,channel,stalled,sha256:crypto.createHash('sha256').update(file).digest('hex'),first,cut,bytes:file.length,
  requests:[],screens:[],errors:[]};
const server=http.createServer((req,res)=>{
  report.requests.push(req.url);
  if(req.url!=='/'){res.writeHead(404);res.end();return}
  res.writeHead(200,{'Content-Type':'text/html; charset=utf-8','Content-Length':file.length});
  res.write(file.subarray(0,first));
  expose=()=>res.write(file.subarray(first,cut));
  finish=()=>res.end(file.subarray(cut));
});
fs.mkdirSync(folder,{recursive:true});
async function run(){
  await new Promise(resolve=>server.listen(0,'127.0.0.1',resolve));
  const other=channel==='webkit'||channel==='firefox';
  const browser=await driver[other?channel:'chromium'].launch({headless:true,...(other?{}:{channel})});
  const viewports=[[1440,834],[390,844],[834,390],[768,900],[320,568],[640,320],[375,540],[375,667],[1024,768],[1280,720]];
  try{
    const p=await browser.newPage({hasTouch:true,viewport:{width:1440,height:834},deviceScaleFactor:1});
    if(stalled)await p.addInitScript(()=>{
      if(navigator.gpu)Object.defineProperty(navigator.gpu,'requestAdapter',{value:()=>{window.waitedForGPU=true;return new Promise(()=>{})}});
    });
    p.setDefaultTimeout(56000);p.on('pageerror',e=>report.errors.push(e.message));
    p.on('console',m=>{if(m.type()==='error')report.errors.push(m.text().slice(0,460))});
    const ev=fn=>p.evaluate(fn);
    const shot=async name=>{
      // WebKit and Firefox wait for a streaming document before resolving
      // fonts.ready. Our wordmark is inline SVG. Check its laid-out size and
      // capture the in-flight frame without waiting for the rest of the game.
      const early=other&&/^(wait|first)-/.test(name);
      const saved=process.env.PW_TEST_SCREENSHOT_NO_FONTS_READY;
      if(early){
        await p.locator('#wordmark').waitFor({state:'visible'});
        process.env.PW_TEST_SCREENSHOT_NO_FONTS_READY='1';
      }
      try{await p.screenshot({path:path.join(folder,name+'.jpg'),quality:92,type:'jpeg'})}
      finally{
        if(saved===undefined)delete process.env.PW_TEST_SCREENSHOT_NO_FONTS_READY;
        else process.env.PW_TEST_SCREENSHOT_NO_FONTS_READY=saved;
      }
    };
    const size=async([width,height])=>{
      await p.setViewportSize({width,height});
      await ev(()=>new Promise((resolve,reject)=>{
        const alarm=setTimeout(()=>reject(Error('Animation did not start during the streaming response')),6500);
        requestAnimationFrame(()=>requestAnimationFrame(()=>{clearTimeout(alarm);resolve()}));
      }));
    };
    await p.goto('http://127.0.0.1:'+server.address().port+'/',{waitUntil:'commit'});
    await p.locator('#kindle').waitFor({state:'visible'});
    // The first response has neither full-size artwork nor the game.
    // A very slow network must still show the same snowfield and title.
    for(const view of viewports){
      await size(view);
      await p.waitForFunction(()=>{const img=document.querySelector('.dawnView img');return img?.complete&&img.naturalWidth>0});
      const early=await ev(()=>({
        logo:document.querySelector('#wordmark').getBoundingClientRect().toJSON(),
        width:document.querySelector('.dawnView img').naturalWidth,height:document.querySelector('.dawnView img').naturalHeight,
        hi:!!document.querySelector('.snowRidge'),snow:document.querySelectorAll('#snowCurtain i').length,
        lamp:getComputedStyle(document.querySelector('#kindle')).opacity,waiting:typeof dead==='undefined'
      }));
      assert.ok(early.waiting&&!early.hi&&early.width>=150&&early.logo.width>100&&early.snow===3&&early.lamp==='1');
      report.screens.push({viewport:view,early});
      await shot('first-'+view.join('x'));
    }
    // A static screenshot alone misses a WebKit quirk. Without the canvas
    // in the first chunk the DOM can lay out while animation stays frozen.
    const before=await ev(()=>getComputedStyle(document.querySelector('#snowCurtain i')).transform);
    await p.waitForFunction(old=>getComputedStyle(document.querySelector('#snowCurtain i')).transform!==old,before,
      {timeout:5000,polling:65});
    report.animated=true;
    await p.emulateMedia({reducedMotion:'reduce'});
    await p.waitForFunction(()=>matchMedia('(prefers-reduced-motion: reduce)').matches);
    report.reduced=await ev(()=>[...document.querySelectorAll('#snowCurtain i,#kindle svg')]
      .every(el=>getComputedStyle(el).animationName==='none')&&getComputedStyle(document.querySelector('#kindle i'),'::after').animationName==='none');
    assert.ok(report.reduced);
    await p.emulateMedia({reducedMotion:'no-preference'});
    console.log('animated snow, lantern and wordmark before full-size art',first);
    if(process.argv.includes('--curtain-only')){
      assert.deepEqual(report.errors,[]);report.previewOnly=true;return;
    }
    await size(viewports[0]);expose();
    await p.locator('.snowRidge img').waitFor({state:'visible'});
    await p.waitForFunction(()=>getComputedStyle(document.querySelector('.snowRidge img')).opacity==='1');
    for(const row of report.screens){
      await size(row.viewport);
      await p.waitForFunction(()=>{const img=document.querySelector('.snowRidge img');return img?.complete&&img.naturalWidth>700});
      const info=await ev(()=>({logo:document.querySelector('#wordmark').getBoundingClientRect().toJSON(),
        width:document.querySelector('.snowRidge img').naturalWidth,height:document.querySelector('.snowRidge img').naturalHeight,waiting:typeof dead==='undefined'}));
      assert.ok(info.waiting&&info.width>700);
      assert.ok(Math.abs(row.early.width/row.early.height-info.width/info.height)<.002,'preview ratio '+row.viewport);
      assert.ok(Math.hypot(info.logo.x-row.early.logo.x,info.logo.y-row.early.logo.y)<2);
      Object.assign(row,info);
      await shot('wait-'+row.viewport.join('x'));
    }
    assert.equal(new Set(report.screens.map(r=>r.width)).size,5);
    console.log('title visible before game scripts and meshes',cut,file.length);
    await size(viewports[0]);finish();await p.waitForLoadState();
    await p.waitForFunction(()=>typeof dead!=='undefined'&&(dead||document.querySelector('#error').hidden));
    assert.equal(await ev(()=>dead),false);
    report.renderer=await ev(()=>document.documentElement.dataset.renderer);
    if(stalled){
      assert.equal(await ev(()=>window.waitedForGPU),true);
      assert.equal(report.renderer,'webgl2');
      assert.equal(await ev(async()=>{
        const original=requestDevice;
        let clean=0;
        try{
          requestDevice=()=>new Promise(resolve=>setTimeout(()=>resolve({destroy(){clean++}}),110));
          const result=await acquireGraphics(5);
          await new Promise(r=>setTimeout(r,210));
          return result===null&&clean===1;
        }finally{requestDevice=original}
      }),true);
    }
    await p.locator('#snowCurtain').waitFor({state:'detached'});
    await p.emulateMedia({reducedMotion:'reduce'});
    await p.waitForFunction(()=>reducedTitle.matches&&pending===0);
    const redraw=async()=>{
      await ev(()=>{refreshScene=true});
      await p.waitForFunction(()=>!refreshScene&&pending===0);
      return ev(()=>[clock,...uniforms.slice(0,16)]);
    };
    const still=await redraw();
    assert.deepEqual(await redraw(),still,'title advanced during a reduced-motion redraw');
    report.staticTitle=true;
    await p.emulateMedia({reducedMotion:'no-preference'});
    await p.waitForFunction(t=>clock>t,still[0]);
    for(const row of report.screens){
      await size(row.viewport);
      const box=await p.locator('#wordmark').boundingBox();
      row.shift=Math.hypot(box.y-row.logo.y,box.x-row.logo.x);
      const controls=await ev(()=>[...document.querySelectorAll('#foyer button')].filter(b=>b.offsetWidth).map(b=>{
        const rect=b.getBoundingClientRect(),css=getComputedStyle(b);
        return {id:b.id,bg:css.backgroundColor,r:css.borderRadius,ink:css.color,
          glass:css.backdropFilter||css.webkitBackdropFilter||'none',visible:rect.left>=0&&rect.right<=innerWidth+.1&&rect.top>=0&&rect.bottom<=innerHeight+.1,
          hit:b.contains(document.elementFromPoint(rect.left+rect.width*.5,rect.top+rect.height*.5))};
      }));
      row.controls=controls;
      // A transparent background can still turn the blue snow purple if
      // the backdrop uses a hue rotation. Inspect the applied filter too.
      assert.ok(controls.every(b=>b.ink==='rgb(255, 255, 255)'&&!b.glass.includes('hue-rotate')),JSON.stringify(controls));
      await shot('ready-'+row.viewport.join('x'));
      const bad=controls.filter(b=>!b.visible||!b.hit||b.bg!=='rgba(0, 0, 0, 0)'||parseFloat(b.r)<20);
      console.log(row.viewport,'shift',row.shift,'bad',bad);
    }
    await size([390,844]);await p.locator('#frontStyle').tap();
    await p.waitForFunction(()=>realMix===0);
    await shot('menu-ascii');
    await p.locator('#frontStyle').tap();
    await p.locator('#startGame').tap();
    await p.waitForFunction(()=>!busy&&!foyer.shown&&realMix===1);
    await shot('touch');
    await p.locator('#bag').tap();await p.locator('.homeButton').tap();
    await p.waitForFunction(()=>!busy&&foyer.shown&&!foyer.pending);
    await shot('resume');
    // Returning to the title replaces a single line with the current map
    // and progress. Check the same wordmark and button bounds as at boot.
    for(const row of report.screens){
      await size(row.viewport);
      row.resume=await ev(()=>{
        const rect=el=>el.getBoundingClientRect();
        const logo=rect(document.querySelector('#wordmark'));
        const buttons=[...document.querySelectorAll('#foyer button')].filter(b=>b.offsetWidth);
        const hint=document.querySelector('#startGame small'),icon=document.querySelector('#startGame svg');
        const text=hint.textContent,tools=buttons.filter(b=>b.closest('#frontUtility'));
        const labels=tools.map(b=>b.textContent);
        try{
          // The longest counter and utility labels need to fit even on a
          // short phone. Exercise the DOM only; keep the actual save intact.
          hint.textContent=text.replace(/\d+\/40/,'40/40');
          const long={frontFull:'退出全屏',frontOffline:'更新游戏'};
          tools.forEach(b=>{if(long[b.id])b.textContent=long[b.id]});
          const line=new Range();line.selectNodeContents(hint);
          const ink=line.getBoundingClientRect(),r=rect(icon),button=rect(hint.closest('button'));
          const bad=buttons.filter(b=>{
            const q=rect(b);
            return q.left<-.1||q.top<-.1||q.right>innerWidth+.1||q.bottom>innerHeight+.1||
              !b.contains(document.elementFromPoint(q.left+q.width*.5,q.top+q.height*.5))||
              getComputedStyle(b).backgroundColor!=='rgba(0, 0, 0, 0)';
          }).map(b=>b.id);
          const toolbar=rect(document.querySelector('#frontUtility'));
          return {logo:[logo.x,logo.y],text,bad,iconGap:ink.left-r.right,
            clear:logo.right<=toolbar.left||logo.top>=toolbar.bottom,
            single:rect(hint).height<=parseFloat(getComputedStyle(hint).lineHeight)+1,
            inside:ink.top>=button.top&&ink.bottom<=button.bottom&&ink.right<button.right};
        }finally{
          hint.textContent=text;tools.forEach((b,i)=>b.textContent=labels[i]);
        }
      });
      const r=row.resume;
      r.shift=Math.hypot(r.logo[0]-row.logo.x,r.logo[1]-row.logo.y);
      if([320,375,1280,1440].includes(row.viewport[0]))await shot('resume-'+row.viewport.join('x'));
      assert.ok(r.shift<2&&r.clear&&r.single&&r.inside&&r.iconGap>1&&!r.bad.length,JSON.stringify([row.viewport,r]));
    }
    await size([390,844]);await p.locator('#slotList').tap();await shot('slots');
    assert.equal(report.requests.length,1);assert.deepEqual(report.errors,[]);
    for(const row of report.screens){
      assert.ok(row.shift<2,'stationary wordmark at '+row.viewport);
      assert.ok(row.controls.length>=6&&row.controls.every(b=>b.visible&&b.hit&&b.bg==='rgba(0, 0, 0, 0)'&&parseFloat(b.r)>20),JSON.stringify(row));
    }
    report.passed=true;
  }finally{await browser.close()}
}
run().catch(e=>{console.error(e);report.errors.push(e.message);process.exitCode=1}).finally(()=>{
  server.close();server.closeAllConnections();
  fs.writeFileSync(path.join(folder,'report.json'),JSON.stringify(report,null,2));
});

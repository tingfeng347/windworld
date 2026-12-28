// Verify the self-contained gallery against its capture manifest, including
// memory-light switching between pairs and the touch/full-width controls.
'use strict';
const path=require('node:path'),fs=require('node:fs'),assert=require('node:assert/strict');
const {pathToFileURL}=require('node:url'),{createHash}=require('node:crypto');
const build=path.resolve(__dirname,'../../build/wayfarer');
const {chromium}=require(require.resolve('playwright-core',{paths:[build,__dirname]}));
const folder=path.resolve(process.argv[2]||path.join(build,'gallery'));
const file=path.resolve(process.argv[3]||path.join(folder,'画册.html'));
const manifest=JSON.parse(fs.readFileSync(path.join(folder,'index.json')));
const report={gallery:createHash('sha256').update(fs.readFileSync(file)).digest('hex'),
  game:manifest.sha256,size:fs.statSync(file).size,frames:0,viewports:[],errors:[],complete:false};
(async()=>{
  const b=await chromium.launch({channel:'chrome',headless:true});
  try{
    for(const touch of [false,true]){
      const [width,height]=touch?[390,844]:[1440,900];
      const p=await b.newPage({hasTouch:touch,isMobile:touch,viewport:{width,height},deviceScaleFactor:1,offline:true});
      p.on('pageerror',err=>report.errors.push(err.message));
      p.on('console',m=>{if(m.type()==='error')report.errors.push(m.text().slice(0,200))});
      p.on('request',req=>{if(/^https?:/.test(req.url()))report.errors.push(req.url())});
      const seen=id=>p.waitForFunction(key=>document.querySelector('#stage').dataset.id===key,id,{timeout:12500});
      const shot=tag=>p.screenshot({type:'jpeg',quality:93,path:path.join(folder,'gallery-'+tag+'.jpg')});
      const press=k=>p.keyboard.press(k);
      const click=sel=>touch?p.locator(sel).tap():p.locator(sel).click();
      const cut=()=>p.evaluate(()=>Number(document.querySelector('#stage').getAttribute('aria-valuenow')));
      await p.goto(pathToFileURL(file).href+(touch?'#heqing':''),{timeout:45000});
      await seen(touch?'heqing':'snow');
      assert.equal(await cut(),56);
      await shot(touch?'portrait':'start');
      const stage=p.locator('#stage');
      if(touch){
        const r=await stage.boundingBox();
        const c=await p.context().newCDPSession(p);
        const finger=(type,n)=>c.send('Input.dispatchTouchEvent',{type,touchPoints:n?[{x:r.x+r.width*n,y:r.y+r.height*.39,id:2}]:[]});
        await finger('touchStart',.5);await finger('touchMove',.19);await finger('touchEnd');await c.detach();
        assert(Math.abs(await cut()-19)<=1);
        await click('.catalog button:nth-child(4)');await seen('crane');
        await click('#row button:nth-child(6)');await seen('balloon');
      }else{
        const box=await stage.boundingBox();
        await p.mouse.move(box.x+box.width*.56,box.y+box.height*.5);await p.mouse.down();
        await p.mouse.move(box.x+box.width*.818,box.y+box.height*.31);await p.mouse.up();
        assert(Math.abs(await cut()-82)<=1);
        await press('t');assert.equal(await cut(),100);
        await press('t');assert.equal(await cut(),0);
        await press('t');assert.equal(await cut(),56);
        for(let i=0;i<manifest.frames.length;i++){
          const f=manifest.frames[i];
          if(i)await press('ArrowRight');
          await seen(f.id);
          const meta=await p.evaluate(()=>Array.from(document.querySelectorAll('#stage img')).map(img=>[img.naturalWidth,img.naturalHeight]));
          assert.deepEqual(meta,Array(2).fill([manifest.width,manifest.height]));
          assert.equal(await p.locator('h1').innerText(),f.title);
          assert.equal(await p.locator('#total').innerText(),'13');
          report.frames++;
        }
        await press('ArrowRight');await seen('snow');
        await press('2');await seen('pond');await press('ArrowLeft');await seen('courier');
        await stage.focus();await press('ArrowLeft');assert.equal(await cut(),53);
      }
      await click('[data-cut="0"]');assert.equal(await cut(),0);
      await click('[data-cut="100"]');assert.equal(await cut(),100);
      await click('[data-cut="56"]');assert.equal(await cut(),56);
      await click('#zoom');assert(await p.locator('body.wide').isVisible());
      await click('#next');await seen(touch?'hare':'pond');
      await shot(touch?'portrait-wide':'wide');
      if(touch)await click('#close');else await press('Escape');
      assert(await p.locator('header').isVisible());
      for(const [w,h] of (touch?[[320,568],[375,667],[412,915],[768,1024],[844,390],[568,320]]:[[1024,768],[1280,720],[1920,1080]])){
        await p.setViewportSize({width:w,height:h});
        await p.waitForFunction(w=>innerWidth===w,w,{timeout:4000});
        const dims=await p.evaluate(()=>{
          const bound=e=>{const r=e.getBoundingClientRect();return [r.x,r.y,r.right,r.bottom]};
          const items=Array.from(document.querySelectorAll('button,a,h1')).filter(x=>x.getClientRects().length);
          const overflow=items.filter(e=>{const [l,t,r]=bound(e);return l<-.5||r>innerWidth+.5||t<-.5});
          return {page:document.documentElement.scrollWidth,stage:bound(document.querySelector('#stage')),
                  scroll:document.documentElement.scrollHeight,overflow:overflow.map(e=>e.id||e.innerText)};
        });
        assert(dims.page<=w&&dims.stage[0]>=-.5&&dims.stage[2]<w+.5&&dims.stage[1]>=-.5,JSON.stringify([w,dims]));
        assert.deepEqual(dims.overflow,[],'overflow '+w+' '+JSON.stringify(dims));
        if(w===320||w===844||w===1280)await shot(w);
        report.viewports.push({w,h,...dims});
      }
      await p.close();
    }
    assert.equal(report.frames,52);assert.deepEqual(report.errors,[]);
    report.complete=true;console.log(report.frames,'pairs,',report.viewports.length,'viewports, no requests or errors');
  }finally{
    fs.writeFileSync(path.join(folder,'gallery-check.json'),JSON.stringify(report,null,2));
    await b.close();
  }
})().catch(e=>{console.error(e);process.exitCode=1});

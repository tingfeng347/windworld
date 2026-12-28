// Only the two public files are served, on a random loopback port. Closing the
// HTTP server (and the first game tab) distinguishes offline starts from reloads.
'use strict';
const fs=require('node:fs'),path=require('node:path'),assert=require('node:assert/strict');
const http=require('node:http'),crypto=require('node:crypto');
const root=path.resolve(__dirname,'../..'),build=path.join(root,'build/wayfarer');
const driver=require(require.resolve('playwright-core',{paths:[build,__dirname]}));
const [folder=path.join(root,'out/wayfarer'),out=path.join(build,'offline'),channel='chrome',previous]=process.argv.slice(2);
const types={'index.html':'text/html; charset=utf-8','worker.js':'application/javascript'};
const bundle=source=>Object.fromEntries(Object.keys(types).map(k=>[k,fs.readFileSync(path.join(source,k))]));
const digest=bytes=>crypto.createHash('sha256').update(bytes).digest('hex');
const files=bundle(folder),prior=previous?bundle(previous):files;
if(previous)assert.notDeepEqual(digest(prior['index.html']),digest(files['index.html']),'choose a different previous build');
const report={folder,channel,sha256:digest(files['index.html']),previousSha256:digest(prior['index.html']),
  checks:[],requests:[],errors:[]};
fs.mkdirSync(out,{recursive:true});
const ok=(name,details)=>{report.checks.push({name,details});console.log('OK',name,details??'')};
const base='/local/game/';
let version=1;
const server=http.createServer((req,res)=>{
  const pathname=new URL(req.url,'http://localhost').pathname;
  const name=pathname.slice(base.length)||'index.html';
  report.requests.push(pathname);
  if(!pathname.startsWith(base)||!Object.hasOwn(files,name)){res.writeHead(404);res.end();return}
  let file=version===1?prior[name]:files[name];
  if(!previous&&name==='worker.js'&&version>1)
    file=Buffer.from(String(file).replace(/prefix\+'[0-9a-f]{20}'/,"prefix+'revision"+version+"'"));
  res.writeHead(200,{'Content-Type':types[name],'Cache-Control':'no-store','Content-Length':file.byteLength});
  res.end(file);
});
const closeServer=()=>new Promise(resolve=>{server.close(resolve);server.closeAllConnections()});
async function run(){
  const special=['firefox','webkit'].includes(channel);
  // Use a fresh temporary browser profile for each run.
  const ctx=await driver[special?channel:'chromium'].launchPersistentContext('',{
    headless:true,viewport:{width:1110,height:690},...(special?{}:{channel})});
  try{
    await new Promise(resolve=>server.listen(0,'127.0.0.1',resolve));
    const url='http://127.0.0.1:'+server.address().port+base;

    const open=async endpoint=>{
      const p=await ctx.newPage();p.setDefaultTimeout(45000);
      p.on('pageerror',e=>report.errors.push(e.message.slice(0,500)));
      p.on('console',m=>{if(m.type()==='error'&&!m.text().includes('Failed to register'))report.errors.push(m.text().slice(0,400))});
      await p.goto(url+endpoint,{waitUntil:'load'});
      await p.waitForFunction(()=>typeof dead!=='undefined'&&(dead||document.querySelector('#error').hidden));
      assert.equal(await p.evaluate(()=>dead),false);
      return p;
    };
    const p=await open('');
    assert.equal(await p.locator('link[rel=manifest]').count(),0);
    assert.deepEqual(report.requests,[base]);
    assert.equal(await p.evaluate(async()=>!!await navigator.serviceWorker.getRegistration()),false);
    ok('single web page, no extra requests or app prompts');
    await p.locator('#frontOffline').click();
    await p.getByText('保存本页',{exact:true}).click();
    await p.waitForFunction(()=>!!navigator.serviceWorker.controller&&distribution.state.startsWith('本机已保存'));
    const cached=()=>p.evaluate(async()=>{
      const keys=(await caches.keys()).filter(s=>s.includes('windworld/wayfarer/'));
      return Promise.all(keys.map(async name=>[name,(await (await caches.open(name)).keys()).map(r=>r.url.split('/').pop()).sort()]));
    });
    const cachedPage=()=>p.evaluate(async()=>{
      const response=await caches.match(new URL('index.html',location.href).href);
      const sha=await crypto.subtle.digest('SHA-256',await response.arrayBuffer());
      return Array.from(new Uint8Array(sha),v=>v.toString(16).padStart(2,'0')).join('');
    });
    const entries=await cached();
    assert.equal(await cachedPage(),report.previousSha256);
    assert.equal(entries.length,1);assert.deepEqual(entries[0][1],Object.keys(files).filter(k=>k!=='worker.js').sort());
    ok('scoped cache and controller',entries[0][1]);
    await p.locator('#frontActions').getByText('返回',{exact:true}).click();
    await p.locator('#startGame').click();
    await p.waitForFunction(()=>!foyer.shown&&!busy);
    const old=await p.evaluate(async()=>{
      await change(3);visit(terrain.sites.findIndex(s=>s.action));interact();save();
      return [region,...hero.p,chapters[3].lit];
    });
    assert.ok(old[4]);
    await p.locator('#bag').click();await p.locator('.homeButton').click();await p.waitForFunction(()=>foyer.shown&&!busy);
    const stored=await p.evaluate(()=>localStorage.getItem(originalKey));
    assert.ok(stored);
    version=2;
    await p.evaluate(async()=>{const r=await navigator.serviceWorker.getRegistration();await r.update()});
    await p.waitForFunction(()=>!!distribution.waiting);
    assert.equal((await cached()).length,2);
    await p.locator('#frontOffline').click();
    await Promise.all([p.waitForEvent('load'),p.getByText('更新并重启',{exact:true}).click()]);
    await p.waitForFunction(()=>typeof foyer!=='undefined'&&!busy&&foyer.shown&&document.querySelector('#error').hidden);
    const update=await cached();
    assert.equal(update.length,1);assert.notEqual(update[0][0],entries[0][0]);
    assert.equal(await cachedPage(),report.sha256);
    assert.equal(await p.evaluate(()=>localStorage.getItem(originalKey)),stored);
    await p.locator('#freeRoam').click();
    await p.waitForFunction(()=>skyChart?.camera&&skyChart.cast===gpu);
    assert.deepEqual(await p.evaluate(()=>[skyChart.cursor,skyChart.records[3].lit]),[old[0],old[4]]);
    await p.locator('#chartBack').click();
    assert.equal(await p.evaluate(()=>localStorage.getItem(originalKey)),stored);
    ok('staged update, explicit restart, chart reads the old journey and the previous cache retires');
    await p.close();const count=report.requests.length;
    await closeServer();await ctx.setOffline(true);
    const second=await open('index.html');
    await second.locator('#startGame').click();await second.waitForFunction(()=>!busy&&!foyer.shown);
    assert.deepEqual(await second.evaluate(()=>[region,...hero.p,chapters[3].lit]),old);
    await second.keyboard.press('o');await second.waitForFunction(()=>!busy&&terrain.open);
    await second.keyboard.press('t');await second.waitForFunction(()=>realMix===0);
    await second.screenshot({path:path.join(out,'offline.jpg'),type:'jpeg',quality:88});
    assert.equal(report.requests.length,count);
    await second.close();const third=await open('?renderer=webgl');
    assert.equal(await third.evaluate(()=>document.documentElement.dataset.renderer),'webgl2');
    assert.equal(report.requests.length,count);
    ok('cold launch from a closed server, save, field, ASCII and alternate URL');
    assert.deepEqual(report.errors,[]);
    report.passed=true;
  }finally{
    if(server.listening)await closeServer();
    await ctx.close();
  }
}
run().catch(e=>{report.errors.push(e.stack);console.error(e);process.exitCode=1}).finally(()=>{
  fs.writeFileSync(path.join(out,'report.json'),JSON.stringify(report,null,2));
});

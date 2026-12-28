// File-only profiles. Faults are injected in fresh Playwright contexts, never in the game.
'use strict';
const fs=require('node:fs'),path=require('node:path'),assert=require('node:assert/strict');
const {pathToFileURL}=require('node:url'),{createHash}=require('node:crypto');
const root=path.resolve(__dirname,'../..'),build=path.join(root,'build/wayfarer');
const driver=require(require.resolve('playwright-core',{paths:[build,__dirname]}));
const [file=path.join(root,'out/wayfarer/index.html'),channel='chrome',out=path.join(build,'surface-'+channel)]=process.argv.slice(2);
const url=pathToFileURL(file);url.searchParams.set('renderer','webgl');
const sha=bytes=>createHash('sha256').update(bytes).digest('hex');
const report={game:path.resolve(file),sha256:sha(fs.readFileSync(file)),channel,tests:[],errors:[],warnings:[]};
fs.mkdirSync(out,{recursive:true});

function inspectTargets(mode){
  Object.defineProperty(navigator,'deviceMemory',{value:mode==='small'?2:mode==='touch'?undefined:8});
  const p=WebGL2RenderingContext.prototype,handles=new WeakSet();
  const count=window.probe={allocated:0,deleted:0,checked:0,faults:0,cleared:0,lequal:0,invalid:0,blits:0,
    coarse:matchMedia('(pointer:coarse)').matches};
  let pending=0;
  function intercept(name,wrap){p[name]=wrap(p[name])}
  intercept('blitFramebuffer',next=>function(){
    count.blits++;
    return next.apply(this,arguments);
  });
  intercept('texStorage2D',next=>function(target,levels,format){
    if(format===this.RGBA16UI){
      handles.add(this.getParameter(this.TEXTURE_BINDING_2D));count.allocated++;
      if(mode==='storage'&&!count.faults){
        count.faults++;pending=this.OUT_OF_MEMORY;return;
      }
    }
    return next.apply(this,arguments);
  });
  intercept('getError',next=>function(){
    if(pending){const code=pending;pending=0;return code}
    return next.apply(this,arguments);
  });
  intercept('deleteTexture',next=>function(t){
    if(handles.delete(t))count.deleted++;
    return next.apply(this,arguments);
  });
  intercept('checkFramebufferStatus',next=>function(target){
    const result=next.apply(this,arguments);
    if(this.getParameter(this.FRAMEBUFFER_BINDING)){
      const get=a=>this.getFramebufferAttachmentParameter(target,a,this.FRAMEBUFFER_ATTACHMENT_OBJECT_NAME);
      if(handles.has(get(this.COLOR_ATTACHMENT0))){
        count.checked++;
        if(!get(this.DEPTH_ATTACHMENT))count.invalid++;
        if(mode==='incomplete'&&!count.faults){count.faults++;return this.FRAMEBUFFER_INCOMPLETE_ATTACHMENT}
      }
    }
    return result;
  });
  intercept('getProgramParameter',next=>function(program,key){
    const result=next.apply(this,arguments);
    if(!count.faults&&key===this.LINK_STATUS&&['record','landscape','light'].includes(mode)){
      const stages=this.getAttachedShaders(program).map(s=>this.getShaderSource(s)).join('\n');
      if(mode==='light'?stages.includes('f_visible'):
        stages.includes('recordSurface_inner')&&stages.includes(mode==='record'?'geometry_inner':'landscape_inner')){
        count.faults++;return false;
      }
    }
    return result;
  });
  intercept('clearBufferuiv',next=>function(buffer,index,values){
    count.cleared++;
    if(buffer!==this.COLOR||index!==0||values.length!==4||values.some(v=>v!==0))count.invalid++;
    return next.apply(this,arguments);
  });
  intercept('depthFunc',next=>function(op){
    if(op===this.LEQUAL)count.lequal++;
    return next.apply(this,arguments);
  });
}

function sample(){
  // The browser can discard the canvas after presentation. Redraw and
  // read in the same task, without allocating a preserved drawing buffer.
  render();
  const gl=gpu.gl,w=canvas.width,h=canvas.height,data=new Uint8Array(w*h*4);
  const direct=gl.getParameter(gl.READ_FRAMEBUFFER_BINDING)===null&&
    gl.getParameter(gl.DRAW_FRAMEBUFFER_BINDING)===null&&!gl.getContextAttributes().preserveDrawingBuffer;
  gl.readPixels(0,0,w,h,gl.RGBA,gl.UNSIGNED_BYTE,data);
  let lo=255,hi=0;
  for(let i=0;i<data.length;i+=4*37){lo=Math.min(lo,data[i]);hi=Math.max(hi,data[i])}
  return {direct,range:hi-lo,code:gl.getError(),room:roomForCache(),map:!!visibleMap,film:!!hdr,mix:realMix,
    size:[screenW,screenH],level:fidelity,formatOK:!visibleMap||visibleMap.format===gl.RGBA16UI&&
    visibleMap.width===screenW&&visibleMap.height===screenH,probe:{...probe}};
}
function position(){
  save();
  const s=JSON.parse(localStorage.getItem(storeKey));
  const ch=s.chapters[s.region];
  return {slot:storeKey,region:s.region,position:ch.position.slice(0,3),
    seen:ch.seen,lit:ch.lit,walked:ch.walked,storageOK};
}

async function scenario(browser,mode){
  const small=mode==='small'||mode==='touch',fault=!small&&mode!=='normal';
  const t={mode,states:[]};report.tests.push(t);
  const page=await browser.newPage({offline:true,viewport:{width:864,height:512},hasTouch:mode==='touch'});
  try{
    page.setDefaultTimeout(60000);
    page.on('pageerror',e=>report.errors.push(mode+' '+e.message));
    page.on('console',m=>{
      if(m.type()==='error')report.errors.push(mode+' '+m.text().slice(0,320));
      if(m.type()==='warning'&&report.warnings.length<16)report.warnings.push(mode+' '+m.text().slice(0,180));
    });
    page.on('request',r=>{if(/^https?:|^wss?:/.test(r.url()))report.errors.push(r.url())});
    await page.addInitScript(inspectTargets,mode);
    await page.goto(url.href);
    const wait=async f=>{
      await page.waitForFunction(f);
      assert.equal(await page.evaluate(()=>dead?errBox.textContent:''),'');
    };
    const key=k=>page.keyboard.press(k);
    const state=async(label,record,ascii=false)=>{
      await wait(()=>dead||!busy&&!reconnecting&&!refreshScene&&realMix===Number(realistic)&&uniforms[42]===realMix);
      const s=await page.evaluate(sample);t.states.push({label,...s});
      assert.equal(s.code,0);assert.ok(s.range>35,label+' has no image');
      assert.equal(s.direct,true);assert.equal(s.probe.blits,0);
      assert.equal(s.formatOK,true);assert.equal(s.room,!small);
      assert.equal(s.film,!ascii);assert.equal(s.mix,ascii?0:1);assert.equal(s.map,record);
      assert.equal(s.probe.invalid,0);assert.equal(s.probe.faults,Number(fault));
      if(record)assert(s.probe.cleared>0&&s.probe.lequal>0&&s.probe.checked>0);
      return s;
    };
    await wait(()=>typeof dead!=='undefined'&&(dead||!busy&&errBox.hidden));
    t.renderer=await page.evaluate(()=>document.documentElement.dataset.renderer);
    assert.equal(t.renderer,'webgl2');
    await page.locator('#startGame').click();
    await wait(()=>dead||!busy&&!foyer.shown&&clock>.1);
    const active=mode==='normal';
    const first=await state('play',active);
    if(mode==='touch')assert.equal(first.probe.coarse,true);
    assert.equal(first.probe.allocated,small?0:1);
    if(!active)assert.equal(first.probe.cleared,0);
    if(fault)assert.equal(first.probe.deleted,1);
    // Touch starts in low, desktop in balanced. Exercise each intermediate step.
    if(first.level===0){
      await key('v');await wait(()=>dead||fidelity===1&&uniforms[43]===1);
      await state('balanced',active);
    }
    await key('v');await wait(()=>dead||fidelity===2&&uniforms[43]===2);
    const high=await state('high',active);
    assert(high.size[0]>first.size[0]);
    await page.setViewportSize({width:770,height:484});
    await wait(()=>dead||canvas.width<1420);
    const changed=await state('resize',active);assert.notDeepEqual(changed.size,high.size);
    await key('t');await wait(()=>dead||realMix===0&&!hdr);
    const ascii=await state('ascii',false,true);
    assert.equal(ascii.probe.deleted,ascii.probe.allocated);
    await key('t');await wait(()=>dead||realMix===1&&!!hdr);
    const back=await state('back',active);
    if(!active)assert.equal(back.probe.allocated,first.probe.allocated);
    await key('j');await wait(()=>dead||book==='journal');
    await key('Escape');await wait(()=>dead||!book);
    const png=await page.screenshot({path:path.join(out,mode+'.png')});
    t.image=sha(png);
    if(active||mode==='incomplete'||mode==='small'){
      await key('j');await wait(()=>dead||book==='journal');
      await page.locator('.notes').getByText('蓝冰厅',{exact:true}).click();
      await page.locator('.page-actions').getByText('直接前往',{exact:true}).click();
      await wait(()=>dead||!book&&!busy);
      await key('e');
      await wait(()=>dead||has(chapters[0].lit,terrain.sites.findIndex(s=>s.name==='蓝冰厅')));
      await page.keyboard.down('w');await page.waitForTimeout(450);await page.keyboard.up('w');
      await page.waitForTimeout(360);
      t.before=await page.evaluate(position);
      assert(t.before.storageOK&&t.before.lit>0&&(t.before.lit&t.before.seen)===t.before.lit);
      t.recovery=await page.evaluate(()=>{
        const loss=gpu.gl.getExtension('WEBGL_lose_context');if(!loss)return 'unavailable';
        window.oldRenderer=gpu;
        loss.loseContext();setTimeout(()=>loss.restoreContext(),640);return 'exercised';
      });
      if(t.recovery==='exercised'){
        await wait(()=>dead||gpu!==window.oldRenderer&&!busy&&!reconnecting);
        const after=await state('restored',!small);
        assert.equal(after.probe.allocated,back.probe.allocated+Number(!small));
        if(!small)assert(after.probe.cleared>back.probe.cleared);
        t.after=await page.evaluate(position);assert.deepEqual(t.after,t.before);
        await key('j');await wait(()=>dead||book==='journal');
        assert.equal(await page.locator('.notes .noted').getByText('蓝冰厅',{exact:true}).count(),1);
      }
    }
    console.log('OK',mode,t.states.map(s=>s.map?'surface':s.film?'depth':'ascii').join(' '),t.recovery??'');
    t.passed=true;
  }finally{await page.close()}
}
async function run(){
  const native=['firefox','webkit'].includes(channel);
  const browser=await driver[native?channel:'chromium'].launch({headless:true,...(native?{}:{channel})});
  report.browser=browser.version();
  try{
    for(const mode of ['normal','small','touch','incomplete','storage','record','landscape','light']){
      try{await scenario(browser,mode)}
      catch(e){report.errors.push(mode+' '+e.stack);console.error(mode,e.message.slice(0,480))}
    }
    assert.deepEqual(report.errors,[]);
    report.checks=report.tests.map(t=>t.mode);report.passed=true;
  }finally{await browser.close()}
}
run().catch(e=>{report.errors.push(e.message.slice(0,540));process.exitCode=1}).finally(()=>{
  fs.writeFileSync(path.join(out,'report.json'),JSON.stringify(report,null,2)+'\n');
});

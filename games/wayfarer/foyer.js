// An uncommitted title view has its own snowfield and camera. Writing the
// regular autosave before the player selects a record would destroy old saves.
const foyer={shown:true,slots:[],slot:0,page:'home',pending:false,custom:{},rendered:0,opening:null};
const reducedTitle=matchMedia('(prefers-reduced-motion: reduce)');
const lastSlotKey=originalKey+'.active';
const saveKeyFor=i=>i===0?originalKey:originalKey+'.slot'+(i+1);
const slotName=i=>'旅程'+['一','二','三'][i];
function frontDefaults(){
  const touch=window.matchMedia('(pointer:coarse)').matches;
  return {realistic:true,fidelity:touch?0:1,quality:1,
    options:{...defaults,still:reducedTitle.matches}};
}
function emptyRecord(){
  const data=validProfile({region:0,chapters:worlds.map(()=>({...freshTrail(),inner:freshTrail(),field:freshTrail()}))},false);
  return Object.assign(data,frontDefaults());
}
function adoptSettings(data){
  const prefs=foyer.custom,density=prefs.quality??data.quality,detail=prefs.fidelity??data.fidelity;
  const refresh=density!==quality||detail!==fidelity;
  realistic=prefs.realistic??data.realistic;quality=density;fidelity=detail;
  Object.assign(options,data.options,prefs.options);
  if(refresh&&terrain)resize();
}
function prepareFoyer(){
  try{const last=Number(localStorage.getItem(lastSlotKey));if([0,1,2].includes(last))foyer.slot=last}catch{storageOK=false}
  foyer.slots=[0,1,2].map(i=>readSlot(saveKeyFor(i)));
  const slot=foyer.slots[foyer.slot];
  if(!slot?.data){
    const first=foyer.slots.findIndex(s=>s?.data);
    foyer.slot=first>=0?first:max(0,foyer.slots.findIndex(s=>!s));
  }
  adoptSettings(foyer.slots[foyer.slot]?.data||frontDefaults());
  $('#frontStyle').onclick=frontStyle;
  $('#frontAudio').onclick=frontAudio;
  $('#frontFull').onclick=toggleScreen;
  document.addEventListener('fullscreenchange',syncScreen);
  document.addEventListener('webkitfullscreenchange',syncScreen);
}
function describeSlot(i){
  const slot=foyer.slots[i];
  if(slot?.damaged)return '暂时无法读取，原文件保留';
  if(!slot)return '空白旅程';
  const d=slot.data,total=d.chapters.reduce((n,c)=>n+bitCount(c.lit),0);
  return [chapterMap(d.region,areaOf(d)).name||names[d.region],total+'/40 盏灯'].join(' · ');
}
function setFrontStatus(text){label($('#frontStatus'),text)}
function syncScreen(){
  const root=document.documentElement;
  const allowed=document.fullscreenEnabled||document.webkitFullscreenEnabled;
  const active=document.fullscreenElement||document.webkitFullscreenElement;
  for(const b of document.querySelectorAll('#frontFull,.fullScreen')){
    b.hidden=!allowed||!(root.requestFullscreen||root.webkitRequestFullscreen);
    label(b,active?'退出全屏':'全屏');
  }
}
async function toggleScreen(){
  const root=document.documentElement;
  try{
    if(document.fullscreenElement||document.webkitFullscreenElement)
      await (document.exitFullscreen||document.webkitExitFullscreen).call(document);
    else await (root.requestFullscreen||root.webkitRequestFullscreen).call(root);
  }catch{
    if(foyer.shown)setFrontStatus('当前浏览器不允许全屏');
    else message('当前浏览器不允许全屏',2.5);
  }
  syncScreen();
}
function frontStyle(){
  foyer.custom.realistic=realistic=!realistic;
  label($('#frontStyle'),realistic?'切到 ASCII':'切到实景');
}
async function frontAudio(){
  await soundscape.toggle();
  syncAudio();
}
function syncAudio(){
  label($('#frontAudio'),$('#sound').disabled?'声音不可用':soundscape.enabled?'静音':'开声');
  $('#frontAudio').disabled=$('#sound').disabled;
}
function markFront(b,focus=false){
  for(const other of document.querySelectorAll('#frontActions button'))other.classList.toggle('lead',other===b);
  if(focus)b?.focus({preventScroll:true});
}
function frontPage(page='home',which=foyer.slot){
  foyer.page=page;
  const root=$('#foyer'),list=$('#frontActions');
  root.dataset.page=page;
  list.replaceChildren();setFrontStatus('');
  const heading=s=>make('h2',list,'',s);
  const item=(name,fn,extra='',css='')=>{
    const b=button(list,'',()=>{if(!foyer.pending&&!busy)fn(b)},css);
    const title=make('span',b,'detail');
    make('strong',title,'',name);
    if(extra)make('small',title,'trailInfo',extra);
    b.onfocus=()=>markFront(b);
    b.onpointerenter=e=>{if(e.pointerType==='mouse')markFront(b)};
    return b;
  };
  const back=(where='home')=>item('返回',()=>frontPage(where),'','back');
  if(page==='home'){
    const current=foyer.slots[foyer.slot];
    const b=item(current?.data?'继续旅程':'开始旅程',()=>startSlot(foyer.slot),
      current?.data?describeSlot(foyer.slot):'','gold');
    b.id='startGame';
    item('自由探索',openChart).id='freeRoam';
    item('旅程存档',()=>frontPage('slots')).id='slotList';
    item('游戏设置',()=>frontPage('prefs')).id='frontPrefs';
    if(!storageOK)setFrontStatus('存储不可用，离开前请导出游记。');
    else if(current?.damaged)setFrontStatus('存档暂时无法读取，请先导出保留。');
  }else if(page==='slots'){
    heading('旅程存档');
    foyer.slots.forEach((s,i)=>{
      const b=item(slotName(i)+(s?'':'　·　新旅程'),()=>s?frontPage('record',i):startSlot(i),s?describeSlot(i):'');
      b.dataset.slot=i;
      if(foyer.slot===i&&s?.data)make('i',b,'','最近');
    });
    item('导入游记',()=>chooseProgress($('#frontStatus'),(data,line)=>{
      const blank=foyer.slots.indexOf(null);
      if(blank<0){setFrontStatus('三栏已满。请进入准备替换的旅程，在设置里导入。');return}
      foyer.imported={data,line,blank};frontPage('confirm',blank);
    }));
    back();
  }else if(page==='confirm'){
    const {line,blank,data}=foyer.imported;
    heading('导入至'+slotName(blank));
    make('p',list,'',line);
    item('确认导入',()=>startSlot(blank,null,data));
    back('slots');
  }else if(page==='record'){
    const s=foyer.slots[which];
    heading(slotName(which));make('p',list,'',describeSlot(which));
    if(s.data)item('继续旅程',()=>startSlot(which));
    item('导出游记',()=>{
      const text=s.text||JSON.stringify(s.data);
      downloadBlob(new Blob([text],{type:'application/json'}),'行灯记-'+slotName(which)+'.json');
      setFrontStatus('已请求保存游记');
    });
    if(s.data)item('重新开始',()=>frontPage('restart',which));
    back('slots');
  }else if(page==='restart'){
    heading('重新开始'+slotName(which));
    make('p',list,'','这会替换本栏的进度和照片。其他两栏不受影响。需要保留的话，请先返回导出游记。');
    item('保留原进度',()=>frontPage('record',which));
    item('确认重新开始',()=>startSlot(which,null,emptyRecord()));
  }else if(page==='offline'){
    offlinePage(list,item);back();
  }else if(page==='prefs'){
    heading('游戏设置');
    const choice=(title,values,read,cycle)=>{
      const update=b=>label(b.querySelector('i'),values[read()]);
      const b=item(title,b=>{cycle();update(b)});
      make('i',b);update(b);
    };
    choice('实景画质',['流畅','均衡','精细'],()=>fidelity,()=>{
      foyer.custom.fidelity=fidelity=(fidelity+1)%3;resize();
    });
    choice('字符密度',['疏','中','密'],()=>[.78,1,1.32].indexOf(quality),()=>{
      foyer.custom.quality=quality=quality===1?1.32:quality>1?.78:1;resize();
    });
    for(const [title,key] of [['减少镜头晃动','still'],['反转纵向','invert']]){
      choice(title,['关','开'],()=>+options[key],()=>{
        (foyer.custom.options??={})[key]=options[key]=!options[key];
      });
    }
    back();
  }
  if(page==='home'){
    const glyphs={
      startGame:'M6.5 4.7a1 1 0 0 1 1.5-.86l12 7.3a1 1 0 0 1 0 1.72L8 20.16a1 1 0 0 1-1.5-.86Z',
      freeRoam:'M12 2.3a9.7 9.7 0 1 0 .01 0M15.9 8.1l-2.41 5.39-5.39 2.41 2.43-5.39z',
      slotList:'M5 19V5a2 2 0 0 1 2-2h12v18H7a2 2 0 1 1 0-4h12M9 3v8l2.4-1.8L14 11V3',
      frontPrefs:'M3 6h3m5 0h10M3 12h10m5 0h3M3 18h5m5 0h8M6 6a2.5 2.5 0 1 0 5 0 2.5 2.5 0 1 0-5 0m7 6a2.5 2.5 0 1 0 5 0 2.5 2.5 0 1 0-5 0M8 18a2.5 2.5 0 1 0 5 0 2.5 2.5 0 1 0-5 0'
    };
    for(const [id,path] of Object.entries(glyphs)){
      $('#'+id).insertAdjacentHTML('afterbegin','<svg viewBox="0 0 24 24" aria-hidden="true"><path d="'+path+'"/></svg>');
    }
  }
  markFront(list.querySelector('button'),true);
}
function frontKey(k,e){
  if(k==='tab')return;
  if(e?.metaKey||e?.altKey||e?.ctrlKey)return;
  e?.preventDefault();
  if(foyer.pending||busy)return;
  const list=[...document.querySelectorAll('#frontActions button:not(:disabled)')];
  const index=list.findIndex(b=>b.classList.contains('lead'));
  if(k.startsWith('arrow')||k==='w'||k==='s'){
    const step=['arrowup','arrowleft','w'].includes(k)?-1:1;
    const b=list[(index+step+list.length)%list.length];
    markFront(b,true);b?.scrollIntoView({block:'nearest'});return;
  }
  if(e?.repeat)return;
  if(k==='escape'){if(foyer.page!=='home')frontPage();return}
  if(k==='9'&&foyer.page==='home')openChart();
  if(k==='n')frontAudio();
  if(k==='f')toggleScreen();
  if(k==='t')frontStyle();
  if(k==='enter'||k===' '){
    const active=document.activeElement;
    if(active?.closest('#frontUtility'))active.click();else list[index]?.click();
  }
}
function showFoyer(preview){
  foyer.opening=preview?.naturalWidth?
    {aspect:preview.naturalWidth/preview.naturalHeight,w:innerWidth,h:innerHeight,at:null}:null;
  foyer.shown=true;foyer.pending=false;book='title';paused=true;
  $('#ui').hidden=true;canvas.tabIndex=-1;
  $('#foyer').hidden=false;
  syncAudio();syncScreen();frontPage();
  label($('#frontStyle'),realistic?'切到 ASCII':'切到实景');
  soundscape.update(true);refreshScene=true;
}
async function returnHome(){
  if(busy||foyer.shown)return;
  save();
  // Carry unsaved progress in memory when a private tab denied storage.
  const data=snapshot();
  foyer.slots[foyer.slot]={data,sheet:sheetKey,dirty:sheetDirty};
  closePanel();keys.clear();restPad();fingers.clear();drag=null;
  foyer.shown=true;foyer.pending=true;foyer.custom={};
  const draft=emptyRecord();
  Object.assign(draft,{realistic,quality,fidelity,options:{...options}});
  restore(draft);
  await change(0,false,true,false);
  if(!dead)showFoyer();
}
async function startSlot(index,where=null,imported=null){
  if(foyer.pending||busy||!foyer.shown)return;
  const slot=foyer.slots[index];
  if(slot?.damaged){frontPage('record',index);return}
  foyer.pending=true;
  const data=imported||slot?.data||emptyRecord();
  const target=where?.i??data.region,area=where?.area??areaOf(data);
  storeKey=saveKeyFor(index);foyer.slot=index;sheetKey=slot?.sheet??null;
  try{localStorage.setItem(lastSlotKey,String(index))}catch{storageOK=false}
  const prevFidelity=fidelity,prevQuality=quality;
  restore(data);
  sheetDirty=!!imported||!!slot?.dirty||sheetKey===null&&prints.some(p=>Object.keys(p).length);
  adoptSettings(data);
  if(prevFidelity!==fidelity||prevQuality!==quality)resize();
  // Enter again even on the same landscape: the camera, chosen route and
  // character all belong to the record the user picked, never the backdrop.
  await change(target,false,true,area);
  if(dead)return;
  keys.clear();restPad();fingers.clear();drag=null;
  $('#foyer').hidden=true;$('#ui').hidden=false;canvas.tabIndex=0;canvas.focus({preventScroll:true});
  foyer.shown=false;foyer.pending=false;foyer.custom={};
  book=false;paused=false;realMix=Number(realistic);
  previous=performance.now();refreshScene=true;activity=clock;
  if(where?.site>=0)visit(where.site);
  save();
  if(!storageOK)message('本地空间不足或存储不可用',6,'在设置里导出游记，离开前记得保留文件。');
  else if(!slot&&!imported&&!where)message('雪岭的第一盏灯',5.7,
    handpad.used?'左摇杆出发，按 A 寻找灯台，再按 A 点亮。':touching?'推左边的摇杆出发，点「引路」寻找灯台。':'WASD 出发，拖动看四周。按空格寻找灯台，走近按 E 点亮。');
  // A title frame can still be in flight. Submit the restored world's first
  // frame in the same turn that reveals the HUD, even when the normal RAF
  // scheduler is temporarily throttling new submissions.
  soundscape.update(true);
  try{if(!dead&&!reconnecting)render()}catch(e){fail(e)}
}
// The five covers are renders of this camera at t=0. An image fitted using
// object-fit:cover keeps the original eye position and crops around its centre.
// Match its vertical focal length in the *current* viewport for the dissolve.
function frontCamera(aspect,t){
  const wide=ease(.66,1.6,aspect);
  const q=mix(1.4,1.73,wide),rot=mix(-.075,-.408,ease(.66,1.13,aspect))+.022*t;
  const d=mix(5.97,5.14,wide)+.105*t,tilt=mix(-.15,.006,wide);
  const x=(mix(.22,.38,wide)*min(2,aspect)/q)*d;
  return {q,rot,d,tilt,x};
}
function frontLens(){
  const aspect=canvas.width/canvas.height;
  const shot=frontCamera(aspect,options.still?0:sin(clock*.183));
  const cover=foyer.opening;
  if(cover){
    const f=cover.at===null?0:ease(0,1.85,clock-cover.at);
    if(f===1||innerWidth!==cover.w||innerHeight!==cover.h)foyer.opening=null;
    else{
      const first=frontCamera(cover.aspect,0);
      first.q*=max(1,aspect/cover.aspect);
      for(const key in shot)shot[key]=mix(first[key],shot[key],f);
    }
  }
  const {q,rot,d,tilt,x}=shot,c=cos(rot),s=sin(rot);
  const [u,v,w]=hero.p;
  const eye=[u-c*x-s*d,v+1.999,w-s*x+c*d];
  uniforms.set([...eye,clock,c,0,s,q/aspect,s*sin(tilt),cos(tilt),-c*sin(tilt),q,
    s*cos(tilt),-sin(tilt),-c*cos(tilt),0]);
  uniforms[26]=0;
}

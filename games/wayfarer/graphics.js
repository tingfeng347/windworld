// Device-bound resources can be reconstructed from the embedded world.
// Keep the simulation (including in-flight routes, photographs, and ledger)
// alive and never register a second set of input or animation callbacks.
let reconnecting=null;
const resets=[];
function fail(e){
  if(dead)return;
  save();
  dead=true;busy=true;soundscape.update(true);console.error(e);
  errBox.hidden=false;errBox.textContent='行灯记\n'+(e.message||e);
  const choices=document.createElement('div');
  choices.className='fallback';
  if(terrain&&!foyer.shown)button(choices,'导出游记',exportProgress);
  button(choices,'重新打开',()=>location.reload());
  errBox.append(choices);
}
// Keep one return trip on roomy devices. The lens grid and meshes are
// immutable. The two shadow textures belong to the renderer, so a returning
// world must repopulate them before drawing its first frame.
let returnModel=null;
function releaseModel(scene){
  if(scene)for(const key of ['mesh','index','joints','lights','batches'])scene[key].destroy();
}
function clearReturnModel(){
  releaseModel(returnModel);returnModel=null;
}
function roomForCache(){
  return navigator.deviceMemory?navigator.deviceMemory>4:!matchMedia('(pointer:coarse)').matches;
}
function activateWorld(next){
  const previous=model;
  model=next;
  model.cast=model.canopy=false;
  // A transfer can finish after recovery, when reconnecting is already
  // clear but the departing mesh still belongs to the lost device.
  if(previous?.owner===gpu&&!reconnecting&&!document.hidden&&roomForCache())returnModel=previous;
  else releaseModel(previous);
}
function installWorld(w,bytes){
  const split=4+new Uint32Array(bytes,0,1)[0]*12;
  const mesh=vertexUpload(new Uint8Array(bytes,4,split-4));
  const index=upload(new Uint8Array(bytes,split),'INDEX');
  const bones=new Float32Array(max(1,w.hinges.length)*8);
  w.hinges.forEach(([p,r,a,trigger],id)=>bones.set([...p,r,...a,trigger],id*8));
  activateWorld({world:w,owner:gpu,batches:compileBatches(w,bytes,split),castCamera:buildCameraIndex(bytes,split,w),
    mesh,index,lights:clusterLights(w),joints:upload(bones),count:(bytes.byteLength-split)/4});
}
const forceGL=new URLSearchParams(location.search).get('renderer')==='webgl';
// Some drivers keep the very first adapter request pending indefinitely.
// Until we create a canvas context we can switch backends without losing any
// input, GPU resources, or user state. Retire a late device exactly once.
async function acquireGraphics(timeout=7600){
  if(device)return requestDevice();
  let expired=false,handle;
  const late=requestDevice().then(d=>{
    if(expired){d?.destroy();return null}
    return d;
  });
  const cutoff=new Promise(resolve=>{
    handle=setTimeout(()=>{expired=true;resolve(null)},timeout);
  });
  try{return await Promise.race([late,cutoff])}
  finally{clearTimeout(handle)}
}
async function openGraphics(){
  const preferGL=forceGL||!!gpu?.gl;
  let next=preferGL?null:await acquireGraphics();
  if(!next&&device)throw Error('图形设备连接中断。');
  let invalid=false;
  const owned=next;
  next?.lost.then(()=>{
    invalid=true;
    if(device!==owned||dead||reconnecting)return;
    reconnecting=resumeGraphics().catch(fail).finally(()=>{reconnecting=null});
  });
  async function backend(){
    if(!next)return openWindGL();
    try{return await webGPU({shader},next)}
    catch(e){
      // Only an initial canvas can change context type. Once controls are
      // bound an interrupted session keeps its existing input handlers.
      if(device)throw e;
      console.warn('WebGPU 无法编译场景，改用 WebGL 2。',e);
      const fresh=canvas.cloneNode(false);
      canvas.replaceWith(fresh);canvas=fresh;
      next.destroy();next=null;
      return openWindGL();
    }
  }
  try{
    const [renderer,gait,lampMesh,skyMesh]=await Promise.all([backend(),inflate(gaitData),
      geometryBytes(lanternData),geometryBytes(paradeData)]);
    if(invalid&&next)throw Error('图形设备连接中断。');
    device=next;gpu=renderer;pending=0;
    // The chart is lazy. Drop handles from the previous backend now so
    // a restored world never keeps an entire lost device alive in the map.
    chartGPU=null;chartStream=null;
    if(device)device.onuncapturederror=e=>{if(device===next&&!invalid)fail(e.error)};
    document.documentElement.dataset.renderer=gpu.gl?'webgl2':'webgpu';
    params=gpu.buffer('UNIFORM',uniforms.byteLength);points=gpu.buffer('STORAGE',sprites.byteLength);
    clip=upload(new Uint8Array(gait));bindLamp(lampMesh);bindParade(skyMesh);
    shelterMap=gpu.texture(1536,1536,1,1,2);
    const side=min(3072,gpu.maxSize||3072);
    shadow=gpu.texture(side,side,1,1,2);meter=gpu.texture(1,1,1,1,1);
    mirrorParams=gpu.buffer('UNIFORM',uniforms.byteLength);
    relief=reliefAtlas();
    if(tracks)tracks.rebind();else tracks=trailSurface();
    actorDepth=gpu.texture(768,384,1,1,2);
    const charts=new Float32Array(worlds.flatMap(w=>w.celestial));
    nightLines=upload(charts);skyCount=charts.length/8*6;
    fontAtlas();
    return ()=>renderer.gl?renderer.gl.isContextLost():invalid;
  }catch(e){
    if(next&&next!==device)next.destroy();
    throw e;
  }
}
async function resumeGraphics(restored=null){
  // Never recycle a mesh from the lost device/context.
  returnModel=null;printTask=null;
  const interrupted=busy;
  if(!interrupted)save();
  busy=true;keys.clear();restPad();drag=null;fingers.clear();skyChart?.fingers.clear();document.exitPointerLock?.();
  penUp(null,true);resetPress();releaseDial(null,true);soundscape.update(true);
  if(photo)photo.lift=0;
  errBox.textContent='行灯记\n正在恢复画面…';errBox.hidden=false;
  const stamp=performance.now();
  while(resets.length&&stamp-resets[0]>30000)resets.shift();
  if(resets.length>=3)throw Error('图形设备多次断开。请先导出游记，再重新打开游戏。');
  resets.push(stamp);
  // If the next map is already inflating, its change() awaits us and owns
  // the new mesh. There is no need to reconstruct the departing world.
  const geometry=interrupted?null:await worldBytes(terrain);
  if(restored){
    // Context restoration is asynchronous. Ignore invalid handles from the
    // original generation and reconstruct all buffers from embedded data.
    let timeout;
    const expiry=new Promise((_,reject)=>{timeout=setTimeout(()=>reject(
      Error('画面未恢复，请先导出游记再重新打开游戏。')),15000)});
    try{await Promise.race([restored,expiry])}finally{clearTimeout(timeout)}
    model=sceneColor=cellColor=depth=hdr=linearDepth=mist=veil=mirror=mirrorDepth=visibleMap=null;glow=[];
  }
  for(let attempt=0;attempt<2;attempt++){
    if(attempt)await new Promise(resolve=>setTimeout(resolve,570));
    try{
      const invalid=await openGraphics();
      if(geometry)installWorld(terrain,geometry);
      resize();
      if(device)await device.queue.onSubmittedWorkDone();
      if(invalid())throw Error('图形设备再次断开。');
      if(dead)return;
      busy=interrupted;previous=performance.now();refreshScene=true;
      soundscape.update(true);
      errBox.hidden=true;
      return;
    }catch(e){
      if(dead)throw e;
      device?.destroy();
      if(attempt)throw Error('暂时无法恢复画面。请导出游记，再重新打开游戏。',{cause:e});
      console.warn(e);
    }
  }
}

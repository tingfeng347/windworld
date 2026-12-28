// Detached viewfinder. Keep the simulated clock, walk graph, map camera,
// creature pose and flight progress untouched until the photographer exits.
let photo=null;
const crops=[['原幅',0],['16∶9',16/9],['3∶2',3/2],['1∶1',1],['9∶16',9/16]];
function startPhoto(){
  if(photo||busy||book||dead)return;
  document.exitPointerLock?.();drag=null;keys.clear();restPad();fingers.clear();
  const home={eye:[uniforms[0],uniforms[1],uniforms[2]],yaw:scout?.rot??view.rot,tilt:scout?.pitch??view.tilt,q:uniforms[11]};
  photo={...home,home,focus:[.5,.5],aperture:0,ev:0,grid:false,crop:0,hide:!!view.watch?.mate,
    oldHidden:hidden,quiet:false,lift:0};
  $('#ui').classList.add('composing');
  $('#ui').classList.remove('off');
  $('#paperHUD').hidden=true;
  $('#studio').hidden=false;
  $('#stick').hidden=false;
  $('#cameraNotice').textContent='';
  frameCrop();syncStudio();soundscape.update(true);
}
function stopPhoto(){
  if(!photo)return;
  clearPrint();hidden=photo.oldHidden;photo=null;
  $('#assign').hidden=true;
  $('#studio').classList.remove('onAssignment');
  $('#studio').hidden=true;$('#ui').classList.remove('composing','quietStudio');
  $('#ui').classList.toggle('off',hidden);
  keys.clear();restPad();drag=null;fingers.clear();activity=clock;
  canvas.focus({preventScroll:true});
  soundscape.update(true);refreshScene=true;
}
function cropFrame(w,h,index){
  const aspect=crops[index][1];
  const width=aspect?min(w,Math.round(h*aspect)):w,height=aspect?min(h,Math.round(w/aspect)):h;
  return [floor((w-width)/2),floor((h-height)/2),width,height];
}
function frameCrop(){
  if(!photo)return;
  const [x,y,w,h]=cropFrame(innerWidth,innerHeight,photo.crop);
  const border=$('#frameLines');
  Object.assign(border.style,{left:x+'px',top:y+'px',width:w+'px',height:h+'px'});
  border.classList.toggle('crop',photo.crop!==0);
  border.classList.toggle('grid',photo.grid&&!photo.quiet);
  const [,,outputW,outputH]=cropFrame(canvas.width,canvas.height,photo.crop);
  label($('#negative'),outputW+' × '+outputH);
}
function photoFocus(event){
  const [x,y,w,h]=cropFrame(innerWidth,innerHeight,photo.crop);
  const a=clamp(event.clientX,x,x+w),b=clamp(event.clientY,y,y+h);
  photo.measure=true;photo.focus=[a/innerWidth,b/innerHeight];photo.aimUntil=performance.now()+1350;
  if(realistic&&!photo.aperture)photo.aperture=.47;
  syncStudio();
}
function photoLook(dx,dy){
  if(dx||dy)refreshScene=true;
  photo.yaw+=dx;photo.tilt=clamp(photo.tilt+dy,-1.555,1.555);
}
function photoZoom(delta){
  photo.q=clamp(photo.q*exp(-clamp(delta,-.62,.62)),photo.subject?.41:.81,8.1);
  syncStudio();
}
function photoMove(right,up,forward){
  const p=photo,a=p.yaw,b=p.tilt,c=cos(a),s=sin(a);
  const h=cos(b)*forward+sin(b)*up;
  const d=[right*c+s*h,up*cos(b)-forward*sin(b),s*right-c*h];
  const n=hypot(...d);
  if(n<1e-6)return;
  refreshScene=true;
  const old=p.eye;
  const end=old.map((v,i)=>v+d[i]*(1+.235/n));
  const fraction=model.castCamera(old,end);
  const factor=clamp(fraction*(n+.235)/n,0,1);
  p.eye=old.map((v,i)=>{
    const low=i===1?max(-36,terrain.sea+.25):-164,high=i===1?174:164;
    return clamp(v+d[i]*factor,min(low,v),max(high,v));
  });
}
function photoShift(x,y){
  const size=13/(innerHeight*photo.q);
  photoMove(-x*size,y*size,0);
}
function photoTick(dt){
  const key=k=>Number(keys.has(k));
  const side=key('d')-key('a')+pad.x+stickInput.x,front=key('w')-key('s')-pad.z-stickInput.z,v=key('e')-key('q')+photo.lift+stickInput.lift;
  const surveyScale=view.survey?max(1,view.range/46):1;
  const amount=dt*(keys.has('shift')||pad.boost||stickInput.boost?16.7:4.83)*surveyScale/max(1,hypot(side,v,front));
  photoLook((key('arrowright')-key('arrowleft'))*dt*1.39,(key('arrowdown')-key('arrowup'))*dt*1.08);
  if(side||front||v)photoMove(side*amount,v*amount,front*amount);
}
function photoKey(k){
  const p=photo;
  if(k==='escape'||k==='b'){stopPhoto();return}
  if(p.subject){
    if(k==='enter'){queuePrint();return}
    if(k===' '||k==='r'){arrangePicture();return}
  }
  if(k==='r'){
    Object.assign(p,p.home,{focus:[.5,.5],ev:0,aperture:0,hide:false});
    p.aimUntil=0;p.locked=false;p.measure=false;
  }
  if(k==='h')p.quiet=!p.quiet;
  if(k==='i')p.hide=!p.hide;
  if(k==='g')p.grid=!p.grid;
  if(k==='c')p.crop=(p.crop+1)%crops.length;
  if(k==='='||k==='-')photoZoom(k==='='?-.18:.18);
  if(k==='x'){captureQueued=true;return}
  if(k==='t'){realistic=!realistic;save()}
  if(k==='v')cycleQuality();
  frameCrop();syncStudio();refreshScene=true;
}
function syncStudio(){
  if(!photo)return;
  const p=photo;refreshScene=true;
  if(p.aperture>0&&!p.locked)p.measure=true;
  const studio=$('#studio');
  studio.classList.toggle('quiet',p.quiet);
  $('#ui').classList.toggle('quietStudio',p.quiet);
  label($('#sceneLabel'),(terrain.name||names[region])+'　/　'+(ride?terrain.flight.name:view.watch?.sky?'观星':view.watch?(view.watch.name||wonders[region].name):terrain.sites[zone]?.name||'远游'));
  label($('#switchFilm'),realistic?'切到 ASCII':'切到实景');
  label($('#cropFormat'),crops[p.crop][0]);
  $('#ruleOfThirds').setAttribute('aria-pressed',String(p.grid));
  $('#actorVisibility').setAttribute('aria-pressed',String(p.hide));
  label($('#actorVisibility'),p.hide?'显示旅人':'隐去旅人');
  $('#blurLine').hidden=!realistic;
  $('#aperture').value=p.aperture;
  $('#ev').value=p.ev;
  label($('#apertureValue'),Math.round(100*p.aperture)+'%');
  label($('#exposureValue'),(p.ev>0?'+':'')+p.ev.toFixed(1));
  label($('#viewAngle'),Math.round(360*Math.atan(1/p.q)/PI)+'°');
  const reticle=$('#reticle');
  reticle.style.left=100*p.focus[0]+'%';reticle.style.top=100*p.focus[1]+'%';
}
function studioTick(){
  syncAssignment();
  $('#reticle').hidden=!realistic||!photo.aperture||!(photo.aimUntil>performance.now());
  if(photo.clearNotice&&performance.now()>photo.clearNotice){
    $('#cameraNotice').textContent='';photo.clearNotice=0;
  }
}
function cameraNotice(text){
  if(!photo)return;
  label($('#cameraNotice'),text);photo.clearNotice=performance.now()+1800;
}
function initStudio(){
  $('#camera').onclick=startPhoto;
  for(const button of document.querySelectorAll('#studio [data-key]')){
    button.onclick=()=>{if(photo)photoKey(button.dataset.key)};
  }
  for(const [id,action] of [['ev','ev'],['aperture','aperture']]){
    const input=$('#'+id);
    input.oninput=()=>{if(photo){photo[action]=Number(input.value);syncStudio()}};
    input.onpointerup=()=>input.blur();
  }
  for(const b of document.querySelectorAll('[data-lift]')){
    b.onpointerdown=e=>{
      if(!photo)return;
      photo.lift=Number(b.dataset.lift);b.setPointerCapture(e.pointerId);e.preventDefault();
    };
    b.onpointerup=b.onpointercancel=b.onlostpointercapture=()=>{if(photo)photo.lift=0};
  }
  window.addEventListener('blur',()=>{if(photo)photo.lift=0});
}

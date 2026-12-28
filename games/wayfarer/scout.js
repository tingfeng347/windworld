// An independent paper scout. It never writes the traveler's ground pose,
// discoveries, climb, or walked trail sectors. Only a confirmed marker can
// take over navigation after the camera has returned to the traveler.
let scout=null;
function closestTrail(w,p){
  if(w.open){
    const mark=fieldPin(w,p[0],p[2]);
    if(mark){
      const item=groundAt(w,...mark.p).item;
      if(item.site)return {id:item.id,p:w.sites[item.id].p,name:w.sites[item.id].name,gap:flat(w.sites[item.id].p,p)};
      if(item.field)return {id:MARK,mark,p:mark.p,name:mark.note,gap:0};
    }
  }
  // Measure horizontally. On overlapping bridges prefer the uppermost lane
  // below the bird. A lane above the bird is the last fallback.
  let candidate=null,best=Infinity;
  const rank=(at,h)=>h+.042*abs(p[1]-at)+(at>p[1]+.26?42:0);
  for(const [id,s] of w.sites.entries()){
    const gap=flat(p,s.p),score=rank(s.p[1],max(0,gap-s.r*.86));
    if(score<best){
      candidate={id,p:s.p,name:s.name,gap};best=score;
    }
  }
  for(const e of w.paths){
    for(let i=1;i<e.line.length;i++){
      const a=e.line[i-1],b=e.line[i];
      const x=b[0]-a[0],z=b[2]-a[2],dx=p[0]-a[0],dz=p[2]-a[2];
      const t=clamp((dx*x+dz*z)/max(.0001,x*x+z*z),0,1);
      const gap=hypot(dx-x*t,dz-z*t);
      const score=rank(mix(a[1],b[1],t),gap)+.073;
      if(score>=best)continue;
      const mark=markOn(w,e,i,t);
      if(!mark)continue;
      const under=groundAt(w,...mark.p,.09);
      if(under.item.site){
        const id=under.item.id,site=w.sites[id];
        candidate={id,p:site.p,name:site.name,gap:flat(site.p,p)};
      }else candidate={id:MARK,mark,p:mark.p,name:mark.note,gap};
      best=score;
    }
  }
  return candidate;
}
function scoutPoint(){
  const [x,y,z]=hero.p;
  return [x,y+1.71,z];
}
function liftScout(){
  if(ride||view.watch||instrument||photo||book||busy||scout)return;
  if(view.survey)survey(false);
  if(typeof soundscape!=='undefined')soundscape.flight();
  $('#paperFade').classList.remove('clear');$('#paperFade').style.opacity='0';
  document.exitPointerLock?.();drag=null;keys.clear();restPad();fingers.clear();
  autoWalk=false;until=0;
  const yaw=view.yaw,p=scoutPoint();
  scout={p,velocity:[0,0,0],angle:PI-yaw,yaw,tilt:.266,rot:view.rot,pitch:view.tilt,
    range:6.47,zoom:view.zoom,bank:0,rise:0,lift:0,clearance:1,age:0,phase:0,returning:false,
    link:null,check:-1,home:!hidden,free:1,visible:0};
  reveal();$('#ui').classList.add('flying');$('#stick').hidden=false;$('#paperHUD').hidden=false;
  canvas.focus({preventScroll:true});
}
function foldScout(destination=null){
  if(!scout)return;
  const show=scout.home;
  scout=null;drag=null;keys.clear();restPad();fingers.clear();
  $('#ui').classList.remove('flying');
  $('#paperHUD').hidden=true;
  $('#paperFade').classList.add('clear');$('#paperFade').style.opacity='0';
  if(show||destination)reveal();
  else{hidden=true;$('#ui').classList.add('off')}
  if(destination){
    survey(true);
    mapChoice(destination.id,destination.mark);
  }
  view.lastLens=clock;activity=clock;
  save();
}
function recallScout(pin=false){
  if(!scout||scout.returning)return;
  const s=scout;
  s.returning=true;s.lift=0;s.link=pin?closestTrail(terrain,s.p):null;
  if(options.still)foldScout(s.link);
}
function scoutCommand(k){
  if(!scout||scout.returning)return;
  const s=scout;
  if(['z','escape','r'].includes(k)){recallScout();return}
  if(k==='e'||k==='m'){recallScout(true);return}
  if(k==='n'){soundscape.toggle();return}
  if(k==='h'){hidden=!hidden;$('#ui').classList.toggle('off',hidden);return}
  if(k==='b'){startPhoto();return}
  if(k==='x'){captureQueued=true;return}
  if(k==='t'){realistic=!realistic;save();return}
  if(k==='v'){cycleQuality();return}
  if(k==='l'){changeLight();return}
  if(k==='f'){s.range=s.range<1.25?6.47:0;return}
  if(k==='-'||k==='='){zoomBy(k==='-'?.25:-.25);return}
  if(k==='p'||k==='j'||k==='k'||k==='?'||k==='/'||/^[1234]$/.test(k)){
    foldScout();command(k);
  }
}
function flyVector(s,move){
  const n=hypot(...move);
  if(n<.00001)return 1;
  // Sweep past the next point so even the shortest step retains a margin.
  const reach=n+.524;
  const tip=s.p.map((x,i)=>x+move[i]*reach/n);
  const hit=model.castCamera(s.p,tip);
  const fraction=hit===1?1:clamp((hit*reach-.19)/n,0,1);
  const floor=region===3?-22:terrain.sea+.69;
  for(let i=0;i<3;i++){
    s.p[i]=clamp(s.p[i]+move[i]*fraction,i===1?floor:-102,i===1?104:102);
  }
  return fraction;
}
function scoutStep(dt){
  const s=scout;
  const down=k=>Number(keys.has(k)),speed=down('shift')||pad.boost||stickInput.boost?23.5:12.1;
  s.age+=dt;followView(dt);
  pulse=max(0,pulse-dt*.27);
  if(s.returning){
    s.phase=max(0,s.phase-dt/.418);
    if(!s.phase)foldScout(s.link);
    return;
  }
  s.phase=min(1,s.phase+dt/(options.still?.03:.64));
  s.yaw+=dt*1.86*(down('arrowright')-down('arrowleft'));
  s.tilt=clamp(s.tilt+dt*1.33*(down('arrowdown')-down('arrowup')),-1.297,1.517);
  const response=1-exp(-dt*13);
  s.rot+=angle(s.yaw-s.rot)*response;s.pitch=mix(s.pitch,s.tilt,response);
  s.zoom=mix(s.zoom,s.range,1-exp(-dt*7.1));
  const x=down('d')-down('a')+pad.x+stickInput.x,z=down('w')-down('s')-pad.z-stickInput.z;
  const vertical=down(' ')-max(down('c'),down('q'))+s.lift+stickInput.lift;
  const v=speed/max(1,hypot(x,z,vertical));
  const dx=x*cos(s.yaw)+z*sin(s.yaw),dz=x*sin(s.yaw)-z*cos(s.yaw);
  if(vertical||x||z)s.free=0;
  const lift=vertical*v*.862+s.free*4.6*(1-ease(.23,.93,s.age));
  const target=[dx*v,lift,dz*v];
  const move=[];
  for(let i=0;i<3;i++){
    s.velocity[i]=mix(s.velocity[i],target[i],1-exp(-dt*(options.still?42:7.1)));
    move.push(s.velocity[i]*dt);
  }
  const hit=flyVector(s,move);
  if(hit<1){
    for(const i of [1,0,2]){
      if(abs(move[i])<.0001)continue;
      const step=[0,0,0];step[i]=move[i]*(1-hit);
      if(flyVector(s,step)<.98)s.velocity[i]*=.28;
    }
  }
  const flatSpeed=hypot(s.velocity[0],s.velocity[2]);
  const direction=flatSpeed>.5?atan2(s.velocity[0],s.velocity[2]):s.angle;
  const turn=angle(direction-s.angle);
  s.angle+=turn*(1-exp(-8*dt));
  s.bank=mix(s.bank,clamp(-turn*.64-.186*x,-.62,.62),1-exp(-dt*6.7));
  s.rise=mix(s.rise,clamp(s.velocity[1]*.039,-.53,.53),1-exp(-dt*6.3));
  hero.stride*=exp(-dt*18);
  hero.visualY=mix(hero.visualY,hero.p[1],1-exp(-dt*25));
  if(clock>s.check){
    s.near=closestTrail(terrain,s.p);s.check=clock+.085;
  }
}
function scoutLens(){
  const s=scout;
  const t=ease(.004,.997,s.phase),k=sin(s.pitch),h=cos(s.pitch);
  const c=cos(s.rot),v=sin(s.rot);
  const height=.73*ease(.68,5.51,s.zoom);
  const ideal=[s.p[0]-v*h*s.zoom,s.p[1]+k*s.zoom+height,s.p[2]+c*h*s.zoom];
  const clearance=s.zoom<.1?1:model.castCamera(s.p,ideal);
  const dt=clamp(clock-(s.lastFrame??clock),0,.1);s.lastFrame=clock;
  s.clearance=min(clearance,mix(s.clearance,clearance,1-exp(-dt*6.5)));
  const eye=blend(s.p,ideal,s.clearance);
  const delta=length3(eye,s.p);
  const opening=s.phase<1&&(!s.returning||length3(s.p,hero.p)<13);
  const rot=opening?view.rot+angle(s.rot-view.rot)*t:s.rot;
  const tilt=opening?mix(view.tilt,s.pitch,t):s.pitch;
  const base=opening?clearLens([view.focus[0]-sin(view.rot)*cos(view.tilt)*view.zoom,
      view.focus[1]+sin(view.tilt)*view.zoom,view.focus[2]+cos(view.rot)*cos(view.tilt)*view.zoom]).eye:eye;
  const pos=blend(base,eye,t);
  const fp=1-ease(.6,1.58,length3(pos,scoutPoint()));
  s.visible=ease(.78,1.82,delta)*t;
  return {eye:pos,fp,rot,tilt,zoom:0};
}
function setPaper(){
  if(!scout)return;
  const s=scout,forward=hypot(s.velocity[0],s.velocity[2]);
  const scale=photo?(photo.hide?0:ease(.7,1.62,length3(photo.eye,s.p))):s.visible;
  uniforms.set([...s.p,scale,s.angle,s.rise,s.bank,min(1,forward/16)],188);
}
function paperLight(at){
  const s=scout;
  if(!s||photo?.hide||s.visible<.02)return;
  const [x,y,z]=s.p;
  for(let i=0;i<38;i++){
    const t=(clock*1.04+i*.618)%1,d=.136*(1+t);
    const theta=i*1.57+t*5.74;
    const a=x-sin(s.angle)*.636-s.velocity[0]*t*.188;
    const b=z-cos(s.angle)*.636-s.velocity[2]*t*.188;
    at(a+d*sin(theta),y-.24-t*.52-s.velocity[1]*t*.177,b+d*cos(theta),
       i%4?materials.Light:materials.Glow,(1-t)*s.visible*.764);
  }
}
function scoutHud(camera){
  const s=scout;
  const veil=s.returning&&length3(s.p,hero.p)>=13?1-ease(0,.74,s.phase):0;
  $('#paperFade').style.opacity=String(veil);
  if(veil)$('#paperFade').classList.remove('clear');
  $('#paperHUD').hidden=hidden||!!photo;
  if(!s.near||hidden||photo)return;
  const bearing=(Math.round(s.rot*180/PI)%360+360)%360;
  label($('#paperHeight'),String(bearing).padStart(3,'0')+'°　↑ '+Math.round(s.p[1])+' m');
  label($('#paperStyle'),realistic?'ASCII':'实景');
  label($('#paperView'),s.range<1.25?'跟随':'第一人称');
  label($('#paperMode'),s.zoom<.85?'纸鹤视野':'纸鹤探路');
  label($('#paperDestination'),s.near.name);
  label($('#paperDistance'),Math.round(s.near.gap)+' m');
  const xy=projectToMap(s.near.p,camera);
  const dot=$('#paperTarget');
  dot.hidden=!xy||xy[0]<16||xy[1]<64||xy[0]>innerWidth-16||xy[1]>innerHeight-86;
  if(!dot.hidden){dot.style.left=xy[0]+'px';dot.style.top=xy[1]+'px'}
}
function initScout(){
  $('#launchScout').onclick=liftScout;
  for(const b of document.querySelectorAll('#paperHUD button[data-key]'))
    b.onclick=()=>command(b.dataset.key);
  for(const b of document.querySelectorAll('#paperHUD [data-height]')){
    const reset=()=>{if(scout)scout.lift=0};
    b.onpointerdown=e=>{
      if(!scout)return;
      b.setPointerCapture(e.pointerId);scout.lift=Number(b.dataset.height);
      e.preventDefault();
    };
    b.onlostpointercapture=b.onpointerup=b.onpointercancel=reset;
  }
  window.addEventListener('blur',()=>{if(scout)scout.lift=0});
}

// A dial lives in each landscape. Snap positions are persisted as twelfths
// of a revolution. Angular interpolation and dragging never mutate the save.
function initialRings(index){
  return [[2,9,5],[8,1,6],[3,7,10],[11,4,8]][index];
}
function readRings(record,index,strict){
  if(record==null)return initialRings(index);
  if(Array.isArray(record)&&record.length===3&&record.every(n=>Number.isInteger(n)&&n>=0&&n<12))
    return record.slice();
  if(strict)throw Error('景盘的转角超出范围');
  return initialRings(index);
}
let instrument=null;
const dialTick=PI/6;
const chaptersLight=['金色雪晨','林间晨雾','星河夜市','碧海晴空'];
const atInstrument=()=>waypoint===terrain.dial?.site;
function wheelHint(i){
  return chapters[i].revealed?'重看景盘':'拼合景盘';
}
function startInstrument(){
  if(busy||photo||ride||view.survey||instrument||!atInstrument())return;
  const ch=chapters[region],target=ch.rings.map(n=>n*dialTick);
  const done=ch.rings.every(n=>n===0);
  if(done)ch.revealed=true;
  instrument={active:max(0,ch.rings.findIndex(n=>n!==0)),live:target.slice(),target,
    since:clock,closing:false,grab:null,done,reveal:-10,opacity:0,quiet:false,lastTurn:-10};
  keys.clear();autoWalk=false;restPad();drag=null;fingers.clear();document.exitPointerLock?.();
  until=0;
  $('#ui').classList.add('atDial');
  $('#glass').hidden=false;$('#glass').classList.remove('silent');
  $('#glassName').textContent=terrain.dial.name;
  $('#glassRegion').textContent=terrain.sites[terrain.dial.site].name;
  syncInstrument();canvas.focus({preventScroll:true});
}
function closeInstrument(){
  const g=instrument;
  if(!g||g.closing)return;
  releaseDial(null,true);
  if(chapters[region].rings.every(n=>n===0))chapters[region].revealed=true;
  g.closing=true;g.since=clock;
  keys.clear();save();
  $('#glass').hidden=true;
}
function syncInstrument(){
  const g=instrument;
  if(!g||g.closing)return;
  const ch=chapters[region],solved=ch.rings.filter(v=>v===0).length;
  label($('#glassStatus'),g.done?'景盘已合　·　'+chaptersLight[region]:realistic?'把三枚金钉转到顶端，接合画面':'让三圈中的  ^  都指向上方');
  label($('#glassStyle'),realistic?'切到 ASCII':'切到实景');
  label($('#glassProgress'),g.done?'三环合一':solved+' / 3');
  for(let k=0;k<3;k++){
    const el=$('#ring'+k);
    el.setAttribute('aria-pressed',g.active===k?'true':'false');
    el.classList.toggle('aligned',ch.rings[k]===0);
  }
  $('#glassPlay').hidden=g.done;
  $('#glassSolved').hidden=!g.done;
  label($('#glassLight'),(ch.alternate?'恢复原景':'开启'+chaptersLight[region]));
}
function ringAt(k){
  if(!instrument.done&&!instrument.grab)instrument.active=(k+3)%3;
}
function ringTurn(amount){
  const g=instrument;
  if(g.done||g.grab)return;
  const k=g.active,ch=chapters[region];
  const n=(ch.rings[k]+amount%12+12)%12;
  const a=n*dialTick;
  if(n!==ch.rings[k]){
    if(n===0)soundscape.signal();else soundscape.click();
  }
  ch.rings[k]=n;
  g.target[k]+=angle(a-g.target[k]);
  save();
}
function ringSnap(){
  const g=instrument;
  if(g.grab||g.done)return;
  const rings=chapters[region].rings;
  if(!rings[g.active])ringAt(max(0,rings.findIndex(n=>n!==0)));
  ringTurn(-rings[g.active]);
  const k=rings.findIndex(n=>n!==0);
  if(k!==-1)ringAt(k);
}
function dialCommand(k){
  const g=instrument;
  if(!g||g.closing)return;
  if(k==='escape'||k==='e'){closeInstrument();return}
  if(k==='h'){g.quiet=!g.quiet;$('#glass').classList.toggle('silent',g.quiet)}
  if(k==='x')captureQueued=true;
  if(k==='t'){realistic=!realistic;save()}
  if(k==='v')cycleQuality();
  if(k==='n')soundscape.toggle();
  if(k==='r'&&!g.grab){
    const ch=chapters[region];ch.rings=initialRings(region);
    g.target=ch.rings.map((n,i)=>g.live[i]+angle(n*dialTick-g.live[i]));
    g.done=false;g.active=0;g.reveal=-10;save();
  }
  if(k==='l'&&g.done)changeLight();
  if(k==='a'||k==='arrowleft')ringTurn(1);
  if(k==='d'||k==='arrowright')ringTurn(-1);
  if(k==='w'||k==='arrowup')ringAt(g.active-1);
  if(k==='s'||k==='arrowdown')ringAt(g.active+1);
  if(/^[123]$/.test(k))ringAt(Number(k)-1);
  if(k===' ')ringSnap();
  syncInstrument();
}
function changeLight(){
  if(terrain.open){
    const ch=travelLog();
    ch.twilight=!ch.twilight;
    message(ch.twilight?['极光夜','萤火夜','灯市黄昏','夕照'][region]:['破晓','夏日','午后','蓝天'][region],2.6);
    save();
    return;
  }
  const ch=chapters[region];
  if(!ch.revealed){message('去'+worlds[region].sites[worlds[region].dial.site].name+'拼合景盘',3.1);return}
  ch.alternate=!ch.alternate;
  if(!instrument)message(ch.alternate?chaptersLight[region]:'恢复原景',2.6);
  save();
}
function glassStep(dt){
  const g=instrument,ch=chapters[region];
  const rate=dt/(options.still?.018:g.closing?.46:.65);
  g.opacity=clamp(g.opacity+(g.closing?-rate:rate),0,1);
  if(!g.opacity&&g.closing){
    instrument=null;$('#ui').classList.remove('atDial');
    keys.clear();restPad();activity=clock;
    if(g.done&&g.reveal>0)message(terrain.dial.name+'　·　景盘已合',5.7,
        (touching?'在游记中切换':'按 L 切换')+'「'+chaptersLight[region]+'」');
    return;
  }
  for(let i=0;i<3;i++){
    const snap=g.grab?.ring===i?1:1-exp(-dt*(options.still?130:19));
    g.live[i]=mix(g.live[i],g.target[i],snap);
  }
  if(!g.grab&&!g.done&&ch.rings.every(n=>n===0)&&g.live.every(a=>abs(angle(a))<.015)){
    ch.revealed=true;g.done=true;g.reveal=clock;
    g.live=g.target.slice();save();syncInstrument();
  }
}
// Interpolate the existing camera into the axle view, keeping the walking
// pose and the previous lens settings untouched for the return trip.
function applyInstrument(){
  if(terrain.open){uniforms[187]=1-(view.daylight||0);return}
  if(terrain.inside){uniforms[187]=view.daylight||0;return}
  const g=instrument,ref=terrain.dial,ch=chapters[region];
  const k=g?ease(0,1,g.opacity):0;
  const turns=g?g.live:ch.rings.map(n=>n*dialTick);
  const solved=g?g.done:ch.rings.every(n=>n===0);
  uniforms.set([...ref.p,ref.rotation,...turns,g&&!g.done?g.active:-1,k,
    g?clock-g.reveal:12,Number(solved),view.daylight||0],176);
  if(k===0)return;
  const a=ref.rotation,ratio=canvas.width/canvas.height;
  const actual=min(2.03,ratio*2.43,innerHeight<520?1.56:2.03);
  const q=mix(uniforms[11],actual,k);
  const yaw=view.rot+k*angle(-a-view.rot),tilt=view.tilt*(1-k);
  const c=cos(yaw),s=sin(yaw),v=sin(tilt),w=cos(tilt);
  const to=[ref.p[0]+sin(a)*5,ref.p[1],ref.p[2]+cos(a)*5];
  const eye=blend(uniforms,to,k);
  if(!options.still)eye[1]+=.72*sin(PI*k);
  uniforms.set([...eye,clock,c,0,s,q/ratio,s*v,w,-c*v,q,s*w,-v,-c*w,0]);
  uniforms[26]=max(uniforms[26],ease(.0,.53,k));
  uniforms[30]*=1-k;
  uniforms[47]=0;
  uniforms[165]=k;
}
function dialRay(e){
  const dx=e.clientX-innerWidth/2,dy=innerHeight/2-e.clientY;
  // Only active at the straight-on end of the camera move. Invert the lens
  // at the exact stepped depth of each glass plate, in CSS pixels.
  const distance=2*hypot(dx,dy)/(innerHeight*uniforms[11]);
  const ring=clamp(floor(distance*4.972/.54),0,2);
  return {ring,theta:atan2(dy,dx),radius:distance*(4.935+.026*ring)};
}
function grabDial(e){
  const g=instrument;
  if(g.opacity<.97||g.done||g.closing||g.grab)return;
  const {ring,theta,radius}=dialRay(e);
  if(radius<.065||radius>1.77)return;
  ringAt(ring);syncInstrument();
  g.grab={ring,id:e.pointerId,last:theta,total:0,base:g.target[ring]};
  canvas.setPointerCapture(e.pointerId);
}
function moveDial(e){
  const grab=instrument.grab;
  if(!grab||grab.id!==e.pointerId)return;
  const {theta,radius}=dialRay(e);
  if(radius<.08)return;
  grab.total+=angle(theta-grab.last);
  grab.last=theta;instrument.target[grab.ring]=grab.base+grab.total;
}
function releaseDial(e,cancel=false){
  const g=instrument,grab=g?.grab;
  if(!grab||(e&&grab.id!==e.pointerId))return;
  g.grab=null;g.target[grab.ring]=grab.base+(cancel?0:grab.total);
  ringTurn(cancel?0:Math.round(grab.total/dialTick));
  syncInstrument();
}
function initInstrument(){
  for(const b of document.querySelectorAll('#glass button'))b.onclick=()=>dialCommand(b.dataset.turn);
  window.addEventListener('blur',()=>releaseDial(null,true));
  canvas.addEventListener('lostpointercapture',e=>releaseDial(e,true));
}

// The paper lantern and the other lights share the normal world depth
// buffers. The player's feet, viewing direction and walking route stay put.
let paradeGPU,festival=null;
const lightOnsets=[
  [[-1,25,57],.043,'雪岭飞灯'],[[2,22,52],-.12,'树梢萤灯'],
  [[-6,20,54],-.036,'千窗月灯'],[[4,23,55],-.211,'云帆风灯']
];
const silkNames=['朱砂','青瓷','金橘','海棠','靛蓝'];
const lanternCount=417;
function bindParade(bytes){
  const split=4+new Uint32Array(bytes,0,1)[0]*12;
  const data=new Float32Array(lanternCount*12);
  paradeGPU={mesh:vertexUpload(new Uint8Array(bytes,4,split-4)),index:upload(new Uint8Array(bytes,split),'INDEX'),
    data,transforms:gpu.buffer('STORAGE',data.byteLength),paper:gpu.texture(512,512,1,1,5)};
  if(festival)festival.dirty=true;
}
function lightSeeds(){
  let seed=19644+region*167;
  const random=()=>((seed=(Math.imul(seed,1664525)+1013904223)>>>0)*2.3283064365386963e-10);
  return Array.from({length:lanternCount},(_,k)=>{
    const road=terrain.paths[k%terrain.paths.length];
    const p=road.line[floor(random()*road.line.length)];
    return {p:p.slice(),phase:random()*6.2831853,lag:random()*16,
      size:.76+.53*random(),rate:1.33+random()*1.22,radius:5.1+random()*22.7,
      pitch:random()*2-1,dy:random()*91,wind:random()*.31-.18,
      hue:[[0,2,2,3],[2,1,3,2],[4,2,0,2],[0,2,3,1]][region][k%4]};
  });
}
function resetParade(){
  const l=festival;
  Object.assign(l,{t:0,air:false,hold:false,yaw:0,pitch:0,magnify:1,style:0,wind:[0,0],
    yawAim:0,pitchAim:0,zoomAim:1,offset:[0,0],tip:'',quiet:false});
  keys.clear();restPad();drag=null;fingers.clear();
  canvas.classList.add('writing');
}
async function lightFestival(){
  if(festival||busy||dead||book||scout||photo||talk||desk||instrument)return;
  if(ride){message('到站后再放灯',2.5);return}
  const area=areaOf(),map=view.survey;
  reveal();closePlanner();survey(false);view.watch=null;autoWalk=false;
  document.exitPointerLock?.();keys.clear();restPad();fingers.clear();drag=null;
  if(area)await change(region);
  if(dead||areaOf()||busy)return;
  const c=document.createElement('canvas');c.width=c.height=512;
  const sheet=copySilk(chapters[region].silk)||newSilk(region);
  festival={area,map,ctx:c.getContext('2d',{willReadFrequently:true}),mask:new Uint8Array(512*512),
    sheet,undo:[],dirty:true,seeds:lightSeeds(),time:0,window:null};
  resetParade();
  $('#ui').hidden=true;$('#skyFair').hidden=false;
  label($('#fairName'),lightOnsets[region][2]);soundscape.pin();
  paradeHUD();save();
}
async function closeFestival(){
  if(!festival||busy)return;
  penUp(null);saveSilk();
  const {area,map}=festival;
  festival=null;keys.clear();fingers.clear();drag=null;restPad();
  canvas.classList.remove('writing');$('#skyFair').hidden=true;
  $('#ui').hidden=false;
  if(area)await change(region,map,false,area);
  else if(map)survey(true);
  canvas.focus({preventScroll:true});save();
}
function paperNotice(t){
  if(festival){festival.tip=t;festival.until=festival.time+2.29}
}
function lightUp(){
  const l=festival;
  if(!l.air){
    penUp(null);l.sheet={...l.sheet,flown:true};l.air=true;saveSilk();
    canvas.classList.remove('writing');
    l.tip='';soundscape.unfold();
  }else{
    l.hold=!l.hold;
    paperNotice(l.hold?'风停了':'随风而行');
  }
  keys.clear();fingers.clear();drag=null;
}
function paradeStep(dt){
  const l=festival;l.time+=dt;
  if(!l.hold){
    clock+=dt;
    if(l.air)l.t+=dt;
  }
  if(!l.air)return;
  const axis=(a,b)=>Number(keys.has(a))-Number(keys.has(b));
  paradeLook(axis('arrowright','arrowleft')*dt*1.41,axis('arrowdown','arrowup')*dt*.94);
  const a=l.yaw+lightOnsets[region][1];
  const x=axis('d','a')+stickInput.x,z=axis('s','w')+stickInput.z;
  if(!l.hold){
    const norm=1/max(1,hypot(x,z));
    const vx=norm*(x*cos(a)-z*sin(a)),vz=norm*(x*sin(a)+z*cos(a));
    for(let k=0;k<2;k++){
      const out=l.offset[k];
      const dir=k?vz:vx;
      const limit=out*dir>0?1-ease(16,24,abs(out)):1;
      l.wind[k]=mix(l.wind[k],5.13*dir*limit,1-exp(-dt*2.6));
      l.offset[k]=clamp(out+dt*l.wind[k],-25,25);
    }
  }
  const easeIn=1-exp(-dt*(options.still?25:10.61));
  l.yaw=mix(l.yaw,l.yawAim,easeIn);l.pitch=mix(l.pitch,l.pitchAim,easeIn);
  l.magnify=mix(l.magnify,l.zoomAim,easeIn);
}
function paradeLook(dx,dy){
  const l=festival;
  if(!l?.air)return;
  l.yawAim+=dx;
  l.pitchAim=clamp(l.pitchAim+dy,-1.13,1.05);
}
function driftLantern(dx,dy){
  const l=festival;
  if(!l?.air||l.hold)return;
  // Two-finger translation moves the light in horizontal world space. A
  // symmetrical pinch has zero translation and changes only the distance.
  const step=15/min(innerWidth,innerHeight);
  l.offset[0]=clamp(l.offset[0]+step*(dx*cos(l.rot)-dy*sin(l.rot)),-25,25);
  l.offset[1]=clamp(l.offset[1]+step*(dx*sin(l.rot)+dy*cos(l.rot)),-25,25);
}
function paradeZoom(delta){
  const l=festival;
  if(l?.air)l.zoomAim=clamp(l.zoomAim*exp(clamp(delta,-.493,.493)),.37,4.25);
}
function flyLamp(l){
  const t=l.t;
  const [base,angle]=lightOnsets[region];
  // The upward speed approaches terminal velocity, then settles at a
  // temperature inversion. Wind and small oscillations are continuous.
  const phase=t-1.14*(1-exp(-t/1.14));
  const slip=ease(0,5,t),drift=1-exp(-phase*.033);
  const rise=57.47*(1-exp(-phase*.047));
  const main=[base[0]+[8,-12,11,-9][region]*drift+slip*(l.offset[0]+2.63*sin(t*.264)),
     base[1]+rise+slip*.312*sin(t*1.37),base[2]-40*drift+slip*(l.offset[1]+1.48*cos(t*.31))];
  const move=options.still?.18:1;
  return {main,rise,turn:angle+slip*move*(.187*sin(t*.897)-.093*t),
    swing:move*slip*.039*cos(1.371*t),roll:move*slip*(.051*sin(t*1.74)+.006*l.wind[0])};
}
function festivalLens(){
  const l=festival,t=l.t;
  if(l.dirty)silkTexture(l);
  const lamp=flyLamp(l);l.lamp=lamp;
  const {main}=lamp;
  const ratio=canvas.width/canvas.height;
  const q=min(1.85,2.41*ratio);
  const windowSize=min(innerHeight*(innerHeight<501?.33:.395),innerWidth*.65);
  const start=.4+.28*q*innerHeight/windowSize;
  const frame=ease(0,4.23,t),valley=ease(4.3,18,t);
  const f=options.still?0:1;
  const rot=lightOnsets[region][1]+l.yaw+f*frame*.36*sin(t*.123);
  const pitch=clamp(l.pitch+frame*mix(-.113,.377,valley)+.28*ease(1.42,3.4,l.magnify)*frame,-1.21,1.47);
  const range=max(1.42,(start+(2.75+1.31*valley)*frame)*l.magnify);
  const v=sin(pitch),w=cos(pitch),c=cos(rot),s=sin(rot);
  // Place the centre of the paper at 46% of the screen when writing.
  const dy=(1-frame)*.084*(start-.4)/q;
  const eye=[main[0]-s*w*range,main[1]+v*range-dy,main[2]+c*w*range];
  l.window={left:(innerWidth-windowSize)*.5,top:innerHeight*.458-windowSize*.5,size:windowSize};
  l.eye=eye;l.range=range;l.rot=rot;
  uniforms.set([...eye,clock,c,0,s,q/ratio,s*v,w,-c*v,q,s*w,-v,-c*w,0]);
  uniforms[29]=0;uniforms[30]=range;uniforms[26]=1;uniforms[165]=1;
  uniforms[47]=0;uniforms[187]=Number(region===2);
  uniforms[158]=uniforms[59]=0;uniforms[202]=1;
  uniforms[uniforms.length-4]*=.29;
  writeParade(l);
}
function writeParade(l){
  const {data,transforms}=paradeGPU;
  const {main,turn,swing,roll}=l.lamp;
  const t=l.t;
  const moment=clock;
  const pulse=options.still?0:1;
  data.set([...main,.01,turn,swing,roll,moment,l.sheet.tint,1+.034*pulse*sin(moment*3.9),0,0]);
  for(let i=1;i<lanternCount;i++){
    const f=l.seeds[i],a=f.phase,near=i<=32;
    const glow=ease(0,3.2,t-f.lag*.284);
    let x,y,z,light,scale;
    if(near){
      const phi=a+.013*t;
      x=main[0]+cos(phi)*f.radius+.37*sin(moment);
      z=main[2]+sin(phi)*f.radius;
      y=main[1]+f.pitch*(5+f.radius*.32)+sin(.68*moment+a)*.85;
      scale=f.size*(.32+.69*glow);
      light=glow;
    }else{
      const phase=(f.dy+moment*f.rate)%103;
      const r=.22*phase*(f.wind+.13);
      x=f.p[0]+r+4*sin(a+.053*phase);
      z=f.p[2]+phase*f.wind*.42+4*cos(1.13*a+.041*phase);
      y=f.p[1]+phase+3.1;
      light=ease(0,4.37,phase)*(1-ease(89,103,phase));
      scale=f.size*(.81+.43*glow);
      if(i%4!==2)light*=glow;
    }
    const dx=x-l.eye[0],dy=y-l.eye[1],dz=z-l.eye[2];
    const d=hypot(dx,dy,dz);
    const across=dx*uniforms[4]+dz*uniforms[6];
    const above=dx*uniforms[8]+dy*uniforms[9]+dz*uniforms[10];
    const along=dx*uniforms[12]+dy*uniforms[13]+dz*uniforms[14];
    if(along<=0||abs(across*uniforms[7])>along+2||abs(above*uniforms[11])>along+2)light=0;
    if(along<l.range+1.2)light*=ease(1.19,2.43,hypot(across,above));
    light*=ease(2.17,4.71,d);
    const o=i*12;
    if(light<.02){data[o+3]=0;data[o+9]=0;continue}
    data[o]=x;data[o+1]=y;data[o+2]=z;data[o+3]=.01*scale*light;
    data[o+4]=a+moment*f.wind;data[o+5]=.062*sin(moment*1.17+a);data[o+6]=.096*cos(moment*.947+3*a);data[o+7]=moment+a;
    data[o+8]=f.hue;data[o+9]=light*(.972+.078*pulse*sin(3.12*moment+a));
  }
  transforms.write(data);
}
function drawParade(real,params){
  const {mesh,transforms,paper,index}=paradeGPU;
  for(let k=0;k<3;k++){
    const [first,n]=lanternRanges[k];
    const count=[1,32,lanternCount-33][k];
    gpu.draw([0,'skyLamp',real?'floatPaper':'floatType',1,false,false,n,count,first],index,
      [[0,params],[1,mesh],[4],[27,transforms],[28,null,tex(paper)]]);
  }
}
function festivalKey(k){
  const l=festival;
  if(!l||busy)return;
  if(k==='escape'&&l.quiet){l.quiet=false;return}
  if(['escape','8','e','m'].includes(k)){closeFestival();return}
  if(k==='x'){captureQueued=true;return}
  if(k==='t'){realistic=!realistic;save();return}
  if(k==='n'){soundscape.toggle();return}
  if(k==='v'){cycleQuality();return}
  if(k===' '||k==='enter'){lightUp();return}
  if(l.air){
    if(k==='p')lightUp();
    if(k==='h')l.quiet=!l.quiet;
    if(k==='r')resetParade();
    if(k==='-'||k==='=')paradeZoom(k==='-'?.18:-.18);
    if(k==='f'){
      l.style=(l.style+1)%3;
      l.zoomAim=[1,3.74,.428][l.style];
      l.pitchAim=[0,.386,-.094][l.style];
      l.yawAim+=angle(-l.yawAim);
    }
    return;
  }
  if(k==='c')editPaper({...l.sheet,print:(l.sheet.print+1)%5});
  if(k==='r')editPaper({...l.sheet,print:4,strokes:[]});
  if(/^[1-5]$/.test(k))editPaper({...l.sheet,tint:Number(k)-1});
  if(k==='backspace'&&l.undo.length){
    penUp(null,true);l.sheet=l.undo.pop();l.dirty=true;saveSilk();soundscape.click();
  }
}
function paradeHUD(){
  const l=festival,drawing=!l.air;
  $('#skyFair').classList.toggle('quiet',l.quiet);
  label($('#fairMode'),realistic?'ASCII':'实景');
  label($('#fairSound'),soundscape.enabled?'静音':'开声');
  $('#paperTools').hidden=!drawing;$('#airTools').hidden=drawing;
  const hint=drawing?(touching?'用手指在灯上画，点放灯送入夜空':'在灯面上画一笔　·　C 换底纹　·　1–5 换色'):
    touching?'单指环视　双指移灯或缩放　轻点唤回界面':'拖动环视　滚轮缩放　WASD 引风　F 换视角　H 藏界面';
  label($('#fairHint'),l.time<l.until&&l.tip?l.tip:hint);
  label($('#fairMeasure'),drawing?motifs[l.sheet.print]+'　/　'+silkNames[l.sheet.tint]:'↑ '+(l.lamp?.rise||0).toFixed(1)+' m');
  if(drawing){
    label($('#fairMotif'),l.sheet.print===4?'加底纹':'换底纹');
    $('#fairUndo').disabled=!l.undo.length;
    $('#fairClear').disabled=l.sheet.print===4&&!l.sheet.strokes.length;
    for(const [j,b] of Array.from($('#dyes').children).entries()){
      const pressed=String(l.sheet.tint===j);
      if(b.getAttribute('aria-pressed')!==pressed)b.setAttribute('aria-pressed',pressed);
    }
  }else{
    label($('#fairPause'),l.hold?'继续':'停一停');
    label($('#fairLens'),['俯看山河','近看纸灯','跟灯走'][l.style]);
  }
}
function initFestival(){
  $('#openFair').onclick=()=>command('8');
  for(const [i,colour] of ['#ee5028','#47c6a6','#fba12a','#ff6099','#667be2'].entries()){
    const b=button($('#dyes'),'',()=>festivalKey(String(i+1)));
    b.style.setProperty('--silk',colour);b.title=silkNames[i];
    b.setAttribute('aria-label',b.title);
  }
  for(const b of document.querySelectorAll('[data-fair]')){
    b.onclick=()=>{festivalKey(b.dataset.fair);canvas.focus({preventScroll:true})};
  }
  window.addEventListener('blur',()=>penUp(null,true));
}

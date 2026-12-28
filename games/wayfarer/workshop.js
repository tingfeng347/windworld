// Work surfaces live in world space. Only the camera changes while working,
// so a press, a cup and a stone are still visible to somebody at the door.
const letters=[
  {title:'雪线邮局',action:'盖上火漆',gesture:'向下拉动印柄',hold:'盖印',duration:1.04,
    eye:[.19,1.178,1.44],target:[0,.205,0],q:2.232,
    name:'寄往林泽',line:'春天到得太慢，我把屋檐下第一滴融雪装进了信里。替我用它沏一壶茶。',by:'守邮人　阿霁'},
  {title:'树根茶舍',action:'沏一盏春茶',gesture:'向左倾斜茶壶',hold:'斟茶',duration:1.92,
    eye:[-.247,1.338,-2.129],target:[0,.593,0],q:2.12,
    name:'寄往铜铃集市',line:'雪水清甜。染坊那块新布，能不能染成茶盏里这一点透亮的绿？我夹了片叶子。',by:'茶娘　禾青'},
  {title:'蓝花染坊',action:'织一道青纹',gesture:'左右拖动梭子，来回两趟',hold:'织布',duration:2.57,
    eye:[3.627,1.023,-.179],target:[0,-.142,0],q:1.846,
    name:'寄往长风花坡',line:'青色的帆边织好了。缝到风磨最旧的那面帆上，等它转起来，山下也能看见。',by:'织工　图雅'},
  {title:'麦穗风磨',action:'推转磨盘',gesture:'沿磨盘边缘画圈',hold:'推磨',duration:2.47,
    eye:[-.26,1.731,3.741],target:[0,-.359,.161],q:1.82,
    name:'寄回雪线邮局',line:'第一袋面粉托风捎上山。炉里留点火吧，明早从雪地经过的人，就有热面包吃了。',by:'磨坊主　麦冬'}
];
let desk=null;
function atWorkshop(id=waypoint,w=terrain){
  return !!w.shelter&&id===w.shelter.id;
}
function deskName(i=region){return letters[i].action}
function openDesk(){
  if(busy||desk||!atWorkshop()||view.survey||photo||scout||book||view.watch)return;
  keys.clear();autoWalk=false;restPad();drag=null;fingers.clear();document.exitPointerLock?.();
  until=0;hero.stride=0;view.clearance=1;
  const a=letters[region];
  desk={opacity:0,closing:false,goal:0,value:0,pointer:null,button:null,finished:null,tap:false,flow:0};
  $('#ui').classList.add('atDesk');
  $('#workbench').hidden=false;
  label($('#deskName'),a.title);
  label($('#deskHint'),a.gesture);
  label($('#deskHold'),'按住'+a.hold);
  label($('#letterName'),a.name);
  label($('#letterLine'),a.line);
  label($('#letterFrom'),a.by);
  syncDesk();
}
function shuttleMotion(goal,dx,span){
  // Lock each completed pass to the corresponding selvage. One long
  // horizontal flick can never lay several rows or change direction.
  if(goal>=1)return 1;
  const row=floor(goal*4);
  return clamp(goal+(row%2?-dx:dx)/(span*4),.25*row,.25*(row+1));
}
function loomCue(){
  if(region!==2||desk.finished!=null)return;
  const pass=min(3,floor(desk.goal*4));
  label($('#deskHint'),(pass%2?'←　向左':'向右　→')+'　'+(pass+1)+' / 4');
}
function syncDesk(){
  loomCue();
  const done=desk.finished!=null;
  $('#letter').hidden=!done;
  $('#sendOn').hidden=!done||!!travelLog().delivered;
  $('#deskControls').hidden=done;
  label($('#deskMode'),realistic?'字符':'实景');
  label($('#letterCount'),chapters.filter(c=>c.field.letter).length+' / 4');
  $('#deskTrack').style.transform='scaleX('+desk.value+')';
}
function resetPress(){
  if(!desk)return;
  desk.pointer=desk.button=null;
}
function deskCommand(k){
  if(!desk||desk.closing)return;
  if(k==='e'||k==='escape'){desk.closing=true;keys.clear();resetPress();return}
  if(k==='x')captureQueued=true;
  if(k==='v')cycleQuality();
  if(k==='t'){realistic=!realistic;save();syncDesk()}
  if(k==='n')soundscape.toggle();
  if(k==='enter'&&desk.finished==null)desk.tap=true;
  if(k==='r'&&desk.finished!=null){
    desk.finished=null;desk.goal=0;desk.value=0;desk.flow=0;desk.tap=false;resetPress();keys.clear();syncDesk();
  }
}
function beginPress(e){
  if(!desk||desk.closing||desk.finished!=null||desk.pointer||desk.button!=null)return;
  const {clientX:x,clientY:y,pointerId:id}=e;
  desk.pointer={x,y,id};canvas.setPointerCapture(id);
}
function movePress(e){
  const a=desk?.pointer;
  if(!a||a.id!==e.pointerId)return;
  const x=e.clientX,y=e.clientY,scale=clamp(min(innerHeight,innerWidth)*.269,72,238);
  const dx=x-a.x,dy=y-a.y;
  let delta=0;
  if(region===0)delta=dy/scale;
  if(region===1)delta=-dx/scale;
  if(region===2)delta=shuttleMotion(desk.goal,dx,scale)-desk.goal;
  if(region===3){
    const cx=innerWidth*.5,cy=innerHeight*.5;
    if(hypot(x-cx,y-cy)>scale*.19&&hypot(a.x-cx,a.y-cy)>scale*.19)
      delta=abs(angle(atan2(y-cy,x-cx)-atan2(a.y-cy,a.x-cx)))/(PI*2);
  }
  desk.goal=clamp(desk.goal+delta,0,1);
  a.x=x;a.y=y;
}
function endPress(e){
  if(desk?.pointer?.id===e.pointerId)desk.pointer=null;
}
function initDesk(){
  // A held button is replaced by the letter on completion. Mobile Chrome
  // may hit-test again for the synthetic click after touchend. Accept only
  // a pointer press which began on the same control, or keyboard activation.
  const panel=$('#workbench');
  let pressed=null;
  panel.onpointerdown=e=>{pressed=e.target.closest('[data-desk]')};
  panel.onpointercancel=()=>{pressed=null};
  panel.querySelectorAll('[data-desk]').forEach(el=>{
    el.onclick=e=>{
      if(!e.detail||pressed===el)deskCommand(el.dataset.desk);
      pressed=null;
    };
  });
  const hold=$('#deskHold');
  hold.onpointerdown=e=>{
    if(!desk||desk.closing)return;
    hold.setPointerCapture(e.pointerId);desk.button=e.pointerId;
  };
  hold.onpointerup=hold.onpointercancel=hold.onlostpointercapture=e=>{
    if(desk?.button===e.pointerId)desk.button=null;
  };
  hold.onclick=e=>{if(!e.detail)deskCommand('enter')};
  window.addEventListener('blur',resetPress);
}
function deskStep(dt){
  const g=desk,a=letters[region];
  const rate=dt/(options.still?.018:g.closing?.423:.601);
  g.opacity=clamp(g.opacity+(g.closing?-rate:rate),0,1);
  if(!g.opacity&&g.closing){
    desk=null;$('#workbench').hidden=true;$('#ui').classList.remove('atDesk');
    keys.clear();restPad();activity=clock;
    if(g.post)bringMail(region);
    return;
  }
  if(g.closing||g.finished!=null||g.opacity<.94){g.flow*=exp(-dt*12);return}
  const old=g.value;
  if(g.button!=null||keys.has(' ')||stickInput.hold||g.tap)g.goal=min(1,g.goal+dt/a.duration);
  const step=dt*(options.still?12:2.26)/a.duration;
  g.value=clamp(g.goal,max(0,g.value-step),min(1,g.value+step));
  if(g.value>.999)g.value=1;
  g.flow=mix(g.flow,Number(g.value>old),1-exp(-dt*19));
  soundscape.work(old,g.value);
  loomCue();
  $('#deskTrack').style.transform='scaleX('+g.value+')';
  if(g.value<.999)return;
  g.value=1;g.finished=clock;
  travelLog().letter=true;travelLog().seen|=1<<terrain.shelter.id;
  resetPress();syncDesk();save();
}
function deskPose(g,stage,marked){
  if(!g)return -1;
  if(!g.closing||g.finished!=null)return g.value;
  // Retreat to the idle pose before releasing the camera. On a mill
  // the neutral positions of a full turn and zero are identical.
  const rest=stage===3?Math.round(g.value):stage===2&&marked?1:0;
  return mix(rest,g.value,ease(.06,.93,g.opacity));
}
function deskLens(){
  const s=terrain.shelter,g=desk;
  if(!s)return;
  const letter=travelLog().letter;
  uniforms.set([s.rx,s.rz],200);
  uniforms.set([...s.center,s.yaw,...s.bench,deskPose(g,region,letter),...s.vent,Number(!!letter)],204);
  uniforms[197]=g?.flow||0;
  uniforms[198]=g?.finished!=null?clock-g.finished:-1;
  if(!g)return;
  const f=ease(0,1,g.opacity),a=letters[region];
  const ratio=canvas.width/canvas.height;
  const q=mix(uniforms[11],min(a.q,ratio*2.47,innerHeight<470?1.968:2.62),f);
  const point=([x,y,z])=>[s.bench[0]+x*s.x+z*s.z,s.bench[1]+y,s.bench[2]-x*s.z+z*s.x];
  // Recompose above the letter without moving the traveler. The apron
  // of the loom and the sack are both lower than the hand-operated part.
  const done=g.finished==null?0:options.still?1:ease(.09,.82,clock-g.finished);
  const goal=point(a.target),from=point(a.eye);
  goal[1]-=[.109,.263,.884,.68][region]*done;
  from[1]+=[.079,.121,.162,.306][region]*done;
  if(region>=2){
    const origin=point([0,0,0]);
    for(const axis of [0,2])from[axis]+=(from[axis]-origin[axis])*.081*done;
  }
  const yaw=view.rot+f*angle(atan2(goal[0]-from[0],from[2]-goal[2])-view.rot);
  const tilt=mix(view.tilt,atan2(from[1]-goal[1],flat(goal,from)),f);
  const eye=blend(uniforms,from,f);
  if(!options.still)eye[1]+=.312*sin(PI*f);
  const c=cos(yaw),d=sin(yaw),v=sin(tilt),w=cos(tilt);
  uniforms.set([...eye,clock,c,0,d,q/ratio,d*v,w,-c*v,q,d*w,-v,-c*w,0]);
  uniforms[26]=max(uniforms[26],ease(0,.53,f));
  uniforms[30]*=1-f;uniforms[47]=0;uniforms[165]=f;
}

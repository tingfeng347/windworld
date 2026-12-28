// Standard Gamepad API layout. Only the controller with recent intentional
// input owns the cursor. Touch, keyboard and controller axes never share a key.
const handpad={index:-1,prev:[],repeat:0,dir:'',used:false,x:.5,y:.5,brush:false,needsRest:false};
const dpad=['arrowup','arrowdown','arrowleft','arrowright'];
const packIcons={
  travel:'M11 4Q16 -2 21 4L23 7H9ZM7 9H25L27 22H5ZM8 25H24M13 29H19M16 9V22M11 9L10 22M21 9L22 22',
  wing:'M3 6L13 13L26 3L20 16L29 20L24 20L22 25L13 18L6 27L9 15ZM9 15L13 18L20 16M13 18L26 3',
  camera:'M3 10H9L12 6H20L23 10H29V26H3ZM22 18A6 6 0 1 1 10 18A6 6 0 1 1 22 18ZM25 13H26',
  sky:'M7 6Q16 1 25 6L21 24Q16 27 11 24ZM7 6Q16 11 25 6M11 24Q16 20 21 24M13 7L14 22M19 7L18 22M16 25V30M5 20V24M3 22H7M28 14V18M26 16H30',
  hall:'M3 26H29M6 26V12L16 4L26 12V26M12 26V18A4 4 0 0 1 20 18V26M3 14L16 4L29 14M16 8V10',
  wild:'M2 26H30L20 6L14 16L10 11ZM6 19L11 17L15 22L20 18L24 21M7 7V3M5 5H9',
  route:'M12 6L19 10L28 6V24L19 28L12 24L4 28V10ZM12 6V13M12 22V24M19 10V17M19 24V28M7 21Q12 14 16 19Q20 24 24 14M22 14H26M24 12V16',
  view:'M3 16Q16 0 29 16Q16 32 3 16ZM21 16A5 5 0 1 0 11 16A5 5 0 1 0 21 16Z',
  skyward:'M16 1L19 12L29 15L19 18L16 29L13 18L3 15L13 12ZM25 4V10M22 7H28M6 21V27M3 24H9',
  ship:'M3 18L11 24H24L29 18ZM15 4V18M15 4L24 14H15M12 7L5 14H12M7 28Q12 25 16 28T25 28',
  book:'M3 6Q12 4 16 9Q20 4 29 6V25Q21 23 16 28Q11 23 3 25ZM16 9V28M7 11L12 12M7 16L12 17M7 21L12 22M20 12L25 11M20 17L25 16',
  chart:'M5 16H1M27 16H31M16 2V5M16 27V30M27 16A11 11 0 1 0 5 16A11 11 0 1 0 27 16ZM17 11L23 8L19 18L9 24L13 14ZM13 14L19 18',
  weather:'M7 9A6 6 0 0 1 19 8M3 4L5 6M22 4L20 6M13 2V4M8 22A5 5 0 0 1 9 12Q16 5 21 14Q29 12 29 18Q29 22 24 22ZM10 26L9 29M17 26L16 29M24 26L23 29'
};
function showSatchel(){
  if(foyer.shown||busy||book||scout||photo||instrument||festival||talk||desk)return;
  closePlanner();save();reveal();keys.clear();restPad();fingers.clear();drag=null;
  document.exitPointerLock?.();book='satchel';paused=true;soundscape.update(true);
  const panel=$('#panel');panel.hidden=false;panel.replaceChildren();panel.dataset.kind='satchel';
  $('#ui').classList.add('open');
  const content=make('section',panel,'pocket');
  const top=make('div',content,'pocketTitle');
  make('h2',top,'','行囊');make('small',top,'',terrain.name||names[region]);
  const sky=button(top,'四境星图',()=>{closePanel();openChart()},'chartDoor');
  sky.disabled=!!view.planner;sky.title='四境星图　9';
  button(top,'收好',closePanel);
  const grid=make('div',content,'pocketItems');
  const text=make('div',content,'pocketText');text.setAttribute('aria-live','polite');
  const actions=[
    ['travel','四境行灯','0','转动行灯，挑一件想做的事。'],
    ['route','自选路线','7','在舆图上挑选沿途想去的地方。'],
    ['wing','纸鹤探路','z','飞到高处，给脚下的小路做标记。'],
    ['sky','绘灯夜游','8','在纸灯上画一笔，等它升到天上。'],
    ['chart','立体舆图','m','旋转、缩放，或选一条回程的路。'],
    ['hall',terrain.inside?'返回地表':'进里境','k',worlds[region].inner.name],
    ['wild',terrain.open?'返回地表':'去野外','o',worlds[region].field.name],
    ['camera','自由取景','b','停下时间，换个角度看山河。'],
    ['book','游记','j','回看手记、走过的路和拍下的照片。'],
    terrain.open?['view','向导寻踪','c',rambles[region].name+' 会陪你去找沿路的遗落物。']:
      terrain.inside?['view','近看装置','q',relics[region].name]:['skyward','观星','c','点亮本境全部灯火后，仰望星空。'],
    terrain.open||terrain.inside?['skyward','换时辰','l','换一换天色。']:['ship',ride?'快速到站':'空中航线','y',terrain.flight.name],
    ['weather','换天气','5',terrain.inside?'天气只影响屋外。':'当前天气 · '+['随天时',frontNames[region],'晴朗'][weatherMode()]]
  ];
  for(const [icon,title,key,hint] of actions){
    const b=button(grid,'',()=>{closePanel();command(key)});
    b.dataset.key=key;
    b.innerHTML='<svg viewBox="0 0 32 32" aria-hidden="true" fill="none" stroke="currentColor" stroke-width="1.42" stroke-linejoin="round" stroke-linecap="round"><path d="'+packIcons[icon]+'"/></svg>';
    make('span',b,'',title);
    b.disabled=!!(ride&&['k','o','8','z','7'].includes(key)||terrain.inside&&key==='5');
    b.onfocus=b.onpointerenter=()=>label(text,hint);
  }
  grid.querySelector('button').focus({preventScroll:true});
}
function focusOption(root,dir){
  const items=[...root.querySelectorAll('button:not(:disabled),input:not(:disabled)')].filter(b=>b.getClientRects().length);
  if(!items.length)return;
  const current=document.activeElement;
  const horizontal=dir==='arrowleft'||dir==='arrowright',step=dir==='arrowup'||dir==='arrowleft'?-1:1;
  if(horizontal&&items.includes(current)&&current.type==='range'){
    if(step>0)current.stepUp();else current.stepDown();
    for(const type of ['input','change'])current.dispatchEvent(new Event(type,{bubbles:true}));return;
  }
  const mid=b=>{
    const box=b.getBoundingClientRect(),x=box.x+box.width*.5,y=box.y+box.height*.5;
    return horizontal?[x,y]:[y,x];
  };
  let choice=items[0];
  if(items.includes(current)){
    const [x,y]=mid(current);
    let best=Infinity;
    for(const b of items){
      if(b===current)continue;
      const [u,v]=mid(b),a=(u-x)*step,c=abs(v-y);
      if(a<4)continue;
      const cost=a+c*2.6+c*c/max(a,1);
      if(cost<best){choice=b;best=cost}
    }
    if(best===Infinity)choice=items[(items.indexOf(current)+step+items.length)%items.length];
  }
  choice.focus({preventScroll:true});choice.scrollIntoView({block:'nearest',inline:'nearest'});
}
function setHandMode(on){
  if(handpad.used===on)return;
  handpad.used=on;document.documentElement.classList.toggle('padOn',on);
  if(skyChart)chartPanel();
  if(!on){
    $('#stickPointer').hidden=$('#padCaption').hidden=true;
    clearStick();
    if(handpad.brush){handpad.brush=false;penUp(null,true)}
  }
}
function bindController(){
  $('#satchel').onclick=showSatchel;
  for(const type of ['pointerdown','keydown','wheel'])addEventListener(type,()=>setHandMode(false),true);
  const stop=()=>{setHandMode(false);handpad.prev=[];handpad.needsRest=true;clearStick()};
  addEventListener('blur',stop);
  addEventListener('gamepaddisconnected',e=>{if(e.gamepad.index===handpad.index)stop()});
  document.addEventListener('visibilitychange',()=>{if(document.hidden){stop();restPad();keys.clear();fingers.clear();drag=null}});
}
function axisPair(x=0,y=0){
  if(!Number.isFinite(x)||!Number.isFinite(y))return [0,0];
  const a=hypot(x,y);
  if(a<.18)return [0,0];
  const f=clamp((a-.18)/.81,0,1)**1.36/a;
  return [x*f,y*f];
}
function handHint(text){
  const node=$('#padCaption');
  node.hidden=!text||!handpad.used;
  if(text)label(node,text);
}
function cursorStep(x,y,dt,windowBox=null){
  const h=handpad,dot=$('#stickPointer'),area=windowBox||{left:0,top:0,width:innerWidth,height:innerHeight};
  const w=area.size||area.width,t=area.size||area.height;
  if(dot.hidden){h.x=h.y=.5;dot.hidden=false}
  const speed=dt*min(w,t)*(windowBox?1.07:1.21);
  h.x=clamp(h.x+x*speed/w,0,1);h.y=clamp(h.y+y*speed/t,0,1);
  const clientX=clamp(area.left+w*h.x,1,innerWidth-1),clientY=clamp(area.top+t*h.y,1,innerHeight-1);
  dot.style.left=clientX+'px';dot.style.top=clientY+'px';
  return {pointerId:-77,pointerType:'gamepad',button:0,clientX,clientY};
}
function padMapPick(e){
  const {clientX:x,clientY:y}=e,b=document.elementFromPoint(x,y)?.closest('button');
  if(b&&b.closest('#ui')){b.click();return}
  const close=labels.map((el,i)=>{
    if(!terrain.sites[i]||!el.getClientRects().length||!onLayer(terrain.sites[i].p))return;
    const r=el.getBoundingClientRect();
    return {i,d:hypot(r.x+r.width/2-x,r.y+r.height/2-y)};
  }).filter(v=>v&&v.d<19).sort((a,b)=>a.d-b.d);
  if(close.length)mapChoice(close[0].i);else pickRoad(roadPress({...e,pointerType:'touch'}));
}
function handButtons(p,dt,now){
  const h=handpad,values=Array.from({length:17},(_,i)=>p.buttons[i]?.pressed?1:clamp(+p.buttons[i]?.value||0,0,1));
  const on=i=>values[i]>.47,hit=i=>on(i)&&!(h.prev[i]>.47);
  const [x,z]=axisPair(p.axes[0],p.axes[1]),[turn,tilt]=axisPair(p.axes[2],p.axes[3]);
  const moving=!!(x||z||turn||tilt||values.some(v=>v>.47));
  if(h.index!==p.index){h.index=p.index;h.prev=[];h.dir=''}
  if(h.needsRest){if(!moving)h.needsRest=false;return}
  if(moving)setHandMode(true);
  if(!h.used)return;
  const repeat=analog=>{
    let dir=dpad.find((_,i)=>on(12+i))||'';
    if(!dir&&analog&&max(abs(x),abs(z))>.43)
      dir=abs(x)>abs(z)?dpad[x>0?3:2]:dpad[z>0?1:0];
    if(!dir){h.dir='';return ''}
    const first=dir!==h.dir;
    if(!first&&now<h.repeat)return '';
    h.dir=dir;h.repeat=now+(first?355:151);return dir;
  };
  const pointMode=!foyer.shown&&!book&&((view.survey&&!photo&&!scout&&!festival)||festival&&!festival.air);
  if(!pointMode)$('#stickPointer').hidden=true;
  try{
    if(skyChart){
      handHint('');
      const d=repeat(true);
      if(d)chartAction(d);
      if(turn||tilt)chartDrag(388*turn*dt,281*tilt*dt);
      if(values[6]||values[7])chartZoom(exp((values[7]-values[6])*dt*1.19));
      if(hit(0))chartAction('enter');
      else if(hit(1))chartAction('escape');
      else if(hit(2))chartAction('t');
      else if(hit(3))chartAction('m');
      else if(hit(4)||hit(5))chartAction(hit(4)?'[':']');
      else if(hit(8)||hit(9))closeChart();
      else if(hit(11))chartReset();
      return;
    }
    if(foyer.shown){
      handHint('');
      const d=repeat(true);
      if(d)frontKey(d);
      if(hit(0)||hit(9))frontKey('enter');
      else if(hit(1))frontKey('escape');
      else if(hit(2))frontKey('t');
      else if(hit(3))frontKey('n');
      return;
    }
    if(book){
      handHint('');
      const d=repeat(true);
      if(hit(1)||hit(9)||hit(8)){command('escape');return}
      if(book==='journey'){
        if(d)command(d);
        if(hit(0)){$('#panel').focus({preventScroll:true});command('enter')}
        if(hit(2))command('v');
        if(hit(3))command('t');
        return;
      }
      const root=$('#panel');
      if(book==='journal'){
        if(hit(2)){
          if(closeCompass)closeCompass();
          else root.querySelector('.compass-open')?.click();
          return;
        }
        if(closeCompass&&hit(3)){root.querySelector('.compass-locate').click();return}
      }
      if(d)focusOption(root,d);
      if(hit(0)){
        if(root.contains(document.activeElement)&&document.activeElement!==root)document.activeElement.click();
        else focusOption(root,'arrowdown');
      }
      if(hit(4)||hit(5)){
        if(closeCompass){
          root.querySelector(hit(4)?'.compass-options button:first-child':'.compass-options button:last-child').click();
          root.querySelector('.compass-choose').focus({preventScroll:true});
          return;
        }
        const tabs=[...root.querySelectorAll('.folio-top > button[aria-pressed]')];
        const idx=tabs.findIndex(b=>b.classList.contains('selected'));
        if(idx>=0)tabs[(idx+(hit(4)?-1:1)+tabs.length)%tabs.length].click();
      }
      return;
    }
    if(hit(9)&&!talk&&!photo&&!instrument&&!desk&&!festival){command('p');return}
    if(hit(1)&&!view.planner&&!talk&&!photo&&!instrument&&!desk&&!festival&&!scout&&!view.survey&&!view.watch){
      if(hidden)reveal();else if(aim>=0)command(' ');else showSatchel();return;
    }
    if(hit(1)||hit(9)){command('escape');return}
    if(instrument){
      handHint('');
      const d=repeat(true);if(d)command(d);
      if(hit(0))command(instrument.done?'l':' ');
      if(hit(2))command('r');if(hit(3))command('t');return;
    }
    if(desk){
      handHint('A 按住动手　 X 代做　 B 返回');
      stickInput.hold=on(0);
      if(hit(2))command(desk.finished==null?'enter':'r');
      if(hit(0)&&desk.finished!=null)command('e');
      if(hit(3)&&desk.finished!=null)$('#sendOn').click();
      return;
    }
    if(festival&&!festival.air){
      handHint('左摇杆移笔　 A 画　 X 底纹　 方向键换色　 LB 撤回　 Y 放灯');
      if(!festival.window)return;
      const e=cursorStep(x,z,dt,festival.window),d=repeat(false);
      if(hit(0)){penDown(e);h.brush=festival.pen?.id===-77}
      if(h.brush){if(on(0))sketch(e);else{penUp(e);h.brush=false}}
      if(hit(2))command('c');
      if(hit(4))command('backspace');
      if(d)command(String(1+(festival.sheet.tint+(d==='arrowleft'||d==='arrowup'?4:1))%5));
      if(hit(3)){if(h.brush)penUp(e);h.brush=false;command(' ')}
      return;
    }
    if(turn||tilt)mouseLook(turn*dt*2.35,tilt*dt*1.74);
    if(talk){
      handHint('');
      const d=repeat(true);if(d)focusOption($('#chat'),d);
      if(hit(0)){
        const current=document.activeElement;
        if(current.matches('#chat button')&&current.getClientRects().length)current.click();
        else command('enter');
      }
      if(hit(2))command('e');if(hit(3))command('t');return;
    }
    const zoom=Number(on(4))-Number(on(5));
    if(zoom)zoomBy(zoom*dt*1.28);
    const d=repeat(false);
    if(view.survey&&!scout&&!photo&&!festival){
      handHint('左摇杆选点　 右摇杆旋转　 方向键平移　 LB / RB 远近　 A 选定　 B 返回');
      const e=cursorStep(x,z,dt);
      if(on(12)||on(13)||on(14)||on(15))pan((values[15]-values[14])*dt*view.range*.53,(values[13]-values[12])*dt*view.range*.53);
      if(hit(0))padMapPick(e);
      else if(hit(2)){if(view.planner)command('g');else if(picked>=0)$('#detail div button:nth-child(2)')?.click();else command('7')}
      else if(hit(3))command('m');
      else if(hit(8))showSatchel();
      return;
    }
    stickInput.x=x;stickInput.z=z;stickInput.boost=on(7)||on(10);
    if(photo||scout)stickInput.lift=values[7]-values[6];
    if(festival){
      handHint(festival.quiet?'':'左摇杆引风　 右摇杆环视　 A 停留　 X 画风　 Y 视角　 B 返回');
      if(hit(0))command(' ');if(hit(2))command('t');if(hit(3))command('f');
      if(d==='arrowdown')command('r');if(d==='arrowup')command('h');return;
    }
    if(photo||scout){
      handHint(hidden||photo?.quiet?'':'LT / RT 升降　 A '+(photo?.subject?'收录':photo?'拍照':'标记')+
        '　 X '+(photo?.subject?'构图':photo?'画幅':'取景')+'　 Y '+(photo?'画风':'视角')+'　 B 返回');
      if(hit(0))command(photo?.subject?'enter':photo?'x':'e');
      if(hit(2))command(photo?.subject?' ':photo?'c':'b');
      if(hit(3))command(photo?'t':'f');
      if(d==='arrowup')command('h');
      if(d==='arrowdown')command(photo?'i':'t');return;
    }
    handHint(hidden?'':view.watch?(view.watch.court?'A 辅助对准　 右摇杆环视　 B 返回':'右摇杆环视　 LB / RB 远近　 B 返回'):
      'A '+(nearHost()?'交谈':ride?'到站':waypoint>=0?'调查':'引路')+'　 X 漫游　 Y 舆图　 ← 画风　 → 视角　 RT 快跑　 Start 暂停　 LT 行囊');
    if(hit(8)||hit(6)&&!view.watch){showSatchel();return}
    if(hit(0))command(view.watch?.court?' ':view.watch?'escape':nearHost()?'enter':ride?'y':waypoint>=0?'e':boarding()>=0?'y':' ');
    else if(hit(2))command('g');
    else if(hit(3))command('m');
    else if(hit(11))command('f');
    else if(d)command(({arrowup:' ',arrowdown:'0',arrowleft:'t',arrowright:'f'})[d]);
  }finally{h.prev=values}
}
function readGamepad(dt,now){
  clearStick();
  if(!navigator.getGamepads||!document.hasFocus())return;
  let list;
  try{list=Array.from(navigator.getGamepads()).filter(p=>p?.connected&&p.mapping==='standard')}
  catch{return}
  if(!list.length){if(handpad.used)setHandMode(false);return}
  const live=list.find(p=>p.buttons.some(b=>b.pressed)||p.axes.some(v=>abs(v)>.4));
  handButtons(live||list.find(p=>p.index===handpad.index)||list[0],min(.065,dt),now);
}

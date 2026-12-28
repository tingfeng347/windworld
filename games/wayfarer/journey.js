// Eight lenses on each of four faces. All progress comes from the journal,
// so previous players never have to visit a second time to earn a jewel.
const wrapLamp=(v,n)=>v-n*floor(v/n);
const gemTints=['#ff735f','#ffa65a','#ffdc77','#99df86','#5ee3ce','#86b4ff','#dda5ff','#ff97b7'];
const windowTitles=['雪线来信','雨落千灯','月过百井','寄帆入云'];
function journeyTally(i){
  const w=worlds[i],ch=chapters[i];
  return [[bitCount(ch.lit),w.maxLit],[+!!ch.revealed,1],[+!!ch.seal,1],
    [bitCount(ch.inner.lit),w.inner.maxLit],[bitCount(ch.field.lit),w.field.maxLit],
    [+!!ch.field.letter,1],[ch.field.found||0,3],[+!!ch.unfolded,1]];
}
function faceMask(i){
  return journeyTally(i).reduce((m,[n,goal],j)=>m|(n===goal?1<<j:0),0);
}
function nextStop(i,w){
  const ch=travelLog(i,w);
  const from=w===terrain?(ride?w.sites[ride.to].p:hero.p):ch.position?.slice(0,3)||w.sites[0].p;
  const costs=directions(w,from)?.costs;
  const stops=w.sites.map((s,id)=>id).filter(id=>w.sites[id].action);
  const left=stops.filter(id=>!has(ch.lit,id));
  if(w===terrain&&left.includes(waypoint))return waypoint;
  if(w===terrain&&left.includes(aim))return aim;
  if(!left.length)return stops[0];
  return left.sort((x,y)=>(costs?.[x]??x)-(costs?.[y]??y))[0];
}
function nextEntries(i){
  const w=worlds[i],field=w.field,h=w.inner,companion=rambles[i];
  const lamp=nextStop(i,w),piece=nextStop(i,h),frame=nextStop(i,field);
  const coat=keepsakes[i],postal=letters[i];
  const tasks=[
    [w,lamp,'沿途点灯',stanzas[i][0],'走近灯台，'+w.sites[lamp].action+'。灯火集齐后，夜空里会出现一幅星图。','观星'],
    [w,w.dial.site,'拼合景盘',w.dial.name,'沿三圈画环寻找接缝。拼好后，就能在此境切换到「'+chaptersLight[i]+'」。','重看景盘'],
    [w,SEAL,'佩上纪念章',coat.name,'「'+coat.name+'」藏在路旁。找到它，就可以把这枚小别针挂上背包。','读手记'],
    [h,piece,h.name,h.item,'沿楼梯和岔路寻找三件'+h.item+'。到了近前，试试'+h.sites[piece].action+'。','看中央装置'],
    [field,frame,'寻景入册','寻景相簿','在「'+field.sites[frame].name+'」取景，拍下「'+field.sites[frame].subject.name+'」。三幅合成一页相簿。','翻相簿'],
    [field,field.shelter.id,'旅人来信',postal.name,'推门走进'+postal.title+'，'+postal.gesture+'。做完这件小事，有封信等你拆。','重读来信'],
    [field,-1,'跟'+companion.name+'寻踪',companion.title,'跟着'+companion.name+'找三件'+companion.thing+'。它会在岔路口停下来，回头等你。','读寻踪手记'],
    [w,w.court.site,'折光台',figures[i].name,'跟着地面的小金针走上高台。拖动视角，等三环合成一道，看看「'+figures[i].name+'」的模样。','重看机关']
  ];
  const levels=journeyTally(i);
  const after=[stanzas[i][1],'三道刻痕排成了一线。按 L 可以随时换回原来的天色。',coat.note,h.finish,field.finish,
    postal.line,companion.memory,figures[i].note];
  return tasks.map(([world,id,title,prize,hint,revisit],k)=>{
    const [done,total]=levels[k];
    const complete=done===total;
    const focus=complete?prize:k===6?field.name:world.sites[id].name;
    return {i,k,world,id,title,focus,hint:complete?after[k]:hint,revisit,done,total,complete};
  });
}
async function launchTrip(task,mode){
  const {i,k,world,id,complete}=task;
  if(busy||dead)return;
  if(mode==='notes'){
    if(k===6)showPanel('journal',i,-2,'album');
    else showPanel('journal',i,id,world.open?'album':world.inside?'vault':'all');
    return;
  }
  if(mode==='go'&&complete&&(k===2||k>=4&&k<=6)){launchTrip(task,'notes');return}
  closePanel();
  if(world!==terrain)await change(i,false,false,areaOf(world));
  if(world!==terrain||dead||busy)return;
  view.watch=null;
  if(ride)disembark(false,true);
  if(mode==='map'){
    survey(true);centerAtlas();deselect();mapChoice(id);return;
  }
  survey(false);autoWalk=false;
  if(mode==='go'&&complete){
    if(k===0){epilogue();return}
    if(k===3){study();return}
    if(k===1){visit(id);startInstrument();return}
    if(k===7){if(!atCourt())visit(id);beginCourt();return}
  }
  if(k===6){
    if(view.mate.mode==='pin')releaseMate(true);
    if(aim!==-1&&!trailMark?.scent)toggleTrail();
    if(mode==='look'){mateView();return}
    if(!view.mate.mode)mateCommand();
    if(view.mate.mode==='trace'&&!view.mate.cruise)assistMate();
    else if(view.mate.cruise&&trailMark?.scent)autoWalk=true;
    return;
  }
  if(view.mate?.mode==='trace')releaseMate(true);
  if(aim>=0)toggleTrail();
  if(waypoint===id&&mode==='go'){interact();return}
  if(mode==='walk')routeTo(id);else startWalk(id);
  save();
}
function lampPointer(node,turn,pick,inspect){
  const l=lampPose;
  const clampTilt=v=>clamp(v,-.319,.349);
  const anchors=new Map();
  function hold(){
    const [a,b]=anchors.values();
    l.held={...a,yaw:l.yaw,tilt:l.tilt,zoom:l.zoom,
      spread:b?hypot(a.x-b.x,a.y-b.y):0,dragged:!!b};
    l.direction=l.yaw;l.target=l.tilt;
  }
  node.onpointerdown=e=>{
    if(e.button!==0)return;
    node.focus({preventScroll:true});node.setPointerCapture(e.pointerId);
    anchors.set(e.pointerId,{x:e.clientX,y:e.clientY});hold();e.preventDefault();
  };
  node.onpointermove=e=>{
    if(!anchors.has(e.pointerId)||!l.held)return;
    anchors.set(e.pointerId,{x:e.clientX,y:e.clientY});
    const [a,b]=anchors.values(),g=l.held;
    const dx=a.x-g.x,dy=a.y-g.y;
    if(b){
      l.zoom=clamp(g.zoom*hypot(a.x-b.x,a.y-b.y)/max(1,g.spread),.799,2.131);
    }else{
      if(hypot(dx,dy)>4)g.dragged=true;
      l.direction=g.yaw+dx*3.63/max(246,min(node.clientWidth,node.clientHeight*.86));
      l.target=clampTilt(g.tilt-dy*.0031);
    }
    refreshScene=true;
  };
  function release(e){
    if(!anchors.delete(e.pointerId)||!l.held)return;
    if(anchors.size){hold();l.held.dragged=true;return}
    const drag=l.held.dragged;l.held=null;
    if(drag||e.type!=='pointerup'){
      const i=wrapLamp(Math.round(-l.direction*2/PI),4);
      turn(i,false);return;
    }
    // Last submitted uniforms also account for the gentle swing. A
    // pointer-up while zooming still uses the stones the player saw.
    const frame=lampGPU.data,ct=cos(frame[1]),st=sin(frame[1]);
    const c=cos(frame[0]),s=sin(frame[0]);
    let best=-1,side=-1,gap=max(13,frame[2]*4.24);
    lampGPU.seats.forEach((row,i)=>{
      if(cos(frame[0]+i*PI*.5)<.395)return;
      row.forEach(([x,y,z],k)=>{
        const depth=z*c-x*s,size=646/(646-depth*ct-y*st);
        const px=(1+frame[4]+(x*c+z*s)*frame[6]*size)*innerWidth*.5;
        const py=(1-frame[5]-(y*ct-depth*st)*frame[7]*size)*innerHeight*.5;
        const distance=hypot(px-e.clientX,py-e.clientY);
        if(distance<gap){gap=distance;side=i;best=k}
      });
    });
    if(best>=0){if(side===l.side)pick(best);else turn(side,true,best)}
    else if(e.detail>=2)inspect();
  }
  node.onpointerup=node.onpointercancel=node.onlostpointercapture=release;
  node.onwheel=e=>{
    e.preventDefault();
    l.zoom=clamp(l.zoom*exp(-.002*e.deltaY),.799,2.131);refreshScene=true;
  };
}
function journeyPage(panel,shell,side,initial){
  const spread=make('div',shell,'page-lamp');
  const frame=make('div',spread,'lamp-view');
  const node=make('div',frame,'lamp-glass');
  node.tabIndex=0;node.id='turntable';
  node.setAttribute('role','group');node.setAttribute('aria-label','四境行灯。左右拖动或按方向键转灯，单击下方的宝石选择一段旅程。');
  startLamp(side,node);
  const l=lampPose;
  l.masks=worlds.map((_,i)=>faceMask(i));
  const count=gemTints.length*worlds.length;
  const total=l.masks.reduce((n,k)=>n+bitCount(k),0);
  const bar=make('div',frame,'lamp-bar');
  const prev=button(bar,'‹',()=>turn(wrapLamp(l.side-1,4)),'goAround');prev.setAttribute('aria-label','上一面');
  const info=make('span',bar,'',touching?'拖动转灯 · 双指缩放':'拖动转灯 · 滚轮缩放');
  const next=button(bar,'›',()=>turn(wrapLamp(l.side+1,4)),'goAround');next.setAttribute('aria-label','下一面');
  const large=button(bar,'近看',inspect,'enlarge');
  const toggle=button(bar,realistic?'ASCII':'实景',()=>{
    realistic=!realistic;toggle.textContent=realistic?'ASCII':'实景';save();refreshScene=true;
  },'toggleLantern');
  const right=make('section',spread,'itinerary');
  const tabBar=make('div',right,'regions');
  const tabs=worlds.map((_,i)=>button(tabBar,names[i],()=>turn(i)));
  const title=make('div',right,'lamp-heading');
  const heading=make('h1',title,'');
  const collected=make('small',title,'');
  const rows=make('div',right,'lamp-paths');
  const entry=make('div',right,'lamp-foot');
  const text=make('p',entry,'');
  text.setAttribute('aria-live','polite');
  const controls=make('div',entry,'lamp-actions');
  const open=button(controls,'',()=>launchTrip(tasks[l.active],'go'),'primary');
  const mark=button(controls,'只引路',()=>launchTrip(tasks[l.active],'walk'),'mark');
  const locate=button(controls,'看舆图',()=>launchTrip(tasks[l.active],l.active===6?'look':'map'),'locate');
  const notes=button(controls,'翻游记',()=>launchTrip(tasks[l.active],'notes'),'read-notes');
  let tasks=[],lines=[];
  function inspect(){
    const full=spread.classList.toggle('close-lamp');
    large.textContent=full?'返回旅程':'近看';
    info.textContent=full?names[l.side]:(touching?'拖动转灯 · 双指缩放':'拖动转灯 · 滚轮缩放');
    large.setAttribute('aria-pressed',full);l.zoom=1;l.target=.062;refreshScene=true;
    if(!full)revealStop(lines[l.active]);
  }
  function pick(k){
    l.active=k;refreshScene=true;
    const t=tasks[k];
    lines.forEach((line,i)=>{
      line.classList.toggle('chosen',k===i);
      line.setAttribute('aria-pressed',k===i);
    });
    text.textContent=t.hint;
    const here=terrain===t.world&&waypoint===t.id&&k!==6;
    open.textContent=t.complete?t.revisit:k===6?t.done?'继续寻踪':'一起寻踪':here?'就地调查':'沿路漫游';
    mark.hidden=t.complete||here||k===6;
    locate.textContent=k===6?'近看'+rambles[l.side].name:'看舆图';
    notes.hidden=t.complete&&(k===2||k>=4&&k<=6);
    open.dataset.task=k;
    open.dataset.destination=t.id;
    revealStop(lines[k]);
    if(spread.classList.contains('close-lamp'))info.textContent=names[l.side]+'  ·  '+t.title;
  }
  function turn(i,animate=true,task=-1){
    l.side=i;l.direction+=angle(-i*PI*.5-.168-l.direction);refreshScene=true;
    if(animate){l.zoom=1;l.target=.063}
    panel.style.setProperty('--ink',themes[i]);
    panel.dataset.volume=i;
    tasks=nextEntries(i);
    tabs.forEach((b,index)=>{
      b.setAttribute('aria-pressed',i===index);b.classList.toggle('selected',i===index);
    });
    heading.textContent=windowTitles[i];
    collected.textContent=(total===count?'四面皆明':'四境行灯')+'　'+total+' / '+count;
    rows.replaceChildren();
    lines=tasks.map((t,k)=>{
      const line=button(rows,'',()=>pick(k),t.complete?'lit':'');
      line.style.setProperty('--tone',gemTints[k]);
      make('i',line,'gem');
      make('span',line,'activity',t.title);
      make('span',line,'stop',t.focus);
      make('span',line,'amount',t.complete?'已点亮':t.done+' / '+t.total);
      return line;
    });
    const available=tasks.findIndex(t=>!t.complete&&t.world===terrain&&t.id===waypoint&&t.id>=0);
    const selected=tasks.findIndex(t=>!t.complete&&t.world===terrain&&
      (t.k===6?view.mate?.mode==='trace':aim>=0&&aim===t.id));
    const local=tasks.findIndex(t=>!t.complete&&t.world===terrain);
    const unread=tasks.findIndex(t=>!t.complete);
    pick([task,selected,available,local,unread,0].find(k=>k>=0&&k<tasks.length));
  }
  l.keys=k=>{
    if(k==='escape'&&spread.classList.contains('close-lamp')){inspect();return true}
    if(k==='t')toggle.click();
    else if(k==='v')inspect();
    else if(k==='0')closePanel();
    else if(k==='arrowleft'||k==='arrowright')turn(wrapLamp(l.side+(k==='arrowright'?1:-1),4));
    else if(k==='arrowup'||k==='arrowdown')pick(wrapLamp(l.active+(k==='arrowup'?-1:1),tasks.length));
    else if(k==='enter'&&(document.activeElement===node||document.activeElement===panel))open.click();
    else if(/^[1-4]$/.test(k))turn(Number(k)-1);
    else return false;
    return true;
  };
  lampPointer(node,turn,pick,inspect);
  turn(side,false,initial);panel.focus({preventScroll:true});
}

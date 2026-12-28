function chartLabels(s){
  const c=s.camera;
  if(!c)return;
  const panel=$('#skyChart');
  panel.classList.toggle('quiet',s.quiet);
  const overview=s.index<0;
  const pose=[innerWidth,innerHeight,c.cs,c.sn,c.ct,c.st,c.cx,c.cy,c.scale,s.focus,s.site,s.cursor,s.index,s.quiet];
  if(s.labelPose&&pose.every((value,i)=>s.labelPose[i]===value))return;
  s.labelPose=pose;
  const nodes=$('#chartLabels').children;
  const spots=[];
  for(let i=0;i<4;i++){
    const centre=chartOrigin(i),[x,y,f]=projectChart(c,[centre[0],centre[1]+[17,10,11,10][i],centre[2]]);
    const b=nodes[i];
    b.hidden=!overview||s.focus>.45;
    if(b.hidden)continue;
    const lift=clamp(63*c.st+(i<2?17:26),38,87);
    const py=y+lift*f;
    b.classList.toggle('highlight',s.cursor===i);
    spots.push({x,y:py,i,w:b.offsetWidth,h:b.offsetHeight});
  }
  // Project the labels with the relief. Near the horizon two islands
  // can line up. Search the free strips around earlier labels instead of
  // pushing the last one into the title bar or off the bottom of the screen.
  if(spots.length){
    const top=$('.chartBand').getBoundingClientRect().bottom+6;
    const note=$('#chartNote').getBoundingClientRect();
    const edge=note.height?note.top-6:innerHeight-7;
    const used=[];
    for(const pt of spots.sort((a,b)=>a.y-b.y)){
      const b=nodes[pt.i],l=pt.w*.5+6,r=innerWidth-l,u=top+pt.h*.5,d=edge-pt.h*.5;
      const x0=clamp(pt.x,l,r),y0=clamp(pt.y,u,d);
      let best=Infinity;
      const xs=[x0,l,r],ys=[y0,u,d];
      const reserved=used.map(p=>{
        const w=(p.w+pt.w)*.5+6,h=(p.h+pt.h)*.5+5;
        xs.push(p.x+w,p.x-w);ys.push(p.y+h,p.y-h);
        return {x:p.x,y:p.y,w,h};
      });
      for(const x of xs)for(const y of ys){
        if(x<l||x>r||y<u||y>d)continue;
        const cost=1.32*(x-x0)**2+(y-y0)**2;
        if(cost>=best||reserved.some(p=>abs(x-p.x)<p.w-.1&&abs(y-p.y)<p.h-.1))continue;
        pt.x=x;pt.y=y;best=cost;
      }
      if(!Number.isFinite(best)){pt.x=x0;pt.y=y0}
      used.push(pt);
      b.style.left=pt.x+'px';b.style.top=pt.y+'px';
    }
  }
  const pin=$('#chartTarget');
  pin.hidden=overview||s.focus<.55||s.site<0;
  if(!pin.hidden){
    const place=worlds[s.index].sites[s.site];
    const [x,y]=projectChart(c,chartInWorld(s.index,place.p));
    pin.style.left=x+'px';pin.style.top=y+'px';label(pin,place.name);
  }
}
function chartPanel(){
  const s=skyChart;if(!s)return;
  s.labelPose=null;
  const main=s.index<0,i=s.last,chapter=s.records[i];
  $('#skyChart').classList.toggle('closeUp',!main);
  label($('#chartStyle'),realistic?'切到 ASCII':'切到实景');
  label($('#chartHeading'),main?'四境星图':names[i]);
  label($('#chartBack'),s.fromTitle?'返回标题':'回到旅人');
  $('#chartAcross').hidden=main;
  $('#chartDive').hidden=main;
  $('#chartTarget').hidden=true;
  const note=$('#chartNote'),chosen=!main&&worlds[i].sites[s.site];
  label(note,handpad.used?(main?'方向键选择　A 确认　B 返回　右摇杆转动　扳机缩放':'LB / RB 选落脚点　上下选区域　A 出发　B 返回'):
    main?(touching?'轻点浮岛　拖动旋转　双指缩放或平移':'点击浮岛　拖动旋转　滚轮缩放　右键平移'):
    chosen?(touching?'再点地名出发　轻点空处取消':'点击地名出发　[　] 换地点　M 打开舆图'):
    touching?'轻点路上的灯火选落脚点':'点击灯火选落脚点　M 打开舆图');
  if(main)return;
  for(const [k,el] of Array.from($('#chartAreas').children).entries()){
    const area=chapterMap(i,chartLayers[k]);
    const p=!k?chapter:k===1?chapter?.inner:chapter?.field;
    el.classList.toggle('on',s.layer===k);
    label(el.querySelector('strong'),k||!chosen?area.name||names[i]:chosen.name);
    label(el.querySelector('small'),['地表','里境','野外'][k]+'　'+bitCount(p?.seen||0)+' / '+area.sites.length+' 处');
  }
  if(s.camera)chartLabels(s);
  refreshScene=true;
}
function chartAction(k){
  const s=skyChart;if(!s||busy)return;
  if(s.quiet&&k!=='x'&&k!=='t'){s.quiet=false;refreshScene=true;return}
  if(['escape','back'].includes(k)){
    if(s.index>=0)chooseCoast(-1);else closeChart();return;
  }
  if(k==='9'||k==='return'){closeChart();return}
  if(k==='all'){chooseCoast(-1);return}
  if(k==='r'){chartReset();return}
  if(k==='h'){s.quiet=!s.quiet;refreshScene=true;return}
  if(k==='x'){captureQueued=true;refreshScene=true;return}
  if(k==='t'){
    if(foyer.shown)frontStyle();else {realistic=!realistic;save()}
    chartPanel();refreshScene=true;return;
  }
  if(k==='m'){
    if(s.index<0)chooseCoast(s.cursor);
    departChart(null,true);return;
  }
  if(k==='enter'||k===' '){departChart();return}
  if(k==='-'||k==='='||k==='+'){
    chartZoom(k==='-'?.82:1.22);return;
  }
  if(/^[1-4]$/.test(k)){chooseCoast(Number(k)-1);return}
  const step=k==='arrowleft'||k==='arrowup'?-1:1;
  if(k.startsWith('arrow')){
    if(s.index<0){
      s.cursor=s.cursor^(k==='arrowleft'||k==='arrowright'?1:2);
      refreshScene=true;
    }else if(k==='arrowleft'||k==='arrowright')chooseCoast((s.index+step+4)%4);
    else {s.layer=(s.layer+3+step)%3;chartPanel()}
    return;
  }
  if((k==='['||k===']')&&s.index>=0){
    const count=worlds[s.index].sites.length;
    s.site=s.site<0?(k===']'?0:count-1):(s.site+(k===']'?1:-1)+count)%count;
    s.layer=0;chartPanel();chartShowPin();
    return;
  }
  if('wasd'.includes(k)&&k.length===1)chartDrag(({a:-36,d:36}[k]||0),({w:-25,s:25}[k]||0));
}
function chartZoom(factor){
  const s=skyChart;if(!s)return;
  s.lens=clamp(s.lens*factor,.58,s.index<0?2.86:4.42);
  refreshScene=true;
}
function chartDrag(x,y){
  const s=skyChart;
  s.target+=x*5.67/max(430,innerWidth);
  s.tilt=clamp(s.tilt+y*1.94/max(360,innerHeight),.105,1.442);
  refreshScene=true;
}
function chartShift(x,y){
  const s=skyChart;
  const span=min(innerWidth,innerHeight)*s.lens*.47;
  s.shift=[clamp(s.shift[0]+x,-span,span),clamp(s.shift[1]+y,-span,span)];
  refreshScene=true;
}
function chartShowPin(){
  const s=skyChart;
  if(!s||s.index<0||s.site<0||s.quiet)return;
  // The selected lamp and its label must clear the top bar and the
  // departure controls even at the end of a zoom or orbit transition.
  const c=chartCamera({...s,focus:1,yaw:s.target,pitch:s.tilt,zoom:s.lens,pan:s.shift});
  const [x,y]=projectChart(c,chartInWorld(s.index,worlds[s.index].sites[s.site].p));
  const wide=innerWidth>innerHeight*1.135;
  const pane=$('#chartDive').getBoundingClientRect();
  const right=(wide?pane.left:innerWidth)-85,bottom=(wide?innerHeight-39:pane.top)-12;
  const top=$('.chartBand').getBoundingClientRect().bottom+77;
  chartShift(clamp(x,85,right)-x,clamp(y,top,bottom)-y);
}
// Use the actual terrain in the overview. In a close view, select a lamp
// by screen distance, allowing a little extra room around small targets.
function chartHit(x,y){
  const s=skyChart,c=s?.camera;
  if(!c)return null;
  if(s.index<0){
    const i=chartIsland(c,x,y);
    if(i>=0)return {i,j:-1};
  }
  let pick=null;
  for(const [i,world] of worlds.entries()){
    if(s.index>=0&&s.index!==i)continue;
    for(const [j,spot] of world.sites.entries()){
      const [sx,sy,z,depth]=projectChart(c,chartInWorld(i,spot.p));
      const dist=hypot(sx-x,sy-y);
      const radius=s.index<0?max(touching?13:6,7*z):max(touching?21:13,9*z);
      if(dist>radius)continue;
      const score=dist-radius*.13-depth*.008;
      if(!pick||score<pick.score)pick={i,j,score};
    }
  }
  return pick;
}
function chartTap(x,y){
  const s=skyChart;
  if(s.quiet){s.quiet=false;refreshScene=true;return}
  if(s.focus>.1&&s.focus<.85)return;
  const hit=chartHit(x,y);
  if(s.index<0){if(hit)chooseCoast(hit.i);return}
  s.site=hit?.j??-1;s.layer=0;chartPanel();chartShowPin();
}
function chartGesture(){
  const [a,b]=skyChart.fingers.values();
  if(!b)return;
  return {x:(a.x+b.x)*.5,y:(a.y+b.y)*.5,d:max(1,hypot(a.x-b.x,a.y-b.y))};
}
function bindChart(){
  $('#chartTransit').prepend($('#kindle svg').cloneNode(true));
  const stage=$('#chartWindow');
  $('#chartStyle').onclick=()=>chartAction('t');
  $('#chartBack').onclick=()=>closeChart();
  $('#chartReset').onclick=()=>chartAction('r');
  $('#chartMap').onclick=()=>chartAction('m');
  $('#chartAcross').onclick=()=>chartAction('all');
  $('#chartQuiet').onclick=()=>chartAction('h');
  $('#chartTarget').onclick=()=>departChart(0);
  $('#chartPrev').onclick=()=>chartAction('arrowleft');
  $('#chartNext').onclick=()=>chartAction('arrowright');
  for(const [k,b] of Array.from($('#chartAreas').children).entries()){
    b.onclick=()=>departChart(k);
    b.onfocus=()=>{if(skyChart){skyChart.layer=k;chartPanel()}};
  }
  // Labels live above the map. Capture their presses on the map, too, so
  // dragging a title and tapping a title remain distinct operations.
  const pins=$('#chartLabels'),pin=$('#chartTarget');
  stage.oncontextmenu=pins.oncontextmenu=pin.oncontextmenu=e=>e.preventDefault();
  // Touch browsers can retarget a compatibility click to the name pin
  // that appeared under a finger on pointerup. Pointer events handle taps
  // here already. Keep native keyboard and assistive clicks on the buttons.
  for(const surface of [stage,pins,pin])surface.addEventListener('touchstart',e=>{
    if(e.cancelable)e.preventDefault();
  },{passive:false});
  stage.onpointerdown=pins.onpointerdown=pin.onpointerdown=e=>{
    const s=skyChart;if(!s||busy)return;
    stage.setPointerCapture(e.pointerId);stage.focus({preventScroll:true});
    const {clientX:x,clientY:y}=e;
    const button=e.target.closest('button');
    if(button)e.preventDefault();
    s.fingers.set(e.pointerId,{x,y,button,pan:e.shiftKey||e.button>0,moved:0});
    if(s.fingers.size>1)for(const d of s.fingers.values())d.moved=123;
  };
  // WebKit may dispatch the first move or release on the original label
  // even after reporting gotpointercapture on the underlying map.
  const root=$('#skyChart');
  root.onpointermove=e=>{
    const s=skyChart;if(!s||busy)return;
    const {clientX:x,clientY:y}=e,pt=s.fingers.get(e.pointerId);
    if(!pt){
      if(e.target===stage&&e.pointerType==='mouse'&&!s.quiet&&!s.fingers.size){
        const hit=chartHit(x,y);
        stage.style.cursor=hit?'pointer':'grab';
        if(hit&&s.index<0&&s.cursor!==hit.i){s.cursor=hit.i;refreshScene=true}
      }
      return;
    }
    const prev=chartGesture(),dx=x-pt.x,dy=y-pt.y;
    pt.x=x;pt.y=y;pt.moved+=hypot(dx,dy);
    if(prev){
      const next=chartGesture();
      chartZoom(next.d/prev.d);chartShift(next.x-prev.x,next.y-prev.y);
    }else if(pt.moved>=4||pt.pan){
      if(pt.pan)chartShift(dx,dy);else chartDrag(dx,dy);
    }
  };
  root.onpointerup=root.onpointercancel=root.onlostpointercapture=e=>{
    const s=skyChart;if(!s)return;
    const p=s.fingers.get(e.pointerId);s.fingers.delete(e.pointerId);
    if(e.type==='pointerup'&&p?.moved<6&&!p.pan){
      if(p.button)p.button.click();else chartTap(e.clientX,e.clientY);
    }
  };
  $('#skyChart').addEventListener('wheel',e=>{
    e.preventDefault();
    chartZoom(exp(-clamp(e.deltaY*(e.deltaMode===1?20:1),-310,310)*.00173));
  },{passive:false});
  addEventListener('blur',()=>{skyChart?.fingers.clear()});
  addEventListener('resize',()=>{
    const s=skyChart;if(!s)return;
    s.shift=s.pan=[0,0];refreshScene=true;
    if(s.index<0)s.tilt=skyLayout().angle;
    else chartShowPin();
  });
}
function chartKeyboard(k,e){
  if(k==='tab'){
    const controls=Array.from(document.querySelectorAll('#skyChart button')).filter(b=>b.getClientRects().length);
    const b=controls.indexOf(document.activeElement),sign=e.shiftKey?-1:1;
    e.preventDefault();
    controls[b<0?sign>0?0:controls.length-1:(b+sign+controls.length)%controls.length]?.focus({preventScroll:true});
    return;
  }
  if((k==='enter'||k===' ')&&e.target.closest?.('#skyChart button'))return;
  e.preventDefault();
  if(!e.repeat||['w','a','s','d','-','=','[',']'].includes(k))chartAction(k);
}

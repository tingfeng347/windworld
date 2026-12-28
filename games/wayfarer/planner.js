// Live route editor. Only the stops and the next index belong to the save.
// A route is previewed with the same navigation code as the walk itself.
function openPlanner(id=-1,mark=null){
  if(ride){message('到站后就能排路线',2.5);return}
  reveal();survey(true);deselect();
  const ch=travelLog();
  ch.course??=excursion();
  view.planner={undo:[],selected:-1,shape:null,via:new Map(),roadPins:[]};
  updatePlanner();
  if(view.fullAtlas)centerAtlas();
  if(id>=0)appendStop(id,mark);
}
function closePlanner(){
  if(!view?.planner)return;
  view.planner=null;displayPlanner(false);
  if(view.fullAtlas)centerAtlas();
}
function displayPlanner(visible){
  const bar=$('#courseBar');
  if(bar.hidden===!visible&&(!$('#courseRow').childElementCount||visible||view?.planner))return;
  bar.hidden=!visible;
  $('#coursePins').hidden=!visible;
  $('#ui').classList.toggle('planning',visible);
  if(!visible){
    $('#coursePins').replaceChildren();$('#courseRow').replaceChildren();
    for(const el of labels)if(el)el.removeAttribute('data-via');
  }
}
function tripNotice(text){
  $('#courseStats').textContent=text;
  view.planner.restore=clock+2.47;
}
function changeStops(stops,selected=-1,next=0){
  const edit=view.planner,t=travelLog().course;
  if(!edit)return;
  const copy={...t,stops,next,active:false};
  if(!buildTrip(terrain,copy,hero.p)){tripNotice('这一段走不通，换个路标试试');return}
  edit.undo.push(courseCopy(t)||{...excursion(),halt:t.halt});
  if(edit.undo.length>40)edit.undo.shift();
  if(currentTour())toggleTrail();
  travelLog().course=copy;
  updatePlanner(selected);save();
}
function appendStop(id,mark){
  const t=travelLog().course,n=t.stops.length;
  if(n>=maxStops){tripNotice('最多排 '+maxStops+' 站');return}
  if(id===MARK&&!mark)return;
  const key=id===MARK?mark.key.slice():id;
  if(n&&length3(tripPoint(terrain,t.stops[n-1]).p,tripPoint(terrain,key).p)<.3){
    tripNotice('已经是最后一站了');return;
  }
  changeStops([...t.stops,key],n,t.next);
}
function undoTrip(){
  const old=view.planner.undo.pop();
  if(!old)return;
  if(currentTour())toggleTrail();
  old.active=false;travelLog().course=old;
  updatePlanner();save();
}
function setOut(walk){
  const t=travelLog().course;
  if(!t?.stops.length){tripNotice('先在图上加一站');return}
  if(t.next>=t.stops.length)t.next=0;
  closePlanner();survey(false);keys.clear();canvas.focus({preventScroll:true});
  continueTour(walk);save();
}
function focusStop(i){
  const edit=view.planner;
  if(!edit)return;
  const point=edit.shape.points[i];
  if(!onLayer(point.p))selectLayer(layerAt(point.p));
  view.pan=point.p.slice();view.elevation=.88;view.fullAtlas=false;
  view.range=terrain.inside?42:terrain.open?69:57;
  selectStop(i);
}
function selectStop(i){
  view.planner.selected=i;
  const row=$('#courseRow');
  for(const el of row.children)el.classList.toggle('focused',Number(el.dataset.stop)===i);
  const el=row.children[i];
  if(el&&i>=0){
    const left=el.offsetLeft,end=left+el.offsetWidth;
    if(left<row.scrollLeft)row.scrollLeft=left;
    else if(end>row.scrollLeft+row.clientWidth)row.scrollLeft=end-row.clientWidth;
  }
}
function moveStop(a,b){
  const stops=travelLog().course.stops.slice();
  if(a===b||b<0||b>=stops.length)return;
  stops.splice(b,0,...stops.splice(a,1));
  changeStops(stops,b);
}
function grabStop(e,i){
  if(e.button!==0)return;
  const row=$('#courseRow'),node=e.currentTarget;
  const at=view.planner;
  const x=e.clientX;
  let moved=false,dest=i;
  node.setPointerCapture(e.pointerId);
  function up(event){
    if(event.pointerId!==e.pointerId)return;
    node.onpointerup=node.onpointermove=node.onpointercancel=node.onlostpointercapture=null;
    row.classList.remove('reordering');
    for(const el of row.children)el.classList.remove('insert');
    if(event.type!=='pointerup'||view.planner!==at)return;
    if(!moved)focusStop(i);
    else moveStop(i,dest);
  }
  node.onpointerup=node.onpointercancel=node.onlostpointercapture=up;
  node.onpointermove=event=>{
    if(event.pointerId!==e.pointerId||view.planner!==at)return;
    if(!moved&&abs(event.clientX-x)<6)return;
    moved=true;row.classList.add('reordering');
    const box=row.getBoundingClientRect();
    if(event.clientX>box.right-24)row.scrollLeft+=23;
    if(event.clientX<box.left+24)row.scrollLeft-=23;
    const u=event.clientX-box.left+row.scrollLeft;
    dest=0;
    for(const el of row.children)if(el.offsetLeft<u)dest=Number(el.dataset.stop);
    for(const el of row.children)el.classList.toggle('insert',Number(el.dataset.stop)===dest);
  };
}
function drawStops(t,edit){
  const row=$('#courseRow'),pins=$('#coursePins');
  row.replaceChildren();pins.replaceChildren();
  edit.via.clear();edit.roadPins=[];
  for(const el of labels)if(el)el.removeAttribute('data-via');
  if(!t.stops.length){
    make('p',row,'',terrain.open?'点地名、小径或野外空地加站':'点地名或路面加站，回到首站就能绕一圈');
    return;
  }
  edit.shape.points.forEach((point,i)=>{
    const n=String(i+1),key=t.stops[i],past=i<t.next&&t.next<t.stops.length;
    const pair=make('div',row,past?'passed':'');
    pair.dataset.stop=i;pair.setAttribute('role','listitem');
    const focus=button(pair,'',()=>focusStop(i),'visitStop');
    focus.title=(terrain.inside?levelNames[layerAt(point.p)]+' · ':'')+(point.key?point.note:point.name)+'　点按查看，左右键换序';
    const knot=make('i',focus,'',n);knot.onpointerdown=e=>{e.stopPropagation();grabStop(e,i)};
    focus.append(document.createTextNode(point.name));
    // An index drag generates a click on release. Do not refocus the
    // old index if the list has just been reordered.
    knot.onclick=e=>e.stopPropagation();
    focus.onkeydown=e=>{
      if(e.key!=='ArrowLeft'&&e.key!=='ArrowRight')return;
      e.preventDefault();e.stopPropagation();
      const j=i+(e.key==='ArrowLeft'?-1:1);
      moveStop(i,j);row.children[j]?.firstChild.focus({preventScroll:true});
    };
    const remove=button(pair,'×',()=>{
      const next=t.next-(i<t.next?1:0);
      changeStops(t.stops.filter((_,j)=>i!==j),min(i,t.stops.length-2),next);
    },'removeStop');
    remove.setAttribute('aria-label','移除第'+n+'站 '+point.name);
    if(Number.isInteger(key)){
      if(!edit.via.has(key)||i===t.next)edit.via.set(key,n);
    }else{
      const el=make('span',pins,past?'passed':'',n);
      edit.roadPins.push({el,p:point.p});
    }
  });
  for(const [key,n] of edit.via)labels[key].dataset.via=n;
}
function updatePlanner(selected=-1){
  const edit=view.planner,t=travelLog().course;
  const n=t.stops.length,progress=t.next>0&&t.next<n;
  const shape=buildTrip(terrain,progress?t:{...t,next:0},hero.p);
  edit.shape=shape;edit.dots=sampleTrip(shape);edit.restore=0;
  edit.summary=n?(progress?'余 '+(n-t.next):n)+' 站　'+Math.round(shape.cost)+' m　↑ '+Math.round(shape.climb)+' m':'自选路线';
  label($('#courseStats'),edit.summary);
  const idea=tripIdea();
  label($('#exampleTrip'),'试试「'+idea[0]+'」');
  $('#exampleTrip').title=idea[1].map(i=>terrain.sites[i].name).join(' → ');
  $('#undoTrip').disabled=!edit.undo.length;
  $('#reverseTrip').disabled=n<2;
  $('#clearTrip').disabled=$('#guideTrip').disabled=$('#walkTrip').disabled=n===0;
  $('#pauseTrip').setAttribute('aria-pressed',String(t.halt));
  label($('#walkTrip'),progress?'继续':n&&t.next===n?'重走':'漫游');
  label($('#courseHelp'),n?(touching?'拖动序号换序':'点地名加站　拖动序号换序　G 漫游'):'');
  displayPlanner(view.blend>.75);
  drawStops(t,edit);selectStop(selected);
}
function placeTripPins(camera){
  const edit=view.planner;
  if(edit.restore&&clock>=edit.restore){
    label($('#courseStats'),edit.summary);edit.restore=0;
  }
  for(const {el,p} of edit.roadPins){
    const at=projectToMap(p,camera);
    el.hidden=!onLayer(p)||!at;
    if(!el.hidden)el.style.transform='translate('+Math.round(at[0])+'px,'+Math.round(at[1])+'px)';
  }
}
function plannerKey(k){
  if(!view.planner)return false;
  if(k==='escape'||k==='7'){closePlanner();return true}
  if(k==='backspace'){undoTrip();return true}
  if(k==='enter'||k==='g'||k===' '){setOut(k!==' ');return true}
  if(['m','f','b','p','0','1','2','3','4','6','/','?','j','k','o','q','z'].includes(k))closePlanner();
  return false;
}
function initPlanner(){
  $('#openTrip').onclick=()=>openPlanner();
  $('#closeTrip').onclick=closePlanner;
  $('#exampleTrip').onclick=()=>{
    const stops=tripIdea()[1].slice();
    changeStops(stops);if(terrain.inside)selectLayer(0);centerAtlas();
  };
  $('#undoTrip').onclick=undoTrip;
  $('#reverseTrip').onclick=()=>changeStops(travelLog().course.stops.slice().reverse());
  $('#clearTrip').onclick=()=>changeStops([]);
  $('#pauseTrip').onclick=()=>{
    const t=travelLog().course;
    t.halt=!t.halt;$('#pauseTrip').setAttribute('aria-pressed',String(t.halt));save();
  };
  $('#guideTrip').onclick=()=>setOut(false);
  $('#walkTrip').onclick=()=>setOut(true);
  $('#courseBar').addEventListener('click',e=>{
    if(e.detail&&view.planner&&e.target.closest('button'))canvas.focus({preventScroll:true});
  });
  $('#courseRow').onwheel=e=>{if(abs(e.deltaY)>abs(e.deltaX)){
    e.preventDefault();$('#courseRow').scrollLeft+=e.deltaY*(e.deltaMode?19:1);
  }};
}
// Resample by distance once per edit. Sparse field paths, ladder rungs and
// winding bridges then receive the same spacing without exhausting the
// sprite buffer when the itinerary crosses an entire region many times.
function sampleTrip(shape){
  const dots=[],step=max(.54,shape.cost/1080);
  let s=0,next=0;
  for(const leg of shape.legs){
    if(!leg)continue;
    for(let i=1;i<leg.line.length;i++){
      const a=leg.line[i-1],b=leg.line[i],d=length3(a,b);
      if(d<.0001)continue;
      for(;next<s+d;next+=step){
        const p=blend(a,b,(next-s)/d);
        dots.push([p,next*.77]);
      }
      s+=d;
    }
  }
  return dots;
}
function tripMotes(at,t){
  const edit=view.planner;
  const visible=ease(.29,.85,view.blend);
  for(const [p,phase] of edit.dots){
    if(!onLayer(p))continue;
    const glow=.76+.23*sin(t*3.24-phase);
    at(p[0],p[1]+1.32,p[2],materials.Guide,glow*visible);
  }
}

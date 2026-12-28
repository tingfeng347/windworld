const $=s=>document.querySelector(s);
let until=0,activity=0,labels=[],drag=null,helpKind='';
const helpText={
  court:'拖动或方向键　 滚轮远近　 <kbd>空格</kbd> 帮我对准　 <kbd>R</kbd> 重置　 <kbd>T</kbd> 切换画面　 <kbd>E</kbd> 离开',
  artwork:'拖动环视　 滚轮远近　 <kbd>空格</kbd> 回正　 <kbd>R</kbd> 再试一次　 <kbd>X</kbd> 拍照　 <kbd>E</kbd> 离开',
  flight:'拖动环视　 滚轮远近　 <kbd>F</kbd> 切换人称　 <kbd>X</kbd> 拍照　 <kbd>R</kbd> 返回起点　 <kbd>Y</kbd> 快速到站',
  sky:'拖动环视　 滚轮远近　 <kbd>T</kbd> 切换画面　 <kbd>X</kbd> 拍照　 <kbd>C</kbd> 回到旅人',
  mate:'拖动环视　 滚轮远近　 <kbd>B</kbd> 取景　 <kbd>T</kbd> 切换画面　 <kbd>X</kbd> 拍照　 <kbd>Y</kbd> 回到旅人',
  watch:'拖动环视　 滚轮远近　 <kbd>T</kbd> 切换画面　 <kbd>X</kbd> 拍照　 <kbd>Q</kbd> 回到旅人',
  walk:'<kbd>WASD</kbd> 行走　 <kbd>Shift</kbd> 快跑　 拖动环视　 滚轮远近　 <kbd>F</kbd> 切换人称　 <kbd>空格</kbd> 引路　 <kbd>G</kbd> 漫游　 <kbd>Z</kbd> 纸鹤　 <kbd>K</kbd> 里境　 <kbd>O</kbd> 野外　 <kbd>1–4</kbd> 换境　 <kbd>?</kbd> 操作',
  map:'左拖旋转　 右拖平移　 滚轮缩放　 点地名或路面标记路线　 <kbd>R</kbd> 全景　 <kbd>M</kbd> 回到旅人',
};
function message(head,seconds,body=''){
  $('#message span').textContent=head;
  $('#message small').textContent=body;
  until=clock+seconds;
}
function label(el,txt){if(el.textContent!==txt)el.textContent=txt}
// Hidden and ARIA values on the HUD usually stay put over many frames.
// Avoid writing the same reflected attribute on each camera update.
function hideWhen(el,off){el.toggleAttribute('hidden',!!off)}
function reflectPressed(el,pressed){
  const value=String(!!pressed);
  if(el.getAttribute('aria-pressed')!==value)el.setAttribute('aria-pressed',value);
}
function button(parent,txt,fn,css=''){
  const b=document.createElement('button');
  b.type='button';b.textContent=txt;b.className=css;b.onclick=fn;parent.append(b);return b;
}
function reveal(){
  hidden=false;$('#ui').classList.remove('off');
}
// Azimuth, tilt and distance for selected arrivals. Walking there never forces
// the view. These headings only apply to explicit jumps on the 3D atlas.
const arrivals=[
  {1:[.36,.071,8.03],2:[.48,.05,7.54],3:[-.23,.038,7.14],5:[-.827,-.079,8.14],4:[-.583,-.176,7.2],6:[.431,.119,7.15],7:[.75,-.09,7],
   9:[.42,-.08,7.4],10:[-.7,.13,8],11:[-.59,-.096,8.71],12:[PI-.018,-.219,8.5,.52],14:[-1.34,.05,8],
   13:[.53,.039,8.36],15:[-1.21,-.24,12,1.35],16:[.66,.252,8.2],18:[.04,.033,8.57],20:[-.439,.162,7.51],17:[.12,-.16,11.2],19:[-2.101,.19,5.4,1.14],22:[-2.18,.128,4.87,1.05],23:[-.571,-.115,6.51]},
  {2:[-.08,-.07,8.6],4:[2.05,-.08,7],5:[-1.032,.332,5.64],7:[.08,-.163,5.25,.623],23:[-1.37,.038,5.96,.57],8:[2.95,.237,7.3],9:[PI,-.04,5.4],
   10:[0,-.12,9],11:[.94,.12,6.32],12:[1.92,-.11,9.8],14:[.47,-.057,8.31],15:[-2.623,.136,7.27],16:[.731,-.083,8.67,.36],
   17:[1.22,.048,7.18],18:[-1.105,-.016,5.97],20:[.25,.033,7.4],
   19:[0,0,8],21:[-2.25,.049,7.1],22:[-.36,.132,7.38]},
  {1:[-2.07,.08,7.6],2:[.64,.11,7],3:[-.796,-.048,6.8],4:[-1.82,-.177,10.2,1.47],5:[1.54,.14,8],7:[.25,-.094,7],
   8:[-.76,.07,9.3],9:[-2.46,-.085,8.94],10:[1.31,.056,7],12:[-1.226,-.048,7.8],13:[-1.642,-.026,6.15],14:[.21,-.15,9],
   15:[-.4,.08,7],16:[-.342,.057,6.71],17:[.11,-.178,9.21,1.322],18:[.024,-.274,15.05,4.45],19:[.161,-.053,6.654,.386],23:[.639,-.044,5.57,.79],20:[.648,-.167,9.8,.917],21:[-1.09,.212,8.376],22:[-.84,.066,6.4]},
  {3:[-.693,-.058,7.7],6:[1.39,-.144,8.16],7:[-1.42,.042,6.7],10:[-1.1,-.134,7.12],
   12:[-.158,-.06,6.79],14:[.11,.23,9.28],15:[.172,-.207,12,1.16],17:[.014,-.229,10.7,1.23],21:[-.688,-.063,6.6],
   19:[1.64,-.06,8.21],20:[1.57,-.13,9.4],1:[-.71,.02,9.2],2:[-.94,-.205,13.4,1.15],4:[-.65,-.22,14.8,2.2],
   5:[.04,-.17,11.7],8:[1.79,-.03,5.42,.81],22:[1.569,.136,5.215,1.15],23:[1.47,-.159,5.982,.722],9:[0,-.08,6.8],11:[-1.92,-.16,11],
   13:[-.97,.026,8.8],16:[.013,-.226,11.82,.46],18:[.73,.02,8]}
];
function visit(i){
  if(i<0)return;
  if(terrain.open){landInField(i);return}
  const p=terrain.sites[i].p;
  const dialHere=i===terrain.dial?.site;
  const craft=terrain.inside&&terrain.sites[i].action;
  const deckView=terrain.court&&region===3&&(i===24||i===25||i===29);
  const offset=atCourt(i)?4.72:deckView?0:dialHere?.355:craft?1.15:terrain.inside&&!i?0:2.8;
  const [heading,pitch,distance,rise=0]=dialHere?
    [angle(-terrain.dial.rotation),-.038,4.1,.82]:terrain.inside?vaultAngle(i):circuitAngle(i)||arrivals[region][i]||[0,.106,7.7];
  // Prefer the authored framing. Try small changes in bearing if a tree
  // or an arch would leave the lens buried in the traveler's hood.
  let best=-Infinity;
  hero.p=p.slice();hero.a=PI-heading;view.yaw=heading;
  for(let k=0;k<16;k++){
    const a=(k%2?-1:1)*Math.ceil(k/2)*PI/8-heading;
    const s=sin(a),c=cos(a),pt=[p[0]+s*offset,p[1],p[2]+c*offset];
    if(!groundAt(terrain,...pt))continue;
    const lateral=.91*ease(2.8,6.9,distance)*(1-ease(9,18,distance));
    const y=rise+1.6+ease(4,9,distance)*1.18+sin(pitch)*distance;
    const behind=cos(pitch)*distance;
    const eye=[pt[0]+s*behind+c*lateral,p[1]+y,pt[2]+c*behind-s*lateral];
    const target=[pt[0],pt[1]+1.65,pt[2]];
    let clearance=model.castCamera(target,eye);
    if(terrain.inside){
      // A clear center ray can still leave half the image inside a buttress.
      for(const side of [-.71,.71]){
        const q=[eye[0]+side*c,eye[1],eye[2]-side*s];
        clearance=min(clearance,model.castCamera(target,q));
      }
    }
    const score=clearance-.031*k;
    if(score>best){
      best=score;hero.p=pt;hero.a=a+PI;view.yaw=-a;
    }
    if(clearance>.69)break;
  }
  if(craft){
    const [x,,z]=terrain.markers[i];
    hero.a=atan2(x-hero.p[0],z-hero.p[2]);
  }
  arrive(terrain.sites[i].name,pitch,distance,rise);
}
function arrive(name,pitch,distance,rise){
  ride=null;sealTime=-1;
  view.watch=null;view.ladder=null;view.tracking=0;view.clearance=1;tracks.clear();hero.visualY=hero.p[1];hero.stride=hero.climb=0;
  view.distance=distance;view.pitch=pitch;view.rise=rise;view.release=false;
  zone=-1;trailMark=previewMark=null;guide=[];aim=-1;autoWalk=false;keys.clear();restPad();explore();survey(false);closePanel();
  if(terrain.open)meetMate();
  message(name,2.5);save();
}
function deselect(){
  picked=-1;previewPath=[];previewMark=null;$('#detail').hidden=true;$('#detail').replaceChildren();
}
function mapChoice(id,mark=null){
  if(view.planner){appendStop(id,mark);return}
  if(!mark&&id===picked){deselect();return}
  const s=mark||terrain.sites[id],d=$('#detail');
  if(!onLayer(s.p))selectLayer(0);
  const origin=ride?terrain.sites[ride.to].p:hero.p;
  const route=mark?pathToMark(terrain,origin,mark):directions(terrain,origin,id);
  if(!route)return;
  picked=id;previewMark=mark;previewPath=mark?route.line:route.chains[id];
  d.hidden=false;d.replaceChildren();
  const h=document.createElement('strong'),small=document.createElement('small');
  const dh=Math.round(s.p[1]-origin[1]);
  h.textContent=s.name;small.textContent=(ride?'到站后沿路 ':'沿路 ')+Math.round(mark?route.cost:route.costs[id])+' m　'+
      (dh===0?'同高':(dh>0?'上行 ':'下行 ')+abs(dh)+' m')+'　'+
      (mark?'沿途标记':atCourt(id)?'折光台　'+raisedCount()+' / 4':atWorkshop(id)?(travelLog().letter?'已收信':'旅人来信'):id===SEAL?sealLabel(region):has(travelLog().lit,id)?(terrain.open?'已入册':'已点亮'):s.action?(terrain.open?'可取景':'可记录'):has(travelLog().seen,id)?'到过':'未到过');
  if(terrain.inside){
    const layers=[];
    for(const p of previewPath){
      const next=levelNames[layerAt(p)];
      if(layers.at(-1)!==next)layers.push(next);
    }
    const floor=levelNames[layerAt(s.p)];
    const finish=has(travelLog().lit,id);
    h.textContent=s.name+' · '+floor;
    small.textContent='沿路 '+Math.round(mark?route.cost:route.costs[id])+' m　'+
      (layers.length>1?layers.join(' → '):dh===0?'同高':(dh>0?'上行 ':'下行 ')+abs(dh)+' m')+
      (s.action?'　'+(finish?'已收集':terrain.item):'');
  }
  const controls=document.createElement('div');
  const depart=walking=>{
    if(ride)disembark(false,true);
    if(mark)trailMark=mark;
    survey(false);
    if(walking)startWalk(id);else routeTo(id);
    save();
  };
  button(controls,'沿路引导',()=>depart(false));
  button(controls,'沿路漫游',()=>depart(true));
  button(controls,'直接前往',()=>mark?landOnRoad(mark):visit(id));
  const f=terrain.flight,other=otherStop(f,id);
  if(other>=0&&!ride)button(controls,'乘'+f.name,()=>{deselect();board(id)},'airline');
  if(isEntrance(terrain,id)&&!ride)button(controls,doorName(id),()=>throughDoor(id),'passage');
  if(!ride)button(controls,'加到路线',()=>openPlanner(id,mark),'addStop');
  button(controls,'收起',deselect);
  const text=document.createElement('p');
  text.textContent=(mark||has(travelLog().lit,id))?s.note:s.action||'沿途歇脚处';
  if(mark&&!mark.field){
    const visited=bitCount(roadInk(travelLog(),mark.e));
    const done=Math.round(100*visited/mark.e.hike.spans);
    text.textContent=mark.note+'　·　已走 '+done+'%';
  }
  if(atCourt(id))text.textContent=chapters[region].unfolded?figures[region].note:'登台按 E，拖动视角让三道铜环合一。';
  if(id===terrain.dial?.site)text.textContent=wheelHint(region)+'　·　'+terrain.dial.name;
  if(atWorkshop(id))text.textContent=travelLog().letter?letters[region].line:'走进'+s.name+'，'+deskName()+'。';
  if(id===terrain.fieldGate)text.textContent=terrain.field.hint;
  if(id===terrain.portal)text.textContent=areaOf()?'循原路返回，在上次歇脚的地方继续。':worlds[region].inner.hint;
  if(id===SEAL)text.textContent=travelLog().seal?keepsakes[region].note:'在此取一枚纪念章，别在背包上。';
  if(other>=0&&!ride)text.textContent=f.name+'　→　'+terrain.sites[other].name+'　约 '+Math.round(f.duration)+' 秒';
  d.append(h,small,text,controls);
}
let atlasInk;
function setupMap(){
  const primary=[],otherStops=[];
  atlasInk={style:null,layout:null};
  const marks=$('#markers'),other=$('#other');
  marks.replaceChildren();other.replaceChildren();
  labels=terrain.sites.map((s,i)=>{
    const b=button(marks,s.name,()=>mapChoice(i),'marker');
    b.title=s.name;b.setAttribute('aria-label',s.name);
    const station=otherStop(terrain.flight,i)>=0,door=isEntrance(terrain,i);
    b.classList.toggle('station',station);b.classList.toggle('door',door);
    b.prominent=!!(s.action||i===SEAL||door||atWorkshop(i)||atCourt(i)||i===terrain.dial?.site||i===0||station);
    (b.prominent?primary:otherStops).push(i);
    const icon=document.createElement('i');b.prepend(icon);return b;
  });
  atlasInk.order=primary.concat(otherStops);
  const me=document.createElement('span');
  me.textContent='你';me.className='marker me';marks.append(me);labels.push(me);
  const pin=button(marks,'路标',()=>picked===MARK?deselect():mapChoice(MARK,trailMark),'marker pin');
  pin.hidden=true;labels[MARK]=pin;
  worlds.forEach((_,i)=>button(other,'0'+(i+1)+'   '+names[i],()=>change(i,true),i===region?'selected':''));
  if(terrain.flight)button(other,terrain.flight.name,()=>{
    if(ride){survey(false);return}
    const f=terrain.flight;
    const costs=directions(terrain,hero.p).costs;
    const first=costs[f.to]<costs[f.from]?f.to:f.from;
    const stop=picked===first?otherStop(f,first):first;
    centerAtlas();mapChoice(stop);
  },'airline');
  document.documentElement.style.setProperty('--ink',themes[region]);
  if(!areaOf()){
    button(other,worlds[region].inner.name,portalChoice,'passage');
    if(terrain.field)button(other,terrain.field.name,()=>{
      if(ride)return;
      centerAtlas();picked=-1;mapChoice(terrain.fieldGate);
    },'expanse');
  }
  $('#title').textContent=terrain.name||names[region];
  label($('#leaveVault'),'返回'+names[region]);
  $('#worldNum').textContent='0'+(region+1);
  $('#detail').hidden=true;activity=clock;
}
function projectToMap(p,camera){
  const dx=p[0]-camera[0],dy=p[1]-camera[1],dz=p[2]-camera[2];
  const dot=i=>dx*camera[i]+dy*camera[i+1]+dz*camera[i+2];
  const z=dot(12);
  if(z<.1)return null;
  return [(1+dot(4)*camera[7]/z)*.5*innerWidth,(1-dot(8)*camera[11]/z)*.5*innerHeight];
}
// Read stable UI bounds only on selection or a viewport change. Dragging
// the map can reposition the marker without another DOM measurement.
function mapObstacles(){
  const panel=$('#detail'),title=panel.hidden?null:panel.firstElementChild;
  const state=atlasInk.bounds;
  if(state&&state.w===innerWidth&&state.h===innerHeight&&state.touch===touching&&
    state.real===realistic&&state.ride===!!ride&&state.title===title)return state.boxes;
  const boxes=[];
  for(const el of [panel,$('#levels'),$('#trailTools'),$('#other'),$('#ui header nav'),$('#place')]){
    if(el.hidden)continue;
    const b=el.getBoundingClientRect();
    boxes.push([b.x+b.width/2,b.y+b.height/2,b.width/2+4,b.height/2+4]);
  }
  atlasInk.bounds={w:innerWidth,h:innerHeight,touch:touching,real:realistic,ride:!!ride,title,boxes};
  return boxes;
}
// Find the closest free edge of a control, retaining the site's projected
// world position as the end of the leader. Never move the user's camera.
function atlasCallout(boxes,x,y,w,top,bottom,allowed){
  const xs=[clamp(x,w+5,innerWidth-w-5)],ys=[clamp(y-22,top+10,bottom-1),top+10,bottom-1];
  for(const [u,v,a,b] of boxes){
    xs.push(u-a-w-1,u+a+w+1);
    ys.push(v-b-14,v+b+14);
  }
  let best=Infinity,shift=null;
  for(const u of xs)for(const v of ys){
    const dx=u-x,dy=v-y,r=dx*dx+dy*dy;
    if(r<best&&allowed([dx,dy])){best=r;shift=[dx,dy]}
  }
  return shift;
}
// Visited sites change much less frequently than the camera. A rotation
// should only move the labels, never rebuild their text or progress flags.
function updateMapInk(current){
  const ch=travelLog();
  const key=[current,ch.lit,ch.seal,ch.unfolded,!!ch.letter];
  if(atlasInk.style&&key.every((v,i)=>v===atlasInk.style[i]))return;
  atlasInk.style=key;
  terrain.sites.forEach((s,i)=>{
    const e=labels[i],court=atCourt(i),shop=atWorkshop(i);
    const found=court?ch.unfolded:shop?!!ch.letter:i===SEAL?ch.seal:has(ch.lit,i);
    e.classList.toggle('found',!!found);
    e.classList.toggle('chosen',i===current);
    const station=otherStop(terrain.flight,i)>=0;
    label(e.firstChild,court?(found?'✺':'◌'):shop?(found?'✦':'✧'):i===terrain.fieldGate?'△':i===terrain.portal?'◇':station?'~':i===terrain.dial?.site?'◈':i===SEAL?(found?'◉':'◎'):found?'*':s.action?'+':'');
  });
}
function mapAtRest(camera,current,controls){
  // Keep editable stops and arbitrary road pins live. All ordinary stops
  // are fixed in world space. Ignore only the clock at camera[3].
  if(view.planner||current===MARK){atlasInk.layout=null;return false}
  const last=atlasInk.layout;
  const key=[innerWidth,innerHeight,touching,view.layer,current,controls,
    hero.p[0],hero.p[1],hero.p[2],hero.a,view.rot,
    camera[0],camera[1],camera[2],camera[4],camera[5],camera[6],camera[7],
    camera[8],camera[9],camera[10],camera[11],camera[12],camera[13],camera[14]];
  if(last&&key.every((v,i)=>v===last[i]))return true;
  atlasInk.layout=key;
  return false;
}
function drawMap(camera){
  // Prioritize the traveler and the active destination. Fold secondary
  // names down to an interactive pin when every candidate would collide.
  const boxes=[],narrow=innerWidth<487,compact=innerWidth<930||innerHeight<568;
  const edit=view.planner,low=innerHeight<511;
  const top=narrow?(edit?95:140):low?34:66,bottom=innerHeight-(edit?(low?98:136):low?19:50);
  const selected=!edit&&picked>=0,controls=edit?null:mapObstacles();
  const current=edit?-1:picked>=0?picked:aim;
  updateMapInk(current);
  if(mapAtRest(camera,current,controls))return;
  if(controls)boxes.push(...controls);
  else{
    if(narrow)boxes.push([innerWidth/2,77,innerWidth/2,17]);
    else if(innerWidth>=930&&innerHeight>=570)boxes.push([86,innerHeight*.17+84,81,96]);
    else boxes.push([69,innerHeight*.17+39,69,46]);
    if(terrain.inside){
      const y=innerHeight<511&&innerWidth>innerHeight?46:innerWidth<=680?innerHeight-151:
              innerWidth<=1020||innerHeight<=570?65:78;
      boxes.push([innerWidth*.5,y,105,19]);
    }
  }
  function place(i,p,keep){
    const el=labels[i],xy=projectToMap(p,camera);
    if(!xy||(!keep&&!onLayer(p))){hideWhen(el,true);return}
    const [x,y]=xy;
    const target=selected&&i===current;
    const edge=target?(low?34:58):top;
    if(x<5||x>innerWidth-5||y<edge-10||y>(edit?bottom+20:innerHeight-11)){hideWhen(el,true);return}
    const isMe=i===terrain.sites.length,site=terrain.sites[i];
    const w=isMe?(view.layer?49:27):i===MARK?33:site.name.length*(compact?6.5:7.9)+16;
    const important=keep||edit?.via.has(i)||current===i||view.layer||!compact||el.prominent;
    const candidates=[[0,-22],[0,-51],[0,23],[0,52],[-w,-31],[w,-31],[-w,31],[w,31]];
    const canPlace=([dx,dy])=>{
      const u=x+dx,v=y+dy;
      return u>=w+5&&u<=innerWidth-w-5&&v>=edge+9&&v<bottom&&
        !boxes.some(b=>abs(u-b[0])<w+b[2]&&abs(v-b[1])<13+b[3]);
    };
    let slot=important?candidates.find(canPlace):null;
    if(selected&&(target||isMe)&&!slot)slot=atlasCallout(boxes,x,y,w,edge,bottom,canPlace);
    const dot=!slot&&!keep&&i!==current;
    const [dx,dy]=slot||(dot?[0,0]:[clamp(x,w+4,innerWidth-w-4)-x,y<top+36?23:-22]);
    el.classList.toggle('dot',dot);hideWhen(el,false);
    if(!dot)boxes.push([x+dx,y+dy,w,13]);
    const px=Math.round(x),py=Math.round(y);
    if(el.lift!==dy||el.shift!==dx){
      el.lift=dy;el.shift=dx;
      el.style.setProperty('--line',max(0,hypot(dx,dy)-12)+'px');
      el.style.setProperty('--leader',atan2(dx,-dy)+'rad');
      el.style.setProperty('--side',dx+'px');
      el.style.setProperty('--lift',dy+'px');
    }
    if(el.markerX!==px||el.markerY!==py){
      el.markerX=px;el.markerY=py;
      // Translation leaves the labels' layout boxes fixed while dragging.
      if('translate' in el.style)el.style.translate=px+'px '+py+'px';
      else{el.style.left=px+'px';el.style.top=py+'px'}
    }
  }
  const me=labels[terrain.sites.length];
  label(me,view.layer?'你 · '+levelNames[layerAt(hero.p)]:'你');
  me.classList.toggle('below',!onLayer(hero.p));
  me.style.setProperty('--direction',angle(PI-hero.a-view.rot)+'rad');
  if(!selected)place(terrain.sites.length,hero.p,true);
  if(current===MARK)place(MARK,(previewMark||trailMark).p,false);
  else{
    hideWhen(labels[MARK],true);
    if(current>=0)place(current,terrain.sites[current].p,false);
  }
  if(selected)place(terrain.sites.length,hero.p,true);
  if(edit){
    placeTripPins(camera);
    for(const i of edit.via.keys())place(i,terrain.sites[i].p,false);
  }
  for(const i of atlasInk.order){
    if(i!==current&&!edit?.via.has(i))place(i,terrain.sites[i].p,false);
  }
}
function showNewRoad(){
  reveal();
  if(!view.survey)survey(true);
  const origin=ride?terrain.sites[ride.to].p:hero.p;
  const options=unwalkedRoutes(terrain,travelLog(),origin);
  if(!options.length)return;
  const previous=options.findIndex(x=>x.mark.e===(view.planner?.suggested||previewMark?.e));
  if(view.planner)view.planner.suggested=options[(previous+1)%options.length].mark.e;
  centerAtlas();
  mapChoice(MARK,options[(previous+1)%options.length].mark);
}
function updateTrailTools(){
  const n=walkedCount(region,terrain),total=terrain.paths.length;
  label($('#hikes'),'走完 '+n+' / '+total);
  $('#newRoad').toggleAttribute('disabled',n===total);
  hideWhen($('#launchScout'),ride);
  hideWhen($('#openFair'),ride);hideWhen($('#openTrip'),ride);
  label($('#openTrip span'),travelLog().course?.stops.length?'我的路线':'排路线');
  label($('#newRoad'),n===total?'已走遍':(touching?'':'U　')+(previewMark?'换一条':'找新路'));
  const yaw=atan2(-sin(view.rot),cos(view.rot)*sin(view.tilt));
  $('#needle').style.transform='rotate('+yaw+'rad)';
}
function hud(camera){
  if(festival){paradeHUD();return}
  const receipt=$('#lastPrint');
  if(!receipt.hidden&&(receipt.showUntil<clock||scout||view.survey||book))receipt.hidden=true;
  displayPlanner(!!view.planner&&view.survey&&view.blend>.75);
  if(scout){scoutHud(camera);return}
  if(photo||instrument||desk||talk)return;
  chatHint(camera);
  const surveyOn=view.survey;
  label($('#style span'),realistic?'切到 ASCII':'切到实景');
  const visible=surveyOn&&view.blend>.75;
  hideWhen($('#markers'),!visible);hideWhen($('#other'),!visible||view.planner);
  if(!surveyOn||picked<0)hideWhen($('#detail'),true);
  else if(visible)hideWhen($('#detail'),false);
  hideWhen($('#trailTools'),!visible);
  hideWhen($('#vaultTools'),!areaOf()||surveyOn);
  hideWhen($('#guideMate'),!terrain.open||view.watch);
  hideWhen($('#seeMate'),!terrain.open);
  if(terrain.open){
    const m=view.mate,ch=travelLog();
    label($('#viewRelic span'),'寻景相簿');
    reflectPressed($('#viewRelic'),false);
    label($('#guideMate span'),m.mode==='trace'?'寻踪 '+(ch.found||0)+'/3':m.mode?'结束带路':aim>=0||ch.found===3?'请它带路':'寻踪');
    label($('#seeMate span'),view.watch?'返回旅人':rambles[region].name);
    reflectPressed($('#guideMate'),m.mode);
    reflectPressed($('#seeMate'),view.watch);
  }
  if(terrain.inside){
    label($('#viewRelic span'),view.watch?'返回旅人':'环视'+relics[region].name);
    reflectPressed($('#viewRelic'),view.watch);
  }
  const levels=$('#levels');
  if(visible&&terrain.inside&&levels.hidden)selectLayer(view.layer||0);
  hideWhen(levels,!visible||!terrain.inside);
  const plain=$('#other .expanse');if(plain)hideWhen(plain,ride);
  const gate=$('#other .passage');
  if(gate)hideWhen(gate,ride);
  if(visible&&!hidden&&!book){updateTrailTools();drawMap(camera)}
  if(hidden||book)return;
  const ch=travelLog(),s=terrain.sites[zone];
  const mode=view.watch?.court?(view.watch.awake?'artwork':'court'):view.watch?.mate?'mate':view.watch?.sky?'sky':view.watch?'watch':surveyOn?'map':ride?'flight':'walk';
  if(mode!==helpKind){
    helpKind=mode;
    if(!touching)$('#help').innerHTML=helpText[mode].split('　 ').map(s=>'<span>'+s+'</span>').join('　 ');
    $('#atlas').innerHTML='<kbd>M</kbd> '+(surveyOn?'返回':'舆图');
  }
  $('#help').classList.toggle('quiet',!ride&&!view.watch&&!surveyOn&&travelled>8&&clock-activity>7);
  $('#message').classList.toggle('sky',!!view.watch?.sky);
  $('#message').classList.toggle('show',clock<until&&!surveyOn);
  label($('#here'),view.watch?.sky?(allDone()?'四境同辉':'星图'):view.watch?(view.watch.name||wonders[region].name):surveyOn?'立体舆图':ride?terrain.flight.name:hero.bay?.name||s?.name||'');
  label($('#position'),view.watch?.court?'折光台　'+raisedCount()+' / 4':view.watch?.sky?'观星　/　'+wonders[allDone()?(region+Math.round((view.rot-.063)*2/PI)%4+4)%4:region].name:view.watch?'观景　/　'+(areaOf()?terrain.name:terrain.sites[terrain.sight.site].name):surveyOn?bitCount(ch.seen)+' / '+terrain.sites.length+' 处足迹':
    ride?terrain.sites[ride.from].name+'　→　'+terrain.sites[ride.to].name+'　'+Math.ceil(terrain.flight.duration-ride.time)+' s':'E '+Math.round(hero.p[0])+'　N '+Math.round(-hero.p[2])+'　↑ '+Math.round(hero.p[1])+' m');
  label($('#count span'),(terrain.open?'寻景 ':terrain.inside?terrain.item+' ':'灯 ')+bitCount(ch.lit)+' / '+terrain.maxLit);
  const a=((Math.round(view.rot*180/PI)%360)+360)%360;
  label($('#orientation'),['北','东北','东','东南','南','西南','西','西北'][Math.round(a/45)%8]+'  '+String(a).padStart(3,'0')+'°');
  label($('#status'),(view.watch?'观景':surveyOn?'立体地图':view.fp>.8?'第一人称':view.zoom>13?'俯瞰':'第三人称')+'  /  '+(realistic?'实景 '+['流畅','均衡','精细'][fidelity]:'ASCII '+camera[16]+' × '+camera[17]));
  let tip='';
  if(!surveyOn){
    if(waypoint>=0)tip='[ E ]  '+(atWorkshop()?deskName():!terrain.open&&has(ch.lit,waypoint)?'重读手记':terrain.sites[waypoint].action);
    else if(aim>=0)tip=autoWalk?'按 WASD 接手　·　空格结束漫游':'跟随引路灯　·　G 漫游　·　空格取消';
    else if(travelled<1.5&&zone===0&&clock<until+.9)tip='向前走　·　M 俯瞰全境　·　0 选择旅程';
    else if(paused)tip='已暂停　[ P ] 继续';
  }
  const route=$('#route');
  const waiting=aim<0&&view.mate?.mode==='trace'&&clock>view.mate.pause&&
    (view.mate.wait||flat(view.mate.p,hero.p)>4.32);
  hideWhen(route,surveyOn||view.watch||(!waiting&&(aim<0||!guide.length)));
  if(!route.hidden){
    const p=waiting?view.mate.p:guide.find(p=>flat(p,hero.p)>3.5)||guide.at(-1);
    const delta=angle(atan2(p[0]-hero.p[0],hero.p[2]-p[2])-view.rot);
    route.style.setProperty('--bearing',delta+'rad');
    const dest=destination();
    label(route.querySelector('strong'),waiting?rambles[region].name:dest.name+(terrain.inside?' · '+levelNames[layerAt(dest.p)]:''));
    const trip=currentTour();
    label(route.querySelector('span'),(trip?(trip.next+1)+'/'+trip.stops.length+'　':'')+Math.ceil(waiting?flat(hero.p,p):remaining())+' m');
  }
  if(touching){
    touchHud();
    if(waypoint>=0)tip='';
    else if(aim>=0)tip=autoWalk?'拨动摇杆接手':'跟随引路灯，或点按漫游';
    else tip='';
    if(surveyOn)tip='';
  }
  if(!surveyOn&&!touching&&atDoor()&&!view.mate?.mode)tip='[ E ]  '+doorName();
  if(!surveyOn&&!touching&&atInstrument())tip='[ E ]  '+wheelHint(region)+'　·　'+terrain.dial.name;
  if(!surveyOn&&!touching&&waypoint===SEAL)tip='[ E ]  '+(ch.seal?'查看纪念章':'收下纪念章')+'　·　'+keepsakes[region].name;
  if(terrain.open&&!view.watch&&!surveyOn&&!touching&&view.mate.mode==='trace'&&(waypoint<0||atDoor())){
    const m=view.mate,friend=rambles[region];
    tip=(m.wait?friend.name+'在等你':friend.title)+'　·　'+(m.cruise?'G 停下':'G 自动跟随')+'　·　C 结束寻踪';
  }
  if(atCourt()&&!surveyOn&&!touching)tip='[ E ]  '+courtHint();
  if(view.watch)tip=view.watch.court?courtTip(view.watch):'';
  else if(!surveyOn&&!touching&&waypoint===terrain.sight?.site&&sightClock()>=0)
    tip='[ Q ]  观察'+wonders[region].name+'　　[ E ]  重读手记';
  if(!view.watch&&!surveyOn){
    const stop=boarding();
    if(ride)tip=terrain.sites[ride.to].name+'　·　'+Math.floor(100*flightProgress(terrain.flight,ride.time))+' %';
    else if(stop>=0&&!touching)tip+=(tip?'　　 ':'')+'[ Y ]  乘'+terrain.flight.name+'去'+terrain.sites[otherStop(terrain.flight,stop)].name;
  }
  if(handpad.used){
    if(!waypoint&&zone===0)tip='';
    else if(aim>=0&&!view.watch&&waypoint<0)tip=autoWalk?'拨动左摇杆接手':'跟随引路灯，按 X 沿路漫游';
    else if(tip.includes('M 俯瞰'))tip='左摇杆出发　·　右摇杆环视';
    else tip=tip.replaceAll('[ E ]','A').replaceAll('[ Y ]','A').replaceAll('[ Q ]','').replaceAll('空格','A');
  }
  label($('#prompt'),paused?'已暂停　[ P ] 继续':tip);
}
function cycleQuality(){
  if(realistic)fidelity=(fidelity+1)%3;
  else quality=quality===1 ? 1.32 : quality>1 ? .78 : 1;
  resize();save();
}
function command(k){
  if(busy)return;
  if(skyChart){chartAction(k);return}
  if(foyer.shown){frontKey(k);return}
  if(book){
    if(book==='satchel'&&k==='tab'){closePanel();return}
    if(book==='satchel'&&k==='9'){closePanel();openChart();return}
    if(book==='journey'&&lampPose?.keys?.(k))return;
    if(k==='0'){showPanel('journey');return}
    if(k==='escape'||k==='p'||(book==='journal'&&k==='j')||(book==='help'&&(k==='?'||k==='/')))closePanel();
    else if(k==='j')showPanel();
    else if(k==='?'||k==='/')showPanel('help');
    else if(book==='journal'&&/^[1-4]$/.test(k)){
      showPanel('journal',Number(k)-1,-1,$('#panel').dataset.page);
    }
    return;
  }
  if(festival){festivalKey(k);return}
  if(talk){talkCommand(k);return}
  if(desk){deskCommand(k);return}
  if(instrument){dialCommand(k);return}
  if(photo){photoKey(k);return}
  if(scout){scoutCommand(k);return}
  if(k==='tab'){showSatchel();return}
  if(k==='9'){openChart();return}
  if(k==='8'){lightFestival();return}
  if(courtControl(k))return;
  if(plannerKey(k))return;
  if(k==='7'&&!paused){openPlanner();return}
  if(k==='6'&&terrain.court){
    reveal();survey(true);centerAtlas();picked=-1;mapChoice(terrain.court.site);return;
  }
  if(k==='0'){showPanel('journey');return}
  if(k==='enter'&&nearHost()){meetHost();return}
  if(k==='5'&&!paused){setWeather((weatherMode()+1)%3);return}
  if(k==='z'&&!paused){liftScout();return}
  if(k==='l'){changeLight();return}
  if(k==='b'){startPhoto();return}
  if(k==='x'){captureQueued=true;return}
  if(k==='k'&&!ride){throughDoor();return}
  if(k==='o'&&!ride){throughDoor('field');return}
  if(k==='i'&&view.survey&&terrain.inside){selectLayer(((view.layer||0)+1)%4);return}
  if(terrain.open&&k==='q'){showPanel('journal',region,-1,'album');return}
  if(terrain.open&&!view.survey){
    if(k==='y'||k==='r'&&view.watch?.mate){mateView(k==='r');return}
    if(k==='c'){mateCommand();return}
    if(k==='g'&&!view.watch&&assistMate())return;
  }
  if(areaOf()&&['y','c'].includes(k)){
    message(terrain.name,3.2,bitCount(travelLog().lit)===terrain.maxLit?terrain.finish:terrain.hint);return;
  }
  if(k==='y'&&!view.watch){flightControl();return}
  if(ride){
    if(k==='r'&&!view.survey){disembark(true);return}
    if([' ','g','e','q','c'].includes(k))return;
  }
  if(k==='c'&&!view.survey){epilogue();return}
  if(k==='q'&&!view.survey){study();return}
  if(view.watch&&['escape','f','e','g',' ','r'].includes(k)){
    if(k==='r'){const sky=view.watch.sky;view.watch=null;sky?epilogue():study()}else view.watch=null;
    return;
  }
  if(k==='n'){soundscape.toggle();return}
  if(k==='t'){realistic=!realistic;save();return}
  if(k==='v'){cycleQuality();return}
  if(k==='p'){showPanel('settings');return}
  if(paused)return;
  if(k==='h'){hidden=!hidden;$('#ui').classList.toggle('off',hidden);return}
  if(k==='escape'){if(hidden)reveal();else if(view.survey){if(picked>=0)deselect();else survey(false)}else showPanel('settings');return}
  if(k==='j'){showPanel();return}
  if(k==='?'||k==='/'){showPanel('help');return}
  if(k==='f')viewpoint();
  if(k==='u'&&!view.watch){showNewRoad();return}
  if(k==='m'){reveal();survey(!view.survey)}
  if(k==='e'&&!view.survey)interact();
  if(k==='g'&&!view.survey){if(autoWalk)autoWalk=false;else startWalk(aim)}
  if(k===' '){if(view.survey)survey(false);toggleTrail()}
  if(k==='r'){
    if(view.survey){
      deselect();centerAtlas();
    }else{enter(region,true,areaOf());save();message('已回到'+terrain.sites[0].name,2.4)}
  }
  if(k==='-'||k==='=')zoomBy(k==='-'?.25:-.25);
  if(/^[1-4]$/.test(k)&&worlds[Number(k)-1])change(Number(k)-1,view.survey);
}
function controlKey(e){
  if(/^Key[A-Z]$/.test(e.code))return e.code[3].toLowerCase();
  if(/^Digit[0-9]$/.test(e.code))return e.code[5];
  if(e.code==='Space')return ' ';
  if(e.code==='Slash')return '/';
  if(e.code==='Minus'||e.code==='NumpadSubtract')return '-';
  if(e.code==='Equal'||e.code==='NumpadAdd')return '=';
  return e.key.toLowerCase();
}
function mouseLook(x,y){
  if(festival){paradeLook(x*options.sensitivity,y*options.sensitivity);return}
  const sign=options.invert&&(!view.survey||photo)?-1:1;
  if(talk){converseLook(x*options.sensitivity,y*options.sensitivity*sign);return}
  if(photo){
    const k=options.sensitivity*clamp(1.78/photo.q,.34,1.12);
    photoLook(x*k,y*k*sign);return;
  }
  look(x*options.sensitivity,y*options.sensitivity*sign);
}
function beginMapDrag(e,label=null){
  drag={x:e.clientX,y:e.clientY,panning:e.button!==0||e.shiftKey,length:0,
    label,source:view,map:label?null:roadPress(e)};
  canvas.setPointerCapture(e.pointerId);
}
function bind(){
  initTouch();initPlanner();initFestival();initStudio();initDesk();initPost();initInstrument();initScout();initVault();
  $('#sound').onclick=()=>command('n');
  $('#bag').onclick=()=>command('p');
  $('#style').onclick=()=>command('t');
  $('#atlas').onclick=()=>command('m');
  $('#journal').onclick=()=>command('j');
  $('#count').onclick=()=>command('0');
  $('#refit').onclick=()=>command('r');
  $('#newRoad').onclick=showNewRoad;
  $('#north').onclick=()=>{
    view.azimuth=0;view.elevation=1.12;view.fullAtlas=false;
    Object.assign(view,fitAtlas(terrain,0,view.elevation,innerWidth,innerHeight,view.layer,hero.p));
  };
  window.addEventListener('keydown',e=>{
    if(e.metaKey||e.altKey||e.ctrlKey||busy||!errBox.hidden)return;
    const k=controlKey(e);
    if(skyChart){chartKeyboard(k,e);return}
    if(foyer.shown){frontKey(k,e);return}
    if(k==='tab'&&!e.shiftKey&&!book&&!festival&&!talk&&!photo&&!instrument&&!desk&&!scout&&e.target===canvas){
      e.preventDefault();showSatchel();return;
    }
    if(!book&&k==='tab'&&!festival&&!talk)return;
    if(book==='satchel'&&k.startsWith('arrow')){e.preventDefault();focusOption($('#panel'),k);return}
    if(festival){
      if(k==='tab')return;
      if((k===' '||k==='enter')&&e.target.matches?.('button:focus-visible')&&e.target.closest('#skyFair')){
        e.preventDefault();if(!e.repeat)e.target.click();return;
      }
      e.preventDefault();keys.add(k);if(!e.repeat)festivalKey(k);return;
    }
    if(view.planner&&!book){
      if((k===' '||k==='enter')&&e.target.matches?.('button:focus-visible')&&e.target.closest('#courseBar,#levels,#markers,#trailTools')){
        e.preventDefault();if(!e.repeat)e.target.click();return;
      }
      if(k==='backspace'||k==='enter')e.preventDefault();
    }
    if(photo&&e.target.matches?.('input[type=range]')&&k.startsWith('arrow'))return;
    if(talk){
      if(k==='tab'){
        const ring=Array.from($('#chat').querySelectorAll('button')).filter(el=>!el.hidden);
        const i=ring.indexOf(document.activeElement),step=e.shiftKey?-1:1;
        ring[((i<0&&e.shiftKey?0:i)+step+ring.length)%ring.length]?.focus();e.preventDefault();return;
      }
      if((k==='enter'||k===' ')&&e.target.closest?.('#chat button')){
        e.preventDefault();if(!e.repeat)e.target.closest('button').click();return;
      }
      if(k==='enter'||k===' '||k.startsWith('arrow'))e.preventDefault();
      if(k.startsWith('arrow'))keys.add(k);
      if(!e.repeat)talkCommand(k);
      return;
    }
    if(book){
      if(k==='tab'){
        const focusable=Array.from($('#panel').querySelectorAll('button, input, select, [tabindex="0"]')).filter(node=>node.getClientRects().length&&!node.disabled);
        if(focusable.length){
          let at=focusable.indexOf(document.activeElement);
          if(at<0&&e.shiftKey)at=0;
          focusable[(at+(e.shiftKey?-1:1)+focusable.length)%focusable.length].focus();e.preventDefault();
        }
        return;
      }
      if(book==='journey'&&k.startsWith('arrow')){e.preventDefault();command(k);return}
      if(k===' '||k.startsWith('arrow'))return;
    }
    if(k===' '||k.startsWith('arrow')||(photo?.subject||desk)&&k==='enter')e.preventDefault();
    if(!book)keys.add(k);
    if(!e.repeat)command(k);
  });
  window.addEventListener('keyup',e=>keys.delete(controlKey(e)));
  window.addEventListener('pagehide',save);
  window.addEventListener('blur',()=>{keys.clear();restPad();drag=null;save()});
  canvas.oncontextmenu=e=>e.preventDefault();
  canvas.onpointerdown=e=>{
    if(book||busy||paused||document.pointerLockElement)return;
    if(festival){
      if(!festival.air){penDown(e);return}
      if(e.pointerType==='touch')fingerDown(e);else beginMapDrag(e);
      return;
    }
    if(talk){
      $('#chat').focus({preventScroll:true});
      fingerDown(e);fingers.get(e.pointerId).tap=false;
      return;
    }
    if(desk){beginPress(e);return}
    if(instrument){grabDial(e);return}
    if(e.pointerType==='touch'){fingerDown(e);return}
    beginMapDrag(e);
  };
  canvas.onpointerup=e=>{
    if(festival){
      if(!festival.air)penUp(e);
      else{
        if((fingers.get(e.pointerId)?.tap||drag?.length<4)&&festival.quiet)festival.quiet=false;
        fingers.delete(e.pointerId);drag=null;
      }
      return;
    }
    if(talk){fingers.delete(e.pointerId);return}
    if(desk){endPress(e);return}
    if(instrument){releaseDial(e);return}
    const finger=fingers.get(e.pointerId);
    if(finger){
      fingers.delete(e.pointerId);
      if(finger.tap){if(photo)photoFocus(e);else pickRoad(finger.map)}
      return;
    }
    if(drag&&!drag.panning&&drag.length<4){
      if(photo)photoFocus(e);
      else if(view.survey&&drag.label){
        if(drag.source===view&&drag.label.isConnected&&!busy&&!book&&!hidden)drag.label.click();
      }else if(view.survey)pickRoad(drag.map);
      else if(e.pointerType==='mouse'&&!view.watch)canvas.requestPointerLock?.()?.catch(()=>{});
    }
    drag=null;
  };
  canvas.onpointercancel=e=>{penUp(e,true);endPress(e);releaseDial(e,true);fingers.delete(e.pointerId);drag=null};
  document.addEventListener('mousemove',e=>{
    if(!talk&&!desk&&!instrument&&document.pointerLockElement===canvas&&!paused&&!book&&!busy&&!view.survey)
      mouseLook(e.movementX*.0037,e.movementY*.0037);
  });
  canvas.onpointermove=e=>{
    if(festival&&!festival.air){sketch(e);return}
    if(talk){fingerMove(e);return}
    if(desk){movePress(e);return}
    if(instrument){moveDial(e);return}
    if(e.pointerType==='touch'){fingerMove(e);return}
    if(!drag||busy||book||paused||document.pointerLockElement)return;
    const dx=e.clientX-drag.x,dy=e.clientY-drag.y;
    drag.x=e.clientX;drag.y=e.clientY;drag.length+=hypot(dx,dy);
    if(photo&&drag.panning)photoShift(dx,dy);
    else if(view.survey&&!photo&&drag.panning){
      const scale=view.range/innerHeight*1.17;
      pan(-dx*scale,-dy*scale/max(.32,sin(view.elevation)));
    }else mouseLook(dx*.0058,(view.survey&&!photo?-1:1)*dy*.0046);
  };
  $('#markers').oncontextmenu=e=>e.preventDefault();
  for(const surface of [canvas,$('#markers')])surface.addEventListener('wheel',e=>{
    if(busy||paused||book)return;
    if(desk){e.preventDefault();return}
    if(instrument){e.preventDefault();
      if(e.deltaY&&clock-instrument.lastTurn>.141){
        instrument.lastTurn=clock;dialCommand(e.deltaY>0?'d':'a');
      }
      return;
    }
    e.preventDefault();zoomBy(e.deltaY*(e.deltaMode? .06:.0028));
  },{passive:false});
}

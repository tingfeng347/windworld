// A single finger looks around. A pair zooms and pans the large-scale map.
// The left thumb has its own pointer capture, independent of the view.
const fingers=new Map();
let touching=false;
function enableTouch(){
  if(touching)return;
  touching=true;document.documentElement.classList.add('touch');
}
function fingerDown(e){
  if(e.pointerType==='touch')enableTouch();
  canvas.setPointerCapture(e.pointerId);
  const point=[e.clientX,e.clientY];
  point.tap=fingers.size===0;point.travel=0;
  if(point.tap){
    const target=e.target.closest?.('button.marker');
    if(target){
      const id=labels.indexOf(target);
      const hit=id<0||id===MARK&&picked===MARK?null:{id,mark:id===MARK?trailMark:null};
      point.map={hit,source:view,layer:view.layer};
    }else point.map=roadPress(e);
  }
  for(const pt of fingers.values())pt.tap=false;
  fingers.set(e.pointerId,point);
}
function fingerMove(e){
  const old=fingers.get(e.pointerId);
  if(!old||busy||book||paused)return;
  const dx=e.clientX-old[0],dy=e.clientY-old[1];
  old.travel+=hypot(dx,dy);
  if(old.travel>7)old.tap=false;
  if(fingers.size===1){
    const factor=2.71/min(innerWidth,innerHeight);
    mouseLook(dx*factor,(view.survey&&!photo?-1:1)*dy*factor);
  }else if(fingers.size===2){
    let other;
    for(const [id,pt] of fingers)if(id!==e.pointerId)other=pt;
    const d=max(15,hypot(old[0]-other[0],old[1]-other[1]));
    const distance=max(15,hypot(e.clientX-other[0],e.clientY-other[1]));
    zoomBy(Math.log(d/distance)*1.21);
    if(photo)photoShift(dx*.5,dy*.5);
    else if(festival?.air)driftLantern(dx,dy);
    else if(view.survey){
      const scale=view.range/innerHeight*.58;
      pan(-dx*scale,-dy*scale/max(.32,sin(view.elevation)));
    }
  }
  old[0]=e.clientX;old[1]=e.clientY;
}
function initTouch(){
  if(matchMedia('(pointer: coarse)').matches||navigator.maxTouchPoints>0)enableTouch();
  // A pinch often starts right on a label. Capture on the same surface
  // as its other finger. A stationary tap is handled once by pickRoad().
  const markers=$('#markers');
  markers.style.touchAction='none';
  markers.onpointerdown=e=>{
    if(!view.survey||busy||book||paused||hidden)return;
    e.preventDefault();
    if(e.pointerType==='touch')fingerDown(e);
    else beginMapDrag(e,e.target.closest('button.marker'));
  };
  markers.addEventListener('click',e=>{
    if(e.pointerType&&e.detail)e.stopPropagation();
  },true);
  const stick=$('#stick'),knob=stick.firstElementChild;
  let thumb;
  function move(e){
    const box=stick.getBoundingClientRect();
    const x=e.clientX-box.left-box.width*.5,z=e.clientY-box.top-box.height*.5;
    const distance=hypot(x,z),span=box.width*.38;
    const a=max(distance,span);
    knob.style.transform='translate('+x*span/a+'px,'+z*span/a+'px)';
    const strength=clamp((distance-4)/max(1,span-4),0,1);
    pad.x=x*strength/max(.001,distance);pad.z=z*strength/max(.001,distance);
    pad.boost=distance>span*1.18;
  }
  stick.onpointerdown=e=>{
    if(busy||book||thumb!=null)return;
    thumb=e.pointerId;stick.setPointerCapture(thumb);move(e);e.preventDefault();
  };
  stick.onpointermove=e=>{if(e.pointerId===thumb&&!busy&&!book)move(e)};
  pad.release=()=>{
    const id=thumb;
    thumb=null;knob.style.transform='';
    if(id!=null&&stick.hasPointerCapture(id))stick.releasePointerCapture(id);
  };
  stick.onlostpointercapture=stick.onpointercancel=stick.onpointerup=e=>{if(e.pointerId===thumb)restPad()};
  window.addEventListener('blur',()=>fingers.clear());
  window.addEventListener('pointerdown',e=>{if(e.pointerType==='touch')enableTouch()},true);
  for(const b of document.querySelectorAll('#palm button'))b.onclick=()=>command(b.dataset.k);
}
function touchKey(el,key){if(el.dataset.k!==key)el.dataset.k=key}
function touchHud(){
  const map=view.survey,watch=view.watch;
  const guideButton=$('#touchGuide'),go=$('#touchGo'),fly=$('#touchFly');
  const look=$('#touchWatch'),action=$('#touchAction'),fp=$('#touchFp');
  hideWhen($('#stick'),map||watch||ride);
  hideWhen($('#palm'),map);
  hideWhen(guideButton,watch);hideWhen($('#touchScout'),watch||ride);
  hideWhen(go,watch);
  hideWhen(fly,watch||(!ride&&boarding()<0));
  if(terrain.flight)label(fly,ride?'快速到站':'乘'+terrain.flight.name);
  if(ride){
    hideWhen(look,true);hideWhen(action,true);
    touchKey(guideButton,'r');label(guideButton,'返程');
    touchKey(go,'x');label(go,'拍照');
    label(fp,view.fp>.6?'跟随':'第一人称');
    label($('#help'),map?'单指旋转　双指平移与缩放':'拖动环视　双指缩放');return;
  }
  touchKey(guideButton,' ');touchKey(go,'g');
  if(watch){
    hideWhen(action,false);hideWhen(look,!watch.court);
    if(watch.court){
      touchKey(action,watch.awake?'r':' ');label(action,watch.awake?'再试一次':'帮我对准');
      touchKey(look,'x');label(look,'拍照');
    }else{
      touchKey(action,'x');label(action,'拍照');
    }
    label(fp,'返回旅人');
    label($('#help'),watch.court?'单指环绕　双指缩放':'单指环视　双指缩放');return;
  }
  const star=!areaOf()&&chapterDone(region)&&waypoint!==terrain.sight?.site;
  hideWhen(look,!star&&(waypoint!==terrain.sight?.site||sightClock()<0));
  touchKey(look,star?'c':'q');label(look,star?'观星':'观察');
  touchKey(action,'e');
  hideWhen(action,waypoint<0||atDoor()&&areaOf()!==false);
  if(!action.hidden){
    const caption=atCourt()?(chapters[region].unfolded?'重看机关':'转动视角'):atDoor()?doorName():atInstrument()?terrain.dial.name:
      waypoint===SEAL?(chapters[region].seal?'查看纪念章':'收下纪念章'):
      atWorkshop()?deskName():terrain.open?terrain.sites[waypoint].action:has(travelLog().lit,waypoint)?'重读手记':terrain.sites[waypoint].action;
    label(action,caption||'调查');
  }
  label(guideButton,aim<0?'引路':'取消');
  label(go,autoWalk||view.mate?.cruise?'停下':view.mate?.mode==='trace'?'跟随':'漫游');
  label(fp,view.fp>.6?'跟随':'第一人称');
  label($('#help'),map?'单指旋转　双指平移与缩放　点地名或路面选路线':'拨动摇杆行走　拖动环视　双指缩放');
}

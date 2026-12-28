// Perspective puzzles in the four optional side circuits. The player's
// feet never move. Optical zoom keeps the eye on the sphere where the
// three different diameters project to exactly the same circle.
const figures=[
  {name:'雪岭归鹤',note:'铜轮咬合，纸羽一根根撑开。红绸指着下山的路。',start:[-.68,.32]},
  {name:'萤火莲灯',note:'先亮的是花心。花瓣一层层低下去，露出捧着灯的叶子。',start:[.89,-.38]},
  {name:'逐月锦鲤',note:'鱼尾掠过月牙，水渠尽头响起三声铃。',start:[-1.06,-.31]},
  {name:'裁云风鳐',note:'桅顶的风捎起一长一短两根线，云帆从海里升起来。',start:[1.16,.458]}
];
function atCourt(id=waypoint,w=terrain){return !!w.court&&id===w.court.site}
function courtHint(i=region){return chapters[i].unfolded?'重看'+figures[i].name:'对齐三道铜环'}
function raisedCount(){return chapters.reduce((n,c)=>n+Number(!!c.unfolded),0)}
function circuitAngle(i){
  const lens=terrain.court;
  if(!lens||i<lens.site-4)return;
  if(i===lens.site)return [lens.yaw,-.399,15.28,4.72];
  // Let a few stops face the local workshop or water source. The
  // compass in the floor still points the way to the figure overhead.
  if(region===2){
    const canal={25:[2.02,.064,5.94],26:[-.373,.024,5.25],27:[.129,.031,5.78],29:[.764,.047,6.324]};
    if(canal[i])return canal[i];
  }
  if(region===3){
    const port={24:[-.622,.07,6.57],25:[2.877,-.342,6.49],26:[1.04,-.097,6.382],
      27:[-1.217,-.121,6.39],29:[.726,-.279,6.493]};
    if(port[i])return port[i];
  }
  const a=terrain.sites[i].p,b=lens.p,d=flat(a,b);
  const pitch=-atan2(b[1]-a[1]-2.12,d+6.4);
  return [atan2(b[0]-a[0],a[2]-b[2]),max(-.348,pitch),7.56,1.52];
}
function beginCourt(replay=false){
  if(!atCourt()||view.survey||ride||busy)return;
  const lens=terrain.court,{name,start}=figures[region];
  const awake=chapters[region].unfolded&&!replay;
  view.watch={court:true,name,awake,yaw:lens.yaw+(awake?0:start[0]),
    pitch:lens.pitch+(awake?0:start[1]),range:lens.range,home:lens.range,
    magnify:1,hold:0,entered:clock,precision:0};
  if(hero.bay&&!awake){
    const a=hero.bay.p,b=lens.p;
    view.watch.yaw=atan2(b[0]-a[0],a[2]-b[2]);view.watch.pitch=-.382;
  }
  autoWalk=false;keys.clear();restPad();
  if(typeof canvas!=='undefined'){
    drag=null;fingers.clear();document.exitPointerLock?.();until=0;
    canvas.focus({preventScroll:true});
  }
}
function courtControl(k){
  const w=view.watch;
  if(!w?.court)return false;
  if(k==='r'){beginCourt(true);return true}
  if(k!==' ')return false;
  const c=terrain.court;
  if(w.awake){
    // Reframe after inspecting a detail from the far side.
    w.yaw=c.yaw;w.pitch=c.pitch;w.magnify=1;
  }else if(abs(angle(c.yaw-w.yaw))>=max(.065,abs(c.pitch-w.pitch))){
    w.yaw=c.yaw;
  }else if(abs(c.pitch-w.pitch)>.065){
    w.pitch=c.pitch;
  }else{
    w.yaw=c.yaw;w.pitch=c.pitch;
  }
  w.nudged=true;
  if(typeof soundscape!=='undefined')soundscape.click();
  return true;
}
function courtStep(dt){
  const w=view.watch;
  if(!w?.court||w.awake)return;
  const c=terrain.court;
  const gap=hypot(angle(w.yaw-c.yaw),w.pitch-c.pitch);
  const observed=hypot(angle(view.rot-c.yaw),view.tilt-c.pitch);
  w.precision=1-ease(.047,.747,observed);
  // Require a settled lens and a short hold. Passing the answer while
  // orbiting, viewing from the rear or entering from the map never wins.
  if(gap>.072||view.tracking<.948||observed>.105||abs(view.zoom-c.range)>.15){
    w.hold=0;return;
  }
  if(!w.hold&&clock>=(w.catchAfter??0)){
    if(typeof soundscape!=='undefined')soundscape.catchRings();
    w.catchAfter=clock+.73;
  }
  w.hold+=dt;
  if(w.hold>.133){
    const t=1-exp(-dt*16);
    w.yaw+=angle(c.yaw-w.yaw)*t;
    w.pitch=mix(w.pitch,c.pitch,t);
  }
  if(w.hold<.58||observed>.012)return;
  w.yaw=c.yaw;w.pitch=c.pitch;w.awake=true;
  const first=!chapters[region].unfolded;
  chapters[region].unfolded=true;
  view.revival=clock;
  if(typeof soundscape!=='undefined')soundscape.unfold();
  const title=first&&raisedCount()===4?'四座折光台都亮了':figures[region].name;
  message(title,4.54,figures[region].note);
  save();
}
function courtOpening(){
  if(!terrain.court||!chapters[region].unfolded)return 0;
  if(view.watch?.court&&!view.watch.awake)return 0;
  if(options.still)return 1;
  return ease(.027,1.97,clock-(view.revival??-4));
}
function courtLens(normal,aspect){
  if(!view.suspendedCourt)return normal;
  const v=view.watch;
  const fit=1.744*min(1,aspect*.951);
  return mix(normal,fit*(v?.magnify||1),ease(.04,.994,view.tracking));
}
function courtTip(w){
  if(w.awake)return '';
  if(w.hold>0)return '三环将合　·　停在这里';
  const c=terrain.court,dx=angle(c.yaw-w.yaw),dy=(c.pitch-w.pitch)*(options.invert?-1:1);
  if(w.nudged||clock-w.entered>6.7){
    const aim=abs(dx)>abs(dy)?(dx>0?'向右':'向左'):(dy>0?'向下':'向上');
    return aim+'轻拖　·　让三颗星重合';
  }
  return '拖动视角，让三道铜环重合';
}
function courtMotes(at,scale){
  const c=terrain.court;
  if(!c||options.still)return;
  const opened=courtOpening(),[x,y,z]=c.p;
  if(opened<.01||length3(c.p,view.focus)>87)return;
  const [height,halo]=[[7.9,6.73],[7.41,5.82],[10.51,4.36],[6.72,7.89]][region];
  const h=sin(-c.yaw),k=cos(-c.yaw);
  const color=[materials.Beacon,materials.Spore,materials.Foam,materials.Wick][region];
  for(let i=0;i<79;i++){
    const t=(.618034*i+clock*(.079+.025*sin(i*15.63)))%1;
    const a=i*2.399963+1.36*t;
    const r=halo*(.74+.36*sin(i*51.27))*(region===2?.37+1.32*t:1);
    const dx=r*sin(a),dz=r*cos(a)*.42;
    const dy=region===2?-11.31+height*sin(PI*t)*.76:(t-.52)*height;
    at(x+k*dx+h*dz,y+dy,z+k*dz-h*dx,i%3?color:materials.Light,
       scale*opened*sin(t*PI)*(.42+.292*sin(29.42*t+i)));
  }
}

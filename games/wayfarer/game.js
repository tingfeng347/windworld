'use strict';
const {sin,cos,PI,atan2,hypot,abs,min,max,exp,floor}=Math;
const clamp=(x,a,b)=>max(a,min(b,x));
const mix=(a,b,t)=>a+(b-a)*t;
const ease=(a,b,x)=>{const t=clamp((x-a)/(b-a),0,1);return t*t*(3-2*t)};
const angle=a=>atan2(sin(a),cos(a));
const length3=(a,b)=>hypot(a[0]-b[0],a[1]-b[1],a[2]-b[2]);
const flat=(a,b)=>hypot(a[0]-b[0],a[2]-b[2]);
const blend=(a,b,t)=>[mix(a[0],b[0],t),mix(a[1],b[1],t),mix(a[2],b[2],t)];
const names=['星落雪岭','灯芯古森','日轮古城','云帆群岛'];
const subheads=['沿山脊寻找极光下的观星台','跟着萤火穿过树根与瀑布','顺着水渠走到日轮门下','循着风车去云海尽头的帆港'];
const themes=['#8de8f2','#acf08a','#ffbc67','#f9a8d1'];
const keys=new Set();
const pad={x:0,z:0,boost:false};
// Controller motion is independent of keyboard state and touch ownership.
const stickInput={x:0,z:0,boost:false,lift:0,hold:false};
function clearStick(){stickInput.x=stickInput.z=stickInput.lift=0;stickInput.boost=stickInput.hold=false}
function restPad(){clearStick();pad.x=pad.z=0;pad.boost=false;pad.release?.()}
const originalKey='windworld.wayfarer.v1';
let storeKey=originalKey;
let region=0,terrain,hero,view,clock=0,paused=false,busy=true,hidden=false,quality=1;
let realistic=true,fidelity=1;
let aim=-1,guide=[],guideTimer=0,pulse=0,book=false,waypoint=-1,zone=-1,activeNote=-1;
let picked=-1,previewPath=[];
let lastSave=0,travelled=0,autoWalk=false,stalled=0,freeLookUntil=0;
const freshTrail=()=>({seen:1,lit:0,walked:{},position:null});
const chapters=worlds.map((_,i)=>({...freshTrail(),inner:freshTrail(),field:freshTrail(),seal:false,unfolded:false,
  rings:initialRings(i),revealed:false,alternate:false}));
const SEAL=23;
function travelLog(i=region,scene=terrain){return scene.open?chapters[i].field:scene.inside?chapters[i].inner:chapters[i]}
function doorName(id=waypoint){
  if(areaOf())return '返回'+names[region];
  return '进入'+(id===terrain.fieldGate?terrain.field:terrain.inner).name;
}
function isEntrance(w,id){return Number.isInteger(id)&&(id===w.portal||id===w.fieldGate)}
function atDoor(){return isEntrance(terrain,waypoint)}
const roomAngles=[-.141,-.093,-.147,-.132];
let sealTime=-1;
const keepsakes=[
  {name:'雪信',note:'邮戳盖在信封背面。收信人那一栏，写着“下一个翻过垭口的人”。'},
  {name:'伞下',note:'那枚小小的伞盖下，刻着四道比针尖还细的雨痕。'},
  {name:'沉月',note:'月牙缺了一角。把它凑近水面，倒影刚好把那一角补齐。'},
  {name:'风语',note:'小铃里藏着一片贝壳。别在背包上，走动时就有了潮声。'}
];
function sealBits(){
  return chapters.reduce((bits,ch,i)=>bits|(Number(ch.seal)<<i),0);
}
function sealLabel(index){
  return (chapters[index].seal?'已收藏':'纪念章')+'　·　'+keepsakes[index].name;
}
function claimSeal(){
  const ch=chapters[region],item=keepsakes[region],first=!ch.seal;
  if(first){
    ch.seal=true;sealTime=clock;
    if(typeof soundscape!=='undefined')soundscape.pin();
    save();
  }
  const title=first?(sealBits()===15?'四枚纪念章已集齐':'别上纪念章'):'纪念章';
  message(title+'　·　'+item.name,5.7,item.note);
}
const has=(word,i)=>(word&(1<<i))!==0;
const bitCount=n=>{let count=0;while(n){n&=n-1;count++}return count};

function prepare(w){
  if(w.cells)return;
  if(w.flight)prepareFlight(w.flight);
  if(w.open){prepareWilds(w);w.loam={field:true,site:false,id:-1}}
  // Spatial index for stacked ribbons, circular clearings and solid props.
  w.cells=new Map();w.firstLight=w.sites.map(()=>null);
  const put=(a,b,r,item)=>{
    for(let x=floor((min(a[0],b[0])-r)/8);x<=floor((max(a[0],b[0])+r)/8);x++)
      for(let z=floor((min(a[2],b[2])-r)/8);z<=floor((max(a[2],b[2])+r)/8);z++){
        const key=x*1024+z;
        if(!w.cells.has(key))w.cells.set(key,[]);
        w.cells.get(key).push(item);
      }
  };
  w.sites.forEach((s,i)=>{
    const polygon=s.outline?.length?s.outline:null;
    const r=polygon?max(...polygon.map(pt=>flat(pt,s.p))):s.r;
    put(s.p,s.p,r,{a:s.p,b:s.p,r,id:i,site:true,polygon});
    s.edges=[];
  });
  if(w.court)for(const bay of w.court.bays){
    const id=w.court.site,a=w.sites[id].p,b=bay.p;
    // A coplanar spur shares the site's route identity. Keep the landing
    // circle and the narrower footbridge separate to exclude open air.
    put(b,b,bay.r,{a:b,b,r:bay.r,id,site:true,bay});
    put(a,b,bay.w,{a,b,r:bay.w,id,site:true,spur:true});
  }
  w.paths.forEach((e,id)=>{
    // Match the exact miter normals used by the two edges in terrain.hpp.
    e.sides=e.line.map((p,i)=>{
      const a=e.line[max(0,i-1)],b=e.line[min(e.line.length-1,i+1)];
      const scale=(e.w-.22)/flat(a,b);
      return [(b[2]-a[2])*scale,(a[0]-b[0])*scale];
    });
    e.cost=0;e.cumulative=[0];
    for(let i=1;i<e.line.length;i++){
      const a=e.line[i-1],b=e.line[i];
      put(a,b,e.w,{a,b,r:e.w,id,i,site:false});
      e.cost+=length3(a,b);e.cumulative.push(e.cost);
    }
    w.sites[e.a].edges.push([e.b,e]);w.sites[e.b].edges.push([e.a,e]);
  });
  if(!w.open)for(const s of w.walls)put(s.p,s.p,s.r+.36,{wall:true,a:s.p,r:s.r+.32});
  prepareFootpaths(w);
  w.maxLit=w.sites.filter(s=>s.action).length;
  w.midY=(min(...w.sites.map(s=>s.p[1]))+max(...w.sites.map(s=>s.p[1])))*.5;
}
function onDeck(polygon,x,z){
  // Convex footprint with an inset matching half the width of a boot.
  let sign=0,last=polygon.at(-1);
  for(const p of polygon){
    const dx=p[0]-last[0],dz=p[2]-last[2];
    const side=dx*(z-last[2])-dz*(x-last[0]);
    if(abs(side)<.15*hypot(dx,dz)||side*sign<0)return false;
    sign=side;last=p;
  }
  return true;
}
function groundAt(w,x,y,z,tolerance=.46){
  let chosen=null,score=Infinity;
  const items=w.cells.get(floor(x/8)*1024+floor(z/8));
  if(w.open)return fieldFoot(w,x,y,z,tolerance,items);
  if(!items)return null;
  for(const item of items){
    const {a,b,r}=item;
    const dx=x-a[0],dz=z-a[2];
    if(item.wall){
      if(abs(y-a[1])<2.4&&dx*dx+dz*dz<r*r)return null;
      continue;
    }
    const sx=b[0]-a[0],sz=b[2]-a[2];
    const u=item.site&&!item.spur?0:clamp((dx*sx+dz*sz)/(sx*sx+sz*sz),0,1);
    const d2=(dx-u*sx)**2+(dz-u*sz)**2;
    if(d2>(r-(item.site?.14:0))**2)continue;
    if(item.polygon&&!onDeck(item.polygon,x,z))continue;
    let ratio=u;
    if(!item.site){
      const edge=w.paths[item.id];
      const sa=edge.sides[item.i-1],sb=edge.sides[item.i];
      // Project into a triangle fan along the center of the rendered ribbon.
      // Rounded capsule ends would otherwise let the player stand over air.
      const sign=(dx*sz-dz*sx)>0?1:-1;
      const ax=sa[0]*sign,az=sa[1]*sign,bx=sb[0]*sign,bz=sb[1]*sign;
      const det=sx*(sz+bz)-sz*(sx+bx);
      const q=(dx*(sz+bz)-dz*(sx+bx))/det;
      const l=(sx*dz-sz*dx)/det;
      if(q>=-1e-6&&l>=-1e-6&&l+q<=1.000001)ratio=l+q;
      else{
        const t=(sx+bx)*az-(sz+bz)*ax;
        if(abs(t)<1e-8)continue;
        const k=(dx*az-dz*ax)/t,j=((sx+bx)*dz-(sz+bz)*dx)/t;
        if(k< -1e-6||j< -1e-6||k+j>1.000001)continue;
        ratio=k;
      }
    }
    const level=mix(a[1],b[1],ratio),dy=abs(level-y);
    if(dy>tolerance)continue;
    const cost=item.site?dy-1:d2+.025*dy;
    if(cost<score){chosen={item,u,y:level};score=cost}
  }
  return chosen;
}
function putTraveler(p,yaw=0,pitch=[.117,.032,.049,.028][region],distance=7.8){
  if(typeof tracks!=='undefined')tracks?.clear();
  ride=null;
  hero={p:p.slice(0,3),a:PI-yaw,phase:0,stride:0,visualY:p[1],climb:0};
  view={yaw,fp:distance<.35?1:0,pitch:clamp(pitch,-.99,1.39),distance:clamp(distance,0,30),
    watch:null,tracking:0,survey:false,azimuth:0,elevation:1,range:205,pan:[0,terrain.midY,0],
    zoom:distance,rot:yaw,tilt:pitch,blend:0,focus:[p[0],p[1]+1.56,p[2]]};
  view.daylight=Number(terrain.open?travelLog().twilight:chapters[region].alternate);
  picked=-1;previewPath=[];trailMark=previewMark=null;
  sealTime=-1;zone=-1;waypoint=-1;aim=-1;autoWalk=false;guide=[];activeNote=-1;pulse=0;travelled=0;keys.clear();restPad();
  explore();
  if(terrain.open)meetMate();
}
function enter(i,reset=false,inner=false){
  region=i;terrain=chapterMap(i,inner);prepare(terrain);paused=book=false;busy=false;
  const ch=travelLog(),prev=ch.position;
  if(!reset&&prev&&groundAt(terrain,prev[0],prev[1],prev[2])){
    putTraveler(prev,prev[3],prev[4],prev[5]);
    if(Number.isFinite(ch.facing))hero.a=ch.facing;
    view.rise=ch.rise||0;
    if(ch.flight){resumeFlight(...ch.flight);return}
    if(ch.course?.active){continueTour(false,false);return}
    if(ch.aim===MARK){
      const mark=bookmark(terrain,ch.pin);
      if(mark&&length3(hero.p,mark.p)>.38)followMark(mark);
    }else if(ch.aim>=0&&length3(hero.p,terrain.sites[ch.aim].p)>2.95)routeTo(ch.aim);
  }else if(terrain.open)putTraveler(terrain.sites[0].p,...terrain.arrival);
  else if(terrain.inside){putTraveler(terrain.sites[0].p,0,roomAngles[i],7.34);view.rise=.387}
  else putTraveler(terrain.sites[0].p);
}
function explore(){
  let d=Infinity,now=-1;
  terrain.sites.forEach((s,i)=>{
    const gap=length3(hero.p,s.p);
    if(gap<d){now=i;d=gap}
  });
  waypoint=d<4.25&&(now===SEAL||terrain.sites[now].action)?now:-1;
  const shelter=terrain.shelter;
  if(shelter){
    const inside=shelterEdge(shelter,hero.p[0],hero.p[2])<-.18;
    if(inside&&flat(hero.p,shelter.bench)<(region===2?6.48:5.63))waypoint=shelter.id;
    if(!inside&&waypoint===shelter.id)waypoint=-1;
  }
  const bay=terrain.court?.bays.find(b=>length3(hero.p,b.p)<b.r);
  if(bay!==hero.bay){
    if(bay)message(bay.name,2.43);
    hero.bay=bay;
  }
  if(bay){zone=waypoint=terrain.court.site;travelLog().seen|=1<<zone}
  else if(atCourt(now)&&d<5.91)waypoint=now;
  const station=terrain.dial;
  if(isEntrance(terrain,now)&&d<3.98)waypoint=now;
  if(station&&now===station.site&&(d<4.25||flat(hero.p,station.p)<4.1)&&abs(hero.p[1]-station.p[1]+2.615)<1.2)
    waypoint=now;
  if(d<terrain.sites[now].r+.2&&now!==zone){
    zone=now;travelLog().seen|=1<<now;
    if(now!==0)message(terrain.sites[now].name,2.1);
  }
  if(aim===MARK&&!trailMark.scent&&length3(hero.p,trailMark.p)<(currentTour()?tourRadius(MARK,autoWalk):autoWalk&&terrain.open?.025:.38)){
    message('抵达'+trailMark.name,2.4,trailMark.note);
    reachStop();
  }else if(now===aim&&d<tourRadius(now,autoWalk)){
    if(autoWalk&&clock>=freeLookUntil&&atWorkshop()){
      [view.yaw,hero.a]=welcomeAngle(hero.p,view.fp);
      view.pitch=.124;
    }
    reachStop();
  }
}
function interact(){
  if(waypoint===-1)return;
  if(atDoor()){throughDoor(waypoint);return}
  if(atWorkshop()){openDesk();return}
  if(terrain.open){seekPicture(waypoint);return}
  if(waypoint===SEAL){claimSeal();return}
  if(atInstrument()){startInstrument();return}
  if(atCourt()){beginCourt();return}
  const first=!has(travelLog().lit,waypoint);
  activeNote=waypoint;
  if(first)terrain.firstLight[waypoint]=clock;
  travelLog().lit|=1<<waypoint;
  pulse=1;
  if(typeof soundscape!=='undefined'){
    if(terrain.inside){if(first)soundscape.find(waypoint);else soundscape.click()}
    else soundscape.signal();
  }
  const site=terrain.sites[waypoint];
  const complete=bitCount(travelLog().lit)===terrain.maxLit;
  if(terrain.inside){
    const title=first?(complete?'三处'+terrain.item+'已齐':terrain.item+'　'+bitCount(travelLog().lit)+' / '+terrain.maxLit):site.name;
    message(title,5.3,complete&&first?terrain.finish:site.note);
    save();return;
  }
  const encounter=first&&waypoint===terrain.sight.site&&typeof wonders!=='undefined';
  const title=complete?'此境灯火已齐':encounter?'遇见'+wonders[region].name:first?'已记入游记':'旧日手记';
  message(site.name+'　/　'+title,5.4,encounter?wonders[region].note:site.note);
  if(first&&complete&&typeof allDone==='function'){
    const key=typeof touching!=='undefined'&&touching?'点按观星':'按 C 观星';
    message(allDone()?'四境同辉':'卷末　·　'+stanzas[region][0],7.5,
      (allDone()?'四十盏灯已全部点亮。':'本境灯火已齐。')+key+'，可在游记中回看。');
  }
  save();
}
// Inclined ladders use the same projection and height test as the bridges.
// Scale speed by the actual sloping distance and keep the hands facing uphill.
function ladderAt(foot){
  const part=foot?.item;
  if(!part||part.site||part.field||terrain.paths[part.id].style!==9||abs(part.a[1]-part.b[1])<.001)return null;
  return part;
}
function walk(dx,dz){
  const [x,y,z]=hero.p;
  // At a ledge allow motion along the tangent instead of catching the player.
  function attempt(sx,sz){
    const found=groundAt(terrain,x+sx,y,z+sz);
    if(!found||terrain.open&&!clearFieldLine(terrain,hero.p,[x+sx,found.y,z+sz]))return false;
    if(ladderAt(found)){
      const horizontal=hypot(sx,sz),length=hypot(horizontal,found.y-y);
      if(length>.00001){
        const factor=.576*horizontal/length;
        const step=groundAt(terrain,x+sx*factor,y,z+sz*factor);
        if(!step)return false;
        hero.p=[x+sx*factor,step.y,z+sz*factor];stepOnRoad(step);return true;
      }
    }
    hero.p=[x+sx,found.y,z+sz];stepOnRoad(found);return true;
  }
  if(attempt(dx,dz))return;
  for(const a of [.35,.76,1.16,1.43]){
    const k=cos(a),l=sin(a);
    if(attempt((dx*k+dz*l)*k,(dz*k-dx*l)*k)||attempt((dx*k-dz*l)*k,(dz*k+dx*l)*k))return;
  }
}
// Fit the perspective projection itself. A road can turn beyond both of
// its endpoints. Include its strips, island rims and the high flight line.
// In view space each side supplies a linear bound on the camera translation.
function fitAtlas(w,a,b,width,height,layer=0,traveler=null){
  const levels=w.inside?[-220,...w.cuts,220]:null;
  const sliced=layer&&levels;
  const onFloor=p=>!sliced||p[1]>=levels[layer-1]-.46&&p[1]<=levels[layer]+.47;
  const small=width<487,low=height<511;
  const c=cos(a),s=sin(a),up=sin(b),fo=cos(b);
  const margin=sliced?24:39;
  const planner=view?.planner;
  const left=min(.34,2*(small?margin:planner?112:52)/width)-1;
  const right=1-min(small?.34:.52,2*(small?margin:planner?52:width<760?125:151)/width);
  const padBottom=planner?(low?102:145)+(w.inside&&width<=680&&!low?32:0):low?36:w.inside&&width<=680?88:height<680?48:61;
  const padTop=planner?(small?105:low?60:92):small?144:low?66:110;
  const bottom=min(planner?.71:.47,2*padBottom/height)-1;
  const top=1-min(.53,2*padTop/height);
  let loX=-Infinity,hiX=Infinity,loY=-Infinity,hiY=Infinity,front=-Infinity;
  function include(p,dx=0,dz=0){
    const x=p[0]+dx,y=p[1]-w.midY,z=p[2]+dz;
    const forward=s*x-c*z,depth=forward*fo-y*up;
    const h=(x*c+z*s)*1.68*height/width;
    const v=(y*fo+forward*up)*1.68;
    loX=max(loX,h-right*depth);hiX=min(hiX,h-left*depth);
    loY=max(loY,v-top*depth);hiY=min(hiY,v-bottom*depth);
    front=max(front,-depth);
  }
  if(sliced&&traveler)include(traveler);
  // Treat the open-field border and silhouette as part of the object.
  // A map that only fits the trail graph loses untrodden corners.
  if(w.open){
    if(w===worlds[3].field){
      for(let i=0;i<72;i++)for(const h of [-5,15])include([65*sin(i*PI/36),h,65*cos(i*PI/36)]);
      include([3,35,-3]);include([26,42,-13]);
    }else{
      const cap=w===worlds[1].field?29:w===worlds[2].field?25:21;
      for(const x of [-64,64])for(const z of [-64,64])for(const y of [-5,cap])include([x,y,z]);
    }
  }
  for(const site of w.sites){
    if(!onFloor(site.p))continue;
    for(let k=0;k<12;k++)include(site.p,site.r*cos(k*PI/6),site.r*sin(k*PI/6));
    for(const p of site.outline)include(p);
  }
  for(const e of w.paths)e.line.forEach((p,i)=>{
    const [dx,dz]=e.sides[i];
    if(onFloor(p)){include(p,dx,dz);include(p,-dx,-dz)}
    // Include the actual cut in a ramp, including sparse samples at stairs.
    if(!sliced||!i)return;
    const q=e.line[i-1];
    for(const y of [levels[layer-1]-.46,levels[layer]+.47]){
      if((q[1]-y)*(p[1]-y)>=0)continue;
      const t=(y-q[1])/(p[1]-q[1]),hit=blend(q,p,t);
      const x=mix(e.sides[i-1][0],dx,t),z=mix(e.sides[i-1][1],dz,t);
      include(hit,x,z);include(hit,-x,-z);
    }
  });
  for(const p of w.flight?.line||[])include(p);
  const dist=max(w.inside?76:118,front+28,(loX-hiX)/(right-left),(loY-hiY)/(top-bottom))+1;
  const across=(loX+hiX-dist*(right+left))*.5/1.68*width/height;
  const along=(loY+hiY-dist*(top+bottom))*.5/1.68/up;
  return {pan:[across*c+along*s,w.midY,across*s-along*c],range:dist+along*fo};
}
function centerAtlas(){
  const narrow=innerWidth/innerHeight<.84;
  view.azimuth=terrain.open?(narrow?-.049:-.422):narrow?-.13:-.78;
  view.elevation=narrow?(terrain.inside&&view.layer?1.2:.94):.71;
  Object.assign(view,fitAtlas(terrain,view.azimuth,view.elevation,innerWidth,innerHeight,view.layer,hero.p));
  view.fullAtlas=true;
}
function survey(on,centered=true){
  if(on)view.watch=null;
  if(on===view.survey)return;
  view.layer=0;
  keys.clear();restPad();book=false;
  if(on){
    autoWalk=false;
    if(centered)centerAtlas();
    else{
      view.fullAtlas=false;view.azimuth=view.yaw;view.elevation=.54;
      view.pan=hero.p.slice();view.range=max(34,view.distance);
    }
    document.exitPointerLock?.();
  }
  if(!on)view.planner=null;
  picked=-1;previewPath=[];previewMark=null;view.survey=on;
}
function zoomBy(delta){
  if(typeof festival!=='undefined'&&festival){paradeZoom(delta);return}
  if(talk){talk.zoom=clamp(talk.zoom*exp(-delta*.51),.81,1.424);return}
  if(typeof photo!=="undefined"&&photo){photoZoom(delta);return}
  if(scout){
    scout.range=clamp((scout.range+2)*exp(clamp(delta,-.65,.65))-2,0,20);
    return;
  }
  if(ride&&!view.survey)ride.steer=false;
  if(view.watch){
    const camera=view.watch;
    if(camera.court){
      camera.magnify=clamp(camera.magnify*exp(-clamp(delta,-.56,.56)),.68,2.12);
      return;
    }
    if(camera.relic)camera.touring=false;
    camera.range=clamp(camera.range*exp(clamp(delta,-.56,.56)),camera.home*.43,camera.home*(camera.relic?1.38:1.98));
    return;
  }
  if(!view.survey)view.release=true;
  const factor=exp(clamp(delta,-.68,.68));
  if(view.survey){
    view.fullAtlas=false;
    const next=max(view.planner?31:0,view.range*factor);
    if(next<31){view.distance=25;view.yaw=view.azimuth;survey(false)}
    else view.range=min(max(730,275*innerHeight/innerWidth),next);
  }else{
    const val=(view.distance+2)*factor-2;
    if(val>30){survey(true,false);view.range=min(val+3,54)}
    else view.distance=clamp(val,0,30);
  }
}
function look(dx,dy){
  if(scout){scout.yaw+=dx;scout.tilt=clamp(scout.tilt+dy,-1.297,1.517);return}
  if(view.watch){
    if(view.watch.court){
      const speed=1/max(.91,view.watch.magnify);
      view.watch.yaw+=dx*speed;
      view.watch.pitch=clamp(view.watch.pitch+dy*speed,-.582,1.387);return;
    }
    view.watch.touring=false;view.watch.yaw+=dx;view.watch.pitch=clamp(view.watch.pitch+dy,-.89,1.35);return;
  }
  if(ride&&!view.survey)ride.steer=false;
  freeLookUntil=clock+3.2;
  if(!view.survey)view.release=true;
  if(view.survey){
    view.fullAtlas=false;view.azimuth+=dx;view.elevation=clamp(view.elevation+dy,.115,1.555);
  }else{
    view.yaw+=dx;view.pitch=clamp(view.pitch+dy,-.99,1.39);
  }
}
function pan(dx,dz){
  view.fullAtlas=false;
  const a=view.azimuth;
  view.pan[0]=clamp(view.pan[0]+dx*cos(a)-dz*sin(a),-95,95);
  view.pan[2]=clamp(view.pan[2]+dx*sin(a)+dz*cos(a),-95,95);
}
function viewpoint(){
  if(view.survey){survey(false);return}
  view.release=true;view.distance=view.distance<1.05?6.9:0;
  view.pitch=view.distance?.135:.038;
}
function followView(dt){
  const v=view;
  const a=1-exp(-dt*7.7),b=1-exp(-dt*13.5);
  const survey=v.survey,targetObject=v.watch;
  if(targetObject?.sky)skySequence(targetObject);
  if(targetObject?.relic)relicOrbit(targetObject);
  if(targetObject)v.suspendedCourt=!!targetObject.court;
  if(!targetObject&&v.tracking<.001)v.suspendedCourt=false;
  if(targetObject)v.suspendedSky=!!targetObject.sky;
  if(!targetObject&&v.tracking<.001)v.suspendedSky=false;
  v.tracking=mix(v.tracking,targetObject?1:0,1-exp(-dt*5.1));
  v.blend=mix(v.blend,survey?1:0,a);
  v.rot+=angle((targetObject?targetObject.yaw:survey?v.azimuth:v.yaw)-v.rot)*b;
  // Contract through a doorway, then recover the player's chosen distance
  // on exit. The first person and the survey retain their own lenses.
  const room=terrain.shelter;
  const inside=room?1-ease(-.56,3.66,shelterEdge(room,hero.p[0],hero.p[2])):0;
  const distance=mix(v.distance,min(v.distance,3.93),inside);
  const beside=terrain.open&&v.mate?.mode&&!v.survey&&autoWalk&&clock>freeLookUntil;
  v.escort=mix(v.escort||0,Number(!!beside),1-exp(-dt*4.98));
  const desired=targetObject?targetObject.range:survey?v.range:distance;
  v.zoom=exp(mix(Math.log(v.zoom+1),Math.log(desired+1),a))-1;
  const near=1-ease(.7,2.65,v.zoom);
  if(v.release||hero.stride>.04||autoWalk){v.release=true;v.rise=(v.rise||0)*exp(-dt*4.1)}
  const height=(v.rise||0)+mix(1.6+ease(4,9,v.zoom)*1.18,1.65,near);
  const walkPitch=max(v.pitch,-Math.asin(min(.96,(height-.45)/max(.12,v.zoom))));
  let pitch=targetObject?targetObject.pitch:survey?v.elevation:mix(walkPitch,max(.49,walkPitch),ease(16,30,distance));
  if(targetObject?.relic){
    const floor=region===3?-7:terrain.sea+.751;
    pitch=max(pitch,-Math.asin(min(.98,(relicFocus()[1]-floor)/targetObject.range)));
  }
  // Clear the circular skylight by following the carpet vertically through
  // the shaft. A deliberate look or zoom always overrides auto-framing.
  if(ride&&ride.steer&&!survey&&!targetObject&&!options.still&&v.distance>.35&&region===2){
    const nearWell=1-ease(1.3,9,flat(hero.p,terrain.sites[17].p));
    const above=ease(17.08,20.62,hero.p[1])*(1-ease(32,38,hero.p[1]));
    pitch=mix(pitch,1.46,nearWell*above);
  }
  // When looking down from the high side of a ladder, ease over the upper
  // landing instead of retracting the camera between a rung and the hood.
  if(v.ladder&&v.distance>1.1&&!targetObject&&!survey){
    const gap=flat(v.ladder.p,hero.p);
    const up=cos(PI-v.rot-v.ladder.up);
    const lift=ease(.08,.66,-up)*(1-ease(.26,4.7,gap));
    pitch=mix(pitch,max(pitch,1.296),lift);
    if(gap>4.7)v.ladder=null;
  }
  if(targetObject?.mate){
    const center=mateFocus();
    const margin=center[1]-v.mate.p[1]-.13;
    pitch=max(pitch,-Math.asin(clamp(margin/targetObject.range,-.91,.91)));
  }
  v.tilt=mix(v.tilt,pitch,b);
  const h=hero.p;
  const target=[h[0],hero.visualY+height,h[2]];
  // Move the center toward the atlas only once enough distance is visible.
  const weight=ease(16,31,v.zoom)*ease(.03,.93,v.blend);
  const goal=blend(target,v.pan,weight);
  if(v.tracking>.001||targetObject){
    const subject=v.suspendedCourt?terrain.court.p:terrain.open?mateFocus():terrain.inside?relicFocus():v.suspendedSky?skyFocus(v):visitor().p.slice();
    if(!areaOf()&&!v.suspendedSky&&!v.suspendedCourt&&region===0)subject[1]+=3.28;
    const point=blend(goal,subject,ease(.005,.993,v.tracking));
    if(!options.still)point[1]+=sin(PI*v.tracking)*min(length3(goal,subject)*.28,32);
    v.focus=blend(v.focus,point,b);
  }else v.focus=blend(v.focus,goal,mix(1,b,weight));
  v.fp=near;
}
function footfall(w,item){
  if(!item)return 'stone';
  if(w.shelter&&shelterEdge(w.shelter,hero.p[0],hero.p[2])<.03)return 'board';
  if(item.field)return ['snow','moss','stone','moss'][region];
  const m=(item.site?w.sites:w.paths)[item.id].surface;
  if(m===materials.Plank||m===materials.Timber||m===materials.Deck)return 'board';
  if(m===materials.Snow||m===materials.Track||m===materials.Frost)return 'snow';
  if(m===materials.Mud||m===materials.Moss||m===materials.Grass)return 'moss';
  return 'stone';
}
function tick(dt){
  if(busy||paused||book)return;
  if(typeof photo!=="undefined"&&photo){photoTick(dt);return}
  if(typeof festival!=='undefined'&&festival){paradeStep(dt);return}
  clock+=dt;
  view.daylight=mix(view.daylight,Number(terrain.open?travelLog().twilight:chapters[region].alternate),1-exp(-dt*(options.still?9.4:1.71)));
  if(talk){talkTick(dt);return}
  if(desk){deskStep(dt);return}
  if(instrument){glassStep(dt);return}
  if(scout){scoutStep(dt);return}
  const down=k=>Number(keys.has(k));
  const twirl=down('arrowright')-down('arrowleft'),tilt=down('arrowdown')-down('arrowup');
  if(twirl||tilt)look(twirl*1.72*dt,tilt*1.24*dt);
  let x=down('d')-down('a')+pad.x+stickInput.x,z=down('s')-down('w')+pad.z+stickInput.z;
  const stride=hypot(x,z);
  if(stride>1){x/=stride;z/=stride}
  // The facing angle drops vector magnitude. Preserve it for walking
  // without slowing autonomous routes when the stick is at rest.
  const speed=(keys.has('shift')||pad.boost||stickInput.boost?8.6:4.65)*(stride?min(stride,1):1);
  if(view.survey&&stride)pan(x*dt*view.range*.51,z*dt*view.range*.51);
  if(ride){
    advanceFlight(dt);pulse=max(0,pulse-dt*.27);
    if(clock-lastSave>2.7)save();
    followView(dt);return;
  }
  const before=hero.p;
  if(!view.survey&&stride){autoWalk=false;view.watch=null}
  if(autoWalk&&!view.survey)advanceAlongTrail(dt,speed);
  if(!view.survey&&stride){
    const a=atan2(x,z)-view.yaw;
    if(hero.climb<.1)hero.a+=angle(a-hero.a)*min(1,dt*16);
    walk(sin(a)*speed*dt,cos(a)*speed*dt);
  }
  const n=length3(before,hero.p);
  const foot=region===3?groundAt(terrain,...hero.p):null;
  const ladder=ladderAt(foot);
  hero.climb=mix(hero.climb,ladder?1:0,1-exp(-dt*14));
  if(ladder){
    const {a,b}=ladder,dir=b[1]>a[1]?1:-1;
    const facing=atan2((b[0]-a[0])*dir,(b[2]-a[2])*dir);
    hero.a+=angle(facing-hero.a)*min(1,dt*17);
    view.ladder={p:hero.p,up:facing};
  }
  if(n>0){
    travelled+=n;
    const oldPhase=hero.phase;
    // The outlook ladder has 28 rungs in 10 vertical meters.
    const change=ladder?(hero.p[1]-before[1])*(28*PI/10):n*3.05;
    hero.phase=(hero.phase+change+2*PI)%(2*PI);
    if(floor(oldPhase/PI)!==floor(hero.phase/PI)){
      const surface=(foot||groundAt(terrain,...hero.p))?.item;
      const type=footfall(terrain,surface);
      if(typeof tracks!=='undefined'&&type!=='board'&&region!==3)tracks?.press(hero.p,hero.a,hero.phase>PI?-1:1);
      if(typeof soundscape!=='undefined')soundscape.foot(type,speed);
    }
    explore();
  }
  const effort=n>0?min(1,Math.sqrt(n/max(dt*4.65,.00001))):0;
  hero.stride=mix(hero.stride,effort,1-exp(-dt*16));
  hero.visualY=mix(hero.visualY,hero.p[1],1-exp(-dt*25));
  pulse=max(0,pulse-dt*.27);
  if(terrain.open)mateStep(dt,!!stride);
  if(view.watch?.court)courtStep(dt);
  if(aim>=0&&!autoWalk&&clock>guideTimer)routeTo(aim);
  if(clock-lastSave>2.7)save();
  followView(dt);
}

// Dijkstra with a virtual start on the precise segment under the traveler.
// Enter a loop from either end without sending the traveler back to its start.
function directions(w,pos,id=-1){
  if(w.open)return fieldPaths(w,pos,id);
  const below=groundAt(w,...pos);
  if(!below)return;
  const costs=w.sites.map(()=>Infinity),chains=w.sites.map(()=>[]),todo=new Set(w.sites.keys());
  const item=below.item;
  if(item.site){
    const hub=w.sites[item.id].p;
    if(item.bay){
      const b=item.bay.p;
      costs[item.id]=length3(pos,b)+length3(b,hub);chains[item.id]=[pos,b,hub];
    }else{
      costs[item.id]=length3(pos,hub);chains[item.id]=[pos,hub];
    }
  }else{
    const e=w.paths[item.id],i=item.i;
    costs[e.a]=e.cumulative[i-1]+length3(pos,e.line[i-1]);
    costs[e.b]=e.cost-e.cumulative[i]+length3(pos,e.line[i]);
    chains[e.a]=[pos,...e.line.slice(0,i).reverse()];
    chains[e.b]=[pos,...e.line.slice(i)];
  }
  while(todo.size){
    let cur=-1,best=Infinity;
    for(const i of todo)if(costs[i]<best){best=costs[i];cur=i}
    if(cur===-1||cur===id)break;
    todo.delete(cur);
    for(const [next,e] of w.sites[cur].edges){
      if(best+e.cost>=costs[next])continue;
      costs[next]=best+e.cost;
      const line=e.a===cur?e.line:e.line.slice().reverse();
      chains[next]=chains[cur].concat(line.slice(1));
    }
  }
  return {costs,chains};
}
function trailDistance(line,pos=hero.p){
  if(!line.length)return 0;
  let sum=0;
  for(let i=0;i<line.length;i++){
    sum+=length3(pos,line[i]);pos=line[i];
  }
  return sum;
}
function remaining(){
  if(!guide.length)return 0;
  return trailDistance(autoWalk?guide:guide.slice(1));
}
function routeTo(id){
  if(id===MARK){followMark(trailMark);return}
  const w=terrain;
  const result=directions(w,hero.p,id);
  if(!result){message('先回到路面再引路',2);return}
  const {costs,chains}=result;
  if(id===-1){
    let d=Infinity;
    w.sites.forEach((s,i)=>{
      if(s.action&&!has(travelLog().lit,i)&&i!==waypoint&&costs[i]<d){id=i;d=costs[i]}
    });
    if(id===-1&&waypoint>=0&&waypoint!==SEAL&&!atCourt()&&!atInstrument()&&!atDoor()&&!has(travelLog().lit,waypoint)){
      message(areaOf()?'按 E '+w.sites[waypoint].action:'按 E 点亮身边的灯台',2.6);return;
    }
    if(id===-1){message(terrain.open?'三处光景已集齐，按 J 翻看相簿':terrain.inside?terrain.item+'已集齐，按 K 返回'+names[region]:'本境灯火已齐，按 M 游览其他大境',3);return}
  }
  if(!chains[id]?.length){message('暂时找不到通路',2);return}
  if(aim!==id)releaseTour();
  aim=id;trailMark=null;guide=chains[id];guideTimer=clock+.32;
}
function toggleTrail(){
  if(aim!==-1){
    if(trailMark?.scent&&view.mate)view.mate.cruise=false;
    releaseTour();aim=-1;autoWalk=false;guide=[];trailMark=null;
  }
  else routeTo(-1);
}


// Follow the very same walk strips as manual control; touching a movement
// key hands the controller back. Looking around temporarily releases yaw.
function startWalk(id){
  routeTo(id);
  if(aim<0)return;
  const goal=destination();
  if(length3(hero.p,goal.p)<(aim===MARK?(terrain.open?.025:.38):atWorkshop(aim)?.42:3)){
    message('已到'+goal.name,2);reachStop();return;
  }
  autoWalk=true;stalled=0;freeLookUntil=clock;
}
function advanceAlongTrail(dt,speed){
  if(aim<0){autoWalk=false;return}
  while(guide.length>1&&flat(hero.p,guide[0])<(terrain.open?.001:.12))guide.shift();
  if(!guide.length){autoWalk=false;return}
  const target=guide[0],a=hero.p;
  const dx=target[0]-a[0],dz=target[2]-a[2],length=hypot(dx,dz);
  if(length<.001){if(trailMark?.scent)autoWalk=false;else reachStop();return}
  if(clock>=freeLookUntil){
    const p=guide[min(3,guide.length-1)];
    let theta=atan2(p[0]-a[0],a[2]-p[2]);
    if(atWorkshop(aim)){
      const face=ease(5.41,1.41,flat(a,terrain.sites[aim].p));
      if(face>0)theta+=face*angle(welcomeAngle(a,view.fp)[0]-theta);
    }
    view.yaw+=angle(theta-view.yaw)*(1-exp(-dt*3.65));
    const slope=atan2(a[1]-p[1],max(1,flat(a,p)));
    const steep=ease(.51,.98,slope);
    const pitch=(view.fp>.5?.055:.14+.238*(view.escort||0))+.58*slope+(1-view.fp)*.521*steep;
    view.pitch=mix(view.pitch,pitch,1-exp(-dt*3.1));
  }
  if(hero.climb<.1)hero.a+=angle(atan2(dx,dz)-hero.a)*min(1,dt*14);
  const step=min(speed*dt/length,1);
  walk(dx*step,dz*step);
  if(flat(hero.p,target)>length-dt*.22)stalled+=dt;
  else stalled=0;
  if(stalled>.58){
    autoWalk=false;
    message('前面有遮挡，绕开后按 G 继续',3);
  }
}

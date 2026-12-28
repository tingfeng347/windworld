// Endpoint 31 is reserved for an arbitrary point on a centerline. It never
// enters the journal bit sets, the lamp array or the renderer landmark slots.
const MARK=31;
const roadNames=['小径','吊桥','栈道','台阶','山洞','拱廊','山脊','水渠','树洞','绳梯'];
let trailMark=null,previewMark=null;
const destination=()=>aim===MARK?trailMark:terrain.sites[aim];
function markOn(w,e,i,t){
  if(!e||i<1||i>=e.line.length||!Number.isFinite(t)||t<0||t>1)return null;
  const p=blend(e.line[i-1],e.line[i],t);
  if(w.open)p[1]=fieldHeight(w,p[0],p[2]);
  const along=mix(e.cumulative[i-1],e.cumulative[i],t);
  if(!groundAt(w,...p,.09))return null;
  return {e,i,p,along,name:roadNames[e.style]+'路标',
      note:w.sites[e.a].name+'　—　'+w.sites[e.b].name,
      key:[e.a,e.b,along/e.cost]};
}
function bookmark(w,key){
  if(!Array.isArray(key)||key.length!==3||!key.every(Number.isFinite))return null;
  const [a,b,u]=key;
  if(w.open&&a===-1)return fieldPin(w,b,u);
  const e=w.paths.find(e=>e.a===a&&e.b===b);
  if(!e||u<0||u>1)return null;
  const length=u*e.cost;
  let i=1;while(i<e.line.length-1&&e.cumulative[i]<length)i++;
  return markOn(w,e,i,clamp((length-e.cumulative[i-1])/(e.cumulative[i]-e.cumulative[i-1]),0,1));
}
// Split a path at the destination without changing the permanent graph.
// Consider both endpoints, as well as walking directly along the same strip.
function pathToMark(w,pos,mark,network=null){
  if(!mark)return;
  if(w.open)return fieldRoute(w,pos,mark.p);
  const route=network||directions(w,pos);
  if(!route)return;
  const {e,i,p}=mark;
  const fromA=[...route.chains[e.a],...e.line.slice(1,i),p];
  const fromB=[...route.chains[e.b],...e.line.slice(i,-1).reverse(),p];
  const choices=[fromA,fromB];
  const start=groundAt(w,...pos);
  if(!start.item.site&&w.paths[start.item.id]===e){
    const j=start.item.i;
    const between=i>j?e.line.slice(j,i):e.line.slice(i,j).reverse();
    choices.push([pos,...between,p]);
  }
  let best=Infinity,chosen;
  for(const line of choices){
    const length=trailDistance(line,pos);
    if(length<best){chosen=line;best=length}
  }
  return {line:chosen,cost:best};
}
function followMark(mark){
  const route=pathToMark(terrain,hero.p,mark);
  if(!route)return false;
  if(!matchesStop(mark.key,aim,trailMark?.key))releaseTour();
  aim=MARK;trailMark=mark;guide=route.line;guideTimer=clock+.32;
  return true;
}
function landOnRoad(mark){
  if(mark.field){
    hero.p=mark.p.slice();hero.a=PI-view.yaw;arrive(mark.name,.16,7,0);
    return;
  }
  const {p,e,i}=mark,left=e.line[i-1],right=e.line[i];
  // Land looking along the trail, in the direction the player was walking.
  const sign=length3(hero.p,left)<=length3(hero.p,right)?1:-1;
  const yaw=atan2((right[0]-left[0])*sign,(left[2]-right[2])*sign);
  const pitch=clamp(.168+.5*atan2((left[1]-right[1])*sign,flat(left,right)),-.233,1.156);
  hero.p=p.slice();hero.a=PI-yaw;view.yaw=yaw;
  arrive(mark.name,pitch,6.86,0);
}
// Use perspective-correct interpolation. Overlapping paths can have the same
// (x,z) but different heights. Prefer a visible, closer surface on a tie.
function findRoad(x,y,camera,tolerance){
  const depth=p=>(p[0]-camera[0])*camera[12]+(p[1]-camera[1])*camera[13]+(p[2]-camera[2])*camera[14];
  let best=Infinity,front=Infinity,choice=null;
  for(const e of terrain.paths){
    let a=projectToMap(e.line[0],camera);
    let distance=Infinity,candidate=null;
    for(let i=1;i<e.line.length;i++){
      const b=projectToMap(e.line[i],camera),start=a;
      a=b;
      if(!start||!b)continue;
      const dx=b[0]-start[0],dy=b[1]-start[1],len=dx*dx+dy*dy;
      const u=clamp(((x-start[0])*dx+(y-start[1])*dy)/max(len,.001),0,1);
      const gap=hypot(x-start[0]-u*dx,y-start[1]-u*dy);
      const d0=depth(e.line[i-1]),d1=depth(e.line[i]);
      const t=u*d0/((1-u)*d1+u*d0),d=mix(d0,d1,t);
      const width=e.w*innerHeight*camera[11]/(2*d);
      if(gap>tolerance+width)continue;
      if(gap>=distance)continue;
      const m=markOn(terrain,e,i,t);
      if(m&&onLayer(m.p)){
        distance=gap;
        candidate={mark:m,score:max(0,gap-width*.52),d};
      }
    }
    if(!candidate)continue;
    const {mark,score,d}=candidate;
    if(score>best+.25||(abs(score-best)<=.25&&d>=front))continue;
    choice=mark;best=score;front=d;
  }
  if(choice){
    for(const id of [choice.e.a,choice.e.b]){
      const site=terrain.sites[id];
      if(length3(choice.p,site.p)<site.r*.91)return {id};
    }
    return {id:MARK,mark:choice};
  }
  // A broad clearing may extend well beyond the center of a trail.
  for(const [id,s] of terrain.sites.entries()){
    if(!onLayer(s.p))continue;
    const xy=projectToMap(s.p,camera);
    if(!xy)continue;
    const distance=hypot(xy[0]-x,xy[1]-y);
    const radius=s.r*innerHeight*camera[11]/(2*depth(s.p));
    if(distance<radius+tolerance*.61&&distance<best){choice={id};best=distance}
  }
  return choice;
}
// Resolve against the displayed camera at press time. A finishing
// zoom, a small finger tremor or a slow release must not move the pin.
function roadPress(e){
  if(!view.survey||view.blend<.84||busy||book||hidden||photo)return;
  const x=e.clientX,y=e.clientY;
  let hit=findRoad(x,y,uniforms,e.pointerType==='touch'?13:6);
  if(!hit&&terrain.open)hit=pickField(x,y,uniforms);
  return {hit,source:view,layer:view.layer};
}
function pickRoad(press){
  if(!press||press.source!==view||press.layer!==view.layer||!view.survey||busy||book||hidden||photo)return;
  if(press.hit)mapChoice(press.hit.id,press.hit.mark);
  else deselect();
}

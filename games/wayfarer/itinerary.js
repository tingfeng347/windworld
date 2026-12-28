// A custom trip belongs to one map. A stop stores a site number or the
// same serializable centreline/field coordinate as the paper crane. The
// route between stops is always rebuilt from terrain, never from save data.
const maxStops=16;
const excursion=()=>({stops:[],next:0,halt:false,active:false});
const routeExamples=[
  [['听雪寻鹤',[8,24,25,26,27,28,29,24]],['冰瀑上方',[2,6,11,12,14,17,18]],['雪线投书',[1,3,7,11,12,16]]],
  [['灯下看莲',[11,24,25,26,28,29,24]],['树顶天窗',[1,2,7,10,13,15,17]],['沿溪访茶',[1,7,10,13,14,17,19]]],
  [['月过花渠',[16,24,29,17,26,27,28,24]],['月下漏刻',[1,2,5,7,12,14,15,16]],['香料与蓝布',[1,4,8,13,18,20,22]]],
  [['港湾一圈',[1,24,28,27,26,25,29,1]],['从船底到桅顶',[3,4,6,9,11,14,17]],['沿海看麦浪',[1,5,7,10,15,16,20]]]
];
function tripIdea(){return routeExamples[region][terrain.open?2:terrain.inside?1:0]}
function courseCopy(t){
  return t?.stops?.length?{stops:t.stops.map(k=>Array.isArray(k)?k.slice():k),
    next:t.next,active:t.active,halt:t.halt}:null;
}
function tripPoint(w,key){
  return Number.isInteger(key)?w.sites[key]:bookmark(w,key);
}
function matchesStop(key,id,pin){
  if(Number.isInteger(key))return key===id;
  return id===MARK&&Array.isArray(key)&&pin?.length===3&&key.every((v,i)=>abs(v-pin[i])<1e-6);
}
function savedCourse(w,ch,raw,strict){
  if(raw==null)return;
  const ok=Array.isArray(raw.stops)&&raw.stops.length>0&&raw.stops.length<=maxStops&&
    Number.isInteger(raw.next)&&raw.next>=0&&raw.next<=raw.stops.length&&
    typeof raw.halt==='boolean'&&typeof raw.active==='boolean'&&
    raw.stops.every(key=>!!tripPoint(w,key))&&(!raw.active||
      !ch.flight&&ch.position&&raw.next<raw.stops.length&&matchesStop(raw.stops[raw.next],ch.aim,ch.pin));
  if(ok)return courseCopy(raw);
  if(strict)throw Error('路线里有无法到达的路标');
}
function currentTour(){
  const t=travelLog().course;
  return t?.active&&aim>=0&&matchesStop(t.stops[t.next],aim,trailMark?.key)?t:null;
}
function releaseTour(){
  const t=travelLog().course;
  if(t)t.active=false;
}
function previewLeg(w,from,key){
  if(Number.isInteger(key)){
    const r=directions(w,from,key);
    return r?.chains[key]?.length?{cost:r.costs[key],line:r.chains[key]}:null;
  }
  return pathToMark(w,from,bookmark(w,key));
}
function buildTrip(w,t,origin){
  const legs=[],points=[];
  let cost=0,climb=0,from=origin;
  for(let i=0;i<t.stops.length;i++){
    const key=t.stops[i],stop=tripPoint(w,key);
    if(!stop)return;
    points.push(stop);
    const leg=i<t.next?null:previewLeg(w,from,key);
    if(i>=t.next){
      if(!leg?.line?.length||!Number.isFinite(leg.cost))return;
      cost+=leg.cost;
      for(let j=1;j<leg.line.length;j++)climb+=max(0,leg.line[j][1]-leg.line[j-1][1]);
      from=stop.p;
    }
    legs.push(leg);
  }
  return {points,legs,cost,climb};
}
// A continuous tour passes right over a checkpoint. In pause mode stop at
// the same interaction radius as a normal assisted walk. Never switch the
// player back to automatic motion after manual input, loading or a map visit.
function tourRadius(k,walking){
  if(walking&&currentTour()&&!currentTour().halt)return terrain.open?.025:.147;
  return k===MARK?(terrain.open?.025:.38):atWorkshop(k)?.42:2.9;
}
function continueTour(walking,announce=true){
  const t=travelLog().course;
  if(!t||!t.stops.length)return false;
  if(terrain.open&&view.mate?.mode)releaseMate(true);
  if(aim!==-1)toggleTrail();
  t.active=false;
  while(t.next<t.stops.length){
    const key=t.stops[t.next],stop=tripPoint(terrain,key);
    const id=Number.isInteger(key)?key:MARK;
    if(!stop)break;
    if(length3(hero.p,stop.p)<tourRadius(id,false)){t.next++;continue}
    if(id===MARK)followMark(stop);else routeTo(id);
    if(aim!==id)break;
    t.active=true;autoWalk=walking;stalled=0;freeLookUntil=clock;
    if(announce)message('下一站　'+stop.name,2.31,(t.next+1)+' / '+t.stops.length);
    return true;
  }
  autoWalk=false;
  if(t.next>=t.stops.length){
    if(announce)message('走完了这条路线',3.4,'共 '+t.stops.length+' 站');
  }else message('这一段暂时走不通',3.1,'在舆图上修改路线后再试');
  return false;
}
function reachStop(){
  const t=currentTour();
  if(!t){toggleTrail();return}
  const moving=autoWalk&&!t.halt;
  const visited=destination();
  t.next++;
  toggleTrail();
  if(t.next<t.stops.length&&continueTour(moving,false)){
    const label=t.next+' / '+t.stops.length+'　'+visited.name;
    message(label,2.84,'下一站　'+destination().name+(moving?'':typeof touching!=='undefined'&&touching?'　·　点漫游继续':'　·　G 继续'));
  }else if(t.next>=t.stops.length)message('走完了这条路线',3.4,'共 '+t.stops.length+' 站　·　'+visited.name);
  save();
}

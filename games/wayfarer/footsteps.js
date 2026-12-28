// Record the strip the boots actually touch. The two clearings overlap the
// road ends, so exclude those areas when partitioning each link into sectors.
function prepareFootpaths(w){
  w.paths.forEach((e,id)=>{
    const visible=[];
    for(let i=0;i<=64;i++){
      const d=e.cost*i/64;
      let k=1;while(k<e.line.length-1&&e.cumulative[k]<d)k++;
      const p=blend(e.line[k-1],e.line[k],(d-e.cumulative[k-1])/(e.cumulative[k]-e.cumulative[k-1]));
      const item=groundAt(w,...p,.09)?.item;
      if(item&&!item.site&&item.id===id)visible.push(d);
    }
    const first=visible[0]??e.cost*.4,last=visible.at(-1)??e.cost*.6;
    // Keys survive a change to the serialization order. Check both length
    // and orientation, so a redesigned bridge never inherits a full mask.
    const spans=clamp(Math.round((last-first)/2),2,24);
    e.hike={key:e.a+'-'+e.b+'-'+Math.round(e.cost*10)+'-'+spans,first,last,spans,all:(1<<spans)-1};
  });
}
function sector(path,distance){
  const {first,last,spans}=path.hike;
  return clamp(floor(spans*(distance-first)/max(.01,last-first)),0,spans-1);
}
function stepOnRoad(ground){
  const {item,u}=ground;
  if(item.site||item.field)return;
  const e=terrain.paths[item.id],book=travelLog().walked;
  const key=e.hike.key,d=mix(e.cumulative[item.i-1],e.cumulative[item.i],u);
  book[key]=(book[key]||0)|(1<<sector(e,d));
}
function roadInk(ch,e){
  return ch.walked[e.hike.key]||0;
}
function walkedSegments(ch,e){
  const bits=roadInk(ch,e),lines=[];
  if(!bits)return lines;
  let run=null;
  for(let i=1;i<e.line.length;i++){
    const d=(e.cumulative[i-1]+e.cumulative[i])*.5;
    if(!has(bits,sector(e,d))){run=null;continue}
    if(!run){run=[e.line[i-1]];lines.push(run)}
    run.push(e.line[i]);
  }
  return lines;
}
function walkedCount(i,w=worlds[i]){
  return w.paths.reduce((n,e)=>n+Number(roadInk(travelLog(i,w),e)===e.hike.all),0);
}
function readFootpaths(w,record,strict,legacy=false){
  const result={};
  if(record==null)return result;
  if(typeof record!=='object'||Array.isArray(record)){
    if(strict)throw Error('游记中的步行记录格式不正确');
    return result;
  }
  for(const {hike} of w.paths){
    let n=record[hike.key];
    if(legacy&&n==null){
      // A graded doorstep can change path length and sector count. Match
      // the old oriented edge, then sample its sector mask by distance.
      const pair=hike.key.split('-').slice(0,2).join('-')+'-';
      const key=w.prior.keys.find(k=>k.startsWith(pair));
      if(!key||record[key]==null)continue;
      const old=record[key],count=Number(key.split('-')[3]);
      if(!Number.isInteger(old)||old<0||old>=(1<<count)){
        if(strict)throw Error('旧版游记中的路段标记超出范围');
        continue;
      }
      n=0;
      for(let k=0;k<hike.spans;k++)if(has(old,floor((k+.5)*count/hike.spans)))n|=1<<k;
    }
    if(n==null)continue;
    if(!Number.isInteger(n)||n<0||n>hike.all){
      if(strict)throw Error('游记中的路段标记超出范围');
    }else if(n)result[hike.key]=n;
  }
  return result;
}
// Find a waypoint inside the largest unwalked interval of each road.
// A repeat click cycles through alternatives in walking-distance order.
function unwalkedRoutes(w,ch,pos){
  const routes=[],network=directions(w,pos);
  if(!network)return routes;
  for(const e of w.paths){
    const {spans,first,last,all}=e.hike,mask=roadInk(ch,e);
    if(mask===all)continue;
    let start=0,count=0;
    for(let i=0;i<spans;){
      if(has(mask,i)){i++;continue}
      const begin=i;
      while(i<spans&&!has(mask,i))i++;
      if(i-begin>count){start=begin;count=i-begin}
    }
    const fromA=network.costs[e.a]+first<network.costs[e.b]+e.cost-last;
    const k=start+(fromA?count-.5:.5);
    const d=mix(first,last,k/spans);
    const mark=bookmark(w,[e.a,e.b,d/e.cost]);
    if(!mark)continue;
    const route=pathToMark(w,pos,mark,network);
    if(route)routes.push({mark,cost:route.cost});
  }
  return routes.sort((a,b)=>a.cost-b.cost);
}

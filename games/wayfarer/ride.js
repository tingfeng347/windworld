// The two stations share one arc-length table. The decorative return cabin
// has its own line, so it never moves through the player on the snow route.
let ride=null;
function prepareFlight(f){
  f.arc=[0];
  for(let i=1;i<f.line.length;i++)f.arc.push(f.arc[i-1]+length3(f.line[i],f.line[i-1]));
  f.length=f.arc.at(-1);
}
function onFlight(f,d){
  if(d<=0)return f.line[0].slice();
  if(d>=f.length)return f.line.at(-1).slice();
  let a=0,b=f.arc.length-1;
  while(b-a>1){
    const i=(a+b)>>1;
    if(f.arc[i]>d)b=i;else a=i;
  }
  return blend(f.line[a],f.line[b],(d-f.arc[a])/(f.arc[b]-f.arc[a]));
}
function otherStop(f,id){
  if(!f)return -1;
  return id===f.from?f.to:id===f.to?f.from:-1;
}
function boarding(){
  if(!terrain.flight)return -1;
  const f=terrain.flight;
  for(const id of [f.from,f.to])if(length3(hero.p,terrain.sites[id].p)<4.25)return id;
  return -1;
}
function flightProgress(f,t){
  // Near-constant cruising speed, rounded departures and arrivals.
  const ramp=min(2.84,f.duration*.158);
  const x=clamp(t,0,f.duration),h=min(x,f.duration-x);
  const d=(h<ramp?.5*h*h/ramp:h-.5*ramp)/(f.duration-ramp);
  return x>f.duration*.5?1-d:d;
}
function flightPoint(f,from,t){
  const ratio=flightProgress(f,t);
  const d=f.length*(from===f.from?ratio:1-ratio);
  const sign=from===f.from?1:-1;
  const p=onFlight(f,d);
  const dir=(u,w)=>atan2(w[0]-u[0],u[2]-w[2]);
  let a=onFlight(f,d-sign*2.7),b=onFlight(f,d+sign*2.7);
  if(flat(a,b)<.24){
    a=onFlight(f,d-sign*9);b=onFlight(f,d+sign*9);
  }
  return {p,heading:dir(a,b),d};
}
function resumeFlight(from,time,steer){
  const f=terrain.flight,to=otherStop(f,from);
  const point=flightPoint(f,from,time);
  ride={from,to,time,steer,d:point.d,heading:point.heading};
  hero.p=point.p;hero.visualY=point.p[1];hero.a=PI-point.heading;
  hero.stride=hero.climb=0;
  view.focus=[point.p[0],point.p[1]+(view.distance<.35?1.65:2.69),point.p[2]];
  view.ladder=null;view.rise=0;
  waypoint=-1;zone=from;activeNote=-1;aim=-1;guide=[];autoWalk=false;trailMark=null;
}
function board(from){
  const f=terrain.flight,to=otherStop(f,from);
  if(to<0||ride)return;
  const start=hero.p,point=terrain.sites[from].p;
  const here=length3(start,point)<4.25;
  survey(false);view.watch=null;view.tracking=0;
  keys.clear();restPad();
  chapters[region].seen|=1<<from;
  resumeFlight(from,0,!options.still);
  const delay=here?clamp(flat(start,point)/4.6,.22,1):.51;
  if(here&&flat(start,point)>.12){
    ride.walkOn=start;
    hero.p=start;hero.visualY=start[1];hero.a=atan2(point[0]-start[0],point[2]-start[2]);
  }
  ride.time=-delay;ride.delay=delay;
  if(!options.still){
    view.yaw=ride.heading;view.rise=0;
    view.pitch=view.distance<.35?.053:[.18,.213,.169,.237][region];
    if(view.distance>1)view.distance=[7.63,7.9,8.38,9.64][region];
  }
  if(!here||view.blend>.52)view.clearance=1;
  message(f.name,2.68,terrain.sites[from].name+'　→　'+terrain.sites[to].name);
  save();
}
function disembark(returning=false,quiet=false){
  if(!ride)return;
  const stop=returning?ride.from:ride.to,site=terrain.sites[stop];
  ride=null;hero.p=site.p.slice();hero.visualY=hero.p[1];hero.stride=0;
  hero.climb=0;keys.clear();restPad();
  zone=-1;explore();
  if(!quiet){
    message('抵达'+site.name,2.47);
    save();
  }
}
function flightControl(){
  const f=terrain.flight;
  if(ride){survey(false);disembark();return}
  const stop=boarding();
  if(stop>=0&&!view.survey){board(stop);return}
  const costs=directions(terrain,hero.p)?.costs;
  const near=costs&&costs[f.to]<costs[f.from]?f.to:f.from;
  survey(true);centerAtlas();picked=-1;mapChoice(near);
}
function advanceFlight(dt){
  const f=terrain.flight,r=ride;
  if(view.survey)return;
  r.time+=dt;
  if(r.time>=f.duration){disembark();return}
  const point=flightPoint(f,r.from,r.time);
  if(r.time<0&&r.walkOn){
    const k=ease(-r.delay,0,r.time);
    const p=blend(r.walkOn,point.p,k);
    hero.phase+=3.05*length3(p,hero.p);hero.p=p;
    hero.stride=sin(PI*k);
  }else{
    hero.p=point.p;hero.stride=0;
  }
  hero.visualY=hero.p[1];
  r.d=point.d;r.heading=point.heading;
  hero.a+=angle(PI-point.heading-hero.a)*(1-exp(-dt*13));
  if(r.steer&&!options.still){
    const ahead=flightPoint(f,r.from,r.time+.48);
    const facing=point.heading+angle(ahead.heading-point.heading)*.47;
    view.yaw+=angle(facing-view.yaw)*(1-exp(-dt*5.5));
  }
}
function setCarrier(){
  if(!ride){uniforms.fill(0,160,164);return}
  const {from,time,heading}=ride,f=terrain.flight;
  const life=min(time+.35,f.duration-time);
  const scale=ease(.01,.49,life);
  const t=(hero.p[0]-f.line[0][0])*.1;
  const cable=region===0?f.line[0][1]+10*t+7.6-1.76*t*(1-t)-hero.visualY:0;
  const turn=angle(flightPoint(f,from,time+.26).heading-heading);
  uniforms.set([scale,cable,clamp(turn*.62,-.183,.183),PI-heading],160);
}
function flightEmbers(at,alpha){
  if(!terrain.flight)return;
  const f=terrain.flight;
  if(alpha>.01){
    // Pink moving beads distinguish the airborne itinerary from footpaths.
    for(let i=0;i<f.length;i+=1.84){
      let d=(clock*2.091+i)%f.length;
      if(ride&&ride.from===f.to)d=f.length-d;
      const p=onFlight(f,d);
      at(p[0],p[1]+1.57,p[2],materials.Bloom,alpha*(.69+.285*cos(i*.53)));
    }
  }
  if(ride&&region>0&&alpha===0){
    const k=ride.from===f.from?1:-1;
    for(let i=0;i<65;i++){
      const age=(i/65+clock*.419)%1,d=ride.d-k*age*8.81;
      if(d<0||d>f.length)continue;
      const p=onFlight(f,d),yaw=ride.heading;
      const radius=(i%2?1:-1)*([0,1.24,1.18,2.74][region]+.42*sin(i*3.6+clock*2.47)*age);
      const light=[0,materials.Glow,materials.Sunlight,materials.Bloom][region];
      at(p[0]+cos(yaw)*radius,p[1]+(region===3?.97:-.09)-age*(1+sin(i*7.62)),
          p[2]+sin(yaw)*radius,i%5?light:materials.Light,(1-alpha)*(1-age)*.93);
    }
  }
}

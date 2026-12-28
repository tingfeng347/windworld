// Runs in the same CPU-only environment as the route simulator, away
// from the browser and with a new journal for every run.
module.exports=function checkItineraries(){
  const run=()=>{for(let n=0;autoWalk&&n<42000;n++){advanceAlongTrail(.01,8.6);explore()}};
  let trails=0,count=0;
  for(let i=0;i<4;i++)for(const zone of [false,true,'field']){
    enter(i,true,zone);
    const w=terrain,example=tripIdea()[1].slice();
    const ch=travelLog();
    const x=w.paths[Math.floor(w.paths.length*.472)];
    const road=markOn(w,x,Math.ceil(x.line.length/2),.193);
    assert(road);
    const stops=[road.key,...example,road.key,0];
    if(w.open){
      const p=w.sites.at(-2).p;
      const pin=fieldPin(w,p[0]+.178,p[2]+.281)||fieldPin(w,p[0],p[2]);
      stops.splice(3,0,pin.key);
    }
    const t=ch.course={...excursion(),stops};
    const preview=buildTrip(w,t,hero.p);
    assert.equal(preview.points.length,stops.length);
    assert(preview.cost>20&&preview.climb>=0);
    assert(continueTour(true));
    for(let k=0;k<45;k++)tick(.01);
    assert(autoWalk&&currentTour());
    keys.add('w');tick(.01);keys.clear();
    assert(!autoWalk&&currentTour());
    const raw=snapshot(),j=raw.chapters[i],copy=zone===true?j.inner:zone?j.field:j;
    assert(copy.course.active);
    assert(copy.course.stops!==t.stops);
    JSON.stringify(raw,(key,v)=>{
      assert.notEqual(v,undefined,'emergency export would drop '+key);
      if(typeof v==='number')assert(Number.isFinite(v),'invalid value in '+key);
      return v;
    });
    let saved=validProfile(raw);
    copy.course.stops.push([0,70,1]);
    assert.throws(()=>validProfile(raw),/路标/);
    copy.course.stops.pop();
    copy.course.next=maxStops+1;
    assert.throws(()=>validProfile(raw),/路标/);
    delete copy.course;
    assert.doesNotThrow(()=>validProfile(raw));
    restore(saved);enter(i,false,zone);
    assert(currentTour()&&!autoWalk,'automatic motion after import');
    const resumed=currentTour();
    startWalk(aim);run();
    assert.equal(resumed.next,stops.length,'missed stop '+tripIdea()[0]+' at '+resumed.next+' / '+stops.length+' pos '+hero.p);
    assert(aim<0&&!autoWalk);
    count+=stops.length;
    resumed.stops.reverse();resumed.next=0;resumed.halt=true;
    let n=0;
    assert(continueTour(true));
    while(aim>=0&&n++<stops.length+1){
      const before=resumed.next;
      startWalk(aim);run();
      assert(!autoWalk&&resumed.next>before,'should pause at each stop '+tripIdea()[0]+' #'+before);
    }
    assert.equal(resumed.next,stops.length);
    resumed.next=0;assert(continueTour(false));
    assert(!autoWalk&&currentTour());
    toggleTrail();assert(!currentTour()&&aim<0);
    assert.equal(resumed.stops.length,stops.length,'lost stops after cancellation');
    trails++;
    count+=n;
  }
  console.log(trails+' maps of connected tours, '+count+' automatic and paused stops with save/load and pin validation');
};

// Run after build.py. The JS simulation is shared with the downloadable file.
const fs=require('node:fs'),path=require('node:path'),vm=require('node:vm'),assert=require('node:assert/strict');
const root=path.resolve(__dirname,'../../build/wayfarer');
if(process.argv.includes('--all')||process.argv.includes('--pacing'))require('./pacing-check.cjs')();
if(process.argv.includes('--all')){
  require('./placement-check.cjs')();
  require('./packing-check.cjs')(root,path.resolve(__dirname,'../../out/wayfarer/index.html'))
    .catch(e=>{console.error(e);process.exitCode=1});
}
const worlds=[];
const historical=JSON.parse(require('node:zlib').gunzipSync(fs.readFileSync(path.join(__dirname,'fields-v1.json.gz'))));
// Winding ridges from the last version before the four outer circuits.
// A route can bend around a lamp but must not move the old lamp or road.
const ridges=JSON.parse(require('node:zlib').gunzipSync(fs.readFileSync(path.join(__dirname,'ridges-v1.json.gz'))));
const materials=Object.fromEntries(Array.from(fs.readFileSync(path.join(root,'palette.wgsl'),'utf8')
  .matchAll(/^const (\w+) = (\d+);/gm),m=>[m[1],Number(m[2])]));
for(let i=0;i<4;i++){
  const file=path.join(root,i+'.json');
  if(fs.existsSync(file)){
    const world=JSON.parse(fs.readFileSync(file,'utf8'));
    world.inner=JSON.parse(fs.readFileSync(path.join(root,'hall'+i+'.json'),'utf8'));
    const field=path.join(root,'field'+i+'.json');
    world.field=JSON.parse(fs.readFileSync(field,'utf8'));
    const {clear,heights,keys}=historical[i];
    world.field.prior={keys,clear,heights:heights.map((v,j)=>[j,v]).filter(([j,v])=>v!==world.field.heights[j])};
    worlds.push(world);
  }
}
assert.equal(worlds.length,4,'build all four regions before testing');
if(process.argv.includes('--all')||process.argv.includes('--frusta'))require('./frusta.cjs')(root,worlds,materials);
if(process.argv.includes('--frusta'))process.exit(0);
const logic=['game.js','court.js','wilds.js','workshop.js','post.js','scarf.js','trailmates.js','weather.js','bearing.js','itinerary.js','brush.js','footsteps.js','oriel.js','scout.js','ride.js','profile.js'].map(file=>fs.readFileSync(path.join(__dirname,file),'utf8')).join('\n');
vm.runInNewContext(logic+`
  const s=newSilk(0);s.strokes.push([0,0,4,400,850,36]);
  const valid=validSilk(s,true);
  assert.deepEqual(s,valid);
  s.strokes[0][0]=236;
  assert.equal(valid.strokes[0][0],0);
  assert.equal(validSilk(null,true),null);
  for(const corrupt of [{strokes:[[2,1]]},{tint:Infinity},{print:-1},{flown:0},
    {strokes:[[200,256,78]]},{strokes:[[0,-1000,12]]},{strokes:[new Array(3*(inkLimit+1)).fill(3)]},
    {strokes:Array.from({length:strokeLimit+1},()=>[0,0,11])}]){
    assert.throws(()=>validSilk({...s,...corrupt},true),/纸灯/);
    assert.equal(validSilk({...s,...corrupt},false),null);
  }
  console.log('Bounded lantern pen strokes, legacy sheets and malformed profiles');
`,{assert,worlds:[],materials,console});
const itineraryCheck=require('./itinerary-check.cjs');
vm.runInNewContext(logic+';('+itineraryCheck.toString()+')()',
  {assert,worlds:structuredClone(worlds),materials,console,message(){},document:{},innerWidth:1440,innerHeight:840});
if(process.argv.includes('--itinerary'))process.exit(0);
vm.runInNewContext(logic+`
let failed=0;
function validateWalk(i,w,ch){
  assert.equal(walkedCount(i,w),0);
  assert.equal(unwalkedRoutes(w,ch,hero.p).length,w.paths.length);
  for(const [id,e] of w.paths.entries()){
    for(const rev of [false,true]){
      const line=rev?e.line.slice().reverse():e.line;
      delete ch.walked[e.hike.key];
      hero.p=line[0].slice();
      let last=0;
      for(const pt of line.slice(1)){
        for(let j=0;j<80;j++){
          const d=flat(hero.p,pt);
          if(d<.025)break;
          const f=min(.066/d,1);
          walk((pt[0]-hero.p[0])*f,(pt[2]-hero.p[2])*f);
        }
        if(length3(hero.p,pt)>.56){
          console.log('Stuck',i,id,rev?'back':'out',e.a,e.b,hero.p.map(n=>n.toFixed(2)),pt,'step',last);
          failed++;break;
        }
        last++;
      }
      const ink=roadInk(ch,e);
      assert.equal(ink,e.hike.all,'road '+i+'/'+id+' coverage '+ink.toString(2)+' reversed '+rev);
      assert.equal(walkedSegments(ch,e).length,1);
    }
  }
  assert.equal(walkedCount(i,w),w.paths.length);
  assert.equal(unwalkedRoutes(w,ch,hero.p).length,0);
}
function exerciseRoutes(i,w,ch){
  if(stress&&(!fieldOnly||w.open)){
    let routes=0;
    for(const [from,a] of w.sites.entries())for(const [to,b] of w.sites.entries()){
      if(from===to)continue;
      putTraveler(a.p);startWalk(to);routes++;
      for(let j=0;autoWalk&&j<7000;j++){
        advanceAlongTrail(.01,8.6);explore();
      }
      if(length3(hero.p,b.p)>3.05){
        failed++;
        if(failed<12)console.log('Autowalk blocked',i,from,to,hero.p.map(x=>x.toFixed(1)));
      }
    }
    console.log(routes,'ordered routes simulated');
    putTraveler(w.sites[0].p);ch.walked={};
    let hikes=0;
    for(;hikes<120;hikes++){
      const next=unwalkedRoutes(w,ch,hero.p)[0];
      if(!next)break;
      trailMark=next.mark;startWalk(MARK);
      for(let j=0;autoWalk&&j<4500;j++){advanceAlongTrail(.023,8.6);explore()}
      assert(!autoWalk&&length3(hero.p,next.mark.p)<.39,'reachable new trail');
    }
    assert.equal(walkedCount(i,w),w.paths.length,'no unreachable sectors');
    console.log(hikes,'recommendations walked every trail');
    let marks=0;
    for(const e of w.paths){
      const m=bookmark(w,[e.a,e.b,.5]);
      assert(m,'road midpoint on '+e.a+'-'+e.b);
      assert(length3(bookmark(w,m.key).p,m.p)<.0001);
      const fromSame=bookmark(w,[e.a,e.b,.49]);
      if(!groundAt(w,...fromSame.p).item.site){
        const direct=pathToMark(w,fromSame.p,m);
        assert(direct.cost<e.cost*.04,'direct path on '+e.a+'-'+e.b);
      }
      for(const start of [e.a,e.b,0]){
        putTraveler(w.sites[start].p);trailMark=m;startWalk(MARK);marks++;
        for(let j=0;autoWalk&&j<8200;j++){
          advanceAlongTrail(.01,8.6);explore();
        }
        if(length3(hero.p,m.p)>.38){
          failed++;
          if(failed<13)console.log('road mark blocked',i,start,e.a,e.b,hero.p.map(n=>n.toFixed(2)),m.p);
        }
      }
    }
    assert.equal(bookmark(w,[0,null,.42]),null);
    console.log(marks,'mid-road itineraries simulated');
  }
}

// A bridge crossing at the same XZ has two destinations. Never snap
// through its deck, even when the lower trail happens to be stored first.
const overpass={
  sites:[[0,0,-12],[0,0,12],[-12,9,0],[12,9,0]].map((p,i)=>({p,r:1,name:String(i)})),
  paths:[[0,1],[2,3]].map(([a,b])=>({a,b,w:2,style:1})),walls:[]
};
overpass.paths.forEach(e=>e.line=[overpass.sites[e.a].p,overpass.sites[e.b].p]);
for(const e of overpass.paths){
  e.cost=24;e.cumulative=[0,24];e.sides=e.a?[[0,-1.78],[0,-1.78]]:[[1.78,0],[1.78,0]];
}
overpass.cells=new Map([[0,overpass.paths.map((e,id)=>({a:e.line[0],b:e.line[1],r:2,id,i:1,site:false}))]]);
for(const [y,level] of [[1,0],[8.5,0],[10,9],[68,9]]){
  const near=closestTrail(overpass,[0,y,0]);
  assert.equal(near.id,MARK);assert.equal(near.p[1],level);
}

for(let i=0;i<worlds.length;i++){
  enter(i);
  const w=worlds[i];
  if(stress){
    const original=ridges[i];prepare(original);
    let samples=0;
    const xyz=p=>p.map(n=>Math.round(n*1000)).join(',');
    assert.deepEqual(w.markers.slice(0,24).map(xyz),original.markers.map(xyz),'old lantern placement');
    assert.deepEqual(w.paths.slice(0,original.paths.length).map(e=>e.hike.key),original.paths.map(e=>e.hike.key),'old footprints');
    const pairs=new Set();
    for(const path of w.paths){
      const pair=[path.a,path.b].sort().join('/');
      assert(!pairs.has(pair),'duplicate road '+pair);
      pairs.add(pair);
    }
    for(let x=-91;x<92;x+=.36)for(let z=-91;z<92;z+=.36){
      const cell=original.cells.get(floor(x/8)*1024+floor(z/8))||[];
      for(const item of cell){
        if(item.wall)continue;
        const foot=groundAt(original,x,item.a[1],z);
        if(!foot)continue;
        assert(groundAt(w,x,foot.y,z,.075),'lost old footing '+[i,x,foot.y,z]);
        samples++;break;
      }
    }
    console.log(names[i],samples,'old ground samples, all existing lamps and road masks retained');
  }
  function walkRate(x,z,boost=false){
    putTraveler(w.sites[0].p);
    Object.assign(pad,{x,z,boost});
    for(let frame=0;frame<15;frame++)tick(.01);
    const pace=flat(w.sites[0].p,hero.p)/.15;
    restPad();const at=hero.p;tick(.01);
    assert(Math.abs(flat(at,hero.p))<.0001,'stick release');
    return pace;
  }
  const walkSpeed=walkRate(0,-1);
  assert(abs(walkSpeed-4.65)<.002&&walkRate(0,0)===0,'normal pace and dead zone');
  assert(abs(walkRate(.18,-.24)/walkSpeed-.3)<.002,'gentle diagonal walking speed');
  assert(abs(walkRate(-1,-1)/walkSpeed-1)<.002,'no diagonal speed boost');
  assert(abs(walkRate(0,-1,true)-8.6)<.002,'far drag to sprint');
  putTraveler(w.sites[0].p);
  assert.equal(w.sites.length,30);
  assert(w.sites.length<MARK);
  assert(w.paths.length>w.sites.length);
  for(const [width,height] of [[320,880],[390,844],[844,390],[735,660],[1024,768],[1366,768],[3440,1440]]){
    const narrow=width/height<.84,a=narrow?-.13:-.78,b=narrow?.94:.71;
    const {pan,range}=fitAtlas(w,a,b,width,height);
    for(const p of [...w.sites.map(s=>s.p),...w.paths.flatMap(e=>e.line),...w.flight.line]){
      const x=p[0]-pan[0],y=p[1]-pan[1],z=p[2]-pan[2];
      const forward=sin(a)*x-cos(a)*z;
      const depth=range+forward*cos(b)-y*sin(b),projection=.84*height/depth;
      const px=width*.5+(cos(a)*x+sin(a)*z)*projection;
      const py=height*.5-(y*cos(b)+forward*sin(b))*projection;
      assert(depth>0&&px>20&&px<width-20&&py>32&&py<height-26,'atlas cuts off trail at '+width);
    }
  }
  for(const [id,s] of w.sites.entries()){
    assert(groundAt(w,...s.p),'site '+i+'/'+s.name);
    assert.equal(closestTrail(w,[s.p[0],s.p[1]+1.71,s.p[2]]).id,id,'crane above '+s.name);
    routeTo(id);
    assert(guide.length>0,'reachable by graph: '+s.name);
    assert.deepEqual(guide.at(-1),s.p);
  }
  for(let x=-92;x<96;x+=11)for(let z=-92;z<96;z+=13){
    const near=closestTrail(w,[x,53,z]);
    assert(groundAt(w,...near.p,.09),'marker is on the ground');
    if(near.id===MARK){
      assert(bookmark(w,near.mark.key));
      assert(pathToMark(w,w.sites[0].p,near.mark));
    }
  }
  const dial=w.dial;
  putTraveler(w.sites[dial.site].p);
  assert(atInstrument());
  assert.deepEqual(chapters[i].rings,initialRings(i));
  const d=snapshot();d.chapters[i].rings[0]=-1;
  assert.throws(()=>validProfile(d));
  delete d.chapters[i].rings;d.chapters[i].alternate=true;
  const oldSave=validProfile(d).chapters[i];
  assert(!oldSave.revealed&&!oldSave.alternate);
  assert.deepEqual(oldSave.rings,initialRings(i));
  d.chapters[i].rings=[0,0,0];assert(validProfile(d).chapters[i].alternate);
  validateWalk(i,w,chapters[i]);
  assert.deepEqual(validProfile(snapshot()).chapters[i].walked,chapters[i].walked);
  const damaged=snapshot();damaged.chapters[i].walked[w.paths[0].hike.key]=-1;
  assert.throws(()=>validProfile(damaged));
  delete damaged.chapters[i].walked;assert.deepEqual(validProfile(damaged).chapters[i].walked,{});
  for(const [id,s] of w.sites.entries()){
    putTraveler(s.p);
    assert.equal(zone,id);
    if(s.action){interact();assert(has(chapters[i].lit,id))}
  }
  assert.equal(bitCount(chapters[i].lit),w.maxLit);
  {
    const court=w.court, mask=chapters[i].lit;
    assert(court&&court.site===28&&w.sites[court.site].action==='');
    assert(court.radius>court.depth&&court.range>2*court.radius);
    putTraveler(w.sites[court.site].p);
    for(const b of court.bays){
      const base=w.sites[court.site].p;
      const vx=b.p[0]-base[0],vz=b.p[2]-base[2],d=flat(base,b.p);
      for(let n=0;n<88;n++)for(const side of [-.43,0,.43]){
        const pt=blend(base,b.p,n/87);
        pt[0]+=vz/d*side;pt[2]-=vx/d*side;
        assert(groundAt(w,...pt),'no support at '+pt+' for '+b.name);
      }
      putTraveler(base);
      for(let n=0;n<129;n++)walk(vx/129,vz/129);
      explore();
      assert(hero.bay===b&&atCourt(),'missed '+b.name);
      assert(length3(hero.p,b.p)<.014);
      const saved=snapshot();
      assert(length3(validProfile(saved).chapters[i].position,b.p)<.014);
      startWalk(court.site);
      for(let n=0;n<480&&autoWalk;n++)tick(1/60);
      assert(!autoWalk&&flat(hero.p,base)<3,'cannot walk back from '+b.name);
    }
    putTraveler(w.sites[court.site].p);
    const old=snapshot();
    delete old.chapters[i].unfolded;
    assert.equal(validProfile(old).chapters[i].unfolded,false);
    old.chapters[i].unfolded="false";
    assert.throws(()=>validProfile(old));
    interact();
    const w0=view.watch;
    assert(w0.court&&!w0.awake);
    const advance=n=>{for(let j=0;j<n;j++)tick(.01)};
    advance(185);
    look(PI+court.yaw-w0.yaw,court.pitch-w0.pitch);
    advance(113);assert(!w0.awake,'a view from behind is not a solution');
    look(PI,0);
    advance(19);look(.68,.21);advance(121);
    assert(!w0.awake,'passing through the solution must not count');
    zoomBy(-.23);assert(w0.magnify>1);assert.equal(w0.range,court.range);
    courtControl(' ');advance(117);assert(!w0.awake);
    courtControl(' ');advance(327);
    assert(w0.awake&&chapters[i].unfolded&&courtOpening()>.99);
    assert.equal(validProfile(snapshot()).chapters[i].unfolded,true);
    courtControl('r');advance(91);
    assert(view.watch.court&&!view.watch.awake&&courtOpening()===0);
    keys.add('w');advance(23);keys.clear();
    assert(!view.watch&&courtOpening()>.99);
    assert.equal(chapters[i].lit,mask);
    console.log(w.sites[court.site].name+' parallax, hints, interruption, replay and old records');
  }
  putTraveler(w.sites[SEAL].p);
  assert.equal(waypoint,SEAL);
  const prior=snapshot(),mask=chapters[i].lit;
  for(const ch of prior.chapters)delete ch.seal;
  assert(!validProfile(prior).chapters[i].seal,'pre-collection save imports');
  interact();assert(has(sealBits(),i));assert.equal(mask,chapters[i].lit);
  tick(.2);interact();
  assert.equal(mask,chapters[i].lit,'re-reading a souvenir never lights an extra lamp');
  assert(validProfile(snapshot()).chapters[i].seal);
  routeTo(-1);assert.equal(aim,-1);

  for(const e of w.paths.filter(e=>e.style===9)){
    for(const reverse of [false,true]){
      const a=w.sites[reverse?e.b:e.a],b=w.sites[reverse?e.a:e.b];
      putTraveler(a.p,atan2(b.p[0]-a.p[0],a.p[2]-b.p[2]));
      keys.add('w');
      let stopped=false;
      for(let j=0;j<1040&&length3(hero.p,b.p)>1;j++){
        tick(.01);
        if(!stopped&&hero.climb>.999){
          keys.clear();const phase=hero.phase,p=hero.p;
          for(let k=0;k<70;k++)tick(.01);
          assert.equal(phase,hero.phase);assert.equal(p,hero.p);
          assert(hero.climb>.99);assert(groundAt(w,...hero.p));
          assert(abs(angle(hero.a-PI))<.08);
          keys.add('w');stopped=true;
        }
      }
      assert(stopped&&length3(hero.p,b.p)<=1,'manual ladder: '+a.name);
      keys.clear();
    }
  }
  const f=w.flight;
  assert.ok(f.length>38&&f.arc.length===f.line.length);
  for(const from of [f.from,f.to]){
    const to=otherStop(f,from),a=w.sites[from].p,b=w.sites[to].p;
    putTraveler(a);assert.equal(boarding(),from);
    board(from);assert.equal(ride.to,to);
    let previous=hero.p,restored=false,peak=0;
    keys.add('d');
    for(let j=0;ride&&j<4200;j++){
      tick(.01);
      const speed=length3(previous,hero.p)*100;peak=max(peak,speed);
      assert(speed<12.5,'airborne discontinuity: '+speed);previous=hero.p;
      if(!ride)break;
      assert.equal(waypoint,-1);assert(!autoWalk);
      if(!restored&&ride.time>f.duration*.43){
        const snapshot1=validProfile(snapshot());
        const pose=hero.p.slice(),time=ride.time;
        assert.equal(snapshot1.chapters[i].flight[0],from);
        survey(true);for(let j=0;j<95;j++)tick(.01);
        assert.equal(time,ride.time);
        survey(false);
        restore(snapshot1);enter(i);assert.equal(ride.time,time);
        assert(length3(hero.p,pose)<.001,'airborne save drift');
        const tampered=snapshot();
        tampered.chapters[i].flight[1]=1e12;
        assert.throws(()=>validProfile(tampered));
        viewpoint();assert.equal(view.distance,0);
        look(.67,.35);const bearing=view.yaw;
        tick(.01);assert.equal(view.yaw,bearing);
        viewpoint();assert(view.distance>1);
        previous=hero.p;restored=true;
      }
    }
    assert(restored&&peak>1.5&&ride===null);
    assert.deepEqual(hero.p,b);
    assert(groundAt(w,...hero.p));assert.equal(boarding(),to);
    board(to);for(let t=0;t<300;t++)tick(.01);
    disembark(true);assert.deepEqual(hero.p,b);
  }
  console.log(f.name,'outbound and return, map pause, continuity, load and cancel');
  exerciseRoutes(i,w,chapters[i]);
  console.log(names[i],w.sites.length,'sites',w.paths.length,'trails',w.maxLit,'lights');
}
assert.equal(sealBits(),15);
for(let i=0;i<worlds.length;i++){
  const outside=chapters[i],before=JSON.stringify([outside.seen,outside.lit,outside.walked,outside.position]);
  enter(i,true,true);
  const w=terrain,ch=travelLog();
  assert(w.inside&&w.maxLit===3&&atDoor());
  for(const [id] of w.sites.entries())assert.equal(footfall(w,{site:true,id}),['snow','board','stone','board'][i]);
  for(const [id,road] of w.paths.entries()){
    const wooden=road.style===1||road.style===2||i===1||i===3;
    assert.equal(footfall(w,{id}),wooden?'board':i===2?'stone':'snow');
  }
  assert.equal(doorName(),'返回'+names[i]);
  validateWalk(i,w,ch);
  for(const [id,s] of w.sites.entries()){
    putTraveler(s.p);assert.equal(zone,id);assert(groundAt(w,...s.p));
    if(s.action){
      assert.equal(waypoint,id);interact();assert(has(ch.lit,id));
      const a=w.markers[id],legacy=blend(a,s.p,.754/flat(a,s.p));
      assert(!groundAt(w,...legacy),'expanded instrument footprint');
      const old=snapshot();
      old.chapters[i].inner.position=[...legacy,.535,.19,6];
      const q=validProfile(old).chapters[i].inner.position;
      assert(groundAt(w,...q.slice(0,3),.075)&&flat(q,legacy)<.24&&q[5]===6,'restore next to the new rim');
      old.chapters[i].inner.position=[...a,.54,.2,5];
      assert.throws(()=>validProfile(old),'cannot restore inside the instrument');
    }
  }
  assert.equal(bitCount(ch.lit),3);
  const d=snapshot();
  assert(validProfile(d).inside);assert.deepEqual(validProfile(d).chapters[i].inner.walked,ch.walked);
  const p=w.sites[0].p.slice();p[1]+=46;
  d.chapters[i].inner.position=[...p,0,0,5];
  assert.throws(()=>validProfile(d),'reject a hovering position in an interior');
  delete d.chapters[i].inner;delete d.inside;
  const old=validProfile(d);
  assert(!old.inside);assert.equal(old.chapters[i].inner.seen,1);
  exerciseRoutes(i,w,ch);
  assert.equal(JSON.stringify([outside.seen,outside.lit,outside.walked,outside.position]),before);
  console.log(w.name,w.sites.length,'sites',w.paths.length,'trails',w.maxLit,'interactions');
}
for(let i=0;i<worlds.length;i++){
  const outer=JSON.stringify(chapters[i].walked);
  enter(i,true,'field');
  const w=terrain,ch=travelLog();
  assert(w.open&&atDoor()&&w.maxLit===3);
  assert.equal(ch,chapters[i].field);
  validateWalk(i,w,ch);
  let count=0,free=0;
  for(let j=71;j<w.nav.size;j+=stress?487:5857){
    if(!w.nav.mask[j])continue;
    const a=cellPoint(w,j),pin=fieldPin(w,a[0],a[2]);
    assert(pin&&bookmark(w,pin.key));
    assert.equal(walkCell(w,a[0],a[2]),j);
    if(groundAt(w,...a).item.field)free++;
    putTraveler(a);
    // Exercise a real return leg. At the destination the game correctly
    // clears the pin without writing an active route into the save.
    let target=w.subjects[count%3].id;
    if(flat(a,w.sites[target].p)<8)target=w.subjects[(count+1)%3].id;
    const path=fieldRoute(w,a,w.sites[target].p);
    assert(path&&path.line.every(p=>!!groundAt(w,...p,.07)),'route has solid footing');
    startWalk(target);
    for(let k=0;autoWalk&&k<5000;k++){advanceAlongTrail(.012,8.6);explore()}
    assert(length3(hero.p,w.sites[target].p)<3.05,'offroad approach from '+a+' to '+target+' stopped at '+hero.p);
    trailMark=pin;startWalk(MARK);
    const v=validProfile(snapshot());
    assert(v.open&&v.chapters[i].field.aim===MARK,'open pin save from '+a+' player '+hero.p+' to '+target+' / '+aim);
    for(let k=0;autoWalk&&k<5800;k++){advanceAlongTrail(.012,8.6);explore()}
    assert(length3(hero.p,a)<.39,'return to free pin from '+target+' to '+a+' stopped at '+hero.p);
    count++;
  }
  assert(free>0);
  putTraveler(w.sites[0].p);
  trailMark=fieldPin(w,hero.p[0],hero.p[2]);startWalk(MARK);
  assert.equal(aim,-1,'an already reached pin clears immediately');
  assert.equal(validProfile(snapshot()).chapters[i].field.aim,-1);
  assert.equal(fieldPin(w,500,0),null);
  assert.equal(bookmark(w,[-1,0,-500]),null);
  console.log(w.name,count,'open-field round trips,',free,'outside marked trails');
  exerciseRoutes(i,w,ch);
  assert.equal(JSON.stringify(chapters[i].walked),outer);
  if(i===2){
    let goal=shuttleMotion(0,900,130);
    assert.equal(goal,.25);
    assert.equal(shuttleMotion(goal,1100,130),goal,'a second rightward pass is ignored');
    for(const direction of [-1,1,-1])goal=shuttleMotion(goal,direction*174,130);
    assert.equal(goal,1);
    assert.equal(deskPose({closing:true,opacity:0,value:.65},2,false),0);
    assert.equal(deskPose({closing:true,opacity:0,value:.61},3,false),1);
  }
  assert.equal(w.shelter.id,w.sites.length-1,'workshop follows the original sites');
  {
    const h=w.shelter;
    assert.equal(letters[i].title,w.sites[h.id].name);
    assert.equal(h.circular,i===1||i===3);
    for(const sign of [-1,1]){
      const x=sign*.867*h.rx,z=.873*h.rz;
      const edge=shelterEdge(h,h.center[0]+h.x*x+h.z*z,h.center[2]-h.z*x+h.x*z);
      assert.equal(edge>0,h.circular,'wall distance at corner');
    }
    putTraveler(w.sites[h.id].p);
    assert(atWorkshop()&&waypoint===h.id&&footfall(w,groundAt(w,...hero.p).item)==='board');
    const old=snapshot();
    delete old.fieldRevision;
    const earlier=old.chapters[i].field;
    earlier.walked=Object.fromEntries(w.prior.keys.map(key=>[key,(1<<Number(key.split('-')[3]))-1]));
    const v=validProfile(old).chapters[i].field;
    for(const e of w.paths)if(e.a!==h.id&&e.b!==h.id)assert.equal(v.walked[e.hike.key],e.hike.all);
    const past={fieldSize:w.fieldSize,heights:w.heights.slice()};
    for(const [vtx,alt] of w.prior.heights)past.heights[vtx]=alt;
    let cell=0,moved=0,graded=0,worst=0;
    for(const run of w.prior.clear){
      if(run<0){cell-=run;continue}
      for(let n=0;n<run;n++,cell++){
        const [x,y,z]=cellPoint(w,cell),alt=fieldHeight(past,x,z);
        if(w.nav.mask[cell]&&Math.abs(alt-y)<=.075)continue;
        const q=oldFieldPoint(w,x,z,alt);
        assert(q&&offPathPoint(w,q[0],q[2])&&Number.isFinite(q[1]));
        if(w.nav.mask[cell]){graded++;continue}
        moved++;worst=Math.max(worst,flat([x,y,z],q));
        if(moved===1||moved%211===0){
          earlier.position=[x,alt,z,0,.18,5.7];
          earlier.aim=MARK;earlier.pin=[-1,x,z];
          const output=validProfile(old).chapters[i].field;
          assert.equal(length3(q,output.position),0);
          assert.equal(output.aim,MARK);
          assert.equal(flat(q,bookmark(w,output.pin).p),0);
          assert.throws(()=>validProfile({...old,fieldRevision:2}));
          assert.equal(oldFieldPoint(w,x,z,alt+7),null);
        }
      }
    }
    assert.equal(cell,w.nav.size);
    console.log('Legacy coordinates checked',moved,'blocked,',graded,'graded, longest move',worst.toFixed(2),'m');
  }
}
assert.equal(failed,0,'all trails walkable in both directions');
// Include idle to run, half-turns, climbing, pauses and time discontinuities.
// Ribbon coordinates are local. A paused frame must reproduce exactly.
for(let i=0;i<4;i++){
  const w=worlds[i].field;prepareWilds(w);
  const cloth=new Float32Array(clothStart+4*clothKnots);
  const walker={p:w.shelter.center.slice(),a:0,climb:0,stride:0};
  let t=0;
  for(let j=0;j<1400;j++){
    const step=j%29===0?.14:1/(j%2?60:93);
    walker.stride=Math.sin(j*.012)*.5+.5;
    walker.a+=step*(j%203<80?3.8:-5.5);
    if(j===307)walker.a+=Math.PI;
    walker.climb=Number(j%223<79);
    walker.p[0]+=step*walker.stride;
    t+=j===741?2.24:step;
    trailCloth(cloth,walker,w,t,i,j>1073,j>978);
    const snapshot=cloth.slice();
    trailCloth(cloth,walker,w,t,i,j>1073,j>978);
    assert.deepEqual(cloth,snapshot,'frozen cloth');
    for(let k=0;k<clothKnots;k++){
      const addr=clothStart+k*4;
      assert(cloth[addr+1]>.052&&cloth[addr+1]<2.41,'hem height');
      assert(Number.isFinite(cloth[addr+3]));
      if(k%(clothSegments+1)===0)continue;
      const seg=Math.hypot(...[addr,addr+1,addr+2].map(q=>cloth[q]-cloth[q-4]));
      const length=k>clothSegments?1.063:1.494;
      assert(Math.abs(length-seg*clothSegments)<.00001,'constant fabric length');
    }
  }
}
console.log('5600 scarf poses: invariant length, freeze, turns and resumption');
for(let i=0;i<4;i++){
  for(let t=0;t<700;t+=.5){
    const v=frontTarget(0,t,i);
    assert(v>=0&&v<=1);
    assert.equal(frontTarget(1,t,i),1);
    assert.equal(frontTarget(2,t,i),0);
  }
}
const weatherSave=snapshot();
weatherSave.chapters.forEach((ch,i)=>ch.weather=[0,1,2,7][i]);
assert.equal(validProfile(weatherSave).chapters.map(ch=>ch.weather).join(','),'0,1,2,0');
console.log('Weather modes bounded on two cycles, unknown choice defaults to automatic');
let mateFrames=0,searches=0,escortRoutes=0;
function stepMate(dt){
  const m=view.mate,from=m.p.slice();
  tick(dt);
  assert.ok(m.p.every(Number.isFinite)&&[m.look,m.alt,m.a,m.phase].every(Number.isFinite));
  assert.ok(offPathPoint(terrain,m.p[0],m.p[2]),'guide must stay in the navigation mask');
  assert.ok(clearFieldLine(terrain,from,m.p),'no skipped cells at diagonals');
  assert.ok(Math.abs(m.p[1]-fieldHeight(terrain,m.p[0],m.p[2]))<.0001);
  mateFrames++;
}
for(let i=0;i<4;i++){
  const w=worlds[i].field;
  for(const pin of [false,true]){
    chapters[i].field=freshTrail();enter(i,true,'field');
    const m=view.mate;
    mateCommand();assert.equal(m.mode,'trace');
    const dst=w.sites[1].p;
    if(pin)assert(followMark(fieldPin(w,dst[0],dst[2])));
    else routeTo(1);
    mateCommand();assert.equal(m.mode,'pin');
    assert(!travelLog().seeking&&flat(m.goal,dst)<.01);
    toggleTrail();mateCommand();assert.equal(m.mode,'trace');
    assert(travelLog().seeking&&aim<0);
  }
  for(const fps of [24,37,60,119]){
    chapters[i].field=freshTrail();enter(i,true,'field');
    const ch=travelLog(),m=view.mate;
    const dt=1/fps;
    mateCommand();
    for(let n=0;n<fps*4;n++)stepMate(dt);
    assert(m.wait,'a stationary traveler should meet a waiting guide');
    assert(flat(m.p,hero.p)>4&&flat(m.p,hero.p)<9.4);
    const place=m.p.slice();view.survey=true;
    stepMate(dt);assert.deepEqual(m.p,place);
    view.survey=false;assistMate();assert(m.cruise);
    for(let n=0;n<fps*.67;n++)stepMate(dt);
    keys.add('d');stepMate(dt);keys.clear();
    assert(!autoWalk&&!m.cruise&&m.mode==='trace'&&aim===-1,'manual handover');
    assistMate();
    for(let n=0;n<fps*82&&ch.found<3;n++)stepMate(dt);
    assert.equal(ch.found,3,'missing trace in '+w.name+' at '+fps);
    assert.equal(ch.lit,0);
    assert(!autoWalk&&aim<0&&!m.mode&&!ch.seeking&&!m.cruise);
    assert.equal(validProfile(snapshot(),true).chapters[i].field.found,3);
    searches++;
  }
  if(stress)for(let j=1;j<w.sites.length;j++){
    enter(i,true,'field');
    const goal=w.sites[j].p;
    const pin=fieldPin(w,goal[0],goal[2]);
    assert(pin&&followMark(pin));
    mateCommand();
    assert.equal(view.mate.mode,'pin');
    startWalk(MARK);
    for(let k=0;k<3900&&autoWalk;k++)stepMate(1/47);
    assert(flat(hero.p,goal)<.047,'missed pin '+w.name+' '+j);
    assert.equal(view.mate.mode,'');
    escortRoutes++;
  }
}
console.log(mateFrames+' guide steps, '+searches+' complete outings with map pause and manual handover, '+escortRoutes+' pin escorts');

`,{assert,worlds,materials,ridges,console,fieldOnly:process.argv.includes("--fields"),stress:process.argv.includes("--all")||process.argv.includes("--fields"),message(){},document:{},innerWidth:1440,innerHeight:840});

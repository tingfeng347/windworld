// The trail network is a layer of hints on these maps. Ground height is
// interpolated on the exact exported triangle, including off the trails.
function chapterMap(i,area){
  const w=worlds[i];
  return area==='field'?w.field:area?w.inner:w;
}
function areaOf(w=terrain){return w.open?'field':!!w.inside}
function prepareWilds(w){
  if(w.nav)return;
  const half=w.fieldSize,n=4*half,size=n*n;
  const mask=new Uint8Array(size),moves=new Uint8Array(size);
  let offset=0;
  for(const v of w.clear){
    const next=offset+abs(v);
    if(v>0)mask.fill(1,offset,next);
    offset=next;
  }
  if(offset!==size||w.heights.length!==(half*2+1)**2)throw Error('地形数据不完整');
  w.heights=Int16Array.from(w.heights);
  // The cardinal directions come first. A diagonal cannot squeeze through
  // a pair of blocked cells, even at a single shared corner.
  const delta=[-n,1,n,-1,-n+1,n+1,n-1,-n-1];
  for(let i=0;i<size;i++)if(mask[i]){
    let bits=0;
    for(let k=0;k<4;k++)if(mask[i+delta[k]]){
      bits|=1<<k;
      if(mask[i+delta[(k+1)%4]]&&mask[i+delta[k+4]])bits|=16<<k;
    }
    moves[i]=bits;
  }
  w.nav={n,half,size,mask,moves,delta,origin:-1,queue:new Int32Array(size),parent:new Int32Array(size)};
  w.subjects.forEach(s=>w.sites[s.id].subject=s);
  if(w.shelter){
    const s=w.shelter;
    s.x=cos(s.yaw);s.z=sin(s.yaw);
  }
}
function fieldHeight(w,x,z){
  const h=w.fieldSize,n=2*h+1,i=floor(x),j=floor(z);
  const k=i+h+(j+h)*n,H=w.heights;
  const u=x-i,v=z-j,a=H[k],b=H[k+1],c=H[k+n+1],d=H[k+n];
  return (u>v?a+u*(b-a)+v*(c-b):a+v*(d-a)+u*(c-d))/128;
}
function walkCell(w,x,z){
  const {n,half}=w.nav;
  if(abs(x)>=half||abs(z)>=half)return -1;
  return floor((x+half)*2)+n*floor((z+half)*2);
}
function cellPoint(w,i){
  const {n,half}=w.nav,x=(i%n)*.5+.25-half,z=floor(i/n)*.5+.25-half;
  return [x,fieldHeight(w,x,z),z];
}
function offPathPoint(w,x,z){
  if(!Number.isFinite(x)||!Number.isFinite(z)||!w.nav.mask[walkCell(w,x,z)])return null;
  return [x,fieldHeight(w,x,z),z];
}
function fieldFoot(w,x,y,z,tolerance,items){
  if(!w.nav.mask[walkCell(w,x,z)])return null;
  const h=fieldHeight(w,x,z);
  if(abs(h-y)>tolerance)return null;
  let selected=w.loam,ratio=0,best=Infinity;
  for(const e of items||[]){
    const a=e.a,b=e.b,dx=x-a[0],dz=z-a[2];
    const sx=b[0]-a[0],sz=b[2]-a[2];
    const t=e.site?0:clamp((dx*sx+dz*sz)/(sx*sx+sz*sz),0,1);
    const d=(dx-t*sx)**2+(dz-t*sz)**2;
    if(d>e.r*e.r)continue;
    const score=e.site?-1:d;
    if(score<best){selected=e;best=score;ratio=t}
  }
  return {item:selected,u:ratio,y:h};
}
// Supercover line test. It includes both orthogonal cells when a step
// crosses their shared corner. Used for both walking and route smoothing.
function clearFieldLine(w,a,b){
  const {n,mask}=w.nav;
  let i=walkCell(w,a[0],a[2]);
  const target=walkCell(w,b[0],b[2]);
  if(!mask[i]||!mask[target])return false;
  const x=2*a[0],z=2*a[2],dx=2*b[0]-x,dz=2*b[2]-z;
  const sx=dx<0?-1:1,sz=dz<0?-n:n;
  const stepX=dx?1/abs(dx):Infinity,stepZ=dz?1/abs(dz):Infinity;
  let tx=dx?(floor(x)+(dx>0?1:0)-x)/dx:Infinity;
  let tz=dz?(floor(z)+(dz>0?1:0)-z)/dz:Infinity;
  for(let guard=0;i!==target&&guard<2*n;guard++){
    // Boundaries exactly at the endpoint belong to floor(), not the cell
    // just past the endpoint in the direction of motion.
    if(i%n===target%n)tx=Infinity;
    if(floor(i/n)===floor(target/n))tz=Infinity;
    if(abs(tx-tz)<1e-8){
      if(!mask[i+sx]||!mask[i+sz])return false;
      i+=sx+sz;tx+=stepX;tz+=stepZ;
    }else if(tx<tz){i+=sx;tx+=stepX}
    else{i+=sz;tz+=stepZ}
    if(!mask[i])return false;
  }
  return i===target;
}
// Flood only when the start cell changes. All photo locations and waypoints
// then share one route tree. String pulling removes the grid staircase.
function fieldTree(w,pos){
  const nav=w.nav,{mask,moves,queue,parent,delta}=nav;
  const origin=walkCell(w,pos[0],pos[2]);
  if(!mask[origin])return false;
  if(nav.origin===origin)return true;
  nav.origin=origin;parent.fill(-1);parent[origin]=origin;queue[0]=origin;
  let count=1;
  for(let j=0;j<count;j++){
    const p=queue[j],bits=moves[p];
    for(let k=0;k<8;k++){
      if((bits&(1<<k))===0)continue;
      const q=p+delta[k];
      if(parent[q]>=0)continue;
      parent[q]=p;queue[count++]=q;
    }
  }
  return true;
}
function fieldRoute(w,pos,goal){
  if(!fieldTree(w,pos))return null;
  const {origin,parent}=w.nav;
  let i=walkCell(w,goal[0],goal[2]);
  if(i<0||parent[i]<0)return null;
  const raw=[goal];
  while(i!==origin){raw.push(cellPoint(w,i));i=parent[i]}
  raw.push(cellPoint(w,i),pos);raw.reverse();
  const line=[pos];
  for(let j=0;j<raw.length-1;){
    let k=raw.length-1;
    while(k>j+1&&!clearFieldLine(w,raw[j],raw[k]))k--;
    const a=raw[j],b=raw[k],count=max(1,Math.ceil(flat(a,b)/1.58));
    for(let m=1;m<=count;m++){
      const p=blend(a,b,m/count);
      if(flat(line.at(-1),p)<1e-6)continue;
      p[1]=fieldHeight(w,p[0],p[2]);line.push(p);
    }
    j=k;
  }
  return {line,cost:trailDistance(line,pos)};
}
function fieldPaths(w,pos,id){
  const costs=w.sites.map(()=>Infinity),chains=w.sites.map(()=>[]);
  for(const [i,s] of w.sites.entries()){
    if(id>=0&&id!==i)continue;
    const route=fieldRoute(w,pos,s.p);
    if(route){costs[i]=route.cost;chains[i]=route.line}
  }
  return {costs,chains};
}
function fieldPin(w,x,z){
  const p=offPathPoint(w,x,z);
  if(!p)return null;
  let near=w.sites[0];
  for(const s of w.sites)if(flat(s.p,p)<flat(near.p,p))near=s;
  return {field:true,key:[-1,x,z],p,name:'野外路标',note:near.name+'附近'};
}
function pickField(x,y,cam){
  const u=(x/innerWidth*2-1)/cam[7],v=(1-y/innerHeight*2)/cam[11];
  const ray=[0,1,2].map(i=>cam[12+i]+cam[4+i]*u+cam[8+i]*v);
  // Clip the ray to the height field before marching. This remains accurate
  // at very shallow viewing angles and on the tall screen of a phone.
  let lo=.1,hi=3500;
  for(const k of [0,2]){
    const r=terrain.fieldSize-.001;
    if(abs(ray[k])<1e-7){if(abs(cam[k])>=r)return;continue}
    const a=(-r-cam[k])/ray[k],b=(r-cam[k])/ray[k];
    lo=max(lo,min(a,b));hi=min(hi,max(a,b));
  }
  const at=(k,t)=>cam[k]+t*ray[k];
  const above=t=>at(1,t)-fieldHeight(terrain,at(0,t),at(2,t));
  let prev=lo;
  for(let t=lo;t<hi;t+=.36){
    if(above(t)<=0){
      for(let j=0;j<12;j++){
        const mid=(t+prev)/2;
        if(above(mid)>0)prev=mid;else t=mid;
      }
      const mark=fieldPin(terrain,at(0,t),at(2,t));
      return mark?{id:MARK,mark}:null;
    }
    prev=t;
  }
}

// Signed distance to the wall plane. Positive values are outdoors.
function shelterEdge(s,x,z){
  const dx=x-s.center[0],dz=z-s.center[2];
  const lx=s.x*dx-s.z*dz,lz=s.z*dx+s.x*dz;
  if(s.circular)return (hypot(lx/s.rx,lz/s.rz)-1)*min(s.rx,s.rz);
  return max(abs(lx)-s.rx,abs(lz)-s.rz);
}
function landInField(id){
  const s=terrain.sites[id];
  hero.p=s.p.slice();
  const inside=id===terrain.shelter?.id;
  const center=inside?terrain.shelter.look:s.subject?.p||terrain.subjects.reduce((a,b)=>flat(a.p,hero.p)<flat(b.p,hero.p)?a:b).p;
  const gap=flat(center,hero.p);
  const yaw=atan2(center[0]-s.p[0],s.p[2]-center[2]);
  const pitch=clamp(atan2(s.p[1]+2.78-center[1],gap),-.47,.34);
  const facing=id===0?terrain.arrival:inside?[yaw,[.086,.086,-.069,-.102][region],[3.84,3.84,3.58,2.918][region]]:[yaw,pitch,6.98];
  hero.a=PI-facing[0];view.yaw=facing[0];
  if(inside)[view.yaw,hero.a]=welcomeAngle(hero.p,0);
  arrive(s.name,inside?.124:facing[1],facing[2],0);
}
function workMotes(at,scale){
  const s=terrain.shelter;
  if(!s||length3(s.center,scout?.p||hero.p)>36)return;
  const t=clock;
  if(region===0){
    const [x,,z]=s.vent;
    for(let i=0;i<32;i++){
      const phase=t*(.438+.113*sin(i))+.4271*i,f=phase-floor(phase);
      const dx=.584*sin(i*3.439)+.06*sin(7*t+i+f*3),dz=.754+.32*cos(i*.896);
      at(x+s.x*dx+s.z*dz,s.center[1]+.725+f*1.263,z-s.z*dx+s.x*dz,
        i%3?materials.Sunlight:materials.Light,scale*.56*sin(f*PI));
    }
  }else if(region===3){
    const [x,y,z]=s.vent;
    const step=desk?.value||0;
    const f=desk?.finished!=null?1-ease(.1,1.35,clock-desk.finished):1;
    const amount=step>.016?f*desk.flow:0;
    for(let i=0;i<77&&amount>.03;i++){
      const k=t*2.052+i*.763,l=k-floor(k);
      const drift=.101*l+.029*cos(i*2.71);
      at(x-.511*drift+.028*sin(i),y+.087-.351*l*l,z+.884*drift+.025*cos(4*i),
        i%2?materials.Flax:materials.Pearl,scale*.517*amount);
    }
  }else if(region===1){
    for(const [dx,dz] of [[.271,.092],[.523,-.387],[-.147,-.682]]){
      const warmth=dx===.271?(desk?ease(.23,.89,desk.value):Number(!!travelLog().letter)):1;
      if(warmth===0)continue;
      for(let i=0;i<28;i++){
        const u=i/28+t*.422,f=u-floor(u),a=i%2?0:PI;
        const drift=.053*sin(7*f-t*1.92+a)+f*.09;
        const x=dx+drift,z=dz+.035*cos(7*f+a);
        at(s.bench[0]+s.x*x+s.z*z,s.bench[1]+.167+f*.546,s.bench[2]-s.z*x+s.x*z,
          materials.Pearl,scale*warmth*(.156+.31*sin(f*PI))*(1-f));
      }
    }
  }
}
function fieldMotes(at,scale){
  workMotes(at,scale);
  const t=clock;
  for(const s of terrain.subjects){
    const p=terrain.sites[s.id].p;
    if(length3(p,scout?.p||hero.p)>59)continue;
    const found=has(travelLog().lit,s.id);
    for(let i=0;i<14;i++){
      const a=t*.41+i*2.399;
      const r=1.62+.068*sin(t*2+i);
      at(p[0]+sin(a)*r,p[1]+.34+sin(t+i*.45)*.119,p[2]+cos(a)*r,
         found?materials.Glow:materials.Light,scale*(found?.36:.69));
    }
  }
  if(region===0){
    const cap=terrain.shelter?.vent;
    const roof=cap?[cap[0],cap[2],cap[1]-fieldHeight(terrain,cap[0],cap[2])]:[-22,14,8.1];
    for(const [x,z,h] of [roof,[-28,20,5.3],[44,40,6.2],[-44,-7,5.1]]){
      for(let j=0;j<29;j++){
        const k=t*.142+j*.06841,f=k-floor(k);
        at(x+f*(2.1+.68*sin(t+j)),fieldHeight(terrain,x,z)+h+f*6,z+.73*f*cos(j+t*.28),
           materials.Cloud,scale*.49*(1-f));
      }
    }
  }
}

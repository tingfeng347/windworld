// Portable profiles also accept the original, local-only six-coordinate save.
// Never run a bookmark's coordinates or bit fields straight from JSON.
const schema='WindWorld/wayfarer/2';
const defaults={sensitivity:1,invert:false,still:false,volume:.85};
const options={...defaults};
let storageOK=true;
// Contact sheets are portable. The local journal uses two alternating
// keys, so a failed write cannot replace the previous successful exposure.
// Movement autosaves only serialize the small trail record.
const printPrefix='data:image/webp;base64,',printJPEG='data:image/jpeg;base64,',printLimit=94720;
function boundedJPEG(raw){
  const byte=i=>raw.charCodeAt(i),word=i=>byte(i)*256+byte(i+1);
  if(word(0)!==0xffd8||word(raw.length-2)!==0xffd9)return false;
  // Accept a single 8-bit baseline/progressive RGB canvas image with a
  // bounded frame. APP/ICC chunks have explicit lengths, never follow URLs.
  let frame=false;
  for(let i=2;i<raw.length-2;){
    if(byte(i++)!==255)return false;
    while(byte(i)===255)i++;
    const marker=byte(i++),size=word(i);
    if(!Number.isFinite(size)||size<2||i+size>raw.length-2)return false;
    if(marker===0xc0||marker===0xc2){
      const h=word(i+3),w=word(i+5);
      if(frame||size!==17||byte(i+2)!==8||byte(i+7)!==3||!h||!w||w>720||h>720)return false;
      frame=true;
    }else if(marker===0xda)return frame&&size>=8&&i+size<raw.length-2;
    else if(!([0xdb,0xc4,0xdd,0xfe].includes(marker)||marker>=0xe0&&marker<=0xef))return false;
    i+=size;
  }
  return false;
}
let prints=worlds.map(()=>({})),sheetKey=null,sheetDirty=false;
function checkPrint(entry){
  const src=entry?.src;
  if(typeof src!=='string'||src.length>printLimit||src.length<80||!(src.startsWith(printPrefix)||src.startsWith(printJPEG)))return false;
  if(typeof entry.real!=='boolean'||typeof entry.night!=='boolean')return false;
  const data=src.slice((src.startsWith(printJPEG)?printJPEG:printPrefix).length);
  if(data.length%4||!/^[a-zA-Z0-9+/]+={0,2}$/.test(data))return false;
  // Only bounded image data from canvas, never external URLs or markup.
  try{
    const raw=atob(data);
    if(src.startsWith(printJPEG))return boundedJPEG(raw);
    const word=i=>raw.charCodeAt(i)+raw.charCodeAt(i+1)*256;
    const size=i=>word(i)+word(i+2)*65536;
    const w=word(26),h=word(28);
    return raw.slice(0,4)==='RIFF'&&raw.slice(8,16)==='WEBPVP8 '&&size(4)+8===raw.length&&
      size(16)+20+(size(16)&1)===raw.length&&raw.charCodeAt(23)===157&&word(24)===10753&&
      w>0&&h>0&&w<=720&&h<=720;
  }catch{return false}
}
function saveLocal(data){
  const old=sheetKey;
  let next=old,wrote=false;
  const slot=i=>storeKey+'.photos.'+i;
  if(sheetDirty){
    next=prints.some(p=>Object.keys(p).length)?(old===1?0:1):null;
    if(next!==null){
      localStorage.setItem(slot(next),JSON.stringify(prints));
      wrote=true;
    }
  }
  try{
    localStorage.setItem(storeKey,JSON.stringify({...data,sheet:next,photos:undefined}));
  }catch(e){
    if(wrote)localStorage.removeItem(slot(next));
    throw e;
  }
  sheetKey=next;sheetDirty=false;
  if(old!==null&&old!==next)localStorage.removeItem(slot(old));
}
function remember(){
  if(!terrain||busy)return;
  const chapter=travelLog();
  const ground=ride?terrain.sites[ride.from].p:hero.p;
  chapter.position=[...ground,angle(view.yaw),view.pitch,view.distance];
  chapter.flight=ride?[ride.from,max(0,ride.time),ride.steer]:null;
  chapter.facing=angle(hero.a);chapter.rise=view.rise||0;chapter.aim=trailMark?.scent?-1:aim;
  chapter.pin=chapter.aim===MARK?trailMark.key:null;
  if(chapter.course&&!currentTour())releaseTour();
  lastSave=clock;
}
function snapshot(){
  remember();
  const record=(ch,w)=>({...ch,course:courseCopy(ch.course),walked:{...ch.walked},age:w.sites.map((_,k)=>
    has(ch.lit,k)?Math.max(0,clock-(w.firstLight?.[k]??-120)):null)});
  const area=typeof festival!=='undefined'&&festival?festival.area:areaOf();
  return {schema,fieldRevision:2,region,photos:prints.map(page=>({...page})),inside:area===true,open:area==='field',quality,realistic,fidelity,options:{...options},
    chapters:chapters.map((ch,i)=>({...record(ch,worlds[i]),silk:copySilk(ch.silk),rings:ch.rings.slice(),inner:record(ch.inner,worlds[i].inner),
      field:worlds[i].field?record(ch.field,worlds[i].field):undefined}))};
}
function save(){
  if(!terrain||busy||typeof foyer!=='undefined'&&foyer.shown)return;
  const data=snapshot();
  try{
    saveLocal(data);storageOK=true;
  }catch{storageOK=false}
}
// The earlier chamber lamps had a smaller footprint. Preserve a save
// between the old rim and the new one by stepping out along the same radius.
// Positions in holes, solid scenery or on another floor remain invalid.
function savedFooting(w,p){
  const q=p.slice(0,3);
  if(groundAt(w,...q,.075))return q;
  if(!w.inside)return null;
  for(const [i,s] of w.sites.entries()){
    if(!s.action)continue;
    const a=w.markers[i],d=flat(q,a);
    if(d<.705||d>.934||abs(q[1]-a[1])>.075)continue;
    const edge=blend(a,q,.956/d);
    if(groundAt(w,...edge,.075))return edge;
  }
  return null;
}
// A new wall may occupy a former resting spot or pin. Check it against
// the exact old mask and triangle before moving it to the nearest safe cell.
// Never move points outside the historical field or accept arbitrary Y.
function oldFieldPoint(w,x,z,y=null){
  if(!Number.isFinite(x)||!Number.isFinite(z)||!w.prior)return null;
  const id=walkCell(w,x,z);
  if(id<0)return null;
  let sum=0;
  for(const v of w.prior.clear){
    sum+=abs(v);
    if(id<sum){if(v<0)return null;break}
  }
  if(y!==null){
    if(!w.prior.profile){
      const heights=w.heights.slice();
      for(const [i,h] of w.prior.heights)heights[i]=h;
      w.prior.profile={heights,fieldSize:w.fieldSize};
    }
    if(abs(fieldHeight(w.prior.profile,x,z)-y)>.075)return null;
  }
  const direct=offPathPoint(w,x,z);
  if(direct)return direct;
  // This slow path only runs once on an affected bookmark. All marked
  // cells belong to the component we flood-filled from the real entrance.
  let best=Infinity,result=null;
  const n=w.nav.n,half=w.fieldSize;
  for(let j=0;j<n;j++){
    const dz=(j*.5+.25-half-z)**2;
    if(dz>=best)continue;
    for(let i=0;i<n;i++)if(w.nav.mask[j*n+i]){
      const d=dz+(i*.5+.25-half-x)**2;
      if(d<best){best=d;result=j*n+i}
    }
  }
  return result==null?null:cellPoint(w,result);
}
function validProfile(raw,strict=true){
  const bad=()=>{throw Error('文件不是有效的《行灯记》存档')};
  if(!raw||typeof raw!=='object'||!Array.isArray(raw.chapters)||raw.chapters.length!==worlds.length)bad();
  if(strict&&raw.schema!==schema)bad();
  if(!Number.isInteger(raw.region)||!worlds[raw.region])bad();
  if(raw.open&&(!worlds[raw.region].field||raw.inside))bad();
  const snapshot={region:raw.region,open:raw.open===true,inside:raw.inside===true,quality:[.78,1,1.32].includes(raw.quality)?raw.quality:1,
    realistic:raw.realistic!==false,fidelity:[0,1,2].includes(raw.fidelity)?raw.fidelity:1,options:{...defaults}};
  const o=raw.options;
  if(o&&typeof o==='object'){
    if(Number.isFinite(o.sensitivity))snapshot.options.sensitivity=clamp(o.sensitivity,.4,2);
    if(Number.isFinite(o.volume))snapshot.options.volume=clamp(o.volume,0,1);
    snapshot.options.invert=o.invert===true;
    snapshot.options.still=o.still===true;
  }
  // A portal has its own physical ground, markers, timestamp array and
  // road identities. Never validate an indoor pose against the parent map.
  function checked(w,ch){
    const legacy=w.open&&w.prior&&raw.fieldRevision==null;
    prepare(w);
    if(!ch||!Number.isInteger(ch.lit)||!Number.isInteger(ch.seen))bad();
    const possible=w.sites.reduce((m,s,k)=>s.action?m|(1<<k):m,0);
    const mask=(1<<w.sites.length)-1;
    if(strict&&((ch.lit&possible)!==ch.lit||(ch.seen&mask)!==ch.seen))bad();
    const lit=ch.lit&possible;
    const saved={lit,walked:readFootpaths(w,ch.walked,strict,legacy),seen:(ch.seen&mask)|lit|1,position:null,
      age:w.sites.map((s,k)=>has(lit,k)?(Number.isFinite(ch.age?.[k])?clamp(ch.age[k],0,1e7):120):null),
      aim:Number.isInteger(ch.aim)&&w.sites[ch.aim]?ch.aim:-1,
      facing:Number.isFinite(ch.facing)?angle(ch.facing):null,
      rise:Number.isFinite(ch.rise)?clamp(ch.rise,0,5):0};
    if(ch.aim===MARK){
      let mark=bookmark(w,ch.pin);
      if(!mark&&legacy&&Array.isArray(ch.pin)&&ch.pin.length===3&&ch.pin[0]===-1){
        const p=oldFieldPoint(w,ch.pin[1],ch.pin[2]);
        if(p)mark=fieldPin(w,p[0],p[2]);
      }
      if(mark){saved.aim=MARK;saved.pin=mark.key}
      else if(strict)bad();
    }
    const p=ch.position;
    if(p!=null){
      const real=Array.isArray(p)&&p.length===6&&p.every(Number.isFinite)
        &&abs(p[0])<121&&abs(p[2])<121&&abs(p[1])<100;
      const point=real&&(savedFooting(w,p)||(legacy&&oldFieldPoint(w,p[0],p[2],p[1])));
      if(point){
        saved.position=[...point,angle(p[3]),clamp(p[4],-.99,1.39),clamp(p[5],0,30)];
      }else if(strict)throw Error('存档中的落脚点不在路面上');
    }
    if(ch.flight!=null){
      const f=w.flight,v=ch.flight;
      if(f&&saved.position&&Array.isArray(v)&&v.length===3&&otherStop(f,v[0])>=0&&
          Number.isFinite(v[1])&&v[1]>=0&&v[1]<f.duration&&typeof v[2]==='boolean'&&
          length3(saved.position,w.sites[v[0]].p)<.001){
        saved.flight=v.slice();saved.aim=-1;saved.pin=null;
      }else if(strict)bad();
    }
    if(w.open){
      saved.twilight=ch.twilight===true;
      saved.letter=ch.letter===true;
      saved.delivered=saved.letter&&ch.delivered===true;
      saved.found=Number.isInteger(ch.found)&&ch.found>=0&&ch.found<=3?ch.found:0;
      saved.seeking=ch.seeking===true&&saved.found<3&&saved.aim<0;
    }
    saved.course=savedCourse(w,saved,ch.course,strict);
    return saved;
  }
  snapshot.chapters=worlds.map((w,i)=>{
    const ch=raw.chapters[i],out=checked(w,ch);
    out.weather=[1,2].includes(ch.weather)?ch.weather:0;
    if(strict&&ch.unfolded!=null&&typeof ch.unfolded!=='boolean')bad();
    out.silk=validSilk(ch.silk,strict);
    out.unfolded=ch.unfolded===true;
    if(out.unfolded&&w.court)out.seen|=1<<w.court.site;
    out.seal=ch.seal===true;
    if(out.seal)out.seen|=1<<SEAL;
    out.rings=readRings(ch.rings,i,strict);
    out.revealed=ch.revealed===true||out.rings.every(n=>n===0);
    out.alternate=out.revealed&&ch.alternate===true;
    out.inner=checked(w.inner,ch.inner??freshTrail());
    out.field=w.field?checked(w.field,ch.field??freshTrail()):{...freshTrail(),age:[]};
    return out;
  });
  snapshot.photos=worlds.map((w,i)=>{
    const ch=snapshot.chapters[i].field,page={};
    for(const {id} of w.field.subjects){
      const saved=raw.photos?.[i]?.[id];
      if(has(ch.lit,id)&&checkPrint(saved)){
        page[id]={src:saved.src,real:saved.real,night:saved.night};
      }else if(strict&&(saved!=null||has(ch.lit,id))){
        throw Error('相簿中的照片无法读取，请换一份存档');
      }else{
        ch.lit&=~(1<<id);ch.age[id]=null;
      }
    }
    return page;
  });
  return snapshot;
}
let resumeArea=false;
function restore(data){
  resumeArea=areaOf(data);
  prints=data.photos;sheetDirty=true;
  realistic=data.realistic;quality=data.quality;fidelity=data.fidelity;
  Object.assign(options,data.options);
  for(let i=0;i<chapters.length;i++){
    const {age,inner,field,...s}=data.chapters[i];
    const {age:indoorAges,...room}=inner;
    const {age:openAges,...plain}=field;
    chapters[i]={...s,inner:room,field:plain};
    const start=t=>t==null?null:clock-t;
    worlds[i].firstLight=age.map(start);
    worlds[i].inner.firstLight=indoorAges.map(start);
    if(worlds[i].field)worlds[i].field.firstLight=openAges.map(start);
  }
}
// A title screen never writes a slot. Read the entire journal and only then
// decide whether this adventure can be resumed or an empty slot can be used.
function readSlot(key){
  let text;
  try{text=localStorage.getItem(key)}catch{storageOK=false;return null}
  if(text==null)return null;
  try{
    const raw=JSON.parse(text),sheet=[0,1].includes(raw.sheet)?raw.sheet:null;
    if(sheet!==null){
      raw.photos=JSON.parse(localStorage.getItem(key+'.photos.'+sheet));
      if(!Array.isArray(raw.photos))throw Error('遗失相簿');
    }
    const data=validProfile(raw,false);
    if(raw.chapters.some((ch,i)=>ch.field?.lit&&ch.field.lit!==data.chapters[i].field.lit))
      throw Error('相簿不完整');
    return {data,sheet};
  }catch{return {damaged:true,text}}
}
function downloadBlob(blob,name){
  const url=URL.createObjectURL(blob),link=document.createElement('a');
  link.href=url;link.download=name;document.body.append(link);
  link.click();link.remove();setTimeout(()=>URL.revokeObjectURL(url),60000);
}
function exportProgress(){
  const data=snapshot(),date=new Date().toISOString().slice(0,10);
  downloadBlob(new Blob([JSON.stringify(data)],{type:'application/json'}),'行灯记-'+date+'.json');
}
function chooseProgress(status,confirm){
  const pick=document.createElement('input');
  pick.type='file';pick.accept='.json,application/json';
  pick.onchange=async()=>{
    const file=pick.files?.[0];if(!file)return;
    try{
      if(file.size>1536*1024)throw Error('存档文件过大，请选择从游戏导出的 JSON 文件');
      const data=validProfile(JSON.parse(await file.text()));
      const count=data.chapters.reduce((n,c)=>n+bitCount(c.lit),0);
      if(status.isConnected)confirm(data,(chapterMap(data.region,areaOf(data)).name||names[data.region])+'　·　'+count+' 则手记　·　'+data.photos.reduce((n,p)=>n+Object.keys(p).length,0)+' 张照片');
    }catch(e){status.textContent=e instanceof SyntaxError?'无法读取文件，请选择 JSON 存档':e.message}
  };
  pick.click();
}
async function useProfile(data){
  // Keep one reversible local copy before applying an explicitly confirmed import.
  const old=snapshot();
  try{localStorage.setItem(storeKey+'.backup',JSON.stringify(old))}catch{}
  closePanel();restore(data);resize();
  await change(data.region,false,true,areaOf(data));
  message('游记已载入',3);
}
function backupProfile(){
  try{
    return validProfile(JSON.parse(localStorage.getItem(storeKey+'.backup')));
  }catch{return null}
}

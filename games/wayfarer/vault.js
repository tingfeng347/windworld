// A local interior and its host use separate world coordinates, camera
// bookmarks and trail records. Changing floors only clips the 3-D atlas.
const levelNames=['全层','下层','中层','上层'];
function layerAt(p){
  if(!terrain.inside)return 0;
  return p[1]<terrain.cuts[0]?1:p[1]<terrain.cuts[1]?2:3;
}
function onLayer(p){
  return !view.survey||!view.layer||view.layer===layerAt(p);
}
function selectLayer(n){
  if(!view.survey||!terrain.inside)return;
  // A slice changes visibility only. Keep the projection fixed so a
  // staircase stays under the cursor as neighboring floors disappear.
  view.layer=n;
  // A second floor key can arrive before the next frame. Retire the
  // cached layout along with the buttons hidden synchronously below.
  atlasInk.layout=null;
  // Retire hidden buttons synchronously, even if the GPU is still presenting
  // the previous floor. drawMap then lays out the newly revealed names.
  for(const [id,s] of terrain.sites.entries())if(!onLayer(s.p))labels[id].hidden=true;
  labels[MARK].hidden=true;
  if(picked>=0&&!onLayer((previewMark||terrain.sites[picked]).p))deselect();
  for(const [i,b] of Array.from($('#levels').children).entries()){
    b.setAttribute('aria-pressed',String(i===n));
    b.classList.toggle('here',i===layerAt(hero.p));
    b.title=levelNames[i]+(i===layerAt(hero.p)?' · 你在这里':'')+'　I 切层';
  }
}
// A walk, a journal jump and a visit to the central object all share the
// same traveler. Only the focal point and the inspection camera move.
const relics=[
  {name:'六瓣雪晶',focus:[0,15.1,0],orbit:[-.19,.09,21.8]},
  {name:'翻页之书',focus:[0,11.21,-4],orbit:[-.32,.294,12.2]},
  {name:'金砂漏刻',focus:[0,15.85,-3],orbit:[-.282,.112,15.77]},
  {name:'双桅风船',focus:[1.15,19.18,-2.83],orbit:[-.116,.103,26.031]}
];
function relicFocus(){
  const p=relics[region].focus.slice();
  if(region===3&&bitCount(travelLog().lit)===terrain.maxLit)p[1]+=1.95;
  return p;
}
function seeRelic(){
  const {name,orbit}=relics[region], [yaw,pitch,home]=orbit;
  survey(false);keys.clear();restPad();autoWalk=false;view.clearance=1;
  view.watch={relic:true,name,yaw,pitch,range:home,home,touring:!options.still,started:clock};
  const n=bitCount(travelLog().lit);
  message(name,3.4,n===terrain.maxLit?terrain.finish:terrain.hint);
}
function relicOrbit(camera){
  if(!camera.touring||options.still)return;
  const [yaw,pitch]=relics[region].orbit;
  const dt=clock-camera.started;
  camera.yaw=yaw+.364*sin(dt*.124);
  camera.pitch=pitch+.124*sin(dt*.219);
}
function initVault(){
  $('#leaveVault').onclick=()=>throughDoor();
  $('#guideMate').onclick=()=>command('c');
  $('#seeMate').onclick=()=>command('y');
  $('#viewRelic').onclick=()=>command('q');
  for(const [n,text] of levelNames.entries()){
    const b=button($('#levels'),text,()=>selectLayer(n));
    b.title=text+'　I 切层';
  }
}
async function throughDoor(id=terrain.portal){
  if(busy||ride||photo||instrument||book)return;
  const next=id==='field'?terrain.open?false:'field':areaOf()?false:id===terrain.fieldGate?'field':true;
  await change(region,false,false,next);
}
function portalChoice(){
  if(areaOf()||ride)return;
  if(!view.survey)survey(true);
  centerAtlas();picked=-1;mapChoice(terrain.portal);
}
function vaultAngle(i){
  if(!i)return [0,roomAngles[region],7.34,.387];
  const [x,y,z]=terrain.sites[i].p;
  if(terrain.sites[i].action){
    const [mx,,mz]=terrain.markers[i];
    // Offset the reward to the right of the backpack. Staying on the inner
    // side of the instrument also keeps the face of its dial in view.
    return [angle(atan2(mx-x,z-mz)-.986),.062,4.98,.436];
  }
  if(region===3){
    // At the two end-on berths a straight look at the keel only shows
    // a sliver of canvas. Frame the nearest machine and the open doors.
    const berths={4:[1.81,.24,8,.23],5:[-.92,.008,5,.215],9:[-1.29,-.016,6,.369],
                  13:[.52,.159,7,.22],17:[-.53,.206,7,.17]};
    if(berths[i])return berths[i];
  }
  const subject=[[0,13.1,0],[0,10,-4],[0,15.85,-3],[1.15,y>12?20.8:16,-2.83]][region];
  const tilt=clamp(atan2(y+2.61-subject[1],max(17,flat([x,y,z],subject))),-.177,.41);
  return [atan2(subject[0]-x,z-subject[2]),tilt,6.52,.424];
}
function vaultUniforms(){
  const count=bitCount(bits[32]);
  let seconds=-1;
  if(count===terrain.maxLit){
    seconds=Infinity;
    for(const id of terrain.sites.keys())if(has(bits[32],id))seconds=min(seconds,uniforms[63+4*id]);
  }
  let stage=0;
  const focus=relicFocus();
  uniforms.set(focus,52); // Shared focal point for the character lighting pass.
  for(const [id,site] of terrain.sites.entries())if(site.action){
    const age=uniforms[63+4*id];
    const p=findPoint(id,age,focus);
    uniforms.set([...p,id],204+4*stage++);
  }
  const sliced=view.survey&&view.blend>.68&&view.layer;
  const [lo,hi]=terrain.cuts;
  const edges=[-220,lo,hi,220];
  uniforms.set([1,count,seconds,sliced?1:0,sliced?edges[sliced-1]-.46:-220,
                sliced?edges[sliced]+.47:220,0,0],196);
}
function vaultMotes(at,scale){
  const energy=uniforms[197],time=uniforms[198];
  const where=[[0,13.1,0],[0,10,-4],[0,15.85,-3],[1.15,16,-2.83]][region];
  const hue=[materials.Ice,materials.Spore,materials.Sunlight,materials.Bloom][region];
  for(let i=0;i<48+energy*28;i++){
    const h=(i*.7137+.156*clock)%1,a=2.4*i+clock*.39;
    const r=3.4+1.27*sin(h*PI)+.36*sin(i*7);
    at(where[0]+r*cos(a),where[1]+h*9-4.71,where[2]+r*sin(a),hue,
      scale*sin(h*PI)*(.26+.147*energy));
  }
  if(region===2&&time>0){
    // The charge runs from the narrow waist to the top of the lower cone.
    for(let i=0;i<114;i++){
      const f=(time*1.06+i*.38722)%1,a=i*7.94+.89*time;
      const size=.047+f*f*.074;
      at(size*cos(a),15.856-2.41*f*f,-3+size*sin(a),materials.QuickSand,scale*min(1,2*time)*.473);
    }
    for(let i=0;i<63;i++){
      const f=(time*1.326+i*.4127)%1,a=i*2.4;
      at(f*f*cos(a),13.58+.141*sin(PI*f)-f*f*.42,-3+f*f*sin(a),materials.Sunlight,scale*.74*(1-f));
    }
  }
  if(time>0&&time<5){
    for(let i=0;i<183;i++){
      const f=clamp((time-(i%7)*.153)/3.48,0,1),a=2.399*i+.813*f;
      const r=3+f*(8+i%16);
      at(where[0]+r*cos(a),where[1]+sin(f*PI)*(2+i%13)-f*8,
         where[2]+r*sin(a),i%4?hue:materials.Light,scale*sin(f*PI)*.93);
    }
  }
}
// The small model and its wake share the same continuous trajectory. Its
// pre-activation bob is evaluated at the time of collection to avoid a pop.
function findPoint(id,age,focus){
  const root=terrain.markers[id],t=max(0,age);
  const f=ease(.39,3.4,t),rise=sin(PI*f);
  const p=blend(root,focus,f);
  p[1]+=(2.96+.124*sin((clock-t)*2.27+id)+1.32*ease(0,.59,t))*(1-f)+rise*4.7;
  p[0]+=rise*2.66*sin(id+.57+t);
  p[2]+=rise*2.66*cos(id+.57+t);
  return p;
}
function findMotes(at,scale){
  const hue=[materials.Ice,materials.Spore,materials.Sunlight,materials.Bloom][region];
  const focus=relicFocus();
  for(let k=0;k<3;k++){
    const start=204+4*k,id=uniforms[start+3],age=uniforms[63+id*4];
    const [x,y,z]=terrain.markers[id];
    if(age<0){
      const height=uniforms[start+1];
      for(let i=0;i<21;i++){
        const a=i*2.4+.78*clock,d=.36+.178*sin(.93*i+clock);
        at(x+d*cos(a),height+.516*sin(a*2.1),z+d*sin(a),hue,scale*(.53+.26*cos(a*3)));
      }
    }else if(age<4.32){
      // A bright, tapering trail marks the way back to the central piece.
      for(let i=0;i<73;i++){
        const f=i/73,life=age-f*.91;
        if(life<0||life>3.4)continue;
        const p=findPoint(id,life,focus);
        const a=i*2.4+age*5,d=.124+f*.273;
        at(p[0]+d*cos(a),p[1]+d*sin(a*1.67),p[2]+d*sin(a),i%3?hue:materials.Light,scale*(1-f)*.884);
      }
    }
    if(age>=0&&length3(terrain.markers[id],scout?.p||hero.p)<56){
      const burst=activeNote===id?pulse:0;
      for(let i=0;i<15+44*burst;i++){
        const a=2.4*i+clock,f=(.349*clock+i*.0371)%1;
        const r=.44+.216*cos(5*a)+min(1,burst*1.59)*f*.81;
        at(x+r*cos(a),y+.81+f*(1.623+2.88*burst),z+r*sin(a),
           i%4?hue:materials.Glow,scale*sin(PI*f)*(.53+.36*burst));
      }
    }
  }
}

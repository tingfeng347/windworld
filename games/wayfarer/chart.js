// A suspended map with its own camera. Opening the chart must never move
// the traveller, change the active save, advance a ride or visit a site.
let skyChart=null,chartGPU=null,chartStream=null;
const chartLayers=[false,true,'field'];
function skyLayout(){
  const tall=innerHeight>innerWidth*1.115;
  // Bias the height of the two shelves on a portrait screen. Increasing
  // depth alone would enlarge the front row and leave no room to orbit it.
  const portrait=clamp((innerHeight/innerWidth-.903)*.817,0,1);
  return {tall,angle:mix(.464,.721,portrait),dx:mix(123,107,portrait),
    dz:mix(134,153,portrait),lift:mix(9,134,portrait)};
}
function chartRecords(){
  const slot=foyer.slots[foyer.slot];
  return foyer.shown?(slot?.data?.chapters||worlds.map(()=>null)):chapters;
}
function chartOrigin(i,s=skyLayout()){
  return [i%2?s.dx:-s.dx,-[17,10,11,10][i]+(i>1?-s.lift:s.lift),i>1?s.dz:-s.dz];
}
function projectChart(c,p){
  const [x,y,z]=p.map((q,i)=>q-c.pivot[i]);
  const dx=x*c.cs+z*c.sn,depth=z*c.cs-x*c.sn;
  const dy=y*c.ct-depth*c.st,eye=y*c.st+depth*c.ct;
  const q=c.scale*1840/(1840-eye);
  return [c.cx+q*dx,c.cy-q*dy,q,eye];
}
function chartCamera(s){
  const l=skyLayout(),{focus,zoom,yaw,pitch}=s;
  const w=innerWidth,h=innerHeight;
  const pad=clamp(h*.076,39,77);
  const usable=max(100,h-2*pad);
  const wide=w>h*1.135;
  const cx=w*.5,cy=h*.5;
  // The camera and DOM markers share this projection. For a small phone
  // lift the selected island above the three departure controls.
  const size=min(w/(l.tall?465:481),usable/(l.tall?394:309));
  const near=min(w*(wide?.728:.977)/216,(usable-(wide?0:min(151,h*.168)))/193);
  const k=mix(size,max(size,near),focus)*zoom;
  const target=chartOrigin(s.last,l);
  const pivot=target.map((v,i)=>(v+(i===1?[18,14,13,12][s.last]:0))*focus);
  return {pivot,cs:cos(yaw),sn:sin(yaw),ct:cos(pitch),st:sin(pitch),
    cx:cx-(wide?w*.105:0)*focus+s.pan[0],
    cy:cy+h*.013+(wide?clamp((504-h)*.056,0,12):0)*(1-focus)-(wide?0:min(57,h*.092))*focus+s.pan[1],scale:k};
}
// The overview is also a picker. Sample each triangle in the original
// little world, including high peaks, treetops and the narrow bridges. A
// 4-unit cell stores four presence bits, 256 KiB for all islands combined.
// The compass and crane are decorative and leave the space between selectable.
function chartRelief(bytes,split){
  const grid=new Uint8Array(64**3);
  const positions=new Uint16Array(bytes,4,(split-4)/2),faces=new Uint32Array(bytes,split);
  for(let j=0;j<faces.length;j+=3){
    const a=faces[j]*6,b=faces[j+1]*6,d=faces[j+2]*6;
    const tag=positions[a+5]>>8;if(tag>=240)continue;
    const bit=1<<(tag%4);
    const x=positions[a],y=positions[a+1],z=positions[a+2];
    const u=positions[b]-x,v=positions[b+1]-y,w=positions[b+2]-z;
    const r=positions[d]-x,s=positions[d+1]-y,t=positions[d+2]-z;
    const steps=1+(max(abs(u),abs(v),abs(w),abs(r),abs(s),abs(t))>>8);
    for(let row=0;row<=steps;row++){
      const h=row/steps;
      for(let col=0;col<=steps-row;col++){
        const k=col/steps;
        const ix=((x+h*u+k*r)>>9)-32,iy=((y+h*v+k*s)>>9)-32,iz=((z+h*w+k*t)>>9)-32;
        if((ix|iy|iz)>>>6)continue;
        grid[ix+64*iy+4096*iz]|=bit;
      }
    }
  }
  return grid;
}
function chartIsland(c,x,y){
  if(!chartGPU?.land)return -1;
  const px=(x-c.cx)/c.scale,py=(c.cy-y)/c.scale;
  // Invert the very same perspective and two rotations used by chartVertex.
  const a=c.cs*px+c.sn*c.st*py,b=c.ct*py,d=c.sn*px-c.cs*c.st*py;
  const u=-c.sn*c.ct-a/1840,v=c.st-b/1840,w=c.cs*c.ct-d/1840;
  const layout=skyLayout(),grid=chartGPU.land;
  let nearest=-Infinity,pick=-1;
  for(let i=0;i<4;i++){
    const origin=chartOrigin(i,layout);
    const dx=a+c.pivot[0]-origin[0],dy=b+c.pivot[1]-origin[1],dz=d+c.pivot[2]-origin[2];
    // Only the segment through the island's bounding sphere can intersect.
    const mid=-(u*dx+v*dy+w*dz)/(u*u+v*v+w*w);
    for(let depth=mid+173;depth>max(mid-173,nearest);depth-=2){
      const ix=(dx+depth*u+128)>>2,iy=(dy+depth*v+128)>>2,iz=(dz+depth*w+128)>>2;
      if((ix|iy|iz)>>>6)continue;
      if(grid[ix+64*iy+4096*iz]&(1<<i)){nearest=depth;pick=i;break}
    }
  }
  return pick;
}
function chartInWorld(i,p){
  const offset=chartOrigin(i);
  return p.map((v,k)=>v+offset[k]);
}
function angleDelta(target,now){
  return Math.atan2(sin(target-now),cos(target-now));
}
function chartOrbit(dt,now){
  const s=skyChart;if(!s)return;
  const step=options.still||s.fingers.size?1:1-exp(-9.88*dt);
  const settle=(a,b)=>abs(a-b)<.00075?b:mix(a,b,step);
  const focus=s.index<0?0:1;
  const pending=focus!==s.focus||s.yaw!==s.target||s.pitch!==s.tilt||
    s.zoom!==s.lens||s.pan.some((v,i)=>v!==s.shift[i]);
  if(pending){
    s.focus=settle(s.focus,focus);s.zoom=settle(s.zoom,s.lens);
    s.yaw=settle(s.yaw,s.target);s.pitch=settle(s.pitch,s.tilt);
    s.pan=s.pan.map((v,i)=>settle(v,s.shift[i]));
  }
  if(!options.still)s.time+=dt;
  if(!options.still&&now-s.drawn>=1000/30-.5||pending)refreshScene=true;
}
function buildChart(){
  if(chartStream)return;
  const bound=gpu;
  const promise=geometryBytes(chartData);
  chartStream=promise;
  promise.then(bytes=>{
    if(!skyChart||dead||bound!==gpu)return;
    const split=4+new Uint32Array(bytes,0,1)[0]*12;
    chartGPU={owner:bound,land:chartRelief(bytes,split),params:gpu.buffer('UNIFORM',uniforms.byteLength),
      verts:vertexUpload(new Uint8Array(bytes,4,split-4)),faces:upload(new Uint8Array(bytes,split),'INDEX'),
      n:(bytes.byteLength-split)/4,data:new Float32Array(uniforms.length)};
    refreshScene=true;
  }).catch(e=>{
    if(bound!==gpu||dead)return;
    closeChart();
    if(foyer.shown)setFrontStatus('星图暂时打不开，请重新进入。');
    else message('星图暂时打不开',2.7);
    console.error(e);
  }).finally(()=>{if(chartStream===promise)chartStream=null;refreshScene=true});
}
function drawChart(){
  const s=skyChart;
  if(!s)return;
  if(!chartGPU||chartGPU.owner!==gpu){buildChart();return}
  if($('#skyChart').classList.contains('waiting')){
    $('#skyChart').classList.remove('waiting');
    $('#chartTransit').hidden=true;
  }
  const {params,verts,faces,n,data}=chartGPU;
  const c=chartCamera(s);s.camera=c;s.drawn=performance.now();
  const w=canvas.width,h=canvas.height;
  data.set([s.yaw,s.pitch,c.scale,s.time,
    2*c.cx/innerWidth-1,1-2*c.cy/innerHeight,2*c.scale/innerWidth,2*c.scale/innerHeight,
    ...c.pivot,s.focus,s.last,s.site,0,0,
    cols,rows,w/cols,h/rows,
    0,0,0,0,0,0,0,0,
    0,1,0,0]);
  new Uint32Array(data.buffer).set(s.records.map(ch=>ch?.lit||0),32);
  data.set([w,h,realMix,0,innerWidth,innerHeight,0,0],40);
  for(let i=0;i<4;i++){
    const dim=s.last!==i?1-.79*s.focus:1;
    data.set([...chartOrigin(i),dim],60+4*i);
  }
  // Windmill axes are anchored in the same three villages as in chart.hpp.
  [4,11,24].forEach((site,k)=>{
    const [x,y,z]=worlds[3].sites[site].p,d=[1.53,1.05,.899][k];
    data.set([x,y+13*d,z+5.31*d,.83-.134*k],76+4*k);
  });
  params.write(data);
  const mesh=[[0,params],[1,verts],[6],[11,null,tex(shadow)]];
  gpu.begin();
  if(s.cast!==gpu){
    gpu.pass(null,tex(shadow),false,1,false);
    gpu.draw([0,'chartShadow',null,1,false,false,n,1,0],faces,[[1,verts]]);
    gpu.end();s.cast=gpu;model.cast=false;
  }
  if(realMix>0){
    gpu.pass(tex(hdr),tex(linearDepth),false,1,false);
    gpu.draw([0,'chartVertex','chartSurface',1,false,false,n,1,0],faces,mesh);
    gpu.end();
    for(const [i,target] of glow.entries()){
      gpu.pass(tex(target),null,false,0,false);
      gpu.draw([0,'screen',i?'broaden':'luminous',0,false,false,3,1,0],null,
        [[2,null,tex(i?glow[i-1]:hdr)],[4]]);
      gpu.end();
    }
  }
  if(realMix<1){
    gpu.pass(tex(sceneColor),tex(depth),false,1,false);
    gpu.draw([0,'chartVertex','chartGlyphs',1,false,false,n,1,0],faces,mesh);gpu.end();
    gpu.pass(tex(cellColor),null,false,0,false);
    gpu.draw([0,'screen','resolveCells',0,false,false,3,1,0],null,
      [[0,params],[2,null,tex(sceneColor)],[12,null,tex(depth)]]);
    gpu.end();
  }
  gpu.pass(true,null,false,0,true);
  gpu.draw([0,'screen','chartFrame',0,false,false,3,1,0],null,[[0,params],
    [2,null,tex(hdr||sceneColor)],[3,null,tex(atlas)],[4],[12,null,tex(linearDepth||depth)],
    [13,null,tex(glow[0]||cellColor)],[14,null,tex(glow[2]||cellColor)],[18,null,tex(cellColor)]]);
  gpu.end();deliverFrame();
  if(captureQueued&&realMix===Number(realistic))captureFrame();
  chartLabels(s);
}
function chartReset(){
  const s=skyChart;if(!s)return;
  s.target=s.yaw+angleDelta(0,s.yaw);
  s.tilt=s.index<0?skyLayout().angle:.568;s.lens=1;s.shift=[0,0];
  s.site=-1;$('#chartWindow').style.cursor='grab';chartPanel();refreshScene=true;
}
// Keep the last real frame behind the lamp while the next mesh opens.
// The indicator only fades in when loading takes long enough to see it.
function chartTransit(text){
  const node=$('#chartTransit');
  label(node.querySelector('span'),text);
  node.hidden=false;
}
function openChart(){
  if(skyChart||busy||dead||foyer.pending||view?.planner||!foyer.shown&&book)return;
  if(foyer.shown&&foyer.slots[foyer.slot]?.damaged){frontPage('record');return}
  const pitch=skyLayout().angle,active=foyer.shown?foyer.slots[foyer.slot]?.data?.region??0:region;
  skyChart={fromTitle:foyer.shown,ui:$('#ui').hidden,previous:book,paused,
    records:chartRecords(),index:-1,last:active,cursor:active,site:-1,layer:0,focus:0,
    yaw:0,target:0,pitch,tilt:pitch,zoom:1,lens:1,shift:[0,0],pan:[0,0],time:0,
    fingers:new Map(),drawn:0,quiet:false,camera:null};
  keys.clear();restPad();drag=null;fingers.clear();document.exitPointerLock?.();
  book='chart';paused=true;
  $('#ui').hidden=true;$('#foyer').hidden=true;
  $('#skyChart').hidden=false;$('#skyChart').className='waiting';chartTransit('四境星图');
  $('#chartLabels').replaceChildren();
  for(const [i,name] of names.entries()){
    const b=button($('#chartLabels'),'',()=>chooseCoast(i));
    b.dataset.district=i;
    make('strong',b,'',name);
    const n=bitCount(skyChart.records[i]?.lit||0);
    make('small',b,'',n+' / '+worlds[i].maxLit+' 盏');
  }
  chartPanel();$('#chartWindow').focus({preventScroll:true});soundscape.update(true);refreshScene=true;
  if(chartGPU?.owner!==gpu)buildChart();
}
function closeChart(leaving=false){
  const s=skyChart;if(!s)return;
  keys.clear();restPad();s.fingers.clear();
  $('#skyChart').hidden=true;$('#chartLabels').replaceChildren();
  $('#chartTransit').hidden=true;
  $('#foyer').hidden=leaving||!s.fromTitle;$('#ui').hidden=leaving||s.ui;
  paused=s.paused;book=s.previous;skyChart=null;
  if(leaving)return;
  if(s.fromTitle){
    const b=$('#freeRoam');if(b)markFront(b,true);
  }else canvas.focus({preventScroll:true});
  soundscape.update(true);refreshScene=true;previous=performance.now();
}
function chooseCoast(i){
  const s=skyChart;
  if(!s||busy||i< -1||i>3)return;
  s.index=i;s.layer=0;s.site=-1;
  if(i>=0){s.cursor=i;s.last=i}
  chartReset();$('#chartWindow').focus({preventScroll:true});
}
async function departChart(layer=null,map=false){
  const s=skyChart;
  if(!s||busy)return;
  if(s.index<0){chooseCoast(s.cursor);return}
  const index=s.index,tier=layer??s.layer,area=chartLayers[tier];
  const site=tier===0?s.site:-1;
  const destination=chapterMap(index,area);
  closeChart(true);
  chartTransit(site>=0?destination.sites[site].name:destination.name||names[index]);
  try{
    if(s.fromTitle)await startSlot(foyer.slot,{i:index,area,site});
    else if(terrain!==destination)await change(index,false,false,area);
  }finally{
    $('#chartTransit').hidden=true;
    $('#foyer').hidden=!foyer.shown;$('#ui').hidden=foyer.shown;
    if(!foyer.shown&&!dead)canvas.focus({preventScroll:true});
    soundscape.update(true);refreshScene=true;previous=performance.now();
  }
  if(dead||busy||foyer.shown||terrain!==destination)return;
  if(site>=0&&!s.fromTitle)visit(site);
  if(map&& !view.survey){survey(true);centerAtlas()}
  else if(!map&&view.survey)survey(false);
  if(site<0&&!map)message(terrain.name||names[index],2.8);
  reveal();refreshScene=true;
}

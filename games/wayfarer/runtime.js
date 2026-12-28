const errBox=$('#error');
const uniforms=new Float32Array(mateStart+24+8+4+8+4),bits=new Uint32Array(uniforms.buffer);
const sprites=new Float32Array(4*4800);
let nightLines,skyCount,meter;
let gpu,device,params,clip,points,atlas,model,sceneColor,cellColor,depth,shadow,cols,rows,previous=0,pending=0,dead=false;
let mist,mirror,mirrorDepth,mirrorParams,tracks,actorDepth,hdr,linearDepth,glow=[],relief,screenW,screenH,realMix=1;
function upload(data,type='STORAGE'){
  const buf=gpu.buffer(type,data.byteLength);buf.write(data);return buf;
}
async function change(i,map=false,replacing=false,inner=false){
  if(dead||(busy&&terrain)||!worlds[i])return;
  const w=chapterMap(i,inner);
  if(!w)return;
  if(!replacing&&terrain===w){if(map)command('r');return}
  if(scout)foldScout();
  $('#lastPrint').hidden=true;
  if(terrain&&!replacing)save();
  keys.clear();restPad();drag=null;fingers.clear();busy=true;document.exitPointerLock?.();
  try{
    if(w!==terrain||!model||reconnecting){
      if(!reconnecting&&returnModel?.world===w&&returnModel.owner===gpu){
        const ready=returnModel;returnModel=null;
        activateWorld(ready);
      }else{
        clearReturnModel();
        const bytes=await worldBytes(w);
        if(reconnecting)await reconnecting;
        if(dead)return;
        installWorld(w,bytes);
      }
    }
    enter(i,false,inner);setupMap();reveal();
    if(map){survey(true);view.zoom=view.range;view.rot=view.azimuth;view.focus=view.pan.slice();view.tilt=view.elevation;view.blend=1}
    if(areaOf(w))message(w.name,4.8,bitCount(travelLog().lit)===w.maxLit?w.finish:w.hint);
    else message(subheads[region],3.8);
    previous=performance.now();save();
  }catch(e){fail(e)}
}
let refreshScene=true,targetDevice=null,visibleMap=null,veil;
// Hold the real scene briefly through a dissolve, then release its targets
// in ASCII. The chart and lantern use the character buffers as valid spare
// bindings when their film branch is disabled.
let retireAt=0;
function releaseFilm(){
  retireAt=0;
  for(const surface of [mist,veil,mirror,mirrorDepth,hdr,linearDepth,visibleMap,...glow])
    surface?.texture.destroy();
  mist=veil=mirror=mirrorDepth=hdr=linearDepth=visibleMap=null;glow=[];
}
// Changing character density should not throw away the HDR buffers.
// A new device, even at an identical size, always needs its own targets.
function fits(old,width,height){
  return targetDevice===gpu&&old?.texture.width===width&&old.texture.height===height;
}
function fitTarget(old,width,height,type){
  if(fits(old,width,height))return old;
  old?.texture.destroy();
  return gpu.texture(width,height,1,1,type);
}
function fitFilm(){
  const subsample=fidelity===2?2:4;
  const record=roomForCache();
  // Free the largest optional attachment before resizing the required ones.
  if(visibleMap&&(!record||!fits(visibleMap,screenW,screenH))){
    visibleMap.texture.destroy();visibleMap=null;
  }
  mist=fitTarget(mist,screenW/4,screenH/4,1);
  veil=fitTarget(veil,screenW/2,screenH/2,1);
  mirror=fitTarget(mirror,screenW/subsample,screenH/subsample,1);
  mirrorDepth=fitTarget(mirrorDepth,screenW/subsample,screenH/subsample,2);
  hdr=fitTarget(hdr,screenW,screenH,1);linearDepth=fitTarget(linearDepth,screenW,screenH,2);
  glow=[4,8,16].map((n,i)=>fitTarget(glow[i],screenW/n,screenH/n,1));
  // Reserve the optional surface map after the mandatory film targets.
  if(record&&!visibleMap)visibleMap=gpu.texture(screenW,screenH,1,1,6,linearDepth);
}
function resize(){
  clearPrint();
  if(view?.survey&&view.fullAtlas&&!photo)centerAtlas();
  if(book==='journal'||book==='journey')requestAnimationFrame(()=>
    revealStop(document.querySelector('.notes .chosen,.lamp-paths .chosen')));
  refreshScene=true;
  const scale=min(2,max(1.75,window.devicePixelRatio||1),min(3240,gpu.maxSize||3240)/max(innerWidth,innerHeight,1));
  const ratio=min([.8,1.12,1.65][fidelity],min([1260,1856,2688][fidelity],gpu.maxSize||2688)/max(innerWidth,innerHeight,1));
  screenW=max(16,Math.round(innerWidth*ratio/16)*16);
  screenH=max(16,Math.round(innerHeight*ratio/16)*16);
  if(!realMix&&hdr)releaseFilm();
  const width=max(1,Math.round(innerWidth*scale)),height=max(1,Math.round(innerHeight*scale));
  if(canvas.width!==width)canvas.width=width;
  if(canvas.height!==height)canvas.height=height;
  cols=Math.round(clamp(innerWidth/5.28,155,370)*quality);
  rows=clamp(Math.round(cols*canvas.height/canvas.width*.667),45,330);
  cellColor=fitTarget(cellColor,cols,rows,1);
  sceneColor=fitTarget(sceneColor,cols*2,rows*2,1);depth=fitTarget(depth,cols*2,rows*2,2);
  if(realMix>0)fitFilm();
  targetDevice=gpu;
  frameCrop();
}
// Keep clear texels between adjacent ink boxes. Precompute the
// diagonal stroke samples and area averages once, not on every output pixel.
// The smaller footprints use the unfiltered contours at the original size.
function glyphSheet(){
  const c=document.createElement('canvas'),w=c.width=16*24,h=c.height=8*32;
  const ctx=c.getContext('2d');ctx.font='bold 22px Menlo,Consolas,monospace';ctx.textAlign='center';ctx.fillStyle='white';
  for(let i=32;i<127;i++)ctx.fillText(String.fromCharCode(i),(i%16)*24+12,(i>>4)*32+23);
  const raw=ctx.getImageData(0,0,w,h).data;
  const ink=new Uint8Array(w*h*4),density=new Uint8ClampedArray(w*h);
  for(let j=1;j<h-1;j++)for(let i=1;i<w-1;i++){
    const p=j*w+i,k=p*4;
    const a=k-w*4,b=k+w*4;
    const corners=raw[a-1]+raw[b-1]+raw[a+7]+raw[b+7];
    ink[k]=raw[k+3];ink[k+1]=(corners+2)>>2;
    density[p]=ink[k]*1.19+corners*.286;
  }
  // A separable area filter with half-weight end points. Blank space
  // around the cell isolates punctuation even next to a capital letter.
  const sums=new Uint16Array(w*h);
  for(const r of [1,2]){
    for(let i=r;i<density.length-r;i++){
      let sum=density[i-r]+density[i+r];
      for(let k=1-r;k<r;k++)sum+=2*density[i+k];
      sums[i]=sum;
    }
    for(let i=r*w;i<sums.length-r*w;i++){
      let sum=sums[i-r*w]+sums[i+r*w];
      for(let k=1-r;k<r;k++)sum+=2*sums[i+k*w];
      ink[4*i+1+r]=Math.round(sum/(16*r*r));
    }
  }
  return {w,h,ink};
}
function fontAtlas(){
  const {w,h,ink}=glyphSheet();
  atlas=gpu.texture(w,h,1,1,4);
  gpu.upload(atlas,ink);
}
function lens(){
  const {zoom,focus,blend}=view;
  const aerial=scout&&!photo?scoutLens():null;
  const tilt=photo?.tilt??aerial?.tilt??view.tilt,rot=photo?.yaw??aerial?.rot??view.rot;
  const s=sin(rot),c=cos(rot),v=sin(tilt),w=cos(tilt);
  const normalLens=mix([1.68,1.61,1.57,1.37][region]*clamp(canvas.width/canvas.height*.926,.746,1),1.68,view.blend);
  const skyAngle=ease(.04,1.22,abs(angle(rot-.063)));
  const skyLens=min(region===1?1.547:mix(1.78,1.539,skyAngle),1.72*canvas.width/canvas.height)*72/(view.watch?.range||72);
  const q=photo?.q??courtLens(mix(normalLens,skyLens,view.suspendedSky?ease(.15,1,view.tracking):0),canvas.width/canvas.height);
  const sway=options.still?0:.042*abs(sin(hero.phase))*hero.stride*(1-hero.climb);
  const offset=(.91+.864*(view.escort||0))*ease(2.8,6.9,zoom)*(1-ease(9,18,zoom))*(1-view.blend)*(1-view.tracking);
  const lens=aerial||(photo?{eye:photo.eye,zoom:0,fp:photo.hide?1:
    1-ease(.51,1.22,length3(photo.eye,[hero.p[0],hero.visualY+1.41,hero.p[2]]))}:clearLens([focus[0]-s*w*zoom+c*offset,focus[1]+v*zoom+sway*view.fp*.43,focus[2]+c*w*zoom+s*offset]));
  const {eye,fp}=lens;
  const phase=hero.phase*48/(2*PI);
  uniforms.set([...eye,clock,c,0,s,q*canvas.height/canvas.width,s*v,w,-c*v,q,s*w,-v,-c*w,0,
    cols,rows,canvas.width/cols,canvas.height/rows,hero.p[0],hero.visualY+.017+sway,hero.p[2],hero.a,
    phase,hero.stride,fp,.017*sin(clock*2.7),region,blend,lens.zoom,pulse,0,0,0,0,...focus,hero.climb,
    screenW,screenH,realMix,fidelity,canvas.width,canvas.height,terrain.sea,0,...tracks.update()]);
  bits[32]=travelLog().lit;
  bits[34]=sealBits();
  bits[35]=Number(!!scout);
  if(areaOf())uniforms.fill(0,52,156);
  else{
    if(bitCount(bits[32])===terrain.maxLit)bits[33]=1;
    const sight=visitor();
    uniforms.set([...sight.p,sight.yaw,terrain.sight.scale,sight.time,sight.fade,view.tracking],52);
  }
  terrain.sites.forEach((s,i)=>{
    if(i>=24)return; // The original 24 landmark poses have their own GPU block.
    const started=terrain.firstLight[i]??-120;
    const t=has(bits[32],i)?clock-started:-1;
    const anchor=terrain.inside?terrain.markers[i]:s.p;
    uniforms.set([...anchor,t],60+i*4);
  });
  starUniforms();setCarrier();
  uniforms.fill(0,164);
  bits[mateStart+32]=mailBits();
  if(terrain.court){
    const {p,yaw,pitch}=terrain.court;
    const lock=view.watch?.court&&!view.watch.awake?view.watch.precision:0;
    uniforms.set([...p,-yaw,pitch,courtOpening(),lock,view.suspendedCourt?view.tracking:0],mateStart+36);
  }
  if(photo){
    if(photo.hide)uniforms[160]=0;
    uniforms.set([1,Number(photo.hide),photo.ev,photo.aperture,...photo.focus,0,0],164);
  }
  if(terrain.open){
    uniforms[203]=1;
    let reflect=realMix>0&&region!==3&&fidelity>0&&view.blend<.55;
    if(region===2&&reflect){
      // The souk's only reflective pool is the lower fountain bowl, well
      // above the nominal sea plane. The rim hides it at grazing angles.
      const [x,,z]=terrain.subjects[0].p;
      const h=fieldHeight(terrain,x,z)+.5465;
      uniforms[46]=h;
      reflect=waterInFrame(uniforms,x,h,z,3.56);
    }
    uniforms[47]=Number(reflect&&eye[1]>uniforms[46]+.1);
  }else if(terrain.inside){
    uniforms[59]=view.tracking;
    vaultUniforms();
    uniforms[47]=Number(realMix>0&&region!==3&&fidelity>0&&view.blend<.55&&eye[1]>terrain.sea+.1);
  }else{
    const pin=terrain.sites[SEAL].p,heading=arrivals[region][SEAL][0];
    uniforms.set([pin[0]+2.09*cos(heading),pin[1]+1.91,pin[2]+2.09*sin(heading),
      sealTime<0?10:clock-sealTime],172);
    // Mirror Lake lies above the main river, in a separate basin.
    const lensAt=photo?.eye||scout?.p||hero.p;
    const pondId=region===0&&flat(lensAt,terrain.sites[22].p)<13?22:10;
    const lake=region===0&&flat(lensAt,terrain.sites[pondId].p)<17;
    if(lake)uniforms[46]=terrain.sites[pondId].p[1]+(pondId===22?.0586:.03125);
    if(region===2&&flat(lensAt,terrain.sites[23].p)<17)uniforms[46]=terrain.sites[23].p[1]+.046;
    uniforms[47]=Number(realMix>0&&region!==3&&fidelity>0&&view.blend<.55&&
          (lake||region!==0||lensAt[1]<10)&&uniforms[1]>uniforms[46]+.1);
  }
  // No reflected sample can be visible when even the lowest view ray
  // points up from above the current water or ice plane.
  if(uniforms[13]>=abs(uniforms[9])/uniforms[11]&&uniforms[1]>uniforms[46]+.12)uniforms[47]=0;
  // Entering the viewfinder during an orbit should preserve its framing.
  // Fade the cutaway only when the photographer actually moves away.
  uniforms[202]=photo?ease(.31,3.48,length3(photo.eye,photo.home.eye)):0;
  applyInstrument();setPaper();if(terrain.open)deskLens();
  if(terrain.open){
    uniforms[59]=view.tracking;
    if(!photo)uniforms[26]=max(uniforms[26],ease(.16,.73,view.tracking));
    mateUniforms();
    chatLens();
  }
  weatherUniforms();
  if(festival)festivalLens();
  trailCloth(uniforms,hero,terrain,clock,region,options.still,!!ride,uniforms.at(-4));
  if(foyer.shown)frontLens();
  params.write(uniforms);
}
function motes(){
  let count=0;
  const at=(x,y,z,m,light)=>{
    if(count>=sprites.length/4||light<=.02)return;
    const o=count++*4;
    sprites[o]=x;sprites[o+1]=y;sprites[o+2]=z;sprites[o+3]=m+min(.99,light);
  };
  const t=clock,[x,y,z]=scout?.p||hero.p,scale=1-view.blend;
  const mod=(v,n)=>v-n*floor(v/n);
  // Seeded space wraps around a moving origin. Snow drifts across the lens.
  if(scale>.01){
    const total=[640,490,170,275][region];
    const drift=[materials.Snow,materials.Glow,materials.Light,materials.Coral][region];
    for(let i=0;i<total;i++){
      const a=i*12.395,b=i*7.257,c=i*2.201;
      const dx=mod(a-x+t*(region===0?.66:.23)+.69*sin(t*.69+i),44)-22;
      const dz=mod(b-z+.65*cos(i+t*.59),44)-22;
      const dy=mod(c-y+t*[ -1.51,.27,.14,.44 ][region],18)-4;
      const house=terrain.shelter;
      if(house&&y+dy<house.center[1]+5.2&&shelterEdge(house,x+dx,z+dz)<.26)continue;
      const f=ease(1.5,5,hypot(dx,dy,dz))*scale;
      at(x+dx,y+dy,z+dz,drift,f*(.53+.27*sin(i*7+t*2.4)));
    }
    if(terrain.open){fieldMotes(at,scale);mateMotes(at,scale)}
    else if(terrain.inside)vaultMotes(at,scale);
    else{
      if(region===1&&hypot(x,z+9)<88){
        for(let i=0;i<338;i++){
          const a=i*3.712,f=mod(t*(.37+.029*(i%9))+i*.571,1);
          const px=sin(a*1.7)*6.91+cos(a)*f*2.3;
          const py=-.34+f*(4.1+.48*(i%7));
          at(px,py,-9.61+f*5.4+sin(a)*2.06,materials.Foam,scale*(1-f)*.53);
        }
      }
      landmarkMotion(at,scale);
      sightMotes(at,scale);
      courtMotes(at,scale);
      const jewel=uniforms.subarray(172),age=t-sealTime;
      const claimed=chapters[region].seal;
      if(length3(jewel,scout?.p||hero.p)<41&&(!claimed||sealTime>=0&&age<1.7)){
        const pigment=[materials.Glow,materials.Spore,materials.Light,materials.Bloom][region];
        for(let i=0;i<(claimed?93:17);i++){
          const a=t*1.34+2.4*i;
          const f=claimed?age/1.7:mod(t*.51+.614*i,1);
          const r=claimed?f*(1.07+.226*(i%8)):.5-.16*f;
          at(jewel[0]+sin(a)*r,jewel[1]+(claimed?f*(i%9)*.53:f*1.33-.39),
             jewel[2]+cos(a)*r,i%3?pigment:materials.Light,scale*(1-f)*.91);
        }
      }
    }
    if(!areaOf()&&pulse>0&&activeNote>=0){
      const p=terrain.markers[activeNote];
      for(let i=0;i<145;i++){
        const a=i*2.39+t,r=(1-pulse)*(1+i%9);
        at(p[0]+sin(a)*r,p[1]+1.48+(1-pulse)*(i%15),p[2]+cos(a)*r,i%3?materials.Light:materials.Glow,pulse);
      }
    }
    if(terrain.inside)findMotes(at,scale);
    else if(!terrain.open)terrain.sites.forEach((site,i)=>{
      if(!site.action)return;
      const p=terrain.markers[i],found=has(travelLog().lit,i);
      if(length3(p,scout?.p||hero.p)>62)return;
      for(let j=0;j<13;j++){
        const a=t*.62+j*2.4;
        at(p[0]+sin(a)*.76,p[1]+.78+mod(t*.75+j*.71,found?9:3.4),p[2]+cos(a)*.76,found?materials.Glow:materials.Light,.86);
      }
    });
  }
  if(ride&&!photo?.hide)flightEmbers(at,0);
  paperLight(at);
  if(festival){
    if(count)points.write(sprites.subarray(0,4*count));
    return [count,count,count];
  }
  const route=count;
  const path=view.survey&&picked>=0?previewPath:guide;
  if(view.planner&&!photo)tripMotes(at,options.still?0:t);
  else if(path.length&&!photo&&!scout&&!view.watch&&!desk){
    const detailed=view.blend>.71;
    const density=detailed?3:1;
    const n=detailed?path.length:min(path.length,40);
    let origin=hero.p;
    for(let i=autoWalk&&!detailed?0:1;i<n;i++){
      const lift=mix(.32+.103*sin(i*1.8+t),1.34,view.blend);
      for(let j=0;j<density;j++){
        const p=blend(origin,path[i],(j+mod(t*1.38,1))/density);
        if(detailed&&!onLayer(p))continue;
        at(p[0],p[1]+lift,p[2],materials.Guide,.754+.235*sin(t*3-i*.41));
      }
      origin=path[i];
    }
  }
  const overlay=count;
  const alpha=ease(.38,.91,view.blend);
  if(alpha>0){
    flightEmbers(at,alpha);
    for(const e of terrain.paths){
      const mask=roadInk(travelLog(),e);
      for(let i=0;i<e.line.length;i++){
        const known=has(mask,sector(e,e.cumulative[i]));
        const p=e.line[i];if(!onLayer(p))continue;at(p[0],p[1]+.9,p[2],known?materials.Glow:materials.Light,alpha*(known?.99:.52));
      }
    }
    if(!photo?.hide&&onLayer(hero.p))for(let i=0;i<25;i++){
      const a=i*PI*2/25;at(x+sin(a)*3.4,y+1.5,z+cos(a)*3.4,materials.Glow,alpha*.99);
    }
  }
  if(count)points.write(sprites.subarray(0,4*count));
  return [route,overlay,count];
}
const tex=t=>[t,-1,0];
function waterInFrame(cam,x,h,z,r){
  const dx=x-cam[0],dy=h-cam[1],dz=z-cam[2];
  const dot=i=>dx*cam[i]+dy*cam[i+1]+dz*cam[i+2];
  const depth=dot(12);
  if(depth< -r||depth>31)return false;
  for(const k of [4,8]){
    const b=1/cam[k+3];
    if(abs(dot(k))>depth*b+r*hypot(1,b))return false;
  }
  // Limit the reflection pass to a bowl large enough to resolve and
  // visible above the trim. Outside this cone sample the sky directly.
  return dy<-.19&&-dy>.047*depth;
}
const reflected=new Float32Array(uniforms.length);
function reflection(){
  reflected.set(uniforms);
  reflected[1]=2*uniforms[46]-uniforms[1];
  for(const index of [5,9,13])reflected[index]*=-1;
  reflected[40]=mirror.texture.width;reflected[41]=mirror.texture.height;
  model.batches.cull(reflected,true);
  mirrorParams.write(reflected);
  gpu.pass(tex(mirror),tex(mirrorDepth),false,1,false);
  gpu.draw([0,'screen','atmosphere',0,false,false,3,1,0],null,[[0,mirrorParams],[5],[15,null,tex(relief)]]);
  paintSky(true,mirrorParams);
  model.batches.draw('geometry','reflectionColor',[[0,mirrorParams],[1,model.mesh],[9,clip],[10,model.joints]],'mirror');
  gpu.end();
}
function drawWorld(real,route,normal,total,params){
  const target=real?hdr:sceneColor,z=real?linearDepth:depth;
  const geometry=[[0,params],[1,model.mesh],[9,clip],[10,model.joints]];
  const record=real&&visibleMap;
  if(record){
    // Equal depth must keep the last coplanar inlay, just like the forward
    // coverage pass followed by depth-equal shading.
    gpu.pass(tex(visibleMap),tex(z),false,1,false);
    model.batches.draw('geometry','recordSurface',geometry,'main','less-equal');
    gpu.end();
  }
  gpu.pass(tex(target),tex(z),!!record,1,false);
  if(real&&!record)model.batches.draw('geometry','firstHit',geometry,'main','coverage');
  gpu.draw([0,real?'farPlane':'screen',real?'atmosphere':'sky',real?'equal':0,false,false,3,1,0],null,real?
    [[0,params],[5],[15,null,tex(relief)]]:[[0,params]]);
  paintSky(real,params);
  const shaded=record?[[0,params],[29,null,tex(visibleMap)]]:geometry;
  shaded.push([6],[11,null,tex(shadow)],[21,null,tex(tracks.texture)],[22,null,tex(actorDepth)],[16,model.lights]);
  if(real)shaded.push([5],[15,null,tex(relief)],[4],[23,null,tex(mirror)],[26,null,tex(shelterMap)]);
  if(record)gpu.draw([0,'screen','lightSurface',0,false,false,3,1,0],null,shaded);
  else model.batches.draw('geometry',real?'surface':'shade',shaded,'main',real?'equal':1);
  if(festival)drawParade(real,params);
  if(real&&terrain.glass&&view.blend<.985){
    // Depth-tested front and rear glass interfaces, after the opaque sand.
    const [first,count]=terrain.glass;
    gpu.draw([0,'geometry','glassWall',4,true,false,count,1,first],model.index,
      [[0,params],[1,model.mesh],[9,clip],[10,model.joints],[19,model.batches.placements]]);
  }
  function drawMotes(first,count,overlay,trail=false){
    if(count<=0)return;
    // Do not let a single firefly carve a dark depth contour into the
    // surrounding sky glyphs. The terrain still occludes it.
    gpu.draw([0,real?'firefly':'mote',real?'spark':'fleck',overlay?0:4,real&&!trail,false,count*6,1,first*6],
      null,[[0,params],[8,points]]);
  }
  drawWeather(real,params);
  drawMotes(0,route,false);
  drawMotes(normal,total-normal,true);
  drawMotes(route,normal-route,view.blend>.8,true);
  gpu.end();
  if(real){
    const pass=(src,dst,name)=>{
      gpu.pass(tex(dst),null,false,0,false);
      gpu.draw([0,'screen',name,0,false,false,3,1,0],null,[[2,null,tex(src)],[4]]);
      gpu.end();
    };
    gpu.pass(tex(mist),null,false,0,false);
    gpu.draw([0,'screen','volume',0,false,false,3,1,0],null,
      [[0,params],[5],[6],[11,null,tex(shadow)],[12,null,tex(linearDepth)],[15,null,tex(relief)]]);
    gpu.end();
    pass(hdr,glow[0],'luminous');
    pass(glow[0],glow[1],'broaden');
    pass(glow[1],glow[2],'broaden');
    gpu.pass(tex(veil),null,false,0,false);
    gpu.draw([0,'screen','opticsLayer',0,false,false,3,1,0],null,[[0,params],[4],
      [12,null,tex(linearDepth)],[13,null,tex(glow[0])],[14,null,tex(glow[2])],[24,null,tex(mist)]]);
    gpu.end();
  }else{
    gpu.pass(tex(cellColor),null,false,0,false);
    gpu.draw([0,'screen','resolveCells',0,false,false,3,1,0],null,[[0,params],[2,null,tex(sceneColor)],[12,null,tex(depth)]]);
    gpu.end();
  }
}
function render(){
  if(realMix>0&&!hdr)fitFilm();
  if(skyChart){drawChart();return}
  if(book==='journey'){drawLamp();return}
  lens();if(!foyer.shown)hud(uniforms);soundscape.update();
  if(printTask?.step===4&&samePrint()){
    gpu.begin();refinePrint(true);finishShutter();return;
  }
  model.batches.cull();
  const [route,normal,total]=motes();
  gpu.begin();
  if(!model.cast){
    gpu.pass(null,tex(shadow),false,1,false);
    model.batches.draw('occluder',null,[[1,model.mesh]],'shadow');
    gpu.end();model.cast=true;
  }
  gpu.pass(null,tex(actorDepth),false,1,false);
  const cast=([start,n])=>gpu.draw([0,'castWalker',null,1,false,false,n,1,start],model.index,
    [[0,params],[1,model.mesh],[9,clip],[10,model.joints],[19,model.batches.placements]]);
  cast(terrain.actor);
  if(terrain.open&&uniforms[mateStart+18]>.02)cast(terrain.mate);
  gpu.end();
  captureShelter();
  if(uniforms[47])reflection();
  schedulePrint(route,normal,total);
  const printing=printTask&&(captureQueued||photo.print);
  if(realMix<1)drawWorld(false,route,normal,total,params);
  if(realMix>0&&(!printing||photo?.measure))drawWorld(true,route,normal,total,params);
  if(realMix>0&&photo?.measure){
    // Remember the depth under the reticle as a world point in a single
    // floating point texel. No GPU readback or CPU ray approximation.
    gpu.pass(tex(meter),null,false,0,false);
    gpu.draw([0,'screen','rangeFinder',0,false,false,3,1,0],null,[[0,params],[12,null,tex(linearDepth)]]);
    gpu.end();photo.locked=true;photo.measure=false;
  }
  if(printing)refinePrint(true);
  else presentWorld();
  finishShutter();
}
function finishShutter(){
  if(realMix!==Number(realistic))return;
  if(captureQueued)captureFrame();
  if(photo?.print)takePrint();
}
function filmBindings(lens){
  return [[0,lens],[2,null,tex(hdr)],[4],[12,null,tex(linearDepth)],
    [25,null,tex(meter)],[30,null,tex(veil)]];
}
function presentWorld(){
  gpu.pass(true,null,false,0,true);
  if(realMix>0){
    const bindings=filmBindings(params);
    if(realMix<1)bindings.push([3,null,tex(atlas)],[18,null,tex(cellColor)]);
    gpu.draw([0,'screen',realMix===1?'film':'between',0,false,false,3,1,0],null,bindings);
  }else{
    gpu.draw([0,'screen','ascii',0,false,false,3,1,0],null,[[0,params],[2,null,tex(cellColor)],[3,null,tex(atlas)],[4]]);
  }
  gpu.end();
  deliverFrame();
}
// Refine a stationary viewfinder without spending these frames during
// exploration. The four grids share an exact pose, time, cull and shadows.
// Only the final composite is presented. A shutter can finish early.
let printTask=null;
function clearPrint(){
  if(!printTask)return;
  for(const target of printTask.frames)target?.texture.destroy();
  printTask=null;
}
function samePrint(){
  return photo&&!photo.measure&&realistic&&realMix===1&&printTask.owner===photo&&
    printTask.model===model&&printTask.key.every((word,i)=>word===bits[i]);
}
function schedulePrint(route,normal,total){
  if(!photo||!realistic||realMix!==1||!roomForCache()||canvas.width*canvas.height>6500000){
    clearPrint();return;
  }
  // Compare raw uniform words including bitsets and the focus point.
  // A crop or a change to the guides alone does not invalidate the film.
  if(printTask&&samePrint())return;
  clearPrint();
  printTask={owner:photo,model,key:bits.slice(),ready:performance.now()+220,
    route,normal,total,frames:[],step:0};
}
function refinePrint(shutter){
  const task=printTask,{frames,route,normal,total}=task;
  const lenses=[];
  const stop=shutter?4:min(4,task.step+1);
  for(;task.step<stop;task.step++){
    const i=task.step;
    const lens=gpu.buffer('UNIFORM',uniforms.byteLength);
    lenses.push(lens);
    const data=uniforms.slice();
    data[15]=i+1;
    data[170]=((i&1) ? .25 : -.25)/screenW;
    data[171]=((i&2) ? .25 : -.25)/screenH;
    lens.write(data);
    drawWorld(true,route,normal,total,lens);
    const target=frames[i%2]??=gpu.texture(canvas.width,canvas.height,1,1,4);
    gpu.pass(tex(target),null,false,0,false);
    const bindings=filmBindings(lens);
    bindings.push([31,null,tex(i?frames[1-i%2]:glow[0])]);
    gpu.draw([0,'screen','develop',0,false,false,3,1,0],null,bindings);
    gpu.end();
  }
  if(task.step===4){
    gpu.pass(true,null,false,0,true);
    gpu.draw([0,'screen','showPrint',0,false,false,3,1,0],null,[[2,null,tex(frames[1])]]);
    gpu.end();
  }
  deliverFrame();
  if(task.step===4&&frames[0]){frames[0].texture.destroy();frames[0]=null}
  for(const lens of lenses)lens.destroy();
}
function deliverFrame(){
  const forDevice=device;
  pending++;
  gpu.submit().then(()=>{
    if(device===forDevice)pending--;
  },err=>{
    // Work queued before a device reset can finish after its replacement.
    if(device===forDevice&&!reconnecting)fail(err);
  });
}
function frame(now){
  if(dead)return;
  try{
    let dt=clamp((now-previous)*.001,0,.095);previous=now;
    if(!busy&&!document.hidden){
      readGamepad(dt,now);
      if(busy){requestAnimationFrame(frame);return}
      const oldMix=realMix;
      realMix=clamp(realMix+dt*(realistic?2.7:-2.7),0,1);
      if(realMix!==oldMix)refreshScene=true;
      if(realMix>0)retireAt=0;
      else if(hdr){
        if(!retireAt)retireAt=now+2200;
        else if(now>=retireAt)releaseFilm();
      }
      if(skyChart)chartOrbit(dt,now);
      else if(foyer.shown){
        // A settings or style change can request an extra frame. Keep the
        // title's sky and camera fixed across those draws in reduced motion.
        if(!options.still&&!reducedTitle.matches){
          clock+=dt;
          if(now-foyer.rendered>=1000/30-.8){refreshScene=true;foyer.rendered=now}
        }
      }else if(book==='journey')turnLamp(dt,now);
      else while(dt>0){let d=min(1/100,dt);tick(d);dt-=d}
      if(photo)studioTick();
      const queued=gpu.gl?gpu.queue.outstanding():pending;
      const limit=gpu.gl?gpu.queue.limit:2;
      if(queued<limit&&((!book&&!photo)||refreshScene||captureQueued||photo?.print||realMix!==Number(realistic))){
        refreshScene=false;render();
      }else if(!queued&&photo&&!book&&printTask&&printTask.step<4&&now>=printTask.ready){
        gpu.begin();refinePrint(false);
      }
    }
    requestAnimationFrame(frame);
  }catch(e){fail(e)}
}
async function readyToPlay(){
  // Shader compilation and presentation can finish long after the first
  // submission on mobile and WKWebView. Keep the loading screen up until
  // there really is a rendered background under the title.
  if(device)await device.queue.onSubmittedWorkDone();
  else{
    const gl=gpu.gl,fence=gl.fenceSync(gl.SYNC_GPU_COMMANDS_COMPLETE,0);
    gl.flush();
    const start=performance.now();
    while(fence&&!gl.isContextLost()&&performance.now()-start<8000){
      if(gl.clientWaitSync(fence,0,0)!==gl.TIMEOUT_EXPIRED)break;
      await new Promise(r=>setTimeout(r,17));
    }
    if(fence)gl.deleteSync(fence);
  }
  await new Promise(r=>{requestAnimationFrame(()=>requestAnimationFrame(r));setTimeout(r,240)});
}
async function start(){
  initDistribution();
  await openGraphics();
  worlds.forEach(w=>{prepare(w);prepare(w.inner);if(w.field)prepare(w.field)});
  prepareFoyer();realMix=Number(realistic);
  resize();bind();bindController();bindChart();onresize=()=>{if(!reconnecting&&!dead)resize()};
  document.addEventListener('visibilitychange',()=>{
    if(document.hidden){save();clearReturnModel();clearPrint();releaseFilm();refreshScene=true}
  });
  await change(0,false,false,false);
  if(dead)return;
  if(reconnecting)await reconnecting;
  if(dead)return;
  showFoyer($('#snowCurtain .snowRidge img'));render();
  await readyToPlay();
  if(dead)return;
  if(reconnecting)await reconnecting;
  if(dead)return;
  document.body.classList.remove('dawn');
  $('#foyer').setAttribute('aria-busy','false');
  const curtain=$('#snowCurtain'),kindle=$('#kindle');
  const clear=()=>{
    curtain?.remove();kindle?.remove();
    if(foyer.opening?.at===null)foyer.opening.at=clock;
  };
  curtain?.addEventListener('transitionend',event=>{if(event.target===curtain)clear()});
  setTimeout(clear,1120);
  errBox.hidden=true;previous=performance.now();requestAnimationFrame(frame);
}
start().catch(fail);

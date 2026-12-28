// The album shows where a traveller can leave a trail. One texel per
// half-metre walk cell, with a stronger stroke along the land boundary.
const surveyInk=new WeakMap();
function fieldInk(world){
  if(surveyInk.has(world))return surveyInk.get(world);
  const {mask,n}=world.nav;
  const paper=document.createElement('canvas');
  paper.width=paper.height=n;
  const brush=paper.getContext('2d');
  if(!brush)return '';
  const pixels=brush.createImageData(n,n);
  for(let i=0;i<mask.length;i++){
    if(!mask[i])continue;
    const k=i*4;
    pixels.data[k]=126;pixels.data[k+1]=206;pixels.data[k+2]=216;
    pixels.data[k+3]=mask[i-n]&&mask[i+n]&&mask[i-1]&&mask[i+1]?18:46;
  }
  brush.putImageData(pixels,0,0);
  const url=paper.toDataURL();
  surveyInk.set(world,url);
  return url;
}

// Keep the list as a keyboard alternative. On a small compass a finger can
// span several markers: preview the nearest one, commit only on release.
function bindCompass(parent,figure,hits,pins,select){
  const label=make('span',parent,'map-name');
  label.hidden=true;label.setAttribute('aria-hidden','true');
  figure.classList.add('pickable');
  let held=null,current=-1,handled=false;
  function nearest(e,coarse){
    if(closeCompass){
      // A captured touch can slide straight from a marker to its label.
      const over=document.elementFromPoint(e.clientX,e.clientY);
      if(over?.hasAttribute('data-stop')&&figure.contains(over))return Number(over.dataset.stop);
    }
    const m=figure.getScreenCTM();
    if(!m)return -1;
    // The diagram uses a uniform, centred viewBox with no rotation.
    let best=Math.max(coarse?22:12,m.a*4.45)**2,id=-1;
    for(let i=0;i<hits.length;i++){
      const dx=pins[i][0]*m.a+m.e-e.clientX;
      const dy=pins[i][1]*m.d+m.f-e.clientY;
      const d=dx*dx+dy*dy;
      if(d<best){best=d;id=i}
    }
    return id;
  }
  function preview(id,coarse){
    if(id===current)return;
    hits[current]?.classList.remove('near');
    current=id;label.hidden=id<0;
    if(id<0)return;
    const node=hits[id],box=node.getBoundingClientRect(),area=parent.getBoundingClientRect();
    node.classList.add('near');
    if(!coarse&&closeCompass&&figure.querySelector('[data-stop="'+id+'"]')){label.hidden=true;return}
    label.textContent=node.getAttribute('aria-label');
    label.style.left=(clamp(box.x+box.width/2,80,innerWidth-80)-area.left)+'px';
    label.style.top=(Math.max(20,box.y-(coarse?45:20))-area.top)+'px';
  }
  function reset(){held=null;preview(-1)}
  // Accept the pointer gesture only once. On release the full chart is
  // already back in the book. A synthetic mouse click at the old position
  // would otherwise activate a different destination or even switch tabs.
  if(window.PointerEvent)figure.addEventListener('touchstart',e=>{
    if(e.cancelable)e.preventDefault();
  },{passive:false});
  figure.addEventListener('pointerdown',e=>{
    if(!e.isPrimary||e.button!==0)return;
    handled=false;
    if(e.pointerType==='mouse')return;
    held=e.pointerId;
    figure.setPointerCapture(held);
    preview(nearest(e,true),true);
  });
  figure.addEventListener('pointermove',e=>{
    if(e.pointerId===held||e.pointerType==='mouse'&&held===null)
      preview(nearest(e,held!==null),held!==null);
  });
  figure.addEventListener('pointerleave',()=>{if(held===null)reset()});
  figure.addEventListener('pointercancel',reset);
  figure.addEventListener('lostpointercapture',reset);
  figure.addEventListener('pointerup',e=>{
    if(e.pointerId!==held)return;
    const id=nearest(e,true);
    handled=true;reset();
    if(id!==-1)select(id);
  });
  figure.addEventListener('click',e=>{
    if(handled&&e.detail)return; // compatibility click following the same touch
    const target=hits.indexOf(e.target);
    const id=target>=0?target:nearest(e,false);
    if(id!==-1){reset();select(id)}
  });
  return reset;
}

// Cache the fixed chart. Trails and the player still come from the active save.
const chartLines=new WeakMap();
let compassMarks;
function borderMap(parent,index,select,area=false){
  const ns='http://www.w3.org/2000/svg';
  function draw(container,tag,attrs){
    const el=document.createElementNS(ns,tag);
    for(const [key,value] of Object.entries(attrs))el.setAttribute(key,value);
    container.append(el);return el;
  }
  const world=chapterMap(index,area),ch=travelLog(index,world);
  const figure=draw(parent,'svg',{viewBox:'-101 -109 202 214',class:'drawing','aria-hidden':true});
  const [cx,cz,scale,west,north]=world.compass;
  const unit=x=>Math.round(x*scale*1000)/1000;
  const pin=([x,y,z])=>[unit(x-west*y-cx),unit(z-north*y-cz)];
  const line=points=>'M'+points.map(p=>pin(p).join(',')).join('L');
  if(world.open){
    const url=fieldInk(world),r=world.fieldSize*scale;
    if(url)draw(figure,'image',{href:url,x:-r-cx*scale,y:-r-cz*scale,width:r*2,height:r*2,'pointer-events':'none'});
  }
  draw(figure,'circle',{r:97,class:'frame'});
  draw(figure,'circle',{r:93,class:'frame inner'});
  if(!compassMarks){
    compassMarks='';
    for(let i=0;i<72;i++){
      const a=i*PI/36,r=i%9?94:90;
      compassMarks+='M'+sin(a)*r+' '+cos(a)*r+'L'+sin(a)*97+' '+cos(a)*97;
    }
  }
  draw(figure,'path',{d:compassMarks,class:'ticks'});
  draw(figure,'path',{d:'M0 -101 L-3 -89 L0 -91 L3 -89Z',class:'north'});
  draw(figure,'path',{d:'M-87 0H87 M0 -86V87',class:'axes'});
  let chart=chartLines.get(world);
  if(!chart){
    // A single path can carry the whole network as independent subpaths.
    // Revisited pages only need new ink for trails whose saved masks changed.
    chart={
      base:world.paths.map(p=>line(p.line)).join(''),
      airway:world.flight?line(world.flight.line):'',
      pins:world.sites.map(s=>pin(s.p)),
      trails:world.paths.map(()=>({mask:0,ink:[]}))
    };
    chartLines.set(world,chart);
  }
  const {pins}=chart;
  draw(figure,'path',{d:chart.base,class:'trail'});
  for(const [i,path] of world.paths.entries()){
    const mask=roadInk(ch,path),shape=chart.trails[i];
    if(mask!==shape.mask){
      shape.ink=walkedSegments(ch,path).map(line);
      shape.mask=mask;
    }
    for(const d of shape.ink)draw(figure,'path',{d,class:'trail known'});
  }
  if(chart.airway)draw(figure,'path',{d:chart.airway,class:'airway'});
  const route=draw(figure,'path',{class:'thread'});
  const hits=[];
  const marks=world.sites.map((site,i)=>{
    const [x,y]=pins[i];
    const tag=atWorkshop(i,world)?(ch.letter?'lit':'light'):i===SEAL?(ch.seal?'lit':'light'):has(ch.lit,i)?'lit':site.action?'light':'other';
    const dot=draw(figure,'circle',{cx:x,cy:y,r:site.action||i===SEAL||atWorkshop(i,world)?2.35:1.4,class:tag});
    if(select)hits.push(draw(figure,'circle',{cx:x,cy:y,r:4.45,class:'hit','aria-label':site.name}));
    return dot;
  });
  const pos=terrain===world?hero.p:ch.position?.slice(0,3)||world.sites[0].p;
  const [x,y]=pin(pos);
  draw(figure,'circle',{cx:x,cy:y,r:4.26,class:'you'});
  const origin=terrain===world&&ride?world.sites[ride.to].p:pos;
  const fieldRoutes=[];
  let network,chosen;
  function focus(id){
    if(chosen!==marks[id]){
      chosen?.classList.remove('target');
      chosen=marks[id];chosen?.classList.add('target');
    }
    let road;
    if(id===MARK&&trailMark&&terrain===world)road=pathToMark(world,pos,trailMark);
    else if(world.sites[id]){
      if(world.open)road=fieldRoutes[id]??=fieldRoute(world,origin,world.sites[id].p);
      else network??=directions(world,origin);
    }
    const steps=road?.line||network?.chains[id];
    route.setAttribute('d',steps?.length?line(steps):'');
    return Math.round(road?.cost||network?.costs[id]||0);
  }
  if(select){
    const choose=id=>{closeCompass?.();select(id)};
    const reset=bindCompass(parent,figure,hits,pins,choose);
    addCompassReader(parent,figure,world,index,pins,marks,focus,choose,reset);
  }
  return focus;
}

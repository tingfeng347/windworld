// The light atlas is built once. The two views change every frame. They must
// keep separate placement buffers because the command encoder submits all
// passes together, after the last queue.writeBuffer.
function compileBatches(w,bytes,split){
  const end=w.batches[0]?.at??(bytes.byteLength-split)/4;
  // Chamber walls wrap the camera. Their many tiny dynamic details are
  // cheaper to submit in the original order as a single skinned mesh.
  const fixedGeometry=w.inside?null:partitionTerrain(bytes,split,end);
  const view=()=>({runs:[0,end,false],count:end,lens:new Float32Array(15)});
  const primary=view(),mirrored=view();
  let slots=64;
  const groups=w.batches.map(b=>{
    const start=slots;
    slots+=b.objects.length;
    return {start,id:b.id,at:b.at,count:b.n,size:b.objects.length,visible:0,reflected:0,far:b.far,coarse:0,echoes:0};
  });
  const objects=new Float32Array(8*slots),spheres=new Float32Array(4*slots);
  groups.forEach((group,i)=>{
    objects[8*group.id]=group.start;
    const {objects:items,mid,r}=w.batches[i];
    items.forEach((item,k)=>{
      const [x,y,z,yaw,s,h]=item;
      const j=group.start+k;
      const dx=mid[0]*cos(yaw)+mid[2]*sin(yaw),dz=mid[2]*cos(yaw)-mid[0]*sin(yaw);
      objects.set(item,8*j);
      // Include the wind displacement of leaves and the quantization error.
      const radius=(r+.009)*max(s,h);
      spheres.set([x+s*dx,y+h*mid[1],z+s*dz,radius+(w.open?.38:.07)],4*j);
    });
  });
  // Pack full detail from the front and small silhouettes from the end
  // of each placement range. The two lists never share an occupied slot.
  // Retain the full mesh for shadows, still photographs and fine mode.
  // Keep a CPU mirror per view. A slot contains an immutable instance.
  // Revisiting the same slot requires no copy, even while the camera moves.
  const Indices=slots>65535?Uint32Array:Uint16Array;
  const stage=()=>({frame:objects.slice(),ids:new Indices(slots),levels:new Uint8Array(slots),buffer:upload(objects)});
  const fixed=upload(objects),live=stage();
  // Allocate a reflection list only if water is actually in view.
  let echo=null;
  // Only the camera and projection change the visible list. Time, wind,
  // gait and all other animation still reach the shader on every frame.
  function matches(list,cam,height){
    const mode=(realMix?1:0)|(photo?2:0)|(cam[29]>.52?4:0)|(fidelity<<3);
    let same=list.mode===mode&&list.height===height&&list.sea===cam[46];
    for(let i=0;i<15;i++){
      if(i===3)continue;
      if(list.lens[i]!==cam[i]){same=false;list.lens[i]=cam[i]}
    }
    list.height=height;list.mode=mode;list.sea=cam[46];
    return same;
  }
  function cull(cam=uniforms,mirror=false){
    if(mirror&&!echo)echo=stage();
    if(!fixedGeometry&&!groups.length)return;
    const list=mirror?mirrored:primary;
    const height=mirror?cam[41]:realMix?screenH:rows*2;
    if(matches(list,cam,height))return;
    if(fixedGeometry)selectTerrain(fixedGeometry,cam,list,mirror);
    const h=cam[7],v=cam[11],padX=hypot(h,1),padY=hypot(v,1);
    const {levels,frame,ids,buffer}=mirror?echo:live;
    let dirty=0;
    for(const group of groups){
      let dest=group.start,end=group.start+group.size;
      const threshold=group.far&&!photo&&(!realMix||fidelity<2)
        ?group.far[3]*(mirror?1.38:!realMix?.179:fidelity===0?1.17:1):0;
      for(let j=group.start;j<group.start+group.size;j++){
        const a=j*8,b=j*4;
        if(!mirror&&cam[29]>.52&&objects[a+7]===126)continue;
        const r=spheres[b+3],y=spheres[b+1];
        if(mirror&&y+r<cam[46])continue;
        const x=spheres[b]-cam[0],dy=y-cam[1],z=spheres[b+2]-cam[2];
        const d=x*cam[12]+dy*cam[13]+z*cam[14];
        if(d<.1-r||abs((x*cam[4]+dy*cam[5]+z*cam[6])*h)>d+padX*r||
           abs((x*cam[8]+dy*cam[9]+z*cam[10])*v)>d+padY*r)continue;
        // Subpixel details have no distinct silhouette on the lower
        // resolution reflection plane. Preserve their full shadow.
        if(d>1&&(r-.07)*height<d*1.14)continue;
        // Projected diameter in pixels. A little hysteresis guards
        // against detail changes at the pace of the traveler's gait.
        const small=threshold&&d>r&&r*v*height<d*threshold*(levels[j]?1.095:.91);
        levels[j]=Number(!!small);
        const target=small?--end:dest++;
        if(ids[target]===j)continue;
        ids[target]=j;dirty=max(dirty,target+1);
        for(let k=0;k<8;k++)frame[target*8+k]=objects[a+k];
      }
      if(group.far&&frame[8*group.far[0]]!==end){
        frame[8*group.far[0]]=end;dirty=max(dirty,group.far[0]+1);
      }
      const extra=group.start+group.size-end;
      if(mirror){group.reflected=dest-group.start;group.echoes=extra}
      else{group.visible=dest-group.start;group.coarse=extra}
    }
    if(dirty)buffer.write(dirty===slots?frame:frame.subarray(0,dirty*8));
  }
  function draw(vertex,fragment,bindings,pass='main',depthMode=1){
    const shadow=pass==='shadow',mirror=pass==='mirror';
    const set=[...bindings,[19,shadow?fixed:mirror?echo.buffer:live.buffer]];
    const stable=shadow?set:set.filter(([slot])=>slot!==9&&(slot!==10||fragment==='shade'));
    const part=(first,n,instances,plain=!shadow)=>{
      if(n>0&&instances>0)gpu.draw([0,plain?'landscape':vertex,fragment,depthMode,false,false,n,instances,first],
        model.index,plain?stable:set);
    };
    if(shadow)part(0,end,1);
    else{
      const {runs}=mirror?mirrored:primary;
      for(let k=0;k<runs.length;k+=3)part(runs[k],runs[k+1],1,runs[k+2]);
    }
    for(const g of groups){
      part(g.at,g.count,shadow?g.size:mirror?g.reflected:g.visible);
      if(!shadow&&g.far)part(g.far[1],g.far[2],mirror?g.echoes:g.coarse);
    }
  }
  return {cull,draw,groups,submitted:{get main(){return primary.count},get mirror(){return mirrored.count}},placements:live.buffer,destroy(){fixed.destroy();live.buffer.destroy();echo?.buffer.destroy()}};
}

// Contiguous source ranges preserve submission order for coplanar decals.
// Work entirely on the already inflated mesh; no extra copy of the index
// stream is written per frame. Any skinned triangle remains in the moving
// range, irrespective of where its packed bind pose happens to be.
function partitionTerrain(bytes,split,end){
  const vertices=new Uint32Array(bytes,4,(split-4)/4);
  const faces=new Uint32Array(bytes,split,end);
  const pieces=[];
  const kind=x=>{const joint=vertices[faces[x]*3+2]>>>24;return joint===0||joint===126};
  let i=0;
  while(i<end){
    const first=i;
    const fixed=kind(i)&&kind(i+1)&&kind(i+2);
    let ax=256,ay=256,az=256,bx=-256,by=-256,bz=-256;
    const limit=fixed?min(end,i+576):end;
    for(;i<limit;i+=3){
      if((kind(i)&&kind(i+1)&&kind(i+2))!==fixed)break;
      if(!fixed)continue;
      for(let t=i;t<i+3;t++){
        const a=faces[t]*3,v=vertices[a],w=vertices[a+1];
        const x=((v&65535)-32768)/128,y=((v>>>16)-32768)/128,z=((w&65535)-32768)/128;
        ax=min(ax,x);ay=min(ay,y);az=min(az,z);bx=max(bx,x);by=max(by,y);bz=max(bz,z);
      }
    }
    // On the hovering islands the underside of a meadow contracts upward
    // in survey view. The swept bound contains the entire transformation.
    if(ay<0)by=max(0,by);
    pieces.push({first,end:i,fixed,x:(ax+bx)/2,y:(ay+by)/2,z:(az+bz)/2,
      r:.389+hypot(bx-ax,by-ay,bz-az)*.5});
  }
  return pieces;
}
function selectTerrain(pieces,cam,result,mirror){
  const a=cam[7],b=cam[11],fx=hypot(1,a),fy=hypot(1,b);
  const runs=result.runs;
  runs.length=0;
  for(const q of pieces){
    if(q.fixed){
      const x=q.x-cam[0],y=q.y-cam[1],z=q.z-cam[2];
      const depth=x*cam[12]+y*cam[13]+z*cam[14],r=q.r;
      if(depth<.093-r||abs((x*cam[4]+y*cam[5]+z*cam[6])*a)>depth+fx*r||
         abs((x*cam[8]+y*cam[9]+z*cam[10])*b)>depth+fy*r||mirror&&q.y+r<cam[46]-.22)continue;
    }
    // Small gaps cost less to render than a fresh command buffer range.
    // Never consume an animated bone using the terrain-only entry point.
    const last=runs.length-3;
    if(last>=0){
      const count=runs[last+1],gap=q.first-(runs[last]+count);
      if(runs[last+2]===q.fixed&&gap<=1152){
        runs[last+1]=q.end-runs[last];continue;
      }
      if(gap===0&&(!q.fixed&&count<3900||!runs[last+2]&&q.end-q.first<260)){
        runs[last+1]=q.end-runs[last];runs[last+2]=false;continue;
      }
    }
    runs.push(q.first,q.end-q.first,q.fixed);
  }
  result.count=0;
  for(let i=1;i<runs.length;i+=3)result.count+=runs[i];
}

// Reuse the active WebGPU canvas. The lamp has its own uniform block so
// turning it cannot change the player's ray, feet, lighting or map picking.
let lampGPU,lampPose;
// Use the centres of the actual cut stones. This keeps picking in step
// with changes to the bezel spacing, curvature and number of jewels.
function lampSeats(bytes){
  const words=new Uint32Array(bytes),n=words[0];
  const seats=Array.from({length:4},()=>gemTints.map(()=>[0,0,0,0]));
  for(let i=0;i<n;i++){
    const k=i*3+1,index=(words[k+2]>>>24)-50;
    if(index<0||index>=gemTints.length*seats.length)continue;
    const total=seats[floor(index/gemTints.length)][index%gemTints.length];
    total[0]+=(words[k]&65535)-32768;
    total[1]+=(words[k]>>>16)-32768;
    total[2]+=(words[k+1]&65535)-32768;
    total[3]++;
  }
  return seats.map(side=>side.map(([x,y,z,count])=>{
    if(!count)throw Error('行灯缺少宝石');
    return [x,y,z].map(v=>v/(count*128));
  }));
}
function bindLamp(bytes){
  const split=4+new Uint32Array(bytes,0,1)[0]*12;
  const params=gpu.buffer('UNIFORM',uniforms.byteLength);
  const verts=vertexUpload(new Uint8Array(bytes,4,split-4)),faces=upload(new Uint8Array(bytes,split),'INDEX');
  lampGPU={params,verts,faces,seats:lampSeats(bytes),n:(bytes.byteLength-split)/4,data:new Float32Array(uniforms.length)};
}
function startLamp(side,node){
  lampPose={side,node,tilt:.063,target:.063,yaw:-side*PI*.5-.169,direction:-side*PI*.5-.169,
    clock:0,zoom:1,scale:1,active:0,held:null,last:0};
  refreshScene=true;
}
function turnLamp(dt,now){
  const l=lampPose;
  if(!l)return;
  const d=abs(l.direction-l.yaw)+abs(l.target-l.tilt)+abs(l.zoom-l.scale);
  if(!l.held&&d<.0002&&realMix===Number(realistic)&&
      (options.still||now-l.last<1000/30)&&!refreshScene)return;
  if(!options.still)l.clock+=l.last?min(.09,(now-l.last)*.001):dt;
  l.last=now;
  const rate=options.still||l.held?1:1-exp(-12*dt);
  l.yaw=mix(l.yaw,l.direction,rate);l.tilt=mix(l.tilt,l.target,rate);l.scale=mix(l.scale,l.zoom,rate);
  refreshScene=true;
}
function drawLamp(){
  const l=lampPose;if(!l?.node?.isConnected)return;
  const {left,top,width,height}=l.node.getBoundingClientRect();
  if(width<1||height<1)return;
  const {params,verts,faces,n,data}=lampGPU;
  const x=(left+width*.5)/innerWidth,y=(top+height*.5)/innerHeight;
  const scale=min(height/282,width/164)*l.scale;
  const hit=l.masks||[0,0,0,0];
  const wobble=options.still?0:.043*sin(l.clock*.64);
  const yaw=l.yaw+wobble;
  const tilt=l.tilt;
  const w=canvas.width,h=canvas.height;
  // A tall object on a wide display needs more rows than the horizon.
  // Frame a uniform local grid around the lantern, then use the identical
  // font shader and stroke resolve in its own portrait-sized target.
  const gx=208,gy=224;
  const cellX=max(2.41,3.13/quality,scale*157/gx,scale*193/gy);
  const cellY=cellX/.678;
  data.set([yaw,tilt,scale,l.clock,
    2*x-1,1-2*y,2*scale/innerWidth,2*scale/innerHeight,
    l.side,l.active,l.scale,Number(options.still),
    left,top,left+width,top+height,
    gx,gy,w/innerWidth*cellX,h/innerHeight*cellY,
    0,0,0,0,0,0,0,0,
    l.side,0,0,0]);
  new Uint32Array(data.buffer).set(hit,32);
  data.set([w,h,realMix,0,innerWidth,innerHeight,0,0],40);
  params.write(data);
  const mesh=[[0,params],[1,verts]];
  gpu.begin();
  if(realMix>0){
    gpu.pass(tex(hdr),tex(linearDepth),false,1,false);
    gpu.draw([0,'lampVertex','enamel',1,false,false,n,1,0],faces,mesh);gpu.end();
  }
  if(realMix<1){
    if(!lampGPU.ink){
      lampGPU.ink={frame:gpu.texture(gx*2,gy*2,1,1,1),z:gpu.texture(gx*2,gy*2,1,1,2),
        glyphs:gpu.texture(gx,gy,1,1,1),pose:gpu.buffer('UNIFORM',data.byteLength)};
    }
    const {frame,z,glyphs,pose}=lampGPU.ink;
    data.set([0,0,2*scale/(gx*cellX),2*scale/(gy*cellY)],4);
    pose.write(data);
    data.set([2*x-1,1-2*y,2*scale/innerWidth,2*scale/innerHeight],4); // Preserve screen picking for ASCII.
    gpu.pass(tex(frame),tex(z),false,1,false);
    gpu.draw([0,'lampVertex','lampLetters',1,false,false,n,1,0],faces,[[0,pose],[1,verts]]);gpu.end();
    gpu.pass(tex(glyphs),null,false,0,false);
    gpu.draw([0,'screen','resolveCells',0,false,false,3,1,0],null,[[0,pose],[2,null,tex(frame)],[12,null,tex(z)]]);
    gpu.end();
  }
  gpu.pass(true,null,false,0,true);
  gpu.draw([0,'screen','lampCanvas',0,false,false,3,1,0],null,[[0,params],[2,null,tex(hdr||sceneColor)],[3,null,tex(atlas)],[4],[18,null,tex(lampGPU.ink?.glyphs||cellColor)]]);
  gpu.end();deliverFrame();
}

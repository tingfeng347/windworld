// A small atlas centered on the last footprint. The extra height channel
// keeps boot marks on the correct floor when two trails overlap in the atlas.
function trailSurface(){
  const size=768,span=24,resolution=size/span;
  let texture=gpu.texture(size,size,1,1,4);
  const pixels=new Uint8Array(size*size*4),prints=[];
  let center=[0,0],dirty=true;
  function clear(){
    prints.length=0;dirty=true;
  }
  function press(p,a,leg,paw=false){
    const f=sin(a),c=cos(a);
    const toe=paw?.145:.19,side=paw?.107:.138;
    const x=p[0]+f*toe+c*side*leg,z=p[2]+c*toe-f*side*leg;
    center=[x,z];
    prints.push({x,z,y:p[1],f,c,paw});
    if(prints.length>45)prints.shift();
    dirty=true;
  }
  function bake(){
    pixels.fill(0);
    prints.forEach(({x,z,y,f,c,paw},index)=>{
      const u=(x-center[0])*resolution+size/2,v=(z-center[1])*resolution+size/2;
      const strength=1-ease(26,45,prints.length-1-index);
      if(u<8||v<8||u>size-8||v>size-8)return;
      for(let j=floor(v)-7;j<=floor(v)+7;j++){
        for(let i=floor(u)-7;i<=floor(u)+7;i++){
          const dx=(i+.5-u)/resolution,dz=(j+.5-v)/resolution;
          const side=dx*c-dz*f,along=dx*f+dz*c;
          const toe=hypot(side/.126,(along-.064)/.133);
          const heel=hypot(side/.106,(along+.113)/.084);
          let d=min(toe,heel);
          if(paw){
            const u=abs(side);
            const pad=hypot(side/.067,(along+.033)/.046);
            const inside=hypot((u-.028)/.024,(along-.051)/.029);
            const outside=hypot((u-.076)/.019,(along-.011)/.028);
            d=min(pad,inside,outside);
          }
          if(d>1.21)continue;
          const a=4*(j*size+i);
          pixels[a]=floor(255*strength*(1-ease(.69,1.09,d)));
          pixels[a+1]=clamp(Math.round((y+7)*4),0,255);
          pixels[a+2]=floor(192*strength*max(0,1-abs(1.-d)*4.3));
          pixels[a+3]=255;
        }
      }
    });
    gpu.upload(texture,pixels);dirty=false;
  }
  function update(){
    if(dirty)bake();
    return [...center,span,prints.length];
  }
  function rebind(){
    texture=gpu.texture(size,size,1,1,4);dirty=true;
  }
  return {get texture(){return texture},rebind,press,paw:(p,a,s)=>press(p,a,s,true),clear,update};
}

// World-space grid. Store the strongest local lights for each 4 m square.
// Distance falloff is zero before the edge of the support around each entry.
function clusterLights(w){
  const size=48,slots=8;
  const clusters=Array.from({length:size*size},()=>[]);
  for(const [p,flux] of w.lights){
    const ix=floor(p[0]/4)+24,iz=floor(p[2]/4)+24;
    for(let z=max(0,iz-3);z<=min(size-1,iz+3);z++)
      for(let x=max(0,ix-3);x<=min(size-1,ix+3);x++){
        const dx=p[0]-((x-24)*4+2),dz=p[2]-((z-24)*4+2);
        const score=abs(flux)/(1+dx*dx+dz*dz);
        clusters[z*size+x].push({p,flux,score});
      }
  }
  const out=new Float32Array(size*size*slots*4);
  clusters.forEach((tile,id)=>{
    tile.sort((a,b)=>b.score-a.score);
    tile.slice(0,slots).forEach(({p,flux},i)=>out.set([...p,flux],(id*slots+i)*4));
  });
  return upload(out);
}

// Periodic gradient and grain, baked once. Large-scale detail uses world space
// so turning the camera never drags a pattern across the landscape.
function reliefAtlas(){
  const dim=512,field=new Float32Array(dim*dim);
  let random=124432;
  function draw(){random^=random<<13;random^=random>>>17;random^=random<<5;return (random>>>0)/4294967296}
  for(let step=64,amp=.475;step>=1;step/=2,amp*=.65){
    const cells=dim/step;
    const grid=Float32Array.from({length:cells*cells},draw);
    for(let j=0;j<dim;j++){
      const v=j/step,z=floor(v),a=z*cells,b=((z+1)%cells)*cells,t=ease(0,1,v-z);
      for(let i=0;i<dim;i++){
        const u=i/step,x=floor(u),y=(x+1)%cells;
        field[j*dim+i]+=amp*(mix(mix(grid[a+x],grid[b+x],t),mix(grid[a+y],grid[b+y],t),ease(0,1,u-x))-.5);
      }
    }
  }
  const out=new Uint8Array(dim*dim*4);
  for(let y=0;y<dim;y++)for(let x=0;x<dim;x++){
    const i=x+dim*y;
    const dx=field[y*dim+(x+1)%dim]-field[y*dim+(x+dim-1)%dim];
    const dz=field[(y+1)%dim*dim+x]-field[(y+dim-1)%dim*dim+x];
    out[4*i]=255*clamp(.5+field[i],0,1);
    out[4*i+1]=255*clamp(.5+dx*4.7,0,1);
    out[4*i+2]=255*clamp(.5+dz*4.7,0,1);
    out[4*i+3]=255*draw();
  }
  const tile=gpu.texture(dim,dim,1,1,4);
  gpu.upload(tile,out);
  return tile;
}

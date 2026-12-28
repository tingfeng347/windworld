// Copy only the triangles the camera can actually hit. Positions are exact
// signed 1/128 m units. This releases the full vertex and index streams once
// the upload is complete, including instance meshes and decorative geometry.
function buildCameraIndex(bytes,split,world){
  const vertices=new Uint16Array(bytes,4,(split-4)/2);
  const indices=new Uint32Array(bytes,split);
  const triangles=new Int16Array(indices.length*3),cells=new Map();
  let count=0;
  const ignore=new Uint8Array(256);
  for(const name of ['Light','Scarlet','Brass','Crystal','Water','Fern','Pool','Falls','Spore',
      'Rose','Oasis','Lilac','Dawn','Cloud','Beacon','Glow','Bloom'])ignore[materials[name]]=1;
  for(let i=0;i<indices.length;i+=3){
    const a=indices[i]*6,b=indices[i+1]*6,c=indices[i+2]*6;
    const m=vertices[a+3]&255,j=vertices[a+5]>>>8;
    if(ignore[m]||(j!==0&&j!==13&&j!==19&&!(j>=21&&j<=23)&&j!==126))continue;
    const ax=vertices[a]-32768,ay=vertices[a+1]-32768,az=vertices[a+2]-32768;
    const bx=vertices[b]-32768,by=vertices[b+1]-32768,bz=vertices[b+2]-32768;
    const cx=vertices[c]-32768,cy=vertices[c+1]-32768,cz=vertices[c+2]-32768;
    const x0=min(ax,bx,cx)/128,x1=max(ax,bx,cx)/128;
    const y0=min(ay,by,cy)/128,y1=max(ay,by,cy)/128;
    const z0=min(az,bz,cz)/128,z1=max(az,bz,cz)/128;
    if(y1< -2||y0>85||x0>105||x1< -105||z0>105||z1< -105)continue;
    const dx=x1-x0,dy=y1-y0,dz=z1-z0;
    if(dx*dy+dx*dz+dy*dz<.061)continue;
    const k=count*9;
    triangles[k]=ax;triangles[k+1]=ay;triangles[k+2]=az;
    triangles[k+3]=bx;triangles[k+4]=by;triangles[k+5]=bz;
    triangles[k+6]=cx;triangles[k+7]=cy;triangles[k+8]=cz;
    for(let x=floor(x0/3);x<=floor(x1/3);x++)
      for(let z=floor(z0/3);z<=floor(z1/3);z++){
        const key=x*1024+z;
        let bucket=cells.get(key);
        if(!bucket){bucket=[];cells.set(key,bucket)}
        bucket.push(count);
      }
    count++;
  }
  const xyz=triangles.slice(0,9*count),checked=new Uint32Array(count);
  // Large firs are instanced in the GPU batch. Probe their tapered crown as
  // well as their rigid trunk to keep the camera clear of snowy branches.
  const trees=world.batches.filter(batch=>batch.conifer).flatMap(batch=>batch.objects);
  let scan=0;
  function cast(origin,end){
    const [ox,oy,oz]=origin;
    const dx=end[0]-ox,dy=end[1]-oy,dz=end[2]-oz;
    const length=hypot(dx,dy,dz);
    let first=1,prior=Infinity;
    // Keep the intersection in mesh units. The segment parameter is
    // dimensionless, so it also applies to the camera in world coordinates.
    const lower=min(oy,end[1])*128,upper=max(oy,end[1])*128;
    const px0=ox*128,py0=oy*128,pz0=oz*128;
    scan++;
    function testBucket(cell){
      const group=cells.get(cell);
      if(!group)return;
      for(let k=0;k<group.length;k++){
        const id=group[k];
        if(checked[id]===scan)continue;
        checked[id]=scan;
        const a=id*9,ay=xyz[a+1],by=xyz[a+4],cy=xyz[a+7];
        if(upper<min(ay,by,cy)||lower>max(ay,by,cy))continue;
        const ax=xyz[a],az=xyz[a+2];
        const ex=xyz[a+3]-ax,ey=by-ay,ez=xyz[a+5]-az;
        const fx=xyz[a+6]-ax,fy=cy-ay,fz=xyz[a+8]-az;
        const px=dy*fz-dz*fy,py=dz*fx-dx*fz,pz=dx*fy-dy*fx;
        const det=px*ex+py*ey+pz*ez;
        if(abs(det)<1e-7*128*128)continue;
        const rx=px0-ax,ry=py0-ay,rz=pz0-az,inv=1/det;
        const u=(rx*px+ry*py+rz*pz)*inv;
        if(u<0||u>1)continue;
        const qx=ry*ez-rz*ey,qy=rz*ex-rx*ez,qz=rx*ey-ry*ex;
        const v=(dx*qx+dy*qy+dz*qz)*inv;
        if(v<0||u+v>1)continue;
        const t=(fx*qx+fy*qy+fz*qz)*inv/128;
        if(t>0&&t<first)first=t;
      }
    }
    if(trees.length){
      const x1=min(ox,end[0])-4,x2=max(ox,end[0])+4,z1=min(oz,end[2])-4,z2=max(oz,end[2])+4;
      for(const tree of trees){
        const x=tree[0],y=tree[1],z=tree[2],h=8.38*tree[5];
        if(x<x1||x>x2||z<z1||z>z2||min(oy,end[1])>y+h+.24||max(oy,end[1])<y+.35)continue;
        const rx=ox-x,rz=oz-z;
        const spread=2.38*tree[4],slope=spread/h;
        const rim=spread+.24-(oy-y)*slope;
        const a=dx*dx+dz*dz-dy*dy*slope*slope;
        const b=rx*dx+rz*dz+rim*dy*slope;
        const c=rx*rx+rz*rz-rim*rim;
        // A traveler under a branch can still back away from it.
        if(c<=0||b*b<a*c)continue;
        const t=c/(-b+Math.sqrt(b*b-a*c));
        if(t>0&&t<first&&oy+dy*t>y+.3&&oy+dy*t<y+h+.22)first=t;
      }
    }
    const steps=Math.ceil(length*.88);
    let prevX=floor(ox/3),prevZ=floor(oz/3);
    for(let s=0;s<=steps&&s<=first*steps+1;s++){
      const u=s/max(steps,1),ix=floor((ox+u*dx)/3),iz=floor((oz+u*dz)/3);
      const cell=ix*1024+iz;
      if(cell===prior)continue;
      if(ix!==prevX&&iz!==prevZ){
        testBucket(ix*1024+prevZ);testBucket(prevX*1024+iz);
      }
      testBucket(cell);
      prior=cell;prevX=ix;prevZ=iz;
    }
    return first===1 ? 1 : max(0,(first*length-.27)/max(.001,length));
  }
  return cast;
}
function clearLens(eye){
  const v=view,zoom=v.zoom;
  if(v.tracking>.003){
    // The chart and the viewing orbit share a camera but have distinct centers.
    // In an orbit the subject, not the traveler, must stay in front of the lens.
    v.clearance=1;
    if(terrain.open&&v.tracking>.9){
      const f=mateFocus();
      const t=model.castCamera(f,eye);
      if(t<1)eye=blend(f,eye,max(.17,t));
      const w=terrain;
      if(walkCell(w,eye[0],eye[2])>=0)eye[1]=max(eye[1],fieldHeight(w,eye[0],eye[2])+.09);
    }
    return {eye,zoom,fp:v.fp};
  }
  const anchor=[hero.p[0],hero.visualY+1.65,hero.p[2]];
  const dt=clamp(clock-(v.lastLens??clock),0,.12);
  v.lastLens=clock;
  let wanted=1;
  if(zoom>.68&&zoom<25&&v.blend<.82){
    wanted=model.castCamera(anchor,eye);
    wanted=mix(wanted,1,max(ease(12,25,zoom),ease(.25,.81,v.blend)));
  }
  v.clearance=min(wanted,mix(v.clearance??1,wanted,1-exp(-dt*4.8)));
  const fraction=v.clearance;
  return {eye:blend(anchor,eye,fraction),zoom:zoom*fraction,fp:max(v.fp,1-ease(.62,1.69,zoom*fraction))};
}

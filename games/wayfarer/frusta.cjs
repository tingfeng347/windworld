// Compare the actual draw ranges against an independent homogeneous-plane
// test on the packed vertices. A single potentially visible triangle in a
// skipped region, an out-of-order draw or an unskinned joint fails the run.
const fs=require('node:fs'),path=require('node:path'),vm=require('node:vm');
const assert=require('node:assert/strict');
const {sin,cos,hypot,abs,min,max,PI}=Math;
const cull={sin,cos,hypot,abs,min,max};
vm.runInNewContext(fs.readFileSync(path.join(__dirname,'batches.js'),'utf8'),cull);
// Sample the exported surfaces at three wide intersections. Testing only
// the navigable centre lines will miss a hole at the edge of a landing.
function checkJunction(pos,indices,end,materials,region){
  const [label,x0,z0,w,h,step,lo,hi,ground,road]=[
    ['snow pass',-.35,61.2,29,19,.05,16.65,17.1,materials.Snow,materials.Track],
    ['forest entrance',-5.02,55.65,14,11,.04,2.9,3.15,materials.Moss,materials.Mud],
    ['south gate',-8.05,56.8,12,11,.05,5.65,6.12,materials.Sand,materials.Steps],
  ][region];
  const height=new Float32Array(w*h);
  const p=(i,k)=>pos[i+k]/128-256;
  for(let t=0;t<end;t+=3){
    const a=6*indices[t],b=6*indices[t+1],c=6*indices[t+2];
    const m=pos[a+3]&255;
    if((pos[a+5]>>8)!==0||(m!==ground&&m!==road&&m!==materials.Verge))continue;
    const ax=p(a,0),bx=p(b,0),cx=p(c,0);
    if(min(ax,bx,cx)>x0+(w-1)*step||max(ax,bx,cx)<x0)continue;
    const az=p(a,2),bz=p(b,2),cz=p(c,2);
    if(min(az,bz,cz)>z0+(h-1)*step||max(az,bz,cz)<z0)continue;
    const det=(bx-ax)*(cz-az)-(bz-az)*(cx-ax);
    if(abs(det)<1e-9)continue;
    for(let i=0;i<height.length;i++){
      const x=x0+(i%w)*step-ax,z=z0+Math.floor(i/w)*step-az;
      const s=(x*(cz-az)-z*(cx-ax))/det,r=((bx-ax)*z-(bz-az)*x)/det;
      if(min(s,r,1-s-r)<-1e-8)continue;
      height[i]=max(height[i],(1-s-r)*p(a,1)+s*p(b,1)+r*p(c,1));
    }
  }
  assert(height.every(y=>y>lo&&y<hi),'gap or ledge at '+label);
  console.log(height.length+' '+label+' samples above the cliff');
}
function auditTerrain(root,worlds,materials){
  let nViews=0,nFaces=0,nRejected=0,nModels=0;
  for(const [i,world] of worlds.entries())for(const prefix of ['','field','hall']){
    const w=prefix==='hall'?world.inner:prefix==='field'?world.field:world;
    const file=fs.readFileSync(path.join(root,prefix+i+'.mesh'));
    const bytes=file.buffer.slice(file.byteOffset,file.byteOffset+file.byteLength);
    const count=new DataView(bytes).getUint32(0,true),split=4+count*12;
    const end=w.batches[0]?.at??(bytes.byteLength-split)/4;
    const pos=new Uint16Array(bytes,4,count*6);
    const indices=new Uint32Array(bytes,split);
    if(!prefix&&i<3)checkJunction(pos,indices,end,materials,i);
    const tags=new Set();
    let last=end;
    for(const batch of w.batches){
      function verify(tag,at,n){
        assert(!tags.has(tag)&&tag>=0&&tag<64);
        assert.equal(at,last);last=at+n;
        assert(n%3===0&&n>0&&last<=indices.length);
        tags.add(tag);
        for(let t=at;t<last;t++)if((pos[6*indices[t]+5]>>8)!==192+tag)
          assert.fail('instance material points to another placement range');
        nModels++;
      }
      verify(batch.id,batch.at,batch.n);
      if(batch.far){
        verify(...batch.far);
        assert(batch.far[2]<batch.n&&batch.far[3]>0,'invalid distant model '+batch.id);
      }
    }
    assert.equal(last,indices.length);
    if(w.inside)continue;
    const chunks=cull.partitionTerrain(bytes,split,end);
    const flags=new Uint8Array(count),out={runs:[]};
    // Including the narrow portrait lens and wide water reflection.
    for(let f=0;f<28;f++){
      const mirror=f%2===1,table=f%7===0;
      const p=w.sites[(f*11)%w.sites.length].p;
      const yaw=f*2.4,angle=table?1.16:.23+.49*cos(f*1.78);
      const v=sin(angle),k=cos(angle),c=cos(yaw),s=sin(yaw);
      const zoom=table?123:6+6*sin(f*1.36),r=mirror?-1:1;
      const x=p[0]-s*k*zoom,y=mirror?2*w.sea-p[1]-1.6-v*zoom:p[1]+1.6+v*zoom,z=p[2]+c*k*zoom;
      const q=1.51+.81*sin(f*1.76),h=q*[.5625,1.81,.76,1][f%4];
      const cam=[x,y,z,0,c,0,s,h,s*v,r*k,-c*v,q,s*k,-r*v,-c*k];
      cam[46]=w.sea;
      cull.selectTerrain(chunks,cam,out,mirror);
      const {runs}=out;
      let cursor=0,total=0;
      // A moving flag can leave its bind box by .35 m in Z, .109 m
      // vertically. Use an enlarged sphere and test both map endpoints.
      const padH=.37*hypot(h,1),padV=.37*hypot(q,1);
      for(let t=0;t<count;t++){
        const a=6*t,j=pos[a+5]>>8;
        if(j!==0&&j!==126){flags[t]=128;continue}
        const dx=pos[a]/128-256-x,dz=pos[a+2]/128-256-z;
        const py=pos[a+1]/128-256;
        const across=(c*dx+s*dz)*h,forward=s*dx-c*dz;
        let bits=63;
        for(let step=0;step<1+Number(py<0);step++){
          const dy=(step?0:py)-y,d=k*forward-r*v*dy;
          const vertical=(v*forward+r*k*dy)*q;
          bits&=(d<.1-.37?1:0)|(across< -d-padH?2:0)|(across>d+padH?4:0)|
            (vertical< -d-padV?8:0)|(vertical>d+padV?16:0)|(mirror&&dy+y<w.sea-.37?32:0);
        }
        flags[t]=bits;
      }
      for(let a=0;a<=runs.length;a+=3){
        const start=runs[a]??end,n=runs[a+1]??0;
        assert(start>=cursor&&start%3===0&&n%3===0&&start+n<=end);
        for(let t=cursor;t<start;t+=3){
          const code=flags[indices[t]]&flags[indices[t+1]]&flags[indices[t+2]]&63;
          if(!code)assert.fail('unsafe cull '+prefix+i+' view '+f+' index '+t);
        }
        if(runs[a+2])for(let t=start;t<start+n;t++)if(flags[indices[t]]===128)
          assert.fail('animated vertex in static pass '+t);
        cursor=start+n;total+=n;
      }
      assert.equal(total,out.count);
      nViews++;nFaces+=end/3;nRejected+=(end-total)/3;
    }
  }
  assert(nRejected>0&&nRejected<nFaces);
  console.log(nViews+' main/mirror frusta, '+nRejected+' of '+nFaces+' triangle tests rejected, '+nModels+' near/distant model ranges');
}
module.exports=auditTerrain;

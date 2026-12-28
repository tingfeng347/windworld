// Deterministic culling test. Exercise the actual game function with a CPU
// buffer that preserves the tail after a partial write, as WebGPU does.
'use strict';
const fs=require('node:fs'),path=require('node:path'),assert=require('node:assert/strict');
function placementCheck(file=path.join(__dirname,'batches.js')){
  const source=fs.readFileSync(file,'utf8');
  const buffers=[];
  function upload(array){
    const data=array.slice(),writes=[];
    const b={data,writes,write(input){
      assert(!b.destroyed);assert(input.length<=data.length&&input.length%8===0);
      data.set(input);writes.push(input.length/8);
    },destroy(){assert(!b.destroyed);b.destroyed=true}};
    buffers.push(b);return b;
  }
  const method=new Function('upload',
    'const {sin,cos,hypot,min,max,abs}=Math;let realMix=1,photo=null,fidelity=1,screenH=600,rows=256;\n'+
    source+'\nreturn {compileBatches,set:(m,p,f)=>{realMix=m;photo=p;fidelity=f}};')(upload);
  const items=[[-1,4],[1,4],[29,4],[31,4],[0,24],[30,24]].map(([x,z],i)=>[x,0,z,0,1,1,.5+i/10,i===1?126:0]);
  const world={inside:true,batches:[{id:0,at:0,n:6,mid:[0,0,0],r:.5,far:[1,6,3,50],objects:items}]};
  const make=()=>method.compileBatches(world,new ArrayBuffer(4),4);
  const model=make();
  const camera=new Float32Array(48);
  camera[4]=camera[7]=camera[9]=camera[11]=camera[14]=1;
  camera[41]=300;camera[46]=-.1;
  assert.equal(buffers.length,2); // No mirror yet.
  const main=buffers[1],count=()=>main.writes.length;
  function expect(mirror,near,far){
    model.cull(camera,mirror);
    const b=buffers[mirror?2:1],group=model.groups[0],data=b.data;
    assert.equal(group[mirror?'reflected':'visible'],near.length);
    assert.equal(group[mirror?'echoes':'coarse'],far.length);
    const verify=(first,list)=>list.forEach((item,i)=>{
      const k=(first+i)*8;
      assert.deepEqual(data.slice(k,k+8),new Float32Array(items[item]));
    });
    verify(data[0],near);verify(data[8],far);
  }
  expect(false,[0,1],[4]);
  const initial=count();
  for(let i=0;i<4;i++){camera[3]++;expect(false,[0,1],[4])}
  assert.equal(count(),initial);
  camera[0]=.02;
  expect(false,[0,1],[4]);
  assert.equal(count(),initial,'no new transforms for a tiny camera movement');
  camera[0]=30;
  expect(true,[],[5,3,2]);
  camera[41]=600;expect(true,[2,3],[5]);
  assert.equal(buffers.length,3);
  expect(false,[2,3],[5]);
  assert(count()>initial,'same counts can refer to different instances');
  const mirror=buffers[2].data.slice();
  camera[0]=0;
  expect(false,[0,1],[4]);
  assert.deepEqual(buffers[2].data,mirror);
  camera[29]=1;expect(false,[0],[4]);
  camera[29]=0;expect(false,[0,1],[4]);
  method.set(1,true,1);expect(false,[0,1,4],[]);
  method.set(1,false,2);expect(false,[0,1,4],[]);
  method.set(1,false,1);expect(false,[0,1],[4]);
  method.set(0,false,1);expect(false,[0,1,4],[]);
  method.set(1,false,1);expect(false,[0,1],[4]);
  camera[46]=1;expect(true,[],[]);
  camera[46]=-.1;expect(true,[0,1],[4]);
  assert(main.writes.some(n=>n<main.data.length/8),'expected at least one prefix upload');
  model.destroy();make().destroy();
  assert(buffers.every(b=>b.destroyed));
  console.log('OK placement order, partial writes, static camera, reflections, survey, style and photo changes');
}
module.exports=placementCheck;
if(require.main===module)placementCheck(process.argv[2]);

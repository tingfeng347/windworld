// Exercise the WebGL scheduler with deterministic completion order and faults.
// A present marker must never wait on the CPU or outlive a replacement device.
const fs=require('node:fs'),path=require('node:path'),vm=require('node:vm'),assert=require('node:assert/strict');

module.exports=function checkFrameQueue(){
  let now=0,lost=false,failure=false,poll=0;
  const live=new Set();
  const ctx={performance:{now:()=>now}};
  vm.runInNewContext(fs.readFileSync(path.join(__dirname,'windgl.js'),'utf8'),ctx);
  const gl={
    SYNC_GPU_COMMANDS_COMPLETE:1,CONDITION_SATISFIED:2,ALREADY_SIGNALED:3,TIMEOUT_EXPIRED:4,WAIT_FAILED:5,
    isContextLost(){return lost},
    fenceSync(which,flags){
      assert.equal(which,1);assert.equal(flags,0);
      if(failure)return null;
      const sync={state:this.TIMEOUT_EXPIRED};
      live.add(sync);return sync;
    },
    deleteSync(sync){assert(live.delete(sync))},
    clientWaitSync(sync,flags,timeout){
      assert(live.has(sync));assert.equal(flags,0);assert.equal(timeout,0);
      poll++;return lost?this.WAIT_FAILED:sync.state;
    }
  };
  const queue=()=>ctx.windGLQueue(gl);
  const q=queue();
  assert.equal(q.outstanding(),0);
  for(let i=0;i<21;i++){
    q.submitted();
    now+=15;
    if(i>=2)live.values().next().value.state=i%2?gl.ALREADY_SIGNALED:gl.CONDITION_SATISFIED;
    assert.equal(q.outstanding(),Math.min(2,i+1));
    assert.equal(q.limit,3);
  }
  q.submitted();
  assert.equal(q.outstanding(),3);assert.equal(q.limit,2);
  const prior=poll;
  for(let i=0;i<6;i++)assert.equal(q.outstanding(),3);
  assert.equal(poll,prior+6);
  // Direct title -> gameplay transitions can submit outside the RAF guard.
  q.submitted();assert.equal(live.size,3);
  for(const f of live)f.state=gl.ALREADY_SIGNALED;
  assert.equal(q.outstanding(),0);assert.equal(live.size,0);
  assert.equal(q.limit,2);
  for(const fault of ['timeout','wait','create','context']){
    const r=queue();
    assert.equal(r.limit,3);
    r.submitted();
    if(fault==='create')failure=true;
    r.submitted();
    if(fault==='timeout')now+=8001;
    if(fault==='wait')live.values().next().value.state=gl.WAIT_FAILED;
    lost=fault==='context';
    assert.equal(r.outstanding(),0);
    if(lost)live.clear();
    assert.equal(live.size,0);lost=failure=false;
    r.submitted();assert.equal(live.size,0);
  }
  console.log('WebGL frame pacing, ordered completion, resume, timeout, sync and context loss');
};

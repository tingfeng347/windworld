// Compare the geometry actually shipped in the player to the unfiltered
// CPU buffers, not just to a second encoding of the data.
const {readFileSync:read}=require('node:fs');
const assert=require('node:assert/strict');
const {gunzipSync}=require('node:zlib');
const path=require('node:path'),vm=require('node:vm');
function checkMapProjection(bytes,worlds){
  const chart=read(path.join(__dirname,'chart.js'),'utf8');
  const game=read(path.join(__dirname,'game.js'),'utf8');
  const env=vm.createContext({bytes,worlds,assert,console});
  vm.runInContext(game.slice(0,game.indexOf('const names='))+chart+`
    const split=4+new Uint32Array(bytes)[0]*12;
    chartGPU={land:chartRelief(bytes,split)};
    for(const [width,height] of [[1400,848],[390,844],[844,390],[320,568],[768,1024],[768,777],[568,320]]){
      globalThis.innerWidth=width;globalThis.innerHeight=height;
      const s={focus:0,zoom:1,yaw:0,pitch:skyLayout().angle,last:0,pan:[0,0]};
      for(const [yaw,pitch] of [[0,s.pitch],[.55,1.25],[-1.57,1.27],[3.14159,1.4]]){
        const c=chartCamera({...s,yaw,pitch});
        assert.equal(chartIsland(c,c.cx,c.cy),-1,'decorative compass should not travel');
        for(const [i,w] of worlds.entries()){
          for(const site of w.sites){
            const [x,y]=projectChart(c,chartInWorld(i,site.p));
            assert.equal(chartIsland(c,x,y),i,'island at '+site.name+' in '+width+'x'+height+' yaw '+yaw);
          }
        }
      }
    }
  `,env);
}
async function packingCheck(dir,game){
  const source=read(path.join(__dirname,'packing.js'),'utf8');
  const decode=vm.runInNewContext(source+'\nunpackGeometry;');
  const fallback=vm.runInNewContext('Uint8Array.fromBase64=undefined;\n'+source+'\nembeddedBytes;',{atob});
  for(const n of [0,1,2,3,255,256,4097]){
    const sample=Buffer.alloc(n);
    for(let i=0;i<n;i++)sample[i]=i&255;
    assert(Buffer.from(fallback(sample.toString('base64'))).equals(sample));
  }
  const html=read(game,'utf8');
  const marker="const lanternData='";
  const lampAt=html.indexOf(marker)+marker.length;
  const match=html.indexOf(',worlds=',lampAt);
  assert(lampAt>=marker.length&&match>lampAt,'Missing scene table');
  const map=JSON.parse(html.slice(match+8,html.indexOf(';\n',match)));
  const streams=[];
  for(const [i,w] of map.entries()){
    for(const [key,scene] of [[''+i,w],['hall'+i,w.inner],['field'+i,w.field]]){
      streams.push([key+' placements',scene.placements]);
      const original=JSON.parse(read(path.join(dir,key+'.json'),'utf8'));
      const decoded=JSON.parse(gunzipSync(Buffer.from(scene.placements,'base64')));
      assert.deepEqual(decoded,original.batches,'placement mismatch in '+key);
      assert.equal(scene.batches,undefined,'duplicated placement data in '+key);
    }
  }
  const all=[['lantern',html.slice(lampAt,html.indexOf("'",lampAt))]];
  for(const [i,w] of map.entries())all.push([''+i,w.packed],['hall'+i,w.inner.packed],['field'+i,w.field.packed]);
  const parade=html.match(/const paradeData='([^']+)'/);
  assert(parade,'parade geometry missing');
  all.push(['parade',parade[1]]);
  const chart=html.match(/const chartData='([^']+)'/);
  assert(chart,'chart geometry missing');
  all.push(['chart',chart[1]]);
  assert.equal(all.length,15);
  let total=0,packed=0;
  for(const [name,text] of all){
    const raw=read(path.join(dir,name+'.mesh'));
    const sourceBytes=Buffer.from(text,'base64');
    assert(Buffer.from(fallback(text)).equals(sourceBytes),name+' fallback decoder');
    const stream=gunzipSync(sourceBytes);
    const bytes=stream.buffer.slice(stream.byteOffset,stream.byteOffset+stream.byteLength);
    const decoded=Buffer.from(decode(bytes));
    assert(decoded.equals(raw),name+' differs in the shipping HTML');
    if(name==='chart'){
      checkMapProjection(decoded.buffer.slice(decoded.byteOffset,decoded.byteOffset+decoded.byteLength),map);
      const vertices=decoded.readUInt32LE(0);
      const anchors=new Map();
      for(let j=0;j<vertices;j++){
        const k=4+j*12,tag=decoded[k+11],island=tag%4,id=(tag>>2)-1;
        if(id<0||id>=30)continue;
        const a=anchors.get(tag)||[0,0,0,0];
        for(let i=0;i<3;i++)a[i]+=(decoded.readUInt16LE(k+2*i)-32768)/128;
        a[3]++;anchors.set(tag,a);
        assert.ok(map[island].sites[id]);
      }
      assert.equal(anchors.size,map.reduce((total,w)=>total+w.sites.length,0));
      for(const [tag,a] of anchors){
        const p=map[tag%4].sites[(tag>>2)-1].p;
        const gap=Math.hypot(a[0]/a[3]-p[0],a[2]/a[3]-p[2]);
        assert.ok(gap<.35&&a[1]/a[3]>p[1]&&a[1]/a[3]-p[1]<2,'chart marker off the route '+tag);
      }
      console.log(anchors.size,'three-dimensional chart stations match the local maps');
    }
    total+=raw.length;packed+=text.length;
  }
  assert.throws(()=>decode(new ArrayBuffer(24)));
  assert.throws(()=>decode(new ArrayBuffer(32)));
  const fake=Uint32Array.of(0x31505757,1,0,0,0,1,0,0);
  assert.throws(()=>decode(fake.buffer));
  const small=new Uint8Array(27);
  new Uint32Array(small.buffer,0,3).set([0x32505757,1,3]);
  assert.equal(decode(small.buffer).byteLength,28);
  small[24]=1;
  assert.throws(()=>decode(small.buffer),/索引/);
  small[24]=128;
  assert.throws(()=>decode(small.buffer),/不完整/);
  const extra=new Uint8Array(31);
  extra.set(small);
  assert.equal(decode(extra.buffer).byteLength,28);
  extra[24]=0;
  assert.throws(()=>decode(extra.buffer),/不完整/);
  assert.throws(()=>decode(extra.buffer.slice(0,30)),/格式/);
  // Cross signed byte limits in both directions. The two long edges are
  // in little-endian byte planes, independently of the short edge stream.
  const n=256;
  const limits=new Uint8Array(12+12*n+6+2*4);
  new Uint32Array(limits.buffer,0,3).set([0x32505757,n,6]);
  limits.set([1,2,255],12);
  limits[12+n+2]=255;
  limits.set([127,128,129,128,1,255,128,128,0,255,0,255,0,255],12+12*n);
  const words=new Uint32Array(decode(limits.buffer));
  assert.deepEqual([words[1],words[4],words[7]],[65535,0,32768]);
  assert.deepEqual(Array.from(words.slice(1+3*n)),[127,255,128,0,1,0]);
  console.log('Bit-identical meshes',all.length,'bytes',total,'base64 bytes',packed);
  // Include animation and the compressed GL stages, not only geometry.
  const inflate=vm.runInNewContext(source+'\ninflate;',{
    atob,DecompressionStream,ReadableStream,Response,Uint8Array,DataView
  });
  streams.push(...all,['gait',html.match(/const gaitData='([^']+)'/)[1]],
    ['GL stages',html.match(/const glPayload='([^']+)'/)[1]]);
  for(const [name,text] of streams){
    const original=gunzipSync(Buffer.from(text,'base64'));
    const output=Buffer.from(await inflate(text));
    assert(output.equals(original),name+' stream mismatch');
  }
  assert.equal(streams.length,29);
  await assert.rejects(inflate('AA=='));
  const broken=Buffer.from(streams[0][1],'base64');
  for(const n of [0,1,broken.readUInt32LE(broken.length-4)+1,0xffffffff]){
    broken.writeUInt32LE(n,broken.length-4);
    await assert.rejects(inflate(broken.toString('base64')));
  }
  console.log('Bit-identical embedded streams',streams.length,'and corrupt size rejection');
}
module.exports=packingCheck;
if(require.main===module)packingCheck(path.resolve(__dirname,'../../build/wayfarer'),
  process.argv[2]||path.resolve(__dirname,'../../out/wayfarer/index.html')).catch(e=>{console.error(e);process.exitCode=1});

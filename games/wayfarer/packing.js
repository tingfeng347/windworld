// The iterator form of Uint8Array.from expands a multi-megabyte string
// into individual characters on older engines. Copy into a single buffer.
function embeddedBytes(text){
  if(Uint8Array.fromBase64)return Uint8Array.fromBase64(text);
  const raw=atob(text),bytes=new Uint8Array(raw.length);
  for(let i=0;i<bytes.length;i++)bytes[i]=raw.charCodeAt(i);
  return bytes;
}
// Each built-in asset is one gzip member. Use its little-endian ISIZE
// to fill the final buffer directly. Do not allocate an unbounded buffer
// from the footer of a damaged page. Let the decoder check the checksum.
async function inflate(text){
  const bytes=embeddedBytes(text);
  if(bytes.length<18)throw Error('场景压缩包不完整');
  const size=new DataView(bytes.buffer,bytes.byteOffset+bytes.length-4,4).getUint32(0,true);
  const raw=new ReadableStream({start(c){c.enqueue(bytes);c.close()}});
  const stream=raw.pipeThrough(new DecompressionStream('gzip'));
  if(size>64*1024*1024)return new Response(stream).arrayBuffer();
  const data=new Uint8Array(size),reader=stream.getReader();
  let offset=0;
  for(;;){
    const {done,value}=await reader.read();
    if(done)break;
    if(offset+value.byteLength>size){
      await reader.cancel();
      throw Error('场景数据长度不正确');
    }
    data.set(value,offset);offset+=value.byteLength;
  }
  if(offset!==size)throw Error('场景压缩包不完整');
  return data.buffer;
}
// Inverse of scene.cpp's byte planes. The reference files retain the same
// word-aligned layout used by WebGPU and by the CPU's picking / camera code.
async function geometryBytes(text){
  return unpackGeometry(await inflate(text));
}
// Both streams are self-contained in the page. Parse instance transforms
// once per visited scene, including when graphics recovery wins a race.
async function worldBytes(w){
  if(w.batches)return geometryBytes(w.packed);
  const [mesh,records]=await Promise.all([geometryBytes(w.packed),inflate(w.placements)]);
  w.batches=JSON.parse(new TextDecoder().decode(records));
  w.placements=null;
  return mesh;
}
function unpackGeometry(buffer){
  if(buffer.byteLength<27)throw Error('场景文件不完整');
  const head=new Uint32Array(buffer,0,3);
  const n=head[1],m=head[2],extra=(buffer.byteLength-12-12*n-m)/4;
  if(head[0]!==0x32505757||!n||!m||m%3||!Number.isInteger(extra)||extra<0||extra>m)
    throw Error('场景数据格式不正确');
  const b=new Uint8Array(buffer,12);
  const words=new Uint32Array(1+n*3+m);
  words[0]=n;
  const signed=d=>(d>>>1)^-(d&1);
  let x=0,y=0,z=0,mat=0,tint=0,u=0,v=0,w=0,bone=0;
  for(let i=0,k=1;i<n;i++,k+=3){
    x=(x+signed(b[i]|(b[i+n]<<8)))&65535;
    y=(y+signed(b[i+2*n]|(b[i+3*n]<<8)))&65535;
    z=(z+signed(b[i+4*n]|(b[i+5*n]<<8)))&65535;
    mat=(mat+b[i+6*n])&255;tint=(tint+b[i+7*n])&255;
    u=(u+b[i+8*n])&255;v=(v+b[i+9*n])&255;w=(w+b[i+10*n])&255;bone=(bone+b[i+11*n])&255;
    words[k]=x|(y<<16);words[k+1]=z|(mat<<16)|(tint<<24);
    words[k+2]=u|(v<<8)|(w<<16)|(bone<<24);
  }
  let wide=12*n+m;
  for(let i=12*n,k=1+3*n,j=0;k<words.length;i++,k++){
    let d=(b[i]<<24)>>24;
    if(d===-128){
      d=b[wide]|(b[wide+extra]<<8)|(b[wide+2*extra]<<16)|(b[wide+3*extra]<<24);
      wide++;
    }
    j=(j+d)>>>0;
    if(j>=n)throw Error('场景三角形索引无效');
    words[k]=j;
  }
  if(wide!==12*n+m+extra)throw Error('场景文件不完整');
  return words.buffer;
}

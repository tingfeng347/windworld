// The same WindWorld render passes as web/webgl.js, adapted to this game's
// packed integer vertices, streaming instance lists, depth prepass and filters.
// Every shader here is made from the main WGSL program by glstages.py.
// Firefox and Chrome can keep different numbers of WebGL frames in flight.
// Observe the driver's queue instead of selecting a policy by browser name.
// Never block the input loop or start a separate timer to wait for the GPU.
function windGLQueue(gl){
  const signals=[];
  let enabled=true,limit=3;
  function disable(){
    enabled=false;
    if(!gl.isContextLost())for(const item of signals)gl.deleteSync(item.sync);
    signals.length=0;
  }
  function submitted(){
    if(!enabled)return;
    const sync=gl.fenceSync(gl.SYNC_GPU_COMMANDS_COMPLETE,0);
    if(!sync){disable();return}
    // The first frame of a resumed save can bypass the animation scheduler.
    // Newer fences also cover all the older commands on this context.
    if(signals.length===3)gl.deleteSync(signals.shift().sync);
    signals.push({sync,time:performance.now()});
  }
  function outstanding(){
    while(signals.length){
      const {sync,time}=signals[0];
      const state=gl.clientWaitSync(sync,0,0);
      if(state===gl.TIMEOUT_EXPIRED&&performance.now()-time<8000)break;
      if(state!==gl.ALREADY_SIGNALED&&state!==gl.CONDITION_SATISFIED){
        // Keep playing on a non-signalling driver. Recovery creates a new
        // queue, so a lost context cannot hold up the replacement renderer.
        disable();break;
      }
      gl.deleteSync(sync);signals.shift();
    }
    // Devices already paced by the compositor should retain that cadence.
    // Switch to two frames only when a fourth would have joined the queue.
    if(signals.length===3)limit=2;
    return signals.length;
  }
  return {submitted,outstanding,get limit(){return limit}};
}
async function openWindGL(){
  const gl=canvas.getContext('webgl2',{antialias:false,alpha:false,depth:false,stencil:false});
  if(!gl)throw Error('无法启动三维画面。请打开硬件加速，使用支持 WebGPU 或 WebGL 2 的浏览器。');
  if(!gl.getExtension('EXT_color_buffer_float')&&!gl.getExtension('EXT_color_buffer_half_float'))
    throw Error('此设备的 WebGL 2 不支持半浮点画面。请在支持 WebGPU 的设备上打开。');
  const {stages}=JSON.parse(new TextDecoder().decode(await inflate(glPayload)));
  canvas.addEventListener('webglcontextlost',lostWindGL);
  const maxSize=gl.getParameter(gl.MAX_TEXTURE_SIZE),target=gl.TEXTURE_2D;
  const formats=[null,gl.RGBA16F,gl.DEPTH_COMPONENT32F,gl.RGBA8,gl.RGBA8,gl.R8];
  const modes={1:gl.LESS,2:gl.GREATER,3:gl.ALWAYS,4:gl.LESS,coverage:gl.LESS,equal:gl.EQUAL,'less-equal':gl.LEQUAL};
  const noSurface=new Uint32Array(4);
  const queue=windGLQueue(gl);
  const fb=gl.createFramebuffer(),programs=new Map(),shaders=new Map(),samplers=new Map();
  gl.pixelStorei(gl.UNPACK_ALIGNMENT,1);
  gl.blendFunc(gl.ONE,gl.ONE);
  let masked=false,validate=true,canRecord=true;
  function texture(width,height,format){
    if(width>maxSize||height>maxSize)throw Error('纹理尺寸过大，请降低画质。');
    const handle=gl.createTexture();
    if(!handle&&format===gl.RGBA16UI)return null;
    gl.bindTexture(target,handle);gl.texStorage2D(target,1,format,width,height);
    const texture={width,height,format,destroy:()=>gl.deleteTexture(handle)};
    return {handle,width,height,format,texture};
  }
  function vectorTexture(size,packed=false){
    // A vertex comprises three exact uint32 words. Reinterpreting the top
    // bytes as float would turn some legal joint/material codes into NaNs.
    const stride=packed?3:4,cells=size/(4*stride);
    if(!Number.isInteger(cells))throw Error('三维顶点缓冲区没有对齐');
    const height=max(1,Math.ceil(cells/min(maxSize,2048))),width=max(1,Math.ceil(cells/height));
    const storage=texture(width,height,packed?gl.RGB32UI:gl.RGBA32F);
    const Words=packed?Uint32Array:Float32Array;
    let fresh=true;
    const format=packed?gl.RGB_INTEGER:gl.RGBA,type=packed?gl.UNSIGNED_INT:gl.FLOAT;
    return {storage,destroy:storage.texture.destroy,write(bytes){
      if(bytes.byteLength>size||bytes.byteLength%(4*stride))throw Error('三维顶点数据不完整');
      const data=new Words(bytes.buffer,bytes.byteOffset,bytes.byteLength/4);
      gl.bindTexture(target,storage.handle);
      if(fresh){
        // A partial first upload otherwise makes the browser zero the entire
        // texture. Mesh indices follow the vertices in the same asset. Its
        // unused last texels may overlap that tail without copying the mesh.
        const count=width*height*stride;
        let full=data;
        if(data.length<count){
          if(packed&&bytes.byteLength===size&&bytes.byteOffset+4*count<=bytes.buffer.byteLength)
            full=new Words(bytes.buffer,bytes.byteOffset,count);
          else{full=new Words(count);full.set(data)}
        }
        gl.texSubImage2D(target,0,0,0,width,height,format,type,full);
        fresh=false;return;
      }
      const n=data.length/stride,rows=floor(n/width);
      if(rows)gl.texSubImage2D(target,0,0,0,width,rows,format,type,data);
      if(n%width)gl.texSubImage2D(target,0,0,rows,n%width,1,format,type,data,rows*width*stride);
    }};
  }
  function buffer(type,size){
    if(type==='STORAGE')return vectorTexture(size);
    const handle=gl.createBuffer();
    const binding=type==='INDEX'?gl.ELEMENT_ARRAY_BUFFER:gl.UNIFORM_BUFFER;
    return {handle,destroy:()=>gl.deleteBuffer(handle),write(bytes){
      gl.bindBuffer(binding,handle);
      gl.bufferData(binding,bytes,type==='INDEX'?gl.STATIC_DRAW:gl.DYNAMIC_DRAW);
    }};
  }
  function sampler(id){
    if(!samplers.has(id)){
      const s=gl.createSampler(),wrap=id===5?gl.REPEAT:gl.CLAMP_TO_EDGE;
      gl.samplerParameteri(s,gl.TEXTURE_WRAP_S,wrap);
      gl.samplerParameteri(s,gl.TEXTURE_WRAP_T,wrap);
      const filter=id?gl.LINEAR:gl.NEAREST;
      gl.samplerParameteri(s,gl.TEXTURE_MAG_FILTER,filter);
      gl.samplerParameteri(s,gl.TEXTURE_MIN_FILTER,filter);
      if(id===6)gl.samplerParameteri(s,gl.TEXTURE_COMPARE_MODE,gl.COMPARE_REF_TO_TEXTURE);
      samplers.set(id,s);
    }
    return samplers.get(id);
  }
  function stage(name,type){
    if(shaders.has(name))return shaders.get(name);
    const handle=gl.createShader(type);
    if(!handle)return null;
    gl.shaderSource(handle,name?stages[name].code:'#version 300 es\nvoid main(){}');
    gl.compileShader(handle);shaders.set(name,handle);return handle;
  }
  function pipeline(vertex,fragment,optional=false){
    const key=vertex+'/'+fragment;
    if(programs.has(key))return programs.get(key);
    const program=gl.createProgram();
    const a=stage(vertex,gl.VERTEX_SHADER),b=stage(fragment,gl.FRAGMENT_SHADER);
    if(!program||!a||!b){
      if(program)gl.deleteProgram(program);
      if(optional)return null;
      throw Error('WebGL 2 无法创建着色程序，请降低画质。');
    }
    gl.attachShader(program,a);gl.attachShader(program,b);gl.linkProgram(program);
    if(!gl.getProgramParameter(program,gl.LINK_STATUS)){
      if(optional){gl.deleteProgram(program);return null}
      const log=[gl.getShaderInfoLog(a),gl.getShaderInfoLog(b),gl.getProgramInfoLog(program)].filter(Boolean).join(' ');
      throw Error('WebGL 2 '+key+' '+log.slice(0,520));
    }
    gl.useProgram(program);
    const textures=[],blocks=new Map();
    for(const name of [vertex,fragment].filter(Boolean)){
      for(const [symbol,slot] of Object.entries(stages[name].blocks)){
        const i=gl.getUniformBlockIndex(program,symbol);
        if(i===gl.INVALID_INDEX)continue;
        if(!blocks.has(slot))blocks.set(slot,blocks.size);
        gl.uniformBlockBinding(program,i,blocks.get(slot));
      }
      for(const [symbol,binding] of Object.entries(stages[name].textures)){
        const loc=gl.getUniformLocation(program,symbol);
        if(loc===null)continue;
        gl.uniform1i(loc,textures.length);
        textures.push(binding);
      }
    }
    validate=true;
    const result={program,textures,blocks};programs.set(key,result);return result;
  }
  function setMask(value){
    if(masked===value)return;
    masked=value;gl.colorMask(!value,!value,!value,!value);
  }
  function check(force=false){
    if(!validate&&!force)return;
    validate=false;
    const code=gl.getError();
    if(code!==gl.NO_ERROR&&code!==gl.CONTEXT_LOST_WEBGL)throw Error('WebGL 2 无法绘制场景 ('+code+')。');
  }
  function attach(color,depth){
    gl.framebufferTexture2D(gl.FRAMEBUFFER,gl.COLOR_ATTACHMENT0,target,color?.handle||null,0);
    gl.framebufferTexture2D(gl.FRAMEBUFFER,gl.DEPTH_ATTACHMENT,target,depth?.handle||null,0);
    gl.drawBuffers([color?gl.COLOR_ATTACHMENT0:gl.NONE]);
  }
  function renderTexture(w,h,layers,levels,type,pairedDepth){
    if(type!==6)return texture(w,h,formats[type]);
    if(!canRecord||gl.isContextLost())return null;
    // Validate the actual integer color + depth pair only on allocation.
    // Never absorb errors from earlier, required uploads into the fallback.
    check(true);
    const map=texture(w,h,gl.RGBA16UI);
    if(map){
      gl.bindFramebuffer(gl.FRAMEBUFFER,fb);
      attach(map,pairedDepth);
      canRecord=gl.checkFramebufferStatus(gl.FRAMEBUFFER)===gl.FRAMEBUFFER_COMPLETE;
      attach(null,null);
      gl.bindFramebuffer(gl.FRAMEBUFFER,null);
      // Both animated geometry and static terrain must be able to write
      // the integer target. Link every combination before using the path.
      if(canRecord)canRecord=!!(pipeline('geometry','recordSurface',true)&&
        pipeline('landscape','recordSurface',true)&&pipeline('screen','lightSurface',true));
    }
    validate=true;
    if(gl.getError()===gl.NO_ERROR&&map&&canRecord)return map;
    // The original two geometry passes remain available for this context.
    // A restored context starts with a new capability check.
    map?.texture.destroy();canRecord=false;
    return null;
  }
  return {
    gl,maxSize,buffer,texture:renderTexture,
    vertexData(bytes){const t=vectorTexture(bytes.byteLength,true);t.write(bytes);return t},
    upload(t,bytes){
      gl.bindTexture(target,t.handle);
      gl.texSubImage2D(target,0,0,0,t.width,t.height,t.format===gl.R8?gl.RED:gl.RGBA,gl.UNSIGNED_BYTE,bytes);
    },
    begin(){gl.bindFramebuffer(gl.FRAMEBUFFER,fb)},
    pass(color,depth,keep,clear,present){
      if(present){
        // The six final WGSL passes already translate the canvas origin.
        // A screen pass is always the last draw before submit().
        gl.bindFramebuffer(gl.FRAMEBUFFER,null);
        gl.viewport(0,0,canvas.width,canvas.height);
        setMask(false);gl.clear(gl.COLOR_BUFFER_BIT);
        return;
      }
      const [t]=color||depth;
      gl.viewport(0,0,t.width,t.height);
      attach(color?.[0],depth?.[0]);
      if(depth&&!keep){gl.depthMask(true);gl.clearDepth(clear)}
      setMask(false);
      const integer=color&&t.format===gl.RGBA16UI;
      if(integer)gl.clearBufferuiv(gl.COLOR,0,noSurface);
      gl.clear((color&&!integer?gl.COLOR_BUFFER_BIT:0)|(depth&&!keep?gl.DEPTH_BUFFER_BIT:0));
    },
    draw([,vertex,fragment,depth,additive,strip,count,instances,first],indices,bindings){
      const {program,textures,blocks}=pipeline(vertex,fragment);
      gl.useProgram(program);
      const slots=[];
      for(const binding of bindings)slots[binding[0]]=binding;
      for(const [slot,point] of blocks)gl.bindBufferBase(gl.UNIFORM_BUFFER,point,slots[slot][1].handle);
      textures.forEach(([slot,filter],i)=>{
        if(!slots[slot])throw Error(vertex+'/'+fragment+' 缺少纹理 '+slot);
        const [,storage,view]=slots[slot],t=storage?storage.storage:view[0];
        gl.activeTexture(gl.TEXTURE0+i);
        gl.bindTexture(target,t.handle);gl.bindSampler(i,sampler(filter));
      });
      setMask(depth==='coverage');
      if(depth){
        gl.enable(gl.DEPTH_TEST);gl.depthFunc(modes[depth]);gl.depthMask(depth!==4&&depth!=='equal');
      }else gl.disable(gl.DEPTH_TEST);
      if(additive)gl.enable(gl.BLEND);else gl.disable(gl.BLEND);
      const mode=strip?gl.TRIANGLE_STRIP:gl.TRIANGLES;
      if(indices){
        gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER,indices.handle);
        gl.drawElementsInstanced(mode,count,gl.UNSIGNED_INT,first*4,instances);
      }else gl.drawArraysInstanced(mode,first,count,instances);
    },
    end(){},
    queue,
    submit(){check();queue.submitted();return Promise.resolve()}
  };
}
function vertexUpload(bytes){
  return gpu.vertexData?gpu.vertexData(bytes):upload(bytes);
}
function lostWindGL(e){
  e.preventDefault();
  if(dead||reconnecting)return;
  const restored=new Promise(resolve=>canvas.addEventListener('webglcontextrestored',resolve,{once:true}));
  reconnecting=resumeGraphics(restored).catch(fail).finally(()=>{reconnecting=null});
}

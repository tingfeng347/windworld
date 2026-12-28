// A matched pair always comes from a single simulation step. Pause the game
// clock, change only the shading pass and compare the camera uniforms.
'use strict';
const fs=require('node:fs'),path=require('node:path'),assert=require('node:assert/strict');
const {createHash}=require('node:crypto');
const {pathToFileURL}=require('node:url');
const {shots,circuits,director}=require('./showcase.cjs');
const root=path.resolve(__dirname,'../..'),build=path.join(root,'build/wayfarer');
const {chromium}=require(require.resolve('playwright-core',{paths:[build,__dirname]}));
const args=process.argv.slice(2);
const option=(s,v)=>args.includes(s)?args[args.indexOf(s)+1]:v;
const folder=path.resolve(option('--out',path.join(build,'gallery')));
const game=path.resolve(option('--file',path.join(root,'out/wayfarer/index.html')));
const width=Number(option('--width','1920')),height=width*9/16;
const digest=b=>createHash('sha256').update(b).digest('hex');
const regions=['星落雪岭','灯芯古森','日轮古城','云帆群岛'];
const spreads=[
  [['snow','风雪垭口',.35],['atlas0','雪岭舆图',0],['rail','雪谷缆车',.45],['hart','衔星鹿',.51],
    ['ice','冰脉回廊',.63],['iceberg','冰拱之下',.64],['fox','雪原里的向导',.61],['aji','守邮人　阿霁',.40],
    ['wax','雪线邮局',.57],['chimes','双铃坡',.57],['eaves','晚钟亭',.103],
    ['fold-heron','雪岭归鹤',.72],['courier','信羽夜航',.82]],
  [['pond','蛙鸣池',.32],['atlas1','古森舆图',0],['leaf','借风浮叶',.45],['moth','灯芯月蛾',.33],
    ['library','树心书库',.54],['lotus','青莲林泽',.36],['kingfisher','翠鸟',.59],['heqing','茶娘　禾青',.44],
    ['porcelain','沏一盏春茶',.42],['trellis','垂花架',.527],['bower','落萤楼',.38],
    ['fold-lotus','萤火莲灯',.75],['glass','月下睡莲',.88]],
  [['market','靛蓝集市',.56],['atlas2','古城舆图',0],['carpet','逐日飞毯',.25],['sun','衔日鸟',.54],
    ['clock','漏刻水宫',.62],['fountain','水花广场',.63],['calico','三花猫',.61],['tuya','织工　图雅',.43],
    ['silk','蓝花染坊',.55],['arcade','雁尾廊',.44],['wheel','引月水车',.372],
    ['fold-carp','逐月锦鲤',.75],['dome','釉坊阶前',.69]],
  [['crane','风帆渡',.54],['atlas3','群岛舆图',0],['mill','长风花坡',.56],['whale','渡云鲸',.53],
    ['skiff','悬帆船坞',.43],['balloon','金盏坡',.23],['hare','山兔',.32],['maidong','磨坊主　麦冬',.43],
    ['grain','麦穗风磨',.59],['port','拂云港',.41],['streamers','缎带坪',.45],
    ['fold-manta','裁云风鳐',.976],['sky','四境同辉',.43]]
];
const wanted=new Map(spreads.flatMap((ss,i)=>ss.map(([id,title,at],slot)=>[id,{id,slot,title,at,i}])));
const file=(key,suffix)=>path.join(folder,key+'-'+suffix+'.webp');
const manifest=path.join(folder,'index.json');
async function capture(){
  assert(Number.isInteger(height)&&width>0);
  const browser=await chromium.launch({channel:'chrome',headless:true});
  const report={sha256:digest(fs.readFileSync(game)),regions,width,height,frames:[],errors:[]};
  try{
    // Editing one exposure shouldn't require another hundred GPU readbacks.
    // Advance every shot normally to preserve the story and animation clock.
    const cached=new Map();
    if(args.includes('--resume')&&fs.existsSync(manifest)){
      const prev=JSON.parse(fs.readFileSync(manifest,'utf8'));
      if(prev.sha256===report.sha256&&prev.width===width&&prev.height===height){
        for(const f of prev.frames)cached.set(f.id,f);
      }
    }
    const p=await browser.newPage({viewport:{width,height},deviceScaleFactor:1,offline:true});
    p.on('pageerror',e=>report.errors.push(e.message));
    p.on('console',m=>{if(m.type()==='error')report.errors.push(m.text())});
    p.on('request',r=>{if(/^https?:/.test(r.url()))report.errors.push(r.url())});
    await p.addInitScript(()=>{
      const raf=window.requestAnimationFrame.bind(window);
      window.requestAnimationFrame=fn=>fn.name==='frame'?0:raf(fn);
    });
    await p.goto(pathToFileURL(game).href);
    await p.waitForFunction(()=>typeof dead!=='undefined'&&(dead||document.querySelector('#error').hidden),
                            null,{polling:100,timeout:64000});
    if(await p.locator('#error').isVisible())throw Error(await p.locator('#error').innerText());
    if(await p.locator('#startGame').isVisible()){
      await p.locator('#startGame').click();
      await p.waitForFunction(()=>!busy&&!foyer.shown,null,{polling:85});
    }
    await p.evaluate(director,false);
    const pair=async id=>{
      const frame={...wanted.get(id)};
      const reuse=cached.get(id);
      if(reuse&&reuse.at===frame.at&&reuse.i===frame.i&&['light','ink','thumb'].every(key=>
        fs.existsSync(file(id,key))&&digest(fs.readFileSync(file(id,key)))===reuse.hashes[key])){
        report.frames.push({...reuse,...frame});return;
      }
      const hashes={},sizes={};
      for(const style of ['light','ink']){
        const r=await p.evaluate(async mode=>{
          realistic=mode==='light';realMix=Number(realistic);
          // No tick, interpolation or camera command between exposures.
          for(let j=0;j<2;j++){render();await device.queue.onSubmittedWorkDone()}
          render();
          if(dead)throw Error($('#error').textContent);
          const c=document.createElement('canvas');
          const ctx=c.getContext('2d',{alpha:false});
          const picture=(w,h,q)=>{
            c.width=w;c.height=h;
            ctx.imageSmoothingQuality='high';
            ctx.drawImage(canvas,0,0,w,h);
            const uri=c.toDataURL('image/webp',q);
            if(!uri.startsWith('data:image/webp;base64,'))throw Error('WebP unavailable');
            return uri.split(',')[1];
          };
          return {picture:picture(innerWidth,innerHeight,realistic?.948:.973),thumb:realistic?picture(256,144,.85):null,
            region,camera:Array.from(uniforms.slice(0,16)),area:areaOf(),actor:Array.from(uniforms.slice(20,27))};
        },style);
        for(const name of ['region','area','actor','camera']){
          if(style==='light')frame[name]=r[name];else assert.deepEqual(r[name],frame[name],id+' mismatched '+name);
        }
        assert.equal(frame.region,frame.i);
        for(const [key,bytes] of [[style,r.picture],['thumb',r.thumb]]){
          if(!bytes)continue;
          const b=Buffer.from(bytes,'base64');
          assert(b.length>430&&b.toString('ascii',8,12)==='WEBP',id+' invalid '+key);
          fs.writeFileSync(file(id,key),b);
          hashes[key]=digest(b);sizes[key]=b.length;
        }
      }
      assert.notEqual(hashes.light,hashes.ink);
      assert.deepEqual(report.errors,[]);
      report.frames.push({...frame,hashes,sizes});
      console.log(frame.region,id,frame.title);
    };
    for(const shot of [...shots,...circuits]){
      const [key,,duration]=shot,frames=Math.round(duration*30);
      await p.evaluate(set=>setScene(set),shot);
      if(wanted.has(key)){
        await p.evaluate(n=>seekShot(n,30),Math.round(frames*wanted.get(key).at));
        if(key.startsWith('fold-')){
          assert(await p.evaluate(()=>view.watch?.awake&&courtOpening()>.994),key+' not unfolded');
        }
        await pair(key);
      }
      // Complete all handcraft and delivery steps even if the selected frame
      // was early. This makes all four flight feathers visible in the finale.
      await p.evaluate(n=>seekShot(n,30),frames-1);
    }
    for(let i=0;i<4;i++){
      await p.evaluate(async i=>{
        await setScene(['atlas',i,4.2,false]);
        survey(true);centerAtlas();
        view.elevation=.883;
        view.azimuth=[.93,-.91,.656,-.778][i];
        Object.assign(view,fitAtlas(terrain,view.azimuth,view.elevation,innerWidth,innerHeight,0,hero.p));
        view.range*=.877;view.fullAtlas=false;
        for(let n=0;n<192;n++)tick(.01);
      },i);
      await pair('atlas'+i);
      if(i===1){
        await p.evaluate(()=>{
          survey(false);visit(terrain.flight.from);
          board(terrain.flight.from);
          for(let n=0;n<537;n++)tick(.01);
          if(!ride)throw Error('Leaf crossing ended');
        });
        await pair('leaf');
      }
    }
    report.frames.sort((a,b)=>a.i-b.i||a.slot-b.slot);
    assert.deepEqual(report.errors,[]);
    assert.equal(report.frames.length,wanted.size);
    fs.writeFileSync(manifest,JSON.stringify(report,null,2));
  }finally{await browser.close()}
}
function assemble(){
  const raw=JSON.parse(fs.readFileSync(manifest,'utf8'));
  assert.equal(raw.sha256,digest(fs.readFileSync(game)),'Cached pictures belong to another game');
  assert.equal(raw.frames.length,wanted.size);
  assert(raw.frames.every(f=>wanted.get(f.id)?.at===f.at),'Re-capture changed shots with --resume');
  const plates=[];
  const images=raw.frames.map(({id,hashes})=>{
    const {title,slot,i}=wanted.get(id);
    const entry={id,title,slot,i};
    for(const key of ['light','ink','thumb']){
      const b=fs.readFileSync(file(id,key));assert.equal(digest(b),hashes[key]);
      if(key==='thumb')entry[key]='data:image/webp;base64,'+b.toString('base64');
      else plates.push('<script type="application/octet-stream" id="'+id+'-'+key+'">'+b.toString('base64')+'</script>');
    }
    return entry;
  });
  const info={images,regions,width:raw.width,height:raw.height};
  const source=fs.readFileSync(path.join(__dirname,'gallery.html'),'utf8');
  const html=source.replace('<!--PICTURES-->',()=>JSON.stringify(info).replaceAll('<','\\u003c'));
  const filename=path.join(folder,'画册.html');
  const [start,end]=html.split('<!--PLATES-->');
  fs.writeFileSync(filename,start);
  for(const packet of plates)fs.appendFileSync(filename,packet);
  fs.appendFileSync(filename,end);
  console.log(filename,(fs.statSync(filename).size/1048576).toFixed(2)+' MiB');
}
(async()=>{
  fs.mkdirSync(folder,{recursive:true});
  if(!args.includes('--reuse'))await capture();
  if(!args.includes('--images-only'))assemble();
})().catch(e=>{console.error(e);process.exitCode=1});

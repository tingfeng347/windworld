const stanzas=[
  ['角上初雪','山背后的路还亮着。鹿角掠过极光，带下一小阵雪。'],
  ['叶脉之间','水滴从最高的叶尖落下。它碰到池面时，林中张开了第二双翅膀。'],
  ['百井同辉','最后一格水渠盛满了月色。每一座井里，都有一只金色的鸟。'],
  ['云海回信','一张空白的明信片飘回渡口。翻过来，纸上有条鲸游过的水痕。']
];
const chapterDone=i=>worlds[i]?.maxLit>0&&bitCount(chapters[i].lit)===worlds[i].maxLit;
const allDone=()=>chapters.every((ch,i)=>chapterDone(i));
function epilogue(){
  if(view.watch?.sky){view.watch=null;return}
  if(!chapterDone(region)){
    const remain=terrain.maxLit-bitCount(chapters[region].lit);
    message('还有 '+remain+' 盏灯',3.6,'点亮本境的灯台，夜空里会出现一幅星图。');
    return;
  }
  survey(false);restPad();keys.clear();autoWalk=false;
  const time=clock;
  view.watch={sky:true,yaw:.063,pitch:region===1?-.474:-.426,range:72,home:72,time,
      touring:allDone()&&!options.still,section:0};
  view.clearance=1;
  message(stanzas[region][0],5.42,stanzas[region][1]);
}
function skyFocus(v){
  // The sky can be inspected without moving the traveler. The rock terrace
  // forms the foreground of the first view. The forest view clears the canopy.
  const point=[[.4,22,76],[6,28,42],[0,16,77],[0,22,83]][region];
  // Orbit the playable landscape to keep the skyline beneath every drawing.
  // A stationary camera near the entrance would look into the southern cliffs.
  const delta=angle(v.rot-.063),weight=ease(.0,.856,abs(delta));
  const a=delta*weight,s=sin(a),c=cos(a),w=cos(v.tilt)*v.zoom;
  const lift=ease(.0,region===1?.441:.998,abs(delta))*[28,41,41,32][region];
  return [point[0]*c-point[2]*s+sin(v.rot)*w,point[1]+lift-sin(v.tilt)*v.zoom,
    point[2]*c+point[0]*s-cos(v.rot)*w];
}
function skySequence(watch){
  if(!watch?.sky||!watch.touring)return;
  // Four gentle turns complete a single loop. Drag to take over at any time.
  const elapsed=clock-watch.time,section=min(4,floor(elapsed/8.1));
  const t=section===4?0:ease(5.28,8.1,elapsed-section*8.1);
  watch.yaw=.063+(section+t)*PI*.5;
  if(watch.section!==section){
    watch.section=section;
    if(section===4){
      watch.touring=false;
      message('四境同辉',7.3,'四十盏灯，记下了四条回家的路。你又站在出发的地方。');
    }else{
      const stanza=stanzas[(region+section)%4];
      message(stanza[0],4.877,stanza[1]);
    }
  }
}
function starUniforms(){
  const orbit=Number(!!view.watch?.sky);
  let timer=120;
  if(bits[33]){
    for(const k of terrain.sites.keys())if(has(bits[32],k))timer=min(timer,uniforms[63+4*k]);
    if(orbit)timer=clock-view.watch.time-.153;
    if(options.still)timer=120;
  }
  const scale=.00757;
  uniforms.set([timer,Number(allDone()),(view.suspendedSky?view.tracking:0),scale],156);
}
function paintSky(real,uniform){
  if(!bits[33]||view.blend>.987)return;
  gpu.draw([0,'constellation',real?'constellated':'starCharacters',0,real,false,skyCount,1,0],
    null,[[0,uniform],[8,nightLines]]);
}

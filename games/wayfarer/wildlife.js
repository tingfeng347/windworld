const wonders=[
  {name:'衔星鹿',note:'红绳一晃，岩背上多出一双角。鹿低下头，星光从枝杈间落下来。'},
  {name:'灯芯月蛾',note:'大翅后面拖着两条湖蓝色的尾带。它一合翅，小蝶就从草间飞起来。'},
  {name:'衔日鸟',note:'铜轮转过半格，金色的羽毛穿过环心。整条长街的影子都短了一瞬。'},
  {name:'渡云鲸',note:'一条长长的鲸影从星港上方游过。背上的星点和黄铜环里的刻度悄悄合上了。'}
];
function sightClock(){
  const id=terrain.sight.site;
  return has(chapters[region].lit,id)?clock-(terrain.firstLight[id]??-120):-1;
}
function visitor(){
  const time=sightClock(),s=terrain.sight,[x,y,z]=s.root,[w,h,d]=s.orbit;
  const a=time*PI*2/s.period,b=sin(a),c=cos(a);
  const fade=ease(0,1.57,time)*(1-ease(.11,.54,view.blend));
  if(!region)return {p:s.root,yaw:s.yaw,time,fade};
  if(region===1)return {p:[x+w*b,y+h*sin(3.34*time+.23)+.48*c,z+d*c],yaw:s.yaw+.31*b,time,fade};
  if(region===2)return {p:[x+w*b,y+h*cos(2.736*time-.34)+.48*b,z+d*c],yaw:s.yaw+.48*c,time,fade};
  return {p:[x+w*b,y+h*sin(a*2-.24),z+d*c],yaw:atan2(w*c,-d*b),time,fade};
}

function study(){
  if(view.watch){view.watch=null;return}
  if(terrain.inside){seeRelic();return}
  const s=terrain.sight;
  if(sightClock()<0){
    message('去'+terrain.sites[s.site].name+'寻找踪迹',3,'打开游记，选择这处灯台。');
    return;
  }
  survey(false);autoWalk=false;keys.clear();restPad();
  const [yaw,pitch,home]=s.camera;
  view.watch={yaw,pitch,range:home,home};
  view.clearance=1;until=0;
}
let captureQueued=false;
function captureFrame(){
  captureQueued=false;
  const style=realistic?'实景':'ASCII';
  const location=skyChart?'四境星图':festival?lightOnsets[region][2]:scout?'纸鹤探路':instrument?terrain.dial.name:view.watch?.sky?(allDone()?'四境同辉':'星图'):view.watch?(view.watch.name||wonders[region].name):view.survey?'全境':ride?terrain.flight.name:terrain.sites[zone]?.name||'行旅';
  const file='行灯记-'+(skyChart?'':(terrain.name||names[region])+'-')+location+'-'+style+'.png';
  // The WebGPU drawing buffer is transient. Request the copy during the
  // very same presentation task, immediately after queue submission.
  let frame=canvas;
  if(photo?.crop){
    const [x,y,w,h]=cropFrame(canvas.width,canvas.height,photo.crop);
    frame=document.createElement('canvas');frame.width=w;frame.height=h;
    frame.getContext('2d').drawImage(canvas,x,y,w,h,0,0,w,h);
  }
  const studio=photo,fair=festival;
  frame.toBlob(blob=>{
    const text=blob?'已拍下'+location:'这次没有取到画面，请重试';
    if(blob)downloadBlob(blob,file);
    if(studio===photo&&photo)cameraNotice(text);
    else if(fair===festival&&festival)paperNotice(text);
    else if(!studio&&!skyChart)message(text,1.81);
  },'image/png');
}

function sightMotes(at,scale){
  const {p,time,fade}=visitor();
  if(fade<.01||scale<.01||(!view.watch&&length3(p,scout?.p||hero.p)>119))return;
  const count=region===3?179:92;
  for(let i=0;i<count;i++){
    const u=(i*.61803+time*.097)%1;
    const a=time*.76+i*2.39996;
    const r=(.54+.42*sin(i*3.81))*[4.19,6.46,8.73,19.82][region];
    const dx=r*cos(a),dz=r*sin(a);
    const h=region===0?u*8.64:(u-.5)*[0,10.57,-16.23,14.76][region];
    const color=region===2?materials.Sunlight:i%5?materials.Glow:materials.Light;
    at(p[0]+dx,p[1]+h,p[2]+dz,color,scale*fade*sin(PI*u)*(.48+.28*sin(1.692*time+i)));
  }
}

// Each excursion visits three physical objects, off the atlas's marked
// sites. The walker and its guide use the same ground triangles and mask.
const mateStart=clothStart+clothKnots*4;
const rambles=[
  {name:'雪狐',title:'未寄出的雪',size:.96,center:.58,thing:'火漆信',
    clues:[[10.25,37.25,'信封上只有一只小小的爪印。'],[8.25,11.25,'冰拱下夹着第二封，纸边还沾着蓝色的冰。'],[-14.25,20.25,'最后一封写着，沿着脚印走，就能到家。']],
    memory:'邮局门前多了三封没有地址的信。雪狐把鼻尖贴上最小的那枚火漆。上面印的是我的靴底。'},
  {name:'翠鸟',title:'莲心的水',size:1.11,center:.354,thing:'莲露',
    clues:[[6.25,30.25,'一滴清露藏在莲瓣里，照着整座亭子。'],[-6.25,6.75,'翠鸟蹭了蹭翅尖，树根下落来第二滴。'],[21.25,-20.25,'第三滴落下来时，远处正有人揭开壶盖。']],
    memory:'茶舍的主人说，沿溪取三滴露水，就能泡出林子的颜色。掀开杯盖，还有一道蓝影飞快地掠过去。'},
  {name:'三花猫',title:'屋脊上的铃',size:.849,center:.614,thing:'小铜铃',
    clues:[[-20.75,36.25,'地毯旁躺着一枚小铃，系着一根蓝线。'],[-34.75,14.25,'第二枚压在墙根的影子里。猫等着我把它捡起。'],[-19.75,-.25,'第三枚的小舌不见了。猫歪着头，自己响了一声。']],
    memory:'巷口的风一吹，三枚铃铛只响两声。等染坊熄了灯，最后一声总会从屋脊上慢悠悠地传来。'},
  {name:'山兔',title:'追风的耳朵',size:.819,center:.684,thing:'纸风车',
    clues:[[8.25,33.25,'第一架风车还在转。山兔的两只耳朵一齐偏向东。'],[26.25,16.25,'草里露出一片金黄的纸，恰好补齐缺口。'],[36.25,-11.75,'第三架刚一竖起来，远处的麦浪就翻过了山顶。']],
    memory:'山兔从坡顶跳下去。三架纸风车依次动起来，我第一次看清了风走过的路。'}
];
function matePlace(){
  const w=terrain,{p}=hero,a=view.yaw;
  // Keep the animal visible from the arrival camera and out of the
  // traveler's hat. Only use clear ground with a direct line to the boots.
  for(const reach of [3.82,2.76,1.63,.89,.42])for(const angle of [.438,-.48,.91,-1.113,.044,1.72,-1.77,2.54,-2.54,3.13]){
    const q=offPathPoint(w,p[0]+sin(a+angle)*reach,p[2]-cos(a+angle)*reach);
    if(q&&clearFieldLine(w,p,q)&&abs(q[1]-p[1])<reach*.436)return q;
  }
  return p.slice();
}
function facePoint(p,q){return atan2(q[0]-p[0],q[2]-p[2])}
function meetMate(){
  const p=matePlace(),ch=travelLog();
  ch.found??=0;
  const on=ch.seeking&&ch.found<3;
  const a=facePoint(p,hero.p);
  view.mate={p,a,phase:0,speed:0,stride:0,look:0,tilt:0,head:0,pause:0,sniff:0,greet:0,
    spread:0,alt:0,range:0,dist:0,path:[],mode:'',wait:false,cruise:false,timer:0};
  if(on&&!seekClue())ch.seeking=false;
}
function steerMate(goal){
  const m=view.mate;
  const route=fieldRoute(terrain,m.p,goal);
  if(!route)return false;
  m.path=route.line.slice(1);m.goal=goal.slice();m.wait=false;
  return true;
}
function releaseMate(quiet=false){
  const m=view.mate;
  if(trailMark?.scent)toggleTrail();
  m.mode='';m.wait=false;m.cruise=false;m.goal=null;m.path=[];m.pause=0;
  travelLog().seeking=false;
  if(!quiet)message(rambles[region].name+'在身边',2.2,'再按 C，可以继续寻踪。');
}
function seekClue(){
  const m=view.mate,n=travelLog().found||0,task=rambles[region];
  if(n>=task.clues.length)return false;
  const [x,z]=task.clues[n];
  const q=offPathPoint(terrain,x,z);
  if(!q||!steerMate(q))return false;
  m.mode='trace';travelLog().seeking=true;
  m.shine=clock;m.range=0;
  return true;
}
function mateCall(event){
  if(typeof soundscape!=='undefined')soundscape.companion?.(event);
}
// Map picks and key presses can land in a single animation frame. Reconcile
// the old guiding state before interpreting a second command.
function syncMateTarget(m){
  if(m.mode==='trace'&&aim>=0&&!trailMark?.scent)releaseMate(true);
  if(m.mode==='pin'){
    if(aim<0)releaseMate(true);
    else if(flat(m.goal,destination().p)>.03&&!steerMate(destination().p))releaseMate(true);
  }
}
function mateCommand(){
  if(view.survey)return;
  const m=view.mate,data=rambles[region],ch=travelLog();
  if(view.watch){view.watch=null;return}
  syncMateTarget(m);
  if(m.mode){releaseMate();save();return}
  m.pause=clock+.36;m.range=0;m.timer=0;
  if(aim>=0){
    const goal=destination();
    if(!goal||!steerMate(goal.p))return;
    m.mode='pin';
    message('跟着'+data.name+'去'+goal.name,3.4,'走远了，它会停下来等你。');
  }else if((ch.found||0)<3){
    if(!seekClue())return;
    message(data.title+'　'+(ch.found||0)+' / 3',4.05,'跟着'+data.name+'找'+data.thing+'，靠近就能拾起。');
  }else{
    const goal=terrain.sites[terrain.shelter.id];
    if(atWorkshop()){message('已经到了'+goal.name,2.2,'按 E 看看桌上的物件。');return}
    routeTo(terrain.shelter.id);
    if(aim<0||!steerMate(goal.p))return;
    m.mode='pin';
    message('跟着'+data.name+'去'+goal.name,3,'也可以在舆图上另选一处目的地。');
  }
  mateCall('answer');save();
}
function assistMate(){
  const m=view.mate;
  if(!m||m.mode!=='trace'||aim>=0&&!trailMark?.scent)return false;
  if(m.cruise||autoWalk){
    m.cruise=false;autoWalk=false;
    if(trailMark?.scent)toggleTrail();
  }else{
    m.cruise=true;
    beginLeg();
  }
  return true;
}
function beginLeg(){
  const m=view.mate;
  if(!m.cruise||m.pause>clock||!m.goal)return;
  const [x,,z]=m.goal;
  const target=fieldPin(terrain,x,z);
  if(!target)return;
  target.name=rambles[region].thing+'　'+((travelLog().found||0)+1)+' / 3';
  target.scent=true;
  if(followMark(target)){
    autoWalk=true;stalled=0;freeLookUntil=clock;
  }
}
function takeClue(){
  const m=view.mate,ch=travelLog(),data=rambles[region];
  const k=ch.found||0;
  ch.found=k+1;
  const resume=m.cruise;
  if(trailMark?.scent)toggleTrail();
  m.cruise=resume;
  m.prize=[...m.goal,clock];
  m.pause=clock+2.56;
  if(k===2){
    releaseMate(true);
    m.pause=clock+3.63;
  }else if(!seekClue())releaseMate(true);
  message(k===2?'收进相簿　·　'+data.title:data.thing+'　'+(k+1)+' / 3',k===2?5.22:3.85,data.clues[k][2]);
  if(typeof soundscape!=='undefined')soundscape.signal();
  save();
}
function mateView(recenter=false){
  const m=view.mate,task=rambles[region];
  if(view.watch&&!recenter){view.watch=null;return}
  autoWalk=m.cruise=false;
  keys.clear();restPad();survey(false);
  let yaw=-m.a+.61;
  const home=region===1?1.436:region===3?1.816:region===2?1.721:1.881;
  const subject=mateFocus();
  // Start on the open cheek rather than the nearest trunk or wall.
  let best=-Infinity;
  for(const offset of [.642,-.643,1.02,-1.041,.25,-.194,1.48,-1.46]){
    const a=-m.a+offset;
    const target=[subject[0]-sin(a)*home,subject[1]+.39,subject[2]+cos(a)*home];
    const score=model.castCamera(subject,target)-.094*abs(abs(offset)-.642);
    if(score>best){best=score;yaw=a}
  }
  view.watch={mate:true,yaw,pitch:.131,home,range:home,name:task.name};
  view.clearance=1;until=0;
  if(!recenter)mateCall('observe');
}
function mateFocus(){
  const m=view.mate,task=rambles[region];
  return [m.p[0],m.p[1]+task.center*task.size+m.alt,m.p[2]];
}

// A guide runs in short legs, looks back near a bend and waits for the
// traveler. A shortcut across a hole never counts as reaching a clue.
function mateStep(dt,manual=false){
  const m=view.mate,w=terrain;
  if(!m||view.survey)return;
  const here=hero.p,p=m.p;
  const gap=flat(p,here),direct=gap<10&&clearFieldLine(w,p,here);
  const still=!!view.watch;
  const stride=hero.stride;
  if(manual&&m.cruise){
    m.cruise=false;
    if(trailMark?.scent)toggleTrail();
  }
  syncMateTarget(m);
  let speed=0,turn=facePoint(p,here),greeting=0,sniff=0;
  const pause=m.pause-clock;
  if(m.mode&&!still){
    // Stop and turn at forks. Two distinct distances keep a slow walker
    // from starting and stopping the animal at the edge of its leash.
    const behind=flat(here,m.goal)+.68<flat(p,m.goal);
    if(behind&&m.path.length)m.wait=false;
    else if(m.wait){
      if(gap<4.8&&direct||clock>m.timer&&m.range<.2&&gap<6.1)m.wait=false;
    }else if(gap>8.62||(!direct&&gap>5.34)||m.range>12.55){
      m.wait=true;m.timer=clock+.59;m.range=0;
      if(gap>4.77)mateCall('wait');
    }
    if(m.mode==='trace'&&flat(p,m.goal)<1.28&&flat(here,m.goal)<1.72&&
       clearFieldLine(w,here,m.goal)&&pause<=0){
      takeClue();return;
    }
    if(m.cruise&&!autoWalk&&pause<=-.47&&!trailMark?.scent)beginLeg();
    if(m.cruise&&autoWalk&&trailMark?.scent&&flat(here,m.goal)<.035)autoWalk=false;
    if(!m.wait&&pause<=0&&m.path.length){
      speed=clamp(7.69-.521*gap+1.02*stride,3.34,9.36);
      if(!behind&&gap>6.81)speed*=1.-ease(6.81,8.84,gap)*.76;
      if(!behind&&!direct&&gap>5)speed=min(2.86,speed);
    }else if(pause>0){
      greeting=sin(PI*clamp(pause/2.56,0,1));
    }else if(m.wait)greeting=.42;
  }else if(!still&&!m.mode){
    // After the run the animal falls in behind. Replan at most three
    // times per second. Never cut through a wall to catch up.
    if(gap>4.47||m.returning||gap<1.27||!direct){
      m.returning=gap>2.75||!direct||gap<1.27;
      if(m.returning){
        if(clock>=m.timer||!m.path.length){
          const near=gap<1.27;
          const q=near?matePlace():here;
          m.timer=clock+(near?1.19:.39);
          if(clearFieldLine(w,p,q))m.path=[q.slice()];
          else m.path=fieldRoute(w,p,q)?.line.slice(1)||[];
        }
        speed=gap<1.27?2.44:clamp((gap-1.48)*1.985+(stride*2.79),2.42,10.28);
      }
    }
    if(!speed){
      m.path.length=0;
      sniff=.933*ease(.31,.86,sin(1.126*clock+region))*(1.-stride);
      greeting=max(0,sin(2.715*clock))*.291;
    }
  }
  if(still){
    turn=m.a;
    greeting=options.still?0:.52*ease(.352,.989,sin(clock*2.017));
  }
  // Acceleration is independent of refresh rate. A timed pause never
  // consumes the first metre of the next leg.
  if(speed>0&&m.path.length){
    turn=facePoint(p,m.path[0]);
    speed*=1-.847*ease(.47,1.879,abs(angle(turn-m.a)));
    speed*=.33+.67*ease(0,1.37,flat(p,m.path.at(-1)));
  }else speed=0;
  m.speed=mix(m.speed,speed,1-exp(-dt*(speed>m.speed?8.16:16)));
  let step=still||pause>0||m.wait?0:m.speed*dt,walked=0;
  if(!speed&&step<.0005)step=0;
  while(m.path.length&&step>.000001){
    const q=m.path[0],d=flat(m.p,q);
    const advance=min(step,d);
    const next=advance>=d?q.slice():blend(m.p,q,advance/d);
    next[1]=fieldHeight(w,next[0],next[2]);
    m.p=next;
    if(advance>=d)m.path.shift();
    walked+=advance;step-=advance;
  }
  if(walked>.0001)turn=facePoint(p,m.p);
  m.a+=angle(turn-m.a)*min(1,dt*(speed?11.57:4.06));
  const previous=m.dist;
  m.dist+=walked;m.range+=walked;
  const size=rambles[region].size;
  const driving=walked>0?min(1,Math.sqrt(walked/(dt*3.01))):0;
  const hop=region===3,bird=region===1;
  m.stride=mix(m.stride,driving,1-exp(-dt*(hop?11:19)));
  if(bird){
    if(m.spread<.09&&speed>1)mateCall('launch');
    m.spread=mix(m.spread,Number(speed>0||walked>.002||(!still&&greeting>.51)),1-exp(-dt*10.65));
    m.alt=mix(m.alt,(speed>0||walked>.002?1.12+.158*sin(2.88*clock):0)+.196*greeting,1-exp(-dt*5.2));
    m.phase=(m.phase+dt*(23.1+.94*m.speed))%(PI*2);
  }else{
    const rate=hop?3.37:4.79;
    if(hop&&m.stride>.7&&m.phase<PI&&m.phase+rate*walked/size>=PI)mateCall('hop');
    m.phase=(m.phase+rate*walked/size)%(PI*2);
    if(!region&&typeof tracks!=='undefined'&&floor(m.dist/.483)>floor(previous/.483))
      tracks?.paw?.(m.p,m.a,floor(m.dist/.483)%2?1:-1);
  }
  const glance=still?.084*sin(clock*1.879):m.stride>.61?.22*sin(clock*1.372):
      clamp(angle(facePoint(m.p,here)-m.a),-1.07,1.07);
  const pitch=still?.034:clamp(atan2(here[1]+1.35-m.p[1]-.68*size-m.alt,max(1.19,gap)),-.221,.407);
  const drift=1-exp(-dt*8.4);
  m.head=mix(m.head,pitch*(1.-m.stride),drift);
  m.look=mix(m.look,glance,drift);
  m.sniff=mix(m.sniff,sniff,drift);
  m.greet=mix(m.greet,greeting,drift);
}
function mateFeet(m,size){
  const [x,y,z]=m.p,c=cos(m.a)*size,s=sin(m.a)*size;
  function sample(dx,dz){
    const px=x+c*dx+s*dz,pz=z-s*dx+c*dz;
    if(walkCell(terrain,px,pz)<0)return 0;
    return clamp((fieldHeight(terrain,px,pz)-y)/size,-.218,.218);
  }
  const front=sample(0,.281),rear=sample(0,-.281);
  const pitch=region===1?-m.stride*.137:clamp(atan2(rear-front,.562),-.358,.358);
  const pads=[-.133,.133,-.133,.133].map((d,i)=>{
    const z=i<2?.263:-.327;
    return clamp(sample(d,z)+sin(pitch)*z-.017,-.094,.137);
  });
  return [pads,pitch];
}
function mateUniforms(){
  const m=view.mate;
  if(!m)return;
  const [x,y,z]=m.p,size=rambles[region].size;
  const [pads,pitch]=mateFeet(m,size);
  const f=1-ease(.17,.68,view.blend);
  const opacity=f*(1-ease(72,106,length3(m.p,uniforms)))*(1-(desk?.opacity||0));
  uniforms.set([x,y+m.alt,z,m.a,m.phase,m.stride,min(1,m.speed/7),m.look,m.sniff,m.head,
    m.greet,m.spread,...pads,size,pitch,opacity,y],mateStart);
  const mark=m.prize;
  if(mark&&clock-mark[3]<.81){
    const t=(clock-mark[3])/.81;
    uniforms.set([mark[0],mark[1]+.871+1.228*t,mark[2],f*(1-ease(.326,1,t))],mateStart+20);
  }else if(m.mode==='trace'){
    const [a,b,c]=m.goal;
    const grow=ease(.16,.918,clock-m.shine);
    uniforms.set([a,b+.78+.078*sin(3.146*clock),c,f*grow],mateStart+20);
  }
}
function mateMotes(at,scale){
  const m=view.mate;
  if(!m||m.mode!=='trace'||view.survey)return;
  const [x,y,z]=m.goal;
  const amount=scale*ease(.16,.918,clock-m.shine);
  for(let i=0;i<11;i++){
    const t=(i*.419+clock*.488)%1,a=i*2.4+clock*1.785;
    const r=.196+.147*sin(t*PI);
    at(x+cos(a)*r,y+.287+t,z+sin(a)*r,materials.Glow,.661*amount*sin(t*PI));
  }
}

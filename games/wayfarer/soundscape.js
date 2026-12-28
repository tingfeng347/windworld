// Playback only. All samples were recorded with Sound and edited off-line.
// Web Audio is created on the user's first explicit request for sound.
const soundscape=(()=>{
  const clips=new Map(),loops=new Map();
  let context,master,loading,muted=true,failed=false,sequence=0,nextUpdate=0;
  let lastTick=-Infinity,nextDrip=0,focused=true;
  const calls=new Map();
  function bearing(source){
    if(!source)return 0;
    const p=view.watch?.mate||view.watch?.court?uniforms:scout?.p||hero.p,a=scout?.rot??view.rot;
    const dx=source[0]-p[0],dz=source[2]-p[2];
    return clamp((dx*cos(a)+dz*sin(a))/max(3,hypot(dx,dz)),-1,1);
  }
  const level=(param,to,fade)=>param.setTargetAtTime(to,context.currentTime,fade);
  function quiet(){return busy||dead||(paused||book)&&book!=='title'||!!photo||document.hidden||!focused||!document.hasFocus()}
  function update(force=false){
    if(!context||!master||!terrain)return;
    if(!force&&performance.now()<nextUpdate)return;
    nextUpdate=performance.now()+(desk?33:120);
    level(master.gain,muted||quiet()?0:options.volume*(1-view.blend*.73),.091);
    const p=festival?.lamp?.main||scout?.p||hero.p;
    const nearby=(id,reach)=>areaOf()?0:1-ease(1,reach,length3(p,terrain.sites[id].p));
    const spray=region===1?1-ease(3,53,hypot(p[0],p[2]+10)):0;
    const fountain=region===2?max(nearby(15,25),nearby(19,25),nearby(7,29),nearby(9,27)):0;
    const breeze=region===0? .52+.25*ease(4,33,p[1]) : [.0,.095,.24,.47][region];
    const mix={
      wind:breeze,
      stream:region===1?.116+spray*.62:region===0?.139*nearby(20,13):0,
      spring:region===2?.033+fountain*.57:region===1?.11*nearby(5,21):0,
      rigging:region===3?.67+.42*nearby(5,26):region===0?.55*nearby(4,19):0
    };
    if(terrain.inside){
      mix.wind=[.197,.05,.077,.48][region];
      mix.stream=[.222,.31,.16,0][region];mix.spring=[.1,.112,.34,0][region];
      mix.rigging=region===3?.53:0;
    }
    // Place only identifiable sources. Wind and distant water remain wide.
    let spring=region===1?terrain.sites[5].p:null;
    if(region===2&&!areaOf()){
      spring=[15,19,7,9].map(i=>terrain.sites[i].p).sort((a,b)=>length3(p,a)-length3(p,b))[0];
    }
    if(terrain.open){
      mix.wind=[.31,.12,.25,.47][region];
      mix.stream=region===1?.39:0;
      mix.spring=region===2?.47*(1-ease(3,38,flat(p,terrain.subjects[0].p))):0;
      mix.rigging=region===3?.57:region===0?.17:0;
    }
    const source=terrain.open?{rigging:terrain.subjects[0].p,stream:terrain.subjects[1].p,spring:terrain.subjects[0].p}:terrain.inside?{rigging:relicFocus(),spring:relicFocus(),stream:terrain.sites[7].p}:
      {stream:region===1?[0,5,-10]:terrain.sites[20].p,spring,rigging:terrain.sites[region===0?4:5].p};
    if(terrain.court){
      // Carry the obvious local sounds across the switchbacks without
      // turning the whole area into one unbroken loop.
      const station=terrain.court.site;
      if(region===0){
        const bells=[terrain.sites[24],terrain.sites[27],...terrain.court.bays];
        const nearest=bells.reduce((best,b)=>length3(p,b.p)<length3(p,best.p)?b:best);
        const distance=length3(p,nearest.p);
        if(distance>12)view.bell=null;
        if(!muted&&!quiet()&&!view.watch&&!view.survey&&distance<7.34&&
            nearest!==view.bell&&clock>=(view.eaveAfter??0)){
          view.bell=nearest;view.eaveAfter=clock+6.4;
          once('eave',.214,bells.indexOf(nearest)%2?.911:1.08,nearest.p);
        }
      }else if(region===1){
        const brook=max(nearby(24,17),nearby(25,24));
        if(brook>.02){mix.stream+=.387*brook;source.stream=terrain.sites[25].p}
        if(nearby(26,13)>.64&&!muted&&!quiet()&&!view.survey&&clock>=(view.fernAfter??0)){
          once('dewdrop',.51,.853,terrain.sites[26].p);view.fernAfter=clock+17.36;
        }
      }else if(region===2){
        const spill=max(nearby(25,17),nearby(26,18),nearby(station,19));
        if(spill>.01){
          mix.spring+=spill*.43;
          source.spring=nearby(station,21)>.12?terrain.court.bays[0].p:terrain.sites[25].p;
        }
        const wheel=1-ease(3.5,23,length3(p,terrain.court.bays[0].p));
        mix.timbergear=.345*wheel;
        if(wheel>.27){mix.spring+=.112*wheel;source.spring=terrain.court.bays[0].p}
        source.timbergear=terrain.court.bays[0].p;
      }else{
        const line=max(nearby(24,18),nearby(27,17),nearby(station,24));
        if(line>.07){mix.rigging+=.287*line;source.rigging=terrain.court.bays[0].p}
      }
      if(view.watch?.court){
        mix.wind*=.53;mix.stream*=.47;mix.rigging*=.49;mix.spring*=.46;
      }
    }
    const front=view.weather?.force||0;
    if(!terrain.inside){
      if(region===0)mix.pinewind=front*.364;
      if(region===1)mix.shower=front*.51;
      if(region>=2)mix.meadow=front*(region===3?.37:.162);
      mix.wind*=1+.32*front;
    }
    const s=terrain.shelter;
    if(s){
      const roof=1-ease(-.64,2.61,max(shelterEdge(s,p[0],p[2]),p[1]-s.center[1]-5.7));
      for(const key of Object.keys(mix))mix[key]*=1-.737*roof;
      if(region===1)mix.roof=front*.481*roof;
      const near=1-ease(3.4,14.2,length3(p,s.center));
      if(region===0){mix.stove=.364*near;source.stove=s.vent}
      if(region===3){mix.timbergear=.234*near;source.timbergear=s.bench}
      if(desk&&!desk.closing){
        if(region===1)mix.tea=.778*desk.flow*ease(.19,.367,desk.value)*(1-ease(.83,.953,desk.value));
        if(region===3)mix.stonewheel=.624*desk.flow;
      }
    }
    for(const [key,{gain,pan}] of loops){
      level(gain.gain,mix[key]||0,key==='tea'||key==='stonewheel'?.05:.39);
      level(pan.pan,.57*bearing(source[key]),.24);
    }
    if(terrain.inside&&region!==3&&clock>nextDrip){
      nextDrip=clock+9.1+4.28*sin(clock*2.387);
      if(!quiet())once('drop',.118,.92,terrain.sites[7].p);
    }
  }
  async function prepareAudio(){
    await Promise.all(Object.entries(recordings).map(async ([name,bytes])=>{
      const bin=embeddedBytes(bytes);
      clips.set(name,await context.decodeAudioData(bin.buffer));
    }));
    for(const name of ['wind','stream','spring','rigging','stove','tea','stonewheel','timbergear','shower','roof','pinewind','meadow']){
      const player=context.createBufferSource(),gain=context.createGain();
      player.buffer=clips.get(name);player.loop=true;gain.gain.value=0;
      const pan=context.createStereoPanner();
      player.connect(gain).connect(pan).connect(master);player.start();
      loops.set(name,{gain,pan});
    }
    update(true);
  }
  async function toggle(){
    if(failed)return;
    muted=!muted;
    $('#sound').setAttribute('aria-pressed',String(!muted));
    label($('#sound span'),muted?'开声':'静音');
    try{
      if(!context){
        context=new AudioContext({latencyHint:'interactive'});
        master=context.createGain();master.gain.value=0;master.connect(context.destination);
        loading=prepareAudio();
        addEventListener('blur',()=>{focused=false;update(true)});
        addEventListener('focus',()=>{focused=true;update(true)});
        document.addEventListener('visibilitychange',()=>update(true));
      }
      if(!muted)await context.resume();
      await loading;
      update(true);
    }catch{
      failed=muted=true;
      $('#sound').disabled=true;
      $('#sound').setAttribute('aria-pressed','false');
      label($('#sound span'),'无声');
      message('此浏览器无法解码环境音',2.7);
    }
  }
  function once(name,level,rate,point=null){
    if(!context||muted||!clips.has(name)||quiet()||view.survey)return;
    const player=context.createBufferSource(),volume=context.createGain();
    player.buffer=clips.get(name);
    player.playbackRate.value=rate;volume.gain.value=level;
    if(point){
      const pan=context.createStereoPanner();
      pan.pan.value=.67*bearing(point);player.connect(volume).connect(pan).connect(master);
    }else player.connect(volume).connect(master);
    player.start();
  }
  function foot(type,speed){
    const k=[0,2,1,3,2,0,3,1][sequence++%8];
    const step=speed>6?1.07:1;
    const gain=clamp(speed/4.65,.31,1);
    const [amplitude,rate]={snow:[.39,.941],board:[.46,.78],stone:[.38,.909],moss:[.33,.862]}[type];
    once(type+k,amplitude*gain,rate*step);
  }
  function find(id){
    const sample=['crystal','page','sand','winch'][region];
    once(sample,[.58,.59,.93,.56][region],1,terrain.markers[id]);
  }
  function work(old,value){
    if(region===0){
      if(old<.74&&value>=.74)once('stamp',.817,1);
      if(old<1&&value>=1)once('release',.446,1);
    }else if(region===1&&old<.963&&value>=.963)once('china',.612,1);
    else if(region===2){
      for(let k=0;k<4;k++){
        const at=(k+.46)*.25;
        if(old<at&&value>=at)once('shuttle'+k,.769,1);
      }
    }
  }
  // Sparse, event-driven calls. Cooldowns belong to the playback
  // clock so a fast trip in the simulated world cannot stack samples.
  function companion(event){
    const m=view.mate;
    if(!m||!context||muted||desk||scout||view.survey||quiet())return;
    const close=event==='observe';
    const name=event==='launch'?'flutter':event==='hop'?'hop':
      ['fox','warble',close?'purr':'jingling','hop'][region];
    const now=context.currentTime;
    if((calls.get(name)||-1)>now)return;
    const [base,delay]={
      fox:[.429,4.13],warble:[.482,3.63],purr:[.795,4.12],
      jingling:[.696,2.86],hop:[.731,.547],flutter:[.421,2.12]
    }[name];
    const dist=close?1.81:length3(m.p,hero.p);
    const energy=1-ease(2.55,16.384,dist);
    if(energy<.06)return;
    calls.set(name,now+delay);
    const rate=1+.047*sin(m.dist*2.844+clock*.876);
    once(name,base*energy*energy,rate,close?null:m.p);
  }
  function click(){
    if(clock-lastTick<.116)return;
    lastTick=clock;once('stroke',.419,1.147);
  }
  function unfold(){
    once(['unfurl','dewdrop','fish','gust'][region],[1.39,1.37,.737,.476][region],[.749,.941,.931,1.05][region]);
    if(region===0)once('eave',.219,1.146);
  }
  return {toggle,update,foot,find,click,work,companion,unfold,catchRings(){once('catch',1.103,1.18)},pin(){once('pin',.61,1)},flight(){once('flight',.52,1.1)},
    signal(){once('signal',.91,1)},get ready(){return clips.size},get enabled(){return !muted},
    get failed(){return failed},get silent(){return muted||!!quiet()}};
})();

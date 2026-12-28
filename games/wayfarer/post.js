// Each letter is written in one workshop and received in the next.
// Only the sender stores delivery, so a saved game can never contain two
// conflicting receipts. The four arcs can be completed in any order.
const hosts=[
  {name:'阿霁',award:'朱砂',hello:'往炉边挪挪，靴底的雪化完了再走。今天想寄信，还是想听听山下的事？',
    waiting:'包裹上有股烤麦子的香味。是花坡那边捎来的吧？',
    reply:'麦冬还记着呢。早上第一盘面包归你，第二盘，留给明天翻山的人。',
    question:'雪狐在等谁？',story:'它从前跟着我送信，老爱往林子里钻。雪地里要是露出一点红，那准是它替我寻回来的火漆。'},
  {name:'禾青',award:'叶青',hello:'听，叶尖的水落进盏里了。雨小的时候，数到七，它才会响一声。',
    waiting:'你袖口沾着松针。阿霁可有信给我？',
    reply:'这滴雪水，翻过那么高的山才到这里。你尝尝，茶里是不是多了一点松木香？',
    question:'茶壶上画着什么？',story:'那是林泽里最早开的一朵莲。翠鸟每天清晨沿水面飞一趟，替我去看它醒了没有。'},
  {name:'图雅',award:'靛蓝',hello:'梭子穿过去，再穿回来。两头一收紧，风就得跟着这根线走了。',
    waiting:'你手里那封信，隔着纸都闻得到茶香。能让我看看吗？',
    reply:'好透亮的叶子。我要把这点绿织在帆边，风一吹，整座山坡就像一壶新茶。',
    question:'门口的铃声从哪儿来？',story:'屋脊上原来挂着三只小铃。三花猫嫌它们闹，趁夜一只只摘走了。你去问问它藏在哪儿。'},
  {name:'麦冬',award:'麦金',hello:'南风一来，整座楼都在打拍子。别碰头，头顶这根轴可忙得很。',
    waiting:'听说染坊替我织了新帆边。让我猜猜，图雅挑了什么颜色？',
    reply:'看见没？旧帆跟着新布又转了起来。这一磨的面粉，够山上烤一炉面包了。',
    question:'山兔为什么总钻进草里？',story:'孩子们扎的纸风车被风吹散了。那小家伙爱管闲事，正忙着把它们挨个儿找回来。'}
];
const receivedBy=i=>(i+1)%4;
const mailedFrom=i=>(i+3)%4;
const waitingMail=(i=region)=>{
  const source=chapters[mailedFrom(i)].field;
  return source.letter&&!source.delivered;
};
function mailBits(){
  return chapters.reduce((mask,c,i)=>mask|(c.field.delivered&&c.field.letter?1<<i:0),0);
}
let talk=null;
// The traveler and the keeper should share the view on arrival. A straight
// line through both heads puts the keeper behind the backpack in third person.
function welcomeAngle(p,fp){
  const k=terrain.shelter.keeper;
  const yaw=atan2(k[0]-p[0],p[2]-k[2]);
  const side=[-.924,.836,-.687,-.963][region]*mix(.52,1,ease(.45,1.17,innerWidth/innerHeight));
  return [yaw+side*(1-fp),PI-yaw];
}
function nearHost(){
  return !!terrain?.shelter&&atWorkshop()&&shelterEdge(terrain.shelter,hero.p[0],hero.p[2])<-.18&&!view.survey&&!view.watch&&!scout&&!photo&&!desk&&!instrument&&!book&&!busy;
}
function chatHint(camera){
  const b=$('#askHost');
  hideWhen(b,!nearHost());
  if(b.hidden)return;
  const {keeper}=terrain.shelter;
  const title=hosts[region].name;
  const p=projectToMap([keeper[0],keeper[1]+1.736,keeper[2]],camera);
  const x=innerWidth,y=innerHeight;
  const visible=p&&p[0]>-9&&p[0]<x+9&&p[1]>62&&p[1]<y*.692;
  const baseline=y<473?y*.36:y*.253;
  const left=clamp(visible?p[0]:x*.5,85,x-85),top=clamp(visible?p[1]:baseline,72,y*.68);
  b.style.transform='translate('+Math.round(left)+'px,'+Math.round(top)+'px) translate(-50%,-50%)';
  label(b.querySelector('span'),waitingMail()?'交信给'+title:'和'+title+'说话');
}
function talkHud(page=talk.page){
  const source=mailedFrom(region),sender=hosts[source];
  const person=hosts[region],inbox=chapters[source].field;
  const pending=waitingMail(),delivered=inbox.delivered;
  const total=bitCount(mailBits()),out=travelLog();
  const lettersHere=letters[region];
  talk.page=page;
  const stamp=page==='reply';
  const passing=page==='passing';
  const news=page==='hello'&&pending;
  label($('#chatBy'),lettersHere.by);
  label($('#chatCount'),(stamp?'信羽 · '+sender.award+'　':'捎信　')+total+' / 4');
  label($('#chatText'),passing?letters[source].line:stamp?person.reply:page==='story'?person.story:
    page==='end'?'四种颜色都收好了。风把这一路写在了翅膀上。出去放飞纸鹤，看看它的信羽吧。':
    news?person.waiting:person.hello);
  const line=$('#chatPrimary');
  line.hidden=passing;
  line.dataset.do=news?'deliver':stamp&&total===4?'end':page!=='hello'?'back':'story';
  label(line.querySelector('span'),news?'递上'+sender.name+'的信':stamp&&total===4?'四境信羽':page!=='hello'?'再聊一会儿':person.question);
  $('#chatReceipt').hidden=passing||!delivered||stamp||page==='end';
  $('#chatTask').hidden=passing;
  label($('#chatTask'),out.letter&&!out.delivered?'去送信 · '+hosts[receivedBy(region)].name:lettersHere.action);
  label($('#chatMode'),realistic?'ASCII':'实景');
  $('#chat').style.setProperty('--talk-ink',themes[region]);
}
function meetHost(){
  if(!nearHost()||talk)return;
  document.exitPointerLock?.();restPad();keys.clear();drag=null;fingers.clear();
  autoWalk=false;hero.stride=0;until=0;
  talk={fade:0,page:'hello',time:clock,pass:-1,back:false,zoom:1,yaw:0,tilt:0,after:null};
  $('#chat').hidden=false;$('#ui').classList.add('chatting');
  $('#chat').focus({preventScroll:true});
  talkHud();
}
function leaveHost(after=null){
  if(!talk||talk.back)return;
  talk.back=true;talk.after=after;keys.clear();restPad();drag=null;fingers.clear();
}
function answerHost(choice){
  if(!talk||talk.back||talk.page==='passing'||talk.fade<.92)return;
  if(choice==='deliver'){
    if(!waitingMail())return;
    talk.pass=clock;
    soundscape.flight();
    talkHud('passing');
  }else if(choice==='task'){
    const out=travelLog();
    leaveHost(out.letter&&!out.delivered?()=>bringMail(region):openDesk);
  }else if(choice==='reply'&&chapters[mailedFrom(region)].field.delivered)talkHud('reply');
  else if(choice==='story')talkHud('story');
  else if(choice==='end')talkHud('end');
  else talkHud('hello');
}
function converseLook(x,y){
  talk.yaw=clamp(talk.yaw-x*.48,-.475,.475);
  talk.tilt=clamp(talk.tilt+y*.43,-.32,.53);
}
function talkCommand(k){
  if(k==='r'){talk.yaw=talk.tilt=0;talk.zoom=1}
  if(k==='escape'){leaveHost();return}
  if(k==='n')soundscape.toggle();
  if(k==='v')cycleQuality();
  if(k==='x')captureQueued=true;
  if(k==='t'){realistic=!realistic;talkHud();save()}
  if(k==='enter'||k===' ')answerHost($('#chatPrimary').dataset.do);
  if(k==='e')answerHost('task');
}
function talkTick(dt){
  const v=talk;
  const dx=Number(keys.has('arrowright'))-Number(keys.has('arrowleft'));
  const dy=Number(keys.has('arrowdown'))-Number(keys.has('arrowup'));
  if(dx||dy)converseLook(dx*dt*1.8,dy*dt*1.48);
  const rate=dt/(options.still?.035:v.back?.459:.684);
  v.fade=clamp(v.fade+(v.back?-rate:rate),0,1);
  $('#chat').style.opacity=ease(.436,.959,v.fade);
  if(v.back){
    if(v.fade>0)return;
    $('#chat').hidden=true;$('#ui').classList.remove('chatting');
    talk=null;keys.clear();restPad();activity=clock;
    canvas.focus({preventScroll:true});
    if(v.after)v.after();
    return;
  }
  if(v.page==='passing'&&clock-v.pass>=(options.still?.15:1.82)){
    const source=mailedFrom(region);
    const field=chapters[source].field;
    if(!field.letter){talkHud('hello');return}
    field.delivered=true;
    v.pass=-1;soundscape.pin();save();talkHud('reply');
  }
}
function initPost(){
  // Pointer choices must not steal the next Enter from the main response.
  // Preserve focus on controls reached intentionally with Tab.
  $('#chat').addEventListener('click',e=>{
    if(e.detail>0&&e.target.closest('button'))$('#chat').focus({preventScroll:true});
  });
  $('#askHost').onclick=meetHost;
  $('#chatPrimary').onclick=()=>answerHost($('#chatPrimary').dataset.do);
  $('#chatReceipt').onclick=()=>answerHost('reply');
  $('#chatTask').onclick=()=>answerHost('task');
  $('#chatMode').onclick=()=>talkCommand('t');
  $('#chatExit').onclick=()=>leaveHost();
  $('#chatShot').onclick=()=>talkCommand('x');
  $('#sendOn').onclick=()=>{
    if(!desk||desk.finished==null||desk.closing||travelLog().delivered)return;
    desk.post=true;deskCommand('e');
  };
}
// From a letter, start on the remembered footpath in the receiving field.
// A player already in that workshop can simply speak to the owner.
async function bringMail(source){
  if(busy||!chapters[source].field.letter)return;
  const i=receivedBy(source);
  if(book)closePanel();
  if(terrain!==worlds[i].field)await change(i,false,false,'field');
  if(terrain!==worlds[i].field||busy||dead)return;
  view.watch=null;survey(false);
  if(view.mate?.mode)releaseMate(true);
  if(aim>=0)toggleTrail();
  if(nearHost()){meetHost();return}
  const id=terrain.shelter.id;
  startWalk(id);
  if(autoWalk)message('送信去'+letters[i].title,4.7,'进门后，和'+hosts[i].name+'说话。');
}
function chatLens(){
  const g=talk,s=terrain.shelter;
  if(!s)return;
  const pose=mateStart+24;
  uniforms.set([...s.keeper,s.facing],pose);
  if(!g)return;
  const f=ease(0,1,g.fade),elapsed=clock-g.time;
  const handing=g.pass<0?-1:clamp((clock-g.pass)/1.82,0,1);
  const nod=options.still?0:handing>=0?ease(.472,.88,handing):ease(.14,.38,elapsed)*(1-ease(.52,.97,elapsed));
  const greeting=options.still?0:ease(.31,.63,elapsed)*(1-ease(.66,1.62,elapsed));
  const [x,y,z]=s.keeper;
  const a=s.facing+[.131,-.121,-.145,.114][region]+g.yaw;
  const aspect=canvas.width/canvas.height;
  const narrow=ease(.91,.45,aspect);
  const gap=[2.93,2.64,2.857,3.024][region];
  const altitude=[1.079,1.242,1.012,1.064][region]+g.tilt;
  const aimY=mix([.467,.553,.415,.517][region],[.257,.471,.257,.338][region],narrow)+.531*(g.zoom-1);
  const from=[x+sin(a)*gap,y+altitude,z+cos(a)*gap];
  const q=mix(uniforms[11],min(2.206,aspect*3.69)*g.zoom,f);
  const tilt=mix(view.tilt,atan2(altitude-aimY,gap),f);
  const yaw=view.rot+f*angle(-a-view.rot);
  const eye=blend(uniforms,from,f);
  if(!options.still)eye[1]+=.198*sin(PI*f);
  const c=cos(yaw),d=sin(yaw),v=sin(tilt),w=cos(tilt);
  uniforms.set([...eye,clock,c,0,d,q/aspect,d*v,w,-c*v,q,d*w,-v,-c*w,0]);
  uniforms[26]=max(uniforms[26],ease(0,.42,f));
  uniforms[30]*=1-f;uniforms[47]=0;uniforms[165]=f;
  uniforms.set([f,nod,greeting,f*angle(a-s.facing)],pose+4);
  uniforms[mateStart+18]*=1-ease(.03,.789,f);
  if(handing>=0&&!options.still){
    // Fly a miniature of the actual paper scout up from the bottom corner
    // of the frame. The beak and wings follow the tangent of the arc.
    const t=handing;
    const point=t=>[mix(-.658,.437,ease(0,.855,t))-.096*ease(.808,1,t),
      .269+.261*sin(PI*t)+.095*t,.73+(gap-1.411)*(1-ease(.0,1,t))];
    const p=point(t),r=point(t+.003),left=r[0]-p[0],ahead=r[2]-p[2];
    const scale=.154*ease(.0,.174,t)*(1-ease(.778,1,t))*f;
    uniforms.set([x+c*p[0]-d*p[2],y+p[1],z+d*p[0]+c*p[2],scale,
      a+atan2(left,ahead),.157*cos(t*PI),-.291*cos(PI*t),.619],188);
  }
}

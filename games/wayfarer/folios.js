function make(tag,parent,css='',text=''){
  const node=document.createElement(tag);
  if(css)node.className=css;
  if(text)node.textContent=text;
  parent.append(node);return node;
}
function sealCollection(parent,index){
  const row=make('div',parent,'stamps');
  const icons=[
    'M-10-7H10V7H-10Z M-10-7L0 1L10-7 M-10 7L-3-1 M10 7L3-1',
    'M-10 1C-10-12 10-12 10 1Z M-2 1L-3 8Q0 10 3 8L2 1 M-4-3H-3 M1-5H2 M4-2H5',
    'M3-10A10 10 0 1 0 8 6A10 10 0 0 1 3-10Z M6-8V0 M2-4H10',
    'M-9 5Q-6 2-6-2A6 6 0 1 1 6-2Q6 2 9 5Z M-2 8Q0 11 2 8 M0-11V-8'
  ];
  for(const [i,item] of keepsakes.entries()){
    const b=button(row,'',()=>showPanel('journal',i,SEAL,'all'),chapters[i].seal?'owned':'');
    b.style.setProperty('--enamel',themes[i]);
    b.title=worlds[i].sites[SEAL].name+'　'+sealLabel(i);
    b.setAttribute('aria-label',b.title);
    const ns='http://www.w3.org/2000/svg',svg=document.createElementNS(ns,'svg');
    svg.setAttribute('viewBox','-17 -17 34 34');svg.setAttribute('aria-hidden','true');
    const path=document.createElementNS(ns,'path');
    path.setAttribute('d',icons[i]);svg.append(path);b.append(svg);
    if(i===index)b.setAttribute('aria-current','true');
  }
  make('span',row,'legend','纪念章　'+bitCount(sealBits())+' / 4');
}
function closePanel(){
  if(closeCompass){closeCompass();return}
  if(book==='journey')lampPose=null;
  book=false;paused=false;refreshScene=true;
  $('#panel').hidden=true;$('#panel').replaceChildren();
  $('#ui').classList.remove('open');
  keys.clear();restPad();activity=clock;drag=null;
  canvas.focus({preventScroll:true});
  soundscape.update(true);
}
// The small chart and the full reader both lead to the actual 3D map.
// A location in a different region uses that region's stored arrival.
async function locateOnAtlas(index,world,id){
  closeCompass?.();
  closePanel();
  if(terrain!==world)await change(index,true,false,areaOf(world));
  if(terrain!==world||dead||busy)return;
  survey(true);centerAtlas();picked=-1;mapChoice(id);
}
const steps=[['W A S D','沿山路行走，按住 Shift 快跑'],['拖动 / 方向键','环视。单击空白处可锁住鼠标，Esc 释放'],
  ['滚轮 / − ＋','连续拉近或拉远，穿过第一人称、跟随与高空全景'],['F','切换第一、第三人称'],
  ['9','四境星图。拖动旋转，滚轮缩放。选一座浮岛，点灯火挑落脚点。M 查看当地舆图，Esc 返回'],
  ['8','在纸灯上画画。C 换底纹，1 到 5 换色，退格撤笔，空格放灯。升空后拖动环视，F 改变距离，R 重画'],
  ['7','排路线。依次点地名、路面或野外空地，加至 16 站。拖动序号或选中站名按左右键换序，G 沿路漫游'],
  ['M','立体舆图。左拖旋转，右拖或 WASD 平移，点地名或任意路段预览路线'],
  ['空格 / G','空格开启或取消引路，G 沿路漫游。移动时随时接手'],
  ['E','在金色灯台旁调查。点亮后可以重读手记'],['J','游记。点罗盘右上角放大，用方向键预览路线，回车选定，或打开立体舆图'],
  ['0','查看四境行灯。拖动或用方向键转灯，选择宝石可引路、漫游或重读手记。'],
  ['1 — 4','切换大境。每处分别记住落脚点'],['R','回到本境入口，在舆图中复位视角'],
  ['5','天气。每个大境可以单独选择随天时、当地天气或晴朗。里境有屋顶，不受天气影响。'],
  ['6','在地表定位折光台。登台按 E，拖动视角让三道铜环重合。空格辅助，R 重试。'],
  ['T / V','切换实景和 ASCII，调整画质或字符密度'],['N / H','开关声音，隐藏或恢复界面'],
  ['Q / X','观察已遇见的生灵，或在里境环视中央装置。按 X 可保存无界面实机照片'],
  ['Y','查看本境空中航线。到站按 Y 搭乘，途中按 Y 到站，R 返回出发地'],
  ['B','自由取景。时间暂停，WASD 移动镜头，Q 降 E 升，点按对焦，C 换画幅，X 拍照'],
  ['Z','放飞或收回纸鹤。WASD 飞行，空格上升、C 下降，F 切换视角，E 在舆图标记下方道路。'],
  ['E / L','操作景盘。拖动一环，或用 1–3 选环、A/D 转动。拼好后按 L 切换本境光景。'],
  ['K / I','K 进入里境或返回地表，两边各自保存位置。里境中按 M 打开舆图，I 切换显示楼层。'],
  ['C / Y','野外按 C 跟着向导找三件物品，G 自动跟随，Y 近看向导。先在舆图放下路标，再按 C，就能请它带到标记处。'],
  ['O / Q','O 往返野外与地表。野外可以离开小路，按 L 换时辰，Q 打开寻景相簿。'],
  ['E / 回车','在野外取景地按 E。拖动构图或按空格对准，回车把画面收入相簿。X 另存大图。'],
  ['回车','进屋后和主人交谈、递信，E 直接动手。收下的信也能在野外相簿里点「去送信」。'],
  ['U','在舆图寻找还没走过的路，再按换一条。青色光点标出脚下走过的路。'],
  ['C','点齐本境的灯后，登高观星。四境灯齐可回看终章'],
  ['P / Esc','暂停并打开设置和存档，再按返回']];
// Keep the selected stop visible without scrolling the header or the other column.
function revealStop(row){
  if(!row||!row.getClientRects().length)return;
  const list=row.parentElement,box=row.getBoundingClientRect();
  const top=list.getBoundingClientRect().top+list.clientTop;
  if(box.top<top)list.scrollTop+=box.top-top;
  else if(box.bottom>top+list.clientHeight)list.scrollTop+=box.bottom-top-list.clientHeight;
}
function showPanel(kind='journal',index=region,initial=-1,filter=terrain.open?'album':terrain.inside?'vault':'lights'){
  closeCompass?.();
  const inside=filter==='vault',album=filter==='album',area=album?'field':inside;
  if(busy)return;
  closePlanner();
  save();keys.clear();restPad();reveal();document.exitPointerLock?.();drag=null;
  book=kind;paused=kind==='settings';soundscape.update(true);
  const panel=$('#panel');panel.hidden=false;panel.replaceChildren();
  $('#ui').classList.add('open');panel.style.setProperty('--ink',themes[index]);
  panel.dataset.page=filter;panel.dataset.kind=kind;
  if(lampPose){lampPose=null;refreshScene=true}
  const shell=make('div',panel,'folio');
  const bar=make('div',shell,'folio-top');
  make('strong',bar,'mast','行灯记');
  for(const [id,name] of [['journal','游记'],['journey','旅程'],['settings','设置与存档'],['help','操作']]){
    const b=button(bar,name,()=>showPanel(id,book==='journey'?lampPose.side:index),kind===id?'selected':'');
    b.setAttribute('aria-pressed',kind===id);
  }
  const tools=make('div',bar,'folio-tools');
  button(tools,'全屏',toggleScreen,'fullScreen');syncScreen();
  make('span',button(tools,'返回',closePanel,'back'),'escapeHint','Esc');
  if(kind==='journey'){journeyPage(panel,shell,index,initial);return}
  const spread=make('div',shell,'spread');
  const left=make('aside',spread,'folder'),main=make('section',spread,'leaf');
  const world=chapterMap(index,area),ch=travelLog(index,world);
  const count=bitCount(ch.lit);
  const stage=['风雪','林间','流沙','晚霞'][index];
  make('div',left,'chapterNo','卷 '+['一','二','三','四'][index]+'　/　'+stage);
  make('h1',left,'',world.name||names[index]);
  const text=make('div',left,'legend');
  make('span',text,'',(album?'寻景 ':inside?world.item+' ':'灯火 ')+count+' / '+world.maxLit);
  make('span',text,'','足迹 '+bitCount(ch.seen)+' / '+world.sites.length);
  if(kind==='journal'&&!area)sealCollection(left,index);
  const chart=make('div',left,'chart');
  const read=make('div',left,'read');
  let heading=make('h2',read,'',world.sites[zone]?.name||names[index]);
  const description=make('p',read,'',subheads[index]);
  if(kind==='journal'){
    let current=-1;
    const tabs=make('div',main,'regions');
    worlds.forEach((w,i)=>{
      const b=button(tabs,names[i],()=>showPanel(kind,i,-1,filter),i===index?'selected':'');
      const scene=chapterMap(i,area),n=bitCount(travelLog(i,scene).lit);
      make('span',b,'',n===scene.maxLit?'✦':String(n).padStart(2,'0'));
    });
    const row=make('div',main,'catalog');
    for(const [name,id] of [['手记','lights'],['未点亮','todo'],['全部地点','all'],['里境','vault'],['寻景相簿','album']]){
      button(row,name,()=>showPanel(kind,index,-1,id),id===filter?'selected':'');
    }
    if(album){
      const total=prints.reduce((n,p)=>n+Object.keys(p).length,0);
      make('span',row,'','相片　'+total+' / 12');
      albumPage({index,world,main,chart,heading,description,initial});
      panel.focus({preventScroll:true});return;
    }
    if(!inside&&chapterDone(index))button(row,allDone()?'四境同辉':'观星',async()=>{
      closePanel();
      if(index!==region||areaOf())await change(index);
      if(index!==region||dead||busy)return;
      if(ride)disembark(false,true);
      view.watch=null;epilogue();
    },'selected');
    if(inside)make('span',row,'',world.item+' '+count+' / '+world.maxLit);
    else make('span',row,'','点灯　'+chapters.reduce((n,s)=>n+bitCount(s.lit),0)+' / '+worlds.reduce((n,w)=>n+w.maxLit,0));
    const list=make('div',main,'notes');
    const controls=make('div',main,'page-actions');
    const counter=make('span',controls,'distance');
    const move=async mode=>{
      if(current<0)return;
      const id=current;
      if(mode==='map')return locateOnAtlas(index,world,id);
      closePanel();
      if(mode==='gate'){
        const next=id===world.fieldGate?'field':!inside;
        if(chapterMap(index,next)!==terrain)await change(index,false,false,next);
        return;
      }
      if(world!==terrain)await change(index,false,false,inside);
      if(index!==region||busy||dead)return;
      view.watch=null;
      if(ride)disembark(false,true);
      if(mode==='watch'){study();return}
      if(mode==='puzzle'){visit(id);atCourt(id)?beginCourt():startInstrument();return}
      if(mode==='light'){changeLight();return}
      if(mode==='ride'){board(id);return}
      if(mode==='jump')visit(id);
      else{
        survey(false);
        if(mode==='follow')startWalk(id);else routeTo(id);
      }
    };
    for(const [name,id] of [['舆图定位','map'],['引路','guide'],['沿路漫游','follow'],['直接前往','jump']]){
      button(controls,name,()=>move(id));
    }
    const door=button(controls,inside?'返回'+names[index]:'进入'+worlds[index].inner.name,()=>move('gate'),'watch');
    const fly=button(controls,'乘'+world.flight?.name,()=>move('ride'),'watch');
    const watch=button(controls,'观察',()=>move('watch'),'watch');
    const lens=button(controls,'转景盘',()=>move('puzzle'),'watch');
    const light=button(controls,ch.alternate?'恢复原景':chaptersLight[index],()=>move('light'),'watch');
    const rows=new Map();
    function display(i){
      if(!rows.has(i)){showPanel(kind,index,i,'all');return}
      const before=rows.get(current);
      if(before)read.scrollTop=0;
      if(current!==i){
        before?.classList.remove('chosen');rows.get(i).classList.add('chosen');
        current=i;
      }
      const site=world.sites[i];
      const special=i===world.sight?.site,found=has(ch.lit,i);
      door.hidden=!isEntrance(world,i);
      door.textContent=inside?'返回'+names[index]:'进入'+(i===world.fieldGate?world.field:world.inner).name;
      const court=atCourt(i,world);
      lens.hidden=i!==world.dial?.site&&!court;
      lens.textContent=court?(ch.unfolded?'重看机关':'登上折光台'):'转景盘';
      light.hidden=i!==world.dial?.site||!ch.revealed;
      watch.hidden=inside?!(i===world.portal||site.action):!special||!found;
      watch.textContent=inside?'环视'+relics[index].name:'观察';
      fly.hidden=otherStop(world.flight,i)<0;
      heading.textContent=site.name+(special&&found?' · '+wonders[index].name:'');
      description.textContent=has(ch.lit,i)?site.note:site.action?site.action+'。':has(ch.seen,i)?'曾在此处驻足。':'还没有来过这里。';
      if(i===world.portal){
        heading.textContent=inside?site.name+' · 出口':site.name+' · 入口';
        description.textContent=inside?(count===world.maxLit?world.finish:world.hint):
          '从这里进入'+world.inner.name+'。'+world.inner.hint;
      }
      if(i===world.fieldGate){
        heading.textContent=site.name+' · '+world.field.name;
        description.textContent=world.field.hint+'　已收录 '+bitCount(chapters[index].field.lit)+' / 3';
      }
      if(court){
        heading.textContent=site.name+' · '+figures[index].name;
        description.textContent=ch.unfolded?figures[index].note:'沿岔路登台，绕着机关转动视角，让三道铜环合成一圈。';
      }
      if(i===world.dial?.site){
        heading.textContent=site.name+' · '+world.dial.name;
        description.textContent=ch.revealed?'已拼合景盘。随时可以重看「'+chaptersLight[index]+'」。':
          '把三枚金钉转向上方，拼出「'+world.dial.name+'」。解开后可在全境切换光景。';
      }
      if(i===SEAL){
        heading.textContent=site.name+' · '+keepsakes[index].name;
        description.textContent=ch.seal?keepsakes[index].note:'在'+site.name+'找到一枚纪念章，把它别在背包上。';
      }
      if(special)description.textContent=found?wonders[index].note:site.action+'。附近有生灵的踪迹。';
      counter.textContent='沿路 '+focus(i)+' m';
      revealStop(rows.get(i));
    }
    const focus=borderMap(chart,index,display,inside);
    world.sites.forEach((site,i)=>{
      const lit=has(ch.lit,i),seen=has(ch.seen,i);
      if(filter==='todo'&&(atCourt(i,world)?ch.unfolded:!site.action||lit))return;
      if(filter==='lights'&&!site.action&&i!==SEAL&&!isEntrance(world,i)&&i!==world.dial?.site&&!atCourt(i,world))return;
      const b=button(list,'',()=>display(i),(lit||i===SEAL&&ch.seal||i===world.dial?.site&&ch.revealed||atCourt(i,world)&&ch.unfolded)?'noted':'');
      make('span',b,'mark',atCourt(i,world)?(ch.unfolded?'✺':'◌'):i===world.fieldGate?'△':i===world.portal?'◇':i===world.dial?.site?'◈':i===SEAL?(ch.seal?'◉':'◎'):lit?'✦':site.action?'◇':seen?'·':'–');
      make('strong',b,'',site.name);
      make('span',b,'paper',atCourt(i,world)?courtHint(index):i===world.fieldGate?'通往'+world.field.name:i===world.portal?(inside?'返回'+names[index]:'通往'+world.inner.name):i===world.dial?.site?wheelHint(index)+'　·　'+world.dial.name:i===SEAL?sealLabel(index):i===world.sight?.site?(lit?'遇见'+wonders[index].name:site.action+'　·　生灵踪迹'):lit?site.note:site.action|| (seen?'已到过':'未到过'));
      rows.set(i,b);
    });
    if(!rows.size){
      controls.hidden=true;heading.textContent='灯火已齐';
      description.textContent=names[index]+'的每座灯台都亮了。';
      make('p',list,'finished','此境已记完。选“全部地点”，仍可沿旧路漫游。');
    }else{
      const first=[initial,world===terrain?aim:-1,world===terrain?waypoint:-1,
        ...Array.from(rows.keys()).filter(i=>world.sites[i].action&&!has(ch.lit,i)),rows.keys().next().value].find(id=>rows.has(id));
      display(first);
    }
  }else{
    borderMap(chart,index,null,area)(aim);
    if(kind==='settings'){
      text.textContent='已暂停　·　'+(storageOK?'已保存到当前浏览器':'浏览器无法保存');
      heading.textContent='行囊';
      description.textContent='换设备或移动游戏文件前，记得把游记导出，带上这段旅程。';
      settingsPage(main);
    }else{
      heading.textContent='循灯而行';
      description.textContent='可随时换境。走到岔路，看看高处与脚下的桥。';
      main.tabIndex=0;main.setAttribute('aria-label','操作说明');
      const table=make('div',main,'manual');
      for(const [key,action] of steps){
        make('kbd',table,'',key);make('span',table,'',action);
      }
    }
  }
  (kind==='help'?main:panel).focus({preventScroll:true});
}
function settingsPage(main){
  function option(caption,choices,read,update){
    const row=make('div',main,'option');
    make('span',row,'',caption);
    const buttons=[];
    function sync(){
      for(const [b,value] of buttons){
        const on=read()===value;b.classList.toggle('selected',on);
        b.setAttribute('aria-pressed',on);
      }
    }
    for(const [title,value] of choices){
      const b=button(row,title,async()=>{
        if(value!==read()){await update(value);save();sync()}
      });
      buttons.push([b,value]);
    }
    sync();
  }
  function slider(title,key,lo,hi,step){
    const label=make('label',main,'option');
    make('span',label,'',title);const control=make('input',label);
    control.type='range';control.min=lo;control.max=hi;control.step=step;control.value=options[key];
    const number=make('output',label,'',Math.round(control.value*100)+'%');
    control.oninput=()=>{
      options[key]=Number(control.value);
      number.textContent=Math.round(control.value*100)+'%';
      soundscape.update(true);
    };
    control.onchange=save;
  }
  const yesno=[['关',false],['开',true]];
  const exits=make('div',main,'file-tools');
  button(exits,'继续游戏',closePanel,'selected');
  button(exits,'返回标题',returnHome,'homeButton');
  option('画面',[['实景',true],['ASCII',false]],()=>realistic,v=>{realistic=v});
  option('实景画质',[['流畅',0],['均衡',1],['精细',2]],()=>fidelity,v=>{fidelity=v;resize()});
  option('字符密度',[['疏',.78],['中',1],['密',1.32]],()=>quality,v=>{quality=v;resize()});
  option('本境天气',[['随天时',0],[frontNames[region],1],['晴朗',2]],()=>weatherMode(),v=>setWeather(v,false));
  slider('环视灵敏度','sensitivity',.4,2,.05);
  option('反转纵向',yesno,()=>options.invert,v=>options.invert=v);
  option('减少镜头晃动',yesno,()=>options.still,v=>options.still=v);
  option('环境音与脚步',yesno,()=>soundscape.enabled,()=>soundscape.toggle());
  slider('音量','volume',0,1,.05);
  const area=make('div',main,'storage'),tools=make('div',area,'file-tools');
  const status=make('p',area,'',storageOK?'进度会自动保存在当前浏览器。':'本地存储不可用，请在离开前导出游记。');
  const confirm=make('div',area,'file-tools');
  function preview(data,name){
    confirm.replaceChildren();
    status.textContent='载入“'+name+'”将替换当前旅程。';
    button(confirm,'确认载入',()=>useProfile(data),'selected');
    button(confirm,'取消',()=>{confirm.replaceChildren();status.textContent='已保留当前旅程。'});
  }
  button(tools,'导出游记',exportProgress);
  button(tools,'导入游记',()=>{confirm.replaceChildren();chooseProgress(status,preview)});
  const old=backupProfile();
  if(old)button(tools,'恢复上次导入前的游记',()=>preview(old,names[old.region]+' · 导入前'));
}

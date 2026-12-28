// The field camera works in the same perspective, crop and world units as
// the viewfinder. No pre-rendered views or reference photos enter a booklet.
function pictureTitle(entry,index){
  const time=entry.night?['极光夜','萤火夜','灯市黄昏','夕照']:['破晓','夏日','午后','蓝天'];
  return (entry.real?'实景':'ASCII')+'　·　'+time[index];
}
function seekPicture(id){
  const spot=terrain.sites[id],subject=spot?.subject;
  if(!terrain.open||!subject||photo||scout||ride||instrument||busy||book)return;
  if(aim!==-1)toggleTrail();
  startPhoto();
  if(!photo)return;
  photo.subject=subject;photo.hide=true;photo.print=false;
  photo.home={...photo.home,eye:[spot.p[0],spot.p[1]+1.71,spot.p[2]]};
  const lens=portraitLens();
  const delta=clamp(angle(view.rot-lens.yaw),-.81,.81);
  photo.eye=lens.eye;
  photo.yaw=lens.yaw+delta;
  photo.tilt=mix(view.tilt,lens.tilt,.51);
  photo.q=clamp((uniforms[11]+lens.q)*.5,.43,7.81);
  $('#assign').hidden=false;
  label($('#subjectName'),subject.name);
  $('#studio').classList.add('onAssignment');
  frameCrop();syncStudio();syncAssignment();
}
function portraitLens(){
  const p=photo,s=p.subject;
  const eye=p.home.eye.slice(),range=flat(eye,s.p);
  const yaw=atan2(s.p[0]-eye[0],eye[2]-s.p[2]);
  const tilt=atan2(eye[1]-s.p[1],range);
  const [,,width,height]=cropFrame(innerWidth,innerHeight,p.crop);
  const q=clamp(.69*min(width,height)*length3(eye,s.p)/(innerHeight*s.r),.41,7.81);
  return {eye,yaw,tilt,q};
}
function arrangePicture(){
  Object.assign(photo,portraitLens(),{focus:[.5,.5],locked:false,measure:false,aperture:0,ev:0,
    hide:true,confirmUntil:0,quiet:false});
  photo.aimUntil=0;keys.clear();restPad();
  frameCrop();syncStudio();
}
// Check the center projection against the actual crop. For a target that
// has a volume (a cottage or a dome), an intersection on the near surface
// is expected. A different wall or hillside in front of it invalidates it.
function inspectPicture(){
  const {eye,yaw,tilt,q,subject:s,crop}=photo;
  const x=s.p[0]-eye[0],y=s.p[1]-eye[1],z=s.p[2]-eye[2];
  const distance=hypot(x,y,z),side=cos(yaw)*x+sin(yaw)*z,along=sin(yaw)*x-cos(yaw)*z;
  const up=cos(tilt)*y+sin(tilt)*along,depth=cos(tilt)*along-sin(tilt)*y;
  const [,,w,h]=cropFrame(innerWidth,innerHeight,crop);
  const scale=.5*innerHeight*q/max(.01,depth);
  const dx=side*scale/w,dy=-up*scale/h,ratio=scale*2*s.r/min(w,h);
  let tip='';
  if(distance<s.r*1.031)tip='后退一点';
  else if(depth<=.04||abs(dx)>.308&&abs(dx)>=abs(dy))tip=side>0?'向右转　→':'←　向左转';
  else if(abs(dy)>.308)tip=up>0?'向上看　↑':'向下看　↓';
  else if(ratio<.335)tip='拉近一点　＋';
  else if(ratio>1.128)tip='拉远一点　−';
  else{
    const cast=model.castCamera(eye,s.p);
    if((1-cast)*distance>s.r*1.022+.326)tip='前景遮挡，换个位置';
  }
  return {tip,ratio,dx,dy};
}
function syncAssignment(){
  if(!photo?.subject)return;
  const p=photo,entry=prints[region][p.subject.id];
  const sig=[...p.eye,p.yaw,p.tilt,p.q,p.crop,innerWidth,innerHeight].join('/');
  if(sig!==p.lastCheck){
    p.lastCheck=sig;p.verdict=inspectPicture();p.confirmUntil=0;
  }
  const ready=!p.verdict.tip,confirm=p.confirmUntil>performance.now();
  const pane=$('#assign');
  pane.classList.toggle('ready',ready);
  label($('#compositionHint'),!ready?p.verdict.tip:confirm?'再次按下替换旧照':'可以收录');
  label($('#savePrint span'),confirm?'确认替换':entry?'重拍':'收录');
  $('#savePrint').disabled=!ready||p.print;
}
function queuePrint(){
  const p=photo;
  if(!p?.subject||p.print)return;
  syncAssignment();
  if(p.verdict.tip){cameraNotice(p.verdict.tip);return}
  if(prints[region][p.subject.id]&&!(p.confirmUntil>performance.now())){
    p.confirmUntil=performance.now()+5200;syncAssignment();return;
  }
  p.print=true;refreshScene=true;
}
// Some canvas encoders include the monitor ICC profile and a VP8X header.
// The drawing surface is sRGB. Keep just the single opaque VP8 picture.
function stillWebP(url){
  if(!url.startsWith(printPrefix))return '';
  const raw=atob(url.slice(printPrefix.length));
  if(raw.slice(8,16)==='WEBPVP8 ')return url;
  const word=i=>raw.charCodeAt(i)+raw.charCodeAt(i+1)*256;
  for(let i=12;i+8<=raw.length;){
    const size=word(i+4)+65536*word(i+6),end=i+8+size+(size&1);
    if(end>raw.length)break;
    if(raw.slice(i,i+4)==='VP8 '){
      const length=end-i+4;
      return printPrefix+btoa('RIFF'+String.fromCharCode(length&255,(length>>8)&255,(length>>16)&255,0)+'WEBP'+raw.slice(i,end));
    }
    i=end;
  }
  return '';
}
function takePrint(){
  const p=photo,s=p.subject;
  p.print=false;
  // Recheck here in case the player moved while a style transition ran.
  const result=inspectPicture();
  if(result.tip){cameraNotice(result.tip);return}
  const [x,y,w,h]=cropFrame(canvas.width,canvas.height,p.crop);
  const frame=document.createElement('canvas');
  let src='';
  try{
    for(const [size,compression] of [[720,.876],[644,.802],[552,.756],[480,.667],[388,.58]]){
      const r=min(1,size/max(w,h));
      frame.width=max(1,Math.round(w*r));frame.height=max(1,Math.round(h*r));
      const ctx=frame.getContext('2d',{alpha:false});
      ctx.imageSmoothingQuality='high';
      ctx.drawImage(canvas,x,y,w,h,0,0,frame.width,frame.height);
      src=stillWebP(frame.toDataURL('image/webp',compression));
      if(!src)src=frame.toDataURL('image/jpeg',compression);
      if(src.length<=printLimit)break;
    }
  }catch{cameraNotice('相片未能保存，请重试');return}
  const ch=travelLog(),id=s.id,entry={src,real:realistic,night:!!ch.twilight};
  if(!checkPrint(entry)){cameraNotice('浏览器未能写入照片，请换个画幅重试');return}
  const first=!has(ch.lit,id);
  prints[region][id]=entry;sheetDirty=true;
  ch.seen|=1<<id;ch.lit|=1<<id;
  terrain.firstLight[id]=clock;
  const complete=bitCount(ch.lit)===terrain.maxLit;
  activeNote=id;pulse=1;
  stopPhoto();save();
  if(first)soundscape.signal();else soundscape.click();
  const title=(first?'收录':'重拍')+'「'+s.name+'」　'+bitCount(ch.lit)+' / '+terrain.maxLit;
  message(title,5.4,!storageOK?'未能自动保存，请在设置中导出游记':first&&complete?terrain.finish:terrain.sites[id].note);
  const print=$('#lastPrint');
  print.querySelector('img').src=src;
  label(print.querySelector('span'),'查看相簿');
  print.hidden=false;
  print.onclick=()=>{print.hidden=true;showPanel('journal',region,id,'album')};
  print.showUntil=clock+5.36;
}
function printButton(caption,img,i,s){
  const entry=prints[i][s.id],jpg=entry.src.startsWith(printJPEG);
  const name='行灯记-'+worlds[i].field.name+'-'+s.name+'-'+(entry.real?'实景':'ASCII');
  const save=button(caption,'保存照片',async()=>{
    save.disabled=true;
    try{
      if(!jpg&&navigator.userAgent.includes('Firefox/')){
        // Some Firefox profiles won't start a WebP download. Export the
        // decoded sRGB pixels once as PNG. Keep the original in the journal.
        await img.decode();
        const frame=document.createElement('canvas');
        frame.width=img.naturalWidth;frame.height=img.naturalHeight;
        frame.getContext('2d',{alpha:false}).drawImage(img,0,0);
        const png=await new Promise(done=>frame.toBlob(done,'image/png'));
        if(!png)throw Error();
        downloadBlob(png,name+'.png');
      }else{
        const bytes=embeddedBytes(entry.src.slice((jpg?printJPEG:printPrefix).length));
        downloadBlob(new Blob([bytes],{type:jpg?'image/jpeg':'image/webp'}),name+(jpg?'.jpg':'.webp'));
      }
      save.textContent='保存照片';
    }catch{save.textContent='重试保存'}
    finally{save.disabled=false}
  });
}

// Twelve small line engravings are clues when a space is empty. Once a
// picture is taken the player's own photograph occupies the frame instead.
function vignette(parent,index,slot){
  const motifs=[
    ['M9 31 28 15 47 31M15 27V43H42V27M23 43V31H32V43M32 19V8H38V24M47 37 62 24 78 37M52 33V44H73V33M33 4Q42 3 39 0',
     'M14 46 23 33 28 38 32 32M35 45 38 19H51L54 45M32 18H57L45 9ZM38 20H52V27H38ZM43 29V34M23 44H69M45 3V8',
     'M4 47 7 26 25 14 46 10 68 16 80 39M11 46 18 29Q41 8 60 28L72 46M23 25 20 34 30 21 34 28 38 19 43 31 46 20 53 26M12 48H77'],
    ['M5 35Q25 30 42 9Q55 28 78 35Q41 29 5 35M42 5V11M21 34V44M29 33V44M55 33V44M63 34V44M15 44H68M10 49H29M37 49H74',
     'M14 46V30A28 28 0 0 1 70 30V46M26 46V30A16 16 0 0 1 58 30V46M8 44H33M51 44H77M17 12Q29 8 26 18T36 23M53 5Q50 17 62 17T74 29',
     'M4 45C11 4 52 26 59 4M15 45Q33 17 61 26L70 46M69 5Q63 24 81 40M23 21Q9 17 11 26Q15 28 23 21M43 15Q37 6 30 12Q30 18 43 15M42 47H72M21 43H51'],
    ['M7 37Q42 45 77 37L69 45H15ZM20 21H64Q42 36 20 21M39 27V38M45 27V38M35 11H49L42 21ZM23 26Q13 19 12 34M61 26Q68 19 72 34M42 4V10',
     'M14 27Q18 12 42 7Q66 12 70 27ZM42 2V9M17 29V46H67V29M24 43V37Q30 28 36 37V43M48 43V37Q54 28 60 37V43M27 27Q30 12 42 7Q55 12 57 27',
     'M12 7H71M42 8V16M24 38C36 31 25 15 42 15S48 31 60 38ZM29 34H55M37 40Q42 49 47 40M15 16V25L9 31H21L15 25M69 16V25L63 31H75L69 25'],
    ['M33 35C11 17 25 3 42 3S73 17 51 35ZM35 34 38 41H46L49 34M37 44H47L45 49H39ZM32 26Q24 8 42 3Q60 8 52 26L42 17Z',
     'M12 47V30Q15 6 42 6Q69 6 72 30V47M24 47V30Q27 16 42 17Q57 16 60 30V47M7 47H32M52 47H78M14 24Q22 10 30 22T43 11Q51 5 53 15T67 16',
     'M27 47 32 21 42 12 52 21 57 47ZM41 24 17 14 19 8 41 24 58 5 63 9 42 24 66 35 62 40 42 24 25 42 20 39 42 24M40 47V38H45V47']
  ];
  const ns='http://www.w3.org/2000/svg';
  const svg=document.createElementNS(ns,'svg');
  svg.setAttribute('viewBox','0 0 84 52');svg.setAttribute('aria-hidden','true');
  const mark=document.createElementNS(ns,'path');
  mark.setAttribute('d',motifs[index][slot]);
  svg.append(mark);parent.append(svg);
}
function inspectPrint(index,subject){
  const frame=make('dialog',$('#panel'),'lightbox');
  const sheet=make('figure',frame);
  const image=make('img',sheet);
  image.alt=subject.name;image.src=prints[index][subject.id].src;
  const caption=make('figcaption',sheet);
  make('strong',caption,'',subject.name);
  printButton(caption,image,index,subject);
  const back=button(caption,'返回相簿',()=>frame.close());
  frame.addEventListener('close',()=>frame.remove());
  frame.onclick=e=>{if(e.target===frame)frame.close()};
  frame.onkeydown=e=>e.stopPropagation();
  frame.showModal();back.focus();
}
function albumPage({index,world,main,chart,heading,description,initial}){
  const page=prints[index],ch=chapters[index].field;
  const group=make('div',main,'contact');
  const cards=world.subjects.map((s,k)=>{
    const entry=page[s.id];
    const b=button(group,'',()=>select(s.id));
    const window=make('span',b,'printWindow');
    if(entry){
      const img=make('img',window);
      img.src=entry.src;img.alt='';
    }else vignette(window,index,k);
    make('strong',b,'',s.name);
    make('small',b,'',entry?pictureTitle(entry,index):world.sites[s.id].name);
    return b;
  });
  const strips=make('div',main,'pictureRoute');
  const dropdown=make('select',strips,'');
  dropdown.setAttribute('aria-label','野外地点');
  world.sites.forEach((s,i)=>{
    const symbol=atWorkshop(i,world)?(ch.letter?'✦　':'✧　'):s.action?has(ch.lit,i)?'✦　':'◇　':has(ch.seen,i)?'·　':'　 ';
    make('option',dropdown,'',symbol+s.name).value=i;
  });
  const choose=make('option',dropdown,'','选择地点');
  choose.disabled=choose.hidden=true;choose.value='';
  const dist=make('span',strips,'distance');
  const house=world.shelter?.id;
  const mail=house==null?null:button(strips,ch.letter?'✦　已收来信':'✧　旅人来信',()=>select(house),'readLetter');
  const friend=rambles[index],found=ch.found||0;
  const tale=button(strips,friend.name+'　'+found+' / 3',()=>selectTale(),'readTale');
  const focus=borderMap(chart,index,select,'field');
  dropdown.onchange=()=>select(Number(dropdown.value));
  let current;
  const picture=make('div',main,'proof');
  const actions=make('div',main,'page-actions printActions');
  const go=async mode=>{
    const id=current;
    if(mode==='map')return locateOnAtlas(index,world,id);
    closePanel();
    if(mode==='back'){
      if(terrain!==worlds[index])await change(index);
      return;
    }
    if(terrain!==world)await change(index,false,false,'field');
    if(terrain!==world||dead||busy)return;
    if(mode==='follow'||mode==='walk'){
      survey(false);if(mode==='follow')startWalk(id);else routeTo(id);
    }else{
      visit(id);
      if(mode==='camera'){if(id===house)openDesk();else seekPicture(id)}
    }
  };
  for(const [text,mode] of [['返回地表','back'],['舆图定位','map'],['引路','walk'],['沿路漫游','follow'],['直接前往','visit']])
    button(actions,text,()=>go(mode));
  const shutter=button(actions,'前往取景',()=>go('camera'),'watch');
  function selectTale(){
    heading.parentElement.scrollTop=0;
    const complete=found===3;
    tale.setAttribute('aria-pressed','true');
    mail?.setAttribute('aria-pressed','false');
    cards.forEach(b=>b.setAttribute('aria-pressed','false'));
    heading.textContent=friend.title;
    description.textContent=complete?'和'+friend.name+'走过的路，已经记在这里。':
      '跟上'+friend.name+'，寻找散落在野外的三件'+friend.thing+'。靠近它们就能收起。';
    picture.classList.remove('filled');picture.replaceChildren();actions.hidden=true;
    make('strong',picture,'',complete?friend.title:friend.name+'　·　'+friend.thing+'　'+found+' / 3');
    make('p',picture,'letterText',complete?friend.memory:found?friend.clues[found-1][2]:
      '在'+world.name+'等了一会儿，'+friend.name+'回过头，像是要带我去什么地方。');
    make('small',picture,'letterNumber','寻踪手记　'+chapters.filter(c=>c.field.found===3).length+' / 4');
    const links=make('div',picture,'companionActions');
    async function withGuide(look){
      closePanel();
      if(terrain!==world)await change(index,false,false,'field');
      if(terrain!==world||dead||busy)return;
      view.watch=null;survey(false);
      if(look){mateView();return}
      if(view.mate.mode==='pin')releaseMate(true);
      if(aim!==-1&&!trailMark?.scent)toggleTrail();
      if(!view.mate.mode)mateCommand();
      if(!complete&&view.mate.mode==='trace'&&!view.mate.cruise)assistMate();
    }
    button(links,'近看'+friend.name,()=>withGuide(true));
    button(links,complete?'请它带路去'+letters[index].title:found?'继续寻踪':'一起寻踪',()=>withGuide(false));
    dropdown.value='';dist.textContent=friend.name+'同行';
  }
  function select(id){
    heading.parentElement.scrollTop=0;
    actions.hidden=false;tale.setAttribute('aria-pressed','false');
    current=id;dropdown.value=id;
    const site=world.sites[id],s=site.subject,entry=page[id];
    const slot=world.subjects.findIndex(u=>u.id===id);
    cards.forEach((b,i)=>b.setAttribute('aria-pressed',String(i===slot)));
    shutter.hidden=!s&&id!==house;
    shutter.textContent=id===house?deskName(index):entry?'前往重拍':'前往取景';
    mail?.setAttribute('aria-pressed',String(id===house));
    heading.textContent=site.name;
    description.textContent=entry?site.note:s?'抵达后按 E，拍下「'+s.name+'」。':id===0&&bitCount(ch.lit)===3?world.finish:world.hint;
    dist.textContent='沿路 '+focus(id)+' m';
    picture.replaceChildren();picture.classList.toggle('filled',!!entry);
    if(id===house){
      const a=letters[index];
      description.textContent=ch.letter?'收到了'+a.by+'的来信。':'沿路走进'+a.title+'，'+a.action+'。';
      make('strong',picture,'',ch.letter?a.name:'尚未拆封的信');
      make('p',picture,'letterText',ch.letter?a.line:'到'+a.title+'，看看桌上留下了什么。');
      if(ch.letter){
        const target=receivedBy(index),to=hosts[target];
        make('small',picture,'',a.by+(ch.delivered?'　·　'+to.name+' 已收信':''));
        button(picture,ch.delivered?'探望'+to.name+' · 重温回信':'去送信 · '+letters[target].title,()=>bringMail(index),'run-post');
      }
      make('small',picture,'letterNumber','旅人来信　'+chapters.filter(c=>c.field.letter).length+' / 4');
    }else if(entry){
      const large=button(picture,'',()=>inspectPrint(index,s),'enlarge');
      const img=make('img',large);
      img.alt='放大查看「'+s.name+'」';img.src=entry.src;
      const caption=make('div',picture,'legend');
      make('strong',caption,'',s.name);
      button(caption,'放大查看',()=>inspectPrint(index,s));
      printButton(caption,img,index,s);
    }else{
      if(s)vignette(picture,index,slot);
      make('strong',picture,'',s?s.name:site.name);
      make('p',picture,'',s?'在取景地拖动镜头，按回车收录。空格可以帮你对准。':world.hint);
    }
  }
  if(initial===-2){selectTale();return}
  const choice=[initial,terrain===world?waypoint:-1,terrain===world?aim:-1].find(n=>n>=0&&world.sites[n]&&(n===initial||n===house||world.sites[n].subject));
  select(choice??(world.subjects.find(s=>!page[s.id])||world.subjects[0]).id);
}

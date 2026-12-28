// The file build never makes a network request. Even on a web server, only
// save a second copy of this large page if the player explicitly asks for it.
const distribution={state:'把这一页保存在浏览器里，断网后也能从同一地址继续。',pending:false,
  saved:false,waiting:null,applying:false,bound:null};
function distributionLabel(){
  const b=$('#frontOffline'),d=distribution;
  label(b,d.waiting?'更新游戏':'离线');
  b.title=d.state;
  if(foyer.shown&&foyer.page==='offline')frontPage('offline');
}
function offlinePage(list,action){
  const d=distribution;
  make('h2',list,'',d.waiting?'发现新版本':'离线游玩');
  make('p',list,'',d.state).id='offlineInfo';
  if(d.waiting){
    action('更新并重启',()=>{
      d.applying=true;
      d.waiting.postMessage('apply-update');
    });
  }else if(!d.saved&&!d.pending){
    action('保存本页',()=>connectOffline(true));
  }
  make('p',list,'','进度保存在当前浏览器。换设备或清除网站数据前，请先导出游记。');
}
function initDistribution(){
  if(!/^https?:$/.test(location.protocol)||window!==window.top||
     !isSecureContext||!navigator.serviceWorker||!/(?:\/|\/index\.html)$/.test(location.pathname))return;
  const b=$('#frontOffline');
  b.hidden=false;b.onclick=()=>frontPage('offline');
  navigator.serviceWorker.addEventListener('controllerchange',()=>{
    if(distribution.applying&&foyer.shown)location.reload();
  });
  connectOffline(false);
}
async function connectOffline(create){
  const d=distribution;
  if(create){
    if(d.pending)return;
    d.pending=true;d.state='正在保存游戏…';distributionLabel();
  }
  const fail=()=>{
    if(!d.waiting){
      d.pending=false;
      d.state='此地址未能保存网页。仍可在线游玩，也可以直接打开本地的 index.html。';
      distributionLabel();
    }
  };
  try{
    const here=new URL('./',location.href).href;
    const script=new URL('worker.js',here).href;
    let reg=await navigator.serviceWorker.getRegistration(here);
    // Never change a parent site or replace a different site's worker.
    if(reg?.scope!==here)reg=null;
    if(reg&&[reg.active,reg.installing,reg.waiting].some(worker=>worker&&worker.scriptURL!==script)){
      $('#frontOffline').hidden=true;return;
    }
    if(!reg){
      if(!create)return;
      reg=await navigator.serviceWorker.register(script,{scope:here,updateViaCache:'none'});
    }
    const update=()=>{
      if(!reg.waiting||!reg.active||reg.waiting===reg.active)return;
      d.waiting=reg.waiting;
      d.state='新版本已备好。更新会重新打开标题，同一浏览器里的游记会保留。';
      distributionLabel();
    };
    const watch=worker=>{
      if(!worker)return;
      worker.addEventListener('statechange',()=>{
        if(worker.state==='installed')update();
        if(worker.state==='redundant'&&!reg.active)fail();
      });
    };
    update();watch(reg.installing);
    if(d.bound!==reg){
      d.bound=reg;
      reg.addEventListener('updatefound',()=>watch(reg.installing));
    }
    if(!reg.active)await navigator.serviceWorker.ready;
    if(!reg.active||reg.active.scriptURL!==script)return fail();
    d.pending=false;d.saved=true;
    if(reg.active===d.waiting||!reg.waiting)d.waiting=null;
    if(!d.waiting){d.state='本机已保存游戏。断网后仍可从此地址进入四境。';distributionLabel()}
  }catch{if(create)fail();else $('#frontOffline').hidden=true}
}

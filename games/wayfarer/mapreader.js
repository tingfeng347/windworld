// The full-screen reader reuses the same compass and its route cache.
// Choose positions for map names in SVG units. At smaller sizes, leave
// lower-priority labels out instead of obscuring another marker.
function labelCompass(group,world,pins,selected){
  const box=group.ownerSVGElement.getBoundingClientRect();
  const zoom=Math.min(box.width/202,box.height/214);
  if(zoom<=0)return;
  const size=clamp(15/zoom,3.35,10.5),occupied=[];
  const ranking=i=>i===selected?0:world.sites[i].action?1:2;
  const order=pins.map((_,i)=>i).sort((a,b)=>ranking(a)-ranking(b));
  const fragment=document.createDocumentFragment();
  for(const id of order){
    const [x,y]=pins[id],name=world.sites[id].name;
    // Leave enough space for CJK ascenders, overhangs and the dark stroke
    // even when the browser includes the whole font box in a hit target.
    const width=size*name.length*1.04,w=width/2+size*.39+.35,h=size*1.015+.24;
    const a=4.9+w,b=4.9+h;
    for(const [dx,dy] of [[0,-b],[0,b],[a,0],[-a,0],[a,-h],[-a,-h],[a,h],[-a,h]]){
      const X=x+dx,Y=y+dy;
      if(Math.hypot(Math.abs(X)+w,Math.abs(Y)+h)>89)continue;
      if(pins.some(([u,v])=>Math.abs(X-u)<w+4.5&&Math.abs(Y-v)<h+4.5))continue;
      if(occupied.some(p=>Math.abs(X-p.x)<w+p.w+1&&Math.abs(Y-p.y)<2*h+.6))continue;
      const label=document.createElementNS(group.namespaceURI,'text');
      label.setAttribute('x',X);label.setAttribute('y',Y);
      label.setAttribute('font-size',size);label.setAttribute('textLength',width);
      label.setAttribute('lengthAdjust','spacingAndGlyphs');
      label.setAttribute('stroke-width',size*.27);
      label.dataset.stop=id;label.textContent=name;
      if(id===selected)label.classList.add('current');
      fragment.append(label);occupied.push({x:X,y:Y,w});
      break;
    }
  }
  group.replaceChildren(fragment);
}

let closeCompass=null;
function addCompassReader(parent,figure,world,index,pins,marks,focus,choose,reset){
  const enlarge=button(parent,'',open,'compass-open');
  enlarge.setAttribute('aria-label','放大罗盘');enlarge.title='放大罗盘';
  enlarge.innerHTML='<svg viewBox="0 0 20 20" fill="none" stroke="currentColor" stroke-width="1.5" aria-hidden="true"><path d="M2 8V2H8 M12 2H18V8 M2 12V18H8 M12 18H18V12"/></svg>';
  function open(){
    if(closeCompass||book!=='journal')return;
    const name=world.name||names[index];
    const holder=parent.parentElement,sibling=parent.nextSibling;
    const page=holder.closest('.folio');
    const reader=make('section',page.parentElement,'compass-reader');
    reader.setAttribute('aria-label',name+'罗盘');
    const top=make('div',reader,'compass-head');
    make('h2',top,'',name);
    const tools=make('div',top,'folio-tools');
    button(tools,'立体舆图',()=>locateOnAtlas(index,world,active),'compass-locate');
    button(tools,'全屏',toggleScreen,'fullScreen');syncScreen();
    const cancel=button(tools,'收起',leave,'compass-back');
    make('span',cancel,'escapeHint','Esc');
    reset();page.hidden=true;reader.append(parent);
    const namesLayer=document.createElementNS(figure.namespaceURI,'g');
    namesLayer.setAttribute('class','compass-names');
    figure.append(namesLayer);
    const options=make('div',reader,'compass-options');
    const prev=button(options,'‹',()=>step(-1)),use=button(options,'',()=>choose(active),'compass-choose');
    const next=button(options,'›',()=>step(1));
    prev.setAttribute('aria-label','上一处');next.setAttribute('aria-label','下一处');
    const title=make('strong',use),metres=make('span',use);
    use.setAttribute('aria-live','polite');
    const catalog=make('div',reader,'compass-index');
    catalog.setAttribute('role','group');
    catalog.setAttribute('aria-label','地点索引');
    function highlight(id,on){
      marks[id].classList.toggle('glance',on);
      namesLayer.querySelector('[data-stop="'+id+'"]')?.classList.toggle('glance',on);
    }
    const rows=world.sites.map((site,i)=>{
      const row=button(catalog,'',()=>choose(i));
      make('span',row,'',String(i+1).padStart(2,'0'));
      make('strong',row,'',site.name);
      row.addEventListener('pointerenter',e=>{if(e.pointerType==='mouse')highlight(i,true)});
      row.addEventListener('pointerleave',()=>highlight(i,false));
      row.addEventListener('focus',()=>highlight(i,true));
      row.addEventListener('blur',()=>highlight(i,false));
      return row;
    });
    const original=marks.findIndex(m=>m.classList.contains('target'));
    let active=Math.max(0,original);
    function redraw(){
      labelCompass(namesLayer,world,pins,active);
      revealStop(rows[active]);
    }
    const observer=new ResizeObserver(redraw);
    observer.observe(figure);
    function step(n){
      rows[active].removeAttribute('aria-current');
      active=(active+marks.length+n)%marks.length;
      rows[active].setAttribute('aria-current','location');
      title.textContent=world.sites[active].name;
      metres.textContent='沿路 '+focus(active)+' m';
      use.setAttribute('aria-label','选中'+title.textContent+'，'+metres.textContent);
      redraw();
    }
    function leave(){
      window.removeEventListener('keydown',browse,true);
      observer.disconnect();reset();namesLayer.remove();closeCompass=null;
      for(const mark of marks)mark.classList.remove('glance');
      holder.insertBefore(parent,sibling);page.hidden=false;reader.remove();
      focus(original);enlarge.focus({preventScroll:true});
      revealStop(page.querySelector('.notes .chosen'));
    }
    function browse(e){
      if(e.ctrlKey||e.metaKey||e.altKey)return;
      const n={ArrowRight:1,ArrowDown:1,ArrowLeft:-1,ArrowUp:-1}[e.key];
      if(n){e.preventDefault();e.stopPropagation();step(n);use.focus({preventScroll:true})}
    }
    // Leaving native fullscreen can return focus to the page in WebKit.
    window.addEventListener('keydown',browse,true);
    closeCompass=leave;
    step(0);use.focus({preventScroll:true});
  }
}

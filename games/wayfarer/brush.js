// Only bounded pen samples and the index of a built-in stencil enter the
// profile. No user-provided SVG, font, data URL or executable path string.
const inkLimit=3072,strokeLimit=56;
const newSilk=i=>({tint:[0,1,2,3][i],print:i,strokes:[],flown:false});
function copySilk(sheet){
  return sheet?{tint:sheet.tint,print:sheet.print,strokes:sheet.strokes.map(s=>s.slice()),flown:sheet.flown}:null;
}
function validSilk(s,strict){
  if(s==null)return null;
  const index=i=>Number.isInteger(i)&&i>=0&&i<=4;
  let n=0;
  if(index(s.tint)&&index(s.print)&&typeof s.flown==='boolean'&&Array.isArray(s.strokes)&&s.strokes.length<=strokeLimit&&
    s.strokes.every(row=>Array.isArray(row)&&row.length>0&&row.length%3===0&&(n+=row.length)<=inkLimit*3&&
      row.every((v,i)=>Number.isInteger(v)&&(i%3===2?v>=2&&v<=44:v>=0&&v<=1023))))return copySilk(s);
  if(strict)throw Error('纸灯上的笔迹无法读取');
  return null;
}
const motifs=['飞鹤','并蒂莲','衔月鲤','燕尾鸢','素纸'];
function drawMotif(ctx,index){
  ctx.save();ctx.translate(256,256);ctx.scale(2.37,2.37);
  ctx.lineWidth=3.8;
  const fill=s=>ctx.fill(new Path2D(s));
  const line=s=>ctx.stroke(new Path2D(s));
  function cut(s){
    ctx.save();ctx.globalCompositeOperation='destination-out';fill(s);ctx.restore();
  }
  function dot(x,y,r=2.91){
    ctx.beginPath();ctx.arc(x,y,r,0,2*PI);ctx.fill();
  }
  if(index===0){
    // A crane gliding over a ridge in front of a winter moon.
    dot(36,-55,28);
    cut('M 53 -77 a26 26 0 1 1 -1 0');
    dot(63,-51,2.71);dot(18,-16,1.84);
    fill('M -13 5 Q -44 -15 -77 -9 L -64 -1 L -77 -3 L -59 6 L -71 6 Q -44 21 -20 18 L -62 48 L -29 33 Q -1 32 12 9 C 29 -8 42 0 52 -5 Q 62 -11 70 -7 L 92 -7 L 72 -14 Q 67 -25 52 -15 C 35 -2 27 -17 5 -6 Q 10 -24 -9 -43 L -65 -76 L -45 -56 L -65 -67 L -41 -44 L -52 -50 Q -43 -35 -26 -26 L -36 -29 Q -15 -12 -13 5 Z');
    cut('M -42 -50 Q -7 -29 -9 -7 Q -18 -33 -42 -50 M -56 2 Q -29 4 -19 14 Q -34 7 -56 2 M 62 -15 a2 2 0 1 0 4 0 a2 2 0 1 0 -4 0');
    line('M -29 30 l -42 28 M -25 32 L -60 62 M -77 73 L -16 46 L -2 54 L 36 33 L 79 62 M 24 54 L 39 47 L 51 57');
    dot(53,16,3.2);dot(-74,-31,2.6);dot(75,36);
  }else if(index===1){
    for(const sign of [-1,1]){
      ctx.save();ctx.scale(sign,1);
      fill('M 1 39 Q -37 37 -46 -42 Q -4 -19 1 39 M -25 37 Q -72 38 -84 -9 Q -36 -4 -25 37');
      line('M -82 52 q 20 11 66 1 M -63 70 q 32 -6 62 0');
      cut('M -7 31 Q -26 -5 -34 -19 Q -27 7 -7 31 M -39 29 Q -56 13 -73 2 Q -57 20 -39 29');
      ctx.restore();
    }
    fill('M 0 -71 C 24 -44 15 -26 0 -4 C -15 -26 -24 -44 0 -71');
    dot(0,-85,4.3);dot(-66,-34,3.8);dot(66,-34,3.8);dot(0,53,4.1);
  }else if(index===2){
    fill('M -54 -47 A 39 39 0 1 1 -13 -10 Q 23 -30 1 -62 Q -28 -98 -54 -47');
    fill('M 53 18 Q 68 -14 39 -57 Q 74 -42 72 -4 Q 68 38 15 54 Q -13 62 -50 32 Q -72 16 -85 25 Q -78 5 -59 6 Q -53 -20 -24 -23 Q -47 -4 -37 15 Q -17 34 -3 25 Q -11 10 -6 4 Q 22 29 53 18');
    fill('M -6 59 Q -19 72 11 82 Q 4 74 27 56 L 66 77 Q 60 58 48 51 Q 86 39 83 16 Q 72 35 55 38 Z');
    cut('M 59 -25 a4 4 0 1 0 8 0 a4 4 0 1 0 -8 0 M 18 41 Q 50 42 65 13 Q 41 38 18 41');
    dot(-29,-42,5);dot(-13,-55,3);dot(-62,-20,3);
  }else if(index===3){
    fill('M 0 -86 L -81 -15 L -12 15 L -2 43 L 3 43 L 14 10 L 81 -15 Z');
    cut('M 0 -67 L -43 -32 L -4 -12 Z M 8 -8 L 61 -16 L 18 -31 Z M -9 1 L 3 28 L 9 -5 Z');
    line('M -73 -18 C -59 8 -88 30 -60 51 Q -40 72 -65 81 M 73 -18 C 52 21 84 13 62 45 Q 38 62 57 79 M 0 44 C -22 72 31 65 11 84');
    dot(30,46);dot(-38,38);dot(-68,-50);dot(58,-64,4);
  }
  ctx.restore();
}
function silkTexture(l){
  const {ctx,mask}=l;
  ctx.clearRect(0,0,512,512);
  ctx.fillStyle=ctx.strokeStyle='#fff';
  ctx.lineCap=ctx.lineJoin='round';
  drawMotif(ctx,l.sheet.print);
  function stroke(row){
    for(let j=0;j<row.length;j+=3){
      const x=row[j]*.5,y=row[j+1]*.5,width=row[j+2];
      ctx.beginPath();ctx.lineWidth=width;
      ctx.moveTo(j?row[j-3]*.5:x-.01,j?row[j-2]*.5:y);
      ctx.lineTo(x,y);ctx.stroke();
    }
  }
  for(const s of l.sheet.strokes)stroke(s);
  if(l.pen)stroke(l.pen.row);
  const raw=ctx.getImageData(0,0,512,512).data;
  for(let i=0;i<mask.length;i++)mask[i]=raw[i*4+3];
  gpu.upload(paradeGPU.paper,mask);
  l.dirty=false;
}
function silkUV(e){
  const b=festival.window;
  return [(e.clientX-b.left)/b.size,(e.clientY-b.top)/b.size];
}
function sketch(e){
  const l=festival;
  if(!l||!l.pen||l.pen.id!==e.pointerId)return;
  const p=l.pen,row=p.row;
  if(row.length/3>=p.room)return;
  const [x,y]=silkUV(e).map(n=>Math.round(clamp(n,0,1)*1023));
  const span=row.length?hypot(x-row.at(-3),y-row.at(-2)):0;
  if(row.length&&span<2.7)return;
  const weight=e.pointerType==='pen'?clamp(.46+1.47*e.pressure,.55,1.79):1;
  const target=clamp(20-span*.165,13,20)*weight;
  const w=clamp(Math.round(mix(row.at(-1)||10,target,.56)),4,42);
  row.push(x,y,w);l.dirty=true;
}
function penDown(e){
  const l=festival;
  if(l.pen||e.button!==0||!l.window||!silkUV(e).every(q=>q>=0&&q<=1))return;
  const n=l.sheet.strokes.reduce((sum,s)=>sum+s.length/3,0);
  if(n>=inkLimit||l.sheet.strokes.length>=strokeLimit){paperNotice('纸面写满了，可以撤笔或换张素纸');return}
  l.pen={id:e.pointerId,row:[],room:inkLimit-n};
  if(e.pointerType!=='gamepad')canvas.setPointerCapture(e.pointerId);
  sketch(e);
}
function penUp(e,cancel=false){
  const l=festival;
  if(!l?.pen||e&&e.pointerId!==l.pen.id)return;
  if(e&&!cancel)sketch(e);
  const {row,id}=l.pen;l.pen=null;l.dirty=true;
  if(id!==-77&&canvas.hasPointerCapture(id))canvas.releasePointerCapture(id);
  if(!cancel&&row.length)editPaper({...l.sheet,strokes:[...l.sheet.strokes,row]});
}
function editPaper(sheet){
  const l=festival;
  penUp(null,true);
  l.undo.push(l.sheet);
  if(l.undo.length>64)l.undo.shift();
  l.sheet=sheet;l.dirty=true;saveSilk();soundscape.click();
}
function saveSilk(){
  chapters[region].silk=copySilk(festival.sheet);save();
}

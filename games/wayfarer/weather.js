// Five-minute local weather cycles. Each region has its own override.
// The photo clock and the atlas keep the same front when time is paused.
const frontNames=['吹雪','听雨','花风','飞絮'];
function weatherMode(i=region){return chapters[i].weather||0}
function frontTarget(mode,t,i){
  if(mode!==0)return mode===1?1:0;
  const phase=t%(278+13*i);
  const season=ease(48+i*3,72+i*3,phase)*(1-ease(139,175,phase));
  const passing=ease(195,213,phase)*(1-ease(221,251,phase));
  return max(season*(.9+.092*sin(phase*.123+i)),passing*.41);
}
function weatherState(){
  const target=terrain.inside?0:frontTarget(weatherMode(),clock,region);
  // A new landscape uses its own sky immediately. A change on foot builds
  // gradually. Do not integrate when paused or redrawing an exposure.
  let f=view.weather;
  if(!f||f.at>clock)f=view.weather={at:clock,force:target,damp:target};
  const dt=max(0,clock-f.at);f.at=clock;
  const relax=(from,to,seconds)=>{
    const v=mix(from,to,1-exp(-dt/seconds));
    return abs(v-to)<.003?to:v;
  };
  f.force=relax(f.force,target,options.still?.19:.976);
  f.damp=relax(f.damp,f.force,f.force>f.damp?.965:3.2);
  return f;
}
function setWeather(value,notice=true){
  chapters[region].weather=value;
  if(photo||options.still)view.weather=null;
  refreshScene=true;
  if(notice){
    const name=['随天时',frontNames[region],'晴朗'][value];
    message(name,2.63,terrain.inside?'地表和野外的天气已调整':'按 5 换天气，设置里可以随时调整。');
  }
  save();
}
function weatherUniforms(){
  const f=weatherState();
  const fade=(1-ease(.01,.54,view.blend))*(1-ease(.0,.26,uniforms[158]))*(1-(desk?.opacity||0)*.348);
  const intensity=f.force*fade;
  const gust=.812+.152*sin(clock*.713)+.086*sin(clock*1.99);
  const drift=.38*sin(.537*clock)+[.19,-.62,-.27,.33][region];
  uniforms.set([intensity,Math.max(0,f.damp*fade),sin(drift)*gust,cos(drift)*gust],uniforms.length-4);
}
let shelterMap;
function captureShelter(){
  if(model.canopy||max(uniforms.at(-4),uniforms.at(-3))<=.001)return;
  gpu.pass(null,tex(shelterMap),false,1,false);
  model.batches.draw('catchWater',null,[[1,model.mesh]],'shadow');
  gpu.end();model.canopy=true;
}
function drawWeather(real,params){
  const energy=uniforms.at(-4);
  if(energy<=.01)return;
  const base=[7461,11968,2328,3531][region];
  const amount=(real?[.62,.85,1][fidelity]:.31)*(options.still?.57:1);
  const drops=Math.ceil(base*amount);
  gpu.draw([0,real?'squall':'cipherWind',real?'dropLight':'dropInk',4,real&&region!==2,false,6,drops,0],
    null,[[0,params],[26,null,tex(shelterMap)]]);
}

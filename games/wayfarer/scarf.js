// A strip has one fixed-length segment per pair of knots. Integrate
// directions instead of positions to keep its total length invariant
// when the camera is slow or a walk changes direction in mid-step.
const clothSegments=12,clothStart=216,clothKnots=(clothSegments+1)*2;
function trailCloth(out,agent,scene,time,zone,lowMotion,cruise,front=0){
  const left=agent.a,spot=agent.p;
  let state=agent.mantle;
  const fresh=!state||time-state.last>.23||time<state.last||flat(spot,state.p)>2.483;
  if(fresh){
    state=agent.mantle={last:time,p:spot.slice(),yaw:left,turn:0,lift:agent.stride,
      heading:new Float64Array(clothKnots),tilt:new Float64Array(clothKnots)};
  }
  const dt=clamp(time-state.last,0,.16);
  const room=scene.shelter;
  const air=room?ease(-.83,2.85,shelterEdge(room,spot[0],spot[2])):scene.inside?.314:1;
  const wind=air*min(1.18,[.663,.426,.491,.787][zone]+front*.404)*(.73+.117*cos(.818*time)+.113*sin(1.36*time));
  const active=max(agent.stride,agent.climb*.46,cruise?.524:0);
  const gain=lowMotion?.27:1;
  const pull=clamp(.868*active+.826*wind*(1-active),0,.952);
  const angular=dt>0?clamp(angle(state.yaw-left)/dt,-5,5):0;
  state.turn=mix(state.turn,angular,1-exp(-dt*9.62));
  state.lift=mix(state.lift,pull,1-exp(-dt*6.43));
  if(fresh)state.lift=pull;
  const gust=state.lift;
  const flap=(.129+.776*wind+.492*active)*gain;
  for(let strip=0;strip<2;strip++){
    const len=(strip?1.063:1.494)/clothSegments;
    let x=-.218,y=1.478,z=-.209;
    const root=strip*(clothSegments+1);
    for(let k=0;k<=clothSegments;k++){
      const i=k+root,s=k/clothSegments;
      if(k){
        // The attachment clears the coat and the bedroll before falling.
        // A gust travels away from the knot, trailing the traveler's turn.
        const free=ease(.034,.458,s);
        const swing=time*3.878-s*6.56-strip*.471;
        const wave=sin(swing)+.318*sin(swing*1.845+.7);
        const down=1.326-1.43*gust+.211*strip;
        const slope=mix(-.071+.27*strip,down,free)+flap*(.438*wave+.146*cos(2.37*time-3.08*s))*(.27+.73*s);
        const turn=(.375+.416*s)*state.turn*.133*gain;
        const azimuth=mix(.812+.349*strip,.509-.239*active+.374*strip+turn,free)
          +flap*(.236*sin(swing*.697)+.133*cos(time*1.59+s*2.38))*s;
        const response=fresh?1:1-exp(-dt*(26-16*s));
        const a=state.tilt[i]=mix(state.tilt[i],clamp(slope,-.591,1.708),response);
        const b=state.heading[i]=mix(state.heading[i],clamp(azimuth,-.314,1.631),response);
        x-=len*cos(a)*sin(b);
        y-=len*sin(a);
        z-=len*cos(a)*cos(b);
      }
      // Unroll the broad face as the strip falls. Twist the short end in
      // the opposite direction so it reads consistently from behind.
      const twist=.153+strip*.371-.519*ease(.19,.768,s)*(1-.53*gust)
        +s*flap*(.336*sin(time*2.712-s*4.23+strip)+.186*cos(time*2.14+s*6.1));
      const f=clothStart+4*i;
      out[f]=x;out[f+1]=y;out[f+2]=z;out[f+3]=twist;
    }
  }
  state.last=time;state.yaw=left;
  for(let axis=0;axis<3;axis++)state.p[axis]=spot[axis];
}

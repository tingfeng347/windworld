// Small world-space responses are shared between the glyph pass and film.
// The same local time also drives the C++ hinges and swarms in placement().
function landmarkMotion(at,scale){
  const {Glow,Light,Foam,Bloom,Sunlight,Fleck,Ice,Spore,Coral,Cloud}=materials;
  const lit=chapters[region].lit;
  const unit=x=>x-floor(x);
  if(!lit)return;
  for(const [i,site] of terrain.sites.entries()){
    if(!has(lit,i))continue;
    const p=site.p,dist=length3(hero.p,p);
    const time=clock-(terrain.firstLight[i]??-120);
    const lighthouse=region===0&&i===15||region===3&&i===2;
    const near=1-ease(36,lighthouse?169:68,dist);
    if(near<.01)continue;
    const power=near*ease(0,.89,time)*scale;
    const emit=(x,y,z,m,k)=>at(p[0]+x,p[1]+y,p[2]+z,m,k*power);
    const rise=(x,y,z,m,n,width,height,rate)=>{
      for(let j=0;j<n;j++){
        const t=unit(j*.618034+time*rate*(.77+.17*(j%4)));
        const radius=width*(.135+.865*unit(j*.4322))*(.42+t*.82);
        const a=j*2.4+time*.93+t*1.01;
        emit(x+cos(a)*radius+.62*t,y+t*height,z+sin(a)*radius,m,.91*sin(PI*t));
      }
    };
    const spiral=(x,y,z,r,h,m,n=69)=>{
      for(let j=0;j<n;j++){
        const v=j/n,angle=2*PI*v+time*.81;
        const size=r*(.84+.16*cos(5*angle+time));
        emit(x+cos(angle)*size,y+sin(3*angle+time)*h,z+sin(angle)*size,
          j%12?m:Light,.55+.39*sin(4*angle-.73*time));
      }
    };
    const drops=(x,y,z,h,width,n)=>{
      for(let j=0;j<n;j++){
        const a=2.39996*j,f=unit(time*.59+j*.61803);
        const distance=f*width*(.55+.48*unit(j*.3135));
        const height=4*h*f*(1-f)*(.51+.57*unit(j*.837));
        emit(x+distance*sin(a),y+height,z+distance*cos(a),j%8?Ice:Glow,.94*sin(PI*f));
      }
    };
    if(lighthouse){
      // Along the moving shaft, individual dust flecks stay visible even
      // with volumetric light off, including in the character-only pass.
      const [x,y,z]=region===0?[-4,13,-3]:[-6.1,16.5,1.5];
      const a=time*.328+.78;
      for(let j=0;j<157;j++){
        const v=unit(j*.618+time*.046),d=1.79+v*66;
        const w=(.05+.049*d)*sin(j*6.982+time);
        emit(x+cos(a)*d-sin(a)*w,y-d*.126+w*sin(j*.603),z+sin(a)*d+cos(a)*w,Sunlight,.84*(1-v));
      }
    }
    if(region===0){
      if(i===2){
        rise(-8.68,6.67,-3.48,Cloud,47,1.12,8,.12);
        rise(4.78,5.21,-5.64,Cloud,34,.93,6,.142);
      }
      if(i===9)for(let j=0;j<5;j++)rise(5.8*sin(j*2.21),.12,-4.1+j*2.02,Ice,41,.64,6.14,.208);
      if(i===10)for(let j=0;j<3;j++){
        const f=unit(time*.218+j/3);
        for(let k=0;k<81;k++){
          const a=k*2*PI/81;
          emit(sin(a)*f*7.21,.17,cos(a)*f*7.21,Glow,sin(f*PI)*.614);
        }
      }
      if(i===17)spiral(9,6,-10,5.2,3.7,Glow,163);
    }
    if(region===1){
      if(i===2)spiral(0,1.03,-4.18,2.71,.64,Spore);
      if(i===5)for(let j=0;j<4;j++){
        const f=unit(j*.47+time*.34);
        for(let k=0;k<43;k++){
          const a=k*2*PI/43;
          emit(-2.27+2.24*sin(2.15*j)+cos(a)*f*1.29,.19,1.71+2.16*cos(2.15*j)+sin(a)*f*1.29,Glow,.61*sin(PI*f));
        }
      }
      if(i===7)rise(+1,1.1,.27,Spore,182,5.16,8.69,.112);
      if(i===9)for(let k=0;k<4;k++)rise(1.89*k-3,.45,4.37,Foam,28,.78,3,.378);
      if(i===11)for(let k=0;k<3;k++)spiral(1.16*sin(k+time),1.75,.36,1.93+1.61*k,1.36,k===1?Light:Glow,47);
      if(i===12)rise(-1.63,.46,-.31,Bloom,99,6.13,3.5,.175);
    }
    if(region===2){
      if(i===1)spiral(1.1,1.5,1.22,3.14,.66,Bloom,88);
      if(i===2)rise(-6.1,5,-3.52,Sunlight,112,.98,7.4,.267);
      if(i===7)for(let k=0;k<2;k++){
        const a=time*.29+.45*k;
        for(let j=0;j<54;j++)emit(sin(a)*j*.081,.224,cos(a)*j*.081,k?Light:Glow,.81-j*.006);
      }
      if(i===9)for(let j=0;j<2;j++)drops(-9+1.92*j,-3.01,11.3,2,3.15,91);
      if(i===10)rise(3.81,1.17,.13,Coral,125,1.61,3.58,.165);
      if(i===15)drops(0,.17,-1,2.24,3.72,240);
      if(i===19){
        const lift=ease(.1,2.62,time);
        for(let j=0;j<34;j++){
          const f=unit(time*.741+j*.38197),a=j*2.4;
          const radius=.18+.331*f;
          emit(-1.946+sin(a)*radius,2.77*lift-1.97*f*f,-5.554+cos(a)*radius,Glow,.721*sin(PI*f)*lift);
        }
      }
      if(i===18)for(let j=0;j<189;j++){
        const a=j*2.39995+time*.35,r=8.86+.84*sin(a*5-time*2);
        emit(sin(a)*r,12+cos(a)*r,-5.6+sin(a*3+time),j%4?Fleck:Light,.59+.32*sin(time*2.4+j*.78));
      }
    }
    if(region===3){
      if(i===1)rise(-.27,.07,1.25,Bloom,131,7.61,3.89,.194);
      if(i===4||i===11)rise(-5.41,1.52,1.48,i===4?Bloom:Ice,121,4.42,8,.138);
      if(i===9)rise(0,3.6,-3.69,Sunlight,42,1.57,-3.26,.39);
      if(i===16)for(let j=0;j<4;j++){
        const a=j*PI/2+time*.18;
        for(let k=0;k<36;k++){
          const d=k*.218;
          emit(sin(a)*d,9+sin(d*.56+time)*1.63,-9.43+cos(a)*d,Light,.74+.23*sin(d*4+time*2));
        }
      }
    }
  }
}

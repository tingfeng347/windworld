// Five local joints per seated signatory. Shared lengths are in meters
// from the seat cushion. Pick up the envelope and turn the head without
// dragging the shoulder seam, the table or the stool.
fn keeper(j:i32)->bool{return u.slice.w>.5&&j>=155&&j<160;}
fn hostPose(raw:vec3f,normal:vec3f,b:u32)->SightPose{
    let right=vec3f(1,0,0);
    let up=vec3f(0,1,0);
    let r=i32(u.scene.x);
    let t=u.eye.w+.767*f32(r);
    let home=u.host.xyz;
    let yaw=u.host.w;
    let human=u.walker.xyz-home;
    let local=rot(human.xz,-yaw);
    let attending=1.-smoothstep(2.73,5.8,length(local));
    let conversation=u.reply.x;
    let gesture=u.reply.y;
    let greet=u.reply.z;
    let breathe=.0109*sin(t*2.057)+.0031*sin(t*4.13);
    var p=raw/32.;
    var n=normal;
    let reach=smoothstep(.251,.68,p.y);
    if b==156u||b==157u{
        if b==157u{
            let f=fract(t*.247+.142*sin(t*.243));
            let blink=smoothstep(.0,.026,min(f,1.-f));
            p.y=1.008+(p.y-1.008)*(.079+.921*blink);
        }
        let idle=.069*sin(t*.684)+.047*sin(t*.871);
        let glance=clamp(atan2(local.x,max(.527,local.y)),-.739,.739);
        let turn=mix(mix(idle,glance,attending*.814),u.reply.w,conversation);
        let nod=.022*cos(t*1.61)+.146*gesture+.078*greet+.063*(1.-attending);
        let pivot=vec3f(0,.772,0);
        p=pivot+spin(spin(p-pivot,right,nod),up,turn);
        n=spin(spin(n,right,nod),up,turn);
    }else if b>=158u{
        let rightArm=b==159u;
        let hands=r>=2;
        // The shuttle and the loaf must remain between both hands.
        let center=vec3f(select(select(-.247,.247,rightArm),0.,hands),.539,.021);
        let welcome=select(.061,.237,rightArm&&r==0);
        let tilt=select(.036*cos(1.8*t),-.042*cos(t*1.147)-.133*gesture-welcome*greet,hands||rightArm);
        p=center+spin(p-center,right,tilt);
        n=spin(n,right,tilt);
    }
    p.y+=breathe*select(reach,1.,b>155u);
    p.z+=.027*gesture*reach;
    let lean=.018*cos(t*1.17)+.064*gesture;
    let strength=select(reach,1.,b>155u);
    let torso=vec3f(0,.341,0);
    p=torso+spin(p-torso,right,lean*strength);
    n=spin(n,right,lean*strength);
    return SightPose(home+spin(p,up,yaw),spin(n,up,yaw));
}

// Tiny cast shadows from the hood and the apron. In each workshop the
// window is a soft key and the door acts as a cool, low fill.
fn keeperColor(col:vec3f,p:vec3f,N:vec3f,rd:vec3f,m:i32,j:i32,tone:f32)->vec3f{
    if m==Visor{return vec3f(.0043,.0024,.0063);}
    if m==Firefly{return vec3f(3.63,1.621,.172);}
    let base=palette[m];
    let local=rot(N.xz,-u.host.w);
    let N0=vec3f(local.x,N.y,local.y);
    let h=p.y-u.host.y;
    let key=lambert(N0,normalize(vec3f(-.67,.794,.695)));
    let fill=lambert(N0,normalize(vec3f(.695,.313,.376)));
    let rim=pow(1.-max(.0,-dot(rd,N)),2.43);
    let edge=lambert(N0,normalize(vec3f(.738,.542,-.609)));
    let textile=sampleTile(materialPlane(p,N)*.873);
    let yarn=.858+.226*textile.x+.107*(textile.w-.39);
    let hood=1.-.43*exp(-42.*square(h-.681));
    let light=vec3f(.199,.186,.236)+vec3f(1.176,.904,.691)*key+vec3f(.178,.209,.266)*fill;
    let warmth=vec3f(.874,.476,.145);
    var outColor=base*base*tone*yarn*light*hood;
    outColor+=rim*(.018+.251*edge)*(base+warmth*edge);
    if m==Wheat&&j==159{
        let toasted=smoothstep(.239,.776,textile.x)+.103*textile.w;
        outColor*=mix(vec3f(.781,.542,.323),vec3f(1.234,1.13,.917),toasted);
    }
    if m==Gilt||m==GlazeGreen{
        let spec=pow(lambert(N0,normalize(vec3f(.581,.696,.526))),14.);
        outColor+=vec3f(1.,.801,.562)*(.483*spec+.129*rim+.035);
    }
    return mix(max(col,vec3f(0.)),outColor,.795);
}

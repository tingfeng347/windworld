// Painted scenes in the local coordinates of the three stepped glass plates.
// Each annulus has its own rigid transform. No screen-space overlay is used.
fn orielNormal()->vec3f{
    return vec3f(sin(u.axle.w),0,cos(u.axle.w));
}
fn orielPoint(p:vec3f,ring:i32)->vec2f{
    let d=p-u.axle.xyz;
    let xy=vec2f(dot(d.xz,vec2f(cos(u.axle.w),-sin(u.axle.w))),d.y);
    return rot(xy,u.wheels[ring])/1.62;
}
fn paintBand(col:vec3f,fill:vec3f,dist:f32)->vec3f{
    let rim=mix(vec3f(.073,.093,.162),fill,smoothstep(.004,.016,-dist));
    return mix(col,rim,1.-smoothstep(-.0035,.0035,dist));
}
fn tileBox(p:vec2f,half:vec2f)->f32{
    let bound=abs(p)-half;
    return max(bound.x,bound.y);
}
fn paneStar(p:vec2f)->f32{
    let a=abs(p);
    return min(a.x+.224*a.y,a.y+.224*a.x);
}
fn paintPeak(p:vec2f)->vec3f{
    // Fan of gilded rays, snow cornices, two layers of shadow and the lake.
    let sun=p-vec2f(.147,.47);
    let ray=sin(19.*atan2(sun.x,sun.y+.00001));
    var col=mix(vec3f(1.,.683,.312),vec3f(.102,.404,.72),smoothstep(.19,.984,p.y));
    col+=vec3f(.12,.111,.047)*smoothstep(.0,.09,ray);
    col=paintBand(col,vec3f(1.,.862,.412),length(sun)-.209);
    if abs(length(sun)-.242)<.008 {col=vec3f(1.,.91,.659);}
    let peaks=array<vec3f,4>(vec3f(.694,.427,1.141),vec3f(-.739,.378,1.36),
                              vec3f(.464,.215,1.11),vec3f(-.253,.578,1.17));
    for(var i=0;i<4;i++){
        let q=p-peaks[i].xy;
        let ridge=q.y+abs(q.x)*peaks[i].z+.022*sin(q.x*35.);
        let face=step(q.x,.067*sin(14.*q.y)-.121*q.y);
        let shadow=vec3f(.082,.19,.445)+.044*f32(i);
        let faceColor=mix(shadow,vec3f(.193,.511,.736),face);
        let crown=q.y+.309-.092*cos(q.x*31.)+.047*sin(q.x*45.);
        let cap=mix(vec3f(.531,.811,.946),vec3f(1.,.971,.858),face);
        col=paintBand(col,mix(faceColor,cap,step(.0,crown)),ridge);
    }
    let water=p.y+.193+.082*sin(p.x*4.23);
    col=paintBand(col,mix(vec3f(.034,.314,.456),vec3f(.172,.842,.81),p.y+.948),water);
    let wave=fract(p.y*14.+.24*sin(8.5*p.x));
    if water< -.03&&wave<.136&&cos(p.x*9.+p.y*31.)>.0{col=vec3f(.912,.87,.582);}
    for(var i=0;i<5;i++){
        let x=array<f32,5>(-.779,-.624,.732,.49,.563)[i];
        let h=array<f32,5>(.031,.188,.142,-.238,-.086)[i];
        let y=p.y-h;
        let fir=abs(p.x-x)+y*.265+.053*fract(y*5.);
        if y<0.&&fir<0.{col=vec3f(.036,.123,.205)+f32(i)*vec3f(.0,.021,.025);}
    }
    return col;
}
fn paintLotus(p:vec2f)->vec3f{
    var col=mix(vec3f(.059,.365,.394),vec3f(.058,.137,.253),smoothstep(-.187,.99,p.y));
    let moon=length(p-vec2f(.271,.554));
    col+=vec3f(.353,.424,.229)*exp(-3.83*moon);
    col=paintBand(col,vec3f(.997,.916,.673),moon-.212);
    let water=p.y+.354+.026*cos(7.*p.x);
    col=paintBand(col,vec3f(.08,.593,.612)-.18*smoothstep(.36,.9,-p.y),water);
    if water< -.04&&fract(water*12.+.035*cos(p.x*23.))<.117{
        col=mix(col,vec3f(.687,.943,.62),smoothstep(-.4,.64,sin(p.x*12.+water*37.)));
    }
    for(var i=0;i<7;i++){
        let sign=select(-1.,1.,i%2==1);
        let q=vec2f(sign*p.x,p.y);
        let a=.293+.371*f32(i/2);
        let dx=q.x-.826+.41*q.y*q.y;
        let leaf=rot(vec2f(dx,q.y-.829+.186*f32(i)),sign*a*.64-.873);
        let d=abs(leaf.y)+2.6*leaf.x*leaf.x-.139;
        col=paintBand(col,mix(vec3f(.292,.726,.372),vec3f(.049,.421,.365),step(.0,leaf.y)),d);
        if abs(leaf.y)<.009&&d<0.{col=vec3f(.833,.846,.317);}
    }
    col=paintBand(col,vec3f(.242,.714,.368),length((p-vec2f(-.045,-.397))*vec2f(1.,5.6))-.639);
    for(var i=0;i<9;i++){
        let a=array<f32,9>(0.,.45,-.45,1.19,-1.19,.814,-.814,1.42,-1.42)[i];
        let q=rot(p+vec2f(.012,.334),a);
        let h=select(.799-.106*abs(a),.475,i>4);
        let taper=max(0.,1.-abs(q.y/h-.5)*2.);
        let leaf=max(abs(q.x)-.197*pow(taper,.73),max(-q.y,q.y-h));
        let petal=mix(vec3f(.91,.311,.446),vec3f(1.,.891,.716),smoothstep(.08,.87,q.y/h));
        col=paintBand(col,petal,leaf);
    }
    col=paintBand(col,vec3f(1.,.746,.14),length((p+vec2f(.04,.283))*vec2f(1.,1.741))-.169);
    return col;
}
fn paintCity(p:vec2f)->vec3f{
    var col=mix(vec3f(.994,.49,.253),vec3f(.184,.147,.426),smoothstep(.011,.829,p.y));
    let moon=p-vec2f(-.28,.511);
    let crescent=max(length(moon)-.306,.281-length(moon-vec2f(.103,.115)));
    col=paintBand(col,vec3f(1.,.871,.367),crescent);
    if paneStar(moon-vec2f(.151,.02))<.02{col=vec3f(1.,.91,.51);}
    for(var i=0;i<6;i++){
        let x=array<f32,6>(.744,-.787,-.533,.526,.328,-.075)[i];
        let h=array<f32,6>(.389,.027,.221,.558,.069,.194)[i];
        let w=array<f32,6>(.092,.173,.127,.093,.204,.286)[i];
        let q=p-vec2f(x,h);
        let base=vec3f(.082,.11,.227)+f32(i)*vec3f(.021,.023,.029);
        let bounds=max(abs(q.x)-w,q.y);
        col=paintBand(col,base,bounds);
        let cap=length(q*vec2f(1.,.87+.42*abs(q.y)))-w;
        let dome=mix(vec3f(.115,.628,.657),vec3f(.123,.242,.434),step(0.,q.x));
        if q.y> -.008{
            col=paintBand(col,dome,cap);
            if abs(q.x)<.012&&q.y<w+.1{col=vec3f(1.,.737,.319);}
        }
        if abs(q.x)<w+.026&&abs(q.y)<.029{col=vec3f(.934,.611,.217);}
        let z=abs(fract((q.x+.048)/.096)-.5);
        if q.y< -.071&&q.y> -.291&&z<.243&&abs(q.x)<w*.892{col=vec3f(1.,.836,.372);}
    }
    let arch=length((p-vec2f(-.067,-.231))*vec2f(1.,.836))-.153;
    col=paintBand(col,vec3f(.984,.502,.197),min(arch,max(p.y+.231,abs(p.x+.067)-.153)));
    let dune=p.y+.364+.097*sin(p.x*6.41+.73);
    col=paintBand(col,vec3f(.943,.569,.209),dune);
    let river=p.y+.571-.172*sin(p.x*3.64-.04);
    col=paintBand(col,vec3f(.021,.625,.656),abs(river)-.129);
    if abs(river)<.068&&fract(river*17.)<.235{col=vec3f(1.,.914,.514);}
    col=paintBand(col,vec3f(.682,.217,.219),p.y+.846-.267*cos(p.x*3.94+.8));
    return col;
}
fn paintBoat(p:vec2f)->vec3f{
    let sun=p-vec2f(-.41,.371);
    var col=mix(vec3f(.99,.623,.583),vec3f(.363,.257,.573),smoothstep(.14,.814,p.y));
    col=paintBand(col,vec3f(1.,.872,.54),length(sun)-.309);
    for(var i=0;i<4;i++){
        let wing=p-vec2f(.271+.143*f32(i),.641-.223*abs(sin(f32(i)*2.27)));
        let flap=abs(wing.y-.552*abs(wing.x)+3.04*wing.x*wing.x);
        if flap<.016&&abs(wing.x)<.091{col=vec3f(.118,.101,.312);}
    }
    // A pair of sails, the mast and the curved keel.
    let hull=vec3f(.184,.112,.281);
    let sailL=max(p.x+.037,max(-.214-p.y,(-p.x-.06)*1.39+p.y-.575));
    let sailR=max(.053-p.x,max(-.214-p.y,(p.x-.089)*1.389+p.y-.389));
    col=paintBand(col,mix(vec3f(1.,.933,.77),vec3f(.945,.642,.49),smoothstep(-.19,.01,sailL)),sailL);
    col=paintBand(col,select(vec3f(.881,.24,.326),vec3f(1.,.786,.436),p.y>.096),sailR);
    let flag=max(max(-.02-p.x,p.x-.379),abs(p.y-.624)-.092+.233*p.x);
    col=paintBand(col,vec3f(.989,.211,.224),flag);
    if tileBox(p-vec2f(0.,.205),vec2f(.028,.582))<0.{col=hull;}
    let ship=max(max(p.y+.304-.19*p.x*p.x,-.573-p.y),abs(p.x)-.78-.864*(p.y+.276));
    col=paintBand(col,hull,ship);
    if ship< -.035&&abs(p.x)<.48&&abs(p.y+.399)<.021&&cos(p.x*37.)>.14{col=vec3f(1.,.856,.332);}
    for(var i=0;i<5;i++){
        let w=p.y+.497+.11*f32(i)-.071*sin(7.*p.x+.148*f32(i))-.039*cos(14.*p.x+.72*f32(i));
        col=paintBand(col,mix(vec3f(.089,.697,.735),vec3f(.126,.147,.464),.216*f32(i)),w);
        if abs(w+.037)<.013{col=vec3f(.687,.913,.919);}
    }
    return col;
}
fn orielGlass(pos:vec3f,index:i32,ascii:bool)->vec4f{
    let p=orielPoint(pos,index);
    let r=length(p);
    let world=i32(u.scene.x);
    var col=vec3f(0.);
    switch world{
        case 0:{col=paintPeak(p);}
        case 1:{col=paintLotus(p);}
        case 2:{col=paintCity(p);}
        default:{col=paintBoat(p);}
    }
    let tick=1./3.*f32(index+1)-r;
    let chosen=abs(u.wheels.w-f32(index))<.1;
    let sparkle=hash(floor(p*47.));
    let edge=select(vec3f(1.,.71,.337),vec3f(.28,1.,.925),chosen);
    let trim=tick<.027||tick>.313;
    if trim {col=mix(col,edge,select(.37,1.,chosen));}
    if p.y>.201&&paneStar(fract(p*7.11)-.5)<.041&&hash(floor(p*7.11))>.82{
        col=vec3f(1.,.948,.636);
    }
    let burst=exp(-29.*abs(u.oriel.y*.782-r));
    col=mix(col,pow(col,vec3f(.84)),u.oriel.z*.436);
    if ascii{
        let weight=dot(col,vec3f(.264,.581,.155));
        var glyph=density(weight*.83+.26*sparkle);
        if trim {glyph=select(43.,35.,chosen);}
        // A clue unique to the character rendering. Each moving ring has
        // a small arrow composed of ^ characters pointing out of the dial.
        let tip=f32(index+1)/3.-.039;
        let height=tip-p.y;
        let head=max(max(-height,height-.121),abs(p.x)-.02-.866*height);
        let tail=tileBox(vec2f(p.x,height-.158),vec2f(.038,.081));
        let arrow=min(head,tail);
        if u.oriel.x>.35 && arrow<.038{
            let hue=select(vec3f(1.62,1.07,.23),vec3f(.394,1.91,1.711),chosen);
            if arrow<.002{return vec4f(hue,select(320.,350.,abs(p.x)<.017));}
            return vec4f(.007,.01,.031,302.);
        }
        return vec4f(col*(.64+.74*weight)+burst*.41,glyph+256.);
    }
    let lamina=.87+.061*noise(p*83.)+.076*noise(p*13.)+.04*sparkle;
    let glass=pow(max(col,vec3f(.006)),vec3f(2.09))*lamina;
    let glint=.118*exp(-17.*abs(p.x+.621*p.y-.66+.115*sin(u.eye.w)));
    var lin=glass*(.95+u.oriel.z*.37)+glint+burst*vec3f(1.79,.866,.39);
    if trim&&chosen{lin=edge*1.13;}
    lin=mix(lin,vec3f(.16,.083,.065),smoothstep(31.,93.,distance(pos,u.eye.xyz)));
    return vec4f(lin,1.);
}

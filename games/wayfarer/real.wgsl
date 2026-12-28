// Continuous HDR rendering. Coordinates, animation, shadowing and masks come
// from the same View and meshes as the printable-character renderer.
@group(0) @binding(23) var mirrorColor:texture_2d<f32>;
@group(0) @binding(4) var smoothClamp:sampler;
@group(0) @binding(5) var tileSampler:sampler;
@group(0) @binding(15) var relief:texture_2d<f32>;
@group(0) @binding(16) var<storage,read> lamps:array<vec4f>;
fn sampleTile(uv:vec2f)->vec4f{
    return textureSampleLevel(relief,tileSampler,uv,0.);
}
fn saturate1(x:f32)->f32{return clamp(x,0.,1.);}
fn lambert(a:vec3f,b:vec3f)->f32{return max(0.,dot(a,b));}
fn square(x:f32)->f32{return x*x;}
fn toLight(col:vec3f)->vec3f{return col*col;}
const keyDir=vec3f(.52816,.76544,.36741);
const horizonLight=array<vec3f,4>(vec3f(.055,.111,.274),vec3f(.056,.166,.174),
                                  vec3f(.243,.104,.12),vec3f(.92,.334,.237));
const upperLight=array<vec3f,4>(vec3f(.0021,.0048,.021),vec3f(.009,.075,.089),
                              vec3f(.017,.013,.069),vec3f(.091,.071,.322));
const keyHue=array<vec3f,4>(vec3f(.239,.397,.74),vec3f(.51,.61,.308),
                             vec3f(.588,.373,.259),vec3f(1.153,.676,.438));
const hemisphere=array<vec3f,4>(vec3f(.055,.107,.242),vec3f(.045,.133,.107),
                                vec3f(.186,.136,.215),vec3f(.29,.232,.443));
fn atmosphereBase(rd:vec3f,r:i32)->vec3f{
    let fade=exp(-max(0.,rd.y)*5.6);
    return mix(mix(upperLight[r],horizonLight[r],fade*fade*.63+fade*.37),skyAlternate(rd,r),lightPhase());
}
fn worldRay(uv:vec2f)->vec3f{
    let q=(uv-u.spot.zw)*2.-1.;
    return normalize(u.ahead.xyz+u.right.xyz*q.x/u.right.w-u.up.xyz*q.y/u.up.w);
}
fn stars(rd:vec3f,k:f32)->vec3f{
    let xy=vec2f(atan2(rd.x,-rd.z),asin(clamp(rd.y,-1.,1.)))*k;
    let v=floor(xy);
    let a=hash(v);
    let center=vec2f(hash(v-16.),hash(v+5.3))*.66+.17;
    let d=fract(xy)-center;
    let sharp=exp(-dot(d,d)*max(79.,492.-abs(a)*364.));
    let amount=smoothstep(.913,1.,a)*(.83+.17*sin(u.eye.w*2.+a*7311.));
    return mix(vec3f(.53,.78,1.),vec3f(1.,.82,.54),hash(v+1.))*sharp*amount;
}
// The lunar surface is evaluated in a world-space tangent frame. It stays
// fixed under panoramic turns, camera zoom and travel between the ridges.
fn lunarSea(ray:vec3f,axis:vec3f,radius:f32)->f32{
    let east=normalize(vec3f(-axis.z,0.,axis.x));
    let north=cross(east,axis);
    let p=vec2f(dot(ray,east),dot(ray,north))/radius;
    let z=sqrt(max(.0,1.-dot(p,p)));
    let q=.436*p/(z+.91);
    let fold=sampleTile(q*.87+vec2f(.723,.174));
    let reliefA=sampleTile(q*2.31+.056*fold.x);
    let dust=sampleTile(q*6.15+.037*reliefA.x);
    let soil=fold.x*.79+reliefA.x*.38+dust.x*.243;
    let mare=1.-smoothstep(.496,.716,soil);
    let light=.732+.373*z+.115*p.y-.091*p.x;
    var lum=(.47+.788*soil-.34*mare)*light;
    let craters=array<vec3f,6>(
        vec3f(-.353,-.272,.108),vec3f(.607,.231,.142),vec3f(-.168,-.577,.062),
        vec3f(.038,.376,.069),vec3f(-.619,.168,.078),vec3f(.132,-.722,.092));
    for(var k=0;k<6;k++){
        let d=distance(p,craters[k].xy)/craters[k].z;
        lum+=.192*exp(-11.*square(d-1.))-.241*(1.-smoothstep(.42,1.,d));
    }
    return max(.193,lum);
}
fn polarLight(rd:vec3f,azimuth:f32)->vec3f{
    let t=u.eye.w*.043;
    // Whole turns in the periodic noise field keep the southern sky
    // continuous across atan2's wrap. The second veil trails the first.
    let x=azimuth+.16*sin(3.*azimuth+t*2.)+.047*sin(8.*azimuth-t);
    let y=rd.y-.312-.083*sin(5.*x+t)-.067*cos(9.*x+t*1.1);
    let arc=sampleTile(vec2f(.31830989*x-t*.08,.13*y+t*.02));
    let ridge=y+.067*(arc.x-.5);
    let streak=x+.044*ridge+.008*sin(x*15.+t);
    let rays=sampleTile(vec2f(1.9098593*streak+.07*t,.11*y));
    let pleats=sampleTile(vec2f(5.411268*streak+.126*t,.044*y));
    let thin=exp(-abs(ridge+.009)*67.);
    let energy=smoothstep(-.036,.01,ridge)*exp(-max(0.,ridge)*10.7)+.525*thin;
    let silk=exp(-45.*abs(ridge-.109-.034*sin(11.*x-.621*t)));
    let tint=mix(vec3f(.008,.88,.409),vec3f(.066,.374,.936),smoothstep(.004,.154,ridge));
    let veil=vec3f(.221,.125,.583)*silk*.292;
    return (tint*energy+veil)*(.127+.751*arc.x)*(.116+.893*rays.x+.497*pleats.x);
}
fn maritimeClouds(rd:vec3f)->vec3f{
    let farSea=(u.eye.y+43.)/max(.19,-rd.y);
    let uv=(u.eye.xz+rd.xz*farSea)*.0046;
    let t=.0012*u.eye.w;
    let n=sampleTile(uv-t).x;
    let n2=sampleTile(uv*2.29+t+n*.16).x;
    let n3=sampleTile(uv*7.1+n2*.14).x;
    let density=.6*n+.32*n2+.08*n3;
    let pink=mix(vec3f(.157,.096,.259),vec3f(1.32,.578,.495),smoothstep(.3,.69,density));
    let light=vec3f(1.03,.48,.259)*pow(max(0.,dot(rd,vec3f(-.37,.02,-.92))),6.);
    let edge=smoothstep(.07,.32,-rd.y);
    return mix(vec3f(.66,.263,.284)+light*.41,pink+light*(.31+.59*n2),edge);
}
@fragment fn atmosphere(@builtin(position) px:vec4f)->@location(0) vec4f{
    let rd=worldRay(px.xy/u.optics.xy);
    let r=i32(u.scene.x);
    let h=rd.y;
    let az=atan2(rd.x,-rd.z);
    let sky=vec2f(az,h);
    let t=u.eye.w;
    let fade=exp(-max(0.,rd.y)*5.6);
    var col=mix(upperLight[r],horizonLight[r],fade*fade*.63+fade*.37);
    let wisps=sampleTile(sky*vec2f(.159154943,.85)+vec2f(.0012*t,0)).x;
    if r!=1{
        col+=(stars(rd,82.)*.87+stars(rd,144.)*.53)*smoothstep(.04,.34,h)*select(1.,.16,r==3);
    }
    if r==0{
        let axis=normalize(vec3f(-.477,.303,-1));
        let moon=length(rd-axis);
        let disc=1.-smoothstep(.0444,.0459,moon);
        col+=polarLight(rd,az)*.89;
        if disc>.0{
            col=mix(col,vec3f(.749,.916,1.07)*lunarSea(rd,axis,.0451),disc);
        }
        col+=vec3f(.408,.647,1.)*(.192*exp(-moon*12.)+.037*exp(-43.*abs(moon-.137)));
        col+=vec3f(.22,.33,.64)*exp(-abs(h-.137)*9.)*smoothstep(.47,.87,wisps)*.29;
    }else if r==1{
        let mist=exp(-14.*abs(h-.11));
        col*=.51+wisps*.57;
        col+=vec3f(.23,.45,.32)*mist;
    }else if r==2{
        let center=normalize(vec3f(.53,.35,-1));
        let a=length(rd-center);
        let b=length(rd-center+vec3f(.046,-.041,0));
        let disc=1.-smoothstep(.092,.094,a);
        let edge=smoothstep(.091,.094,b);
        if disc>.0{
            let soil=lunarSea(rd,center,.093);
            let dark=vec3f(.072,.039,.095)*(.726+.491*soil);
            let shine=vec3f(1.784,1.029,.427)*soil;
            col=mix(col,mix(dark,shine,edge),disc);
        }
        col+=vec3f(.98,.592,.273)*(.106*exp(-a*6.));
        col+=vec3f(.36,.131,.078)*exp(-abs(h-.085)*9.)*wisps;
        col+=vec3f(.17,.108,.23)*square(wisps)*smoothstep(.2,.45,h)*exp(-4.*abs(az-.1+h));
    }else{
        let disc=length(rd-normalize(select(vec3f(-.295,.186,-1),vec3f(.389,.106,-1),u.hall.x>.5)));
        let layer=sampleTile(vec2f(az*.318309886+t*.0016,h*2.2+wisps*.12)).x;
        let cover=smoothstep(.49,.674,layer+.29*wisps-.164);
        let lit=vec3f(1.196,.312,.091)*exp(-disc*4.81);
        col+=lit;
        col+=vec3f(7.9,3.15,.98)*(1.-smoothstep(.057,.06,disc));
        col=mix(col,mix(vec3f(.32,.131,.347),vec3f(.93,.38,.38)+lit*.75,layer),cover*.69);
        if u.hall.x>.5{
            let gauze=sampleTile(vec2f(az*.242+t*.000531,h*2.41+layer*.114)).x;
            let cloud=sampleTile(vec2f(az*.163+t*.000366,h*1.47+gauze*.059)).x;
            let outline=.343*smoothstep(.357,.681,gauze)+cloud+.49*layer;
            let haze=vec3f(.794,.394,.217)*exp(-abs(h-.109)*5.3)+vec3f(.292,.226,.377);
            col+=haze*(.25+.7*exp(-disc*2.641));
            let lining=1.-smoothstep(.0,.127,abs(outline-.938));
            let pink=mix(vec3f(.214,.089,.246),vec3f(1.09,.491,.355),gauze);
            let body=pink*(.56+.886*layer)+vec3f(1.1,.511,.197)*lining*exp(-4.*disc);
            col=mix(col,body,.712*smoothstep(.78,1.228,outline)*smoothstep(.056,.228,disc));
        }
        col=mix(maritimeClouds(rd),col,smoothstep(-.134,.014,h));
    }
    if lightPhase()>.001{col=mix(col,cloudBank(rd,t,r),lightPhase());}
    if u.weather.x>.001{col=weatherSky(col,rd,r);}
    let mapBase=vec3f(.004,.008,.016)+horizonLight[r]*.038;
    return vec4f(mix(col*(1.-u.star.z*.63),mapBase,u.scene.y),1);
}
fn pointLight(delta:vec3f,n:vec3f,energy:f32)->f32{
    let d=dot(delta,delta);
    let b=max(0.,1.-d/83.);
    return (.068+.932*max(0.,dot(delta,n)*inverseSqrt(.017+d)))*b*b*energy/(.48+d);
}
fn localLighting(p:vec3f,n:vec3f)->vec3f{
    let column=vec2i(clamp(floor(p.xz*.25)+24.,vec2f(0),vec2f(47)));
    let at=8*(column.y*48+column.x);
    var warm=0.;
    var cold=0.;
    for(var i=0;i<8;i++){
        let a=lamps[at+i];
        if a.w==0. {break;}
        let power=pointLight(a.xyz-p,n,a.w);
        warm+=max(0.,power);cold-=min(0.,power);
    }
    let sway=vec2f(.26,-.55);
    let coord=rot(sway,u.walker.w);
    let lamp=u.walker.xyz+vec3f(coord.x,1.112,coord.y);
    warm+=pointLight(lamp-p,n,1.095+.045*sin(6.*u.eye.w))*(1.-u.shot.y);
    return vec3f(.825,.31,.049)*warm+vec3f(.022,.74,.95)*cold;
}
fn skyMist(p:vec3f,dir:vec3f,d:f32,r:i32)->vec3f{
    let low=saturate1((12.-p.y)*.044);
    var value=horizonLight[r]*.85;
    if r==0{value=mix(vec3f(.029,.066,.166),vec3f(.093,.20,.358),low);}
    if r==1{value=mix(vec3f(.012,.067,.061),vec3f(.006,.073,.092),low);}
    if r==2{value=mix(vec3f(.089,.043,.104),vec3f(.274,.124,.096),low);}
    if r==3{value=mix(vec3f(.254,.111,.268),vec3f(.71,.25,.226),low);}
    let sun=normalize(vec3f(-.43,.12,-1));
    value+=vec3f(.27,.091,.036)*pow(max(0.,dot(dir,sun)),8.)*select(0.,1.,r==3);
    return mix(value,alternateDistance(p,dir,r),lightPhase());
}
fn atmosphericFade(p:vec3f,d:f32,r:i32)->f32{
    let rate=array<f32,4>(.0049,.016,.0059,.0066);
    let layer=select(.749,1.24,r==1);
    let wild=select(1.,array<f32,4>(.847,.659,.554,.769)[r],u.slice.w>.5);
    let density=wild*(rate[r]+.013*saturate1((10.-p.y)*.062))*mix(1.,layer,lightPhase());
    let cover=1.-exp(-max(0.,d-6.)*density);
    return mix(cover,.035+.85*smoothstep(68.,113.,max(abs(p.x),abs(p.z))),u.scene.y);
}

// Material-specific variation is evaluated in world space. Align the grain to
// the surface normal so vertical beams, cliffs and floorboards keep their scale.
fn materialPlane(p:vec3f,n:vec3f)->vec2f{
    let a=abs(n);
    if a.y>max(a.x,a.z){return p.xz;}
    if a.x>a.z{return p.zy;}
    return p.xy;
}
fn ripple(uv:vec2f,t:f32,d:f32)->vec3f{
    let l=sampleTile(uv*vec2f(.021,.14)+vec2f(.012*t,.023*t));
    let s=sampleTile(uv.yx*vec2f(.27,.072)+vec2f(-.037*t,-.009*t)+l.x*.037);
    let v=vec2f((l.y+s.z-1.)*.102,(l.z+s.y-1.)*.29);
    return normalize(vec3f(v.x,1.,v.y)*(1.-.76*smoothstep(45.,150.,d))+vec3f(0,.11,0));
}
@fragment fn reflectionColor(v:Varying)->@location(0) vec4f{
    let p=v.pos;
    let m=i32(round(v.data.x));
    if p.y<u.display.z+.017||retractArc(i32(round(v.data.z)),p.y)||m==Hourglass||m==Water||m==Pool||m==Oasis||m==Ice{discard;}
    let r=i32(u.scene.x);
    let dir=normalize(p-u.eye.xyz);
    let d=distance(p,u.eye.xyz);
    let highlight=m==Glow||m==Spore||m==Light||m==Beacon||m==Crystal||m==Falls;
    let n=normalize(v.normal);
    var col=toLight(palette[m])*v.data.y*(hemisphere[r]*.67+keyHue[r]*abs(dot(n,keyDir))*.72);
    if highlight{col=toLight(palette[m])*select(2.83,.73,m==Falls);}
    if m==Cap||m==Brass{col+=palette[m]*.37;}
    if m==Rime||m==Skylight||m==Candle||m==QuickSand{col=toLight(palette[m])*2.1;}
    return vec4f(mix(col,skyMist(p,dir,d,r),atmosphericFade(p,d,r)*select(1.,.49,highlight)),1);
}
fn reflectionAt(p:vec3f,uv:vec2f,n:vec3f,base:vec3f)->vec3f{
    if u.display.w<.5||abs(p.y-u.display.z)>.113{return base;}
    let q=uv+n.xz*vec2f(.086,.129);
    let echo=textureSampleLevel(mirrorColor,smoothClamp,q,0.).rgb;
    let edge=min(uv,1.-uv);
    var weight=smoothstep(0.,.055,min(edge.x,edge.y))*.91;
    if u.slice.w>.5&&u.scene.x==2.{
        let view=u.eye.xyz-p;
        let radius=length(view);
        weight*=(1.-smoothstep(21.,27.,radius))*smoothstep(.067,.14,view.y/max(.001,radius));
    }
    return mix(base,echo,weight);
}
fn liquidSurface(p:vec3f,rd:vec3f,d:f32,r:i32,base:vec3f,uv:vec2f)->vec3f{
    let n=ripple(p.xz,u.eye.w,d);
    let ray=reflect(rd,n);
    let fresnel=.073+.87*pow(1.-saturate1(-dot(rd,n)),4.);
    let waves=sampleTile(p.xz*.056+u.eye.w*.006).x;
    var sky=atmosphereBase(ray,r);
    let gleam=pow(max(dot(ray,normalize(vec3f(-.45,.26,-1))),0.),270.);
    if r==0{sky+=polarLight(ray,atan2(ray.x,-ray.z))*.69;}
    let deepColors=array<vec3f,4>(vec3f(.001,.051,.106),vec3f(.003,.084,.084),
                                    vec3f(.005,.117,.147),vec3f(.001,.085,.086));
    let deep=deepColors[r]*(.65+.83*waves);
    let light=localLighting(p,n)*(.167+fresnel*.38);
    let reflectedColor=reflectionAt(p,uv,n,sky);
    let highlights=pow(max(0.,dot(n,normalize(keyDir-rd))),76.);
    return mix(deep+base*.054,reflectedColor,.21+fresnel*.67)+vec3f(.7,.91,1.)*gleam+light+vec3f(.48)*highlights;
}
fn masonry(uv:vec2f,scale:f32)->vec2f{
    var q=uv*scale;
    q.x+=.5*floor(q.y);
    let frac=abs(fract(q)-.5);
    let line=max(frac.x,frac.y);
    let brick=hash(floor(q));
    let crack=smoothstep(.448,.493,line);
    return vec2f((.8+.37*brick)*(1.-.408*crack),crack);
}
fn frost(p:vec3f,n:vec3f)->f32{
    let lower=sampleTile(p.xz*.021+p.y*.0021).x;
    let grains=sampleTile(p.xz*.108+p.y*.014).x;
    return smoothstep(.86,1.03,abs(n.y)*.85+lower*.49+grains*.22);
}
// Apply identical coverage and cutaway tests to both visibility paths.
fn keepHit(v:Varying){
    let p=v.pos;
    let m=i32(round(v.data.x));
    let j=i32(round(v.data.z));
    let person=j>0&&j<10;
    let map=u.scene.y;
    let dither=hash(floor(v.position.xy));
    let animal=j>=184&&j<192&&u.slice.w<.5;
    if m==Hourglass||cutRoom(p,j)||retractArc(j,p.y)||orbitCover(p,j,m,dither){discard;}
    if animal && dither>u.motion.z{discard;}
    if isMate(j)&&dither>u.posture.z{discard;}
    if u.flags.w!=0u&&scoutCover(p,j,m,dither){discard;}
    if (j==126 && dither<map*2.2) || (person && dither<u.pose.z) {discard;}
    let camera=u.scene.z;
    let eyeGap=dot(p-u.eye.xyz,u.ahead.xyz);
    if !person && !isMate(j) && (j<10 || j>12) && u.motion.w<.05 && camera>1. && map<.49 && eyeGap<camera-.31 && p.y>u.walker.y+.27{
        let delta=p-u.eye.xyz;
        let center=u.walker.xyz+vec3f(0,1.15,0)-u.eye.xyz;
        let screenDist=length(delta-center*(eyeGap/max(.4,dot(u.ahead.xyz,center))));
        let radius=.427+.087*(camera-eyeGap);
        if screenDist<radius*(1.+.22*dither)||eyeGap<.21 {discard;}
    }
}
// WebGPU records the closest surface once. Octahedral normals take 20
// bits. Store forward distance as 4 exponent and 15 mantissa bits so the
// reconstructed material coordinates keep their precision far from the eye.
// A cleared pixel has code 0, strictly in front of the 0.10 m near plane.
@group(0) @binding(29) var visible:texture_2d<u32>;
@fragment fn recordSurface(v:Varying)->@location(0) vec4u{
    keepHit(v);
    let n=v.normal/max(.00001,dot(abs(v.normal),vec3f(1)));
    let folded=(1.-abs(n.yx))*select(vec2f(-1),vec2f(1),n.xy>=vec2f(0));
    let sn=vec2u(round(select(folded,n.xy,n.z>=0.)*511.+511.));
    let code=((bitcast<u32>(1./v.position.w)-0x3d800000u)+128u)>>8u;
    let tone=u32(clamp(round(v.data.y*127.5),0.,511.));
    let material=u32(round(v.data.x));
    let joint=u32(round(v.data.z));
    return vec4u(sn.x|((code&63u)<<10u),sn.y|(((code>>6u)&63u)<<10u),
                 (code>>12u)|(tone<<7u),material|(joint<<8u));
}
@fragment fn lightSurface(@builtin(position) px:vec4f)->@location(0) vec4f{
    let a=textureLoad(visible,vec2i(px.xy),0);
    let code=(a.x>>10u)|((a.y>>10u)<<6u)|((a.z&127u)<<12u);
    if code==0u{discard;}
    let dist=bitcast<f32>(0x3d800000u+(code<<8u));
    let q=(px.xy/u.optics.xy-u.spot.zw)*2.-1.;
    let xyz=u.eye.xyz+dist*(u.ahead.xyz+u.right.xyz*q.x/u.right.w-u.up.xyz*q.y/u.up.w);
    let oct=vec2f(a.xy&vec2u(1023))/511.-1.;
    let h=1.-abs(oct.x)-abs(oct.y);
    let g=normalize(vec3f(oct-select(vec2f(-1),vec2f(1),oct>=vec2f(0))*max(0.,-h),h));
    let data=vec3f(f32(a.w&255u),f32(a.z>>7u)/127.5,f32(a.w>>8u));
    return shadeSurface(Varying(px,xyz,g,data));
}
// Low-memory devices and the compatibility path use the original varyings.
@fragment fn firstHit(v:Varying)->@location(0) vec4f{
    keepHit(v);
    return vec4f(0.);
}
@fragment fn surface(v:Varying)->@location(0) vec4f{
    return shadeSurface(v);
}
fn shadeSurface(v:Varying)->vec4f{
    let p=v.pos;
    let d=distance(u.eye.xyz,p);
    let dir=(p-u.eye.xyz)/max(.0001,d);
    let source=i32(round(v.data.x));
    let soil=array<i32,4>(Snow,Moss,Sand,Grass);
    let path=array<i32,4>(Track,Mud,Steps,Deck);
    var m=select(source,path[i32(u.scene.x)],source==Verge);
    if source==BlueIce{m=Ice;}
    if source==Loam{m=soil[i32(u.scene.x)];if u.scene.x==3.&&v.normal.y<.57{m=Reef;}}
    let j=i32(round(v.data.z));
    let person=j>0 && j<10;
    let r=i32(u.scene.x);
    let t=u.eye.w;
    let map=u.scene.y;
    let animal=j>=184&&j<192&&u.slice.w<.5;
    if m==Enamel&&j>=21&&j<=23{return orielGlass(p,j-21,false);}
    let liquid=m==Water||m==Oasis||m==Pool;
    let ice=m==Crystal||m==Ice;
    let lamp=m==Light||m==Beacon||m==Glow||m==Spore;
    let snow=m==Snow||m==Track||m==Frost;
    let metallic=m==Brass||m==Copper||m==Metal||m==Patina||m==Filigree;
    let foliage=m==Grove||m==Pine||m==Grass||m==Moss||m==Fern||m==Needle||m==Sprig||m==Sedge||m==ShadeLeaf;
    let mineral=m==Peak||m==AlpineWall||m==Cliff||m==Reef||m==Shard||m==Stone||m==Clay||m==Brick||m==Steps||m==Dune;
    let wood=m==Trunk||m==Bark||m==Timber||m==Deck||m==Plank||m==Mahogany||m==Amber;
    let textile=m==Linen||m==Scarlet||m==Sail||m==Weave||m==Silk||m==Damask||m==CanvasSail||m==CrimsonSail;
    let glossy=m==Tile||metallic||ice;
    let y=select(v.data.y,1.,source==Verge||source==Loam);
    let rawN=v.normal*inverseSqrt(max(.001,dot(v.normal,v.normal)));
    let n=select(rawN,-rawN,dot(rawN,dir)>.005);
    let uv=materialPlane(p,n);
    let soft=sampleTile(uv*.057);
    let grain=sampleTile(uv*.281+soft.x*.017);
    let near=1.-smoothstep(16.,81.,d);
    var albedo=toLight(palette[m])*mix(.91,y,.68);
    var bump=.043;
    var rough=.76;
    if snow{
        albedo=mix(vec3f(.61,.756,.963),vec3f(.926,.973,1.),soft.x);
        if m==Frost {albedo*=vec3f(.42,.52,.62);}
        if m==Track {albedo*=mix(vec3f(.72,.735,.761),vec3f(.97),grain.x);}
        albedo*=.83+.22*y;
        bump=.083;rough=.83;
        if m!=Frost&&n.y>.52&&d<43.{
            let flurry=vec2f(.887*p.x+.462*p.z,-.462*p.x+.887*p.z);
            let grainUV=flurry*vec2f(.0137,.114)+vec2f(.09*soft.x,.073*soft.x);
            let wind=sampleTile(grainUV);
            let dune=sampleTile(2.74*grainUV+.079*wind.x);
            let crust=.53*wind.x+.289*dune.x+.181*grain.x;
            let curl=smoothstep(.519,.719,crust)-.37*smoothstep(.283,.532,crust);
            let powder=1.-smoothstep(9.,42.,d);
            albedo*=1.+(curl*.173-.042+.105*(grain.w-.5))*powder;
            bump+=.106*powder;
        }
    }
    if mineral{
        let shape=sampleTile(uv*vec2f(.072,.204)+.07*soft.x).x;
        let chalk=sampleTile(uv*.038+shape*.027).x;
        albedo*=.38+.94*shape+.44*chalk;
        bump=.48;rough=.861;
        if m==Shard||m==Reef{
            let pattern=sampleTile(uv*vec2f(.077,.24)+soft.x*.061);
            albedo=mix(vec3f(.054,.033,.093),vec3f(.316,.165,.254),pattern.x*.83+chalk*.22)*y;
        }
        if m==Peak||m==AlpineWall{
            let fractured=sampleTile(uv*vec2f(.028,.011)).x;
            let veins=sampleTile(uv*vec2f(.121,.033)+fractured*.07).x;
            let mantle=abs(n.y)*.92+fractured*.42+veins*.273+clamp(p.y*.006,0.,.356);
            let cover=smoothstep(.97,1.132,mantle-select(0.,.135,m==AlpineWall));
            var rock=mix(vec3f(.017,.031,.061),vec3f(.24,.312,.413),shape*chalk)*y;
            let icecap=vec3f(.617,.758,.958)*(.69+.43*chalk);
            albedo=mix(rock,icecap,cover);
            if m==Peak&&j==126{
                // Sastrugi lie along the fall line. Offset the smaller
                // gullies with a slower fold instead of mapping noise
                // independently onto the three dominant projection axes.
                let cliffUV=p.xz+vec2f(.217,-.146)*p.y;
                let bend=sampleTile(cliffUV*.0042+vec2f(.27,.151)).x;
                let flutes=sampleTile(vec2f(dot(cliffUV,vec2f(.031,.021))+.089*bend,p.y*.00419)+.018*fractured);
                let ridge=sampleTile(cliffUV*.018+.032*bend);
                let altitude=smoothstep(13.,44.,p.y);
                let slope=abs(n.y)*.579+flutes.x*.45+ridge.x*.372+bend*.249+altitude*.18;
                let snowline=smoothstep(.911,1.065,slope);
                let glint=smoothstep(.266,.838,dot(n,normalize(vec3f(-.737,.431,.384)))*.5+.5);
                let chalky=vec3f(.677,.825,.991)*(.488+.714*flutes.x+.253*glint);
                let schist=vec3f(.043,.069,.141)*(.351+ridge.x+.332*bend);
                albedo=mix(schist,chalky,snowline)*(.147+.93*y*y);
            }
            bump=.62;
        }
        if m==Cliff {
            albedo=mix(vec3f(.032,.051,.087),vec3f(.21,.245,.283),soft.x*grain.x)*y;
            if r==0 && j==126 {
                albedo=mix(albedo,vec3f(.52,.647,.78),frost(p,n)*.94);
            }
        }else if m==Stone{
            albedo=mix(vec3f(.101,.117,.152),vec3f(.383,.333,.276),soft.x)*y;
        }
        if (m==Clay||m==Brick||m==Stone||m==Steps) && d<102.{
            let block=masonry(uv*vec2f(.86,1.64)+.023*grain.x,select(1.1,2.15,m==Steps));
            albedo*=mix(1.,block.x,near);
        }
        if m==Steps&&r==0{albedo=mix(albedo,vec3f(.7,.79,.86),.73*abs(n.y));}
    }
    if wood{
        let planks=m==Deck||m==Plank;
        let timberUv=select(uv,uv.yx,planks||abs(n.y)>.7);
        let rings=sampleTile(timberUv*vec2f(.61,.041)+soft.x*.027);
        let stripe=.5+.5*sin(timberUv.x*59.+rings.x*26.);
        albedo*=.405+.795*rings.x+.142*stripe*near;
        if m==Trunk||m==Bark{albedo*=vec3f(.753,.853,.632);}
        if m==Trunk{
            let bark=sampleTile((p.xz+vec2f(p.z*.43,p.y*.061))*vec2f(.25,.023));
            let split=abs(sin((p.x+p.z)*8.71+8.4*bark.x+soft.x*.79));
            albedo=mix(albedo,vec3f(.026,.089,.019),smoothstep(.47,.79,soft.x)*.8);
            albedo*=.51+.53*smoothstep(.013,.46,split);
        }
        if m==Plank||m==Deck{
            let seams=abs(fract(uv.y*2.17)-.5);
            let joint=smoothstep(.009,.044,seams);
            albedo*=mix(1.,.65+.35*joint,near);
        }
        if m==Deck{albedo*=.75+.25*smoothstep(.011,.038,abs(fract(uv.x*2.7)-.5));}
        bump=.27;rough=.545;
    }
    if foliage{
        albedo*=.34+soft.x+.17*grain.x;
        if m==Pine{albedo*=vec3f(.61,.89,.76);}
        if m==Grove{albedo*=.76;}
        if m==Moss||m==Grass{
            albedo=mix(vec3f(.032,.086,.026),albedo,smoothstep(.22,.79,soft.x));
            if r==1{albedo*=vec3f(.48,.61,.83);}
        }
        bump=.433;
    }
    if m==Mud||m==Sand{
        let wave=sin(p.x*17.+p.z*8.6+soft.x*29.);
        albedo*=.73+.37*soft.x+.16*grain.x+wave*.054*near;
        bump=.204;
        if m==Mud{albedo*=.74;}
    }
    if source==Verge{
        let weight=smoothstep(.095,.9,v.data.y+.82*(soft.x-.5)+.33*(grain.x-.5));
        var base=toLight(palette[soil[r]]);
        if r==0{base=mix(vec3f(.61,.756,.963),vec3f(.926,.973,1.),soft.x)*1.05;}
        if r==1||r==3{base=mix(vec3f(.048,.112,.028),base*(.34+soft.x+.17*grain.x),smoothstep(.19,.79,soft.x));}
        if r==1{base*=vec3f(.48,.61,.83);}
        if r==2{base*=.73+.37*soft.x+.16*grain.x;}
        albedo=mix(base,albedo,weight);
    }
    if m==Sail||m==Flag{
        let stitch=min(fract(uv.x*1.21),1.-fract(uv.x*1.21));
        albedo*=.81+.15*smoothstep(.007,.021,stitch)+.061*grain.x;
    }
    if m==Tile{
        let grout=masonry(uv,2.3);
        albedo*=grout.x;rough=.23;
    }
    if person||textile{
        if m==Scarlet{
            albedo=vec3f(.663,.021,.037)*(.786+.214*y);
            if person{albedo*=.772+.387*grain.x;}
        }
        if m==Weave{albedo=vec3f(.71,.402,.126);}
        rough=.71;
        bump=.052;
    }
    if source==Loam&&m!=Reef{
        let pathMask=smoothstep(.29,.59,v.data.y+.143*(grain.x-.5));
        let clay=mix(vec3f(.136,.072,.019),vec3f(.38,.229,.076),soft.x);
        if r==0{
            let bed=mix(vec3f(.52,.697,.928),vec3f(.847,.899,1.),grain.w);
            albedo=mix(albedo,bed*.84,pathMask);
        }else if r==2{
            let stones=masonry(p.xz*vec2f(.72,1.34)+.014*grain.x,1.45);
            albedo=mix(albedo,vec3f(.77,.477,.239)*stones.x*(.66+.51*soft.x),pathMask);
        }else{
            let wild=select(vec3f(.106,.196,.014),vec3f(.234,.34,.033),r==3);
            let leaves=wild*(.47+grain.w*.54+.42*soft.x);
            albedo=mix(mix(albedo,leaves,.62),clay*select(.78,1.68,r==3),pathMask);
        }
    }
    if metallic{rough=select(.36,.235,m==Brass);}
    if ice{rough=.139;bump=.073;}
    let noiseBump=vec3f(grain.y-.5,(grain.w-.5)*.34,grain.z-.5);
    let N=normalize(n+noiseBump*bump*near);
    if (snow||m==Sand||m==Moss||m==Mud||m==Steps) && !person && n.y>.51 {
        let track=underFoot(p);
        albedo*=1.-.46*track.x+.34*track.y;
        albedo=mix(albedo,albedo*vec3f(.67,.82,.94),track.x);
    }
    let lit=sunlight(p+n*.036,N)*select(travelerLight(p),1.,person);
    let wrap=select(0.,.24,foliage||snow||textile);
    let ndl=saturate1((dot(keyDir,N)+wrap)/(1.+wrap));
    let nv=saturate1(dot(-dir,N));
    let halfV=normalize(keyDir-dir);
    let fresnel=pow(1.-nv,4.);
    let lobe=pow(lambert(halfV,N),2.+95.*square(1.-rough));
    let spec=select(.043,.81,metallic);
    let falloff=.41+.59*saturate1(N.y*.69+.47);
    let inCity=u.slice.w>.5&&r==2;
    let key=mix(keyHue[r],select(secondKey[r],vec3f(1.38,.91,.482),inCity),lightPhase());
    let ambient=select(secondBounce[r],vec3f(.314,.272,.273),inCity);
    let sky=mix(hemisphere[r],ambient,lightPhase())*falloff;
    var direct=key*(.045+.96*lit)*ndl;
    if r==3 {direct+=mix(vec3f(.47,.16,.089),vec3f(.17,.321,.42),lightPhase())*lambert(N,normalize(vec3f(-.41,.32,-.94)));}
    let oil=localLighting(p,N)*mix(1.,select(.61,1.24,r==2),lightPhase());
    var col=albedo*(sky+direct+oil+vec3f(.014));
    col+=key*lobe*lit*(.26+.74*ndl)*mix(vec3f(spec),albedo,spec);
    col+=fresnel*(1.-rough*.87)*hemisphere[r]*.52;
    if metallic{
        let environment=reflect(dir,N);
        col=col*.69+albedo*(.26+1.63*pow(abs(environment.y),5.))*vec3f(1.,.727,.404);
    }
    if r==0&&lightPhase()>.001&&p.y>6.{
        let crest=smoothstep(6.,31.,p.y)*(.21+.79*lambert(N,normalize(vec3f(-.41,.369,-.77))));
        col+=vec3f(1.104,.406,.089)*albedo*(crest*lightPhase());
    }
    if snow{
        if d<19. && n.y>.51{
            // Crystals sit on the ground. Only the specular alignment
            // changes as the camera moves past a glint.
            let grainPos=p.xz*9.41;
            let seed=hash(floor(grainPos));
            let dither=fract(grainPos)-.151-.69*fract(vec2f(7.74,13.31)*seed);
            let slope=dot(dir,vec3f(.534,.781,.306));
            let sparkle=smoothstep(.73,.988,seed)*smoothstep(.843,.998,cos(seed*761.+slope*19.));
            let w=.041+min(.155,10.85*d/u.optics.y);
            let glitter=exp(-dot(dither,dither)/(w*w))*.079/w;
            col+=vec3f(.734,.829,1.)*glitter*sparkle*(.34+lit)*(1.-smoothstep(9.,18.,d));
        }
    }
    if liquid{
        col=liquidSurface(p,dir,d,r,albedo,v.position.xy/u.optics.xy-u.spot.zw);
    }
    if ice{
        let seam=sampleTile(uv*vec2f(.14,.023)+soft.x*.012);
        let under=vec3f(.009,.232,.38);
        col=mix(under,col,.39)+vec3f(.026,.463,.751)*square(seam.x)*(.53+y);
        col+=vec3f(.27,.772,.84)*(fresnel+.14);
        if m==Crystal{col+=vec3f(.047,.91,1.24)*square(y)*(.29+seam.x);}
        if source==BlueIce{
            let band=sampleTile(p.xy*vec2f(.043,.238)+p.z*.046).x;
            let border=pow(max(0.,1.-abs(band-.494)*21.),1.4);
            col=mix(vec3f(.007,.201,.386),vec3f(.033,.68,.911),
                clamp((N.y+.29)*.4+grain.y*.43+soft.x*.24,0.,1.))*(.68+lit*.74);
            col+=vec3f(.37,.81,.94)*(.13*border+.31*fresnel+smoothstep(.59,.91,N.y)*.43);
            col+=vec3f(.021,.55,.977)*max(0.,-N.y)*(.53+.63*band);
        }
        if abs(n.y)>.89 && source==Ice{
            let echo=reflectionAt(p,v.position.xy/u.optics.xy-u.spot.zw,N,atmosphereBase(reflect(dir,N),0));
            col=mix(col*.63,echo,.58+.25*fresnel);
        }
    }
    if m==Lagoon{
        col=mix(col,vec3f(.018,.351,.373)*(.3+soft.x)*(.47+.36*abs(N.y)),.61);
        col+=vec3f(.11,.57,.54)*square(fresnel);
    }
    if m==Glacial{
        let strata=sampleTile(uv*vec2f(.084,.025)+soft.x*.036);
        let ribs=pow(max(0.,1.-abs(strata.x-.544)*11.7),2.);
        let caustic=.57+.22*sin(p.y*3.91+soft.y*9.)+.21*cos(t*.61+uv.y*8.+strata.x*7.);
        let light=vec3f(.011,.279,.661);
        col=mix(col,light*strata.x*caustic,.459)+vec3f(.019,.131,.174)*ribs*soft.z;
        col+=vec3f(.074,.289,.46)*fresnel;
    }
    if m==Falls{
        let uvFlow=uv*vec2f(.47,.024)+vec2f(0,.17*t);
        let run=sampleTile(uvFlow+soft.x*.014).x;
        let white=sampleTile(uvFlow*vec2f(.24,2.15)+vec2f(0,t*.13)).x;
        col=mix(vec3f(.006,.134,.17),vec3f(.71,1.1,.95),saturate1(run*white*1.68));
    }
    if m==Foam{
        let wash=sampleTile(p.xz*.143+t*.066).x;
        col=mix(vec3f(.042,.246,.273),vec3f(.621,.908,.894),wash)*(.613+.33*n.y);
    }
    if m==Gill{
        let depth=mix(vec3f(.49,.092,.094),vec3f(1.83,.814,.245),.44+.55*abs(n.y));
        col=depth*(.67+soft.x*.49);
    }
    if m==Cap||m==Rose||m==Bloom||m==Petal||m==Stamen||m==Poppy||m==WildGold||m==Porcelain{
        col+=albedo*(.25+.52*soft.x+.49*fresnel);
        if m==Cap{col+=vec3f(.37,.038,.067)*(.31+.54*soft.x);}

    }
    if lamp{
        var tint=vec3f(1.,.396,.061);
        if m==Beacon && (u.flags.x & (1u<<u32(clamp(j-128,0,31))))!=0u{tint=vec3f(.03,.92,.739);}
        if m==Glow{tint=vec3f(.017,.86,.647);}
        if m==Spore{tint=vec3f(.97,.778,.173);}
        col=tint*(1.72+1.49*nv+.14*sin(t*3.17+p.x))*y;
    }
    if j==20{col+=albedo*(.38+.31*fresnel);}
    if j>=24 && j<=27 {
        let bounce=vec3f(1.,.88,.73)*(.37+.21*fresnel);
        col+=albedo*bounce;
        if m>=QuillRed&&m<=QuillGold{col=col*.51+albedo*(.787+.27*nv);}
    }
    if animal{col=shineVisitor(col,albedo,p,n,dir,m);}
    if u.hall.x>.5&&j>=152&&j<155{col+=albedo*(1.23+.41*fresnel);}
    if m==Wing{col+=vec3f(.017,.721,.657)*y;}
    if m==Letter{col+=vec3f(.64,.57,.45)*y;}
    if person{
        let velvet=m==Scarlet||m==Linen||m==Weave||m==Indigo;
        if velvet{
            let fuzz=pow(1.-nv,2.3)*(.187+.137*grain.x);
            let sheen=sqrt(albedo)*mix(vec3f(.729,.631,.572),vec3f(1.,.84,.629),ndl);
            col=col*.86+albedo*.122+sheen*fuzz;
            if m==Scarlet{
                col=mix(col,vec3f(.417,.011,.026)*y,.109);
                col+=vec3f(.064,.008,.004)*lambert(-N,keyDir);
            }
        }else{col+=albedo*(.15+.318*fresnel);}
    }else{
        let delta=p-u.walker.xyz;
        let horizontal=delta.xz+vec2f(.38,.26);
        let shadeAtFeet=exp(-dot(delta.xz,delta.xz)*3.3);
        let bodyShadow=exp(-dot(horizontal,horizontal)*1.31)*.32;
        let fade=saturate1(1.-abs(delta.y)*1.46);
        col*=1.-min(.82,(.63*shadeAtFeet+.38*bodyShadow)*fade)*(1.-u.pose.z*.56)*(1.-u.shot.y);
    }
    if j==191&&u.slice.w>.5{col=col*1.41+albedo*.419;}
    if isMate(j){col=companionShade(col,p,N,dir,m,y);}
    else if u.posture.z>.001&&!person{
        let delta=(p.xz-u.companion.xz)/u.posture.x;
        if dot(delta,delta)<4.&&abs(p.y-u.posture.w)<.672{
            let height=max(.0,u.companion.y-u.posture.w);
            let falloff=exp(-height*1.3)*u.posture.z*(1.-smoothstep(.13,.48,abs(p.y-u.posture.w)));
            let step=rot(delta,-u.companion.w)*vec2f(3.386,1.649);
            let q=delta+keyDir.xz*(.34+height*.37);
            col*=1.-(.456*exp(-dot(step,step))+.217*exp(-dot(q,q)*3.33))*falloff;
        }
    }
    var fog=atmosphericFade(p,d,r);
    if animal||isMate(j){fog*=.48;}
    if r==0 && !animal && u.motion.z>0. {
        let delta=p-u.visitor.xyz;
        let sig=exp(-.297*dot(delta.xz,delta.xz)-3.*abs(delta.y));
        col*=1.-.6*sig*u.motion.z;
    }
    if m==Peak&&j==126{
        let rise=smoothstep(11.,61.,p.y);
        let rim=pow(saturate1(1.-nv),1.89);
        let frostLight=lambert(N,normalize(vec3f(-.529,.737,.392)));
        col+=vec3f(.266,.408,.533)*albedo*(.027+.56*frostLight+.183*rim)*rise*(1.-lightPhase());
        fog=clamp(fog*(.832-.266*rise),.114,.853);
    }
    if m==Peak&&j!=126{fog=clamp(fog*.72,.14,.81);}
    var haze=skyMist(p,dir,d,r);
    if m==Peak&&j==126{
        let second=smoothstep(128.,179.,length(p.xz));
        let basin=1.-smoothstep(16.,68.,p.y);
        let cool=second*(1.-map)*(1.-lightPhase())*smoothstep(12.,87.,d);
        fog=mix(fog,.533+.136*basin,cool*.926);
        haze+=vec3f(.032,.064,.114)*cool*(.37+.63*basin);
    }
    if r==2{
        let spring=select(1.-smoothstep(5.,10.5,length(p-vec3f(-41,10,-38))),0.,inCity);
        let caustics=sampleTile(p.xz*.239+vec2f(-t*.007,t*.012)).x;
        col=mix(col,col*vec3f(.16,.67,1.04)+vec3f(.001,.034,.072)*caustics,spring*.91);
        if m==Lapis||m==Jade||m==Cobalt{col+=albedo*.132+vec3f(.018)*fresnel;}
        if m==Clay||m==Brick{
            let rust=sampleTile(uv*vec2f(.028,.012)).x;
            col*=.67+.51*rust;
        }
    }
    if r==1{
        let spray=(p-vec3f(0,1.04,-9.6))/vec3f(8.,3.68,6.3);
        let waterfallMist=select(exp(-dot(spray,spray)*.71),0.,u.slice.w>.5);
        col+=vec3f(.115,.291,.237)*waterfallMist*(.64+.36*sampleTile(p.xy*.08+t*.021).x);
        if !lamp && !person && m!=Falls{
            let canopy=sampleTile((p.xz-p.y*vec2f(.69,.48))*.064+t*.0009).x;
            let spots=smoothstep(.37,.68,canopy+.169*(soft.x-.5));
            col*=.63+.47*spots;
        }
    }
    if u.slice.w>.5&&u.slice.x>.5&&map<.99&&d<43.{
        let room=finishShelter(col,p,N,dir,albedo,m,r,j,fresnel,grain.x,person);
        col=mix(col,room,(1.-map)*(1.-smoothstep(27.,43.,d)));
    }
    if isFigure(j){
        col=figureEnamel(col,p,N,dir,m,j,y);
        fog*=.38;
    }
    if keeper(j){col=keeperColor(col,p,N,dir,m,j,y);}
    else if u.slice.w>.5&&d<36.{
        let feet=p-u.host.xyz;
        let lap=contact(feet.xz,vec2f(.637,.618));
        if feet.y<.021&&feet.y>-.86{col*=1.-.546*lap;}
    }
    if u.hall.x>.5 && map<.99 {
        if !person{
            col=mix(roomColor(col,p,N,dir,albedo,m,r,y,fresnel),col,map);
        }
        if r!=3{
            let hue=array<vec3f,3>(vec3f(.012,.077,.166),vec3f(.018,.063,.064),vec3f(.022,.079,.126));
            haze=hue[r];
            fog=(1.-exp(-max(d-7.,0.)*select(.0091,.0123,r==1)))*(1.-map);
        }else{
            let opening=1.-smoothstep(-79.,-29.,p.z);
            let light=pow(max(0.,dot(dir,normalize(vec3f(.389,.106,-1)))),11.);
            let edge=vec3f(.52,.188,.193)+vec3f(.752,.371,.198)*light;
            haze=mix(vec3f(.062,.021,.046)+vec3f(.16,.075,.048)*light,edge,opening);
            fog=(1.-exp(-max(d-6.,0.)*(.0069+opening*.0039)))*(1.-map);
        }
    }
    if map>.01 {
        haze=mix(haze,vec3f(.004,.008,.016)+horizonLight[r]*.038,map);
        if liquid{col*=1.-map*.77;}
        if !lamp{col*=1.-map*.32;}
        if m==Plank||m==Track||m==Mud||m==Tile||m==Steps{col+=map*.132;}
    }
    var resultColor=mix(col,haze,fog*select(1.,.47,lamp));
    if u.weather.y>.001||u.weather.x>.001{
        resultColor=weatherSurface(resultColor,p,N,dir,r,d,person,lamp,liquid,m==Mud||m==Steps,albedo);
    }
    return vec4f(resultColor,1);
}

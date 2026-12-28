
// Interior light is evaluated in the same world coordinates as the roof,
// paths and hinges. Rays through a skylight stop at the first visible surface.
fn awake()->f32{return smoothstep(.0,2.46,u.hall.z);}
fn chamberHue(r:i32)->vec3f{
    return array<vec3f,4>(vec3f(.074,.621,1.),vec3f(.371,.958,.69),
                           vec3f(1.,.597,.131),vec3f(1.,.474,.227))[r];
}
fn throughRoof(p:vec3f,r:i32)->vec2f{
    let angle=array<vec2f,4>(vec2f(.19,-.08),vec2f(.245,-.14),vec2f(-.23,-.19),vec2f(0));
    return p.xz-vec2f(0.,select(-3.,0.,r==0))-angle[r]*(p.y-12.);
}
fn lightWell(dir:vec3f,limit:f32,r:i32,seed:f32)->vec3f{
    let rate=select(11,19,u.optics.w>1.);
    let far=min(86.,limit);
    let step=far/f32(rate);
    var air=0.;
    for(var i=0;i<rate;i++){
        let t=(f32(i)+.18+.64*seed)*step;
        let p=u.eye.xyz+t*dir;
        let s=throughRoof(p,r);
        let h=saturate1((43.-p.y)/37.);
        let f=1.-smoothstep(5.+h*2.,6.3+8.5*h,length(s));
        let v=sampleTile(s*.089+u.eye.w*.0008).x;
        let stripes=.186+.814*smoothstep(.39,.75,v);
        air+=f*stripes*step*exp(-t*.025)*(.31+.77*(1.-h));
    }
    let hue=select(chamberHue(r),vec3f(.281,.826,.943),r==1);
    let strength=select(.017,.026,r==1);
    return mix(hue,vec3f(1.),.147)*air*(strength+.009*awake())*(1.-smoothstep(.0,.5,u.scene.y));
}
fn roomColor(base:vec3f,p:vec3f,n:vec3f,dir:vec3f,albedo:vec3f,
             m:i32,r:i32,tone:f32,fresnel:f32)->vec3f{
    let t=u.eye.w;
    let cue=chamberHue(r);
    let core=vec3f(0,select(13.,15.,r==0),select(-3.,0.,r==0));
    let distance2=dot(p-core,p-core);
    let well=1.-smoothstep(4.,19.,length(throughRoof(p,r)));
    let bright=awake();
    let front=.34+.66*max(0.,dot(n,normalize(core-p)));
    let bounce=cue*front*(.35+bright*.73)/(1.+distance2*.007);
    let high=well*saturate1(.19+.81*n.y);
    let light=bounce+vec3f(.146,.196,.234)*high;
    var col=base+albedo*light;
    if r==0 {
        let pool=1.-smoothstep(.37,6.8,p.y);
        let tide=sampleTile(p.xz*.078+p.y*.131+t*.011);
        let wave=1.-smoothstep(.0,.128,abs(tide.x-.438));
        let shimmer=cue*pool*(.035+.081*wave);
        col=col*vec3f(.938,1.063,1.092)+shimmer*albedo;
        if m==Water {col+=shimmer+.067*cue;}
        if m==Permafrost||m==Vein||m==Glacial {
            let uv=vec2f(p.x-.42*p.z,p.y)*vec2f(.065,.024);
            let facets=sampleTile(uv+.034*tide.x);
            let glint=pow(1.-smoothstep(.0,.19,abs(facets.x-.63)),2.);
            let stripe=pow(.50+.5*cos(dot(n,dir)*13.+1.74*facets.z),3.);
            let edges=saturate1(.23*fresnel+.116*glint+.077*stripe);
            if m==Permafrost{col*=vec3f(.62,.426,.731);}
            let veins=pow(saturate1(.79+dot(n,normalize(vec3f(-.24,.91,.43)))*.21),4.);
            col+=vec3f(.022,.243,.515)*veins*pow(max(0.,facets.x),2.);
            col+=cue*(.009+.136*pool+edges*.67)*tone;
            if m==Vein{col+=vec3f(.011,.083,.087)*tone;}
            if m==Glacial{col+=cue*.152*(.476+.58*facets.x);}
        }
    }
    if r==1{
        let shelf=1.-smoothstep(1.,4.56,abs(fract((p.y-.34)/6.98)*6.98-3.49));
        let reach=smoothstep(29.,42.,length(p.xz));
        let warm=vec3f(.84,.369,.117);
        let dust=sampleTile(p.xz*.069-p.y*.022+t*.001).x;
        let mottled=.154+.534*smoothstep(.31,.727,dust);
        let shadows=1.-smoothstep(7.,25.,length(p.xz));
        let bayAngle=atan2(p.x,p.z)*30.;
        let gradient=pow(.5+.5*cos(bayAngle),2.);
        let lampReach=(.147+.853*gradient)*(.31+.69*shelf);
        let pools=smoothstep(.39,.67,dust+.18*(gradient-.5));
        let litShelf=.29+lampReach*(.31+.31*pools);
        let amount=mix(.596+.197*shadows,litShelf,reach);
        col*=vec3f(1.045,.91,.957)*amount;
        col+=albedo*warm*((.091+.46*lampReach)*reach+.056+mottled*.125);
        if m==Deck||m==Plank{
            let grain=sampleTile(p.zx*vec2f(.317,.029)).z;
            let gleam=pow(saturate1(dot(reflect(dir,n),normalize(vec3f(-.08,.27,-.96)))),8.);
            col=col*vec3f(1.04,.864,.702)+vec3f(.22,.108,.064)*grain*gleam;
        }
        if m==Mahogany||m==Leather{col*=vec3f(1.16,.93,.89);}
        if m==Vellum{
            let leaf=1.-smoothstep(6.,10.,length(p.xz-vec2f(0,-4)));
            col+=vec3f(.397,.19,.081)*(.21+leaf*(.637+.65*bright)+.21*tone);
        }
        if m==Cap{col=col*vec3f(1.34,.79,.61)+vec3f(.17,.06,.021);}
        if m==Grove||m==Fern||m==Sprig {col+=albedo*vec3f(.011,.154,.043)*mottled;}
        if m==Light||m==Beacon||m==Glow||m==Spore{col=base;}
    }
    if r==2{
        // Blue-white caustic bands collect around low walls and the
        // underside of the arcades. Keep the stair treads distinct.
        let height=(1.-smoothstep(.4,6.7,p.y))*(1.-smoothstep(.12,.93,n.y)*.872);
        let uv=vec2f(p.x+.52*p.z,p.y-.72*p.z);
        let flow=sampleTile(uv*.042+vec2f(.007,-.023)*t);
        let wash=sampleTile(uv*.083+t*.026+flow.y*.148);
        let caustic=pow(1.-smoothstep(0.,.167,abs(wash.x-flow.x)),2.);
        let caustics=vec3f(.007,.114,.143)*(.086+.79*caustic)*height;
        let gallery=1.-smoothstep(29.,52.,length(p.xz));
        let bounceFill=.431+.319*gallery+.143*well;
        col=col*vec3f(.863,.864,.906)*bounceFill+caustics;
        if m==Midnight {
            let shaft=.4+.6*pow(abs(cos(atan2(p.x,p.z+.001)*15.)),8.);
            col=vec3f(.001,.008,.034)*shaft+vec3f(.008,.083,.131)*height*wash.y;
        }
        if m==Lazuli&&p.y>31.{
            let angle=atan2(p.x,p.z+.0001);
            let arc=pow(abs(cos(angle*15.)),8.);
            let ribs=pow(abs(cos(angle*75.)),79.);
            col*=.29+.21*arc+.148*ribs;
        }
        if m==Oasis{col=base*vec3f(.685,1.23,1.26)+caustics*.48;}
        if m==Falls {col=base*vec3f(.635,1.097,1.24)+vec3f(.018,.171,.197);}
        if m==Lazuli||m==Tile{
            let grid=masonry(uv*.483,1.51);
            let deep=vec3f(.008,.037,.151)*(.43+.97*wash.x);
            col=col*grid.x+deep+vec3f(.014,.131,.147)*fresnel;
            if m==Lazuli{col*=vec3f(.54,.59,.846);}
            if m==Lazuli&&p.y>31.{col*=.317;}
        }
        if m==Steps && n.y>.75 {
            let lum=(.41+.71*wash.x)*(.5+.5*flow.z);
            let q=fract((p.xz+vec2f(.0,3.))* .577)-.5;
            let a=max(abs(q.x),abs(q.y));
            let b=.7071*(abs(q.x)+abs(q.y));
            let star=min(a,b);
            let line=1.-smoothstep(.003,.023,abs(star-.297));
            let joint=smoothstep(.46,.499,a);
            let reach=1.-smoothstep(17.,53.,distance(u.eye.xyz,p));
            let mosaic=mix(col*.87,vec3f(.021,.179,.219)*lum+col*.24,
                           1.-smoothstep(.19,.23,star));
            let gilt=mix(mosaic,vec3f(.77,.423,.106),line*.785);
            col=mix(col,gilt*(1.-.5*joint),reach*.873);
        }
        if m==Damask{
            let weave=.93+.08*sin(p.y*61.);
            col=col*vec3f(1.12,.547,.58)*weave+vec3f(.163,.004,.008)*(.36+.73*flow.z);
        }
        if m==QuickSand{
            let granules=sampleTile((p.xz+vec2f(.643,-.791)*p.y)*.619+vec2f(.0,.023)*t*bright);
            let glints=smoothstep(.83,.967,granules.w);
            let gold=mix(vec3f(.72,.141,.013),vec3f(1.684,.795,.064),.071+.82*granules.x);
            let gleam=.19+.81*max(.0,n.y);
            col=gold*(.337+.283*tone+.47*gleam+.35*bright)+vec3f(1.38,.816,.189)*glints;
        }
        if m==Light||m==Glow||m==Beacon{col=base;}
    }
    if r==3{
        let sunset=normalize(vec3f(.389,.106,-1.));
        let rim=pow(max(0.,dot(reflect(dir,n),sunset)),9.);
        let sun=vec3f(1.,.411,.121);
        let outside=1.-smoothstep(-41.,21.,p.z+.427*abs(p.x));
        let deck=.28+.72*outside;
        let south=max(0.,dot(n,sunset));
        col=base*(.387+.362*outside)+sun*albedo*deck*(.302+.771*south);
        if m==CanvasSail||m==CrimsonSail||m==Braiding||m==Stitch{
            let flax=sampleTile(vec2f(p.x*.41,p.y*.056)).z;
            let thin=.516+.284*flax+.219*abs(dot(n,sunset));
            let transmission=vec3f(1.26,.653,.298)*thin;
            col=albedo*(vec3f(.36,.268,.27)+transmission+.423*abs(n.x));
            if m==CrimsonSail {col+=vec3f(.29,.003,.002)*thin;}
            if m==Braiding {col+=vec3f(.42,.136,.018);}
            if m==Stitch {col*=.61;}
        }
        if m==Deck||m==Plank{
            let grain=sampleTile(p.xz*vec2f(.59,.031)).w;
            col+=sun*rim*(.119+.261*grain);
        }
        if m==Light||m==Glow||m==Beacon{col=base;}
    }
    if m==Brass||m==Patina||m==Filigree{
        let env=reflect(dir,n);
        let gleam=pow(saturate1(dot(env,normalize(vec3f(.21,.732,.67)))),27.);
        col+=vec3f(.25,.124,.028)*(.679+.29*abs(n.y)+fresnel+gleam*4.);
    }
    if m==Rime {
        let glints=.75+.25*cos(dot(p,vec3f(2.82,1.71,1.1))-.813*t);
        col=vec3f(.304,.91,2.08)*(.54+.62*bright+.351*glints+.506*abs(n.y))
             +vec3f(.63,.81,1.)*(.28+fresnel);
    }
    if m==Skylight{col=cue*1.47+vec3f(1.48);}
    if m==Candle{col=vec3f(2.1,1.017,.269)*(.886+.112*sin(3.38*t+p.x));}
    return col;
}

// Both walls of the blown glass contribute a grazing reflection. The shape
// of the highlights comes from directions to the oculus and the radial bays.
// Additive energy preserves the opaque geometry and particles behind it.
@fragment fn glassWall(v:Varying)->@location(0) vec4f{
    if cutRoom(v.pos,30){discard;}
    let rd=normalize(v.pos-u.eye.xyz);
    let n=normalize(v.normal);
    let outgoing=reflect(rd,n);
    let incidence=abs(dot(rd,n));
    let edge=pow(1.-saturate1(incidence),4.38);
    let phi=atan2(outgoing.z,outgoing.x+.0001);
    let aperture=pow(max(0.,dot(outgoing,normalize(vec3f(.07,1.,-.16)))),39.);
    let band=pow(abs(cos(phi*8.)),61.);
    let arch=band*(1.-smoothstep(.13,.68,abs(outgoing.y-.17)));
    let streak=pow(max(0.,dot(outgoing,normalize(vec3f(-.73,.43,.66)))),171.);
    let spun=pow(abs(cos(phi*12.)),26.)*pow(1.-abs(outgoing.y-.03)*.89,31.);
    let fine=.81+.19*cos(23.*v.pos.y+13.*n.x+2.*n.y);
    var glow=vec3f(.044,.106,.142)*(.22+.23*edge);
    glow+=vec3f(.667,.85,1.15)*(.87*edge+.816*aperture+.219*arch+streak*1.87);
    glow+=vec3f(1.,.631,.189)*(.577*spun+.192*edge*(.5+.5*awake()));
    glow*=select(.53,.92,dot(n,rd)<0.)*fine*v.data.y;
    let close=smoothstep(.216,1.28,length(v.pos-u.eye.xyz));
    return vec4f(glow*(1.-smoothstep(.12,.92,u.scene.y))*close,0);
}

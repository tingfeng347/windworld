// The festival is rendered in the landscape pass, before either the
// character resolver or the film pass. Lanterns test and write actual depth.
struct FestivalLight { centre:vec4f, angle:vec4f, style:vec4f }
struct LanternVarying {
    @builtin(position) screen:vec4f, @location(0) paper:vec3f,
    @location(1) normal:vec3f, @location(2) data:vec4f,
    @location(3) world:vec3f, @location(4) tint:vec3f
}
@group(0) @binding(27) var<storage,read> parade:array<FestivalLight>;
@group(0) @binding(28) var strokes:texture_2d<f32>;
fn floatTurn(q:vec3f,a:vec3f)->vec3f{
    let b=rot(q.xy,a.z);
    let c=rot(vec2f(b.y,q.z),a.y);
    let d=rot(vec2f(b.x,c.y),-a.x);
    return vec3f(d.x,c.x,d.y);
}
@vertex fn skyLamp(@builtin(vertex_index) id:u32,@builtin(instance_index) ii:u32)->LanternVarying{
    let x=mesh[id*3];let y=mesh[id*3+1];let z=mesh[id*3+2];
    let level=z>>24u;
    let k=array<u32,3>(0,1,33)[level]+ii;
    let l=parade[k];
    let m=(y>>16u)&255u;
    var p=(vec3f(vec3u(x&65535u,x>>16u,y&65535u))-32768.)/128.;
    var n=unpack4x8unorm(z).xyz*2.-1.;
    if p.y< -32.{
        let t=l.angle.w;
        let drop=max(0.,-p.y-select(32.,63.,length(p.xz)<19.));
        let tail=drop*smoothstep(.0,22.,drop);
        let swing=vec2f(sin(t*2.17+.029*p.y+.033*p.z),cos(t*2.42-.026*p.x));
        p+=vec3f(swing.x,.091*dot(swing,swing),swing.y)*tail*.132;
    }
    let pos=l.centre.xyz+l.centre.w*floatTurn(p,l.angle.xyz);
    let shade=f32(y>>24u)/127.5;
    let style=i32(l.style.x);
    let hue=array<vec3f,5>(vec3f(1.,.124,.035),vec3f(.006,.674,.57),
        vec3f(1.,.47,.028),vec3f(1.,.142,.392),vec3f(.22,.363,1.))[style];
    return LanternVarying(project(pos),p,floatTurn(n,l.angle.xyz),
        vec4f(f32(m),shade*l.style.y,f32(k),f32(level)),pos,hue);
}
fn lanternPaper(v:LanternVarying)->vec3f{
    let p=v.paper;
    let r=normalize(u.eye.xyz-v.world);
    let n=normalize(v.normal);
    let m=i32(round(v.data.x));
    let main=v.data.z<.5;
    let side=select(-p.z*sign(p.x),p.x*sign(p.z),abs(p.z)>abs(p.x));
    let light=clamp(dot(n,normalize(vec3f(-.55,.634,.412)))*.5+.5,.0,1.);
    let rim=pow(1.-abs(dot(n,r)),2.);
    let gleam=.5+.5*sin(dot(reflect(-r,n),vec3f(13.21,2.52,1.4)));
    let amber=vec3f(1.,.494,.129);
    let lumin=v.data.y;
    if m==1||m==2{
        let colour=v.tint;
        let detail=v.data.w<1.5;
        let h=abs(p.y+.3);
        let nearBand=1.-smoothstep(1.,4.6,abs(h-32.));
        let fold=.914+.086*cos(side*1.28);
        let silhouette=.74+.26*light;
        let ribs=1.-.34*nearBand;
        let beam=1.-smoothstep(.0,1.,length(vec2f(side*.018,(p.y+9.)*.019)));
        let edge=smoothstep(23.,32.,abs(side));
        let cream=vec3f(1.,.692,.31);
        var rgb=mix(colour,cream,.11+.33*beam)*(1.66+2.64*beam);
        if !detail{
            return mix(colour,cream,.147+.61*beam)*ribs*silhouette*lumin*(2.93+3.1*beam);
        }
        if main&&m==1{
            let uv=vec2f(side,-p.y)/56.+.5;
            let mask=textureSampleLevel(strokes,smoothClamp,uv,0.).r;
            let ink=mask*select(.0,1.,all(uv>=vec2f(0))&&all(uv<=vec2f(1)));
            let thread=hash(floor(vec2f(side,p.y)*vec2f(6.1,13.)));
            let fibre=hash(floor(vec2f(side,p.y)*vec2f(.98,36.)));
            let pulp=.89+thread*.16+fibre*.084;
            let bleed=max(edge,smoothstep(24.,32.,h));
            let blushing=mix(vec3f(1.,.618,.244),colour,.23+.77*bleed);
            let centre=blushing*(.87+1.14*beam+.106*cos(p.y*.116));
            let border=abs(max(abs(side),h)-28.26);
            let print=vec3f(.071,.014,.006)+.039*colour+.033*beam*amber;
            rgb=mix(centre,print,ink)*pulp;
            rgb*=.53+.47*smoothstep(.12,.31,border);
        }else{
            let flare=.24*pow(.5+.5*sin(2.21*p.y),3.);
            rgb*=fold*(.89+flare)*(1.-edge*.21);
        }
        return (rgb*silhouette*ribs+.071*rim*amber)*lumin;
    }
    if m==5{return vec3f(8.8,5.42,1.27)*lumin;}
    if m==4{
        let shine=pow(gleam,6.)*1.34+rim*.62+pow(light,12.);
        return (amber*(.336+.52*light+shine)+vec3f(.32,.221,.072)*shine)*lumin;
    }
    if m==7{return (v.tint*(.99+1.39*rim)+pow(gleam,9.)*amber*1.63)*lumin;}
    if m==6||m==8{return (v.tint*(.236+light*.821)+amber*rim*.36)*lumin;}
    return (vec3f(.076,.019,.009)*(1.+light)+amber*(.12*rim+.218*pow(gleam,8.)))*lumin;
}
@fragment fn floatPaper(v:LanternVarying)->@location(0) vec4f{
    return vec4f(lanternPaper(v),1.);
}
@fragment fn floatType(v:LanternVarying)->@location(0) vec4f{
    let c=lanternPaper(v);
    let i=sqrt(c/(vec3f(.5)+c))*(1.16+.37*smoothstep(7.,38.,distance(v.world,u.eye.xyz)));
    let f=hash(floor(v.paper.xy*1.23));
    let tone=dot(i,vec3f(.263,.524,.213));
    let letter=cutMark(.02+.81*tone+.254*f,v.normal.x,f);
    let mark=select(letter,select(43.,42.,f>.5),v.data.w>1.5);
    return vec4f(i*mix(.611,1.12,smoothstep(.12,.741,tone)),mark+128.);
}

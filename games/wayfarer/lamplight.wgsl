// Close-up brass and paper theatre. This view uses the same packed mesh
// format as the landscape, at one millimetre per model unit, and a separate
// View uniform. The camera is fixed relative to the swinging handle.
const halfTurn=1.57079632679;
fn lampTurn(pos:vec3f,angle:f32,tilt:f32)->vec3f{
    let r=rot(pos.xz,angle);
    let v=rot(vec2f(pos.y,r.y),-tilt);
    return vec3f(r.x,v.x,v.y);
}
@vertex fn lampVertex(@builtin(vertex_index) id:u32)->Varying{
    let a=mesh[3*id];let b=mesh[3*id+1];let c=mesh[3*id+2];
    var p=(vec3f(vec3u(a&65535u,a>>16u,b&65535u))-32768.)/128.;
    var n=unpack4x8unorm(c).xyz*2.-1.;
    let tag=c>>24u;
    let m=f32((b>>16u)&255u);
    let f=f32(b>>24u)/127.5;
    let t=u.eye.w;
    let side=f32(tag%10u);
    let local=lampTurn(p,-side*halfTurn,0.);
    var angle=u.eye.x;
    if tag==91u{angle=.151*sin(angle*4.)-.214;}
    if tag==90u{
        let bend=clamp((-p.y-74.)*.0141,0.,1.);
        let drift=sin(t*1.74)*3.541+sin(t*2.64)*sin(t*.73)*2.071;
        p.x+=bend*bend*drift;
        p.z+=bend*2.*sin(t*1.31);
    }
    if tag==43u{
        let center=vec2f(15.85,24.51);
        let blade=rot(local.xy-center,t*.556)+center;
        p=lampTurn(vec3f(blade,local.z),side*halfTurn,0.);
        let direction=lampTurn(n,-side*halfTurn,0.);
        n=lampTurn(vec3f(rot(direction.xy,t*.556),direction.z),side*halfTurn,0.);
    }
    let q=lampTurn(p,angle,u.eye.y);
    let normal=lampTurn(n,angle,u.eye.y);
    let d=646.-q.z;
    let xy=u.right.xy*d+q.xy*u.right.zw*646.;
    // Use unrotated face coordinates for the clipped paper reliefs.
    let here=select(local,p,tag==0u||(tag>=50u&&tag<100u));
    return Varying(vec4f(xy,d-210.,d),here,normal,vec3f(m,f,f32(tag)));
}
const windowHue=array<vec3f,4>(vec3f(.211,.64,1.013),vec3f(.102,.862,.519),
    vec3f(1.,.509,.131),vec3f(1.,.318,.512));
const beadColor=array<vec3f,8>(vec3f(.956,.053,.052),vec3f(1.,.324,.027),vec3f(1.,.742,.069),
    vec3f(.081,.918,.317),vec3f(.022,.849,.908),vec3f(.082,.289,.978),vec3f(.804,.139,.94),vec3f(1.,.194,.443));
fn panelLight(p:vec2f,side:u32)->vec3f{
    let t=u.eye.w;
    let q=p*.017;
    let lift=clamp(.91-.81*q.y,.0,1.);
    let seed=hash(floor(p*.49));
    let speck=select(.0,.65+.34*cos(seed*721.+t*2.26),seed>.977&&fract(p.x*.49)<.54&&fract(p.y*.49)<.42);
    var hue=vec3f(0);
    if side==0u{
        let ridge=q.y-.638+.11*sin(q.x*6.33+t*.62)+.143*cos(4.2*q.x-t*.376);
        let rays=noise(vec2f(p.x*1.37+t*.33,p.y*.047));
        let veil=exp(-32.*abs(ridge))+.87*smoothstep(-.017,.046,ridge)*exp(-max(0.,ridge)*7.87);
        hue=mix(vec3f(.012,.053,.118),vec3f(.046,.221,.428),lift);
        hue+=vec3f(.029,.756,.294)*veil*(.549+.611*rays);
        hue+=vec3f(.14,.397,.761)*exp(-length(p-vec2f(21.4,32.73))*.107);
        hue+=speck*vec3f(.9,.904,1.);
    }else if side==1u{
        let beam=pow(noise(vec2f((p.x+p.y*.376)*.285,t*.071)),2.);
        let shine=exp(-length(p-vec2f(.0,7.8))*.038);
        hue=vec3f(.013,.121,.163)+shine*vec3f(.252,.883,.511)+beam*vec3f(.336,.367,.184);
        hue+=speck*vec3f(1.,.88,.3);
    }else{
        let wave=q.y+.104*sin(q.x*6.81+t*.151)+.076*noise(p*.136-t*.023);
        let pink=mix(vec3f(.178,.032,.274),vec3f(.829,.237,.517),lift);
        hue=select(mix(vec3f(.334,.083,.311),vec3f(1.106,.463,.166),lift),pink,side==3u);
        hue*=.82+.182*fract(wave*5.317)+.194*noise(p*.316);
        hue+=vec3f(.556,.297,.128)*exp(-fract(wave*5.317)*13.3);
        if side==2u{hue+=vec3f(.592,.419,.081)*exp(-length(p-vec2f(9,14))*.129);}
        if side==3u{hue+=speck*vec3f(.986,.761,.511);}
    }
    return hue;
}
fn lampLighting(v:Varying)->vec3f{
    let m=i32(round(v.data.x));
    let tag=u32(round(v.data.z));
    let tone=v.data.y;
    let p=v.pos;
    var n=normalize(v.normal);
    if n.z<0.{n=-n;}
    let side=tag%10u;
    let t=u.eye.w;
    let key=normalize(vec3f(-.654,.769,.366));
    let shade=max(.0,dot(key,n));
    let rim=pow(1.-abs(n.z),2.71);
    let env=reflect(vec3f(0.,0.,-1.),n);
    let highlight=pow(max(0.,dot(env,normalize(vec3f(-.847,.783,.46)))),17.);
    let window=pow(clamp(1.-abs(env.y-.273)*.921,0.,1.),13.)+
               .73*pow(clamp(1.-abs(env.x+.43),0.,1.),20.);
    let gold=m==Brass||m==Copper;
    let lum=dot(n,normalize(vec3f(.478,.258,.935)));
    let polish=.249+.418*shade+.817*window+1.52*highlight+.46*rim;
    if tag>=50u&&tag<82u{
        let gem=(tag-50u)%8u;
        let face=(tag-50u)/8u;
        let earned=(u.flags[face]&(1u<<gem))!=0u;
        let chosen=u32(u.up.x)==face&&u32(u.up.y)==gem;
        let inner=pow(max(.0,dot(n,normalize(vec3f(.314,-.504,.961)))),4.);
        let color=beadColor[gem];
        let fill=select(.16,1.026,earned)+select(0.,.338+.135*sin(3.71*t),chosen);
        let radiant=mix(vec3f(.084,.109,.151),color,select(.616,1.,earned||chosen));
        return radiant*fill*(.626+.962*inner+.315*rim)+vec3f(1.,.94,.798)*(1.752*highlight+.169*window)+.113*rim;
    }
    if tag>=100u||(tag>=30u&&tag<44u){
        if abs(p.x)>p.z+.226||p.y< -42.4||p.y>64.{discard;}
        let score=f32(countOneBits(u.flags[side]))/8.;
        let sky=tag<34u;
        let edge=max(abs(p.x),length(vec2f(p.x,max(0.,p.y-18.))));
        let occlusion=smoothstep(29.,44.3,edge)+.61*(1.-smoothstep(-43.,-31.,p.y));
        let well=clamp(.989-.415*occlusion,.306,1.);
        let flicker=1.+.025*sin(t*3.941+.062*p.x);
        if sky{return panelLight(p.xy,side)*well*(.818+.392*score)*flicker;}
        if m==Light||m==Candle||m==Fleck{
            return vec3f(1.573,.952,.294)*(.81+.223*shade+.32*score)*flicker;
        }
        if gold{
            let hue=select(vec3f(.862,.409,.143),vec3f(1.02,.739,.341),m==Brass);
            return hue*max(polish,.694+.219*score)*tone;
        }
        let outward=smoothstep(34.,46.,p.z);
        let relief=mix(vec3f(1.032,.878,.774),vec3f(.859,.904,.956),outward);
        var base=palette[m]*tone;
        let bleed=windowHue[side]*.124*(1.-outward);
        if side==0u {
            if m==Snow{base=vec3f(.862,.914,1.014)*tone;}
            if m==Cliff||m==Cobalt||m==Track||m==Midnight {
                let r=noise(p.xy*vec2f(.421,.187)+.071*sin(p.yx));
                base*=.48+.491*r;
                if m==Track&&p.y< -10.{base*=1.24;}
            }
        }
        if side==1u{
            if m==SeaGlass||m==Glaze{
                let flow=sin(p.y*1.11+t*5.1+p.x*2.46);
                return mix(vec3f(.071,.598,.764),vec3f(.728,1.259,1.34),.38+.26*flow+select(.0,.379,m==Glaze));
            }
            if m==Poppy {base=vec3f(1.074,.147,.361)*tone;}
            if m==Grove||m==Needle{base*=.538+.311*noise(p.xy*.59);}
        }
        if side==2u{
            if m==Steps{base=vec3f(.904,.464,.229)*tone;}
            if m==Clay||m==Amber||m==Bark||m==Steps{
                let grain=hash(floor(p.xy*vec2f(.346,.73)));
                base*=.57+.34*grain;
            }
        }
        if side==3u&&m==CanvasSail{base*=.776+.19*shade;}
        let grain=.961+.103*hash(floor(p.xy*3.6));
        let lamp=.749+.132*score+.194*shade+.29*max(0.,lum)+.218*rim;
        return (base*lamp*relief+bleed)*grain*well;
    }
    if tag==90u&&!gold{
        return vec3f(.848,.088,.116)*tone*(.571+.31*shade+.22*window+.433*rim);
    }
    let patina=noise((p.xy+p.z*vec2f(1.025,.931))*.556);
    if gold{
        let hue=select(vec3f(.56,.256,.081),vec3f(1.059,.674,.236),m==Brass);
        let reflected=vec3f(1.,.897,.673)*max(.0,polish-.827);
        let lower=.812+.247*smoothstep(-60.,80.,p.y);
        return tone*lower*(hue*polish*(.931+.179*patina)+.523*reflected);
    }
    let enamelColor=select(vec3f(.046,.128,.146),vec3f(.071,.078,.109),m==Soot);
    let grit=.71+.516*patina;
    return tone*enamelColor*grit*(.589+.93*shade+rim+.751*window)+vec3f(.178,.186,.211)*(.411*window+.781*highlight);
}
@fragment fn enamel(v:Varying)->@location(0) vec4f{
    return vec4f(lampLighting(v),1.);
}
@fragment fn lampLetters(v:Varying)->@location(0) vec4f{
    let ink=lampLighting(v);
    let k=hash(floor(v.pos.xy*1.126));
    let tone=dot(ink,vec3f(.263,.524,.213));
    let rune=cutMark(.084+.625*tone+.314*k,v.normal.x,k);
    return vec4f(ink*1.096,rune+select(.0,128.,tone>.875));
}
@fragment fn lampCanvas(@builtin(position) p:vec4f)->@location(0) vec4f{
    let uv=p.xy/u.optics.xy;
    let css=uv*u.display.xy;
    let center=(u.ahead.xy+u.ahead.zw)*.5;
    let span=(css-center)/u.eye.z;
    let zone=u32(u.up.x);
    let hue=windowHue[zone];
    let scatter=exp(-length(span*vec2f(1.,.768))*.012);
    let wick=.157*scatter*scatter;
    let background=vec3f(.021,.048,.077)+hue*wick+vec3f(.011,.043,.066)*exp(-length(uv-.49)*1.456);
    if any(css<u.ahead.xy)||any(css>u.ahead.zw){return vec4f(background,1.);}
    let motes=span*.068+vec2f(.113*sin(u.eye.w*.37),u.eye.w*.076);
    let j=hash(floor(motes));
    let spot=fract(motes)-.261-.478*vec2f(j,fract(j*12.71));
    let dustGlow=vec3f(.997,.711,.354)*exp(-dot(spot,spot)*196.)*smoothstep(.626,.964,j)*
        (.42+.359*sin(j*395.+u.eye.w))*(1.-smoothstep(68.,152.,length(span)));
    var pixel=vec3f(0.);
    if u.optics.z>.0{
        let here=textureSampleLevel(sceneTex,smoothClamp,uv,0.);
        var glow=vec3f(0.);
        for(var i=0;i<16;i++){
            let a=f32(i)*2.39996;
            let radius=.712+f32(i)*.472;
            let offset=(radius*u.eye.z)*vec2f(cos(a),sin(a))/u.display.xy;
            let c=textureSampleLevel(sceneTex,smoothClamp,uv+offset,0.).rgb;
            glow+=max(vec3f(0.),c-.733)*(.087/(.28+radius));
        }
        let soft=here.rgb/(1.+max(here.rgb-.76,vec3f(.0))*.834);
        pixel=(background+dustGlow)*(1.-here.a)+soft+.831*glow;
    }
    if u.optics.z<1.{
        let cell=(css-center)*u.optics.xy/u.display.xy/u.grid.zw+u.grid.xy*.5;
        var ink=vec3f(.0);
        if all(cell>=vec2f(0))&&all(cell<u.grid.xy){
            let resolved=textureLoad(textCells,vec2i(cell),0);
            ink=glyphColor(cell,resolved)-vec3f(.007,.011,.023);
        }
        pixel=mix(background+ink,pixel,u.optics.z);
    }
    return vec4f(pixel,1.);
}

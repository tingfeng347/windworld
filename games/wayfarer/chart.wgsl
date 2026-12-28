// The bird and all four islands are lit in the same orbital frame. Each
// scene has a local origin even when the chart is turned upside down.
fn flyFoldedBird(p0:vec3f,tag:u32,t:f32)->vec3f{
    var p=p0;
    if tag>248u{
        let side=select(-1.,1.,tag==249u);
        let flap=rot(vec2f(p.y,p.z*side-.87),.596*sin(3.82*t));
        p.y=flap.x;p.z=side*(flap.y+.87);
    }
    let a=t*.179-.654;
    let path=vec3f(51.*sin(a),5.5+3.2*cos(a*2.),23.*sin(2.*a));
    let direction=atan2(-46.*cos(2.*a),51.*cos(a));
    let wings=rot(p.xz,direction);
    return path+vec3f(wings.x,p.y,wings.y)*1.751;
}
@vertex fn chartVertex(@builtin(vertex_index) id:u32)->Varying{
    let a=mesh[3*id];let b=mesh[3*id+1];let c=mesh[3*id+2];
    var p=(vec3f(vec3u(a&65535u,a>>16u,b&65535u))-32768.)/128.;
    var n=unpack4x8unorm(c).xyz*2.-1.;
    let tag=c>>24u;
    let island=tag%4u;
    let kind=tag/4u;
    let m=f32((b>>16u)&255u);
    let t=u.eye.w;
    var gain=f32(b>>24u)/127.5;
    if tag<240u{
        if kind>=36u&&kind<=38u{
            let hub=u.landmarks[kind-32u];
            let phi=t*hub.w;
            let blade=rot(p.xy-hub.xy,phi);
            p=vec3f(hub.xy+blade,p.z);
            n=vec3f(rot(n.xy,phi),n.z);
        }
        if kind==35u{p.y+=1.16*sin(t*.71+p.x*.015);}
        if kind==34u{p.x+=sin(p.y*.47+t*2.1+p.x*.41)*.091;}
        if kind==32u{gain*=1.06+.104*cos(dot(p,vec3f(.24,.32,.12))-t*1.48);}
        if kind>0u&&kind<=30u{
            let k=kind-1u;
            let picked=u.ahead.x==f32(island)&&u.ahead.y==f32(k);
            let lit=(u.flags[island]&(1u<<k))!=0u;
            gain*=select(select(.821,1.779,lit),2.24,picked);
            if picked&&i32(m)==Beacon{p.y+=1.15+.81*sin(3.1*t);}
        }
        let shift=u.landmarks[island];
        p+=shift.xyz;
        let away=select(0.,smoothstep(.24,1.,u.up.w),f32(island)!=u.ahead.x);
        if away>.995{p+=vec3f(0.,3361.,0.);}
        gain*=shift.w;
    }else{
        if tag>=248u{p=flyFoldedBird(p,tag,t);}
        if tag==244u{
            let spin=.348*sin(.69*t);
            p=vec3f(rot(p.xy,spin),p.z);
            n=vec3f(rot(n.xy,spin),n.z);
        }
        if tag==240u{
            p=vec3f(rot(p.xy,t*.286),p.z);
            n=vec3f(rot(n.xy,t*.286),n.z);
        }
        gain*=1.-.611*u.up.w;
        if u.up.w>.966{p.y+=3361.;}
    }
    let q=lampTurn(p-u.up.xyz,u.eye.x,u.eye.y);
    let normal=lampTurn(n,u.eye.x,u.eye.y);
    let d=1840.-q.z;
    let pos=u.right.xy*d+q.xy*u.right.zw*1840.;
    return Varying(vec4f(pos,d-1024.,d),p,normal,vec3f(m,gain,f32(tag)));
}
// Pack the four directional maps into quadrants of the existing world
// depth texture. Rebuild the world shadow on return. Spinning the model is
// camera motion only, so a single light pass lasts until the chart closes.
fn chartLightCoord(p:vec3f,slot:u32)->vec3f{
    let shift=vec2f(select(-.5,.5,slot%2u==1u),select(-.5,.5,slot>1u));
    return vec3f((p.xz-p.y*vec2f(-.561,.423))*(1./298.)+shift,(114.-p.y)/221.);
}
@vertex fn chartShadow(@builtin(vertex_index) id:u32)->@builtin(position) vec4f{
    let a=mesh[3*id];let b=mesh[3*id+1];let c=mesh[3*id+2];
    let tag=c>>24u;
    let p=(vec3f(vec3u(a&65535u,a>>16u,b&65535u))-32768.)/128.;
    if tag>=136u{return vec4f(0.,0.,-1.,1.);}
    return vec4f(chartLightCoord(p,tag%4u),1.);
}
fn chartSun(p:vec3f,slot:u32)->f32{
    let q=chartLightCoord(p,slot);
    let uv=q.xy*vec2f(.5,-.5)+.5;
    let tap=vec2f(.000423,.000133);
    let arm=vec2f(tap.y,-tap.x);
    let z=q.z-.00208;
    return .25*(textureSampleCompareLevel(lightDepth,shadowFilter,uv-tap,z)+
      textureSampleCompareLevel(lightDepth,shadowFilter,uv+tap,z)+
      textureSampleCompareLevel(lightDepth,shadowFilter,uv-arm,z)+
      textureSampleCompareLevel(lightDepth,shadowFilter,uv+arm,z));
}
fn chartPaint(v:Varying)->vec3f{
    let tag=u32(round(v.data.z));
    let slot=tag%4u;
    let role=tag/4u;
    let n=normalize(v.normal+vec3f(.0001));
    let index=i32(round(v.data.x));
    let base=palette[index];
    let strength=v.data.y;
    let t=u.eye.w;
    let normal=select(n,-n,n.z<-.642);
    let lit=clamp(dot(normal,vec3f(-.474,.734,.476)),0.,1.);
    let side=pow(1.-abs(normal.z),3.);
    let sky=.52+.28*normal.y;
    let hue=array<vec3f,4>(vec3f(.216,.405,.874),vec3f(.18,.639,.513),
        vec3f(.909,.421,.252),vec3f(.736,.467,.982))[slot];
    let key=vec3f(1.06,.972,.875)*lit*.817;
    let groundTint=hue*.24+vec3f(.279,.289,.331);
    let local=v.pos-u.landmarks[slot].xyz;
    let height=local.y;
    let visibility=select(chartSun(local,slot),1.,tag>=240u);
    let bottom=smoothstep(-27.,6.,height);
    let top=mix(.351,1.,bottom);
    let imageGrain=hash(floor(v.pos.xz*1.81)+floor(v.pos.y*2.17));
    var grain=mix(.952,1.048,imageGrain);
    let vein=noise(local.xz*vec2f(.74,.52)+local.y*.197);
    let stratum=.65+.289*vein+.135*fract(1.139*local.y+vein);
    if index==Cliff||index==Clay||index==Reef||index==Indigo{
        grain*=.992*stratum+.22*smoothstep(.65,.92,stratum);
    }
    var albedo=base;
    if index==Pine||index==Myrtle||index==Grove{
        albedo=mix(base,vec3f(.189,.437,.404),.197);
        let foliage=noise(local.xy*vec2f(2.11,2.51)+local.z*.837);
        albedo*=.676+.54*vein+.186*foliage;
        albedo+=vec3f(.235,.198,.067)*smoothstep(.62,.93,.5*foliage+.5*vein);
    }
    if index==Lagoon||index==Permafrost{
        let wave=sin(local.x*.4+t+sin(local.z*.9))*.5+.5;
        let ripple=noise(local.xz*vec2f(.23,.68)+vec2f(t*.11,.03*t));
        albedo=base*(.69+.33*wave+.34*ripple)+vec3f(.163,.365,.36)*smoothstep(.51,.89,ripple);
    }
    if index==Sand||index==Snow||index==Grass{
        let lines=noise(local.xz*.23);
        albedo*=.871+.148*lines+.067*vein;
    }
    var paint=albedo*(groundTint*sky+key+vec3f(.154,.19,.292))+
        (vec3f(.126,.185,.214)+hue*.106)*side;
    paint*=top*grain;
    paint+=hue*(.061+.082*sky)*(1.-bottom);
    if index==Brass||index==GoldLeaf||index==Copper{
        let streak=pow(max(0.,dot(normal,normalize(vec3f(-.28,.43,1.)))),14.);
        paint=paint*1.14+base*.318+vec3f(1.36,.89,.579)*streak;
    }
    if index==Crystal||index==BlueIce||index==Glacial||index==Pool||index==Oasis{
        paint=albedo*(.986+.326*lit)+vec3f(.241,.314,.35)*side;
    }
    if role==34u{
        let river=.54+.46*sin(v.pos.y*1.28+v.pos.x*.61+t*6.35);
        paint=base*(.641+river*.63)*smoothstep(-31.,4.,height)+vec3f(.089,.147,.183);
    }
    paint*=mix(vec3f(.566,.658,.823),vec3f(1.),visibility);
    if role==32u{paint=base*vec3f(1.49,1.256,.995);}
    if index==Beacon||index==Light||index==Sunlight||index==ArcGem||index==Spore{
        paint=base*vec3f(1.992,1.519,1.124)*(.91+.146*cos(v.pos.z+t*1.21));
    }
    if tag>=240u{
        paint+=base*.594;
        if tag>=248u{paint=base*(1.08+lit*1.22)*vec3f(1.33,.975,.822);}
    }
    return max(paint*strength,vec3f(0.));
}
@fragment fn chartSurface(v:Varying)->@location(0) vec4f{
    return vec4f(chartPaint(v),1.);
}
@fragment fn chartGlyphs(v:Varying)->@location(0) vec4f{
    let rgb=chartPaint(v);
    let k=hash(floor(v.pos.xz*1.78)+floor(v.pos.y));
    let tone=dot(rgb,vec3f(.225,.609,.166));
    let tag=i32(v.data.z+.5);
    var rune=cutMark(tone*.751+k*.226,v.normal.x,k);
    if tag/4==32{rune=select(61.,126.,v.normal.x<0.);}
    if tone>1.18{rune=select(42.,43.,k<.5);}
    return vec4f(rgb*1.09,rune+select(.0,128.,tone>.877));
}
fn chartSky(uv:vec2f)->vec3f{
    let t=u.eye.w;
    let aspect=u.display.x/u.display.y;
    let p=(uv-.5)*vec2f(aspect,1.);
    let cloud=p*2.22+vec2f(u.eye.x*.22+.016*t,u.eye.y*.2);
    let field=clamp(.616*noise(cloud)+.278*noise(cloud*2.116)+.121*noise(cloud*5.6),.01,1.);
    var bg=vec3f(.022,.043,.092)+vec3f(.058,.123,.201)*field*field;
    let plume=exp(-pow(abs(p.y-.28*p.x+.243*field-.061)*4.74,2.));
    bg+=vec3f(.051,.046,.135)*plume*field;
    let stars=p*min(58.,.079*u.display.y)+vec2f(u.eye.x*4.3,u.eye.y*3.44);
    let cell=floor(stars);
    let id=hash(cell);
    let delta=fract(stars)-.25-vec2f(fract(id*31.),fract(id*109.))*.5;
    let sparkle=exp(-dot(delta,delta)*216.)*smoothstep(.582,1.,id);
    let warm=mix(vec3f(.413,.635,.955),vec3f(1.,.839,.561),fract(id*78.19));
    bg+=warm*sparkle*(.517+.358*sin(t*1.16+id*132.));
    // Engraved meridians are fine enough to disappear behind the mountains.
    let grid=p*vec2f(.694,1.);
    let radial=length(grid);
    let line=min(abs(radial-.429),min(abs(radial-.448),abs(radial-.304)));
    let tick=cos(atan2(p.y,p.x)*120.+u.eye.x);
    let orbit=exp(-line*1171.)*(.517+.29*tick);
    bg+=vec3f(.362,.212,.096)*orbit;
    return bg*(1.-smoothstep(.33,1.33,length(p))*.51);
}
@fragment fn chartFrame(@builtin(position) px:vec4f)->@location(0) vec4f{
    let uv=px.xy/u.optics.xy;
    let bg=chartSky(uv);
    var color=bg;
    if u.optics.z>.0{
        let raw=textureSampleLevel(sceneTex,smoothClamp,uv,0.);
        let sz=vec2f(textureDimensions(eyeDepth));
        let at=vec2i(uv*sz);
        let z=textureLoad(eyeDepth,at,0);
        var ao=0.;
        let pix=clamp(u.eye.z,.97,3.9);
        for(var i=0;i<8;i++){
            let angle=f32(i)*2.399962;
            let sampleStep=vec2f(cos(angle),sin(angle))*(.651+.55*f32(i))*pix;
            let tapUV=uv+sampleStep/u.display.xy;
            let hit=textureLoad(eyeDepth,clamp(vec2i(tapUV*sz),vec2i(0),vec2i(sz)-1),0);
            let diff=(z-hit)*2960.;
            ao+=smoothstep(.37,4.3,diff)*(1.-smoothstep(11.,53.,diff));
        }
        let mist=1.-smoothstep(.336,.545,z);
        let deep=mix(vec3f(.094,.136,.231),raw.rgb*(1.074-.048*ao),.8+.2*mist);
        let surface=deep/(vec3f(.907)+.214*deep);
        let glow=textureSampleLevel(brightNear,smoothClamp,uv,0.).rgb*.147+
                 textureSampleLevel(brightFar,smoothClamp,uv,0.).rgb*.276;
        color=mix(bg,surface,raw.a)+glow;
    }
    if u.optics.z<1.{
        let g=px.xy/u.grid.zw;
        let resolved=textureLoad(textCells,vec2i(g),0);
        let ink=glyphColor(g,resolved);
        color=mix(ink+bg*.32,color,u.optics.z);
    }
    return vec4f(color,1.);
}

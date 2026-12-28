@group(0) @binding(13) var brightNear:texture_2d<f32>;
@group(0) @binding(14) var brightFar:texture_2d<f32>;
@group(0) @binding(18) var textCells:texture_2d<f32>;
@vertex fn firefly(@builtin(vertex_index) i:u32)->Varying{
    let a=dust[i/6u];
    let m=i32(a.w);
    let xy=array<vec2f,6>(vec2f(-1,-1),vec2f(1,-1),vec2f(-1,1),vec2f(-1,1),vec2f(1,-1),vec2f(1,1))[i%6u];
    var q=project(a.xyz);
    let lamp=m==Glow||m==Light;
    var size=mix(select(.0033,.0104,lamp)*clamp(11./max(q.w,1.),.4,2.34),.0053,u.scene.y);
    if m==Pearl{size=.046*clamp(3./max(1.,q.w),.33,1.226);}
    if m==Cloud{size=.163*clamp(8./max(1.,q.w),.27,1.82);}
    if m==Sunlight||m==Fleck||m==Spore||m==Bloom||m==Ice{size*=2.19;}
    if m==Foam{size=.052*clamp(14./max(1.,q.w),.19,2.24);}
    if m==Guide{size=mix(.0144*clamp(9./max(q.w,1.),.35,1.13),.0091,u.scene.y);}
    q+=vec4f(xy*vec2f(u.optics.y/u.optics.x,1.)*size*q.w,0,0);
    return Varying(q,a.xyz,vec3f(xy,0),vec3f(a.w,0,0));
}
@fragment fn spark(v:Varying)->@location(0) vec4f{
    let m=i32(v.data.x);
    let lum=fract(v.data.x);
    let fall=dot(v.normal.xy,v.normal.xy);
    if m==Pearl{return vec4f(vec3f(.222,.209,.184)*lum*exp(-5.16*fall)*.41,0);}
    if m==Cloud{return vec4f(vec3f(.092,.149,.21)*lum*exp(-4.75*fall)*.42,0);}
    if m==Foam{return vec4f(vec3f(.22,.58,.61)*lum*exp(-4.63*fall)*.396,0.);}
    if m==Guide{
        let edge=dot(abs(v.normal.xy),vec2f(1.19,.91));
        if edge>1. {discard;}
        let tint=mix(vec3f(.014,1.4,1.02)*lum,vec3f(.018,.134,.111),smoothstep(.49,.82,edge));
        return vec4f(tint+vec3f(.89,1.9,1.7)*exp(-9.*fall),1.);
    }
    let lamp=m==Glow||m==Light;
    let width=mix(select(3.9,13.,lamp),3.24,u.scene.y);
    let amount=exp(-width*fall)+select(0.,.119,lamp)*exp(-3.1*fall);
    let color=select(vec3f(1.,.539,.185),vec3f(.18,.94,.86),m==Glow);
    let power=select(.94,3.17,lamp);
    return vec4f(select(palette[m],color,lamp)*lum*amount*power,0);
}
fn filtered(st:vec2f)->vec3f{
    return textureSampleLevel(sceneTex,smoothClamp,st,0.).rgb;
}
fn gather4(p:vec2f,delta:vec2f)->vec3f{
    return .25*(filtered(p+delta)+filtered(p-delta)
        +filtered(p+vec2f(delta.x,-delta.y))+filtered(p+vec2f(-delta.x,delta.y)));
}
@fragment fn luminous(@builtin(position) px:vec4f)->@location(0) vec4f{
    let texel=1./vec2f(textureDimensions(sceneTex));
    let st=px.xy*4.*texel;
    let c=gather4(st,texel);
    let b=max(c.r,max(c.g,c.b));
    return vec4f(c*(.046+.94*smoothstep(.421,1.84,b)),1);
}
@fragment fn broaden(@builtin(position) px:vec4f)->@location(0) vec4f{
    let texel=1./vec2f(textureDimensions(sceneTex));
    let st=px.xy*2.*texel;
    let far=gather4(st,texel*1.94);
    let mid=gather4(st,texel*.87);
    return vec4f(.23*filtered(st)+.44*mid+.33*far,1);
}
fn depthAt(p:vec2i)->f32{
    let z=textureLoad(eyeDepth,clamp(p,vec2i(0),vec2i(u.optics.xy)-1),0);
    return .1/max(.00002,1.-z);
}
// Opposed sample pairs cancel slopes on flat surfaces and reject edges that
// are too far from the center in world space.
fn obscurance(st:vec2f)->f32{
    let center=vec2i(st*u.optics.xy);
    let z=depthAt(center);
    if z>143. || u.optics.w<.5{return 1.;}
    let spread=clamp(.203*u.optics.y/max(2.,z),2.1,30.);
    var sum=0.;
    let range=max(.37,z*.028);
    for(var i=0;i<6;i++){
        let a=f32(i)*2.39;
        let radius=vec2i(round(vec2f(cos(a),sin(a))*spread*(.19+.14*f32(i))));
        let pair=vec2f(z-depthAt(center+radius),z-depthAt(center-radius));
        let weight=1.-smoothstep(vec2f(range*.47),vec2f(range*1.42),abs(pair));
        let obscured=clamp((pair-.006)/range*5.7,vec2f(-1),vec2f(1))*weight;
        sum+=max(0.,obscured.x+obscured.y);
    }
    return 1.-.058*sum*(1.-smoothstep(64.,143.,z));
}
fn luma(c:vec3f)->f32{return dot(c,vec3f(.213,.715,.072));}
fn soften(st:vec2f)->vec3f{
    let h=1./u.optics.xy;
    let origin=filtered(st);
    let tl=filtered(st-h*.73);
    let br=filtered(st+h*.73);
    let tr=filtered(st+h*vec2f(.73,-.73));
    let bl=filtered(st+h*vec2f(-.73,.73));
    let v=vec4f(luma(tl),luma(tr),luma(bl),luma(br));
    let lo=min(min(v.x,v.y),min(v.z,v.w));
    let hi=max(max(v.x,v.y),max(v.z,v.w));
    // Limit local detail recovery to quiet texture. Bright silhouettes and
    // narrow wires use a smooth transition to filtering along the edge.
    let average=(tl+br+tr+bl)*.25;
    let contrast=(hi-lo)/(.052+.119*hi);
    let detail=clamp(origin-average,-.23*origin,.23*origin);
    let sharp=origin+detail*.41;
    if contrast<.415{return sharp;}
    let tangent=vec2f(v.z+v.w-v.x-v.y,v.x+v.z-v.y-v.w);
    let dir=clamp(tangent/(min(abs(tangent.x),abs(tangent.y))+.036+.067*hi),vec2f(-4),vec2f(4))*h;
    let along=(filtered(st-dir*.29)+filtered(st+dir*.29))*.5;
    let soft=mix(along,average,.14);
    let weight=.651*smoothstep(.415,1.44,contrast);
    return mix(mix(sharp,origin,smoothstep(.53,1.43,contrast)),soft,weight);
}
fn grade(color:vec3f)->vec3f{
    let x=max(color,vec3f(0));
    let filmic=x*(2.39*x+.118)/(x*(2.02*x+.974)+.166);
    let luminance=vec3f(luma(filmic));
    return pow(clamp(mix(luminance,filmic,1.06),vec3f(0),vec3f(1)),vec3f(.463));
}
// Resolve the focal plane on the depth buffer of this frame, including
// skinned figures, moving vehicles and the recorded wildlife. Reject a
// foreground tap when gathering a blurred background around a silhouette.
@group(0) @binding(25) var measuredSpot:texture_2d<f32>;
@fragment fn rangeFinder()->@location(0) vec4f{
    let uv=u.spot.xy;
    let d=min(depthAt(vec2i(uv*u.optics.xy)),512.);
    let ray=worldRay(uv);
    return vec4f(u.eye.xyz+ray*(d/max(.001,dot(ray,u.ahead.xyz))),1);
}
fn apertureSample(st:vec2f,origin:vec3f)->vec3f{
    let pixel=vec2i(st*u.optics.xy);
    let worldPoint=textureLoad(measuredSpot,vec2i(0),0).xyz;
    let focus=max(.12,dot(worldPoint-u.eye.xyz,u.ahead.xyz));
    let z=depthAt(pixel);
    let amount=u.shot.w;
    let coc=clamp(abs(1.-focus/z),0.,1.);
    let radius=coc*amount*u.optics.y*.019;
    if radius<.48{return origin;}
    let inv=1./u.optics.xy;
    let limit=clamp(i32(9.+radius*1.5),11,34);
    var color=origin;
    var norm=1.;
    for(var i=0;i<limit;i++){
        let a=(f32(i)+1.)*2.39996323;
        let offset=vec2f(cos(a),sin(a))*radius*sqrt((f32(i)+.23)/f32(limit));
        let dz=depthAt(pixel+vec2i(round(offset)));
        let front=smoothstep(.2,.9,z/max(.1,focus)-1.);
        let coverage=1.-front*(1.-smoothstep(.58,.84,dz/z));
        let c=filtered(st+offset*inv);
        let weight=(1.+smoothstep(.84,2.1,luma(c))*.76)*coverage;
        color+=c*weight;
        norm+=weight;
    }
    return mix(origin,color/norm,smoothstep(.48,2.36,radius));
}
// Bloom and mist already come from low-frequency images. Combine them
// once for the scene instead of repeating the depth scan and light taps
// at the much larger physical size of the final canvas. Match the actual
// depth texel center to avoid half-pixel drift against thin railings.
@group(0) @binding(30) var veil:texture_2d<f32>;
@fragment fn opticsLayer(@builtin(position) px:vec4f)->@location(0) vec4f{
    let st=(px.xy*2.+.5)/u.optics.xy;
    let small=textureSampleLevel(brightNear,smoothClamp,st,0.).rgb;
    let large=textureSampleLevel(brightFar,smoothClamp,st,0.).rgb;
    let scale=1./vec2f(textureDimensions(brightFar));
    let aura=textureSampleLevel(brightFar,smoothClamp,st+scale*vec2f(1.4,.97),0.).rgb
            +textureSampleLevel(brightFar,smoothClamp,st-scale*vec2f(1.4,.97),0.).rgb
            +textureSampleLevel(brightFar,smoothClamp,st+scale*vec2f(-1.4,.97),0.).rgb
            +textureSampleLevel(brightFar,smoothClamp,st-scale*vec2f(-1.4,.97),0.).rgb;
    let zstep=1.31/vec2f(textureDimensions(mistTex));
    let volumeData=textureSampleLevel(mistTex,smoothClamp,st,0.);
    let fog=volumeData.rgb*.277
           +(textureSampleLevel(mistTex,smoothClamp,st+zstep,0.).rgb
            +textureSampleLevel(mistTex,smoothClamp,st-zstep,0.).rgb
            +textureSampleLevel(mistTex,smoothClamp,st+zstep*vec2f(-1,1),0.).rgb
            +textureSampleLevel(mistTex,smoothClamp,st+zstep*vec2f(1,-1),0.).rgb)*.137;
    let sea=volumeData.rgb;
    let light=small*.076+large*.159+aura*.026+select(fog,sea,u.scene.x>2.5);
    return vec4f(light,obscurance(st)*(1.-volumeData.a));
}
fn finishColor(st:vec2f,core:vec3f,px:vec2f)->vec3f{
    let layer=textureSampleLevel(veil,smoothClamp,st-.5/u.optics.xy,0.);
    let vignette=1.-.72*dot(st-.5,st-.5);
    let exposure=array<f32,4>(.915,1.015,1.016,.868);
    let tone=grade((core*layer.a+layer.rgb)*vignette*exposure[i32(u.scene.x)]*exp2(u.shot.z));
    return tone+(hash(px)-.5)*.009;
}
// Four interleaved sample grids, displaced by a quarter scene texel on
// each axis. Integrate the area covered by an output pixel on those grids.
// The second tap on each axis is supplied by the hardware linear filter.
@group(0) @binding(31) var previousPrint:texture_2d<f32>;
@fragment fn develop(@builtin(position) px:vec4f)->@location(0) vec4f{
    let st=px.xy/u.display.xy+u.spot.zw;
    let lattice=st*u.optics.xy;
    let delta=fract(lattice)-.5;
    let span=clamp(.5*u.optics.xy/u.display.xy+.046,vec2f(.29),vec2f(.5));
    let center=clamp(span+.25-abs(delta),vec2f(0),vec2f(.5));
    let other=max(vec2f(0),span+abs(delta)-.75);
    let total=center+other;
    let weight=total/(2.*span);
    let tap=(floor(lattice)+.5+sign(delta)*other/total)/u.optics.xy;
    var core=filtered(tap);
    if u.shot.w>.002{core=apertureSample(st,core);}
    let color=clamp(finishColor(st,core,px.xy),vec3f(0),vec3f(1));
    // The two transient targets store sqrt(accumulated light). This gives
    // shadows enough precision without four full-size HDR attachments.
    var sum=vec3f(0);
    if u.ahead.w>1.{sum=textureLoad(previousPrint,vec2i(px.xy),0).rgb;}
    return vec4f(sqrt(sum*sum+color*color*weight.x*weight.y),1);
}
@fragment fn showPrint(@builtin(position) px:vec4f)->@location(0) vec4f{
    return textureLoad(sceneTex,vec2i(px.xy),0);
}
fn present(px:vec2f)->vec3f{
    let st=px/u.display.xy;
    var core=soften(st);
    if u.shot.w>.002{core=apertureSample(st,core);}
    return finishColor(st,core,px);
}
@fragment fn film(@builtin(position) px:vec4f)->@location(0) vec4f{
    return vec4f(present(px.xy),1);
}
@fragment fn between(@builtin(position) px:vec4f)->@location(0) vec4f{
    let cell=px.xy/u.grid.zw;
    let resolved=textureLoad(textCells,vec2i(cell),0);
    let ink=glyphColor(cell,resolved);
    let f=smoothstep(.03,.95,u.optics.z);
    return vec4f(mix(ink,present(px.xy),f),1);
}

// Analytic cross section of the rotating beam near the closest point on
// each view ray. Truncate the integration at the nearest opaque surface.
fn searchlight(rd:vec3f,far:f32,r:i32)->vec3f{
    let mountain=r==0;
    let id=select(2,15,mountain);
    let point=u.landmarks[id];
    if point.w<=0.{return vec3f(0);}
    let lamp=point.xyz+select(vec3f(-6.1,16.5,1.5),vec3f(-4,13,-3),mountain);
    let a=point.w*.328+.78;
    let axis=normalize(vec3f(cos(a),-.126,sin(a)));
    let delta=u.eye.xyz-lamp;
    let parallel=dot(rd,axis);
    let perp=max(.0001,1.-parallel*parallel);
    let distance=dot(delta,axis);
    let closest=(distance*parallel-dot(rd,delta))/perp;
    let along=clamp(distance+closest*parallel,1.7,74.);
    let t=clamp(along*parallel-dot(rd,delta),0.,far);
    let away=delta+rd*t-axis*along;
    let spread=.27+along*.066;
    let falloff=dot(away,away)/(spread*spread);
    let ray=exp(-falloff*1.85)*(1.-smoothstep(18.,74.,along));
    let view=.82+.36*min(3.,inverseSqrt(perp));
    let color=select(vec3f(1.16,.492,.162),vec3f(.869,.51,.147),mountain);
    return ray*view*color*.69*smoothstep(0.,1.3,point.w)*(1.-smoothstep(.03,.45,u.scene.y));
}

// Integrate single-scattering along a shortened view ray. The same world-space
// depth atlas casts the sunlight on the path and through gaps in the canopy.
@group(0) @binding(24) var mistTex:texture_2d<f32>;
@fragment fn volume(@builtin(position) px:vec4f)->@location(0) vec4f{
    let r=i32(u.scene.x);
    let st=px.xy*4./u.optics.xy;
    let z=depthAt(vec2i(st*u.optics.xy));
    if u.scene.y>.51||z<2.9{return vec4f(0);}
    let dir=worldRay(st);
    let zFar=z/max(.43,dot(dir,u.ahead.xyz));
    var shaft=vec3f(0.);
    if u.hall.x>.5 && r!=3{
        if u.optics.w<.5{return vec4f(0);}
        return vec4f(lightWell(dir,zFar,r,hash(floor(px.xy))),0);
    }
    if u.hall.x<.5&&u.slice.w<.5&&(r==0||r==3){shaft=searchlight(dir,zFar,r);}
    if u.optics.w<.5{return vec4f(shaft,0);}
    if r==3 {
        let clouds=bank(dir,zFar,hash(floor(px.xy)));
        return vec4f(clouds.rgb*clouds.a+shaft,clouds.a);
    }
    let trace=min(z/max(.53,dot(dir,u.ahead.xyz)),select(61.,48.,r==1));
    let phase=hash(floor(px.xy));
    let rate=select(13,19,u.optics.w>1.);
    var scatter=vec3f(0);
    let step=trace/f32(rate);
    let color=array<vec3f,4>(vec3f(.041,.092,.19),vec3f(.248,.47,.246),
                             vec3f(.214,.109,.065),vec3f(.259,.112,.098));
    let more=array<vec3f,4>(vec3f(.241,.175,.148),vec3f(.734,.851,.314),
                             vec3f(.056,.106,.219),vec3f(.221,.374,.765));
    let beam=mix(color[r],select(more[r],vec3f(.494,.339,.127),u.slice.w>.5&&r==2),lightPhase());
    for(var i=0;i<rate;i++){
        let t=(f32(i)+.29+.36*phase)*step;
        let p=u.eye.xyz+dir*t;
        let clipPos=lightClip(p);
        let uv=clipPos.xy*vec2f(.5,-.5)+.5;
        let visibility=textureSampleCompareLevel(lightDepth,shadowFilter,uv,clipPos.z-.001);
        let curl=sampleTile((p.xz-p.y*vec2f(.69,.48))*.052+u.eye.w*.00071).x;
        var amount=.21+smoothstep(.414,.685,curl)*.83;
        if r==1{
            amount=.084+smoothstep(.539,.742,curl)*.986;
            let delta=(p-vec3f(0,1.64,-9.1))/vec3f(7.3,4.36,6.2);
            if u.slice.w<.5{scatter+=vec3f(.104,.171,.177)*exp(-dot(delta,delta))*.052*step;}
        }
        scatter+=beam*visibility*amount*exp(-.034*t)*step*.0068;
    }
    return vec4f(shaft+scatter*(1.-smoothstep(.0,.51,u.scene.y)),0.);
}


// A wind-sheared layer below the islands. March only inside the altitude slab
// and terminate before the first opaque surface, including the ship's hull.
fn cloudSample(p:vec3f)->f32{
    let t=u.eye.w;
    let w=p.xz+vec2f(.53*t,.157*t);
    let body=sampleTile(w*.00239+p.y*.00141).x;
    let swell=sampleTile(w*.00687+p.xy*.00493).x;
    let rip=sampleTile(w*.0264+p.y*.0082).x;
    let height=-36.+body*27.+swell*7.+3.41*(rip-.5);
    return smoothstep(-1.91,3.77,height-p.y)*(.47+.53*swell);
}
fn bank(dir:vec3f,zFar:f32,phase:f32)->vec4f{
    if dir.y>-.013{return vec4f(0);}
    let start=max(0.,(u.eye.y+5.6)/(-dir.y));
    let limit=min(zFar,min(354.,(u.eye.y+42.)/(-dir.y)));
    if limit<=start{return vec4f(0);}
    let count=select(15,24,u.optics.w>1.);
    let step=(limit-start)/f32(count);
    let sunlight=normalize(vec3f(-.34,.276,-.85));
    let rim=pow(lambert(sunlight,dir),4.2);
    let low=mix(vec3f(.149,.079,.219),vec3f(.139,.281,.667),lightPhase());
    let high=mix(vec3f(1.039,.454,.392)+vec3f(.82,.374,.169)*rim,
                 vec3f(1.152,1.196,1.49)+vec3f(.481,.452,.316)*rim,lightPhase());
    var sum=vec3f(0);
    var a=0.;
    for(var i=0;i<count;i++){
        let t=start+(f32(i)+.28+.44*phase)*step;
        let p=u.eye.xyz+dir*t;
        let density=cloudSample(p);
        if density>.004{
            let d=cloudSample(p+sunlight*4.31);
            let light=clamp((density-d)*.56+.315+.019*(p.y+22.),0.,1.);
            let col=mix(low,high,light)+vec3f(.21,.117,.168)*(1.-density);
            let sampleAlpha=(1.-a)*(1.-exp(-density*step*.276));
            sum+=col*sampleAlpha;
            a+=sampleAlpha;
            if a>.985{break;}
        }
    }
    let alpha=a*(1.-smoothstep(211.,354.,start))*(1.-smoothstep(.03,.51,u.scene.y));
    return vec4f(sum/max(a,.001),alpha);
}

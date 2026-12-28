// All four charts live on the same celestial sphere. Rendering between the
// atmosphere and opaque world keeps stars behind roofs, foliage and mountains.
struct CelestialVertex {
    @builtin(position) clip:vec4f,
    @location(0) local:vec2f,
    @location(1) data:vec4f, // radius or line, brightness, palette, line axis
}
@vertex fn constellation(@builtin(vertex_index) id:u32)->CelestialVertex{
    let row=(id/6u)*2u;
    let ends=dust[row];
    let mark=dust[row+1u];
    let k=i32(mark.w);
    let turn=(k-i32(u.scene.x)+4)%4;
    let label=vec4f(1.,0.,0.,0.);
    if (turn>0&&u.star.y<.5)||u.scene.y>.992{return CelestialVertex(vec4f(0,0,-1,1),vec2f(0),label);}
    let azimuth=f32(turn)*1.570796+.063;
    let altitude=select(.54,.635,u.scene.x==1.);
    let h=vec3f(sin(azimuth),0.,-cos(azimuth));
    let side=vec3f(-h.z,0.,h.x);
    let up=vec3f(0.,1.,0.)*cos(altitude)-h*sin(altitude);
    let forward=h*cos(altitude)+vec3f(0,1,0)*sin(altitude);
    let xy=array<vec2f,6>(vec2f(-1,-1),vec2f(1,-1),vec2f(-1,1),vec2f(-1,1),vec2f(1,-1),vec2f(1,1))[id%6u];
    let progress=u.star.x-mark.y*3.31;
    let f=smoothstep(0.,.55,progress);
    let sun=mark.x>.01;
    var p=ends.xy;
    var line=0.;
    var intensity=f;
    let width=u.star.w;
    if sun{
        p+=xy*(mark.x*2.01+.78);
        intensity*=.927+.204*sin(u.eye.w*(1.96+fract(mark.z*.618))+mark.z*2.38);
    }else{
        let dir=normalize(ends.zw-ends.xy);
        line=select(select(47.,92.,dir.x*dir.y<0.),select(45.,124.,abs(dir.y)>.89),max(abs(dir.x),abs(dir.y))>.898);
        p=mix(ends.xy,ends.zw,(.5+.5*xy.x)*smoothstep(.0,.38,progress));
        p+=vec2f(dir.y,-dir.x)*xy.y*.469;
    }
    intensity*=(1.-smoothstep(.0,.42,u.scene.y))*mix(.78,1.,u.star.z);
    if i32(u.scene.x)!=2{intensity*=1.-lightPhase();}
    if k==0{p.y-=7.;}
    let ray=forward+(side*p.x+up*p.y)*width;
    return CelestialVertex(project(u.eye.xyz+ray*350.),xy,vec4f(mark.x,intensity,mark.w,line));
}
@fragment fn constellated(v:CelestialVertex)->@location(0) vec4f{
    let paletteSky=array<vec3f,4>(vec3f(.372,.845,1.),vec3f(.264,1.,.68),
        vec3f(1.,.665,.212),vec3f(1.,.645,.917));
    let tint=paletteSky[i32(v.data.z)];
    let d=abs(v.local);
    var light=tint*(exp(-d.y*d.y*15.)*.552+.092);
    if v.data.x>.01{
        let sq=dot(d,d);
        let rays=exp(-min(d.x,d.y)*58.)*pow(max(0.,1.-max(d.x,d.y)),1.61);
        light=tint*(exp(-sq*5.4)*.71+3.5*rays)+vec3f(2.79)*exp(-sq*63.);
    }
    return vec4f(light*v.data.y,0.);
}
@fragment fn starCharacters(v:CelestialVertex)->@location(0) vec4f{
    if v.data.y<.051{discard;}
    var symbol=v.data.w;
    var lum=.831;
    if v.data.x>.01{
        if length(v.local)>.415{discard;}
        lum=1.96;
        symbol=select(42.,43.,v.data.x>1.);
    }
    let colors=array<vec3f,4>(vec3f(.58,.94,1.),vec3f(.52,1.,.77),vec3f(1.,.83,.39),vec3f(1.,.73,.96));
    return vec4f(lum*v.data.y*colors[i32(v.data.z)],symbol);
}

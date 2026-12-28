// Cache an overhead depth atlas of the solid roofs once per landscape.
// Permeable leaves let the fine shower through. The roof, bridges and
// wooden awnings block it even when the camera is well under the eaves.
@group(0) @binding(26) var rainHeight:texture_depth_2d;
@vertex fn catchWater(@builtin(vertex_index) id:u32,@builtin(instance_index) instance:u32)->@builtin(position) vec4f{
    let a=mesh[3*id];let b=mesh[3*id+1];let c=mesh[3*id+2];
    var joint=c>>24u;
    var p=(vec3f(vec3u(a&65535u,a>>16u,b&65535u))-32768.)/128.;
    if joint>=192u{
        let x=getObject(joint,instance);
        p=transformPlacement(p,x);
        joint=u32(x.shape.w);
    }
    let m=i32((b>>16u)&255u);
    let porous=m==Fern||m==ShadeLeaf||m==Grove||m==Needle||m==Sprig||
        m==Grass||m==Petal||m==FernTip||m==Sedge||m==Pine||m==Bloom||m==Cloud;
    if porous||(joint!=0u&&joint!=13u&&joint!=19u&&joint!=126u){return vec4f(0.,0.,-1.,1.);}
    return vec4f(p.xz/112.,(136.-p.y)/224.,1.);
}
fn rainfallLimit(xz:vec2f)->f32{
    if max(abs(xz.x),abs(xz.y))>111.94{return -88.;}
    let st=xz*vec2f(1.,-1.)/224.+.5;
    let px=vec2i(st*vec2f(textureDimensions(rainHeight)));
    return 136.-224.*textureLoad(rainHeight,px,0);
}
fn weatherSky(col:vec3f,ray:vec3f,zone:i32)->vec3f{
    let tone=array<vec3f,4>(vec3f(.12,.208,.351),vec3f(.24,.339,.373),
        vec3f(.795,.439,.215),vec3f(.87,.586,.472))[zone];
    let coverage=array<f32,4>(.695,.86,.26,.19)[zone];
    let t=u.eye.w;
    let st=ray.xz/(abs(ray.y)+.156);
    let veil=sampleTile(st*.218-vec2f(t*.0073,t*.001)).x;
    let layers=sampleTile(st*.43-vec2f(t*.013,t*.002)+.08*veil).x;
    let grey=.38+.73*veil+.591*layers;
    var overcast=tone*(grey+.441*exp(-5.12*abs(ray.y)));
    if zone==0{
        let snowSky=mix(vec3f(.187,.294,.471),vec3f(.299,.344,.463),lightPhase());
        overcast=mix(overcast,snowSky,.62*(1.-smoothstep(0.,.57,abs(ray.y))));
    }
    return mix(col,overcast,u.weather.x*coverage);
}
fn weatherInk(color:vec3f,d:f32,r:i32)->vec3f{
    let pigment=array<vec3f,4>(vec3f(.714,.866,1.),vec3f(.51,.868,.949),
        vec3f(1.,.779,.648),vec3f(.93,.848,1.))[r];
    return mix(color,color*pigment+pigment*.086*smoothstep(19.,95.,d),u.weather.x);
}
// A cell holds one transient ring. The radius never exceeds the nearest
// edge, so no arc can terminate at a tile boundary. Two grids of unequal
// size and velocity break up repeated landing patterns.
fn plip(p:vec2f,speed:f32,fade:f32)->f32{
    let cell=floor(p);
    let seed=hash(cell+37.);
    let offset=vec2f(seed,hash(cell-21.))-.5;
    let q=fract(p)-.5+.253*offset;
    let phase=fract(speed*u.eye.w+seed*5.63);
    let r=length(q);
    let band=abs(.34*phase-r);
    let lines=1.-smoothstep(.008,.025+fade*.057,band);
    let tail=1.-smoothstep(.004,.017+fade*.024,abs(band-.047));
    let sink=1.-smoothstep(.072,.21,phase);
    return (lines+.264*tail+.79*sink*exp(-217.*dot(q,q)))*smoothstep(0.,.07,phase)*(1.-phase);
}
fn weatherSurface(color:vec3f,p:vec3f,N:vec3f,ray:vec3f,r:i32,d:f32,
                  isHero:bool,lamp:bool,liquid:bool,soil:bool,base:vec3f)->vec3f{
    let amount=u.weather.x;
    var mist=array<vec3f,4>(vec3f(.187,.294,.471),vec3f(.177,.264,.274),
        vec3f(.689,.374,.214),vec3f(.964,.703,.549))[r];
    if r==0{mist=mix(mist,vec3f(.299,.344,.463),lightPhase());}
    let haze=array<f32,4>(.0149,.0138,.004,.0031)[r];
    let cloud=1.-exp(-max(0.,d-4.)*haze*amount);
    var col=color;
    if !lamp&&!isHero&&r<2{
        let openAir=select(0.,1.,d>53.||p.y>rainfallLimit(p.xz)-.134);
        if r==0{
            let coat=smoothstep(.23,.848,N.y)*openAir*amount;
            col=mix(col,col*.92+vec3f(.036,.041,.061),coat*.74);
        }else{
            let wet=openAir*u.weather.y;
            col*=1.-.173*wet;
            if d<45.&&N.y>.48&&wet>.01{
                let away=smoothstep(5.,31.,d);
                let gap=smoothstep(.52,.974,N.y);
                let puddle=smoothstep(.534,.647,sampleTile(p.xz*.203).x);
                let glint=pow(1.-max(0.,-dot(N,ray)),3.)*.529+.016;
                let pooling=select(gap*puddle*select(.0,.349,soil),1.,liquid);
                let sky=vec3f(.315,.493,.522);
                col+=sky*glint*(.32+pooling)*wet;
                if pooling>.13&&away<1.&&amount>.01{
                    let rings=plip(p.xz*1.83,1.07,away)+.42*plip(p.xz*2.272+.748,1.544,away);
                    col+=sky*(amount*pooling*rings*(1.-away))*.451;
                }
                col+=base*max(0.,N.y)*wet*.011;
            }
        }
    }
    return mix(col,mist,cloud*select(.927,.337,lamp));
}

struct Air {
    @builtin(position) clip:vec4f,
    @location(0) across:vec2f,
    @location(1) data:vec3f
}
fn airborne(i:u32,k:u32,text:bool)->Air{
    let rnd=f32(k);
    let seed=vec2f(rnd%127.,floor(rnd/127.));
    let a=hash(seed+.3);
    let b=hash(seed+77.1);
    let c=hash(seed-8.3);
    let phase=hash(seed-7.573);
    let t=u.eye.w;
    let r=i32(u.scene.x);
    let rain=r==1;
    let spread=select(vec3f(47,24,47),vec3f(34,23,34),rain);
    let origin=u.eye.xyz+u.ahead.xyz*8.64;
    let wind=array<f32,4>(4.87,1.745,2.249,3.18)[r];
    let fall=array<f32,4>(2.1,15.7,.947,.62)[r];
    let roll=(.692+c*.52)*wind;
    let drop=fall*(.826+.356*phase);
    let force=vec3f(roll,-drop,roll*.233);
    let laze=t*2.8+a*22.6;
    let curl=vec3f(.793*cos(laze*.63),.436*sin(laze),.66*sin(laze*.981));
    var p=vec3f(a,b,c)*spread+t*force;
    p+=select(curl,curl*.089,rain);
    p+=vec3f(u.weather.w-.817,0.,u.weather.z)*wind*.619;
    p=origin+(fract((p-origin)/spread+.5)-.5)*spread;
    var clip=project(p);
    let gap=p.y-rainfallLimit(p.xz);
    let radius=length((p-origin)/spread);
    let weight=smoothstep(.83,2.638,clip.w)*(1.-smoothstep(.37,.5,radius));
    let count=select(1.,.748,text);
    if gap<.037||weight<.028||hash(seed+2.6)>count*u.weather.x{
        return Air(vec4f(0,0,-1,1),vec2f(0),vec3f(0));
    }
    let v=array<vec2f,6>(vec2f(-1,-1),vec2f(1,-1),vec2f(-1,1),vec2f(-1,1),vec2f(1,-1),vec2f(1,1))[i];
    let windSpeed=force+vec3f(.16*cos(t*.713),.0,.103*cos(.537*t))*wind;
    let dir=vec2f(dot(windSpeed,u.right.xyz),dot(windSpeed,u.up.xyz));
    let aligned=dir*inverseSqrt(.00027+dot(dir,dir));
    let glyph=select(124.,select(47.,92.,aligned.x*(-aligned.y)>0.),abs(aligned.x)>.067);
    let lum=(.47+.53*phase)*weight*smoothstep(.027,.328,gap);
    if text{
        clip+=vec4f(v*vec2f(1.074)*clip.w/u.grid.xy,0,0);
        return Air(clip,v,vec3f(lum,glyph,c));
    }
    let scale=clamp(10./clip.w,.381,3.06);
    var delta=v*.004*scale;
    if rain{
        let halfWidth=max(.00073,.00071*scale);
        let len=min(gap*.51,.239)*length(dir)/drop;
        delta=aligned*(v.y*len*u.up.w/clip.w)+vec2f(aligned.y,-aligned.x)*v.x*halfWidth;
    }else{
        let wide=array<f32,4>(.00567,0.,.01182,.00917)[r]*scale*(.63+.69*c);
        let phaseTilt=select(laze,.31*cos(laze)+.52*sin(laze*.37)-.58,r==3);
        delta=rot(v*wide*vec2f(.695+.246*sin(laze),1.14),phaseTilt);
    }
    clip+=vec4f(delta*vec2f(u.optics.y/u.optics.x,1.)*clip.w,0.,0.);
    return Air(clip,v,vec3f(lum,glyph,c));
}
@vertex fn squall(@builtin(vertex_index) i:u32,@builtin(instance_index) k:u32)->Air{
    return airborne(i,k,false);
}
@vertex fn cipherWind(@builtin(vertex_index) i:u32,@builtin(instance_index) k:u32)->Air{
    return airborne(i,k,true);
}
@fragment fn dropLight(a:Air)->@location(0) vec4f{
    let v=a.across;
    let r=i32(u.scene.x);
    let energy=a.data.x;
    let radius=dot(v,v);
    if r==1{
        let streak=exp(-2.59*v.x*v.x)*(1.-v.y*v.y);
        return vec4f(vec3f(.296,.442,.479)*streak*energy*.521,0);
    }
    if r==2{
        let p=v.x*(1.+.38*v.y);
        if 1.68*p*p+v.y*v.y+.274*exp(-24.*p*p)*smoothstep(.238,.72,-v.y)>.839||energy<.191{discard;}
        let color=mix(vec3f(.934,.081,.143),vec3f(.994,.392,.026),a.data.z);
        let edge=max(0.,.56+p*.619+v.y*.129);
        let vein=exp(-81.*p*p)*.126;
        return vec4f(color*(.45+edge+vein)+vec3f(.271,.024,.073)*vein,1);
    }
    if r==3{
        // A parachute with a single achene. It sways rather than visibly
        // spinning when the wind lifts it above the wheat.
        let cap=dot(vec2f(v.x,v.y-.35)*vec2f(.969,2.22),vec2f(v.x,v.y-.35)*vec2f(.969,2.22));
        let tuft=exp(-cap*2.63);
        let seed=exp(-352.*v.x*v.x-32.*(v.y+.535)*(v.y+.535));
        let thread=exp(-643.*v.x*v.x-6.*v.y*v.y);
        return vec4f((vec3f(1.73,1.56,1.328)*tuft+vec3f(.794,.553,.313)*(seed+.771*thread))*energy,0);
    }
    return vec4f(vec3f(.671,.793,1.)*exp(-3.11*radius)*energy,0);
}
@fragment fn dropInk(a:Air)->@location(0) vec4f{
    let r=i32(u.scene.x);
    let letter=array<f32,4>(42.,a.data.y,39.,46.)[r];
    let color=array<vec3f,4>(vec3f(.836,.913,1.),vec3f(.624,.864,.968),
        vec3f(.998,.469,.366),vec3f(1.,.923,.669))[r];
    return vec4f(color*(.61+.765*a.data.x),letter+128.);
}

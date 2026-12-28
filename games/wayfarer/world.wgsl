struct Frame { x:vec4f, y:vec4f, z:vec4f, o:vec4f }
struct View {
    eye:vec4f, right:vec4f, up:vec4f, ahead:vec4f,  // ahead.w is the print sample, 0 in play
    grid:vec4f, walker:vec4f,
    pose:vec4f,   // gait phase, amount, first-person fade, breathing
    scene:vec4f,  // region, map blend, camera distance, light pulse
    flags:vec4u,  // lamps, chapter completion, souvenir bits, flying
    focus:vec4f,  // lens target and climbing blend
    optics:vec4f,  // framebuffer size, rendering blend, quality
    display:vec4f, // canvas size and sea level
    trails:vec4f,
    visitor:vec4f, motion:vec4f,
    landmarks:array<vec4f,24>,  // xyz and seconds since activation (negative before discovery)
    star:vec4f,  // chapter time, four charts, observing, angular scale
    transit:vec4f, // deck scale, cable height, bank, heading
    shot:vec4f,    // free camera, invisible actor, exposure, aperture
    spot:vec4f,    // through-the-lens focus point, projection shift in UV
    seal:vec4f,    // enamel badge anchor and seconds since pickup
    axle:vec4f,    // wheel center, orientation
    wheels:vec4f,  // three ring angles and selected ring
    oriel:vec4f,   // interaction, wave time, complete, alternate light
    paper:vec4f,   // paper crane center, visibility
    glide:vec4f,   // heading, climb, bank, normalized horizontal speed
    hall:vec4f,    // indoors, objects, time since final object, cutaway
    slice:vec4f,   // map floor bounds, orbit release in the viewfinder
    finds:array<vec4f,3>, // interior tokens or field shelter, bench and vent
    cloth:array<vec4f,26>, // two centerlines, .w is the local twist
    companion:vec4f, // position, heading
    play:vec4f,      // gait phase, stride, speed, look
    stance:vec4f,    // sniff, look up, greet, wing spread
    pads:vec4f,      // local terrain under each foot
    posture:vec4f,   // size, incline, opacity, ground Y
    scent:vec4f,     // field keepsake, emergence
    host:vec4f,  // seat position and facing in world space
    reply:vec4f, // talk, bow, greeting, local look angle
    mail:vec4u, // delivered letters, one bit to each quill
    court:vec4f, // centre and heading of the observatory
    parallax:vec4f, // incline, opening, alignment and orbit
    weather:vec4f, // precipitation, lingering moisture, wind z/x
}
struct Pivot {origin:vec4f,axis:vec4f}
struct Placement { origin:vec4f, shape:vec4f }
@group(0) @binding(19) var<storage,read> models:array<Placement>;
@group(0) @binding(0) var<uniform> u: View;
@group(0) @binding(1) var<storage,read> mesh:array<u32>;
@group(0) @binding(2) var sceneTex:texture_2d<f32>;
@group(0) @binding(3) var letters:texture_2d<f32>;
@group(0) @binding(6) var shadowFilter:sampler_comparison;
@group(0) @binding(11) var lightDepth:texture_depth_2d;
@group(0) @binding(21) var bootprints:texture_2d<f32>;
@group(0) @binding(22) var walkerDepth:texture_depth_2d;
@group(0) @binding(12) var eyeDepth:texture_depth_2d;
@group(0) @binding(8) var<storage,read> dust:array<vec4f>;
@group(0) @binding(9) var<storage,read> clip:array<Frame>;
@group(0) @binding(10) var<storage,read> pivots:array<Pivot>;
fn cutRoom(p:vec3f,j:i32)->bool{
    return u.hall.w>.5 && !(j>0&&j<10) && (p.y<u.slice.x || p.y>u.slice.y);
}
fn lightPhase()->f32{
    // The night chart always has the night it was designed for.
    return u.oriel.w*(1.-smoothstep(.03,.81,u.star.z));
}
fn discovered(i:i32)->bool{
    return (u.flags.x&(1u<<u32(i)))!=0u;
}
fn rot(p:vec2f,a:f32)->vec2f{
    return cos(a)*p+sin(a)*vec2f(p.y,-p.x);
}
fn getObject(tag:u32,instance:u32)->Placement{
    return models[u32(models[tag-192u].origin.x)+instance];
}
fn transformPlacement(p:vec3f,x:Placement)->vec3f{
    let h=rot(p.xz,x.origin.w)*x.shape.x;
    return x.origin.xyz+vec3f(h.x,p.y*x.shape.y,h.y);
}
fn spin(p:vec3f,n:vec3f,a:f32)->vec3f{
    return p*cos(a)+cross(n,p)*sin(a)+n*dot(n,p)*(1.-cos(a));
}
// Open a narrow view through instanced foliage when the crane catches a
// canopy edge. The physical branch or roof remains in the CPU collision set.
fn scoutCover(p:vec3f,j:i32,m:i32,rng:f32)->bool{
    if u.flags.w==0u||u.shot.x>.5||(j>=24&&j<=27){return false;}
    let d=p-u.eye.xyz;
    let center=u.paper.xyz-u.eye.xyz;
    let gap=dot(d,u.ahead.xyz);
    let depth=dot(center,u.ahead.xyz);
    let leaf=m==Fern||m==Grove||m==Sprig||m==ShadeLeaf||m==Needle||m==Sedge||m==Pine;
    if gap>depth+select(.0,.78,leaf){return false;}
    if gap<.42&&leaf{return true;}
    let nearest=d-center*clamp(gap/max(.05,depth),0.,1.);
    let radius=select(.64,1.92,leaf)*min(1.,u.paper.w)+.17*max(0.,depth-gap);
    return length(nearest)<radius*(.89+.32*rng)&& (leaf||gap<depth-.51);
}
// An orbit can pass through the tall gate, an upper landing or the
// overhanging canopy. Keep the subject intact and dissolve the foreground
// in a shallow plane in front of it. Preserve the platform under the book
// and every moving part of the large mechanisms at close range.
fn orbitCover(p:vec3f,j:i32,m:i32,noise:f32)->bool{
    if u.slice.w>.5&&u.scene.x<3.&&u.scene.y>.64&&j!=12&&max(abs(p.x),abs(p.z))>63.001{return true;}
    if u.parallax.w>.01{
        if isFigure(j){return false;}
        let d=dot(p-u.eye.xyz,u.ahead.xyz);
        return d<length(u.eye.xyz-u.focus.xyz)*.72*smoothstep(.15,.98,u.parallax.w);
    }
    if u.motion.w<.13||u.star.z>.01||u.slice.z>.99{return false;}
    let r=i32(u.scene.x);
    let rel=p-u.focus.xyz;
    let axis=u.focus.xyz-u.eye.xyz;
    let distance=max(.001,length(axis));
    let sight=axis/distance;
    let front=-dot(rel,sight);
    var guard=array<f32,4>(3.72,2.31,6.44,10.7)[r];
    if u.slice.w>.5{
        let blade=m==Sedge||m==Sprig||m==Petal||m==Stamen||m==WildGold||m==Poppy||
            m==Porcelain||m==Flax||m==FernTip||m==Fern||m==Needle||m==ShadeLeaf||m==Grove;
        if !blade||isMate(j){return false;}
        // Only thin the scenery in front of the small subject. Keep the
        // visible ground surrounding all four feet and the horizon intact.
        let radius=length(rel+sight*front);
        let branch=smoothstep(.64,1.,u.motion.w)*smoothstep(.29,.69,front);
        return front>.32&&radius<mix(.79,.42,front/max(distance,.01))&&rel.y>-.319&&noise<branch;
    }else if u.hall.x>.5{
        if j>=28&&j<=31{return false;}
        guard=array<f32,4>(8.36,5.31,5.15,8.7)[r];
        let fence=array<f32,4>(11.87,6.39,5.34,13.2)[r];
        let height=array<f32,4>(11.18,4.31,6.64,11.9)[r];
        if abs(rel.y)<height&&length(rel.xz)<fence{return false;}
    }else{
        if (j>=184&&j<192)||r==3{return false;}
        if r==0&&rel.y< -2.55&&length(rel.xz)<5.1{return false;}
        // Keep the entire gold rim when looking through the gate; only
        // clear the near side when the camera moves round its outer edge.
        if r==2{guard+=6.91*smoothstep(.31,.66,abs(sight.z));}
    }
    let near=mix(distance,guard,smoothstep(.13,.962,u.motion.w*(1.-u.slice.z)));
    return front>min(near,distance-.24)+.483*(noise-.5);
}
fn project(p:vec3f)->vec4f{
    let v=p-u.eye.xyz;
    let d=dot(v,u.ahead.xyz);
    let xy=vec2f(dot(v,u.right.xyz)*u.right.w,dot(v,u.up.xyz)*u.up.w);
    return vec4f(xy+u.spot.zw*vec2f(2,-2)*d,d-.10,d);
}
fn hash(p:vec2f)->f32{
    var v=fract(p.xyx*vec3f(.1031,.103,.0973));
    v+=dot(v,v.yzx+33.33);
    return fract((v.x+v.y)*v.z);
}
fn noise(p:vec2f)->f32{
    let a=floor(p);
    let v=fract(p);
    let t=v*v*(3.-v*2.);
    return mix(mix(hash(a),hash(a+vec2f(1,0)),t.x),mix(hash(a+vec2f(0,1)),hash(a+1.),t.x),t.y);
}
fn octave(p:vec2f)->f32{
    return .58*noise(p)+.28*noise(p*2.13)+.14*noise(p*4.3);
}
fn apply(f:Frame,p:vec3f)->vec3f{
    return f.x.xyz*p.x+f.y.xyz*p.y+f.z.xyz*p.z+f.o.xyz;
}
struct Varying {
    @invariant @builtin(position) position:vec4f,
    @location(0) pos:vec3f,
    @location(1) normal:vec3f,
    @location(2) data:vec3f,
}
// Static light atlas in world coordinates. Exclude the detached skyline and
// moving parts so the shadow remains valid while walking or turning the map.
fn lightClip(p:vec3f)->vec3f{
    let bias=vec2f(.69,.48);
    return vec3f((p.xz-p.y*bias)/123.,(112.-p.y)/220.);
}
@vertex fn occluder(@builtin(vertex_index) id:u32,@builtin(instance_index) instance:u32)->@builtin(position) vec4f{
    let a=mesh[3*id];let b=mesh[3*id+1];let c=mesh[3*id+2];
    var joint=c>>24u;
    var p=(vec3f(vec3u(a&65535u,a>>16u,b&65535u))-32768.)/128.;
    if joint>=192u {
        let x=getObject(joint,instance);
        p=transformPlacement(p,x);
        joint=u32(x.shape.w);
    }
    if joint!=0u&&joint!=13u&&joint!=19u{return vec4f(0,0,-1,1);}
    return vec4f(lightClip(p),1);
}
fn sunlight(p:vec3f,n:vec3f)->f32{
    let uv=lightClip(p);
    let coord=uv.xy*vec2f(.5,-.5)+.5;
    let b=.00078+.0011*(1.-abs(n.y));
    let spread=vec2f(.00033,.00033);
    return .25*(textureSampleCompareLevel(lightDepth,shadowFilter,coord+spread,uv.z-b)
              + textureSampleCompareLevel(lightDepth,shadowFilter,coord-spread,uv.z-b)
              + textureSampleCompareLevel(lightDepth,shadowFilter,coord+vec2f(spread.x,-spread.y),uv.z-b)
              + textureSampleCompareLevel(lightDepth,shadowFilter,coord+vec2f(-spread.x,spread.y),uv.z-b));
}
// Bind coordinates of joint eight are strip id with signed clearance,
// across the fabric, then normalized length scaled by 1.5. The long and
// short ends have distinct centerlines, but the same transported frames.
struct SilkPoint{p:vec3f,normal:vec3f}
fn scarfPoint(encoded:vec3f)->SilkPoint{
    let short=encoded.x>0.;
    let s=clamp(encoded.z/1.5,0.,1.);
    let root=select(0u,13u,short);
    let k=min(u32(s*12.),11u);
    let f=s*12.-f32(k);
    let prev=u.cloth[root+max(k,1u)-1u].xyz;
    let a=u.cloth[root+k];
    let b=u.cloth[root+k+1u];
    let next=u.cloth[root+min(k+2u,12u)].xyz;
    let tangent=normalize(mix(normalize(b.xyz-prev),normalize(next-a.xyz),f));
    let twist=mix(a.w,b.w,f);
    let side=normalize(cross(vec3f(.458,0,-.889),tangent));
    let crosswise=spin(side,tangent,twist);
    let normal=normalize(cross(tangent,crosswise));
    let width=select(.106,.069,short)*(.57+.43*smoothstep(.0,.213,s))*(1.-.081*s);
    let v=encoded.y;
    let relief=encoded.x-select(-.5,.5,short);
    let roll=3.45*v+1.16*sin(s*6.24-u.eye.w*1.66);
    let wrinkle=width*.143*sin(roll);
    let clothN=normalize(normal-crosswise*(.493*cos(roll)));
    let p=mix(a.xyz,b.xyz,f)+crosswise*v*width+normal*(wrinkle+relief*.255);
    return SilkPoint(p,clothN*sign(relief));
}
fn bindPoint(id:u32,instance:u32)->Varying{
    let a=mesh[3*id];let b=mesh[3*id+1];let c=mesh[3*id+2];
    var p=(vec3f(vec3u(a&65535u,a>>16u,b&65535u))-32768.)/128.;
    var n=unpack4x8unorm(c).xyz*2.-1.;
    var joint=c>>24u;
    let m=f32((b>>16u)&255u);
    var tone=f32(b>>24u)/127.5;
    let t=u.eye.w;
    if joint>=192u {
        let x=getObject(joint,instance);
        let height=p.y;
        p=transformPlacement(p,x);
        let nxz=rot(n.xz,x.origin.w);
        n=normalize(vec3f(nxz.x,n.y*x.shape.x/x.shape.y,nxz.y));
        joint=u32(x.shape.w);
        tone*=x.shape.z;
        let meadow=u.slice.w>.5&&u.scene.x==3.;
        let stem=i32(m)==Sedge||i32(m)==Sprig||i32(m)==Petal||i32(m)==Stamen;
        let petal=i32(m)==WildGold||i32(m)==Poppy||i32(m)==Porcelain||i32(m)==Flax||i32(m)==FernTip;
        if meadow&&(stem||petal){
            let gust=sin(t*1.51+p.x*.343+p.z*.156)*.166+sin(2.471*t+.76*p.z-.551*p.x)*.074;
            // Bend the blades at the root when a foot brushes them.
            let pos=x.origin.xz;
            let away=pos-u.companion.xz;
            let route=pos-u.walker.xz;
            let visit=1.-smoothstep(.297,1.357,length(away));
            let touch=1.-smoothstep(.293,1.079,length(route));
            let amount=smoothstep(-.137,.827,height);
            let peer=mix(visit,0.,u.scene.y);
            let press=max(peer,touch*(1.-u.scene.y));
            let bend=select(away,route,touch>peer);
            let offset=bend/max(.16,length(bend))*press*amount*.389;
            p+=vec3f(offset.x,-.837*press*max(.0,p.y-x.origin.y),offset.y);
            p.x+=amount*(gust+.103);
            p.y-=amount*abs(gust)*.289;
            p.z+=amount*.061*sin(.86*t+p.z*.27);
        }else if u.scene.x==0.&&u32(c>>24u)<=194u&&height>.521{
            // The first three plant meshes are conifers. Bend the whole
            // crown with its snow, leaving the rooted trunk in place.
            let phase=t*1.132+x.origin.x*.207+x.origin.z*.129;
            let crown=clamp(height*.12,.0,1.);
            let swing=crown*crown*(.019+.035*u.weather.x)*(1.-u.scene.y);
            p.x+=swing*(.722*sin(phase)+.262*sin(t*2.278+p.z*.541));
            p.z+=swing*.538*cos(phase*.793+.3*height);
        }else if stem{
            p.x+=clamp(abs(height),0.,1.)*.066*sin(1.76*t+p.x*.94+p.z*.37);
        }
    }
    return Varying(vec4f(0),p,n,vec3f(m,tone,f32(joint)));
}
// Terrain and instanced plants do not need the skeleton, loom, or clockwork
// pose switches. Both vertex paths still share packing and wind deformation.
fn breeze(pos:vec3f,material:i32)->vec3f{
    var p=pos;
    let t=u.eye.w;
    if material==Flag{
        let flex=fract(p.x*.041+p.y*.027);
        p.z+=.35*sin(t*3.41-p.x*1.66)*flex;
        p.y+=.109*sin(t*4.12-p.x*2.68)*flex;
    }else if material==Foam{
        p.y+=.144*sin(t*2.86+p.x*3.46+p.z*4.71);
    }else if material==Falls{
        p.z+=.078*sin(t*3.71+p.x*2.93+p.y*1.58);
    }
    return p;
}
fn terrainHeight(pos:vec3f,m:i32)->vec3f{
    var p=pos;
    if u.slice.w>.5&&u.scene.x==3.&&p.y<0.&&m==Loam{p.y*=1.-.907*smoothstep(.31,.89,u.scene.y);}
    return p;
}
@vertex fn landscape(@builtin(vertex_index) id:u32,@builtin(instance_index) instance:u32)->Varying{
    let t=bindPoint(id,instance);
    let m=i32(t.data.x);
    let p=breeze(terrainHeight(t.pos,m),m);
    return Varying(project(p),p,t.normal,t.data);
}
fn placement(id:u32,instance:u32)->Varying{
    let v=bindPoint(id,instance);
    var p=v.pos;
    var n=v.normal;
    let m=v.data.x;
    var tone=v.data.y;
    var joint=u32(v.data.z);
    let t=u.eye.w;
    // The model has a one-meter radius. Carry the pin on the same joint
    // as the bag so its clasp follows the walk, breath and climbing poses.
    if joint>=14u && joint<=17u{
        let i=joint-14u;
        let got=(u.flags.z&(1u<<i))!=0u;
        let here=i==u32(u.scene.x)&&u.hall.x<.5&&u.slice.w<.5;
        let elapsed=select(0.,u.seal.w,got);
        if got && (!here || elapsed>=1.22) {
            p=p*.031+vec3f(.068*(1.5-f32(i)),.926,-.54);
            joint=1u;
        } else if here && u.scene.y<.6{
            let k=smoothstep(.21,1.22,elapsed);
            if k>.68 && u.pose.z>.96 {return Varying(vec4f(0,0,-1,1),p,n,vec3f(0));}
            let point=u.seal.xyz+vec3f(0,.086*sin(t*2.32),0);
            let camera=u.eye.xz-point.xz;
            let facing=atan2(camera.x,camera.y+.00001)+.364*sin(t*1.86);
            let phase=facing+elapsed*5.36;
            let dest=rot(vec2f(.068*(1.5-f32(i)),-.54),u.walker.w);
            let finish=u.walker.xyz+vec3f(dest.x,.926,dest.y);
            let angle=mix(phase,u.walker.w+3.14159,smoothstep(.74,1.,k));
            let size=mix(.394+.116*sin(min(elapsed*5.17,3.14159)),.031,k);
            p=spin(p,vec3f(0,1,0),angle)*size+mix(point,finish,k)+vec3f(0,1.67*sin(k*3.14159),0);
            n=spin(n,vec3f(0,1,0),angle);
            joint=20u;
        }else{return Varying(vec4f(0,0,-1,1),p,n,vec3f(0));}
    }
    if joint>=21u && joint<=23u{
        let turn=u.wheels[joint-21u];
        p=u.axle.xyz+spin(p-u.axle.xyz,orielNormal(),turn);
        n=spin(n,orielNormal(),turn);
    }
    if u.slice.w>.5{
        if joint==12u&&u.scene.y<=.64{return Varying(vec4f(0,0,-1,1),p,n,vec3f(0));}
        p=terrainHeight(p,i32(m));
    }
    if joint==13u&&u.scene.y>.56{return Varying(vec4f(0,0,-1,1),p,n,vec3f(0));}
    if joint>=24u && joint<=27u{
        if u.paper.w<.001{return Varying(vec4f(0,0,-1,1),p,n,vec3f(0));}
        if i32(m)>=QuillRed && i32(m)<=QuillGold {
            let stamp=u32(i32(m)-QuillRed);
            if (u.mail.x&(1u<<stamp))==0u{return Varying(vec4f(0,0,-1,1),p,n,vec3f(0));}
        }
        let speed=u.glide.w;
        let beat=sin(8.61*t);
        let zAxis=vec3f(0,0,1);
        let xAxis=vec3f(1,0,0);
        if joint==25u||joint==26u {
            let side=select(-1.,1.,joint==26u);
            let fold=vec3f(side*.143,.112,0);
            let flap=side*(.191+.382*beat*(1.-.49*speed)+.084*sin(2.96*t));
            p=fold+spin(p-fold,zAxis,flap);
            n=spin(n,zAxis,flap);
        }else if joint==27u {
            let lag=max(0.,-p.z-.529);
            p.x+=.14*lag*sin(t*7.+p.z*3.1);
            p.y+=lag*(.16*speed+.113*cos(t*8.+p.z*4.7));
        }
        p=spin(spin(p,zAxis,u.glide.z),xAxis,-u.glide.y)*u.paper.w;
        n=spin(spin(n,zAxis,u.glide.z),xAxis,-u.glide.y);
        let pos=rot(p.xz,u.glide.x);
        let norm=rot(n.xz,u.glide.x);
        p=u.paper.xyz+vec3f(pos.x,p.y+.041*beat,pos.y);
        n=vec3f(norm.x,n.y,norm.y);
    }else if u.slice.w>.5&&joint>=28u&&joint<=31u{
        let age=u.finds[1].w;
        if u.scene.x==0.{
            if joint==28u{
                let stroke=smoothstep(.0,.83,age)*select(1.,1.-smoothstep(.11,.52,u.hall.z),u.hall.z>=0.);
                p.y-=.311*stroke;
            }else if joint==31u&&((age<.865&&age>=0.)||(age<0.&&u.finds[2].w<.5)){
                return Varying(vec4f(0,0,-1,1),p,n,vec3f(0));
            }else if joint==30u{
                let height=max(0.,p.y-u.finds[0].y-.69);
                let wind=sin(t*6.7+p.z*5.)*.069+cos(t*8.03+p.x*19.)*.042;
                p.x+=height*wind;
                p.y+=height*(.27*sin(7.11*t+p.z*23.4)+.11*cos(p.x*7.+t*16.));
                tone*=1.14+.28*sin(p.x*14.+t*6.4);
            }
        }else if u.scene.x==1.{
            let yaw=u.finds[0].w;
            let axis=vec3f(-sin(yaw),0,-cos(yaw));
            let tip=u.finds[2].xyz;
            let amount=smoothstep(.0,.49,age)*(1.-smoothstep(.81,1.,age));
            if joint==28u{
                let lift=amount*.96;
                p=spin(p-tip,axis,lift)+tip;
                n=spin(n,axis,lift);
            }else if joint==29u{
                if amount<.35||u.hall.y<.09{return Varying(vec4f(0,0,-1,1),p,n,vec3f(0));}
                let drop=tip.y-p.y;
                p+=cross(axis,vec3f(0,1,0))*.012*sin(drop*21.-t*13.)*drop;
                tone=.88+.24*sin(drop*29.-t*14.);
            }else if joint==31u{
                let filled=select(smoothstep(.23,.91,age),u.finds[2].w,age<0.);
                p.y-=.113*(1.-filled);
            }
        }else if u.scene.x==2.{
            let yaw=u.finds[0].w;
            let along=vec3f(-sin(yaw),0,-cos(yaw));
            let out=vec3f(cos(yaw),0,-sin(yaw));
            let press=select(max(0.,age),u.finds[2].w,age<0.);
            let pick=press*4.;
            let run=fract(pick);
            let pos=dot(p-u.finds[1].xyz,along);
            if joint==28u{
                p+=along*(-1.262*cos(pick*3.14159265));
            }else if joint==29u{
                p+=out*(.526*smoothstep(.541,.81,run)*(1.-smoothstep(.81,.976,run)));
            }else if joint==30u{
                let shift=sin(pick*3.14159265);
                p+=out*.114*shift+vec3f(0,.061*shift,0);
            }else if joint==31u{
                let row=clamp(floor((u.finds[1].y-p.y-.515)/.155),0.,3.);
                let halfTurn=clamp(pick-row,0.,1.);
                let passed=-.5*cos(halfTurn*3.14159265)+.5;
                let uLine=select(pos,-pos,(i32(row)&1)==1);
                let laid=smoothstep(-.034,.034,passed-(uLine+1.42)/3.014-.033);
                p-=out*(.161*(1.-laid));
            }
        }else if u.scene.x==3. && joint==31u {
            let volume=select(smoothstep(.06,.972,age),u.finds[2].w,age<0.);
            p.y-=.132*(1.-volume);
        }
    }else if joint==28u || joint==31u {
        // Flexible upper tackle stays fixed at the gantry. The hull and
        // rigging use one rigid body around the ship's true timber center.
        let charge=awake();
        let c=vec3f(1.15,14.94,-2.83);
        let tether=select(1.,1.-smoothstep(16.,39.36,p.y),joint==31u);
        let heave=(1.95+.233*sin(1.333*t))*charge;
        let roll=(.0036+.031*charge)*sin(.887*t);
        let keel=vec3f(.9706,0,-.24062);
        let rig=spin(p-c,keel,roll*tether);
        p=c+rig+vec3f(.237*charge*sin(t*.66),heave,.17*charge*cos(1.18*t))*tether;
        n=spin(n,keel,roll*tether);
        if i32(m)==CanvasSail||i32(m)==CrimsonSail||i32(m)==Braiding||i32(m)==Stitch {
            let bend=clamp((tone-.219)/1.686,.0,1.);
            let wave=sin(t*3.42-1.42*rig.x+.703*rig.y);
            let lift=bend*(.092*wave+charge*(.879+.151*wave));
            p+=vec3f(.24062,.087,.9706)*lift;
            n=normalize(n+vec3f(.076,-.054,.0)*wave*bend);
            tone=.927+.178*bend;
        }
        if i32(m)==Streamer{
            let loose=smoothstep(-3.14,.4,rig.x)*(1.-smoothstep(.45,1.2,rig.x))
                     +smoothstep(4.68,8.56,rig.x);
            p.z+=.64*loose*sin(5.3*t-3.*rig.x);
            p.y+=.241*loose*sin(4.2*t-2.23*rig.x);
        }
        if u.scene.y>.58{return Varying(vec4f(0,0,-1,1),p,n,vec3f(0));}
    }else if joint==29u {
        let spine=normalize(vec3f(0,.518,-1));
        let start=vec3f(0,10.09,-4);
        let part=p-start;
        let seconds=max(0.,u.hall.z);
        let time=t*.817+.817*seconds;
        let progress=.5-.5*cos(time);
        let theta=-(.045+progress*2.67+.24*abs(sin(time))*sin(part.x*.974+time));
        p=start+spin(part,spine,theta);
        n=spin(n,spine,theta);
    }else if joint==10u || joint==11u{
        let scale=u.transit.x;
        if scale<.001{return Varying(vec4f(0,0,-1,1),p,n,vec3f(0));}
        let region=i32(u.scene.x);
        if region==0&&joint==11u{
            // Keep the overhead trolley riding the cable during the lift.
            p.y+=(u.transit.y-3.367)*smoothstep(2.84,3.25,p.y);
        }else if region==1{
            let rim=smoothstep(.31,1.27,length(p.xz));
            p.y+=rim*.09*sin(t*3.72+p.z*3.1+p.x*2.74);
        }else if region==2{
            let ripple=smoothstep(.47,1.84,abs(p.z));
            p.y+=ripple*(.103+.136*sin(t*4.16-p.z*2.54)+.026*cos(4.*p.x));
        }else if region==3&&joint==11u{
            let side=sign(p.x);
            let angle=side*(.082+.172*sin(t*1.726));
            let origin=vec3f(.94*side,.219,0);
            p=origin+spin(p-origin,vec3f(0,0,1),angle);
            n=spin(n,vec3f(0,0,1),angle);
        }
        let bank=u.transit.z;
        p=spin(p,vec3f(0,0,1),bank)*scale;
        n=spin(n,vec3f(0,0,1),bank);
        let pos=rot(p.xz,u.transit.w);
        let norm=rot(n.xz,u.transit.w);
        p=vec3f(pos.x,p.y,pos.y)+u.walker.xyz;
        n=vec3f(norm.x,n.y,norm.y);
    }else if joint>0u && joint<10u {
        if u.pose.z>.96 {return Varying(vec4f(0,0,-1,1),p,n,vec3f(0));}
        if joint==8u{
            let hem=scarfPoint(p);
            p=hem.p;
            n=hem.normal;
        }
        let frame=u32(u.pose.x)%48u;
        let now=clip[frame*10u+joint];
        let next=clip[((frame+1u)%48u)*10u+joint];
        var action=mix(p,mix(apply(now,p),apply(next,p),fract(u.pose.x)),u.pose.y);
        var surface=mix(n,mix(apply(now,n)-now.o.xyz,apply(next,n)-next.o.xyz,fract(u.pose.x)),u.pose.y);
        if u.focus.w>.001 {
            let a=clip[480u+frame*10u+joint];
            let b=clip[480u+((frame+1u)%48u)*10u+joint];
            action=mix(action,mix(apply(a,p),apply(b,p),fract(u.pose.x)),u.focus.w);
            surface=mix(surface,mix(apply(a,n)-a.o.xyz,apply(b,n)-b.o.xyz,fract(u.pose.x)),u.focus.w);
        }
        p=action;
        n=normalize(surface);
        p.y+=u.pose.w*clamp(p.y-.5,0.,1.);
        let xz=rot(p.xz,u.walker.w);
        p=vec3f(xz.x,p.y,xz.y)+u.walker.xyz;
        let nxz=rot(n.xz,u.walker.w);
        n=vec3f(nxz.x,n.y,nxz.y);
    }else if joint==19u&&u.slice.w>.5&&u.scene.x==3.{
        let slack=smoothstep(12.91,25.74,p.y);
        p.x+=slack*(.713*sin(.547*t)+.15*sin(1.06*t));
        p.z+=slack*.456*cos(.729*t);
        p.y+=slack*.157*sin(1.29*t);
    }else if joint==18u&&(i32(m)==CrimsonSail||i32(m)==CanvasSail||i32(m)==Braiding||i32(m)==Prussian){
        // The pole seam is pinned. Both faces of each stitched band
        // carry the same wave and the gold hem follows the cloth.
        let u0=clamp((tone-.16)/1.735,0.,1.);
        let phase=.642*p.y+.221*p.z+13.61*u0-4.86*t;
        let bend=smoothstep(0.,1.,u0);
        let f=bend*(.234*sin(phase)+.068*sin(2.23*phase+.61));
        p+=n*f+vec3f(.0,.116*bend*sin(phase*.72),0.);
        n=normalize(n+vec3f(.398*bend*cos(phase),.018*f,0.));
        tone=.936+.114*cos(phase);
    }else if joint==18u{
        let t0=max(0.,u.landmarks[8].w);
        let sway=select(smoothstep(16.81,25.37,p.y),smoothstep(21.71,25.82,p.y),p.x< -56.);
        let wind=sway*(.54+.189*sin(.527*t))*(1.+.82*sin(2.86*t0)*exp(-t0*.471));
        p.x+=wind*sin(1.37*t+.13*p.z);
        p.z+=wind*(1.21+.67*cos(p.y*.671-t*1.986));
        p.y+=sway*.256*sin(1.73*t+p.z*.257);
    }else if joint>=32u && joint<126u{
        let info=pivots[joint-32u];
        // The hub is tagged as distant scenery. Put its animated blades
        // back in that same layer before the survey fade.
        if info.axis.w == -3. {joint=126u;}
        let speed=info.origin.w;
        var theta=t*speed;
        if info.axis.w>=32.{
            // Axis.w packs a mechanism kind (one of three) and 5-bit site.
            let kind=u32(info.axis.w)>>5u;
            let age=max(0.,u.landmarks[u32(info.axis.w)&31u].w);
            let opened=smoothstep(.02,.98,age);
            let free=age-.46*(1.-exp(-2.174*age));
            let sway=sin(2.14*t+info.origin.x*8.2);
            if kind==1u{
                theta=speed*(sway*(.087+.18*opened)+sin(age*8.69)*exp(-age*.95));
            }else if kind==2u{
                theta=speed*(.064*sin(.874*t)+free);
            }else{
                let drop=opened+.22*sin(age*7.72)*exp(-age*1.86)+.056*sin(2.14*t);
                if kind==4u{
                    let arm=speed*info.axis.xyz;
                    let axle=normalize(cross(info.axis.xyz,vec3f(0,1,0)));
                    p+=spin(arm,axle,.511*drop)-arm;
                    theta=0.;
                }else{
                    theta=speed*drop;
                }
            }
        }else if info.axis.w>=0.{
            let elapsed=max(0.,u.landmarks[u32(info.axis.w)].w);
            let idle=select(.192,.0,i32(u.scene.x)==2||i32(u.scene.x)==0);
            theta=speed*(idle*t+(1.-idle)*(elapsed-.66*(1.-exp(-1.51*elapsed))));
            if i32(u.scene.x)==2&&info.axis.w==19.{
                theta=6.32*smoothstep(.1,2.62,elapsed);
            }
        }
        if info.axis.w == -5. {
            // A full manual stroke drives exactly one revolution on the main
            // spindle. The smaller pinion keeps its 2:1 pitch ratio.
            let push=max(0.,u.finds[1].w);
            theta=speed*(.324*t+6.2831853*push);
        }
        if info.axis.w == -4. {
            let seconds=max(0.,u.hall.z);
            theta=speed*(t*.16+.84*(seconds-.91*(1.-exp(-1.1*seconds))));
        }
        if info.axis.w == -2. { // WindChime
            theta=.19*sin(t*speed+info.origin.z)*(.69+.31*cos(t*.76));
        }
        p=spin(p-info.origin.xyz,info.axis.xyz,theta)+info.origin.xyz;
        n=spin(n,info.axis.xyz,theta);
    }else if joint==127u {
        // The resting camel raises its head toward a nearby traveler.
        let neck=u.landmarks[22].xyz+vec3f(-4.73,1.751,1.045);
        let delta=u.walker.xyz-neck;
        let attention=(1.-smoothstep(2.,9.,length(delta)))*smoothstep(-1.,.42,delta.x);
        let tilt=.126+.23*sin(t*.84+.4)-attention*.137;
        let turn=clamp(atan2(delta.x,max(.32,delta.z)),-1.1,1.1)*.72*attention+.071*cos(t*.614);
        let weight=smoothstep(-.23,1.,p.y-neck.y);
        let yAxis=vec3f(0,1,0);
        let xAxis=vec3f(1,0,0);
        p=neck+spin(spin(p-neck,xAxis,tilt*weight),yAxis,turn*weight);
        n=spin(spin(n,xAxis,tilt*weight),yAxis,turn*weight);
    }else if joint==191u&&u.slice.w>.5{
        if u.scent.w<=.001{return Varying(vec4f(0,0,-1,1),p,n,vec3f(0));}
        let phase=u.eye.w;
        let axis=vec3f(0,1,0);
        let yaw=phase*1.19;
        let spinZ=select(.213*sin(phase*2.72),phase*2.419,u.scene.x==3.);
        p=u.scent.xyz+spin(spin(p/32.,vec3f(0,0,1),spinZ),axis,yaw)*u.scent.w;
        n=spin(spin(n,vec3f(0,0,1),spinZ),axis,yaw);
    }else if joint>=184u && joint<192u{
        if u.motion.z<=.001{return Varying(vec4f(0,0,-1,1),p,n,vec3f(0));}
        let node=visitorPose(p,n,joint);
        p=node.p;n=node.n;
    }else if isFigure(i32(joint)){
        let figure=figurePose(p,n,joint);p=figure.p;n=figure.n;
    }else if joint>=152u && joint<155u{
        let reward=u.finds[joint-152u];
        let trigger=u.landmarks[u32(reward.w)];
        if trigger.w>=3.4{return Varying(vec4f(0,0,-1,1),p,n,vec3f(0));}
        let origin=trigger.xyz+vec3f(0,2.96,0);
        let age=max(0.,trigger.w);
        let turn=.563*sin(t*1.41+reward.w)+age*3.73;
        let scale=(1.+.866*smoothstep(.02,.43,age))*(1.-smoothstep(2.97,3.4,age));
        let axis=vec3f(0,1,0);
        p=reward.xyz+spin(p-origin,axis,turn)*scale;
        n=spin(n,axis,turn);
    }else if keeper(i32(joint)){
        let actor=hostPose(p,n,joint);
        p=actor.p;n=actor.n;
    }else if u.slice.w>.5&&joint>=160u&&joint<184u{
        if u.posture.z<=.001{return Varying(vec4f(0,0,-1,1),p,n,vec3f(0));}
        let pose=friendPose(p/32.,n,joint);
        p=pose.p;n=pose.n;
    }else if joint>=160u && joint<184u{
        let site=joint-160u;
        let trigger=u.landmarks[site];
        let region=i32(u.scene.x);
        let time=max(0.,trigger.w);
        if region==0&&site==4u {
            let delta=(.18-.415*cos(.34*time+1.122))*smoothstep(.0,1.,time);
            p+=vec3f(10,10,-46)*delta;
            p.y-=1.76*delta*(.36-delta);
        }else if region==3&&site==9u{
            let pivot=trigger.xyz+vec3f(0,6.19,-3.72);
            let sway=.34*sin(3.36*time)*exp(-time*.24)+.049*sin(1.9*time);
            p=spin(p-pivot,vec3f(0,0,1),sway)+pivot;
        }else if trigger.w<0.{
            return Varying(vec4f(0,0,-1,1),p,n,vec3f(0));
        }else if i32(m)==Wing||i32(m)==Feather||i32(m)==Letter{
            let k=round(tone*127.5);
            let wing=i32(m)==Wing;
            let bird=i32(m)==Feather;
            let paper=i32(m)==Letter;
            let phase=k*2.399963;
            let cycle=fract(k*.618);
            let go=smoothstep(0.,1.9,time);
            let radius=mix(.37,select(2.1+cycle*4.,7.4+cycle*11.,bird),go);
            let a=phase+time*select(.71+.173*cycle,.251,bird);
            let drift=vec3f(sin(a),0,cos(a))*radius;
            let height=select(.53+cycle*3.29,7.8+cycle*5.,bird);
            let floatY=mix(1.23,height,go)+sin(time*1.23+k*.79)*.684;
            let flick=sin(time*select(5.71,17.21,wing)+phase);
            let flutter=select(.58,1.117,wing)*flick;
            p.y+=abs(p.x)*flutter;
            if paper{p=spin(p,vec3f(0,0,1),a+1.16*flick);}
            let horizontal=rot(p.xz,a+1.58);
            p=trigger.xyz+vec3f(horizontal.x,p.y+floatY,horizontal.y)+drift;
            tone=.91+.36*cycle;
            if wing{tone+=.31*abs(flick);}
        }else if region==2&&site==19u{
            p.y-=(1.-smoothstep(.1,2.62,time))*1.674*clamp((4.403-p.y+trigger.y)/1.591,0.,1.);
        }else if region==0&&site==12u{
            p.z+=.103*sin(p.x*2.1+t*5.2);
        }
    }else if joint>=128u && i32(m)==Beacon && u.hall.x<.5 {
        p.y+=.105*sin(t*2.+f32(joint));
    }else{p=breeze(p,i32(m));}
    return Varying(project(p),p,n,vec3f(m,tone,f32(joint)));
}
@vertex fn geometry(@builtin(vertex_index) id:u32,@builtin(instance_index) instance:u32)->Varying{
    return placement(id,instance);
}
// Two halves of a single depth atlas, each centered on the moving subject.
// The independent projections retain the traveler's original texel size.
fn walkerClip(p:vec3f,mate:bool)->vec3f{
    let delta=p-select(u.walker.xyz,u.companion.xyz,mate);
    let scale=select(3.52,2.24,mate);
    return vec3f((delta.xz-delta.y*vec2f(.69,.48))/scale,(4.-delta.y)/8.);
}
@vertex fn castWalker(@builtin(vertex_index) id:u32)->@builtin(position) vec4f{
    let v=placement(id,0);
    let mate=isMate(i32(v.data.z));
    let c=walkerClip(v.pos,mate);
    return vec4f(.5*c.x+select(-.5,.5,mate),c.yz,1.);
}
fn underFoot(p:vec3f)->vec2f{
    let st=(p.xz-u.trails.xy)/u.trails.z+.5;
    if u.trails.w<.1||any(st<=vec2f(0))||any(st>=vec2f(1)){return vec2f(0);}
    let texel=textureLoad(bootprints,vec2i(st*vec2f(textureDimensions(bootprints))),0);
    if texel.w<.1||abs(p.y-(texel.y*63.75-7.))>.41{return vec2f(0);}
    return texel.xz;
}
fn atlasShadow(p:vec3f,mate:bool)->f32{
    let clipPos=walkerClip(p,mate);
    if any(abs(clipPos.xy)>vec2f(.98)){return 1.;}
    let coord=clipPos.xy*vec2f(.25,-.5)+vec2f(select(.25,.75,mate),.5);
    let offset=vec2f(.0018,.0036);
    let d=clipPos.z-.0038;
    return .25*(textureSampleCompareLevel(walkerDepth,shadowFilter,coord-offset,d)
          +textureSampleCompareLevel(walkerDepth,shadowFilter,coord+offset,d)
          +textureSampleCompareLevel(walkerDepth,shadowFilter,coord+offset*vec2f(1,-1),d)
          +textureSampleCompareLevel(walkerDepth,shadowFilter,coord+offset*vec2f(-1,1),d));
}
fn travelerLight(p:vec3f)->f32{
    var c=1.;
    if u.pose.z<=.95{c=atlasShadow(p,false);}
    if u.posture.z>.02{c=min(c,mix(1.,atlasShadow(p,true),u.posture.z));}
    return c;
}
fn density(x:f32)->f32{
    // . : i + x Y % # M @
    let lut=array<f32,10>(46,58,105,43,120,89,37,35,77,64);
    return lut[i32(clamp(x*10.,0.,9.))];
}
fn distFog(p:vec3f,d:f32,region:i32)->f32{
    let fade=select(189.,106.,region==1);
    let horizon=1.-.39*smoothstep(36.,fade,d);
    let model=1.-.92*smoothstep(75.,99.,max(abs(p.x),abs(p.z)));
    return mix(horizon,model,u.scene.y);
}
@fragment fn shade(v:Varying)->@location(0) vec4f{
    let p=v.pos;
    let d=distance(u.eye.xyz,p);
    let original=i32(round(v.data.x));
    var m=original;
    var tone=v.data.y;
    if m==BlueIce{m=Ice;}
    if m==Loam{
        let r=i32(u.scene.x);
        let bed=array<i32,4>(Snow,Moss,Sand,Grass);
        let tread=array<i32,4>(Track,Mud,Steps,Mud);
        m=select(bed[r],tread[r],tone>.35+.15*hash(floor(p.xz*5.)));
        if r==3&&v.normal.y<.57{m=Reef;}
        tone=1.;
    }
    if m==Verge{
        let r=i32(u.scene.x);
        let soil=array<i32,4>(Snow,Moss,Sand,Grass);
        let path=array<i32,4>(Track,Mud,Steps,Deck);
        m=select(soil[r],path[r],hash(floor(p.xz*4.))<tone);
        tone=1.;
    }
    if m==Peak||m==AlpineWall{
        let ridge=octave(p.xz*.078+p.y*.018);
        let wall=abs(normalize(v.normal).y)+.63*ridge+min(.36,p.y*.006);
        m=select(Cliff,Snow,wall>select(1.021,1.16,m==AlpineWall));
    }
    let j=i32(round(v.data.z));
    let person=j>0 && j<10;
    let rgn=i32(u.scene.x);
    let t=u.eye.w;
    let map=u.scene.y;
    if cutRoom(p,j)||orbitCover(p,j,m,hash(floor(v.position.xy))){discard;}
    if j==126 && map>.025 && hash(floor(p.xz*2.))<map*3. {discard;}
    if u.flags.w!=0u && scoutCover(p,j,m,hash(floor(v.position.xy))){discard;}
    let rel=distance(p.xz,u.walker.xz);
    let eyeGap=dot(p-u.eye.xyz,u.ahead.xyz);
    let camera=u.scene.z;
    // Cut a sightline only around the traveler. The scenery on either side
    // retains its depth when a tree or an entrance is behind the camera.
    if !person && !isMate(j) && (j<10 || j>12) && u.motion.w<.05 && camera>1. && map<.48 && eyeGap<camera-.23 {
        let q=p-u.eye.xyz-u.ahead.xyz*eyeGap;
        let radius=1.2+.16*(camera-eyeGap);
        if (length(q)<radius||eyeGap<1.4) && p.y>u.walker.y+.27 {discard;}
    }
    if m==Enamel&&j>=21&&j<=23{return orielGlass(p,j-21,true);}
    let px=floor(p.xz*6.7+p.y*vec2f(2.61,5.94));
    let rng=hash(px);
    let k=hash(floor(p.xz*1.16+p.y));
    let n=normalize(v.normal);
    let l=dot(n,normalize(vec3f(.69,1.,.48)));
    var val=(.69+.38*l+.16*rng)*tone;
    var ink=palette[m];
    var glyph=density(.31*val+.36*rng+.17*k);
    let surface=m==Snow||m==Track||m==Sand||m==Mud||m==Moss||m==Grass||m==Deck||m==Plank||m==Steps||m==Tile;
    let liquid=m==Water||m==Pool||m==Oasis;
    let emissive=m==Light||m==Beacon||m==Glow||m==Spore||m==Crystal;
    if surface && abs(n.y)>.56 {
        glyph=density(.044+.40*rng+.16*k);
        if m==Snow {
            val*=.76+.18*k;
            glyph=select(density(.12+.38*rng),density(.51+.44*rng),abs(n.y)<.94||d>33.);
            if j==126 {val*=.97;}
        }
        if m==Track {
            ink=mix(palette[Track],palette[Snow],.31);
            glyph=density(.15+.22*rng+.21*k);
            val*=.84;
        }
        if m==Mud||m==Sand {
            let dune=.5+.5*sin(p.x*2.+p.z*3.+3.*sin(.65*p.x));
            val*=.76+.22*dune;
            glyph=density(.05+.32*rng+.13*dune);
        }
        if m==Plank||m==Deck||m==Steps {
            val*=1.21;
            glyph=select(61.,select(35.,43.,rng>.84),rng>.61);
        }
        if m==Moss||m==Grass{glyph=select(44.,select(47.,39.,rng>.72),rng>.34);}
        if m==Tile{glyph=select(61.,43.,k>.67);}
        if u.shot.y<.5{val*=.15+.85*smoothstep(.14,1.,length((p.xz-u.walker.xz)*vec2f(1.,.79)));}
        if u.shot.y<.5 && abs(p.y-u.walker.y)<1.3{
            let halo=1.-smoothstep(.2,4.4,rel);
            ink=mix(ink,vec3f(1.,.75,.35),halo*.31);
        }
    }else if m==Cliff || m==Stone || m==Reef || m==Clay || m==Brick{
        glyph=select(select(58.,124.,rng>.41),density(.36+.53*rng),k>.55);
        val*=.68+.38*k;
        if m==Clay||m==Brick {
            let line=fract(p.y*1.5);
            if line<.098{val*=.61;}
            glyph=select(61.,35.,rng>.4);
        }
    }else if m==Trunk||m==Bark||m==Timber{
        glyph=select(124.,select(47.,92.,n.x>0.),rng>.75);
        val*=.84+.26*k;
    }else if m==Pine||m==Fern||m==Grove||m==Needle||m==Sedge||m==Sprig{
        glyph=select(select(39.,47.,rng>.34),select(92.,37.,rng>.83),n.x>0.);
        val*=.63+.43*k;
    }else if m==Falls{
        let wave=sin(p.x*6.6+p.y*2.+t*5.6);
        glyph=select(124.,58.,wave>.66);
        val=.92+.51*wave+.29*rng;
    }else if m==Ice||m==Crystal||m==Glacial{
        glyph=select(124.,select(43.,42.,rng>.83),rng>.57);
        if n.y>.96 && m==Ice {glyph=select(45.,126.,rng>.54);}
        ink=mix(ink,palette[White],pow(rng,9.)*.8);
        val*=.86+.23*sin(t+floor(p.x*2.)*.67);
    }else if m==Sail||m==Silk||m==Flag{
        glyph=select(47.,density(.38+.54*rng),rng>.39);
        val=.77+.26*abs(l)+.12*k;
    }
    if m==Gill||m==Foam{
        val=1.1+.25*sin(p.x*3.+p.y+t*2.4);
        glyph=select(43.,124.,m==Gill);
    }
    if liquid{
        let wave=.5+.5*sin(p.z*5.1+p.x*.73+t*1.33+2.*sin(.43*p.x));
        val=.34+.54*wave+.21*rng;
        glyph=select(126.,45.,wave<.23);
        if rng>.95 && wave>.6 {glyph=43.;ink=palette[White];}
    }
    if m==Brass||m==Copper{
        glyph=density(.42+.56*rng);val+=.23;
    }
    if m==Cap||m==Bloom||m==Rose||m==Petal||m==Stamen{
        glyph=density(.43+.5*rng);val+=.25;
    }
    if emissive{
        glyph=select(43.,select(42.,64.,rng>.8),rng>.37);
        val=v.data.y*(1.25+.08*sin(t*2.+p.x));
        if m==Beacon{
            let done=(u.flags.x & (1u<<u32(clamp(j-128,0,31))))!=0u;
            ink=select(vec3f(1,.72,.18),palette[Glow],done);
            glyph=select(42.,64.,rng>.35);
        }
    }
    let fog=distFog(p,d,rgn);
    let bright=m==Falls||emissive||m==Brass||m==Ice||m==Sail||m==Cap||m==Flag;
    val*=select(fog,max(.95,fog),bright);
    if !person && !bright && rel<3. {val*=.88;}
    if !person && d>30. && m==Cliff {ink=mix(ink,vec3f(.21,.32,.66),.65);}
    if m==Bark||m==Trunk||m==Timber||m==Clay {val*=1.23;}
    if m==Light||m==Brass {val*=1.22;}
    if m==Snow && d>32. && j!=126 {val*=1.09;}
    if map>.05 && !person {val*=1.-.36*map;}
    if person {
        if rng<u.pose.z {discard;}
        val=max(.83,val+.169);
        glyph=density(.61+.34*rng+.13*l);
        if m==Scarlet{glyph=select(35.,64.,rng>.55);val=1.3;}
        if m==Light{val=1.6;}
    }
    if !person && map>.05 {
        if liquid {val*=1.-.43*map;}
        if m==Track||m==Mud||m==Plank||m==Steps||m==Tile {val+=map*.33;}
    }
    if !person && !bright {
        let lit=sunlight(p,n)*travelerLight(p);
        let shadeTint=array<vec3f,4>(vec3f(.32,.46,.82),vec3f(.35,.57,.62),
                                      vec3f(.53,.285,.415),vec3f(.62,.41,.78));
        ink*=mix(shadeTint[rgn],vec3f(1.04,1.02,.98),lit);
        // Keep darkness in the low values, with enough light around the traveler.
        let warm=exp(-.23*dot(p-u.walker.xyz-vec3f(0,1,0),p-u.walker.xyz-vec3f(0,1,0)));
        ink+=vec3f(.36,.21,.063)*warm*(1.-u.shot.y);
        if surface && (m==Steps||m==Plank||m==Deck){
            glyph=density(.08+.43*rng+.22*k);
            val*=.82+.10*sin(p.y*3.+p.x*.58+p.z*1.7);
            ink=mix(ink,vec3f(.93,.64,.48),.19);
        }
        if m==Grove||m==Trunk||m==Bark||m==Cliff||m==Reef||m==Brick||m==Clay{
            let strata=octave(p.xz*.48+vec2f(.042,p.y*.13));
            if k>.5 {glyph=density(.054+.64*rng+.12*abs(l));}
            val*=.53+.58*strata+.08*k;
        }
        if j==126 {val*=.91;}
        if liquid {val*=1.35;}
        if (m==Cliff||m==Stone) && rgn==0 {
            let cave=1.-smoothstep(9.,26.,distance(p,vec3f(37,10,18)));
            ink+=vec3f(0,.46,.59)*cave;
        }
        if rgn==1 && m==Trunk {
            let damp=1.-smoothstep(7.,23.,distance(p.xz,vec2f(0,-10)));
            ink=mix(ink,vec3f(.05,.48,.4),damp*.7);
        }
    }
    var bootMark=0.;
    if surface&&!person{
        let track=underFoot(p);bootMark=track.x;
        val*=1.-.74*track.x;
        if track.x>.34{glyph=58.;}
    }
    if m==Wing||m==Letter||m==Feather{
        glyph=select(118.,42.,m==Wing);
        ink=select(ink,vec3f(.37,.965,1.),m==Wing);
        if m==Feather{ink=vec3f(.81,.63,.43);}
        val=1.62;
    }
    if !person && !emissive && map<.81{
        let local=localLighting(p,n);
        let amber=min(vec3f(.64),sqrt(local)*vec3f(.537,.483,.49));
        ink+=amber/(.48+val);
        if rgn==1 && (m==Grove||m==Trunk||m==Fern||m==Needle||m==Sprig) {
            ink+=select(vec3f(.005,.116,.085),vec3f(.22,.094,.045),m==Trunk);
            val*=1.27;
        }
        if rgn==2 && (m==Clay||m==Brick||m==Dune) {val*=1.34;ink+=vec3f(.084,.021,.013);}
        if m==Pine||m==Fern||m==Needle||m==Sprig||m==Sedge||m==Grass||m==Moss||m==ShadeLeaf{
            if k>.43{glyph=density(.19+.36*k+.293*rng);}
            val+=.158;
        }
    }
    if lightPhase()>.001&&!person&&!emissive {
        let tone2=array<vec3f,4>(vec3f(1.31,1.11,.839),vec3f(1.28,1.21,.93),
                                 vec3f(.694,.814,1.21),vec3f(.879,1.143,1.274));
        let tint=select(ink*tone2[rgn]+secondKey[rgn]*.091*max(0.,l),ink*vec3f(1.22,1.19,1.044)+vec3f(.12,.067,.041)*max(0.,l),u.slice.w>.5&&rgn==2);
        ink=mix(ink,tint,lightPhase());
    }
    if m==Poppy||m==WildGold||m==Porcelain{
        glyph=select(43.,42.,rng<.64);
        val=1.02+.31*rng;
        ink=palette[m];
    }
    let animal=j>=184 && j<192 && u.slice.w<.5;
    if j==191&&u.slice.w>.5{
        ink=palette[m];val=1.69;glyph=select(42.,43.,rng>.734);
    }
    if animal{
        if hash(floor(v.position.xy))>u.motion.z{discard;}
        glyph=density(.47+.31*rng+.14*l);
        ink=palette[m];
        val=1.23+.21*l;
        if m==Honey||m==Wick||m==Glow{glyph=select(42.,64.,rng>.57);val=1.65;}
        if m==Velvet{val=.74;}
    }
    // Preserve the narrow edges of wings, boats and kite strings in the
    // 2 x 2 downsample. The bonus fades out at map scale.
    var crafted=(j==28||j==31||j==29||j==10||j==11||j==18||j==19||j==20||(j>=24&&j<=27));
    if j>=32&&j<126 {let kind=pivots[j-32].axis.w;crafted=kind == -2.||kind>=32.;}
    if u.hall.x>.5&&j>=128&&j<155{crafted=true;}
    crafted=crafted && map<.35 && d<47.;
    if crafted {
        ink=mix(ink,palette[m],.67);
        val=max(.77,val+.16);
        glyph=density(.46+.35*rng+.16*abs(l));
        if m==Lapis||m==FlagBlue {ink+=vec3f(.064,.241,.345);}
        if m==Brass{val+=.251;}
    }
    let glint=m==Rime||m==Skylight||m==QuickSand||m==Candle;
    if u.hall.x>.5{
        if glint{
            val=1.43+.42*rng;
            ink=palette[m];glyph=select(42.,64.,rng>.63);crafted=true;
        }
        if m==Vellum {ink=palette[m];val=1.13+.21*rng;}
        if j>=152&&j<155{
            glyph=array<f32,4>(42.,61.,62.,43.)[rgn];
            val=max(val,1.73);crafted=true;
        }
        if m==Streamer||m==CrimsonSail {ink=vec3f(1.,.14,.104);val=1.32;}
        if m==CanvasSail {ink=palette[m];val=1.04+.251*rng;glyph=select(47.,92.,n.x>0.);}
        if m==Braiding {ink=palette[m];val=1.17;glyph=126.;}
        if m==Lazuli {ink=vec3f(.11,.53,.89);val=.54+.42*abs(l);}
        if m==Damask {ink=vec3f(.973,.169,.187);val=.82+.35*rng;}
        if m==Hourglass{
            let contour=abs(dot(normalize(p-u.eye.xyz),n));
            if v.data.y<.75 || map>.64 || (contour>.282 && rng>.009){discard;}
            glyph=select(40.,41.,dot(n,u.right.xyz)>.0);
            val=1.421;ink=vec3f(.86,.954,1.);crafted=true;
        }
        if m==Patina||m==Filigree {val=1.26;ink=palette[m];crafted=true;}
        if m==Permafrost||m==Vein {
            ink=palette[m];val=.668+.39*abs(l);
            glyph=select(47.,92.,v.normal.x<0.);
            if m==Vein{glyph=select(124.,58.,rng>.64);}
        }
    }
    // Let the depth of the room decide which rows of shelves and rails
    // recede. The central object stays distinct from the opposite gallery.
    if !person&&!animal&&map<.51&&j<152 {
        if u.hall.x>.5{
            let hub=u.visitor.xyz;
            let radius=array<f32,4>(10.59,6.12,6.27,11.58)[rgn];
            let central=1.-smoothstep(radius,radius+1.62,length(p-hub));
            let fromHub=length(u.eye.xyz-hub);
            let depth=smoothstep(fromHub-7.,fromHub+19.,d);
            let dusk=array<vec3f,4>(vec3f(.14,.294,.652),vec3f(.026,.353,.302),
                    vec3f(.065,.188,.48),vec3f(.43,.116,.228));
            let cool=(1.-central)*depth*select(.73,.26,emissive||glint);
            if rgn!=3||j!=126 {
                ink=mix(ink,dusk[rgn],cool);
                val*=1.-.361*cool;
            }
            if central>.34&&d>11. {
                if m==Vellum||m==Rime||m==QuickSand||m==CrimsonSail||m==CanvasSail{
                    val*=1.27;glyph=density(.61+.301*rng);
                }
                if m==Filigree||m==Patina||m==Brass{
                    glyph=select(35.,64.,rng>.64);val*=1.26;
                }
                if m==Hourglass{ink=vec3f(.872,.999,1.);}
            }
        }else{
            if rgn==1{
                if m==Moss||m==Mud||m==Grass||m==Sprig||m==Sedge{
                    let tuft=noise(p.xz*.362);
                    ink*=vec3f(.652,1.05,.91);
                    ink+=vec3f(.121,.31,.196)*(1.-tuft);
                    val*=.757+.364*tuft;
                    if m==Moss&&tuft>.664{glyph=select(42.,120.,rng>.237);}
                }
                if m==Falls{
                    ink=vec3f(.373,.893,1.);val=1.05+.31*sin(p.x*8.6+p.y*1.96+t*4.3);
                    glyph=select(124.,35.,k>.632);
                }
                if m==Trunk||m==Bark{
                    ink*=vec3f(1.314,.992,.811);
                    val*=.973+.184*noise(p.xz*.711+p.y*.071);
                }
            }
            if rgn==0{
                if m==Snow||m==Track{
                    let band=smoothstep(9.,48.,d);
                    ink*=mix(vec3f(.842,.945,1.15),vec3f(.747,.822,1.16),band);
                }
                if m==Pine||m==Needle||m==Sprig {ink+=vec3f(.063,.149,.197);}
            }
            if (rgn==2||rgn==3)&&(m==Sand||m==Deck||m==Plank||m==Steps){
                ink*=select(vec3f(.921,.762,.713),vec3f(.944,.791,1.),rgn==3);
                val*=.943;
            }
        }
    }
    let radiant=m==Firefly||emissive||glint||m==Ice||m==Falls||m==Cap||m==Rose||m==Bloom||m==Honey||m==Wick;
    // 7-bit text plus separate emphasis bits for thin scenery and subjects.
    // A railing deserves coverage, but never the traveler's full ink halo.
    if isMate(j){
        if hash(floor(v.position.xy))>u.posture.z{discard;}
        glyph=density(.558+.35*rng+.134*l);
        ink=coatColor(m,tone);
        val=1.129+.33*l+.24*tone;
        if m==Iris||m==Jasper||m==Glaze||m==Brass{glyph=select(111.,64.,rng>.46);val=1.75;}
        if m==Soot{ink=vec3f(.064,.058,.144);}
    }
    if isFigure(j){
        if retractArc(j,p.y){discard;}
        ink=palette[m];
        val=1.11+.19*tone+.36*abs(l)+.17*u.parallax.y;
        glyph=density(.482+.234*rng+.184*abs(l));
        if m==ArcGem||m==AzureJewel{glyph=42.;val=2.49;}
        if m>=SunBrass&&m<=ClockBronze{glyph=select(47.,92.,n.x*n.y>0.);val+=.43;}
        if j<155{
            glyph=select(43.,42.,m==ArcGem||m==AzureJewel);
            val+=.21+.39*u.parallax.z;crafted=true;
        }
    }
    let subject=person||isFigure(j)||keeper(j)||animal||isMate(j)||j==191||(j>=24&&j<=27)||(j>=152&&j<155);
    let grain=hash(floor(v.position.xy*.5));
    let groundCut=surface&&abs(n.y)>.645&&d<46.&&original!=Peak&&original!=AlpineWall;
    if !subject&&map<.6&&groundCut {
        let ground=surfaceMark(p,n,m,ink*val,k,grain,bootMark);
        ink=ground.rgb;glyph=ground.w;val=1.;
    }
    if !subject&&map<.6&&u.hall.x<.5 {
        if (original==Peak||original==AlpineWall)&&rgn==0 {
            let hatch=mountain(p,n,rng,d,m==Snow);
            ink=hatch.rgb;val=1.;glyph=hatch.w;
        }else if !groundCut&&(m==Pine||m==Needle||m==Sprig||m==Grass||m==Fern||m==ShadeLeaf||m==Moss||m==Sedge){
            let leaf=canopyMark(p,n,ink*val,rng,k,d,rgn);
            ink=leaf.rgb;glyph=leaf.w;val=1.;
        }else if liquid {
            let ripple=wake(p,rng,k,ink*val,rgn);
            ink=ripple.rgb;glyph=ripple.w;val=1.;
        }else if m==Bark||m==Trunk||m==Timber||m==Brick||m==Clay||m==Stone||m==Cliff{
            let lum=dot(ink*val,vec3f(.263,.536,.201));
            let vertical=m==Trunk||m==Bark||m==Timber;
            let wood=noise((p.xz*.816+p.y*.033)*vec2f(2.72,.51));
            let rough=select(k,wood,vertical);
            let h=clamp(.175+.295*rough+.223*rng+.285*lum,0.,.999);
            glyph=cutMark(h,dot(u.right.xyz,n),rng);
            if vertical&&wood>.532{glyph=select(124.,73.,k>.73);}
            if !vertical&&fract(p.y*2.05)<.19{glyph=select(61.,95.,rough>.49);}
            val*=.591+.737*rough;
        }
        if !radiant&&!crafted{
            let depths=array<vec3f,4>(vec3f(.103,.17,.41),vec3f(.017,.232,.247),
                                     vec3f(.319,.148,.312),vec3f(.453,.171,.524));
            let haze=smoothstep(9.,select(83.,54.,rgn==1),d);
            let gain=select(.481,.21,original==Peak||original==AlpineWall);
            let screen=mix(vec3f(1.),vec3f(.929,.771,.965),lightPhase());
            ink=mix(ink*val,depths[rgn]*screen,haze*gain);
            val=1.-.17*haze;
        }
    }
    if map<.65&&u.hall.x>.5&&!subject{
        if m==Light||m==Beacon||m==Glow||glint{
            glyph=select(64.,35.,rng>.57);val*=1.26;
        }else if m==Vein||m==Permafrost||m==Glacial{
            ink+=vec3f(.019,.116,.214);val*=1.38;
            if rng>.524 {glyph=cutMark(.27+.442*rng+.188*k,n.x,grain);}
        }else if m==Timber||m==Trunk||m==Bark||m==Stone||m==Brick{
            let hatch=dot(ink*val,vec3f(.26,.572,.168));
            glyph=cutMark(.138+.322*grain+.23*k+.313*hatch,n.x,grain);
            val*=.798+.313*k;
        }else if m==Lazuli||m==Filigree||m==QuickSand||m==Brass{
            glyph=select(37.,35.,rng<.6);val*=1.36;
        }
    }
    if map<.65&&u.hall.x<.5 {
        // Keep the distant paths legible against the silhouettes behind
        // them. Ground lamps should be visible at regular walking scale.
        if m==Light||m==Beacon||m==Glow||m==Spore||m==Wick{
            let heat=max(ink.x,max(ink.y,ink.z));
            let halo=select(vec3f(1.6,.91,.227),ink/max(heat,.19),ink.y>ink.x||ink.z>ink.x);
            ink=mix(halo,vec3f(1.5,1.4,.718),.24*(1.-smoothstep(.39,1.,rng)));
            glyph=select(35.,64.,rng<.57);val=1.453;
        }else if m==Falls{
            ink=mix(ink,vec3f(.086,.863,1.106),.61);val*=1.34;
            if k>.326{glyph=select(73.,35.,rng>.61);}
        }else if m==Grass||m==Moss {
            ink*=select(vec3f(.644,.711,.791),vec3f(.964,.95,1.077),rgn!=1||u.slice.w>.5);
        }else if m==Mud||m==Steps||m==Deck||m==Track||m==Plank||m==Tile{
            let gleam=smoothstep(10.,34.,d);
            let pathColor=array<vec3f,4>(vec3f(.72,.847,1.36),vec3f(1.104,.697,.26),vec3f(1.274,.755,.331),vec3f(.915,.543,.625));
            if !subject{
                let lift=select(.15,.213,rgn==1||rgn==3);
                ink=mix(ink*val,pathColor[rgn],(.152*gleam+lift)*smoothstep(.021,.372,val));
                val=1.18+.105*gleam;
                if rng<.52&&d>13.{glyph=cutMark(.536+.19*k+.071*rng,n.x,k);}
            }
        }else if m==Brass||m==Copper||m==Silk||m==Flag||m==Sail||m==Petal{
            val*=1.37;
        }
    }
    if keeper(j){
        let facing=max(.0,dot(n,normalize(vec3f(-.492,.674,.456))));
        let k0=.47+.214*facing+.061*rng;
        ink=palette[m];
        val=1.098+.341*facing;
        glyph=cutMark(k0,n.x,rng);
        if m==Visor{ink=vec3f(.043,.027,.076);glyph=46.;}
        if m==Firefly||m==White{glyph=64.;val=1.883;}
        if m==Gilt||m==Fleece{glyph=select(42.,35.,rng<.71);val*=1.181;}
    }
    if m>=QuillRed&&m<=QuillGold{
        ink=palette[m];val=1.47;glyph=select(47.,92.,j==26);
    }
    if !subject&&!radiant&&u.weather.x>.001{ink=weatherInk(ink,d,rgn);}
    return vec4f(ink*val,glyph+select(0.,128.,radiant)+select(0.,256.,crafted)+select(0.,512.,subject));
}
@vertex fn screen(@builtin(vertex_index) i:u32)->@builtin(position) vec4f{
    return vec4f(array<vec2f,3>(vec2f(-1,-1),vec2f(3,-1),vec2f(-1,3))[i],0,1);
}
@vertex fn farPlane(@builtin(vertex_index) i:u32)->@builtin(position) vec4f{
    return vec4f(array<vec2f,3>(vec2f(-1,-1),vec2f(3,-1),vec2f(-1,3))[i],1,1);
}
@fragment fn sky(@builtin(position) px:vec4f)->@location(0) vec4f{
    let uv=px.xy/u.grid.xy-1.;
    let dir=normalize(u.ahead.xyz+u.right.xyz*uv.x/u.right.w-u.up.xyz*uv.y/u.up.w);
    let t=u.eye.w;
    let r=i32(u.scene.x);
    let map=u.scene.y;
    let h=dir.y;
    let st=vec2f(atan2(dir.x,-dir.z),asin(h));
    let random=hash(floor(st*vec2f(126,82)));
    let star=hash(floor(st*vec2f(216,164)));
    let skyInk=etchedNight(dir,st,t,random,star,r);
    var light=skyInk.rgb;
    var g=skyInk.w;
    if lightPhase()>.001{
        let alt=alternateCharacters(dir,r,random,star);
        light=mix(light,alt.rgb,lightPhase());
        if lightPhase()>.47{g=alt.w;}
    }
    return vec4f(light*(1.-map*.89)*(1.-u.star.z*.57),g);
}
@vertex fn mote(@builtin(vertex_index) i:u32)->Varying{
    let a=dust[i/6u];
    let xy=array<vec2f,6>(vec2f(-1,-1),vec2f(1,-1),vec2f(-1,1),vec2f(-1,1),vec2f(1,-1),vec2f(1,1))[i%6u];
    var q=project(a.xyz);
    let span=select(.652,1.04,i32(a.w)==Guide);
    q+=vec4f(xy*span*q.w/u.grid.xy,0,0);
    return Varying(q,a.xyz,vec3f(0),vec3f(a.w,0,0));
}
@fragment fn fleck(v:Varying)->@location(0) vec4f{
    let m=i32(v.data.x);
    let lum=fract(v.data.x)*1.31;
    var symbol=select(46.,42.,lum>.76);
    if m==Glow || m==Light{symbol=43.;}
    if m==Dawn{symbol=126.;}
    if m==Guide{return vec4f(.12,1.96,1.66,171.); }
    if lum<.161{discard;}
    return vec4f(palette[m]*lum,symbol);
}
@fragment fn resolveCells(@builtin(position) px:vec4f)->@location(0) vec4f{
    let cell=px.xy;
    let at=vec2i(cell)*2;
    var sum=vec3f(0);
    var best=vec4f(0);
    var score=-1.;
    for(var i=0;i<4;i++){
        let s=textureLoad(sceneTex,at+vec2i(i%2,i/2),0);
        let value=max(max(s.x,s.y),s.z)+.11*s.y+select(0.,.29,(u32(s.w)&128u)!=0u)+select(0.,.56,s.w>=256.)+select(0.,2.86,s.w>=512.);
        sum+=s.xyz;
        if value>score{score=value;best=s;}
    }
    let figure=best.w>=512.;
    var color=mix(sum*.25,best.rgb,select(.53,.886,figure||(u32(best.w)&128u)!=0u));
    var glyph=f32(u32(best.w)&127u);
    // Suppress one layer of background ink at a depth discontinuity. This
    // separates silhouettes made from equally bright glyphs without adding lines.
    // The near sample drives the contour. A single thin blade or rope
    // should keep its edge even when it crosses a corner of the cell.
    var z=.00001;
    for(var i=0;i<4;i++){
        z=max(z,1.-textureLoad(eyeDepth,at+vec2i(i%2,i/2),0));
    }
    let dim=vec2i(textureDimensions(eyeDepth))-1;
    var nearest=z;
    var outline=false;
    var contour=vec2f(0);
    var farthest=z;
    for(var i=0;i<4;i++){
        let delta=array<vec2i,4>(vec2i(-2,0),vec2i(2,0),vec2i(0,2),vec2i(0,-2))[i];
        let tap=clamp(at+delta,vec2i(0),dim);
        let depth=max(.00001,1.-textureLoad(eyeDepth,tap,0));
        nearest=max(nearest,depth);
        farthest=min(farthest,depth);
        contour+=vec2f(delta)*smoothstep(.084,.314,1.-depth/z);
        if textureLoad(sceneTex,tap,0).w>=512.{outline=true;}
    }
    if !figure {
        let map=1.-smoothstep(.06,.74,u.scene.y);
        let shade=smoothstep(.114,.43,nearest/z-1.)*map;
        color*=1.-select(.64,.796,z<.00018)*shade;
        let edge=smoothstep(.17,.58,1.-farthest/z)*map;
        if edge>.09&&(u32(best.w)&128u)==0u&&u.oriel.x<.34 {
            let q=abs(contour);
            let diagonal=select(47.,92.,contour.x*contour.y<0.);
            let stroke=select(select(diagonal,124.,q.x>q.y*2.2),61.,q.y>q.x*2.2);
            if edge>.51&&max(q.x,q.y)>.34{glyph=stroke;}
            let hue=color/max(.31,max(color.r,max(color.g,color.b)));
            color+=edge*(.196*hue+.128*color);
        }
    }
    // Spill lantern glow into nearby glyphs only. Gaps between glyphs stay black.
    var glow=vec3f(0);
    var average=vec3f(0);
    for(var i=0;i<24;i++){
        let a=f32(i)*2.39996;
        let radius=1.8+f32(i)*.36;
        let pos=at+vec2i(vec2f(cos(a),sin(a)*.67)*radius);
        let v=textureLoad(sceneTex,clamp(pos,vec2i(0),dim),0);
        average+=min(v.rgb,vec3f(1.03));
        if (u32(v.w)&128u)!=0u {
            glow+=v.rgb/(1.+radius*.23);
        }
    }
    if !figure&&u.scene.y<.57&&u.hall.x<.5{
        let delta=clamp(color-average/24.,vec3f(-.17),vec3f(.28));
        color+=delta*.497;
    }
    let foglight=glow*.258*(1.-u.scene.y);
    let lum=max(foglight.x,max(foglight.y,foglight.z));
    if !figure&&(u32(best.w)&128u)==0u {
        color+=min(foglight,vec3f(.61));
        if lum>.11 && glyph==46.{glyph=58.;}
        if lum>.28 && glyph==58.{glyph=43.;}
        if lum>.197&&max(max(foglight.x,foglight.y),foglight.z)==foglight.x{
            let flicker=hash(floor(cell));
            if flicker<.056+lum*.118{glyph=select(43.,42.,lum>.563);}
            color=mix(color,vec3f(1.27,.691,.194),.23*smoothstep(.282,.793,lum));
        }
    }
    if outline && !figure && (u32(best.w)&128u)==0u && u.scene.y<.38{color*=.219;}
    let vignette=1.-.41*dot(px.xy/u.grid.xy-.5,px.xy/u.grid.xy-.5);
    if !figure{color*=1.-u.oriel.x*.52;}
    let gamma=select(.93,.815,figure||u.scene.y>.41||u.hall.x>.5);
    let vibrant=pow(max(color,vec3f(0)),vec3f(gamma))*1.25;
    let peak=max(vibrant.r,max(vibrant.g,vibrant.b));
    return vec4f(vibrant*vignette/max(1.,peak*.796),glyph);
}
// Use the same font sampling in the isolated ASCII view and in the dissolve.
// There is no underlying color image in this pass. Empty glyph pixels stay dark.
fn glyphColor(cell:vec2f,resolved:vec4f)->vec3f{
    // Cap-height letters pack more closely than punctuation. Offsetting
    // the cap line keeps a long patch of snow from reading as ruled paper.
    let lower=resolved.w>=97.&&resolved.w<=122.;
    let tall=(resolved.w>=65.&&resolved.w<=90.)||resolved.w==35.||resolved.w==64.||resolved.w==37.;
    let y=select(fract(cell).y*24.,.91+fract(cell).y*20.64,tall);
    let tile=vec2f(resolved.w%16.,floor(resolved.w/16.))*vec2f(24,32);
    let pos=vec2f(fract(cell).x*16.,select(y,2.08+fract(cell).y*20.8,lower));
    let uv=(tile+4.+pos)/vec2f(384,256);
    let ink=textureSampleLevel(letters,smoothClamp,uv,0.);
    let thin=1.-smoothstep(8.,15.,u.grid.z);
    let stroke=min(1.,ink.r*1.19+ink.g*(.956+.188*thin));
    // A narrow cell can be only four display pixels wide on a phone.
    // Integrate the small marks before they disappear between samples.
    let footprint=16./max(1.,u.grid.z);
    let area=mix(ink.b,ink.a,smoothstep(2.,4.4,footprint));
    let coverage=mix(stroke,area,smoothstep(1.64,2.73,footprint));
    return vec3f(.007,.011,.023)+resolved.rgb*coverage*exp2(.67*u.shot.z);
}
@fragment fn ascii(@builtin(position) px:vec4f)->@location(0) vec4f{
    let cell=px.xy/u.grid.zw;
    return vec4f(glyphColor(cell,textureLoad(sceneTex,vec2i(cell),0)),1);
}

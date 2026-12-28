// Bones 184 through 191 are reserved for a single local landmark. Core and
// wing tips run at different phases so the silhouettes flex instead of scaling.
struct SightPose { p:vec3f,n:vec3f }
fn visitorPose(raw:vec3f,normal:vec3f,b:u32)->SightPose{
    var p=raw;
    var n=normal;
    let r=i32(u.scene.x);
    let t=u.motion.y;
    var pivot=vec3f(0.);
    var axis=vec3f(0.,1.,0.);
    var a=0.;
    let right=b==186u||b==188u;
    let side=select(-1.,1.,right);
    let wing=b>=186u&&b<=189u;
    if r==0{
        if b==185u{
            pivot=vec3f(0.,2.274,1.);
            a=-.56+.32*sin(t*.82)+.121*sin(t*1.93);
            let nod=.079*sin(t*1.162)+.251*pow(.5+.5*sin(t*.848),6.);
            p=spin(p-pivot,vec3f(1,0,0),nod)+pivot;
            n=spin(n,vec3f(1,0,0),nod);
        }
        if b==190u{
            pivot=vec3f(0.,1.574,-.926);
            a=.326*sin(t*3.2)*(.67+.32*sin(t*2.151));
        }
        let breath=smoothstep(.988,1.617,p.y);
        p.y+=.025*sin(t*2.078)*breath;
        p.x*=1.+.025*sin(t*2.078)*breath;
    }else if r==1{
        if wing {
            let rear=b>=188u;
            pivot=vec3f(.108*side,0.,0.);
            let beat=t*3.34-select(.04,.476,rear)-.24*abs(p.x);
            a=side*(.216+.811*sin(beat)+.101*sin(beat*2.));
            p.z+=select(0.,.47*sin(beat),rear)*smoothstep(1.14,3.3,-p.y);
        }
    }else if r==2{
        if wing {
            pivot=vec3f(.191*side,.141,0.);
            axis=vec3f(0.,0.,1.);
            let beat=t*2.736-.179*abs(p.x)+.128*p.z;
            let lift=.742+.244*cos(1.293*t);
            a=side*(.176+lift*.703*sin(beat));
            p.y+=.208*sin(beat+.914)*smoothstep(.6,2.,-p.z);
        }else if b==190u{
            pivot=vec3f(0.,0.,-1.03);
            axis=vec3f(1.,0.,0.);
            a=.228*sin(t*2.722+.25*p.z)-.234;
            p.x+=.187*sin(1.649*t+p.z)*smoothstep(1.,3.,-p.z);
        }else if b==185u{
            pivot=vec3f(0.,.128,.847);
            a=.216*sin(t*1.39);
        }
    }else{
        if wing {
            pivot=vec3f(side*1.18,-.71,2.25);
            axis=vec3f(0.,0.,1.);
            a=side*(.293*sin(1.13*t-.247*abs(p.x))+.133);
        }
        // Two successive waves move through the flexible caudal peduncle.
        let k=smoothstep(1.,8.,-p.z);
        let stroke=1.426*t+.272*p.z;
        if b==190u {
            p.y-=.32*abs(p.x)*sin(stroke+.33);
            p.y+=.39*abs(p.x);
            p.y+=.177*abs(p.x)*cos(t*.927)*sign(p.x);
        }
        p.y+=k*(1.073*sin(stroke)+.176*cos(2.*stroke));
        p.x+=.173*k*sin(stroke+.73);
        n=spin(n,vec3f(1,0,0),k*.29*cos(stroke));
    }
    p=spin(p-pivot,axis,a)+pivot;
    n=spin(n,axis,a);
    if r!=0{
        let roll=array<f32,4>(0.,.132*sin(t*.69),.14*sin(t*1.397),.097*sin(t*.72));
        let pitch=array<f32,4>(0.,.166+.093*cos(t*1.121),.108*sin(t*2.746),.084*sin(t*.81));
        p=spin(spin(p,vec3f(0,0,1),roll[r]),vec3f(1,0,0),pitch[r]);
        n=spin(spin(n,vec3f(0,0,1),roll[r]),vec3f(1,0,0),pitch[r]);
    }
    let pos=spin(p,vec3f(0,1,0),u.visitor.w)*u.motion.x;
    return SightPose(u.visitor.xyz+pos,spin(n,vec3f(0,1,0),u.visitor.w));
}
fn shineVisitor(base:vec3f,albedo:vec3f,p:vec3f,n:vec3f,view:vec3f,m:i32)->vec3f{
    let rim=pow(1.-abs(clamp(dot(view,n),-1.,1.)),2.);
    let shine=saturate1(dot(n,normalize(vec3f(-.46,.868,.42))));
    var col=base;
    let blaze=m==Honey||m==Ember;
    let blue=m==TealSilk||m==SeaGlass||m==Midnight;
    if blaze{
        let warmth=select(vec3f(1.89,.837,.106),vec3f(.72,.088,.014),m==Ember);
        col+=warmth*(.527+.597*rim+.38*shine);
    }else if m==Pearl{
        col+=vec3f(.346,.517,.716)*(.57+.72*rim+.311*shine);
    }else if blue{
        col+=vec3f(.007,.365,.574)*(.25+.89*rim+.38*shine);
        if m==SeaGlass{col+=vec3f(.0,.377,.28)*.71;}
    }else if m==Wick{col+=vec3f(2.3,1.452,.42);}
    if m!=Velvet{
        let gleam=dot(p-u.visitor.xyz,vec3f(.53,1.11,.48))-u.eye.w*.84;
        col+=albedo*pow(.5+.5*sin(gleam),14.)*.19;
        col+=vec3f(.537,.96,1.12)*(.163*rim+.58*(1.-u.motion.z));
    }
    return col;
}

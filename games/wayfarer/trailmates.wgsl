// The open maps use the free local range 160–183. Legs are solved as
// articulated chains in metric space, independently of the display filter.
fn isMate(j:i32)->bool{return u.slice.w>.5&&j>=160&&j<184;}
fn friendPose(raw:vec3f,normal:vec3f,b:u32)->SightPose{
    let sky=vec3f(0,1,0);let right=vec3f(1,0,0);let ahead=vec3f(0,0,1);
    let r=i32(u.scene.x);
    let t=u.eye.w;
    let stride=u.play.y;
    let phase=u.play.x;
    let run=u.play.z;
    let look=u.play.w;
    let bird=r==1;
    let hop=r==3;
    let longEar=select(.0,.54,hop);
    let beat=sin(phase*2.);
    let bob=select(.023*stride*beat,.193*max(0.,sin(phase))*stride,hop);
    let breath=.009*sin(t*2.92)*(1.-stride);
    let check=u.stance.x;
    let upper=u.stance.y;
    let greet=u.stance.z;
    let tilt=select(.0,-.209*sin(phase)*stride,hop)-.096*greet;
    let pivot=vec3f(.0,.464,0.);
    let uplift=bob+breath-.057*greet;
    var p=raw;
    var n=normal;
    if b>=164u&&b<176u&&!bird{
        let i=(b-164u)%4u;
        let signX=select(-1.,1.,(i&1u)==1u);
        let fore=i<2u;
        let phi=select(select(3.14159265,0.,fore)*.854+phase+select(0.,3.14159265,signX>0.),
                       phase+select(.21,2.081,fore),hop);
        let clearance=clamp(-sin(phi),0.,1.);
        let offset=cos(phi)*mix(.132,.2,run)*stride;
        let lift=clearance*stride*(.109+.059*run);
        let root=vec3f(signX*.123,.49,select(-.228,.243,fore));
        let joint=vec3f(signX*.134,.268,select(-.203,.191,fore));
        let ankle=vec3f(signX*.133,.109,select(-.327,.263,fore));
        let shoulder=pivot+spin(root-pivot,right,tilt)+sky*uplift;
        let landing=ankle+vec3f(.0,lift+select(0.,bob,hop)+u.pads[i],offset);
        let long=length(joint-root);
        let short=length(ankle-joint);
        let ray=landing-shoulder;
        let d=clamp(length(ray),.138,long+short-.00011);
        let dir=normalize(ray);
        let travel=(d*d+long*long-short*short)/(.2e1*d);
        let bend=sqrt(max(.0,long*long-travel*travel));
        let side=normalize(cross(right,dir))*select(-1.,1.,fore);
        let middle=shoulder+dir*travel+side*bend;
        let to=shoulder+dir*d;
        let upperBone=b<168u;
        let lowerBone=b>=168u&&b<172u;
        let baseAnchor=select(ankle,select(joint,root,upperBone),b<172u);
        let tip=select(ankle,joint,upperBone);
        let start=select(to,select(middle,shoulder,upperBone),b<172u);
        let finish=select(to,middle,upperBone);
        var a=-.45*lift;
        if upperBone||lowerBone{
            let before=tip-baseAnchor;
            let after=finish-start;
            a=atan2(before.y*after.z-before.z*after.y,dot(before.yz,after.yz));
        }
        p=spin(p-baseAnchor,right,a)+start;
        n=spin(n,right,a);
    }else{
        if b==176u{
            let root=vec3f(0,.482,-.284);
            let q=p-root;
            let swing=(.228+.22*stride)*sin(t*2.744+.518*length(q))+greet*.341*sin(t*11.)-.164*look;
            let tip=select(-.13*stride+.092*cos(t*2.346),.11*sin(t*2.915),r==2);
            p=spin(spin(q,sky,swing),right,tip)+root;
            n=spin(spin(n,sky,swing),right,tip);
        }
        if b==178u{
            let base=vec3f(0,.582,.513);
            let toss=.176*sin(t*3.864)+stride*.528*cos(phase);
            p=spin(p-base,ahead,toss)+base;n=spin(n,ahead,toss);
        }
        if (b>=161u&&b<=163u)||b==177u{
            let head=select(vec3f(0,.756,.359),vec3f(0,.489,.187),bird);
            if b==177u{
                let tick=fract(t*.263+f32(r)*.137);
                let blink=smoothstep(.006,.027,abs(tick-.41));
                p.y=head.y+.024+(p.y-head.y-.024)*(.056+.944*blink);
            }
            if b==162u||b==163u{
                let s=select(-1.,1.,b==163u);
                let root=head+vec3f(s*.132,.12,-.024);
                let pulse=exp(-59.*pow(abs(fract(.416*t+s*.147)-.36),2.));
                let flick=.231*pulse+.197*greet-.443*stride*(.44+longEar)+.096*sin(t*2.714+s);
                p=spin(p-root,right,flick)+root;
                n=spin(n,right,flick);
            }
            let neck=select(vec3f(0,.621,.282),vec3f(0,.424,.129),bird);
            let nod=select(.047*sin(t*2.3)+.041*beat*stride,.093*sin(t*4.17),bird)-upper+.286*check;
            let quirk=.096*sin(t*2.291)*(1.-stride)+.193*greet;
            p=neck+spin(spin(spin(p-neck,ahead,quirk),right,nod),sky,look);
            n=spin(spin(spin(n,ahead,quirk),right,nod),sky,look);
        }
        if bird&&b==164u{
            let joint=vec3f(0,.169,-.044);
            p=joint+spin(p-joint,right,u.stance.w*1.414);
            n=spin(n,right,u.stance.w*1.414);
        }
        if bird&&b>=180u{
            let s=select(-1.,1.,(b&1u)==1u);
            let root=vec3f(s*.126,.34,-.017);
            let elbow=root+vec3f(s*.223,0.,-.041);
            let beatY=phase;
            let span=u.stance.w;
            let fold=1.-span;
            if b>=182u{
                let extra=(.386*sin(beatY-1.088)-.14)*span*s;
                p=elbow+spin(p-elbow,ahead,extra);
                n=spin(n,ahead,extra);
            }
            let flap=(.938*sin(beatY)-.087)*s*span;
            let h=spin(p-root,ahead,flap);
            let f=spin(n,ahead,flap);
            // The wing tucks along the back. The wrist slides inwards and
            // the remiges move below the scapulars instead of clipping the tail.
            let localX=h.x*s;
            let edge=smoothstep(.046,.739,localX);
            let v=vec3f(s*(.043+h.y-.132*edge),h.z*.619+.069-.142*edge,.101-.813*localX+.33*h.z);
            let nf=vec3f(f.y*s,f.z*.949+f.x*.34*s,-f.x*s);
            p=root+mix(h,v,fold);
            n=normalize(mix(f,nf,fold)+vec3f(.0001));
        }
        p=pivot+spin(p-pivot,right,tilt)+sky*uplift;
        n=spin(n,right,tilt);
    }
    let h=u.companion.w;
    let pitch=u.posture.y;
    p=spin(p-pivot,right,pitch)+pivot;
    n=spin(n,right,pitch);
    let pos=rot(p.xz,h);
    let nn=rot(n.xz,h);
    return SightPose(u.companion.xyz+vec3f(pos.x,p.y,pos.y)*u.posture.x,vec3f(nn.x,n.y,nn.y));
}
fn coatColor(m:i32,tone:f32)->vec3f{
    if m==CatTail{
        if tone>1.868{return palette[Alabaster];}
        return select(palette[Soot],palette[Tangerine],fract(tone*2.66+.193)>.668);
    }
    if m!=CalicoHide{return palette[m];}
    if tone<.462{return palette[Alabaster];}
    return select(palette[Tangerine],palette[Soot],tone>.931);
}
fn companionShade(col:vec3f,p:vec3f,N:vec3f,rd:vec3f,m:i32,tone:f32)->vec3f{
    let pigment=coatColor(m,tone);
    let rimLight=pow(1.-clamp(-dot(rd,N),0.,1.),2.69);
    let warm=vec3f(1.,.767,.54);
    let fill=vec3f(.758,.808,.951);
    let lift=max(0.,dot(N,normalize(vec3f(.45,.81,.309))));
    let indirect=clamp(.54+.46*N.y,0.,1.);
    let key=mix(warm,vec3f(1.),.58);
    let body=pigment*pigment*(.284+.536*lift+.167*indirect);
    let edges=rimLight*mix(fill,key,lift)*pigment*.486;
    var result=col*.314+body*tone+edges;
    if m==Soot||m==Iris||m==Jasper||m==Glaze{
        let shine=pow(max(.0,dot(reflect(rd,N),normalize(vec3f(.26,.73,.28)))),26.);
        if m==Soot{result=body*.691+vec3f(.003,.004,.011);}
        if m==Iris||m==Jasper{result=body*1.386+pigment*.206;}
        if m==Glaze{return vec3f(2.81);}
        return result+vec3f(.553,.738,.856)*(.115*rimLight+.139*shine);
    }
    if m==Brass{return col*1.16+vec3f(.22,.082,.003);}
    if m==CalicoHide||m==CatTail{result=body*1.156+edges*.766;}
    if m==KingBlue||m==Marine{
        result=mix(result,body*vec3f(1.036,.71,.89)+edges+fill*.018,.611);
    }
    return result;
}

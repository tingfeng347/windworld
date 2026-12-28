// Parallax observatories. Exterior joints 152..159 are in the frame of
// the instrument. The puzzle itself uses perspective and actual geometry.
fn isFigure(j:i32)->bool{return j>=152&&j<160&&u.slice.w<.5&&u.hall.x<.5;}
fn figurePose(raw:vec3f,normal:vec3f,b:u32)->SightPose{
    let side=vec3f(1,0,0);
    let up=vec3f(0,1,0);
    let front=vec3f(0,0,1);
    let awake=u.parallax.y;
    let t=u.eye.w;
    let r=i32(u.scene.x);
    var p=raw*.0625;
    var n=normal;
    if b<=154u{
        let k=f32(b)-153.;
        let a=awake*(k*.818+.12*sin(t*.245+k)+.127*t);
        let push=awake*(-3.52-k*1.29);
        p=spin(p,front,a)+front*push;
        n=spin(n,front,a);
    }else{
        if r==0{
            let beat=sin(t*2.139+.43);
            if b==156u||b==157u{
                let s=select(-1.,1.,b==156u);
                let pin=vec3f(.346,.283,s*.46);
                let lift=select(.033,-.106,b==156u);
                let sweep=s*mix(.198,lift-.147*beat-.051*sin(t*2.139-.96*abs(p.z)),awake);
                let fan=select(-.361,-.228,b==156u);
                p=pin+spin(spin(p-pin,side,sweep),up,fan);
                n=spin(spin(n,side,sweep),up,fan);
            }
            if b==158u{
                let d=max(-p.x-1.4,0.);
                let k=t*3.91-d*1.56;
                p.y+=d*(.047*sin(k)-.112*(1.-awake));
                p.z+=.062*d*cos(k-.43);
            }
            let roll=-.493+.066*awake*cos(t*1.038);
            let yaw=-.719+.091*awake*sin(t*.729);
            p=spin(spin(p,side,roll),up,yaw);
            n=spin(spin(n,side,roll),up,yaw);
            p.x+=.736;
            p.y+=.14*awake*beat-.412;
        }
        if r==1{
            if b>=156u&&b<159u{
                let k=f32(b)-156.;
                let axis=normalize(vec3f(p.z+.001,0,-p.x));
                let pivot=vec3f(axis.z*(-.95+.312*k),-1.13+.196*k,axis.x*(.95-.312*k));
                let unfurl=smoothstep(.117*k,.736+.131*k,awake);
                let open=-(.85-.176*k)*(1.-unfurl)+.051*sin(t*1.24+k)*unfurl;
                p=pivot+spin(p-pivot,axis,open);n=spin(n,axis,open);
            }
            if b==159u{
                p.y-=1.87*(1.-awake)*smoothstep(-.42,2.17,p.y);
                p.y+=.177*sin(2.*t+p.y)*smoothstep(2.27,3.36,p.y);
            }
            let tilt=.148+.047*sin(t*.539);
            let a=t*.159;
            p=spin(spin(p,up,a),side,tilt);n=spin(spin(n,up,a),side,tilt);
        }
        if r==2{
            let swim=t*2.37;
            if b==156u||b==157u{
                let s=select(-1.,1.,b==157u);
                p.z+=s*max(.0,abs(p.z)-.63)*.24*sin(swim-p.y*1.32);
            }
            if b==158u{
                let pivot=vec3f(-.713,-2.319,.16);
                let flex=.194*sin(swim-.45)+.119*sin(swim-p.x*.87);
                p=pivot+spin(p-pivot,up,flex);n=spin(n,up,flex);
                p.y+=.147*max(.0,p.x+.69)*sin(swim-.649*p.x);
            }
            let yaw=-.245+.214*sin(.824*t);
            let bob=.114*sin(t*1.694)-.036;
            p=spin(spin(p,up,yaw),front,bob);
            n=spin(spin(n,up,yaw),front,bob);
            p.y+=.41*(1.-awake)+awake*(.54*sin(t*1.694)+.12*sin(3.388*t));
        }
        if r==3{
            if b==156u||b==157u{
                let s=select(-1.,1.,b==156u);
                let k=abs(p.z);
                let sweep=(.632*(1.-awake)+.184*sin(1.713*t-.32*k)*awake)*smoothstep(.26,5.8,k);
                p=spin(p,side,s*sweep);n=spin(n,side,s*sweep);
            }
            if b>=158u{
                let d=max(0.,-p.x-2.08);
                p.y+=d*(.094*sin(2.537*t-d*1.18)-.148*(1.-awake)-.186);
                p.z+=d*(.596+.127*cos(2.61*t-d*.838));
            }
            let yaw=-1.04+.104*sin(.784*t);
            let roll=.047+.113*cos(t*.87);
            let nod=.243+.128*sin(t*1.62);
            p=spin(spin(spin(p,side,roll),front,nod),up,yaw);
            n=spin(spin(spin(n,side,roll),front,nod),up,yaw);
            p.y+=.374*sin(1.713*t)+.696;
            p.x+=.537;
        }
        p*=.753+.247*awake;
        p.y+=.179*sin(t*1.152+.62);
    }
    p=spin(spin(p,side,-u.parallax.x),up,u.court.w);
    n=spin(spin(n,side,-u.parallax.x),up,u.court.w);
    return SightPose(p+u.court.xyz,n);
}
fn retractArc(j:i32,y:f32)->bool{
    return j<155&&isFigure(j)&&y<u.court.y-10.27+u.parallax.y*(10.27+1.737*(f32(j)-153.));
}
// Bright enamel, fine gilt and translucent paper. Preserve small folds
// in shade by tinting the underside with reflected skylight.
fn figureEnamel(col:vec3f,p:vec3f,n:vec3f,dir:vec3f,m:i32,j:i32,y:f32)->vec3f{
    let hue=toLight(palette[m])*y;
    let wake=u.parallax.y;
    let edge=1.-saturate1(-dot(dir,n));
    let key=normalize(vec3f(.469,.769,.523));
    let gleam=reflect(dir,n);
    let rim=square(edge);
    let lit=.5+.5*dot(n,key);
    let flash=pow(saturate1(dot(gleam,key)),33.);
    let gold=vec3f(1.,.558,.147);
    if m==ArcGem||m==AzureJewel{
        return hue*(1.41+.43*sin(u.eye.w*1.47+p.y)+1.183*wake+1.31*u.parallax.z)+.41*rim;
    }
    if m>=SunBrass&&m<=ClockBronze{
        let sheen=.5+.5*sin(gleam.y*6.78+1.46);
        let bright=select(.0,.372+u.parallax.z*.91,j<155);
        let polish=hue*(.39+.53*lit+.092*wake+.823*square(sheen)+bright);
        return mix(col,polish,.844)+hue*rim*.37+vec3f(1.,.85,.64)*flash*1.917;
    }
    let light=mix(vec3f(.369,.505,.796),vec3f(1.24,1.082,.976),lit);
    var paper=hue*light*(.714+.26*wake)+hue*rim*(.41+.37*wake);
    paper+=hue*flash*.372;
    if m==RedSilk||m==Hibiscus{paper+=hue*(.42+.286*lit);}
    if u.scene.x==1.{
        let v=p-u.court.xyz;
        let glow=exp(-.117*dot(v,v));
        if (m>=Hibiscus&&m<=MintGlass)||m==ScalePearl{
            let goldTint=mix(vec3f(.471,.146,.131),vec3f(1.68,.747,.151),wake);
            paper+=hue*(.096+.47*rim)+goldTint*glow*(.68+dot(hue,vec3f(.188)));
        }
    }
    if m>=KoiRed&&m<=FinRose{
        let glint=pow(saturate1(dot(gleam,normalize(vec3f(-.188,.151,.911)))),11.);
        paper+=hue*(.067+.17*lit+.42*flash+.636*rim)+vec3f(1.,.65,.37)*glint*.44;
        let glaze=mix(vec3f(.93,.391,.466),vec3f(1.,.816,.57),lit);
        return col*.302+paper*glaze*.921;
    }
    if m>=Prussian&&m<=StarSilk{
        paper+=hue*(.13+.481*rim)+vec3f(.061,.109,.244)*rim;
        return col*.293+paper*.94;
    }
    return col*.47+paper*.746;
}

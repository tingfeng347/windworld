// Printable ASCII marks only. Use upright strokes on the silhouettes,
// hatching on paths and narrow marks on slopes. The light level controls
// coverage separately from colour, like a second pass of the same ink.
fn cutMark(amount:f32,lean:f32,grain:f32)->f32{
    let slash=select(92.,47.,lean>0.);
    let thin=select(39.,58.,grain>.42);
    let thick=select(78.,77.,grain>.38);
    let marks=array<f32,12>(46.,thin,105.,108.,slash,124.,89.,88.,37.,thick,35.,64.);
    return marks[i32(clamp(amount*12.,0.,11.))];
}
fn mountain(p:vec3f,n:vec3f,flake:f32,d:f32,snow:bool)->vec4f{
    let align=dot(u.right.xyz,n);
    let axis=p.xz+vec2f(.29,-.18)*p.y;
    let shelf=noise(.112*axis)+.35*(flake-.5);
    let lip=.5+.5*dot(n,normalize(vec3f(-.833,.367,-.26)));
    let wind=octave(vec2f(axis.x*.44+axis.y*.263,p.y*.063)+.66*shelf);
    let face=smoothstep(.34,.68,.492*lip+.391*wind+.17*shelf);
    let coat=smoothstep(.215,.93,abs(n.y)*.594+select(.0,.321,snow)+.372*shelf+.192*wind);
    let dark=mix(vec3f(.032,.046,.165),vec3f(.178,.245,.566),face);
    let cold=mix(vec3f(.269,.388,.719),vec3f(1.084,1.143,1.39),.621*face+.219*lip+.17*wind);
    var color=mix(dark,cold,coat);
    color+=vec3f(.064,.106,.181)*pow(1.-abs(dot(n,normalize(p-u.eye.xyz))),3.);
    let band=smoothstep(46.,192.,d);
    color=mix(color,vec3f(.201,.287,.608),band*.276);
    let depth=.46*coat+.197*face+.293*flake+.116*wind+.089;
    var mark=cutMark(depth,align,flake);
    if flake<.37&&coat<.626{mark=select(47.,92.,align>0.);}
    if lightPhase()>.001{color=mix(color,color*vec3f(1.46,1.147,.961)+vec3f(.083,.08,.12)*lip,lightPhase());}
    return vec4f(color,mark);
}
fn surfaceMark(p:vec3f,n:vec3f,m:i32,ink:vec3f,k:f32,jitter:f32,track:f32)->vec4f{
    let tone=clamp(dot(ink,vec3f(.225,.576,.199)),.0,1.);
    let key=noise(p.xz*.617);
    let crown=octave(p.xz*.207);
    let pool=.06+.275*key+.094*k+.267*jitter+.299*tone-.38*track;
    let lean=n.x+.138*key-.069;
    var glyph=0.;
    var color=ink;
    if m==Snow||m==Track {
        let frost=mix(vec3f(.712,.798,1.07),vec3f(1.,1.,1.06),crown);
        let scatter=clamp(.632*pool+.163*key+.147*crown+.255*jitter-.05,0.,.999);
        color=ink*frost*(.67+.56*key+.224*(crown-.5));
        let rune=array<f32,16>(46,39,46,58,105,39,105,58,43,120,89,42,37,35,77,64);
        glyph=rune[i32(scatter*16.)];
        if key<.42&&jitter<.3{glyph=select(47.,92.,lean>0.);}
    }else if m==Grass||m==Moss{
        let top=clamp(.533*pool+.24*crown+.23*jitter,0.,.999);
        let slash=select(47.,92.,lean>0.);
        let grass=array<f32,12>(46.,44.,39.,58.,slash,105.,slash,118.,89.,87.,37.,35.);
        glyph=grass[i32(top*12.)];
        color=ink*mix(vec3f(.196,.308,.374),vec3f(1.089,.938,.656),smoothstep(.231,.773,crown+.23*key-.114));
    }else{
        let angle=.29*sin(p.z*.8+p.x*.37)+p.z*.19;
        let strokes=select(47.,92.,fract(angle)>.5);
        let hatching=array<f32,14>(46.,46.,39.,58.,58.,105.,strokes,43.,61.,strokes,120.,37.,35.,77.);
        let scale=select(.022,.177,m==Mud||m==Sand);
        let tide=sin(angle*13.+crown*5.);
        glyph=hatching[i32(clamp(14.*(pool+scale*.51+scale*.31*tide),0.,13.))];
        color*=.789+.294*key+.11*(crown-.5)+scale*.27*tide;
    }
    if track>.36 {glyph=58.;color*=.23;}
    return vec4f(color,glyph);
}
// A distant canopy is a dark mass with a cut edge, while single leaves
// pick up the local lamp and sky. Cluster needles along the branch.
fn canopyMark(p:vec3f,n:vec3f,color:vec3f,rng:f32,k:f32,d:f32,r:i32)->vec4f{
    let tip=noise(p.xz*.459+p.y*.185);
    let vein=dot(u.right.xyz,n);
    let tone=dot(color,vec3f(.239,.561,.20));
    let blade=clamp(.056+.293*rng+.279*tip+.146*max(0.,n.y)+.33*tone+.174*(k-.5),0.,.999);
    let slash=select(47.,92.,vein>0.);
    let alphabet=array<f32,12>(46.,44.,39.,slash,105.,slash,118.,89.,86.,87.,37.,77.);
    var leaf=color*mix(vec3f(.221,.45,.567),vec3f(1.15,1.079,.926),smoothstep(.162,.845,tip+.121*n.y));
    if r==0 {leaf*=vec3f(.56,.704,.90);}
    if r==1 {leaf+=vec3f(.0,.048,.057)*smoothstep(19.,64.,d);}
    return vec4f(leaf,alphabet[i32(blade*12.)]);
}
fn wake(p:vec3f,rng:f32,k:f32,ink:vec3f,region:i32)->vec4f{
    let t=u.eye.w;
    let along=dot(p.xz,u.ahead.xz);
    let across=dot(p.xz,u.right.xz);
    let wave=.5+.5*sin(along*6.8+sin(across*2.39+t*.76)+t*1.54+sin(across*.92+along));
    let curl=noise(p.xz*vec2f(1.23,2.78)+t*.129);
    let glint=smoothstep(.62,.93,wave*.53+.236*curl+.189*k+.16*rng);
    let skim=select(45.,126.,wave>.4);
    let alphabet=array<f32,10>(46.,46.,39.,58.,45.,skim,126.,61.,43.,42.);
    let draw=alphabet[i32(clamp((.06+.312*wave+.211*k+.263*rng+.242*glint)*10.,0.,9.))];
    let specular=array<vec3f,4>(vec3f(.21,.55,.99),vec3f(.141,.812,.798),
                               vec3f(.23,.923,.895),vec3f(.989,.434,.521));
    let glimmer=specular[region]*(.44+.49*curl)*glint*glint;
    let color=ink*(.52+.57*curl+.131*wave)+glimmer;
    return vec4f(color,draw);
}

// Slightly different alphabets for each horizon. Put stars in angular
// space so a star stays in the same sky direction during an orbit.
fn etchedNight(dir:vec3f,st:vec2f,t:f32,random:f32,star:f32,r:i32)->vec4f{
    let h=dir.y;
    var light=vec3f(.0);
    var g=46.;
    let dusk=noise(st*vec2f(4.6,9.1)-.014*t);
    let mist=noise(st*vec2f(9.,32.)+dusk*.8+t*vec2f(.013,.0));
    let grain=hash(floor(st*vec2f(246.,133.)));
    if r==0 {
        let x=st.x+.15*sin(st.x*3.17+t*.094)+.043*sin(7.33*st.x-t*.064);
        let axis=.275+.071*sin(5.*x+.116*t)+.063*cos(9.*x+.084*t)+.081*(dusk-.5);
        let ridge=h-axis;
        let streak=noise(vec2f(st.x*77.+h*4.6-.124*t,h*3.1));
        let fold=exp(-abs(ridge)*32.)+.62*exp(-abs(ridge-.094)*55.);
        let curtain=smoothstep(-.029,.017,ridge)*exp(-max(0.,ridge)*10.5);
        let band=(.83*fold+.94*curtain)*(.31+.71*dusk)*(.37+.93*streak);
        let hue=mix(vec3f(.021,.94,.453),vec3f(.098,.274,.81),smoothstep(.022,.131,ridge));
        light+=hue*band*(.67+.499*random)+vec3f(.114,.141,.358)*mist*exp(-abs(h-.11)*5.4);
        if band>.084{
            let atlas=array<f32,10>(46,39,58,105,33,124,108,43,89,37);
            g=atlas[i32(clamp((band*.86+.253*grain)*10.,.0,9.))];
        }
        let moon=length(dir-normalize(vec3f(-.477,.303,-1)));
        light+=vec3f(.297,.41,.96)*exp(-max(moon-.045,.0)*36.);
        if moon<.099&&grain>.36{g=select(58.,43.,moon<.066);}
        if moon<.053{
            g=cutMark(.67+.31*grain,.1,grain);
            light=vec3f(.923,.962,1.24)*(1.39-.27*noise(st*85.));
        }
    }else if r==1 {
        let shafts=pow(noise(vec2f(st.x*21.+h*4.+t*.05,h*2.)),4.);
        light+=vec3f(.052,.469,.516)*shafts;
        if shafts>.22{g=select(105.,124.,random>.5);}
    }else if r==2 {
        let center=normalize(vec3f(.53,.35,-1));
        let dist=length(dir-center);
        let halo=exp(-max(.0,dist-.06)*14.);
        light+=vec3f(.823,.331,.182)*exp(-abs(h)*7.)*(.3+random*.7);
        light+=vec3f(.674,.161,.375)*exp(-abs(h-.167)*6.41)*mist;
        light+=vec3f(.392,.179,.055)*halo;
        if mist>.58&&h<.31{g=select(39.,58.,random>.77);}
        if dist<.108&&length(dir-center+vec3f(.043,-.033,.0))>.108{
            light=vec3f(1.3,1.08,.59);g=cutMark(.65+.323*random,1.,grain);
        }
    }else{
        let sun=normalize(select(vec3f(-.295,.186,-1),vec3f(.389,.106,-1),u.hall.x>.5));
        let disc=length(dir-sun);
        let corona=exp(-max(0.,disc-.071)*7.66);
        let cloud=octave(vec2f(st.x*3.91+t*.014,h*11.8+sin(st.x*6.16)*.54));
        let belt=.32+.43*dusk+.249*mist+.238*cloud;
        let bank=smoothstep(.548,.84,belt-.493*(h-.178));
        let bottom=1.-smoothstep(.024,.298,h);
        let waves=.142+.048*sin(st.x*8.43+.1*t)+.071*sin(st.x*3.46+.54);
        let edge=exp(-abs(h-waves-.099*(mist-.5))*24.);
        let plumes=(.451+.549*cloud)*bank;
        let shade=mix(vec3f(.211,.104,.553),vec3f(.939,.219,.531),.95*dusk);
        let lit=mix(shade,vec3f(1.,.52,.711),clamp(.841*edge+.479*corona,0.,1.));
        let col=lit*(.115+.373*bottom+.691*plumes+.59*edge+.16*corona);
        let duskBand=1.-.572*exp(-abs(disc-.121)*15.);
        light=col*(.511+.558*grain)*duskBand*exp(-max(h-.29,.0)*5.38);
        let line=clamp(.493*plumes+.297*edge+.131*mist+.274*grain+.118*bottom-.619*max(h-.24,.0),.0,.999);
        let cloudMark=array<f32,12>(46,46,39,58,105,126,43,120,89,42,37,35);
        g=cloudMark[i32(12.*line)];
        if disc<.119 {
            if h>.147||fract(h*41.)>.13 {
                g=cutMark(.615+.31*random+.142*mist,.5,random);
                light=mix(vec3f(1.216,.305,.456),vec3f(1.264,.806,.771),smoothstep(.068,.303,h));
            }
        }
    }
    if h>.015&&star>.994&&max(max(light.x,light.y),light.z)<.72 {
        let twinkle=.754+.291*sin(2.83*t+random*15.);
        light+=mix(vec3f(.664,.821,1.),vec3f(.992,.647,.478),grain*grain)*twinkle;
        g=select(46.,select(43.,42.,random>.86),star>.99841);
    }
    return vec4f(light,g);
}

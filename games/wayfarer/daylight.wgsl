// Palettes are in linear light. Change the illumination, reflection field,
// distance fog and moving clouds together, before the photographic response.
const secondHorizon=array<vec3f,4>(vec3f(.91,.368,.184),vec3f(.38,.67,.494),
    vec3f(.037,.068,.216),vec3f(.568,.841,1.19));
const secondUpper=array<vec3f,4>(vec3f(.187,.246,.569),vec3f(.073,.338,.374),
    vec3f(.002,.004,.034),vec3f(.044,.342,.882));
const secondKey=array<vec3f,4>(vec3f(1.119,.698,.319),vec3f(1.163,.971,.563),
    vec3f(.089,.154,.422),vec3f(1.129,1.087,.916));
const secondBounce=array<vec3f,4>(vec3f(.229,.218,.342),vec3f(.129,.257,.156),
    vec3f(.032,.065,.208),vec3f(.198,.344,.566));
fn skyAlternate(rd:vec3f,r:i32)->vec3f{
    if u.slice.w>.5&&r==2{
        return mix(vec3f(1.34,.883,.521),vec3f(.112,.416,.923),smoothstep(.04,.74,rd.y));
    }
    return mix(secondHorizon[r],secondUpper[r],smoothstep(-.12,.62,rd.y));
}
fn alternateDistance(p:vec3f,dir:vec3f,r:i32)->vec3f{
    let low=clamp((18.-p.y)/32.,0.,1.);
    if r==0{return mix(vec3f(.419,.211,.253),vec3f(.769,.352,.184),low);}
    if r==1{return mix(vec3f(.093,.194,.131),vec3f(.194,.344,.279),low);}
    if u.slice.w>.5&&r==2{return mix(vec3f(.742,.485,.342),vec3f(.592,.297,.139),low);}
    if r==2{return mix(vec3f(.032,.038,.111),vec3f(.021,.083,.117),low);}
    return mix(vec3f(.176,.442,.818),vec3f(.546,.788,1.09),low);
}
// Sample the same meridian on either side of the longitude seam.
fn cloudBank(rd:vec3f,t:f32,r:i32)->vec3f{
    let h=rd.y;
    let along=(u.eye.xz+rd.xz*(124.-u.eye.y*.34)/max(.097,abs(h)+.064))*.00144;
    let n1=sampleTile(along+vec2f(.0017*t,t*.00056)).x;
    let n2=sampleTile(along*2.41+.163*n1-.001*t).x;
    let n3=sampleTile(along*7.3+.117*n2).x;
    let field=n1*.57+n2*.32+n3*.11;
    var col=skyAlternate(rd,r);
    if r==0{
        let sun=normalize(vec3f(-.464,.281,-1.));
        let d=distance(rd,sun);
        let g=exp(-3.816*d);
        col+=vec3f(1.203,.674,.196)*g;
        let edge=smoothstep(.07,.28,h);
        let veil=smoothstep(.41,.766,field)*edge;
        col=mix(col,mix(vec3f(.944,.447,.331),vec3f(1.223,.842,.659),n2),veil*.72);
        col+=vec3f(7.4,4.13,1.08)*(1.-smoothstep(.061,.064,d))+.545*exp(-21.*d);
        col+=vec3f(.437,.126,.052)*exp(-14.*abs(h-.15));
    }else if r==1{
        let ray=normalize(vec3f(.38,.781,-.651));
        let light=pow(max(0.,dot(rd,ray)),4.);
        col+=vec3f(.99,.972,.563)*(.19+.97*light)*(.47+.67*n1);
        col=mix(col,vec3f(.449,.682,.502),exp(-14.*abs(h)));
    }else if r==2&&u.slice.w>.5{
        let rays=distance(rd,normalize(vec3f(-.37,.57,-.91)));
        let veil=smoothstep(.465,.72,field)*smoothstep(.08,.61,h);
        col=mix(col,mix(vec3f(1.07,.723,.524),vec3f(1.52,1.267,.946),n1),veil*.81);
        col+=vec3f(1.32,.739,.328)*(.89*exp(-rays*3.15)+6.2*(1.-smoothstep(.056,.059,rays)));
    }else if r==2{
        let plane=rd.y-.22-.43*rd.x-.091*rd.z;
        let tube=exp(-4.8*abs(plane));
        let w=rd.xy*.521+rd.zz*vec2f(.043,.171);
        let n=sampleTile(w).x*.57+sampleTile(w*4.97).x*.29+sampleTile(w*19.4).x*.14;
        let dust=mix(vec3f(.116,.231,.746),vec3f(.596,.173,.496),smoothstep(.42,.782,n));
        col+=dust*square(tube)*smoothstep(.22,.79,n)*.49;
        col+=(.931*stars(rd,114.)+stars(rd,213.)*(.81+1.9*tube))*smoothstep(.015,.341,h);
        let moon=distance(rd,normalize(vec3f(.51,.397,-.89)));
        col+=vec3f(.76,.911,1.)*(1.93*(1.-smoothstep(.06,.061,moon))+.31*exp(-moon*11.));
    }else{
        let sun=normalize(vec3f(-.385,.569,-.917));
        let ds=distance(rd,sun);
        let cloud=smoothstep(.507,.634,field+.071*sin(rd.z*3.+rd.x))*smoothstep(.016,.13,h);
        let edge=smoothstep(.46,.621,field)*.763;
        let body=mix(vec3f(.478,.727,1.),vec3f(1.61,1.656,1.641),edge);
        col=mix(col,body,cloud*.893);
        col+=vec3f(1.15,1.007,.698)*(.507*exp(-4.343*ds)+5.77*(1.-smoothstep(.049,.051,ds)));
        let sea=mix(vec3f(.147,.391,.815),vec3f(.876,1.024,1.36),smoothstep(.316,.661,field));
        col=mix(sea,col,smoothstep(-.211,.018,h));
    }
    return col;
}
fn alternateCharacters(dir:vec3f,r:i32,seed:f32,g:f32)->vec4f{
    var ink=vec3f(0.);
    var mark=46.;
    let h=dir.y;
    let uv=dir.xz/(.28+abs(h))*.93;
    let n=octave(uv+u.eye.w*.021);
    if r==0{
        let d=distance(dir,normalize(vec3f(-.464,.281,-1.)));
        ink=vec3f(.98,.454,.191)*(.584*exp(-abs(h-.11)*3.9)+.512*exp(-d*4.21));
        if h>.17{ink+=vec3f(.42,.14,.24)*n;}
        if d<.076{ink=vec3f(1.257,.936,.412);mark=density(.487+seed*.49);}
        else if n>.607&&h>.056{mark=select(45.,126.,seed>.74);}
    }else if r==1{
        let ray=pow(max(0.,dot(dir,normalize(vec3f(.38,.781,-.651)))),3.);
        ink=vec3f(.643,.964,.384)*(.231+.74*ray)*n;
        if seed>.74{mark=124.;}
    }else if r==2&&u.slice.w>.5{
        let sun=distance(dir,normalize(vec3f(-.37,.57,-.91)));
        ink=mix(vec3f(.82,.511,.264),vec3f(.12,.362,.86),smoothstep(.08,.71,h))*(.534+.274*n);
        if n>.526{ink+=vec3f(.428,.23,.102)*n;mark=select(45.,126.,seed>.61);}
        if sun<.072{ink=vec3f(1.28,.883,.424);mark=density(.56+.33*seed);}
    }else if r==2{
        let band=exp(-10.*abs(h-.22-.43*dir.x-.091*dir.z));
        ink=vec3f(.178,.316,.934)*band*(.31+.74*seed);
        if h>0.&&(g>.981||(seed>.978&&band>.25)){
            ink=vec3f(.717,.88,1.084);mark=select(46.,43.,g>.996);
        }
        if distance(dir,normalize(vec3f(.51,.397,-.89)))<.074{
            ink=vec3f(.73,.874,1.128);mark=density(.473+.467*seed);
        }
    }else{
        ink=mix(vec3f(.053,.227,.603),vec3f(.214,.731,.854),n)*(.41+.35*seed);
        if n>.57||h<.16{
            mark=select(46.,126.,seed>.718);
            ink+=vec3f(.111,.154,.125)*n;
        }
        if distance(dir,normalize(vec3f(-.385,.569,-.917)))<.065{
            mark=density(.48+.372*seed);ink=vec3f(1.,1.,.796);
        }
    }
    return vec4f(ink,mark);
}

// Contact shadows for objects smaller than a shadow-map texel. Evaluate
// the relative offsets in the same frame as the C++ furniture and handles.
fn contact(q:vec2f,r:vec2f)->f32{
    let d=q/r;
    return exp(-dot(d,d));
}
// Sun through the two openings on the western side of the tower. Project
// onto the curved plaster with the same aperture angles as the masonry.
fn westWindow(q:vec2f,y:f32,spindle:vec2f,facing:vec3f)->vec3f{
    let ray=normalize(vec2f(-.815,.496));
    let along=dot(q,ray);
    let run=max(0.,sqrt(max(0.,along*along+27.29-dot(q,q)))-along);
    let rise=mix(.628,.354,lightPhase());
    let hit=q+ray*run;
    let sunY=y+run*rise;
    let blur=.034+.033*run;
    let wide=smoothstep(.00,blur,min(sunY-.95,5.31-sunY));
    let reveal=smoothstep(0.,blur,min(-2.284-hit.x,hit.y-.63));
    let height=smoothstep(0.,blur,min(sunY-.19,3.5-sunY));
    let door=smoothstep(0.,blur,min(hit.y-4.5,1.636-abs(hit.x)));
    var area=wide*reveal+height*door;
    if area<.0001{return vec3f(0.);}
    // The spindle and the turning stone cast a narrow and a broad shadow.
    let distance=-dot(spindle,ray);
    let gap=length(spindle+ray*distance);
    if distance>0.&&distance<run {
        let fade=.04+.026*distance;
        let shadow=smoothstep(.201-fade,.203+fade,gap);
        let stone=smoothstep(1.33-fade,1.34+fade,gap);
        let above=smoothstep(1.46,1.649,y+distance*rise);
        area*=shadow*mix(stone,1.,above);
    }
    let incidence=max(0.,dot(facing,normalize(vec3f(ray.x,rise,ray.y))));
    return mix(vec3f(1.,.795,.506),vec3f(1.22,.639,.216),lightPhase())*area*(.167+1.074*incidence);
}
fn finishShelter(color:vec3f,p:vec3f,N:vec3f,rd:vec3f,base:vec3f,m:i32,r:i32,j:i32,
                fresnel:f32,grain:f32,person:bool)->vec3f{
    let room=u.finds[0];
    let here=rot(p.xz-room.xz,-room.w);
    let h=p.y-room.y;
    let d=abs(here)-u.slice.xy;
    var wallDistance=max(d.x,d.y);
    if r==1||r==3{wallDistance=(length(here/u.slice.xy)-1.)*min(u.slice.x,u.slice.y);}
    let outside=max(wallDistance,max(h-5.9,-.41-h));
    if outside>1.12{return color;}
    let influence=1.-smoothstep(-.27,1.11,outside);
    let work=u.finds[1];
    let at=rot(p.xz-work.xz,-room.w);
    let localH=p.y-work.y;
    let clock=u.eye.w;
    let ndv=clamp(-dot(rd,N),0.,1.);
    let normal=rot(N.xz,-room.w);
    let wallDist=-wallDistance;
    var col=color;
    let front=smoothstep(-3.7,4.8,here.y);
    let angle=clamp(normal.y+.35*N.y,0.,1.);
    let bounce=vec3f(.84,.568,.326)*(.088+.149*front);
    let window=array<vec3f,4>(vec3f(.65,.722,1.),vec3f(.909,1.,.628),
        vec3f(1.,.771,.492),vec3f(1.,.732,.425))[r];
    col=col*(.838+.152*front)+base*(bounce+window*(angle*front*.42));
    let isLamp=m==Light||m==Glow||m==Spore||m==Wick||m==Candle;
    if !isLamp&&!person{
        let corner=1.-.42*exp(-abs(wallDist)*2.4)*exp(-max(h-.08,0.)*.51);
        col*=corner*(1.-.22*exp(-abs(h-.062)*8.)*(1.-abs(N.y)));
        if m==Jade||m==Porcelain||m==Brass||m==Patina||m==Enamel||m==Lacquer||m==Amber||m==Lapis{
            // Two warm overhead sources and one broad opening show up on
            // a glazed pot even when the window is behind the viewer.
            let bounceDir=reflect(rd,N);
            let mirrored=rot(bounceDir.xz,-room.w);
            let pane=vec3f(mirrored.x,bounceDir.y,mirrored.y);
            let longEdge=1.-smoothstep(.04,.27,abs(pane.y-.23));
            let windowShape=longEdge*(1.-smoothstep(.12,.67,abs(mirrored.x-.24)));
            let glossy=m==Jade||m==Lacquer||m==Porcelain||m==Enamel;
            let hotspot=pow(max(0.,dot(pane,normalize(vec3f(.36,.74,.49)))),82.);
            let soft=pow(max(0.,dot(pane,normalize(vec3f(-.64,.62,-.12)))),21.);
            let shine=vec3f(1.,.739,.46)*(1.16*hotspot+.31*soft);
            let coating=mix(base*.682+vec3f(.14),vec3f(.936),select(.181,.79,glossy));
            col*=.79+.36*grain;
            col+=coating*(shine+window*(windowShape*.425+.352*fresnel));
        }
        if m==Letter{col=color*(.67+.15*grain)+vec3f(.13,.08,.04)*front;}
    }
    if r==0{
        let flame=vec3f(here.x+2.698,h-1.233,here.y+2.807);
        let power=1.+.126*sin(clock*5.684)+.093*cos(clock*13.23)+.075*sin(clock*17.1);
        let glow=power*5.3/(.73+dot(flame,flame));
        let face=clamp(-dot(normalize(flame+.01),vec3f(normal.x,N.y,normal.y)),0.,1.);
        col+=base*vec3f(1.,.403,.09)*glow*(.14+.861*face);
        if j==30{
            let altitude=smoothstep(.68,1.83,h);
            col=mix(vec3f(3.9,1.53,.116),vec3f(1.761,.284,.016),altitude);
            if m==Ember{col*=vec3f(.93,.257,.09);}
        }
        if abs(localH)<.18&&N.y>.4{
            let stamp=contact(at-vec2f(.008,.089),vec2f(.199,.146));
            let paper=contact(at,vec2f(.492,.348));
            let ink=contact(at-vec2f(-1.45,-.241),vec2f(.206,.186));
            let weight=select(.71*paper,.37*stamp,localH>.014);
            if j!=31{col*=1.-min(.74,weight+.53*ink);}
        }
    }else if r==1 {
        if m==Wick{col=vec3f(2.43,1.199,.252)*(.66+.29*ndv+.089*sin(2.54*clock+p.x));}
        if m==Honey&&j==29{col=vec3f(1.654,.624,.083)+vec3f(.342)*fresnel;}
        if localH>-.064&&localH<.017&&N.y>.6{
            let lift=smoothstep(.0,.49,work.w)*(1.-smoothstep(.81,1.,work.w));
            let kettle=contact(at+vec2f(.424,-.093),vec2f(.334))*(1.-.87*lift);
            let cup1=contact(at+vec2f(-.271,-.092),vec2f(.255,.219));
            let cup2=contact(at+vec2f(-.523,.387),vec2f(.219,.174));
            let cup3=contact(at+vec2f(.147,.682),vec2f(.218,.157));
            let plate=contact(at+vec2f(-.654,-.486),vec2f(.314,.228));
            col*=1.-min(.81,(kettle+cup1+cup2+cup3+plate)*.94);
        }
        if abs(h-.082)<.074&&N.y>.49{col*=1.-.514*contact(at,vec2f(1.18));}
    }else if r==3{
        let normal3=vec3f(normal.x,N.y,normal.y);
        let sky=westWindow(here,h,at,normal3);
        let shaft=length(at);
        let foot=contact(at,vec2f(1.57,1.51));
        let flourBag=contact(at-vec2f(-.701,1.734),vec2f(.419));
        let satchel=contact(here-vec2f(-2.964,-1.901),vec2f(1.24,.913));
        let aisle=contact(here-vec2f(2.58,-3.316),vec2f(1.46,.876));
        let floor=1.-smoothstep(.072,.148,h);
        let contactShade=min(.876,1.252*foot+1.04*flourBag+.875*satchel+.736*aisle);
        let warm=vec3f(.988,.604,.298);
        let lampA=vec3f(here.x-1.229,h-3.071,here.y-2.966);
        let lampB=vec3f(here.x+2.47,h-2.631,here.y+.463);
        let falloff=pointLight(-lampA,normal3,1.33)+pointLight(-lampB,normal3,1.668);
        if !isLamp{
            col=col*vec3f(.817,.794,.831)+base*(sky+warm*(falloff+.065));
            col*=1.-contactShade*floor;
        }
        if m==Chalk||m==Stone{
            let dust=sampleTile(p.xy*.268+p.z*.326).x;
            let coarse=sampleTile(p.zy*.784+p.x*.289).x;
            col*=.57+.459*dust+.24*coarse+.173*grain;
            if m==Chalk&&abs(wallDist)<.748&&abs(normal3.y)<.4{
                let patina=1.-smoothstep(.19,2.61,h+.468*dust);
                col*=mix(vec3f(1.),vec3f(.653,.562,.471),patina);
                // Ochre belt follows the circumference of the limewash.
                let u=abs(h-.977);
                let border=1.-smoothstep(.018,.031,abs(u-.117));
                let stripe=1.-smoothstep(.037,.05,u);
                col=mix(col,col*vec3f(.781,.451,.226),max(border,stripe)*.876);
            }
        }
        if m==Weave||m==Linen{
            let weave=sin(h*247.)*sin(213.*(here.x+here.y));
            col*=.874+.304*grain+.12*weave;
        }
        if m==Linen&&j==31{col+=vec3f(.274,.216,.157)*(.61+.684*grain);}
        if abs(localH-.127)<.112&&shaft<1.268&&N.y>.59{
            let hub=smoothstep(.173,.432,shaft);
            col*=.549+.451*hub;
        }
    }
    return mix(color,col,influence);
}

#pragma once
#include "vaultcraft.hpp"
#include "bookbay.hpp"

namespace vaults::books {
constexpr V bookRoot{0,10.09,-4};
inline void codex(){
    V c=bookRoot;
    V back=norm(V{0,.518,-1}),normal=norm(cross(X,back));
    const float w=5.21f,h=5.89f;
    // A thick gathered signature with gold edges, offset cover boards, head
    // bands and an illuminated title leaf on either side of the gutter.
    for(float sign:signs){
        V right=X*sign;
        auto page=[&](float u,float v){
            float bend=.693f*sqrtf(u)+.272f*sinf(u*Pi);
            return c+right*(w*u)+back*(h*(v-.5f))+normal*(bend+.063f*sinf(v*T)*u);
        };
        auto sheet=[&](float y,int mat){
            patch(20,5,[&](float u,float v){return page(u,v)+normal*y;},mat,1,sign>0?1:-1);
        };
        sheet(-.381f,Mahogany);sheet(0,Vellum);
        for(int j=0;j<21;j++){
            float u=j/21.f,a=(j+1)/21.f;
            for(int edge=0;edge<3;edge++){
                V p=edge==2?page(1,u):page(u,edge),q=edge==2?page(1,a):page(a,edge);
                ribbon(q,p,p-normal*.31,q-normal*.31,Vellum,.79);
                ribbon(p-normal*.314,q-normal*.314,q-normal*.388,p-normal*.388,Damask);
                for(float k:{.07f,.147f,.229f,.304f})
                    filament(p-normal*k,q-normal*k,.023,Filigree);
                beam(p-normal*.372,q-normal*.372,.146,Mahogany,normal);
                filament(p-normal*.319,q-normal*.319,.038,Filigree);
            }
            for(float t:{.075f,.926f}){
                const V lift=normal*.026;
                filament(page(u,t)+lift,page(a,t)+lift,.014,Amber);
            }
        }
        for(float u:{.087f,.915f})filament(page(u,.075)+normal*.032,page(u,.926)+normal*.032,.017,Amber);
        for(int line=0;line<14;line++){
            float v=.143f+.054f*line;
            float lo=line>9&&sign<0?.44f:.143f,hi=line%6?rnd(.73,.881):rnd(.48,.77);
            for(int j=0;j<9;j++){
                float a=mixLinear(lo,hi,j/9.f),b=mixLinear(lo,hi,(j+.78f)/9);
                beam(page(a,v)+normal*.027,page(b,v)+normal*.027,.032,line==13?Damask:Leather,normal,.022);
            }
        }
        if(sign<0){
            V p=page(.269,.746)+normal*.06;
            torus(p,normal,.524,.036,Filigree,24,5);
            for(int i=0;i<8;i++)rod(p,p+(right*cosf(i*T/8)+back*sinf(i*T/8))*.417,.034,Damask,6,1,.089);
        }
        // A dozen loose leaves, with actual curvature and ink on the page.
        Scope orbit({},spin(c,.229f*sign,Y,Clockwork));
        for(int j=0;j<11;j++){
            V d=az(j*2.4+sign*.72);
            V p=c+d*(3.16+1.91*sinf(.77*j))+Y*(2.52+j*1.14);
            V r=norm(cross(Y,d)+Y*(.486*sinf(j*4.5)));
            V l=norm(cross(r,d)+d*.747);
            float width=rnd(.193,.469);
            auto turn=[&](float u,float v){
                return p+r*(u*width)+l*(v*width*1.64)+d*(.154*sinf(v*Pi+.6*u)+.21*u*u);
            };
            for(int i=0;i<6;i++){
                float a=i/3.f-1,b=(i+1)/3.f-1;
                ribbon(turn(-1,a),turn(1,a),turn(1,b),turn(-1,b),Vellum);
                if(i%2==0)filament(turn(-.76,b)+d*.038,turn(.61,b)+d*.038,.009,Leather);
            }
        }
    }
    rod(c-back*3.13-normal*.16,c+back*3.13-normal*.16,.21,Mahogany,12);
    for(float s:signs)disc(c+back*3.13*s-normal*.16,back,.217,.122,Filigree,14);
    // Animated vellum turns over the actual spine axis.
    {
        Scope flutter({},29);
        for(int i=0;i<15;i++)for(int j=0;j<3;j++){
            auto point=[&](int i,int j){
                float u=i/15.f,v=j/3.f;
                return c+X*(5.11*u)+back*(h*(v-.5))+
                       normal*(.721*sqrtf(u)+.533*sinf(u*Pi)+.049f*sinf(5*v)*u);
            };
            ribbon(point(i,j),point(i+1,j),point(i+1,j+1),point(i,j+1),Vellum,.964);
        }
    }
    // Curved brass lectern hung clear of the crossing underneath.
    const V base{0,8.78,-4};
    disc(base,Y,2.89,.229,Mahogany,40);
    rim(base,Y,2.84,.12,.26,Filigree,42);
    torus(base-Y*.198,Y,2.161,.088,Brass,36,6);
    for(int j=0;j<12;j++){
        V d=az(T*j/12);
        V top=base+d*2.61+Y*(1.634-1.24*d.z);
        rod(base+d*2.14,top,.107,Filigree,8);
        ball(top,.163,Candle,7);
    }
    illuminate(c+Z*2.79,10);
}
inline void chambers(){
    Scope outside({},126);
    // Hollow cylinder of shelves set into irregular living hardwood.
    patch(160,22,[](float u,float v){
        float a=u*T,h=v*45.9f-3.f;
        V d=az(a);
        float radius=45+1.26f*cosf(9*a+v)+2.31f*noise2(d.x*3.8f+v,d.z*4.7f-v*.61f);
        radius-=ease(29,42,h)*32.4f;
        return d*radius+Y*h;
    },Trunk,.72,-1,true);
    disc(Y*43,Y,19,.29,Skylight,52);
    torus(Y*41,Y,13.3,.779,Trunk,55);
    constexpr int bays=30;
    for(int i=0;i<bays;i++){
        float a=i*T/bays,b=(i+.5f)*T/bays;
        V d=az(a),f=az(b),l=cross(Y,d);
        for(int j=0;j<4;j++){
            V p=d*41.7+Y*(.84f+6.98f*j);
            if((i+3*j)%11){
                scatter(Species(ShelfOne+(i+j)%3),p,a+Pi,1.816,1.5,rnd(.81,1.085));
                if((i+j)%3==0){
                    V q=p-d*1.49+Y*3.23;
                    lantern(q,1.47);Scope light({},0);illuminate(q,9.3);
                }
            }else{
                arch(p-d*1.07,l,2.28,6.25,.356,Mahogany,Brass,12);
                box(p+Y*2.66,{4.26,5.33,.167},Glow,.587,l,Y,d);
                for(int k=-2;k<=2;k++){
                    V o=p-d*.43+l*k*.856;
                    rod(o,o+Y*5.53,.125,Leather,6);
                }
                scatter(HangingLeaf,p-d*1.64+Y*6.27,i,1.74,1.9);
            }
            if(i%2==0){
                V post=f*41.266+Y*(j*6.98f);
                rod(post,post+Y*7.56,.719,Trunk,9,.92,.657);
                disc(post+Y*6.4,Y,.831,.179,Copper,11);
            }
        }
        V top=d*(40.6+2.3*cosf(i))+Y*(27.6+2.61*sinf(2.2*i));
        cord(top-Y*8,top+Y*4,top-d*12+Y*11,az(a+.38f)*8+Y*41,2.79,Trunk,16,8,.916,.871);
        scatter(Thicket,top-d*3.7,i,6.84,6.39);
        scatter(HangingLeaf,top-d*4.53,i,1.73,2.25);
        scatter(Thicket,az(a+.24f)*18+Y*39.8,i,7.84,6.83);
    }
    for(int j=0;j<5;j++){
        V c=Y*(.61+j*6.98);
        rim(c,Y,41.91,3.77,.617,Mahogany,90);
        torus(c+Y*.047,Y,40.03,.088,Brass,90,5);
    }
}

inline void desk(V p,V outward,int variant){
    V x=cross(Y,outward);
    box(p+Y*.771,{2.48,.169,.97},Mahogany,1,x,Y,outward);
    for(float s:signs){
        V a=p+x*(s*.92);
        for(float z:signs){
            V q=a+outward*(z*.38);
            rod(q,q+Y*.732,.083,Timber,7);
        }
    }
    for(int k=0;k<3;k++){
        if(k==1&&variant%3!=0)continue;
        int count=1+(k+variant*3)%4;
        for(int l=0;l<count;l++){
            V q=p+x*((k-1)*.72)+Y*(.949+l*.148);
            V right=norm(x+outward*rnd(-.317,.317)),back=cross(right,Y);
            box(q,{.59,.126,.441},Vellum,1,right,Y,back);
            for(float s:signs)
                box(q+Y*(.063*s),{.628,.023,.488},(k+l)%2?Jade:Damask,1,right,Y,back);
            box(q+back*.223,{.598,.123,.052},Leather,1,right,Y,back);
        }
    }
    V o=p+Y*.866;
    if(variant%3==1){
        // Capped brass ink pot and the split barbs of the scribe's quill.
        disc(o+Y*.033,Y,.213,.065,Lazuli,9);
        orb(o+Y*.124,{.171,.145,.171},Midnight,10);
        rim(o+Y*.226,Y,.084,.032,.068,Brass,12);
        V a=o+Y*.207,b=a+Y*1.29+x*.354+outward*.21;
        V stem=norm(b-a),side=norm(x-stem*dot(x,stem));
        rod(a,b,.023,Vellum,6,1,.007);
        for(int j=0;j<21;j++){
            float u=j/21.f,v=(j+1)/21.f;
            float w=.177f*sqrtf(sinf(u*Pi));
            for(float h:signs){
                V start=mixLinear(a,b,.231f+u*.729f);
                V end=mixLinear(a,b,.231f+v*.729f);
                V e=(side*h+stem*.9f+outward*.13f)*w;
                ribbon(start,end,end+e*.89,start+e,h<0?Vellum:Frost,.93);
            }
        }
    }else if(variant%3==2){
        // Inclined meridian ring and a tiny painted celestial globe.
        V globe=o+Y*.613,axis=norm(Y+x*.51);
        disc(o+Y*.039,Y,.263,.078,Copper,12);
        rod(o,globe-Y*.411,.091,Mahogany,7);
        torus(globe,outward,.432,.031,Brass,27,5);
        rod(globe-axis*.479,globe+axis*.479,.034,Copper,7);
        {
            Scope globeTurn({},spin(globe,.316,axis,Clockwork));
            ball(globe,.344,Lazuli,16);
            torus(globe,axis,.345,.019,Filigree,21,4);
            for(int j=0;j<33;j++){
                V u=norm(az(j*2.4)+Y*(j/13.f-1.18f));
                ball(globe+u*.341,j%4?.012:.026,j%3?Filigree:Vellum,5);
            }
        }
    }
    V candle=p+x*1.113+Y*.891;
    disc(candle,Y,.131,.08,Brass,10);rod(candle,candle+Y*.371,.067,Vellum,7);
    orb(candle+Y*.431,{.036,.107,.036},Candle,6);illuminate(candle+Y*.521,.87);
    for(int i=-1;i<=1;i++)block(p+x*(i*.79),.527);
}
inline void around(){
    // Large twisting roots and galleries wrap around much smaller hand
    // props, giving scale as one approaches the individual reading rooms.
    for(int i=0;i<10;i++){
        float a=T*(i+.5)/10;
        V d=az(a),r=cross(Y,d);
        V foot=d*39.85,tip=d*34.76+Y*30.19+r*(4.33*sinf(i));
        bool broad=nearest(foot)>3.47;
        float radius=broad?3.48:1.31;
        Scope trunk({},126);
        cord(foot-Y*2,foot+Y*11+d*3.43,tip-Y*14+d*5.31,tip,radius,Trunk,21,13,.882,radius*.684);
        for(int j=0;j<6;j++){
            float f=j*T/6;
            V a=d*cosf(f)+r*sinf(f),b=d*cosf(f-1.4)+r*sinf(f-1.4);
            cord(foot+a*radius*.91,foot+Y*9.17+(d*2+b)*radius,tip+d*4.46+b*radius*.98-Y*12,
                 tip+b*radius*.72,radius*.16,j%3?Mahogany:Grove,17,6,.86,radius*.08);
        }
        for(float s:signs){
            V end=tip+r*s*9.76+Y*.45-d*8.23;
            cord(tip-Y*5.2,tip-Y*1.7,end-Y*.73,end+Y*1.81,1.17,Trunk,11,7,.76,.57);
            scatter(Thicket,end+Y*1.49,i,5.63,4.96);
            scatter(HangingLeaf,end,i,1.57,1.97);
        }
    }
    // Diverse heights of suspended reading lights.
    for(int i=0;i<31;i++){
        float a=(i+.177)*T/31;
        V p=az(a)*rnd(20,36)+Y*rnd(21.96,28.7);
        if(i%3==0)p.y-=9.3;
        if(!clearAt(p-Y*1.73,1.3))continue;
        {
            Scope wire({},13);
            rod(p,p+Y*19,.035,Copper,5);
        }
        lantern(p,2.34);
        torus(p,Y,.653,.036,Brass,17,5);
    }
    // Keep solid furniture off trail centerlines and out of the default
    // viewing corridor looking inward from a landing.
    for(int id:{1,2,4,5,6,8,9,10,11,12,14,15,16,17}){
        V c=center(id),out=norm(horizontal(c+Z*4)),best{};
        float score=-1;
        for(int j=0;j<90;j++){
            V d=az(j*T/90),tangent=cross(Y,d)*.846;
            V p=c+d*(sites[id].radius-.86);
            if(dot(d,out)>.75||!clearAt(p,.581)||!clearAt(p+tangent,.581)||!clearAt(p-tangent,.581))continue;
            float value=1-fabsf(dot(d,out)-.13f);
            if(value>score){best=d;score=value;}
        }
        if(score>=-.19f&&dot(best,best)>.5)desk(c+best*(sites[id].radius-.86),-best,id==8?1:id);
    }
    for(const auto& site:sites){
        const V p=site.p;const float r=site.radius;
        for(int j=0;j<18;j++){
            V d=az(T*j/18);
            V q=p+d*(r-.29);
            if(!clearAt(q,.6))continue;
            V out=norm(horizontal(p+Z*4));
            float alignment=dot(out,d);
            if(j%3==1&&p.y>3&&alignment>.17&&alignment<.73&&clearAt(q,1.424)){
                // Keep enough deck under the bookcase and reserve the two
                // ends so a lamp or another case cannot occupy the same spot.
                V side=cross(Y,d),at=q-d*.251;
                scatter(Species(ShelfOne+(j/3)%3),at,j*T/18+Pi,.513,.586);
                for(int k=-1;k<=1;k++)block(at+side*(k*.835),.392);
                continue;
            }
            scatter(Bracken,q+Y*.02,j,1.23,1.24);
            if(j%3){
                V tip=q+Y*rnd(.419,1.17);
                rod(q,tip,.109,Vellum,7,.95,.058);
                orb(tip,{.322,.181,.311},j%4?Cap:Candle,7);
                illuminate(tip+Y*.057,.724);
            }else scatter(BellFlower,q,j,.78,.8);
        }
    }
    // Tree limbs carry the high galleries. They turn inwards just
    // below the decks and leave the lower paths clear.
    for(int id:{9,10,11,12,13,14,15,16,17}){
        V c=center(id);
        for(int i=0;i<7;i++){
            V d=az(T*(i+.213)/7);
            float r=sites[id].radius;
            V tip=c+d*(r-.13)-Y*.49;
            V base=c+d*(r*.553)-Y*3.16;
            if(!clearDrop(tip,base.y-.54,1.34)||!clearDrop(base,base.y-.54,1.25))continue;
            Scope roots({},13);
            cord(base,base+Y*1.89,tip-d*1.26,tip,.298,Trunk,8,7,.92,.139);
            disc(base+Y*.44,Y,.334,.11,Copper,9);
            V crown=c-Y*.79;
            cord(base,base+Y*.587-d*.147,crown+d*1.23,crown,.278,Trunk,9,7,.95,.354);
            if(i%2==0){
                filament(base,base-Y*.428,.024,Brass);
                disc(base-Y*.442,Y,.142,.092,Copper,8);
                orb(base-Y*.609,{.124,.191,.124},Candle,8);
            }
        }
    }
    // The pair at the threshold frame the view toward the book.
    for(float s:signs){
        V c=center(0)+X*(s*4.32)+Z*3.23;
        for(int j=0;j<6;j++){
            V b=c+Z*rnd(-.797,.603)+X*rnd(-.536,.323);
            float h=rnd(.411,2.046);
            rod(b-Y*.49,b+Y*h,.173,Weave,9,1,.09);
            orb(b+Y*h,V{.43f,.177f,.43f}*sqrtf(h),j%3==0?Candle:Cap,10);
            illuminate(b+Y*h,1.83);
            scatter(Bracken,b,j,1.11,1.35);
        }
    }
    for(int i=0;i<97;i++){
        V d=az(i*2.39996),p=d*rnd(9.1,36.3);
        if(nearest(p)<1.21)continue;
        scatter(ForestRock,p,i,1.26,1.281);
        scatter(Bracken,p+Y*.52,i,1.13,1.37);
        if(i%3==0)scatter(Thicket,p+Y*.42,i,1.66,1.69);
    }
}
inline void build(){
    chambers();codex();around();
}
} // namespace vaults::books

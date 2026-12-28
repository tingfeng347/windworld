#pragma once
#include "world.hpp"

namespace sporehouse {
// Hand-cut glass and open ribs alternate so the canopy, lanterns and
// waterfall remain visible from the five doors below the conservatory.
inline V glassPoint(float u,float t){
    float a=T*u;
    float r=7.918f*cosf(t*1.416f);
    return center(7)+az(a)*r+Y*(4.628f+6.084f*sinf(t*1.416f));
}
inline void growPots(V p,float a,float size){
    block(p,.58*size);
    Scope stand(move(p)*turn(Y,a));
    float h=.91f*size,r=.56f*size;
    lathe(O,Y,{{.69f*r,0},{.842f*r,h*.21f},{r,h*.931f},{.97f*r,h},{r*.834f,h*.99f}},
        p.x> -53?Jade:Clay,13);
    for(float t:{.17f,.92f})disc(Y*(t*h),Y,r*(t<.3?.883:1.049),.079,Brass,13);
    disc(Y*.979*h,Y,.91*r,.08,Trunk,14);
    for(int j=0;j<8;j++){
        V d=az(T*j/8),q=Y*h+d*(.76*r);
        V tip=q+d*rnd(.26,.67)*size+Y*rnd(.48,1.37)*size;
        blade(q,tip,cross(Y,d)*(.217*size),.23,j%2?Moss:Sprig);
        if(j%2==0)filament(q+Y*.023,tip,.021,Grove);
    }
    for(int j=0;j<3;j++){
        V q=Y*h+az(2.41*j)*(r*.29);
        V bud=q+az(2.413*j)*.252+Y*((1.68f-.33f*j)*size);
        cord(q,q+Y*.637,bud-Y*.27-X*.31,bud,.053,Sedge,8,5);
        orb(bud,{.147f*size,.29f*size,.147f*size},Spore,9);
        for(int k=0;k<5;k++){
            V d=az(k*T/5);
            blade(bud-Y*.181,bud+Y*.268+d*.233,cross(d,Y)*.173,-.096,k%2?Bloom:Petal);
        }
    }
    illuminate(Y*(h+1.17*size),2.6);
}
inline void greenhouse(){
    const V c=center(7);
    for(int i=0;i<24;i++){
        float a=T*i/24;
        V p=c+az(a)*7.916;
        V top=glassPoint(i/24.f,0);
        if(clearAt(p,.271)){
            block(p,.16);
            rod(p,top,.122,Copper,8);
            for(float y:{.208f,1.08f,4.23f})disc(p+Y*y,Y,.179,.143,Brass,8);
            beam(top-Y*1.284,glassPoint((i+1)/24.f,0),.063,Brass);
            beam(top-Y*1.284,glassPoint((i-1)/24.f,0),.063,Brass);
            if(i%2==0)lantern(top-Y*.546-az(a)*.276,.731,Glow);
        }
        if(clearAt(p-az(a)*1.16,.88))growPots(p-az(a)*1.16,a,rnd(.74,1.093));
    }
    {
        Scope roof({},13);
        for(int i=0;i<24;i++){
            const float u=i/24.f,v=(i+1)/24.f;
            for(int j=0;j<8;j++){
                float t=j/8.f,w=(j+1)/8.f;
                V p=glassPoint(u,t),q=glassPoint(v,t),s=glassPoint(u,w),r=glassPoint(v,w);
                filament(p,s,i%2?.051:.084,i%2?Brass:Copper);
                if(j==0||j==3||j==6)filament(p,q,j==0?.139:.063,Brass);
                if(j==1||j==5||j==6||j==7){
                    V a=(p+q)*.5,b=(q+r)*.5,k=(r+s)*.5,d=(s+p)*.5;
                    int mat=j==1?(i%3==1?SeaGlass:Lagoon):j==7?Brass:i%3==0?Jade:Lagoon;
                    ribbon(a,b,k,d,mat,.94);
                    filament(a,b,.027,Brass);filament(b,k,.024,Brass);
                    filament(k,d,.027,Brass);filament(d,a,.024,Brass);
                    if(j==1){
                        ball(a,.101,i%2?Spore:Glow,7);
                        blade(p-Y*.023,a-Y*.981,cross(norm(horizontal(p-c)),Y)*.314,-.18,Sprig);
                    }
                }else if(j==3){
                    V apex=(r+s)*.5+Y*.089;
                    triFace(p,apex,q,i%2?Lagoon:Lapis,.96);
                    filament(p,apex,.037,Brass);
                    filament(q,apex,.036,Brass);
                }
            }
            if(i%3==0){
                auto tendril=[&](float t){return glassPoint(u+t*.097f,t)-Y*.158;};
                strand(17,5,tendril,[](float t){return .064f-.035f*t;},Sprig);
                for(int j=0;j<13;j++){
                    V p=tendril(j/14.f);
                    V d=az(T*u+(j%2?1:-1)*1.21);
                    blade(p,p+d*.714-Y*.321,cross(d,Y)*.233,.106,j%3?Fern:Moss);
                }
            }
        }
        torus(c+Y*10.637,Y,1.218,.133,Brass,24,6);
        torus(c+Y*10.933,Y,1.013,.097,Glow,24,6);
        for(int i=0;i<8;i++)filament(glassPoint(i/8.f,1),c+Y*12,.046,Copper);
        filament(c+Y*12,c+Y*6.11,.076,Brass);
    }
    const V bulb=c+Y*5.792;
    illuminate(bulb-Y*1.204,9.19);
    {
        Scope mobile({},spin(bulb,.28,Y,7));
        orb(bulb-Y*.34,{.547,1.091,.547},Spore,14);
        for(int j=0;j<14;j++){
            V d=az(T*j/14),side=cross(d,Y);
            V tip=bulb+d*(j%2?1.981:1.149)-Y*(j%2?.789:1.584);
            blade(bulb+Y*.54,tip,side*(j%2?.698:.526),-.53,j%2?Rose:Bloom);
            beam(bulb+Y*.51,bulb+d*.624,.053,Brass);
            V tip2=tip-Y*(j%3?.69:1.22);
            filament(tip,tip2,.024,Brass);
            orb(tip2,{.087,.131,.087},j%3?Spore:Glow,8);
        }
        torus(bulb+Y*.24,Y,.786,.067,Brass,18,5);
    }
}

// In the outlying nursery the underside of a single cap is the whole
// ceiling. Fine luminous mycelia join the nursery to the surrounding paths.
inline void nursery(){
    const V c=center(23);
    const V root=c+az(-2.16)*4.183;
    block(root,1.448);
    const V stem=root-az(-2.16)*1.76+Y*8.432;
    rod(root-Y*.231,root+Y*2.89,1.371,Grove,16,.91,.91);
    rod(root+Y*2.89,stem,.914,Grove,16,.9,1.432);
    for(int i=0;i<17;i++){
        V dir=az(T*i/17);
        V base=root+dir*rnd(3.74,7.58);
        if(flat(base-c)>6.53||!clearAt(base,.27))continue;
        cord(root+dir*.81+Y*2.62,root+dir*2+Y*.169,base+Y*.089,base-Y*.14,.257,Trunk,12,6,1,.046);
        for(int j=0;j<4;j++){
            V bud=base+az(j*2.32)*.37+Y*.128;
            orb(bud,{.17,.103,.17},j%2?Glow:Spore,8,.86);
        }
    }
    {
        Scope canopy({},13);
        for(int i=0;i<56;i++){
            auto edge=[&](int j,float t){
                float a=j*T/56;
                float radius=7.939f+.437f*sinf(4*a)+.23f*cosf(7*a);
                return stem+az(a)*(radius*t)-Y*(t*t*2.853f+.46f*t*sinf(a*5));
            };
            for(int n=0;n<8;n++){
                float f=n/8.f,t=(n+1)/8.f;
                V a=edge(i,f),b=edge(i+1,f),d=edge(i,t),e=edge(i+1,t);
                V up=Y*(.264+1.32*(1-f*f)),up2=Y*(.264+1.32*(1-t*t));
                ribbon(a+up,b+up,e+up2,d+up2,n==7?Bloom:Cap,.69+.18*t);
                ribbon(a,b,e,d,i%2?Gill:Rose,.76f);
                rod(a,d,.091,Calico,6,.82,.071);
                if(i%4==1)filament(a-Y*.093,d-Y*.093,.036,Spore);
                if(n==7){
                    ribbon(d,e,e+up2,d+up2,Rose);
                    filament(d,e,.043,Spore,.772);
                    if(i%3==0){
                        V pendant=d-Y*rnd(.438,2.09);
                        cord(d,d-Y*.61,pendant+X*.171,pendant,.021,Fern,6,5);
                        orb(pendant,{.104,.178,.104},Glow,8);
                    }
                }
            }
        }
    }
    for(int j=0;j<34;j++){
        V a=root;
        V d=az(T*j/34);
        V tip=root+d*rnd(4.84,9.82);
        for(int i=0;i<16;i++){
            V b=mixLinear(root,tip,(i+1)/16.f)+X*rnd(-.23,.23)+Z*rnd(-.11,.11);
            if(flat(b-c)>6.91)break;
            filament(a+Y*.042,b+Y*.042,.021,j%2?Glow:Spore,.83);
            if(i%3==0){
                filament(b+Y*.042,b+Y*.045+d*.573+cross(d,Y)*(j%2?.429:-.429),.016,Glow);
            }
            a=b;
        }
    }
    for(float s:signs){
        const V u=az(-2.16+s*.83),bud=c+u*4.4;
        if(clearAt(bud,.72)){
            forest::toadstool(bud,1.97);
            block(bud,.476);
        }
    }
    V lamp=root-az(-2.16)*1.06+Y*2.218;
    V inward=az(Pi-2.16);
    V cocoon=lamp+inward*.347;
    for(int i=0;i<10;i++){
        float a=T*i/10;
        V d=az(a);
        blade(cocoon-Y*1.413,cocoon+d*.969+Y*(i%2?.732:1.421),cross(d,Y)*.507,-.22,i%2?Jade:Fern);
    }
    orb(cocoon,{.663,1.103,.663},Glow,18,.874);
    for(int i=0;i<9;i++){
        auto twist=[&](float t){
            return cocoon+az(T*i/9+3.433f*t)*(.694f*sinf(t*Pi))-Y*(1.146-2.361*t);
        };
        strand(16,5,twist,[](float t){return .023f+.011f*sinf(t*Pi);},i%3?Calico:Spore);
        V q=root+az(T*i/9)*1.428+Y*2.631;
        blade(q,q+az(T*i/9)*1.298+Y*.82,cross(Y,az(T*i/9))*.79,.31,Sprig);
    }
    filament(cocoon+Y*1.11,stem,.035,Weave);
    V q=cocoon+inward*.69;
    for(float s:signs){
        V d=cross(inward,Y)*s;
        blade(q,q+d*.61+Y*.52,d*.16-Y*.198,.018,TealSilk);
        blade(q,q+d*.59-Y*.42,d*.153+Y*.142,.031,TealSilk);
        ball(q+d*.34+Y*.241+inward*.04,.078,Light,8);
    }
    rod(q-Y*.282,q+Y*.367,.064,Indigo,8);
    illuminate(q+inward*1.11,-7.61);
    illuminate(stem-Y*3.68,6.173);
}
inline void build(){
    seed=74162;
    greenhouse();nursery();
}
}

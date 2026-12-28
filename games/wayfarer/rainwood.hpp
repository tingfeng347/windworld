#pragma once
#include "world.hpp"
#include "forest.hpp"

namespace rainwood {
inline void pad(bool coarse=false){
    // A rolled rim, a single open notch and nine raised radial veins.
    auto leaf=[](float u,float v){
        float a=.143f+u*(T-.286f);
        float r=v*(.946f+.041f*cosf(5*a)+.033f*sinf(2*a));
        return az(a)*r+Y*(.019f+.051f*r+.115f*powf(v,8.f)+.03f*sinf(a*5)*v);
    };
    if(coarse){patch(15,3,leaf,Fern,.97,1,true);return;}
    patch(28,6,leaf,Fern,.97,1,true);
    for(int k=0;k<10;k++)strand(7,4,[&](float f){return leaf(k/9.f,f)+Y*.006;},
        [](float f){return .015f-.009f*f;},Moss,.95);
    for(int k=0;k<6;k++){
        float r=rnd(.02,.053);
        V p=leaf(rnd(.2f,.87f),rnd(.4,.76));
        orb(p+Y*.014,{r,r*.83f,r},Crystal,6);
    }
}
inline void lotus(){
    for(int i=0;i<23;i++){
        int n=i<12?12:i<19?7:4;
        float turn=T*(i+.5f)/n;
        V d=az(turn),h=cross(d,Y);
        float length=i<12?.552:i<19?.342:.138;
        float height=i<12?.27:i<19?.532:.61;
        patch(5,5,[&](float u,float v){
            float curve=sinf(v*Pi);
            float width=(n==12?.146f:.112f)*(.09f+curve);
            return d*(length*v)+h*((u*2-1)*width)+Y*(v*v*height+curve*.044f+width*fabsf(u-.5f)*.58f);
        },i<12?Cap:i<19?Petal:Pearl,1.21,1,true);
    }
    orb(Y*.39,{.151,.136,.151},Spore,10);
}
inline void bullfrog(){
    for(float s:signs){
        orb({s*.278f,.198,-.18},{.158,.164,.29},Moss,10,.739);
        V elbow={s*.338f,.184f,.087f},foot={s*.28f,.052f,.313f};
        rod({s*.222f,.252,.168},elbow,.086,Fern,7);
        rod(elbow,foot,.081,Moss,7,.94,.05);
        for(int i=-1;i<=1;i++){
            V tip=foot+Z*.159+X*i*.084;
            rod(foot,tip,.023,Honey,6);
            ball(tip,.034,Honey,6);
        }
    }
    orb({0,.273,-.088},{.331,.239,.421},Fern,14,1.17);
    orb({0,.376,.185},{.376,.248,.266},Moss,14);
    orb({0,.258,.277},{.241,.173,.19},Linen,12);
    for(float s:signs){
        V p={.212f*s,.532,.254};
        orb(p,{.132,.144,.114},Fern,10);
        disc(p+Z*.098,Z,.106,.03,Honey,16);
        orb(p+Z*.115,{.089,.053,.041},Velvet,10);
        ball(p+Z*.155+X*.024+Y*.024,.021,White,8);
        ball({s*.06f,.438,.441},.018,Ash,6);
        filament({0,.356,.464},{.167f*s,.381,.43},.013,Grove);
    }
    for(int j=0;j<8;j++){
        V p=az(T*j/8)*.16+Y*.462-Z*.201;
        orb(p,{.057,.025,.086},Grove,6);
    }
}
inline void carp(V pivot,float radius,float rate,int tag,int pigment){
    Scope spinAround({},spin(pivot,rate,Y,tag));
    V a=pivot+Z*radius;
    orb(a,{.384,.136,.141},pigment,12);
    orb(a-X*.179,{.084,.145,.141},Sail,9);
    for(float s:signs){
        V eye=a+X*.266+Y*.07+Z*s*.069;
        ball(eye,.043,Ink,7);
        ball(eye+X*.021+Y*.028,.014,White,6);
        triFace(a+X*.088,a-X*.221+Z*s*.249+Y*.069,a-X*.115,Coral);
        triFace(a-X*.307,a-X*.646+Y*.176*s,a-X*.561,Coral);
    }
    triFace(a+X*.211+Y*.091,a-X*.106+Y*.204,a-X*.224+Y*.087,Flag);
}
inline void pond(){
    V c=center(5)-X*2.27+Z*1.71+Y*.082;
    disc(c,Y,4.17,.144,Pool,42);
    V upper=c+Y*.072;
    for(int i=0;i<26;i++){
        V d=az(T*i/26);
        V p=upper+d*(4.093+sin(i*2.39)*.176);
        if(clearAt(p,.329)){
            scatter(ForestRock,p-Y*.136,i,1.13,.95);
            scatter(Reed,p+Z*.112,i,.83,1.29);
        }
        if(i%3)continue;
        V a=upper+d*(3.244+.36*cos(i*4.31f));
        scatter(LilyPad,a,i,.837,.77);
        if(i%2==0){
            scatter(WaterLily,a+Y*.11,i,1.09,1.23);
            illuminate(a+Y*.386,.88);
        }
    }
    V p=upper-X*.11+Z*.24;
    scatter(LilyPad,p,-1.41,1.4,1.14);
    scatter(TreeFrog,p+Y*.071,1.52,1.651,1.651);
    scatter(LilyPad,upper-X*1.35+Z*1.53,-.731,.872,.98);
    scatter(TreeFrog,upper-X*1.35+Z*1.53+Y*.057,1.94,.808,.83);
    carp(upper-Y*.034,1.774,1.36,5,Vermilion);
    carp(upper-Y*.041,-2.37,-.94,5,Honey);
    carp(upper-Y*.02,2.57,1.22,5,Pearl);
    illuminate(p+Y*1.14,-3.66);
}
inline void ford(){
    V c=center(8)+Y*.061;
    disc(c,Y,5.98,.108,Pool,32);
    for(int i=-5;i<=5;i++){
        V p=c+X*i*1.116+Z*(1.38f*sinf(i*.657));
        orb(p,{.961,.198,.866},Stone,9,.857);
        disc(p+Y*.176,Y,.578,.037,Grove,9);
        for(float t:signs){
            if(i%2||abs(i)>4)continue;
            V l=c+X*i*.916+Z*(t*(4+.64*cos(i*2.31)));
            scatter(LilyPad,l+Y*.089,i,.931,.95);
            if(t<0)scatter(WaterLily,l+Y*.17,i,1,1);
        }
    }
    for(float s:signs)for(int i=-1;i<=1;i++){
        V p=c+X*(s*3.51)+Z*i*1.523;
        orb(p,{.821,.176,.93},Stone,9,.99);
    }
    for(int i=0;i<24;i++){
        V p=c+az(i*2.4)*5.93;
        if(!clearAt(p,.347))continue;
        scatter(ForestRock,p,i,1.31,1.21);
        scatter(Bracken,p,i,.912,1.23);
        if(i%5==0)lamp(p,1.41,Glow);
    }
}

inline void giantLeaf(V p,float radius,float yaw){
    auto leaf=[&](float u,float v){
        float a=(.173+u*.923)*T+yaw;
        V d=az(a);
        float r=radius*v*(1+.087f*sinf(5*a));
        return p+d*r+Y*radius*(v*v*(.25f+.062f*sinf(a*7)+.06f*cosf(a*11))+v*.027f);
    };
    patch(46,8,leaf,Fern,1.031,1,true);
    for(int i=0;i<13;i++){
        float u=i/12.f;
        strand(9,5,[&](float t){return leaf(u,t)+Y*.009;},
            [&](float t){return radius*(.018f-.011f*t);},Moss);
    }
    disc(p+Y*(radius*.054),Y,radius*.508f,.045,Pool,17);
    for(int i=0;i<11;i++){
        V drop=leaf(rnd(.02,.91),rnd(.47,.89));
        float w=rnd(.016f,.065f)*radius;
        orb(drop+Y*(w*.36),{w,.762f*w,w},Crystal,8);
    }
    illuminate(p+Y*.531,-radius*1.706);
}
inline void cistern(){
    V c=center(18);
    V low=c+V{-4.42,1.08,-.84},middle=c+V{-5.03,3.71,-3.53},top=c+V{-2.33,6.92,-5.01};
    for(V root:{low,middle,top}){
        V foot=V{root.x,c.y,root.z};
        block(foot,.36);
        cord(foot,foot+Y*.89+Z*.768,root-Y*(root.y-foot.y)*.34,root,.264,Grove,13,8,.868,.173);
        scatter(Bracken,foot,root.z,1.43,1.91);
    }
    giantLeaf(low,2.21,-.829);
    giantLeaf(middle,2.31,-.657);
    giantLeaf(top,2.91,-1.76);
    for(auto edge:{std::pair{top,middle},std::pair{middle,low}}){
        V a=edge.first,b=edge.second;
        V d=norm(horizontal(b-a)),t=cross(d,Y);
        V start=a+d*(a.y>c.y+6?2.71:2.186)+Y*.616;
        V end=b+(start-V{b.x,start.y,b.z})*.66;
        for(int k=-2;k<=2;k++){
            V q=start+t*k*.085;
            cord(q,q+d*.34,end+Y*(1.14f+.06f*k),end+Y*.13,.083,Falls,15,5,.67,.057);
        }
        torus(end+Y*.143,Y,.29,.017,Foam,16,5);
        torus(end+Y*.141,Y,.51,.024,Glow,18,5);
    }
    for(int i=0;i<4;i++){
        V p=c+az(-1.342f+.297f*i)*(5.71f+.43f*i);
        if(!clearAt(p,.381))continue;
        V tip=p+Y*(1.61+.91*i);
        rod(p,tip,.091,Sprig,7,.96,.057);
        scatter(WaterLily,tip,i,1.31,1.21);
        scatter(Bracken,p,i,1.131,1.58);
    }
}
inline void wheel(){
    V c=center(15)+Z*5.589;
    V pin=c+Y*2.957;
    for(float side:signs){
        V root=c+Z*side*.711;
        if(clearAt(root,.25))block(root,.223);
        for(float k:signs)beam(root+X*k*1.284-Y*1.36,root+Y*3.16,.264,Timber);
        beam(root-X*1.21+Y,root+X*1.21+Y,.17,Leather);
        lantern(root+Y*3.67,.83);
    }
    disc(pin,Z,.28,2.33,Brass);
    Scope rotating({},spin(pin,-.49,Z));
    for(int i=0;i<16;i++){
        V d=radial(i*T/16),s=cross(Z,d);
        V p=pin+d*2.52;
        if(i%2==0)beam(pin,p,.163,Bark);
        box(p,{.618,.21,.99},Plank,1,d,s,Z);
        for(float side:signs)ball(p+Z*.437*side,.086,Brass,6);
    }
    for(float side:signs){
        torus(pin+Z*side*.419,Z,2.491,.101,Timber,32,6);
        torus(pin+Z*side*.419,Z,2.216,.054,Brass,32,5);
    }
}
inline void fiddleheads(){
    V c=center(17);
    for(int i=0;i<8;i++){
        V d=az(.539f+.387f*i),base=c+d*5.214;
        if(!clearAt(base,.23))continue;
        float height=2.31f+2.3f*sinf(Pi*i/8.f);
        scatter(Bracken,base,i,2.53,height*.95);
        V up=base+Y*height;
        rod(base,up,.098,Fern,7,1,.059);
        V side=-d;
        auto curl=[&](float w){
            float a=w*T*1.445f;
            float r=.736f-.659f*w;
            return up+side*.736f-side*r*cosf(a)+Y*r*sinf(a);
        };
        strand(34,6,curl,[](float t){return .101f-.033f*t;},Moss);
        orb(curl(1),{.138,.132,.152},Glow,7);
        for(int k=0;k<9;k++){
            auto f=k/21.f;
            V p=curl(f);
            V n=norm(cross(Y,d)),q=norm(cross(n,curl(f+.013f)-p));
            for(float s:signs)blade(p,p+n*s*.42+q*.144,q*.116,.022,Sprig);
        }
    }
}
inline void spring(){
    V c=center(20)+V{2.47,0,-5.28};
    block(c,1.31);
    for(int i=0;i<4;i++){
        V edge=c+Y*(.89f*i+.82f);
        float r=1.69f-i*.297f;
        rod(edge-Y*.921,edge,r*.426,Grove,11);
        lathe(edge,Y,{{r*.4f,-.49},{r*.91f,-.24},{r,-.07},{r,.034},{r*.912f,.094},{r*.88f,-.19}},Stone,16,.921);
        torus(edge+Y*.054,Y,r*.943f,.049,Moss,18,5);
        disc(edge,Y,r*.91,.054,Pool,16);
        for(int k=0;k<6;k++){
            V d=az(k*T/6+.57f*i);
            V a=edge+d*r;
            cord(a-d*.21,a+d*.334,a+d*.211-Y*.39,a+d*.168-Y*.913,.066,Falls,10,5,.84,.096);
        }
        illuminate(edge+Y*.073,-2.47);
    }
    V bud=c+Y*3.682;
    scatter(WaterLily,bud,.132,1.06,1.23);
    for(int i=0;i<16;i++){
        V p=c+az(T*i/16)*1.862;
        if(!clearAt(p,.13))continue;
        scatter(Bracken,p,i,.836,1.12);
        scatter(ForestRock,p,i,1.17,.82);
    }
}

inline void hollow(){
    V c=center(14);
    // A living trunk over an open crossroads. Each buttress is placed in a
    // gap between two of the four routes, leaving both diagonal sightlines.
    for(int i=0;i<18;i++){
        V d=az(T*i/18),foot=c+d*7.97,join=c+d*5.739+Y*6.38;
        V high=c+d*4.371+Y*16.272;
        if(clearAt(foot,1.07)){
            block(foot,1.02);
            cord(foot-Y*.33,foot+Y*3.64,join-d*1.67-Y*.312,join,.981,Trunk,9,7,.93,1.294);
            scatter(Bracken,foot,i,1.9,1.84);
            if(i%2==0)forest::window(foot+Y*3.11-d*1.299,-d,.61);
        }
        rod(join,high,1.44,Trunk,9,rnd(.68,.99),1.067);
        V b=join-d*1.5;
        if(i%2==0){
            lantern(b-Y*1.38,.95,Glow);
            filament(join,b-Y*1.1,.038,Grove);
        }
        scatter(HangingLeaf,b,i,1.31,1.35);
        scatter(Thicket,high,i,4.86,3.11);
    }
    // Exposed rings give the tree a readable opening when looking up.
    for(int k=0;k<4;k++)torus(c+Y*(6.15+.49*k),Y,5.644f-.41f*k,.32,k%2?Bark:Timber,36,6);
}
inline void pulley(){
    V p=center(3)+V{4.34,0,1.12},pin=p+Y*6.31;
    block(p,.32);
    rod(p,pin+Y*.62,.279,Trunk,9,.93,.16);
    V hook=pin-X*1.84;
    beam(pin+X*.924,hook-X*.441,.279,Bark);
    beam(pin-Y*2.51,hook+X*.23,.181,Timber);
    for(float side:signs)disc(hook+Z*side*.203,Z,.431,.14,Brass,13);
    V basket=hook-Y*3.034;
    for(float side:signs)filament(hook+X*side*.294,basket+X*.529*side+Y*.69,.049,Weave);
    lathe(basket,Y,{{.41,0},{.581,.636},{.541,.636},{.39,.035}},Timber,14);
    for(int i=0;i<6;i++)torus(basket+Y*(.046+.111*i),Y,.448+i*.029,.038,Weave,14,4);
    scatter(Bracken,basket+Y*.289,1.37,1.16,1.14);
    for(int k=0;k<7;k++){
        V q=basket+az(T*k/7)*.34;
        ball(q+Y*rnd(.57,.82),.184,k%2?Cap:Dapple,8);
    }
    scatter(HangingLeaf,hook-X*.38,1,.83,.57);
    for(int i=0;i<4;i++){
        V t=p+Y*(3.44+.43*i);
        disc(t,Y,.266,.066,Brass,8);
    }
}
inline void archGarden(){
    V c=center(6);
    for(int i=-2;i<=2;i++){
        V p=c+Z*i*1.74;
        for(float s:signs){
            V q=p+X*s*5.52;
            if(clearAt(q,.32))scatter(Bracken,q,i,1.36,1.68);
            for(int k=0;k<7;k++){
                float a=.29f+.169f*k;
                V top=p+X*s*cosf(a)*6.43+Y*(3.05+6.43*sinf(a));
                scatter(HangingLeaf,top,i*.47+k,.731,rnd(.312,.879));
                if(k==3){
                    float h=rnd(1.69,3.41);
                    filament(top,top-Y*h,.026,Moss);
                    lantern(top-Y*h,1,i%2?Light:Glow);
                }
            }
        }
    }
    c=center(1);
    for(int k=-4;k<=4;k++){
        for(float s:signs){
            V p=c+Z*k*1.412+X*(s*.781-.42*k);
            disc(p+Y*.021,Y,rnd(.656,.867),.091,k%2?Grove:Fern,9,.716);
            if(k%2==0)scatter(Reed,p+X*1.152*s,k,.683,.419);
        }
    }
    for(int j=0;j<9;j++){
        V q=c+az(1.65+j*.152)*6.571;
        if(!clearAt(q,.24))continue;
        scatter(ForestRock,q,j,1.572,1.42);
        V bud=q+Y*rnd(1.46,2.196);
        rod(q,bud,.069,Sprig,6);
        scatter(WaterLily,bud,j,.917,1.03);
        illuminate(bud+Y*.151,2.95);
    }
}
inline void enrich(){
    seed=39130;
    pond();ford();cistern();wheel();fiddleheads();spring();hollow();pulley();archGarden();
    V c=center(10)+Y*.069;
    scatter(LilyPad,c,1.06,5.11,.581,1.07);
    for(float k:signs){
        V p=c+X*k*3.291-Z*2.023;
        if(clearAt(p,.36)){
            scatter(WaterLily,p+Y*.084,k,1.41,1.734);
            illuminate(p+Y*.61,1.56);
        }
    }
}
}

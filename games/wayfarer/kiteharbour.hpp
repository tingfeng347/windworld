#pragma once
#include "aerodrome.hpp"
#include "dockprops.hpp"
#include "windcraft.hpp"
#include "parterre.hpp"

namespace parterre::harbour {
// Taut at the seam, free at the trailing edge. The second part of the
// vertex tint is reserved for the wind weight on joint 18.
inline void ribbonFlag(V tip,float width,float length,int dye,float phase){
    Scope moving({},18);
    auto node=[&](float u,float v,int m){
        auto pointOn=[&](float s,float t){
            float trail=s*length*(1-.221f*s*s*s*(1-std::abs(2*t-1)));
            return tip+X*trail+Y*((.5f-t)*width+.159f*s*sinf(6.77f*s+phase))
                +Z*(s*.472f*sinf(8.99f*s+.348f*t+phase));
        };
        V p=pointOn(u,v);
        V n=norm(cross(pointOn(u,v+.004f)-p,pointOn(u+.004f,v)-p));
        return point(p,n,m,.16f+1.735f*u);
    };
    for(int i=0;i<26;i++)for(int j=0;j<10;j++){
        float u=i/26.f,v=j/10.f;
        int m=j==0||j==9||i==2||i==21?Braiding:dye;
        if(std::abs(i-8)+std::abs(j-5)<4)m=CanvasSail;
        if(std::abs(i-8)+std::abs(j-5)<2)m=Prussian;
        quad(node(u,v,m),node(u,v+.1f,m),node((i+1)/26.f,v+.1f,m),node((i+1)/26.f,v,m));
    }
}
inline void pole(V p,float h,float r){
    rod(p-Y*.17f,p+Y*h,r,Timber,9,1,r*.61f);
    for(float f:{.07f,.14f,.67f,.862f,.981f})
        disc(p+Y*h*f,Y,r*(f>.42f?.941f:1.24f),r*(f>.24f?.623f:1.45f),Brass,10);
    for(int j=0;j<8;j++)torus(p+Y*(h*.192f+j*.041f),Y,r*.918f,.027f,Weave,10,4);
    ball(p+Y*h,r*1.17f,SunBrass,8);
}
inline void edge(V p){
    rosette(p,2.073f,false);
    for(int i=0;i<20;i++){
        auto pointAt=[&](int j){return p+az(T*j/20)*3.203f;};
        V a=pointAt(i),b=pointAt(i+1);
        V toRoad=norm(horizontal(center(28)-p));
        if(dot((a+b)*.5f-p,toRoad)>2.45f)continue;
        auto h=Y*.97f;
        join(a,Y,1.077f,.094f,Trunk);
        for(float f:{.54f,1.f})
            cord(a+h*f,a*.71f+b*.29f+h*(f-.17f),a*.29f+b*.71f+h*(f-.17f),b+h*f,.038f,Weave,6,4);
        if(dot(b-p,toRoad)>2.38f)join(b,Y,1.077f,.094f,Trunk);
    }
    for(int i=0;i<14;i++){
        V d=az(i*T/14),a=p+d*3.047f-Y*.447f,b=p+d*1.924f-Y*2.181f;
        beam(a,b,.173f,Timber);
        if(i%2)rod(b,p-Y*3.54f,.322f,Brass,7,.924f,.164f);
    }
    disc(p-Y*1.851f,Y,2.044f,.513f,Bark,14);
    disc(p-Y*2.086f,Y,2.04f,.186f,Brass,14);
    orb(p-Y*2.216f,{1.517f,1.115f,1.517f},Indigo,12);
    lantern(p-Y*3.487f,1.34f);
}
// A shallow racing skiff. Each clinker strake overlaps the one below
// it, with a pair of rails, interior foot boards and a curved keel.
inline void skiff(V where,float heading){
    Scope craft(move(where)*turn(Y,heading));
    auto shell=[](float u,float f,float sign){
        float section=sinf(Pi*u);
        float w=(.37f+.923f*f)*powf(std::max(.0f,section),.632f);
        return V{(u-.5f)*9.37f,1.419f*f-.792f+.527f*sq(u-.432f)*3.54f,w*sign};
    };
    for(float s:signs){
        for(int k=0;k<23;k++){
            float u=k/23.f,v=(k+1)/23.f;
            for(int j=0;j<6;j++){
                float a=j/6.f,b=(j+1)/6.f;
                V l=shell(u,a,s),r=shell(v,a,s),p=shell(u,b,s),q=shell(v,b,s);
                ribbon(l,r,q,p,j==3?TealSilk:j==4?Linen:j==5?Mahogany:j%2?Stitch:Timber);
                filament(p,q,j==5?.057f:.018f,j>=3?Brass:Bark);
            }
            if(k%3==1){
                V peg=shell(u,.72f,s);
                rod(peg,peg+Z*s*.08f,.065f,GoldLeaf,6);
                V q=shell(u,.99f,s);
                rod(q,q+Y*.372f,.048f,Timber,6);
            }
        }
        windfigures::wire(32,[&](float t){return shell(t,1,s)+Y*.326f;},.044f,Brass);
        for(float k:{.15f,.77f}){
            auto a=shell(k,1,s);
            cord(a,a+Y*1.55f-Z*s*.382f,V{-.77f,3.143f,.27f*s},{-.77f,5.923f,0},.023f,Weave,11,5);
        }
    }
    for(int j=0;j<24;j++){
        const float t=(j+.5f)/24;
        V a=shell(t,.48f,1),b=shell(t,.48f,-1);
        beam(a,b,.36f,j%2?Timber:Plank,Y,.107f);
    }
    pole({-.77f,0,0},6.327f,.117f);
    V head={-.784f,6.099f,0},a={-.914f,1.133f,0},b={3.126f,1.582f,0};
    beam(a-X*.289f,b,.127f,Bark);
    vaults::yard::lateen(head,a,b,.848f,CrimsonSail,false);
    vaults::yard::lateen(head-Y*1.319f,a+Y*.22f,V{-3.913f,1.764f,0},-.521f,Prussian,false);
    ribbonFlag(head+Y*.049f,.487f,2.675f,CrimsonSail,1.61f);
    for(float u:{0.f,1.f}){
        V stern=shell(u,1,1);
        lantern(stern+Y*.433f,1.18f);
        rod(stern,stern+Y*.441f,.101f,Bark,7);
    }
    for(float s:signs){
        V a=V{s*1.694f,-1.182f,0};
        rod(a+Y*1.173f,a,.112f,Timber,8);
        disc(a,Y,.504f,.479f,TealSilk,10);
        torus(a-Y*.237f,Y,.46f,.067f,Brass,12,5);
        Scope axle({},spin(a,s*1.824f,Y));
        for(int i=0;i<5;i++){
            V d=az(T*i/5.f),v=cross(Y,d);
            V q=a+d*1.88f;
            ribbon(a,a+d*1.145f+v*.291f+Y*.09f,q,q-v*.341f-Y*.092f,Filigree);
        }
    }
}
inline void haven(){
    V cradle={-52.146f,12.783f,51.21f};
    skiff(cradle,.217f);
    for(float s:signs){
        V post=rimPoint(24,213+s*10.084f,.317f);
        skyport::mooring(post,1.431f);block(post,.209f);
        V a=post+Y*.751f;
        V b=cradle+turn(Y,.217f)(V{2.47f*s,.754f,.911f});
        cord(a,a*.682f+b*.318f-Y*1.313f,a*.228f+b*.772f-Y*.989f,b,.062f,Weave,14,6);
    }
    auto rack=[](V pos,float angle){
        Scope frame(move(pos)*turn(Y,angle));
        for(float s:signs){
            V r=X*(s*1.527f);
            pole(r,3.596f,.143f);
            block(r,.185f);
            beam(r+Y*2.573f,r*.591f+Y*3.326f,.125f,Bark);
        }
        beam({-1.873f,3.319f,0},{1.873f,3.319f,0},.156f,Bark);
        for(int j=-1;j<=1;j++){
            V tip={j*.839f,3.205f,0};
            rod(tip,tip-Y*.483f,.025f,Brass,6);
            lantern(tip-Y*.503f,j?1.081f:1.346f);
        }
    };
    rack(rimPoint(24,27,1.622f),3.61f);
    rack(rimPoint(25,95,1.764f),-1.45f);
    for(auto [angle,site]:{std::pair{88,24},{303,25},{69,29}}){
        V p=rimPoint(site,angle,1.04f);
        Scope post(move(p)*turn(Y,angle*Pi/180-Pi));
        vaults::yard::mooring();
        for(int j=-1;j<=1;j++)block(X*(j*.616f),.413f);
        for(float s:signs){
            V q=X*s*1.427f;
            skyport::barrel(q,.812f);block(q,.387f);
        }
    }
}
inline void weatherPost(V p,float heading,float scale){
    Scope frame(move(p)*turn(Y,heading)*Frame{X*scale,Y*scale,Z*scale});
    pole(O,5.498f,.243f);
    block(O,.371f*scale);
    auto top=Y*5.538f;
    auto turntable=Y*4.213f+Z*.48f;
    beam(Y*4.216f,turntable,.157f,Bark);
    torus(turntable,Z,1.431f,.046f,Brass,36,6);
    {
        Scope blades({},spin(turntable,1.178f));
        for(int i=0;i<8;i++){
            V d=radial(T*i/8),side=cross(Z,d);
            V tip=turntable+d*1.369f;
            rod(turntable,tip,.032f,Brass,5);
            auto section=[&](float u,float v){
                return turntable+d*(.374f+.922f*u)+side*(.143f+.387f*u)*v+
                       Z*(.231f*u*v+.066f*sinf(Pi*u));
            };
            patch(4,5,section,i%2?CrimsonSail:Linen);
        }
        disc(turntable,Z,.232f,.291f,Brass,9);
        ball(turntable+Z*.129f,.149f,Glow,7);
    }
    disc(top,Y,.214f,.217f,Linen,9);
    rod(top,top+Y*.918f,.051f,Brass,7);
    lantern(top+Y*.898f,.852f);
    ribbonFlag(top+Y*.49f,.677f,3.71f,CrimsonSail,.148f);
}
inline void aerie(){
    V p=rimPoint(26,116,1.334f);
    weatherPost(p,-1.12f,1.29f);
    weatherPost(rimPoint(29,329,1.182f),2.46f,.914f);
    for(auto [angle,site]:{std::pair{257,26},{187,29}}){
        V q=rimPoint(site,angle,1.32f);
        Scope frame(move(q)*turn(Y,angle*Pi/180+2.089f));
        vaults::yard::spyglass();block(O,.513f);
    }
    // The run of coloured cloth is visible from both decks of the harbour.
    V base=rimPoint(27,293,1.04f);
    {
        Scope frame(move(base)*turn(Y,.117f));
        for(int j=0;j<5;j++){
            V p=V{.72f*std::abs(j-2),0,(j-2)*1.681f};
            float h=7.049f-.923f*std::abs(j-2);
            pole(p,h,.127f);block(p,.228f);
            ribbonFlag(p+Y*(h-.697f),.951f,3.96f+.32f*j,j%2?Prussian:CrimsonSail,.812f*j);
            lantern(p+Y*(h+.149f),.742f);
        }
    }
    for(int j=0;j<3;j++){
        V reel=rimPoint(27,136+j*12,1.022f);
        windcraft::bobbin(reel,.307f,.837f+.212f*j,j%2?Indigo:CrimsonSail);
        block(reel,.33f);
    }
}
inline void anchorage(){
    V p=deck(0),dir=norm(center(28)-p);
    Scope frame(move(p)*turn(Y,atan2f(dir.x,dir.z)));
    V head=Y*5.883f-Z*2.623f;
    for(float s:signs){
        V foot=X*(s*2.42f)-Z*1.499f;
        pole(foot,6.14f,.157f);
        block(foot,.25f);
        V tip=foot+Y*5.817f;
        lantern(tip+Y*.617f,.827f);
        beam(tip,head,.203f,Trunk);
        beam(tip-Y*1.183f,head*.618f+tip*.382f,.157f,Timber);
        rod(foot+Y*2.871f,head,.044f,Weave,6);
        disc(foot+Y*2.877f,Y,.194f,.136f,Brass,9);
    }
    beam(head,head-Z*2.794f,.35f,Trunk);
    V top=head-Z*2.25f;
    disc(top,Z,.442f,.386f,Brass,14);
    disc(top+Z*.243f,Z,.296f,.143f,Bark,14);
    V ring=top-Y*2.07f;
    for(int i=0;i<9;i++)torus(top-Y*(.213f*i),i%2?Z:X,.152f,.047f,GoldLeaf,12,6);
    torus(ring,Z,.408f,.113f,SunBrass,19,7);
    V base=ring-Y*3.076f;
    rod(base,ring-Y*.386f,.127f,Metal,11,1,.161f);
    V hinge=ring-Y*1.12f;
    beam(hinge-X*1.224f,hinge+X*1.224f,.183f,Bark);
    for(float s:signs){
        V tip=base+X*s*1.554f+Y*1.26f;
        cord(base,base+X*(s*1.022f),tip-Y*.764f,tip,.157f,Metal,14,8);
        triFace(tip+Y*.423f,tip+X*.291f*s-Y*.181f,tip-X*.442f*s-Y*.24f,Brass);
        disc(hinge+X*(s*.887f),X,.184f,.164f,GoldLeaf,9);
    }
    disc(base,Z,.307f,.333f,Brass,10);
    ball(base+Z*.2f,.177f,Light,8);
}
inline void kiteDeck(){
    V p=deck(1),d=norm(center(28)-p);
    Scope frame(move(p)*turn(Y,atan2f(d.x,d.z)));
    for(float s:signs){
        V root=X*(s*2.427f)-Z*.724f;
        skyport::mooring(root,1.336f);block(root,.233f);
        windcraft::bobbin(root+Y*1.071f,.183f,.481f,s<0?Indigo:Vermilion);
        V tip=X*(s*3.279f)-Z*(s>0?4.1f:5.112f)+Y*(s>0?8.627f:6.419f);
        // Only the kite and top of its line drift. Keep the twist at
        // the reel firmly attached even this high above sea level.
        windcraft::paperKite(tip,1.216f,-s*.317f,s<0?TealSilk:Vermilion,Calico,true);
        V bottom=root+Y*1.259f;
        Scope drift({},18);
        cord(bottom,bottom-Y*.452f-Z*3.5f,tip-Y*4.13f,tip,.027f,Weave,19,5);
    }
    V bench=-Z*2.196f;
    Scope rig(move(bench));
    vaults::yard::ropeDrum(true);
    for(int j=-1;j<=1;j++)block(X*(j*.795f),.603f);
}
inline void decorate(){
    haven();
    aerie();
    anchorage();
    kiteDeck();
    for(int bay=0;bay<2;bay++)edge(deck(bay));
    for(int i=24;i<30;i++){
        border(i,3);
        for(int j=0;j<21;j++){
            V q=rimPoint(i,j*360.f/21,.376f);
            if(!room(q,.244f))continue;
            scatter(j%2?BellFlower:PurpleFlower,q,j,.644f,.64f+.817f*sq(sinf(i*j*.833f)));
            scatter(Bracken,q,j+1,.881f,.879f);
        }
    }
}
}

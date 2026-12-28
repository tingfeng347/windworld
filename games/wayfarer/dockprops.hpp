#pragma once
#include "vaultcraft.hpp"

namespace vaults::yard {
inline void ropeDrum(bool horizontal){
    box(Y*.09,{2.17,.177,1.04},Amber);
    V c=Y*.962,axis=horizontal?X:Y;
    if(horizontal)for(float side:signs){
        V p=X*.817*side;
        beam(p,p+Y*1.094,.219,Mahogany);
        disc(p+Y*.957,X,.319,.227,Patina,11);
        beam(p+Z*.476,p+Y*.856,.114,Amber);
        beam(p-Z*.476,p+Y*.856,.114,Amber);
    }
    if(!horizontal)disc(Y*.29,Y,.543,.291,Leather,11);
    rod(c-axis*.88,c+axis*.88,.219,Timber,9);
    Scope drum({},spin(c,horizontal?-.763:.419,axis,Clockwork));
    for(float side:signs){
        V p=c+axis*(side*.583);
        disc(p,axis,.649,.119,Mahogany,13);
        torus(p+axis*side*.056,axis,.624,.058,Brass,17,5);
        for(int j=0;j<6;j++){
            V e=Z*cosf(j*T/6)+(horizontal?Y:X)*sinf(j*T/6);
            V a=p+axis*side*.101;
            rod(a,a+e*(horizontal?.596:.895),.057,Amber,6);
            ball(a+e*(horizontal?.47:.844),.083,Patina,6);
        }
    }
    strand(148,5,[&](float v){
        V d=Z*cosf(T*v*11)+(horizontal?Y:X)*sinf(T*v*11);
        return c+d*.426+axis*((v-.5f)*1.083f);
    },[](float){return .055f;},Weave);
    V p=c+axis*.979;
    rod(p,p+Z*.586,.067,Patina,8);
    rod(p+Z*.586,p+Z*.586+axis*.32,.076,Amber,8);
}
inline void handcart(){
    for(float s:signs){
        V hub=Y*.452+Z*.546*s;
        torus(hub,Z,.403,.069,Leather,14,6);
        for(int i=0;i<8;i++)filament(hub,hub+radial(T*i/8)*.405,.036,Plank);
        disc(hub,Z,.106,.172,Patina,8);
        beam(hub-X*.87,hub+X*1.65+Y*.33,.112,Timber);
    }
    box(Y*.518,{2.028,.168,1.041},Mahogany);
    for(int j=0;j<4;j++){
        V q=Y*(j/2*.227+.794)+X*((j%2-.5)*.91);
        rod(q-Z*.532,q+Z*.532,.212,j%2?Weave:CanvasSail,11);
        for(float s:signs)disc(q+Z*s*.371,Z,.219,.093,Copper,10);
    }
}
inline void signalRack(int id){
    // The signal books use the same gold, indigo and vermilion as the ship.
    bool high=id==1||id==14;
    float h=high?4.76:3.23;
    for(float s:signs){
        V p=X*.98*s;
        rod(p,p+Y*h,.079,Amber,9);
        ball(p+Y*h,.157,Brass,9);
        disc(p+Y*.21,Y,.167,.368,Patina,9);
    }
    beam(X*(-1.14)+Y*(h-.17),X*1.14+Y*(h-.17),.138,Timber);
    if(id==2){
        for(int j=0;j<5;j++){
            V d=X*((j-2)*.38)+Z*.176;
            V end=d+Y*(2.667f+.54f*j)+X*.14;
            rod(d,end,.128,j%3?Timber:Mahogany,9,1,.064);
            disc(end-Y*.17,Y,.088,.174,Brass,8);
        }
        return;
    }
    if(id==8){
        filament(X*(-.73)+Y*(h-.169),X*.73+Y*(h-.169),.073,Weave);
        for(float s:signs)lantern(X*.541*s+Y*2.424,1.16);
        return;
    }
    int n=id==14?3:1;
    for(int j=0;j<n;j++){
        V p=Y*(h-.209)+X*(n==3?(j-1)*.621:0);
        float len=high?(2.691f-.426f*j):1.777f;
        float width=n==1?1.701:.572;
        auto point=[&](float u,float v){
            float drop=v*len-.497f*v*v*v*fabsf(u-.5f);
            return p+X*(width*(u-.5f)+.071f*sinf(7.1*v))+
                   Z*(.139*sinf(13.41*u+2.67*v)+v*.168)-Y*drop;
        };
        for(int x=0;x<12;x++)for(int y=0;y<10;y++){
            float u=x/12.f,v=y/10.f;
            int color=id==9?Linen:j==1?Tile:Damask;
            if(y==8||!x||x==11||y==1)color=Filigree;
            else if(id==14&&(j==1?y==4:x<4))color=Linen;
            ribbon(point(u,v),point(u+1/12.f,v),point(u+1/12.f,v+.1),point(u,v+.1),color);
        }
    }
    if(id==9)handcart();
    else{
        for(int j=0;j<3;j++){
            V o=Y*.067+X*((j-1)*.49);
            torus(o,Y,.214,.057,Weave,12,5);
            torus(o+Y*.114,Y,.184,.045,Weave,12,5);
        }
    }
}
inline void spyglass(){
    V p=Y*1.578;
    for(int i=0;i<3;i++){
        V q=az(T*(i+.25f)/3)*.567;
        beam(q,p,.093,Mahogany);
        disc(q,Y,.092,.104,Brass,8);
    }
    disc(p,Y,.213,.194,Filigree,11);
    V d=norm(V{-.837,.383,-.49});
    for(int j=0;j<4;j++){
        V a=p+Y*.267+d*(j*.412-.76);
        float r=.119+j*.036;
        rod(a,a+d*.416,r,j%2?Patina:Amber,12);
        disc(a,d,r+.027,.083,Brass,12);
    }
    disc(p+Y*.267+d*.897,d,.226,.063,Glacial,15);
}
inline void mooring(){
    V c=Y*1.49;
    for(int j=0;j<2;j++){
        V p=X*(j?-.669:.658);
        rod(p,p+c,.114,Timber,9);
        disc(p+c,Y,.136,.121,Brass,9);
    }
    beam(c-X*.931,c+X*.931,.158,Amber);
    for(int j=0;j<4;j++){
        V d=X*((j-1.5)*.213);
        torus(d+Y*.823,X,.663,.073,Weave,24,6);
    }
    torus(c+Z*.338-Y*.56,Z,.53,.116,CrimsonSail,27,8);
    for(int j=0;j<4;j++){
        V d=radial(T*j/4),right=cross(d,Z);
        disc(c+Z*.338-Y*.56+d*.529,right,.124,.237,Linen,9);
    }
}
// Reserve a footprint for each piece of machinery on the outer rim.
// The radial direction toward the ship stays open for a clean approach.
inline void workbenches(){
    for(int id=0;id<int(sites.size());id++){
        V p=center(id),toward=norm(horizontal(vessel-p));
        float radius=sites[id].radius-.839f;
        V best{};
        float score=-10;
        for(int i=0;i<80;i++){
            V d=az(T*i/80),n=p+d*radius,right=cross(Y,d);
            // Leave the return portal on the port side of the entrance clear.
            if(id==0&&d.x<.33)continue;
            float align=dot(d,toward);
            if(align<-.715||align>.779||!clearAt(n,.609)||
               !clearAt(n-right*.849,.581)||!clearAt(n+right*.849,.581))continue;
            float rate=1.f-fabsf(align-.041f)+dot(d,cross(Y,toward))*.069f;
            if(rate>score){best=d;score=rate;}
        }
        if(score<0)continue;
        V facing=-best;
        Scope berth({cross(Y,facing),Y,facing,p+best*radius});
        if(id==4||id==5||id==7||id==10||id==16)ropeDrum(id==5||id==7||id==16);
        else if(id==1||id==2||id==8||id==9||id==14)signalRack(id);
        else if(id==12||id==17)spyglass();
        else if(id==6||id==11||id==15)mooring();
        else if(id==13)handcart();
        else{
            scatter(OakBarrel,X*(-.526),1.47,1,1);
            scatter(OakBarrel,X*.442,1.973,.881,.747);
            lantern(X*.438+Y*1.34,.93);
        }
        for(int k=-1;k<=1;k++)block(X*k*.778,.534);
    }
}
} // namespace vaults::yard

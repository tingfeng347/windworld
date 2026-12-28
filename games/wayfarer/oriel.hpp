#pragma once
#include "world.hpp"

// Rotate the actual glass and hand-cut brass rings in place. The engagement
// camera and the picking ray use this same axle, exported with the landscape.
namespace oriel {
struct Instrument {int site; float bearing,distance;};
inline constexpr Instrument instruments[]={
    {13,-52,5.84f},{1,129,4.59f},{20,-62,5.91f},{14,-30,6.09f}
};
inline V pivot;
inline float rotation;
inline const char* names[]={"雪线初阳","月下睡莲","新月千塔","向晚归舟"};
inline void foot(V root,int wood,int base){
    block(root,.57);
    disc(root+Y*.123,Y,.586,.281,base,8);
    disc(root+Y*.294,Y,.446,.077,Brass,8);
    disc(root+Y*.393,Y,.399,.146,wood,8);
    rod(root+Y*.423,root+Y*2.676,.239,wood,10,.93,.185);
    for(float k:{.593f,1.971f,2.438f,2.672f})disc(root+Y*k,Y,k<1?.257:.229,.109,Brass,10);
    disc(root+Y*2.616,Z,.264,.731,Copper,11);
    disc(root+Y*2.616+Z*.379,Z,.177,.075,Brass,11);
}
inline void build(){
    const auto setup=instruments[region];
    V base=center(setup.site)+az(setup.bearing*Pi/180)*setup.distance;
    rotation=setup.bearing*Pi/180+Pi;
    pivot=base+Y*2.615;
    const int wood=std::array{Bark,Trunk,Clay,Indigo}[region];
    const int paint=std::array{Cobalt,Plume,Lapis,Rug}[region];
    const int floorMat=std::array{Stone,Grove,Brick,Plank}[region];
    Scope housing(move(base)*turn(Y,rotation));
    for(int i=-2;i<=2;i++)block({i*.682f,0,0},.499);
    for(float s:signs){
        V root=X*(s*1.925);
        foot(root,wood,floorMat);
        beam(root+Y*.615,root-X*s*1.256+Y*1.192,.185,wood);
        V top=root+Y*2.86;
        if(region==0){
            rod(top,top+Y*.632,.321,Midnight,8,.92,.057);
            rod(top+Y*.149,top+Y*.764,.284,Snow,8,1,.021);
            ball(top+Y*.832,.092,Light,7);
        }else if(region==1){
            for(int j=0;j<3;j++){
                V d=norm(Y+X*(j-1)*s*.728);
                orb(top+d*.387,{.114,.437,.127},j==1?Moss:Fern,10,1,cross(d,Z),d,Z);
            }
            ball(top+Y*.446+Z*.21,.134,Glow,8);
        }else if(region==2){
            orb(top+Y*.305,{.313,.391,.311},Lapis,12);
            disc(top+Y*.291,Y,.352,.091,Brass,12);
            rod(top+Y*.548,top+Y*.898,.169,Brass,8,1,.022);
            ball(top+Y*.931,.084,Light,8);
        }else{
            V tip=top+Y*.991;
            rod(top,tip,.057,Brass,8);
            triFace(top+Y*.322,tip,top+X*s*.76+Y*.718,Coral);
            ball(tip,.094,Wick,7);
        }
    }
    box({0,.289,0},{3.637,.417,.723},wood);
    box({0,.51,0},{3.818,.078,.804},Brass);
    for(int i=-9;i<=9;i++){
        V q={.165f*i,.302,.389};
        box(q,{.084,.092,.049},i%3==0?Calico:paint,1,radial(.785f),radial(2.356f),Z);
    }
    Scope face(move(Y*2.615));
    disc(-Z*.169,Z,1.738,.258,wood,60);
    torus(-Z*.272,Z,1.427,.058,Brass,48,6);
    disc(-Z*.33,Z,.436,.121,paint,18);
    for(int i=0;i<12;i++){
        V d=radial(T*i/12),e=cross(Z,d);
        V q=-Z*.325+d*.367;
        triFace(q+e*.149,q-e*.149,q+d*(i%2?.551f:.914f),i%2?Copper:Brass);
    }
    rim({},Z,1.739,.199,.219,paint,84);
    torus(Z*.052,Z,1.827,.063,Brass,80,7);
    torus(Z*.079,Z,1.652,.05,Copper,80,7);
    for(int i=0;i<48;i++){
        V d=radial(T*i/48);
        if(i%4==0){
            V p=d*1.738+Z*.128;
            box(p,{.101,.099,.073},i==12?Light:Brass,1,radial(T*i/48+.785),radial(T*i/48+2.356),Z);
            ball(p+Z*.058,.039,Linen,6);
        }else beam(d*1.782+Z*.119,d*1.702+Z*.119,.027,Calico);
    }
    // A fixed, luminous index at twelve o'clock.
    triFace(Y*2.023+Z*.19-X*.201,Y*2.023+Z*.19+X*.201,Y*1.571+Z*.19,Brass);
    triFace(Y*1.97+Z*.203-X*.121,Y*1.97+Z*.203+X*.121,Y*1.68+Z*.203,Light);
    for(int j=0;j<3;j++){
        Scope rotary({},21+j);
        float inner=.54f*j,outer=inner+.54f;
        // Slightly stepped faces let the three plates catch separate rim lights.
        V c=Z*(.065f-.026f*j);
        if(j==0)disc(c-Z*.055,Z,outer-.021f,.111,Enamel,64);
        else rim(c-Z*.052,Z,inner+.27f,.509f,.104,Enamel,80);
        torus(c+Z*.016,Z,outer-.008f,.019,Brass,72,5);
        if(j>0)torus(c+Z*.018,Z,inner+.026f,.013,Midnight,72,5);
        for(int k=0;k<12;k++){
            V d=radial(T*k/12),q=c+d*(outer-.069)+Z*.039;
            if(k==3){
                box(q,{.089,.091,.034},Brass,1,radial(.785),radial(2.356),Z);
                ball(q+Z*.029,.039,Light,8);
            }else ball(q,.016,Copper,6);
        }
    }
    disc(Z*.114,Z,.096,.086,Brass,12);
    orb(Z*.155,{.065,.065,.045},Light,10);
    illuminate(Y*.47+Z*.592,1.63);
}
} // namespace oriel

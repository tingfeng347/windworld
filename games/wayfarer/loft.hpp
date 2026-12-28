#pragma once
#include "world.hpp"

namespace vaults::yard {
// One bent of the hangar in local coordinates. Two curved laminated chords
// close around a Warren truss and have different bronze straps at the spring.
inline V rib(float side,float u,float inset=0){
    float a=u*Pi*.5f;
    return X*(side*(38.74f-inset)*cosf(a))+Y*(16.51f+(30.7f-inset)*sinf(a));
}
inline void bent(){
    for(float s:signs){
        V leg=X*(s*38.74);
        box(leg+Y*.48,{1.59,33.12,1.937},Mahogany);
        for(float u:{-8.41f,.7f,7.54f,13.41f,16.46f}){
            V p=leg+Y*u;
            box(p,{1.79,.419,2.091},Amber);
            box(p+Y*.087,{1.823,.097,2.155},Patina);
        }
        beam(leg+Y*.963,leg+Y*16.121-X*(s*3.079),.887,Bark,Z,.794);
        for(int i=0;i<16;i++){
            float a=i/16.f,b=(i+1)/16.f;
            V outer=rib(s,a),up=rib(s,b),inner=rib(s,a,2.56),down=rib(s,b,2.56);
            beam(outer,up,1.32,Bark,Z,1.817);
            beam(inner,down,.757,Amber,Z,1.337);
            beam(outer,inner,.334,Timber,Z,.43);
            if(i%2)beam(outer,down,.283,Amber,Z,.51);
            else beam(inner,up,.283,Amber,Z,.51);
            for(float z:signs){
                filament(inner+Z*(z*.626),down+Z*(z*.626),.073,Patina);
                disc(inner+Z*(z*.716),Z,.189,.143,Filigree,8);
                disc(outer+Z*(z*.932),Z,.244,.163,Copper,9);
            }
        }
        V corner=rib(s,.116,2.53);
        beam(leg+Y*9.61,corner,.918,Mahogany,Z,1.17);
        beam(leg+Y*13.12,corner,.251,Filigree,Z,.769);
    }
    box(Y*45.67,{2.37,3.82,2.06},Mahogany);
    for(float s:signs){
        V p=Y*45.61+Z*s*1.137;
        torus(p,Z,.851,.123,Patina,18,5);
        disc(p,Z,.471,.213,Copper,8);
        for(int k=0;k<6;k++)beam(p,p+radial(T*k/6)*.831,.087,Brass,Z);
    }
}

inline void barrel(){
    for(int j=0;j<12;j++){
        auto staves=[&](float u,float v){
            return Y*(v*1.41)+az(T*(j+u*.979)/12)*(.429+.081*sinf(Pi*v));
        };
        patch(1,6,staves,j%3?Timber:Amber,.72f+.13f*(j%3));
    }
    for(float h:{.059f,.316f,1.069f,1.362f}){
        float r=.44f+.081f*sinf(Pi*h/1.41f);
        disc(Y*h,Y,r,.079,Indigo,12);
        torus(Y*(h+.018),Y,r,.016,Patina,12,4);
    }
    disc(Y*1.41,Y,.426,.047,Plank,12);
    for(int j=-2;j<=2;j++){
        float z=sqrtf(.421f*.421f-j*j*.138f*.138f);
        V a=Y*1.438+X*j*.138;
        filament(a-Z*z,a+Z*z,.011,Leather);
    }
    disc(Y*1.458+Z*.248,Y,.051,.042,Bark,8);
}
inline void blockWheel(){
    disc(O,Z,.457,.236,Indigo,16);
    disc(O,Z,.149,.407,Patina,11);
    for(float z:signs){
        V a=Z*z*.141;
        torus(a,Z,.438,.057,Patina,17,5);
        for(int i=0;i<6;i++)filament(a,a+radial(i*T/6)*.407,.03,Amber);
        ball(a+Z*z*.084,.083,Brass,7);
    }
}
} // namespace vaults::yard

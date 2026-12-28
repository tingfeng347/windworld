#pragma once
#include "meridian.hpp"

namespace meridian {
// A stepped silhouette on the far side of the water. The arcades beneath
// the two hill towns are cut entirely through, including in moonlight.
inline void hangingCity(){
    Scope horizon({},126);
    auto state=seed;
    seed=93667;
    const V bank{-90,-2.36f,-138};
    for(float s:signs){
        V footing=bank+V{38*s,0,6*s};
        for(int level=0;level<3;level++){
            V ledge=footing+V{s*2.3f*level,0,-level*4.37f};
            float top=7.13f+7.2f*level;
            float r=15-2*level;
            crag(ledge,r*1.11f,top,Brick,.887f,14,.138f,.746f);
            disc(ledge+Y*top,Y,r+.16f,.956f,Clay,13);
            disc(ledge+Y*(top+.417f),Y,r+.09f,.256f,Sand,13);
            for(int k=-3;k<=3;k++){
                float a=.369f*k-.21f*s;
                V thick=az(a),base=ledge+thick*(r-1.8f)+Y*top;
                Scope angle(move(base)*turn(Y,a));
                float h=3.79f+rnd(-.41f,2.f);
                int color=(k+level)%3?Chalk:Clay;
                box(Y*h*.5f,{4.41f,h,3.61f},color,.85f);
                box(Y*h,{4.53f,.29f,3.85f},Sand);
                box(Y*(h-.36f),{4.493f,.32f,3.723f},(k&1)?Tile:Lapis);
                for(float w:signs){
                    V q{w*.998f,h*.538f,1.823f};
                    box(q,{.849f,1.94f,.071f},Indigo);
                    box(q+Z*.047f,{.57f,1.473f,.058f},rnd()>.28f?Wick:Lapis);
                }
                if((k+level)%3==0){
                    orb(Y*h,V{1.698f,1.843f,1.698f},level%2?Tile:Lapis,13);
                    rod(Y*(h+1.24f),Y*(h+2.584f),.112f,Brass,7);
                    ball(Y*(h+2.62f),.222f,Light,7);
                }
            }
        }
        minaret(footing+V{s*1.73f,20,-7.38f},11.16f,2.28f);
        minaret(footing+V{-7.4f*s,14.74f,1},8.14f,1.41f);
    }
    V start=bank+V{-25,0,5};
    for(int i=0;i<6;i++){
        V p=start+X*(i*10.f);
        arch(p,X,5,12.07f,.616f,Clay,Sand,11);
        box(p+Y*12.69f,V{10.01f,1.396f,2.21f},Clay,.748f);
        box(p+Y*13.27f,V{10.01f,.387f,2.31f},Chalk);
        box(p+Y*13.23f+Z*1.18f,V{10.03f,.48f,.133f},Tile,.727f);
        rod(p-X*5+Y*13.3f,p-X*5+Y*15.87f,.244f,Clay,6);
        ball(p-X*5+Y*15.91f,.311f,Wick,8);
    }
    seed=state;
}
}

#pragma once
#include "sidepaths.hpp"

// All three hoops are similar triangles seen from one point in space.
// The sight line and the rendered model share these numbers with the game.
// Work in metres, then store at 16x for submillimetre seams in the brass.
namespace windfigures {
constexpr float distance=18.8f, radius=7.04f, depth=4.12f;
constexpr float facing[]={-1.77f, -1.517f, .116f, .899f};
constexpr float incline[]={-.107f, .119f, -.137f, -.09f};
constexpr float heights[]={12.65f,13.2f,11.96f,13.33f};
constexpr int farArc=152, body=155;
inline V origin(){return center(sidepaths::dais)+Y*heights[region];}

template<class Curve> void wire(int n,Curve line,float width,int m=GoldLeaf,float f=1,int sides=5){
    strand(n,sides,line,[=](float){return width;},m,f);
}
inline void gear(V p,V axis,float r,int n,float shift=0){
    auto mount=along(p,p+axis);
    Scope gear(mount*turn(Z,shift));
    rim(O,Z,r*.87f,r*.15f,r*.18f,SunBrass,n*3);
    torus(Z*(r*.091f),Z,r*.84f,r*.021f,GoldLeaf,n*3,5);
    for(int i=0;i<n;i++){
        V v=radial(i*T/n);
        box(v*(r*.972f),V{.15f,.196f,.132f}*r,SunBrass,.97f,v,cross(Z,v),Z);
        if(i%2==0)rod(O,v*(r*.862f),.062f*r,GoldLeaf,5,.93f,.038f*r,false);
    }
    disc(O,Z,r*.364f,r*.25f,ClockBronze,14);
    bolt(Z*(r*.13f),Z,r*.226f,GoldLeaf);
    ball(Z*(r*.246f),r*.15f,ArcGem,7);
}
inline void hoops(){
    for(int k=-1;k<=1;k++){
        Scope row({},farArc+k+1);
        float z=k*depth, size=(distance-z)/distance, r=radius*size;
        V p=Z*z;
        int alloy=k==0?GoldLeaf:k==1?SunBrass:ClockBronze;
        torus(p,Z,r,.052f*size,alloy,128,6);
        torus(p+Z*(size*.035f),Z,r+.034f*size,.015f*size,GoldLeaf,128,4);
        for(int i=0;i<24;i++){
            float a=T*i/24;
            V v=radial(a),at=p+v*r;
            if(i==6){
                // All three pins are concentric exactly at the solution.
                rim(at,Z,size*.385f,.064f,.081f,GoldLeaf,24);
                for(int j=0;j<4;j++)rod(at+radial(j*Pi*.5f)*(.27f*size),at+radial(j*Pi*.5f)*(.632f*size),.082f*size,alloy,5,1,.005f);
                ball(at,.281f*size,k<0?AzureJewel:k>0?Hibiscus:ArcGem,12);
                continue;
            }
            if((i+3*k+6)%4==0){
                torus(at,Z,.192f*size,.031f*size,GoldLeaf,16,4);
                ball(at,size*.113f,k<0?AzureJewel:ArcGem,7);
            }else{
                V w=cross(Z,v);
                rod(at-w*(size*.084f),at+w*(size*.084f),size*.086f,GoldLeaf,6);
                if(i%2==0)rod(at,at-v*(.238f*size),.067f*size,SunBrass,4,1,.006f);
            }
        }
    }
}

}

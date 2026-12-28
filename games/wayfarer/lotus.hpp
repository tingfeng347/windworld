#pragma once
#include "windwork.hpp"

namespace windfigures {
// A shallow, fluted cup. Varying the tangent of the blade at either end
// makes the tips curl back past the layer below as the light opens.
inline void petal(int row,int i,int count,float offset){
    float yaw=(i+offset)*T/count;
    Scope flower(turn(Y,yaw),row==0?body:155+row);
    float drift=.13f*sinf(yaw*3.31f+row);
    float out[]={2.158f,4.284f,3.31f,2.293f};
    float radius[]={1.09f,.95f,.618f,.329f};
    float z=radius[row],y=-1.326f+.196f*row;
    float tip[]={.97f,1.595f,2.684f,3.392f};
    float wide[]={1.01f,1.587f,1.315f,1.167f};
    float height=tip[row]+drift, width=wide[row];
    auto vein=[&](float t,float u){
        float bell=powf(std::max(.001f,sinf(Pi*t)),.675f);
        float arc=bell*width;
        float x=u*arc+drift*t*t;
        float h=height*(.481f*t+.519f*t*t)
            +(.53f-.19f*row)*sinf(t*T)*.42f;
        float flute=arc*(.237f*u*u+.018f*cosf(3*Pi*u));
        float lip=arc*(.31f*sinf(t*Pi)-.235f*u*u);
        return V{x,y+h+flute,z+out[row]*(t+.162f*sinf(t*Pi))+lip};
    };
    int m=row==0?(i%3?TeaGlass:MintGlass):row==1?(i%2?Hibiscus:BudGlass):row==2?RoseGlass:(i%2?RoseGlass:ScalePearl);
    patch(12,10,[&](float t,float v){return vein(t,2*v-1);},m,.827f+.214f*cosf(i*3.896f)+.069f*row);
    for(float s:signs){
        wire(14,[&](float t){return vein(t,s);},.017f,GoldLeaf,.968f,4);
    }
    // Ribs on the underside, thinner than the rolled rim.
    wire(12,[&](float t){return vein(t,0);},.011f,row?ScalePearl:GoldLeaf,.91f,4);
    ball(vein(.999f,0),row?.053f:.083f,ArcGem,6);
}
inline void lotus(){
    Scope flower({},body);
    lathe(O,Y,{{0,-2.52f},{.286f,-2.16f},{.76f,-2.049f},{1.079f,-1.72f},
              {1.12f,-1.52f},{1.337f,-1.341f},{1.16f,-.819f},{0,-.566f}},ClockBronze,40);
    for(int i=0;i<3;i++)torus(Y*(-2.136f+.363f*i),Y,.517f+.441f*i,.071f,SunBrass,30,6);
    ball(Y*-2.534f,.189f,ArcGem,12);
    for(int i=0;i<9;i++){
        Scope vines(turn(Y,T*i/9));
        auto curl=[](float t){
            if(t<.517f)return cubic({0,-2.21f,.417f},{.57f,-2.47f,1.15f},{.82f,-1.817f,2.165f},{.39f,-1.326f,2.631f},t/.517f);
            return cubic({.39f,-1.326f,2.631f},{-.13f,-.609f,3.24f},{-.96f,-1.113f,2.883f},{-.52f,-1.54f,2.72f},(t-.517f)/.483f);
        };
        wire(24,curl,.032f,GoldLeaf);
        ball(curl(1),.091f,GoldLeaf,7);
        if(i%2==0){
            V a=curl(.226f),end=a-Y*(.75f+.3f*sinf(i*2.112f));
            rod(a,end,.016f,GoldLeaf,5);
            orb(end,V{.112f,.243f,.112f},ArcGem,8);
        }
    }
    int rows[]={10,11,9,7};
    for(int row=0;row<4;row++)
        for(int i=0;i<rows[row];i++)petal(row,i,rows[row],.373f*row);
    Scope lantern({},159);
    lathe(O,Y,{{0,-1.1f},{.808f,-.76f},{.917f,-.18f},{.462f,.281f},{0,.392f}},SunBrass,24);
    torus(-Y*.138f,Y,.896f,.056f,GoldLeaf,24,6);
    orb(Y*.437f,V{.848f,1.268f,.848f},ArcGem,22,1.28f);
    for(int i=0;i<9;i++){
        float k=i*T/9;
        Scope pollen(turn(Y,k));
        V a{0,-.47f,.724f},b{.347f,1.851f+1.372f*sq(sinf(k*2.74f)),1.521f+.346f*cosf(k*3)};
        cord(a,a+V{.17f,.32f,1.67f},b+V{.224f,-.983f,-.28f},b,.045f,GoldLeaf,17,6,1,.019f);
        ball(b,.128f,ArcGem,10);
        torus(b,Z,.193f,.021f,GoldLeaf,15,4);
        cord(a,a+X*.82f+Y*1.07f,-X*.188f+Y*1.625f+Z*.81f,Y*1.712f,.024f,SunBrass,15,5);
    }
    torus(Y*1.869f,Y,.431f,.048f,GoldLeaf,24,6);
    ball(Y*1.947f,.213f,SunBrass,10);
    for(int i=0;i<4;i++){
        V bloom=az(i*Pi*.5f)*.72f+Y*(2.486f+i*.357f);
        ball(bloom,.106f+.043f*i,ArcGem,10,1.29f);
        torus(bloom,Y,.235f+.049f*i,.021f,GoldLeaf,18,4);
    }
}
}

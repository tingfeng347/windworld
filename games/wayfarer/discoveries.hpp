#pragma once
#include "world.hpp"

// 160..183 address a journal location. Material and region choose the motion
// (wings, folded paper, or a static object revealed by the discovery).
namespace discoveries {
void flight(int which,int count,int m){
    Scope flock({},160+which);
    for(int i=0;i<count;i++){
        float label=float(i+1)/127.5f;
        for(float side:signs){
            if(m==Wing){
                triFace(O,{side*.212f,.031,.219},{side*.262f,0,-.011},m,label);
                triFace(O,{side*.262f,0,-.011},{side*.133f,0,-.189},m,label);
                triFace(O,{side*.133f,0,-.189},{0,0,-.044},m,label);
            }else if(m==Feather){
                ribbon({0,0,.183},{side*.407f,.146,.164},{side*.39f,.046,-.137},{0,0,-.114},m,label);
                triFace({side*.407f,.146,.164},{side*.746f,.03,-.127},{side*.39f,.046,-.137},m,label);
                triFace({0,0,.25},{side*.11f,0,-.183},{side*.163f,0,-.37},m,label);
            }else{
                triFace({0,.041,.236},{side*.192f,0,-.168},{side*.021f,0,-.091},m,label);
                triFace({0,.041,.236},{side*.021f,0,-.091},{0,-.078,-.091},m,label);
            }
        }
    }
}
void snow(){
    // Tie a new scarlet thread between the existing rock antlers.
    {
        Scope ties({},160+12);
        V a=center(12)+Z*5.92+Y*4.74;
        for(int i=0;i<5;i++){
            V b=a+Y*(i*.24);
            cord(b-X*2.24,b-X*1.61-Y*(1+i*.128),b+X*1.39-Y*.92,b+X*2.24,.033,Scarlet,24,4);
        }
        for(int i=0;i<8;i++){
            V q=a+X*(i*.443-1.59)-Y*(.82-.057*(i-4)*(i-4));
            triFace(q-X*.142,q+X*.142,q-Y*.436,i%2?Flag:Weave);
        }
    }
    {
        V p=center(14)+V{0,8.36,0};
        rod(p-Y*3,p+Y*.7,.108,Brass,9);
        Scope wind({},spin(p,.64,Y,14));
        rod(p-X*1.64,p+X*1.96,.07,Metal,6);
        triFace(p+X*1.48-Y*.376,p+X*1.48+Y*.376,p+X*2.38,Brass);
        for(float y:{-.13f,.16f})ribbon(p-X*1.11+Y*y,p-X*1.73+Y*y,p-X*2.093+Y*y*3,p-X*1.4+Y*y*3,Brass);
    }
    flight(19,13,Letter);
}
void forest(){
    flight(16,38,Wing);
    flight(19,18,Letter);
    flight(21,19,Letter);
    Scope lit({},160+4);
    for(float s:signs){
        V a=center(4)+X*s*2+Y*3.81,b=center(22)+X*s*2+Y*4.14;
        auto at=[&](float t){return mixLinear(a,b,t)-Y*(1.22*sinf(Pi*t));};
        for(int i=0;i<26;i++){
            V q=at(i/26.f),r=at((i+1)/26.f);
            filament(q,r,.039,Brass);
            if(i%2==0)lantern(q-Y*.314,.84,i%4?Light:Glow);
        }
        rod(a-Y*3.93,a+Y*.21,.108,Timber,7);
        rod(b-Y*4.23,b+Y*.21,.108,Timber,7);
    }
}
void city(){
    flight(14,23,Feather);
    {
        Scope water({},160+5);
        for(auto& r:roads){
            if(r.kind!=Canal)continue;
            for(int i=0;i+1<int(r.points.size());i++){
                auto& line=r.points;
                V d=sideOf(line,i),e=sideOf(line,i+1);
                for(float s:signs){
                    V a=line[i]+d*s*(r.width-.457f)+Y*.041;
                    V b=line[i+1]+e*s*(r.width-.457f)+Y*.041;
                    ribbon(a-d*.267,a+d*.267,b+e*.267,b-e*.267,Oasis);
                }
            }
        }
    }
    {
        Scope tile({},160+8);
        V p=center(8)+Y*.053;
        disc(p,Y,1.84,.072,Jade,12);
        for(int i=0;i<16;i++){
            V a=p+Y*.054,d=az(T*i/16);
            triFace(a,a+d*1.76,a+az(T*(i+.73f)/16)*.884,i%2?Brass:Calico);
        }
    }

}
void sky(){
    flight(5,19,Feather);
    flight(8,23,Letter);
    flight(13,16,Letter);
    flight(18,32,Wing);
}
inline void build(){
    if(region==0)snow();else if(region==1)forest();else if(region==2)city();else sky();
}
}

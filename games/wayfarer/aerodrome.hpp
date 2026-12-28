#pragma once
#include "terrain.hpp"

namespace skyport {
inline void mooring(V p,float scale=1){
    rod(p,p+Y*.73*scale,.143*scale,Bark,9,1,.127*scale);
    disc(p+Y*.693*scale,Y,.18*scale,.141*scale,Brass,9);
    for(int i=0;i<4;i++)
        torus(p+Y*scale*(.263f+i*.065f),Y,.154*scale,.035*scale,Weave,10,4);
}
inline void barrel(V p,float scale){
    auto pt=[&](float u,float v){
        float radius=(.389f+.063f*sinf(Pi*v))*scale;
        return p+az(T*u)*radius+Y*scale*v*1.068;
    };
    patch(16,5,pt,Timber,.85f,1,true);
    disc(p+Y*1.05*scale,Y,.384*scale,.032*scale,Bark,16);
    for(int i=0;i<16;i++)for(int j=0;j<4;j++){
        V a=pt(i/16.f,j/4.f),b=pt(i/16.f,(j+1)/4.f);
        filament(a,b,.012*scale,Leather);
    }
    for(float t:{.103f,.262f,.801f,.946f}){
        float width=(.395+.062f*sinf(Pi*t))*scale;
        rim(p+Y*1.069*scale*t,Y,width,.033*scale,.067*scale,Ash,16,.95);
    }
    torus(p+Y*1.066*scale,Y,.38*scale,.022*scale,Brass,18,4);
}
inline void portico(V p,float radius,float h,V direction){
    V q=p+direction*(radius-.139),side=cross(Y,direction);
    for(float s:signs){
        V post=q+side*s*1.12;
        rod(post,post+Y*2.78,.16,Bark,9);
        beam(post+Y*2.47,q+Y*3.31,.204,Timber);
        lantern(post+Y*2.42+direction*.361,.74);
    }
    box(q+Y*1.31,{2.22,2.71,.28},Timber,1,side,Y,direction);
    for(int i=-4;i<=4;i++)box(q+Y*1.31+side*(i*.241)+direction*.147,
        {.037,2.63,.056},Bark,.84,side,Y,direction);
    disc(q+Y*1.96+direction*.156,direction,.412,.098,Light,16);
    torus(q+Y*1.96+direction*.23,direction,.412,.061,Brass,18,6);
    for(int i=0;i<3;i++)box(q+direction*(.31+i*.29)+Y*(.22-.076*i),
        {2.34f+.22f*i,.174,.353},Stone,1,side,Y,direction);
    for(int k=0;k<3;k++){
        float y=h*(.35f+.203f*k);
        V a=p+Y*y+direction*radius*(1-.115*(k+1));
        disc(a,direction,.47,.288,Light,16);
        torus(a+direction*.18,direction,.465,.068,Brass,19,5);
        beam(a+direction*.206+side*.467,a+direction*.206-side*.467,.06,Bark);
    }
}
inline void gallery(V p,float r,int n,bool glass){
    disc(p,Y,r+.21,.234,Timber,n);
    rim(p-Y*.18,Y,r,.16,.217,Brass,n);
    for(int i=0;i<n;i++){
        V d=az(T*i/n),next=az(T*(i+1)/n);
        V q=p+d*r;
        rod(q,q+Y*1.269,.061,Ash,6);
        for(float y:{.55f,1.14f})filament(q+Y*y,p+next*r+Y*y,.049,glass?Brass:Timber);
        if(i%3==0)beam(q-Y*.12,p+d*(r*.695f)-Y*1.024,.131,Bark);
    }
}
inline void mailroom(){
    V p=center(13);
    for(int i=0;i<16;i++){
        V d=az(T*i/16),across=cross(Y,d),q=p+d*6.48;
        if(!clearAt(q,2.11))continue;
        block(q,1.64);
        Scope house(move(q)*turn(Y,T*i/16+Pi));
        box(Y*1.64,{3.58,3.28,2.62},Linen);
        for(float s:signs){
            beam({0,4.74,0},{s*2.14f,3.05,0},.236,Copper,Z,3.12);
            triFace({-1.74,3.19,s*1.31f},{1.74,3.19,s*1.31f},{0,4.72,s*1.31f},Timber);
            for(float t:signs)box({1.74f*s,1.66f,t*1.29f},{.183,3.4,.181},Bark);
        }
        box({-.73,1.16,1.352},{1.12,2.32,.16},Indigo);
        box({-.73,1.35,1.45},{.67,.083,.059},Brass);
        box({.74,1.58,1.36},{1.18,1.29,.211},Light);
        for(int i=-2;i<3;i++)box({.74f+i*.267f,1.58,1.49},{.056,1.29,.06},Bark);
        disc({0,3.716,1.35},Z,.42,.143,Light,16);
        torus({0,3.716,1.431f},Z,.421,.044,Brass,16,5);
        lantern({-1.36,2.36,1.61},.85);
        box({.81,1.44,2.22},{.83,.74,.485},Scarlet);
        box({.81,1.634,2.476},{.57,.088,.066},Shadow);
        rod({.81,0,2.22},{.81,1.106,2.22},.118,Timber);
        (void)across;
        break;
    }
}
inline void portDetail(){
    mailroom();
    for(auto& s:sites){
        if(!s.outline.empty())continue;
        for(int i=0;i<38;i++){
            V d=az(i*2.4f);
            V p=s.p+d*(s.radius+.174f);
            if(nearest(p,false)<.82f)continue;
            float a=i*2.4f;
            if(i%3==0){
                scatter(VioletRock,p-Y*.49,a,1.64,1.2);
                scatter(HangingLeaf,p-Y*.54,a,.72,1.01);
            }
            if(i%4==0)scatter(Thicket,p-Y*.094,a,1.29f,.83f,.91);
            if(i%2==0){
                float length=rnd(2.58,7.41);
                V origin=p-Y*1.31-d*.48;
                scatter(ShardModel,origin,a,rnd(.76,1.57),length/4.6f);
            }
        }
    }
    for(int k:{1,3,8,14,18}){
        auto& s=sites[k];
        for(int i=0;i<93;i++){
            float a=i*2.4f;
            V q=s.p+az(a)*rnd(s.radius*.56,s.radius);
            if(!clearAt(q,.012))continue;
            float h=rnd(.44,1.16);
            scatter(i%3?PurpleFlower:BellFlower,q,a,.83f,h);
            if(k==18&&i%4==0){
                V low=q-Y*7.13;
                scatter(HangingLeaf,q,i*.81,1.3,1.71);
                filament(q,low,.035,Timber);
                lantern(low,.91);
            }
        }
    }
    for(int k:{0,3,7,9,13,15,19,20}){
        V p=center(k);
        for(int i=0;i<14;i++){
            V d=az(T*i/14),q=p+d*(sites[k].radius-.36);
            if(!clearAt(q,.359f))continue;
            mooring(q,1.34);
            V b=p+az(T*(i+1)/14)*(sites[k].radius-.36);
            if(!clearAt(b,.359f))continue;
            cord(q+Y*.83,q+Y*.21,b+Y*.21,b+Y*.83,.048,Weave,9,5);
        }
    }
    V p=center(16)-Z*9.43;
    for(int i=0;i<16;i++){
        V d=az(T*i/16),q=p+d*6.46;
        float h=i%2?4.73f:7.63f;
        if(q.z>p.z+3.52f)continue;
        rod(q,q+Y*h,.293,Metal,9,.85,.19);
        for(float y:{.53f,h-.21f})disc(q+Y*y,Y,.421,.217,Brass,10);
        lantern(q+Y*(h+.37),1.24);
        V next=p+az(T*(i+1)/16)*6.46;
        if(next.z<=p.z+3.52f)arch((q+next)*.5,norm(next-q),len(next-q)*.5,4.58,.19,Linen,Brass,9);
    }
    // Weather vane and navigation instruments on the harbor landing.
    V marker=center(0)-X*5.69+Z*1.09;
    block(marker,.19);
    rod(marker,marker+Y*3.66,.089,Leather,8);
    for(int i=0;i<3;i++){
        V q=marker+Y*(2.83f-.46f*i);
        V side=az(1.69f+i*2.29f);
        beam(q-side*.07,q+side*1.36,.136,i%2?Indigo:Timber,Y,.297);
        V t=q+side*1.36;
        triFace(t+Y*.249,t+side*.34,t-Y*.249,i%2?Indigo:Timber);
    }
    lantern(marker+Y*3.71,1);
    for(int i=0;i<8;i++){
        V p=center(0)+X*5.19+Z*(i*1.05-2.23);
        if(!clearAt(p,.37))continue;
        barrel(p,.84f+.119f*(i%3));
        if(i==0||i==6)lantern(p+Y*1.31,.88);
    }
}
}

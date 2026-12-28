#pragma once
#include "wilds.hpp"

// Shared joinery. All dimensions are meters. The front of each workshop
// faces local +Z and all openings are actually absent from the wall mesh.
namespace wilds::craft {
struct Workshop {
    uint32_t previous=seed;
    Scope room{shelter.base};
    Workshop(){seed=47104+region*18117;}
    ~Workshop(){seed=previous;}
};
inline void boards(float w,float d,int mat=Plank){
    int n=int(ceilf(2*w/.43f));
    float step=2*w/n;
    box({0,-.15,0},{2*w,.32f,2*d},Ash,.55);
    for(int i=0;i<n;i++){
        float x=step*(i+.5f)-w;
        float z=-d;
        for(int k=0;k<4&&z<d;k++){
            float end=k>=2?d:std::min(d,z+rnd(2.68,5.12));
            if(end>d-.67f)end=d;
            V a{x,.015f,(z+end)*.5f};
            box(a,{step-.009f,.041f,end-z-.01f},mat,rnd(.77,1.048));
            if(i%2==0)for(float s:signs)disc({x+.105f,.037f,a.z+s*((end-z)*.5f-.077f)},Y,.015,.006,Patina,6,.54);
            z=end;
        }
    }
}
inline void paper(V p,float a,float width,int tint=Vellum,bool seal=true){
    Scope item(move(p)*turn(Y,a));
    float w=width*.5f,h=w*.649f;
    box({0,.014,0},{width,.027f,2*h},tint,.97);
    triFace({-w,.031f,-h},{0,.031f,h*.44f},{w,.031f,-h},tint,1.12);
    for(float s:signs)filament({s*w,.033f,-h},{0,.033f,h*.44f},.0048,Amber,.86);
    if(!seal)return;
    disc({0,.046f,h*.39f},Y,width*.091,.025,Lacquer,12);
    rim({0,.061f,h*.39f},Y,width*.071,.005,.009,Brass,12);
}
inline void table(V p,float w,float d,float h,int mat=Timber){
    Scope bench(move(p));
    for(float s:signs){
        for(float t:signs){
            V a=X*s*(w*.5-.133)+Z*t*(d*.5-.123);
            box(a+Y*(h*.48),{.103f,h*.96f,.103f},Bark,.76);
            box(a+Y*.12,{.124,.091,.124},Copper,.67);
        }
        box({0,h-.179f,s*(d*.5f-.123f)},{w-.16f,.156f,.087f},Bark,.91);
    }
    int n=std::max(2,int(ceil(d/.318f)));
    for(int i=0;i<n;i++){
        box({0,h-.051f,d*((i+.5f)/n-.5f)},{w,.102f,d/n-.01f},mat,rnd(.82,1.03));
    }
    for(float s:signs)box({s*w*.5f,h-.059f,0},{.074f,.131f,d+.015f},Bark);
}
inline void stool(V base){
    auto p=base+Y*.577;
    for(int i=0;i<3;i++){
        V d=az(i*T/3);
        rod(base+d*.278,p+d*.156,.042,Bark,9,.81,.062);
    }
    rim(base+Y*.184,Y,.238,.019,.032,Patina,16);
    disc(p,Y,.319,.085,Timber,24);
    rim(p,Y,.313,.011,.061,Brass,24);
}
inline void pendant(V p,float high,float size){
    V a=p+Y*high,b=p+Y*(.403f*size);
    rod(b,a,.017,Shadow,6);
    for(float s:signs)torus(b+Y*.033*s,Z,.072*size,.012,Patina,12,5);
    lantern(p,size);
}
inline void chest(V p,float a,float w,int mat=Plank){
    Scope prop(move(p)*turn(Y,a));
    float h=.61f*w,d=.64f*w;
    box({0,h*.51f,0},{w,h,d},mat,.75);
    box({0,h*.96f,0},{w+.036f,.138f,d+.055f},mat,.91);
    for(float s:signs){
        V c=X*w*.381f*s+Y*h*.5f;
        box(c,{.082f,h+.051f,d+.026f},Leather);
        box(c+Y*h*.47,{.096f,.149f,d+.078f},Copper,.81);
        for(float t:signs)box(c+Y*h*.27*t+Z*(d*.5+.019),{.048,.051,.029},Brass);
        box({s*w*.5f,h*.41f,0},{.028f,.119f,d*.37f},Patina);
    }
    box({0,h*.791f,d*.5f+.031f},{.148,.194,.046},Patina);
    ball({0,h*.723f,d*.5f+.059f},.036,Brass,8);
}
inline void parcel(V p,float a,float w,float h,float d,int mat=Weave){
    Scope prop(move(p)*turn(Y,a));
    V c=Y*h*.5;
    box(c,{w,h,d},mat,rnd(.81,1.09));
    box(c,{w+.014f,h+.014f,.032},Rug);
    box(c,{.03,h+.021f,d+.015f},Rug);
    for(float s:signs){
        V u=norm(X*s+Y*.71);
        torus(Y*h+u*w*.089,Z,w*.075,.009,CrimsonSail,9,4);
    }
    box({w*.21f,h*.6f,d*.5f+.008f},{w*.24f,h*.34f,.016},Letter);
}
inline void cask(V base,float size=1,int mat=Timber){
    auto p=base;
    lathe(p,Y,{{.35f*size,0},{.411f*size,.47f*size},{.35f*size,.98f*size},{0,.98f*size}},mat,16,.79);
    for(float h:{.081f,.217f,.742f,.895f}){
        rim(p+Y*size*h,Y,(h<.1f||h>.8f?.37f:.39f)*size,.024*size,.062*size,Patina,16,.69);
    }
}
inline void vase(V p,float radius,float height,int tint){
    lathe(p,Y,{{radius*.59f,0},{radius*.86f,height*.18f},{radius,height*.61f},
          {radius*.896f,height*.73f},{radius*.415f,height*.87f},{radius*.44f,height},{radius*.31f,height},
          {radius*.31f,height*.78f},{0,height*.77f}},tint,18);
    for(float h:{.25f,.632f,.74f,.97f})rim(p+Y*h*height,Y,radius*(h>.9?.44:h>.7?.896:h>.6?1:.91),.014,.021,Enamel,18);
}
inline void lanternGrass(V p,int tint){
    for(int i=0;i<12;i++){
        V tip=p+Y*rnd(.41,.93)+az(i*2.4)*rnd(.07,.338);
        rod(p,tip,.0075,Sedge,5);
        for(int j=0;j<5;j++){
            V a=tip-Y*(.06*j),b=az(j*2.4f+i);
            blade(a,a+Y*.071+b*.068,cross(Y,b)*.039,.016,j<3?tint:Sprig,.9);
        }
    }
}
inline void spool(V p,float width,float h,int mat){
    rod(p,p+Y*h,width*.91,mat,14,.94);
    for(float s:signs)disc(p+Y*(h*.5+s*h*.47),Y,width,.031,Timber,16,.91);
    disc(p+Y*h,Y,width*.33,.053,Bark,12);
}
}

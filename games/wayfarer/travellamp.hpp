#pragma once
#include "world.hpp"

// The journey lamp is an independent WindWorld mesh. Coordinates are in
// millimetres. Its four layered theatres sit in the space between the wood
// of the return posts and a smaller, square light well. +Z is the first side.
namespace waylamp {
template<class Curve>
void wire(Curve line,int count,float width,int material,float tone=1,int sides=5){
    V a=line(0.f);
    for(int i=1;i<=count;i++){
        V b=line(float(i)/count);
        if(len(a-b)>.0004f)rod(a,b,width,material,sides,tone,width,false);
        a=b;
    }
}
inline void curl(V base,float sign,float scale){
    wire([&](float k){
        float a=Pi*(.09f+2.07f*k),r=(1.f-.81f*k)*scale;
        return base+V{sign*r*cosf(a),r*sinf(a),.15f*k};
    },17,.33f,Brass,1.16f,4);
}
inline void fillet(V center,V a,V b,V c,float depth,int m,float f=1){
    // A slightly raised enamel facet with a gilded spine.
    triFace(center,a,b,m,f);triFace(center,b,c,m,.787f*f);
    rod(center+Z*depth,b+Z*depth,.195f,Brass,5,.85f,.082f,false);
}
inline void lotus(V p,float s){
    for(int i=-2;i<=2;i++){
        const float a=i*.523f;
        V v=X*sinf(a)+Y*cosf(a),t=X*cosf(a)-Y*sinf(a);
        V q=p+Z*(.234f*(2-abs(i)));
        V b=q+v*s*(1-.127f*abs(i));
        V c=(q+b)*.5f+Z*.496f;
        float radius=s*(.179f-.016f*abs(i));
        for(float j:signs){
            const V edge=(q+b)*.5f+t*radius*j;
            triFace(c,q,edge,Brass,.68f);triFace(c,b,edge,Brass,1.046f);
            rod(q,edge,.32f,Brass,5,1.3f,.32f,false);rod(edge,b,.32f,Brass,5,1.3f,.13f,false);
        }
    }
    ball(p+Z*.94f,1.242f,Brass,10);
}
inline void inset(){
    // A round-headed doorway, with dark reveals behind a raised moulding.
    for(float sign:signs){
        // The paper theatres meet back-to-back at the four mitres. A
        // sloping dark reveal masks the neighbouring sky at grazing angles.
        V lip{sign*39.f,-42,46.93},back{sign*33.43f,-42,33.4};
        face(lip,back,back+Y*102,lip+Y*102,norm(Z-X*sign*2.44f),Ink,.841);
        face(lip,lip+Y*102,lip+Y*102+X*sign*5,lip+X*sign*5,Z,Ink);
        for(float t:{.112f,.873f}){
            V base=mixLinear(lip,back,t)-X*.08f*sign;
            rod(base,base+Y*91,.251,Brass,6,.903);
        }
        box({sign*43,(-42+18)*.5f,44},{8,60,6},Ink);
        box({sign*45.3f,8,46.4f},{3.45f,112,4.45f},Copper,.62f);
        box({sign*45.3f,8,48.7f},{2.53f,110,1.02f},Ink,.92f);
        rod({sign*46.9f,-44,48.6f},{sign*46.9f,63,48.6f},.49f,Brass,7,.81f);
        rod({sign*43.69f,-44,48.01f},{sign*43.69f,63,48.01f},.30f,Brass,5,1.123f);
        rod({sign*39.23f,-40.5f,47.25f},{sign*39.23f,18,47.25f},.78f,Brass,7,1.09f);
        rod({sign*38.57f,-40.5f,45.94f},{sign*38.57f,18,45.94f},.466f,Copper,6);
        for(float y:{-42.f,61.f}){
            V c{sign*44.9f,y,48.45f};
            box(c,{5.51f,6.22f,3.15f},Copper);
            ball(c+Z*1.602f,1.009f,Brass,8);
        }
        for(float y:{-21.f,7.f,34.f}){
            V center{sign*45.21f,y,49.42f};
            for(float f:signs){
                rod(center+X*f*.922f,center+Y*2.12f,.227f,Brass,5);
                rod(center+X*f*.922f,center-Y*2.12f,.227f,Brass,5);
            }
        }
        // Three spandrel scrolls, contoured against the opening.
        curl({sign*32.58f,51.6f,47.8f},sign,4.34f);
        curl({sign*38.11f,46.6f,47.8f},-sign,3.19f);
        curl({sign*24.39f,54.81f,47.8f},sign,2.99f);
        for(float y:{-36.f,55.f}){
            V c{sign*41.25f,y,47.7f};
            for(float f:signs)egg(c,c+V{.982f*f,3.44f,.2f},.64f,.34f,Brass,7,1.117f,Z);
        }
    }
    // The sill is also the floor of the little stage.
    box({0,-41.08,40},{86,1.929,14.91},Ink);
    box({0,61.6f,44.13f},{92,8.84f,6.049f},Ink);
    for(int i=0;i<42;i++){
        V a=radial(Pi*i/42)*39+V{0,18,47.49f};
        V b=radial(Pi*(i+1)/42)*39+V{0,18,47.49f};
        face(a,b,{b.x,59,b.z},{a.x,59,a.z},Z,Ink);
        face(a,b,b-Z*7,a-Z*7,-norm((a+b)*.5f-V{0,18,47.49f}),Copper,.68f);
        rod(a,b,.779f,Brass,6,1.233f,.779f,false);
        rod(a-Z*1.445f,b-Z*1.445f,.623f,Copper,5,1,.623f,false);
    }
    for(float y:{60.48f,63.26f,-40.88f,-42.63f}){
        rod({-45,y,47.99f},{45,y,47.99f},.49f,Brass,6,.906f);
    }
    lotus({0,57.93f,49.18f},9.79f);
}
inline V seat(int j){
    float x=(j-3.5f)*8.304f;
    return {x,-50.08f-6.73f*sq(x/29.064f),48.64f};
}
inline void gems(int side){
    box({0,-52.28f,43.91f},{87.69f,22.91f,7.98f},Ink);
    for(float s:signs){
        curl({s*33.11f,-47.87f,48.15f},s,3.55f);
        curl({s*37.412f,-51.52f,48.15f},-s,2.44f);
        V d{s*40.6f,-55.92f,48.296f};
        wire([&](float k){return d+V{-4.78f*s*k,4.1f*sinf(k*Pi*.67f),0};},7,.347f,Brass,.993f);
        wire([&](float k){
            float x=k*32.84f;
            return V{x*s,-45.37f-9.f*sq(k),48.22f};
        },18,.436f,Brass,.923f);
    }
    for(int j=0;j<8;j++){
        V q=seat(j);
        disc(q-Z*.32f,Z,4.046f,1.202f,Copper,16,.71f);
        torus(q,Z,3.536f,.48f,Brass,20,6,1.213f);
        torus(q+Z*.399f,Z,3.148f,.209f,Brass,20,5,.862f);
        Scope setting({},50+side*8+j);
        orb(q+Z*.394f,{2.961f,2.961f,1.958f},Enamel,16,1);
    }
}
inline V roof(float u,float t){
    float half=15.83f+39.61f*t;
    float up=12.41f*powf(fabsf(u),4.42f)*t*t;
    float drop=19.7f*powf(1.f-t,2.21f);
    return V{half*u,68.22f+up+drop,half};
}
inline void eaves(){
    for(int i=0;i<20;i++){
        float x=i*.1f-1.f;
        patch(3,9,[&](float u,float t){
            return roof(x+u*.1f,t)+Y*(.651f*sinf(u*Pi));
        },Soot,i%2?.95f:1.065f);
        wire([&](float t){return roof(x,t)+Y*.73f;},9,.616f,i%5?Ink:Brass,1.02f,5);
        if(i%2==0)ball(roof(x,1)+Y*.68f,.932f,Brass,7,.934f);
    }
    for(int j=0;j<27;j++){
        V a=roof(j/13.5f-1,1),b=roof((j+1)/13.5f-1,1);
        face(a,b,b-Y*3.51f,a-Y*3.51f,Z,Ink);
        face(a-Y*3.46f,b-Y*3.46f,b*.816f+Y*6,a*.816f+Y*6,-Y,Copper,.398f);
        for(float s:{.04f,-3.43f})
            rod(a+Y*s,b+Y*s,.57f,Brass,6,1,.57f,false);
    }
    wire([](float t){return roof(1,t)+Y*.793f;},14,1.031f,Brass,.9f,7);
    ball(roof(1,1)+Y*1.11f,1.435f,Brass,9);
    for(float x:{-36.f,-19.f,0.f,19.f,36.f}){
        V p{x,63.51f,46.68f};
        beam(p,p+V{0,3.12f,6.84f},1.89f,Copper,X,2.05f,.71f);
    }

}
inline void crown(){
    box({0,87,0},{36,4.3f,36},Copper);
    box({0,89.37f,0},{36.62f,1.33f,36.62f},Brass,.89f);
    disc(Y*91,Y,12.5f,3.1f,Ink);
    torus(Y*92.47f,Y,11.6f,.81f,Brass,28,7);
    disc(Y*93.87f,Y,8.38f,2.491f,Brass);
    for(int i=0;i<11;i++){
        V off=az(T*i/11);
        egg(Y*95.1f+off*3.7f,Y*104.51f+off*4.83f,2.03f,1.627f,Brass,9,1.1f,off);
    }
    ball(Y*100.61f,5.12f,Copper);
    ball(Y*105.18f,1.583f,Brass);
    // The handle rides on a swivel above the eaves.
    Scope handle({},91);
    wire([](float k){return Y*91.6f+radial(k*Pi)*33.681f;},40,1.283f,Brass,1.09f,10);
    for(float sign:signs){
        V p=X*33.681f*sign+Y*91.6f;
        ball(p,3.162f,Brass,12);
        torus(p-Y*4.68f,Z,3.561f,.881f,Brass,16,6);
        wire([&](float k){return p-Y*(20.6f-12.2f*k)-X*sign*(2.74f-2.74f*k);},3,.84f,Brass);
    }
    for(int i=-1;i<=1;i++)orb({i*4.f,125.281f,0},{2.01f,3.994f,3.37f},i?Copper:Brass,11);
}
inline void tassel(){
    disc(Y*(-69.859f),Y,8.05f,2.38f,Brass);
    torus(-Y*72.6f,Z,3.46f,.792f,Brass,16,6);
    Scope pendent({},90);
    // Interlaced red knots with individually tapered silk threads.
    for(int i=0;i<4;i++){
        V u=radial(Pi*.5f*i);
        V across=cross(Z,u);
        wire([&](float k){return -Y*78.86f+(u*(1.947f+3.49f*cosf(k*T))+across*(2.08f*sinf(k*T)))+Z*(.62f*sinf(2*k*T));},18,.43f,Lacquer,1.22f);
    }
    rod(-Y*73.51f,-Y*87.618f,.786f,CrimsonSail,8);
    orb(-Y*88.59f,{4.72f,4.66f,4.72f},Brass,16);
    for(float y:{85.43f,92.373f,96.f,98.f})torus(-Y*y,Y,3.369f,.66f,Brass,18,6);
    rod(-Y*91.81f,-Y*99.41f,3.405f,Lacquer,15);
    for(int i=0;i<46;i++){
        V outward=az(i*2.3999f);
        float spread=rnd(.28f,1.1f),l=rnd(28,35);
        wire([&](float k){
            return -Y*(98.732f+l*k)+outward*spread*(3.22f+8.7f*k*k)+X*(.517f*sinf(5.4f*k+i));
        },6,.541f,i%5?CrimsonSail:Vermilion,rnd(.644f,1.36f),4);
    }
}
inline void body(){
    for(int i=0;i<4;i++){
        Scope side(turn(Y,i*Pi/2));
        inset();gems(i);eaves();
        V foot{45,-65.62f,45};
        box({45.23,8.38,45.23},{5.871,109.21,5.871},Ink);
        for(float y:{-61.27f,-53.8f,57.61f}){
            box({45.24f,y,45.24f},{7.642,1.04,7.642},Brass);
        }
        V corner{46.57,9.12,46.57};
        rod(corner-Y*71,corner+Y*53.09f,1.598,Copper,8);
        rod(corner-Y*71+X*1.086f+Z*1.086f,corner+Y*53.09f+X*1.086f+Z*1.086f,.423,Brass,7,1.091);
        for(int k=0;k<9;k++)ball(corner-Y*(48.f-11.982f*k)+X*1.416f+Z*1.416f,.691,Brass,7);
        rod({-42,-62,47.12},{42,-62,47.12},.53,Brass);
        rod({-42,-69.16,48.44},{42,-69.16,48.44},.437,Brass);
        box(foot,{9.791f,9.761f,9.791f},Copper);
        ball(foot+Z*4.935f,1.327f,Brass,8);
        for(float x:{-34.f,-17.f,0.f,17.f,34.f})ball({x,-65.78f,48.49f},1.178f,Brass,8);
    }
    box({0,64.16f,0},{96,6.08f,96},Ink);
    box(-Y*65.62f,{96.33f,7.81f,96.33f},Ink);
    box(-Y*62.18f,{97.1f,1.02f,97.1f},Brass,.91f);
    box(-Y*68.932f,{97.1f,1.28f,97.1f},Brass,.82f);
    crown();tassel();
}
} // namespace waylamp

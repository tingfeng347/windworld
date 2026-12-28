#pragma once
#include "parterre.hpp"
#include "alpine.hpp"
#include "snowdrifts.hpp"

namespace parterre::winter {
inline void bell(V p,float r,float speed,float length){
    auto hinge=spin(p,speed,Z,WindChime);
    Scope ring(move(p)*Frame{X*r,Y*r,Z*r},hinge);
    rod(O,-Y*length,.071f,Leather,6);
    torus(-Y*length,Z,.188f,.049f,Brass,13,5);
    Scope body(move(-Y*(length+.168f)));
    lathe(O,Y,{{.04f,.08f},{.293f,-.09f},{.527f,-.211f},{.629f,-.511f},{.708f,-1.07f},
               {1,-1.378f},{1,-1.469f},{.88f,-1.47f},{.746f,-1.29f},{.59f,-.686f},{.28f,-.164f}},Brass,18);
    for(float y:{-.357f,-.991f,-1.346f}){
        float a=y>-.5f?.599f:y> -1.3f?.71f:.969f;
        torus(Y*y,Y,a,.044f,GoldLeaf,18,5);
    }
    for(int i=0;i<8;i++)ball(az(i*Pi*.25f)*.656f-Y*.691f,.091f,ClockBronze,6);
    rod(O,-Y*1.713f,.054f,Leather,6);
    ball(-Y*1.517f,.223f,ClockBronze,9);
    cord(-Y*1.74f,-Y*2.f,-Y*2.27f,-Y*2.61f,.113f,Scarlet,8,5,1,.276f);
    disc(-Y*1.972f,Y,.119f,.178f,GoldLeaf,8);
}
// Carved brackets and separate snow caps above each folded eave. The
// upward sweep at the eight corners leaves the trail visible from inside.
inline void pavilion(V p,float r,float yaw,bool full){
    Scope frame(move(p)*turn(Y,yaw));
    float h=full?4.326f:4.013f;
    int n=full?8:6;
    auto radial=[&](int i){return az(i*T/n);};
    V hub=Y*h;
    for(int i=0;i<n;i++){
        V f=radial(i),g=radial(i+1),a=f*r,b=g*r;
        join(a,Y,h,.153f,Bark);
        block(a,.164f);
        disc(a+Y*.23f,Y,.268f,.464f,Stone,8);
        beam(a+Y*(h-.87f),a*.62f+b*.38f+hub,.134f,Bark);
        beam(b+Y*(h-.87f),b*.62f+a*.38f+hub,.134f,Bark);
        beam(a+hub,b+hub,.271f,Trunk);
        beam(a+hub-Y*.182f,b+hub-Y*.182f,.083f,Brass);
        beam(a*1.36f+hub,a*.619f+hub,.227f,Trunk);
        beam(a+hub*.792f,a*1.289f+hub,.139f,Bark);
        if(!full||i%2==0){
            rod(a*.835f+hub,a*.835f+hub-Y*.51f,.022f,Brass,6);
            lantern(a*.835f+hub-Y*.643f,.886f);
        }
        if(!full&&i!=2){
            V q=hub*.221f;
            beam(a+q,b+q,.163f,Bark);
            beam(a+q+Y*.064f,b+q+Y*.064f,.143f,Snow);
            for(int k=1;k<4;k++){
                V d=mixLinear(a,b,k*.25f);
                beam(d,d+q,.087f,Bark);
            }
        }
        auto tile=[&](float u,float t){
            V q=mixLinear(f,g,u);
            float ridge=sq(2*u-1);
            float head=r*(.632f*sq(1-t)+.067f+.164f*ridge*sq(t));
            return hub+q*(r*(.04f+1.391f*t))+Y*head;
        };
        patch(7,6,tile,Indigo,.914f);
        patch(9,8,[&](float u,float t){
            return tile(u,t)+Y*(.084f+.097f*(1-t)+.016f*cosf(11*u+3*t));
        },Snow,1.059f);
        windfigures::wire(9,[&](float t){return tile(.0f,t);},.091f,Stone,1,6);
        windfigures::wire(9,[&](float u){return tile(u,1);},.097f,Midnight,1,6);
        windfigures::wire(9,[&](float u){return tile(u,1)+Y*.084f;},.079f,Snow,1,6);
        for(int j=0;j<6;j++){
            V lip=tile((j+.3f)/6,1);
            if(j%2==1)rod(lip,lip-Y*rnd(.23f,.651f),.044f,Ice,5,.84f,.003f);
        }
        V e=tile(0,1);
        ball(e,.144f,GoldLeaf,8);
        rod(e,e-Y*.36f,.018f,Brass,5);
        ball(e-Y*.397f,.074f,Light,7);
        if(full)beam(a+hub,hub+Y*(r*.592f),.168f,Bark);
    }
    auto peak=hub+Y*(.748f*r);
    disc(peak,Y,.337f,.324f,Stone,10);
    rod(peak,peak+Y*.743f,.174f,Brass,12,1,.01f);
    ball(peak+Y*.362f,.202f,GoldLeaf,10);
    if(full)bell(hub+Y*.396f,.622f,2.07f,.779f);
    else bell(hub,.487f,1.87f,.814f);
}
inline void twinChimes(){
    V p=center(24);
    Scope at(move(p)*turn(Y,2.217f));
    for(float s:signs){
        V root=Z*(3.613f*s);
        join(root,Y,4.824f,.182f,Trunk);block(root,.182f);
        disc(root+Y*.203f,Y,.334f,.428f,Stone,9);
        beam(root+Y*3.112f,Z*(2.023f*s)+Y*4.58f,.176f,Bark);
        beam(root+Y*3.742f,Z*(3.982f*s)+Y*4.59f,.142f,Bark);
        lantern(root+Y*3.167f+X*.343f,1.094f);
    }
    beam(Z*4.17f+Y*4.653f,-Z*4.17f+Y*4.653f,.279f,Trunk);
    for(float s:signs){
        V a=Z*4.56f+Y*4.967f,b=-Z*4.56f+Y*4.967f;
        V q=(X*s-Y*.457f)*.943f;
        ribbon(a,b,b+q,a+q,Indigo);
        ribbon(a+Y*.112f,b+Y*.112f,b+q+Y*.135f,a+q+Y*.135f,Snow);
        beam(a+q,b+q,.147f,Bark);
        beam(a+q+Y*.127f,b+q+Y*.127f,.139f,Snow);
        bell(Y*4.61f+Z*(1.426f*s),s>0?.54f:.466f,s>0?2.17f:1.83f,s>0?.48f:.85f);
    }
}
inline void well(){
    V p=rimPoint(25,-127,1.573f);
    Scope at(move(p)*turn(Y,.861f));
    block(O,1.39f);
    for(int j=0;j<3;j++){
        for(int i=0;i<14;i++){
            float a=(i+.46f*j)*T/14;
            V d=az(a),side=cross(Y,d);
            box(d*1.038f+Y*(j*.268f+.122f),{.428f,.247f,.377f},j%2?Stone:Cliff,rnd(.833f,1.12f),side,Y,d);
        }
    }
    torus(Y*.813f,Y,1.094f,.119f,Snow,24,6);
    disc(Y*.657f,Y,.996f,.086f,Ice,26);
    illuminate(Y*1.02f,-3.61f);
    for(float s:signs){
        join(X*(s*1.344f),Y,2.99f,.131f,Trunk);
        box({s*1.31f,3.08f,0},{.186f,.183f,2.17f},Trunk);
        V a=X*1.613f+Y*3.723f,b=-X*1.613f+Y*3.723f,f=Z*s*1.246f-Y*.769f;
        ribbon(a,b,b+f,a+f,Trunk);
        ribbon(a+Y*.091f,b+Y*.091f,b+f+Y*.106f,a+f+Y*.106f,Snow);
        beam(a+f,b+f,.147f,Bark);
        beam(a+f+Y*.129f,b+f+Y*.129f,.137f,Snow);
        lantern(X*(s*1.283f)+Y*2.51f+Z*.587f,.651f);
    }
    V c=Y*2.285f;
    rod(c-X*1.69f,c+X*1.69f,.114f,Timber,10);
    for(int i=-4;i<=4;i++)torus(c+X*(i*.071f),X,.187f,.043f,Weave,12,4);
    beam(c+X*1.61f,c+X*1.61f-Y*.413f,.096f,Brass);
    rod(c+X*1.6f-Y*.411f,c+X*1.921f-Y*.411f,.068f,Bark,7);
    rod(c+Z*.197f,V{0,1.413f,.197f},.038f,Weave,6);
    rod({0,.989f,.197f},{0,1.389f,.197f},.209f,Timber,10,.94f,.268f);
    for(float y:{1.064f,1.317f})disc({0,y,.197f},Y,y<1.2f?.225f:.27f,.064f,Brass,10);
}
inline void decorate(){
    twinChimes();
    well();
    pavilion(center(27),3.482f,.422f,true);
    // Two little listening pavilions on the outlying spurs, framing the crane.
    for(int i=0;i<2;i++){
        V p=deck(i),v=p-center(28);float s=i==0?-1:1;
        crag(V{p.x,sea-1,p.z},5.013f,p.y-sea+.91f,Cliff,.691f,14);
        pavilion(p,2.868f,atan2f(-v.x,-v.z)-T*2.5f/6,false);
        for(int k=0;k<3;k++){
            V q=p+X*(3.65f+.737f*k)+Z*(s*(k-1)*3.14f)-Y*1.37f;
            alpine::fir(q,5.46f+k*1.46f);
        }
    }
    for(float a:{112.f,129.f,147.f,-111.f}){
        V p=rimPoint(26,a,-.11f);
        snowdrifts::cairn(p,1.06f,5);
        cluster(p+dir(a)*.49f-Y*.46f,rnd(2.29f,4.99f),Ice);
        if(a!=129.f)alpine::fir(p+dir(a)*1.08f-Y*1.8f,rnd(5.2f,9.3f));
    }
    alpine::lodge(rimPoint(29,-23,1.083f),2.643f,.819f);
    snowdrifts::sledge(rimPoint(29,-76,1.01f));
    for(int i=24;i<30;i++){
        int trees=0;
        for(int k=0;k<13;k++){
            float a=k*360.f/13;
            V q=rimPoint(i,a,-.582f);
            if(!room(q,.63f,-4.f,9.1f))continue;
            if(i!=28&&trees<3&&rnd()>.346f){
                alpine::fir(q-Y*.68f,rnd(4.193f,7.961f));trees++;
            }
            V b=q-dir(a)*.572f;
            scatter(SnowBoulder,b+Y*.137f,a,rnd(.39f,.817f),rnd(.232f,.494f));
            scatter(WinterRush,b-X*.204f,a,.62f,.81f);
        }
        border(i,0);
    }
}
}

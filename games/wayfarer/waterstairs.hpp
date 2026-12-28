#pragma once
#include "parterre.hpp"
#include "tilework.hpp"
#include "moonwell.hpp"

namespace parterre::canal {
inline void masonry(V p){
    float h=p.y-sea;
    V q=p-Y*h;
    rod(q-Y,p-Y*.343f,2.817f,Brick,16,.912f,2.644f);
    for(int j=0;j<4;j++){
        float y=h*(j+.46f)*.25f;
        disc(q+Y*y,Y,2.87f,.226f,j%2?Clay:Lapis,16);
    }
    for(int j=0;j<11;j++){
        V d=az(j*T/11);
        rod(q+d*2.69f,p+d*2.67f-Y,.28f,Steps,6,.723f);
        beam(p+d*2.703f-Y*2.18f,p+d*3.26f-Y*.432f,.44f,Clay);
    }
}
inline void archway(V p,float a,float width,float rise){
    float h=rise/vaults::palace::cornice,s=width/vaults::palace::halfBay;
    Scope arch(move(p)*turn(Y,a));
    for(float sign:signs)block(X*(width*sign),.782f*s);
    {
        Scope scale({X*s,Y*h,Z*s});
        vaults::palace::bay();
        vaults::palace::pier(X*5.16f-Y*.08f,4.91f,.704f);
    }
    V hub=Y*rise;
    for(float x:signs){
        V cap=hub+X*(width*x);
        disc(cap,Y,.567f,.29f,Lapis,8);
        orb(cap+Y*.227f,V{.389f,.466f,.389f},Tile,12);
        rod(cap+Y*.498f,cap+Y*.969f,.076f,GoldLeaf,6);
        ball(cap+Y*.938f,.097f,Wick,7);
        V lamp=X*x*(width*.826f)+Y*rise*.463f+Z*.519f;
        lantern(lamp,.971f);
        beam(lamp,lamp+X*(x*.63f),.061f,Brass);
    }
    rod(Y*(rise*.879f),Y*(rise*.711f),.017f,Brass,6);
    lantern(Y*(rise*.711f),.969f);
}
inline void jets(V p,float scale,int repeat){
    block(p,.974f*scale);
    Scope fountain(move(p)*Frame{X*scale,Y*scale,Z*scale});
    lathe(O,Y,{{1.119f,-.057f},{1.186f,.072f},{1.117f,.136f},{1.159f,.363f},{1.124f,.487f},
               {.897f,.487f},{.872f,.321f},{.001f,.27f}},Chalk,16);
    torus(Y*.383f,Y,1.117f,.052f,Lapis,16,6);
    disc(Y*.425f,Y,.957f,.091f,Oasis,16);
    rod(Y*.427f,Y*.964f,.141f,Brass,8,1,.251f);
    for(int k=0;k<repeat;k++){
        V d=az(k*T/repeat);
        V a=Y*.957f+d*.129f,b=Y*.453f+d*.778f;
        float h=1.416f+(k%2)*.571f;
        cord(a,Y*h+d*.341f,Y*h+d*.71f,b,.066f,Falls,12,4,1,.021f);
        torus(b,Y,.096f,.016f,Foam,9,4);
        V o=d*1.146f+Y*.217f;
        vaults::palace::star(o,cross(Y,d),Y,.123f,k%2?Brass:Jade,6);
    }
    V key=Y*1.103f;
    ball(key,.207f,Glow,10);
    illuminate(key,-3.88f);
}
inline void flume(V p,float heading){
    Scope frame(move(p)*turn(Y,heading));
    // A working head gate. The high end releases thin sheets that break
    // up into separate ribbons of foam as they hit the lower trough.
    for(float s:signs){
        V q=X*1.486f*s;
        box(q+Y*1.897f,V{.464f,3.941f,.924f},Brick);
        block(q,.448f);
        for(float h:{.26f,.69f,2.93f,3.79f})
            box(q+Y*h,V{.547f,.19f,.991f},h>1?Brass:Tile);
        lantern(q+Y*3.073f+Z*.764f,1.061f);
        V cap=q+Y*4.214f;
        disc(cap,Y,.386f,.204f,Clay,8);
        ball(cap+Y*.129f,.195f,Light,7);
        rod(q+Y*2.173f,q+Y*4.244f,.073f,Brass,7);
        box(q+Y*.16f+Z*.714f,V{.264f,.344f,2.254f},Lapis);
    }
    for(int j=-2;j<=2;j++)block(X*(j*.524f),.557f);
    box(Y*3.686f,{3.717f,.492f,.611f},Timber);
    for(int j=-4;j<=4;j++){
        box(Y*2.396f+X*(.302f*j),{.266f,2.17f,.511f},j%2?Trunk:Timber);
        for(float y:{1.567f,3.229f})disc(V{.302f*j,y,.298f},Z,.077f,.083f,Brass,8);
    }
    beam({-1.43f,1.348f,.211f},{1.43f,1.348f,.211f},.193f,Patina);
    box({0,.067f,.889f},{2.862f,.197f,1.607f},Oasis);
    for(int i=-7;i<=7;i++){
        V a=X*(i*.193f)+Y*1.392f,b=a+V{.068f,-1.253f,.806f+.182f*cosf(i*1.78f)};
        cord(a,a+Z*.557f,b+Y*.39f,b,.108f,i%3?Oasis:Falls,9,5,.974f,.134f);
        orb(b,{.246f,.114f,.419f},Foam,7);
    }
    V pivot=Y*3.741f+Z*.453f;
    disc(pivot,Z,.166f,.59f,Brass,10);
    Scope wheel({},spin(pivot,.298f,Z));
    windfigures::gear(pivot+Z*.27f,Z,.927f,18);
}
inline void noria(V p){
    V v=center(28)-p;
    Scope frame(turn(Y,atan2f(v.x,v.z),p));
    const V axle=p+V{0,2.276f,-4.793f};
    V below=axle-Y*6.4f;
    for(float s:signs){
        V q=below+Z*(s*.956f);
        rod({q.x,sea,q.z},q+Y*7.06f,.348f,Clay,8);
        disc(q+Y*6.971f,Y,.461f,.24f,Brass,10);
        for(float f:signs)beam(q+X*(f*2.139f),q+Y*5.792f,.266f,Trunk);
    }
    rod(axle-Z*1.33f,axle+Z*1.31f,.247f,Brass,12);
    // The aqueduct empties *beside* the axle. Strike the descending
    // paddles at two o'clock, then scatter the water in thin streams.
    V pier=axle+V{2.388f,4.763f,-1.259f};
    for(int j=0;j<14;j++){
        float w=j/13.f;
        V src=pier+V{-.855f+1.71f*w,.386f,0};
        V hit=axle+V{1.703f+1.622f*w,0,.11f*sinf(j*3.166f)};
        hit.y+=sqrtf(sq(4.32f)-sq(hit.x-axle.x));
        cord(src,src+Z*.687f,hit+Y*1.212f,hit,.081f,j%4?Oasis:Falls,12,4,.978f,.105f);
        orb(hit,{.268f,.226f,.265f},Foam,6);
        for(float s:signs){
            if((j%4==0)==(s>0))continue;
            V tip=hit+V{1.41f+.53f*w,sea-hit.y+.077f,s*(.722f+.428f*sinf(j*3.417f))};
            cord(hit,hit+X*1.583f+Z*(s*.821f),tip+Y*8.63f,tip,.055f,j%3?Oasis:Falls,12,4,.842f,.088f);
            orb(tip,{.453f,.326f,.466f},Foam,6);
        }
    }
    for(int j=3;j<17;j++){
        auto edge=[&](int k){return p+az(k*T/20)*3.157f;};
        V a=edge(j),b=edge(j+1);
        for(float h:{.474f,.929f})beam(a+Y*h,b+Y*h,.078f,Brass);
        if(j%2==1)join(a,Y,1.065f,.089f,Clay);
        if(j==3||j==16)lantern((j==3?a:b)+Y*1.296f,.84f);
    }
    join(p+az(17*T/20)*3.157f,Y,1.065f,.089f,Clay);
    rosette(p,1.783f,false);
    beam(pier,pier-Z*10.17f,2.657f,Clay,Y,.731f);
    beam(pier+Y*.359f,pier+Y*.359f-Z*10.2f,1.944f,Oasis,Y,.089f);
    for(float s:signs){
        V root=pier+X*(s*1.14f);
        beam(root+Y*.414f,root+Y*.414f-Z*10.28f,.311f,Chalk);
        rod(root-Z*9.927f,V{root.x,sea,root.z-9.927f},.46f,Clay,9);
    }
    {
        Scope moving(move(axle),spin(axle,-.311f,Z));
        for(float side:signs){
            V o=Z*(side*.58f);
            torus(o,Z,4.174f,.166f,Timber,48,6);
            torus(o,Z,3.772f,.118f,Timber,48,6);
            torus(o+Z*(side*.112f),Z,4.174f,.056f,Brass,48,5);
            disc(o,Z,.516f,.264f,Trunk,14);
            for(int k=0;k<12;k++){
                V v=radial(T*k/12);
                rod(o,o+v*4.182f,.107f,Trunk,6);
                bolt(o+v*3.794f+Z*(side*.09f),Z*side,.118f,Brass);
            }
        }
        for(int j=0;j<24;j++){
            V v=radial(T*j/24),side=cross(Z,v);
            box(v*4.271f,{.717f,.088f,1.147f},j%2?Plank:Timber,.951f,v,side,Z);
            V cup=v*4.096f+side*.115f;
            rod(cup,cup+side*.342f,.21f,j%2?Tile:Clay,7,.881f,.305f);
            disc(cup+side*.312f,side,.316f,.051f,Brass,7);
        }
    }
}
}

namespace parterre::canal {
// Blue and white eight-point tiles run along the sight lines. The gold
// stars are laid over individually cut diamonds on a thin clay bed.
inline void pavement(int site,float r){
    V o=center(site);
    int count=32;
    for(int j=0;j<count;j++){
        float a=2*Pi*(j+.5f)/count;
        V f=az(a),side=cross(Y,f),p=o+f*r+Y*.019f;
        float w=r*tanf(Pi/count);
        V l=p-side*w,h=p+side*w,b=p-f*.497f,s=p+f*.497f;
        ribbon(l,b,h,s,j%2?TealSilk:Tile);
        vaults::palace::star(p+Y*.007f,side,f,.278f,j%2?Calico:Lapis,8);
    }
    for(float a:{-.49f,.49f})rim(o+Y*.018f,Y,r+a,.104f,.018f,Lapis,64);
}
inline void awning(V p,float yaw,float r,bool fish){
    Scope frame(move(p)*turn(Y,yaw));
    for(float s:signs){
        V root=X*(s*r);
        block(root,.364f);
        vaults::palace::pier(root-Y*.02f,3.467f,.27f);
        rod(root+Y*3.342f,root+Y*4.14f,.052f,Brass,7);
        orb(root+Y*4.118f,{.094f,.157f,.094f},Light,8);
        vaults::palace::pennant(root+Y*3.439f+Z*.392f,X,.452f,1.929f);
    }
    V top=Y*3.778f;
    beam(top-X*r,top+X*r,.177f,Bark);
    auto sail=[&](float u,float v){
        return top+X*((u-.5f)*(r*1.97f))+Z*(v*1.772f-.67f)
               -Y*(.279f*sinf(u*Pi)+.179f*v+.157f*sinf(v*Pi));
    };
    for(int j=0;j<12;j++)for(int k=0;k<5;k++){
        float x=j/12.f,z=k/5.f;
        V a=sail(x,z),b=sail((j+1)/12.f,z),c=sail((j+1)/12.f,z+.2f),d=sail(x,z+.2f);
        int m=j%2?Calico:(fish?Tile:Damask);
        ribbon(a,b,c,d,m);
        if(k==4){
            V tip=(d+c)*.5f-Y*(j%2?.246f:.321f);
            triFace(d,c,tip,m);
            filament(d,tip,.016f,Filigree);
            filament(c,tip,.016f,Filigree);
            ball(tip,.04f,GoldLeaf,6);
        }
    }
    auto lower=sail(.5f,.6f);
    rod(top,lower-Y*.57f,.021f,Brass,5);
    lantern(lower-Y*.57f,.92f);
}
inline void urn(V o,float r,float h){
    block(o,r*.78f);
    lathe(o,Y,{{.502f*r,0},{.632f*r,.18f*h},{r,.56f*h},{.91f*r,.77f*h},
        {.512f*r,.88f*h},{.618f*r,h}},Glacial,12);
    for(auto [alt,w]:{std::pair{.291f,.766f},{.553f,.973f},{.731f,.909f},{.99f,.609f}})
        torus(o+Y*(h*alt),Y,r*w,r*.096f,Patina,12,5);
    V top=o+Y*h;
    disc(top,Y,r*.618f,.051f,Mud,10);
    for(int i=0;i<9;i++){
        V d=az(i*2.39996f),s=cross(Y,d);
        V tip=top+d*r*(1.24f+.44f*cosf(i*3.228f))+Y*h*(.53f+.315f*sinf(i*15.76f));
        V m=top*.56f+tip*.44f+Y*(r*.597f);
        auto side=s*(.3f*r);
        ribbon(top,m-side,tip,m+side,i%2?Pine:Needle);
        if(i%3==0){
            V c=m+Y*.119f;
            for(int j=0;j<5;j++)orb(c+az(j*T/5)*.071f,{.076f,.089f,.076f},i%2?Rose:Marigold,5);
        }
    }
}
inline void decorate(){
    const V hub=center(28);
    noria(deck(0));
    for(int i=0;i<2;i++)masonry(deck(i));
    V q=deck(1),d=norm(hub-q);
    float angle=atan2f(d.x,d.z);
    archway(q-d*.872f,angle,2.394f,5.013f);
    {
        Scope frame(move(q-d*.872f)*turn(Y,angle));
        moonwell::crescent(Y*5.88f,.77f,GoldLeaf);
        moonwell::star(Y*5.869f+X*.192f,.356f,Light);
    }
    // Stagger the architecture so that the fish still has a clean
    // silhouette from each of the three crossings.
    jets(rimPoint(28,199,1.498f),1.104f,10);
    jets(rimPoint(28,292,1.54f),.896f,8);
    jets(rimPoint(25,126,1.846f),1.45f,11);
    flume(rimPoint(26,161,1.638f),-19*Pi/180);
    archway(center(24)+Z*2.81f,0,3.716f,7.312f);
    awning(center(24)-X*3.348f,Pi*.5f,2.636f,false);
    awning(center(27)-Z*3.71f,0,2.457f,true);
    archway(center(29)+X*3.89f,-1.72f,3.109f,6.578f);
    for(int i:{24,25,26,27,29})pavement(i,sites[i].radius-1.18f);
    V a=center(29)-X*3.32f-Z*3.14f,b=center(29)+X*3.89f-Z*3.14f;
    for(V o:{a,b}){
        rod(o,o+Y*4.8f,.086f,Trunk,8);
        ball(o+Y*4.8f,.119f,Brass,8);
        block(o,.126f);
    }
    auto catenary=[&](float u){return mixLinear(a,b,u)+Y*(4.736f-1.027f*sinf(Pi*u));};
    windfigures::wire(14,catenary,.036f,Brass);
    for(int j=0;j<9;j++){
        V p=catenary((j+1)*.1f);
        float h=j%2?.68f:.272f;
        rod(p,p-Y*h,.018f,Brass,5);
        lantern(p-Y*h,j%2?1.063f:.867f,j%2?Light:Glow);
    }
    for(int i=24;i<30;i++){
        for(int k=0;k<14;k++){
            V p=rimPoint(i,k*360.f/14,.641f);
            if(room(p,.592f)&&k%3!=2)urn(p,.357f+.097f*(k%2),.658f+.183f*(k%3));
        }
        border(i,2);
    }
}
}

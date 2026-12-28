#pragma once
#include "world.hpp"

namespace carriers {
// All decks use +Z as the travel axis. Joint 10 moves with the mount,
// 11 is reserved for the hoist, the long leaf tips and the two sail wings.
inline void gondola(){
    box({0,-.19,0},{2.18,.223,2.63},Ink);
    for(int i=-4;i<=4;i++)box({i*.237f,-.053,0},{.225,.105,2.49},Deck,i%2?.82:1);
    for(float s:signs){
        box(X*s*1.072+Y*.182,{.119,.612,2.59},Vermilion);
        box(X*s*1.131+Y*.109,{.042,.157,2.57},Linen);
        beam({1.075f*s,.5,-1.34},{1.075f*s,.5,1.34},.091,Brass);
        beam({1.075f*s,.936,-1.34},{1.075f*s,.936,1.34},.097,Brass);
        box(Z*s*1.286+Y*.149,{2.221,.624,.099},Vermilion);
        box(Z*s*1.351+Y*.109,{2.212,.157,.038},Linen);
        box(Z*s*1.286+Y*.484,{2.224,.087,.103},Brass);
        box(Z*s*1.286+Y*.845,{2.224,.084,.103},Brass);
        for(float r:signs){
            V p{1.073f*r,0,1.283f*s};
            rod(p-Y*.179,p+Y*.998,.068,Ink,8);
            lantern(p+Y*1.039,.557,Light);
            V q=Z*1.269*s+X*.71*r;
            rod(q+Y*.465,q+Y*.89,.047,Brass,8);
        }
        V badge=Z*(1.369f*s)+Y*.14;
        disc(badge,Z,.246,.054,Brass,18);
        disc(badge+Z*(.036*s),Z,.205,.059,Midnight,18);
        for(int i=0;i<6;i++)filament(badge+Z*(.081*s),badge+Z*(.081*s)+radial(T*i/6)*.158,.021,Linen);
        // Pitch the side rails toward the central trolley, keeping both
        // ends of the cabin open to the driver's view.
        for(float r:signs){
            V a{1.07f*r,.446,.861f*s},b{1.07f*r,2.14,.477f*s};
            V c{0,2.872,.227f*s};
            beam(a,b,.086,Ink);
            beam(b,c,.099,Copper);
            disc(b,X,.126,.147,Brass,9);
            beam(c,c-Z*.227*s,.168,Ink);
        }
    }
    Scope winch({},11);
    rod(Y*2.83,Y*3.35,.072,Metal,9);
    box(Y*3.329,{.213,.195,.771},Ink);
    for(float s:signs){
        disc(Y*3.457+Z*(s*.243),X,.129,.274,Brass,12);
        disc(Y*3.457+Z*(s*.243),X,.069,.302,Ink,10);
    }
}
inline V petal(float a,float r){
    float l=(1.037f+.084f*cosf(3*a)+.046f*cosf(7*a))*r;
    float h=std::max(0.f,r-.29f);
    return {1.463f*sinf(a)*l,h*h*(.384f+.29f*cosf(a)+.216f*sinf(a*5))-.017f,1.711f*cosf(a)*l};
}
inline void skiff(){
    constexpr int N=48;
    Scope leaf({},11);
    for(int k=0;k<N;k++){
        float a=k*T/N,b=(k+1)*T/N;
        for(int j=0;j<6;j++){
            float u=j/6.f,v=(j+1)/6.f;
            V p=petal(a,u),q=petal(b,u),r=petal(b,v),s=petal(a,v);
            if(j==0)triFace(p,s,r,ShadeLeaf);
            else ribbon(p,q,r,s,j==5?Moss:k%4?Fern:ShadeLeaf,.872+.26f*u);
            if(k%3==0)filament(p+Y*.021,s+Y*.021,.033-.021*u,Glow,.689);
        }
        filament(petal(a,1),petal(b,1),.027,Moss,1.3);
        if(k%7==2){
            V bead=petal(a,.827)+Y*.084;
            orb(bead,{.1,.079,.097},Crystal,9,.96);
            ball(bead+V{.033,.055,.039},.034,White,7);
        }
    }
    for(float s:signs){
        V bud=petal(s*1.25,.856)+Y*.054;
        for(int k=0;k<8;k++){
            V v=az(T*k/8);
            blade(bud,bud+v*.31+Y*(k%2?.27:.182),cross(v,Y)*.153,.076,k%2?Bloom:Petal);
        }
        ball(bud+Y*.17,.132,Spore,8);
    }
}
inline void diamond(V p,float w,float h,int mat,float lift=0){
    p+=Y*lift;
    ribbon(p+Z*h,p+X*w,p-Z*h,p-X*w,mat);
}
inline void carpet(){
    // Woven narrow borders, inlaid rosettes and individually knotted fringes.
    box(-Y*.066,{2.474,.103,3.846},Rug,1.1);
    for(float s:signs){
        for(int j=0;j<4;j++){
            float r=j==0?1.207f:j==1?1.102f:j==2?.962f:.871f;
            int m=j==0||j==3?Brass:j==1?Midnight:TealSilk;
            float w=j==1?.179f:j==2?.129f:.054f;
            box({r*s,-.01,0},{w,.019,(r+.707f)*2},m);
            box(Z*((r+.707)*s)-Y*.01,{2*r,.019,w},m);
        }
        for(int j=-7;j<=7;j++)diamond(X*1.092*s+Z*(j*.232),.071,.089,j%2?Calico:Tile,.016);
        for(int j=-4;j<=4;j++)diamond(Z*1.805*s+X*(j*.232),.081,.063,j%2?Calico:Tile,.016);
        for(int j=-13;j<=13;j++){
            V a=Z*1.911*s+X*(j*.089);
            V b=a+Z*(s*(j%2?.19:.265))+X*.037-Y*(.082f+.071f*sinf(11.7f*j));
            cord(a,a+Z*.076*s,b+Y*.056,b,.027,j%2?Linen:Brass,3,5,1,.014);
        }
        for(float h:signs){
            V p=Z*(1.22*s)+X*(.61*h);
            diamond(p,.234,.306,Brass,.017);
            diamond(p,.149,.202,Cobalt,.032);
            diamond(p,.064,.115,Light,.049);
        }
    }
    diamond(O,.827,1.541,Brass);
    diamond(O,.762,1.413,Midnight,.012);
    for(int i=0;i<12;i++){
        V a=az(T*i/12),b=az(T*(i-1)/12),c=az(T*(i+1)/12);
        auto stretch=[](V p){return V{p.x,.022f,1.793f*p.z};};
        ribbon(stretch(a*.163),stretch(b*.31),stretch(a*(i%3?.43:.661)),stretch(c*.31),i%2?Jade:Linen);
    }
}
inline void wings(){
    // Curved planked hull, rising gunwales and a pair of articulated
    // ribbed sails. There is no mast in front of the first-person camera.
    auto rail=[](float t,float s,float w){
        float beam=.992f-.282f*t*t-.676f*powf(t,6);
        return V{beam*s*(.64f+.36f*w),-.468f+.473f*w+.429f*powf(t,4),t*2.218f};
    };
    for(float s:signs){
        for(int i=0;i<24;i++){
            float a=i/12.f-1,b=(i+1)/12.f-1;
            V p=rail(a,s,1),q=rail(b,s,1);
            if(s>0)ribbon(p,q,rail(b,-s,1),rail(a,-s,1),i%3?Deck:Weave,.899);
            for(int j=0;j<3;j++){
                float u=j/3.f,v=(j+1)/3.f;
                ribbon(rail(a,s,u),rail(a,s,v),rail(b,s,v),rail(b,s,u),j==1?Coral:Midnight);
            }
            V y=Y*(.286+.164*a*a),z=Y*(.286+.164*b*b);
            beam(p+y,q+z,.085,Brass);beam(p,q,.064,Copper);
            if(i%3==0)rod(p,p+y,.045,Timber,6);
        }
        beam(rail(-1,s,.56),rail(1,s,.56),.097,Indigo);
        rod({.84f*s,.12,1.19},{.84f*s,1.116,1.19},.04,Brass,7);
        lantern({.84f*s,1.131,1.19},.82);
        V axle=X*(.94*s)+Y*.219;
        rod(axle-Z*1.1,axle+Z*1.1,.115,Midnight,9);
        disc(axle,Z,.237,.24,Brass,11);
        Scope sail({},11);
        auto fan=[&](float u,float v){
            float span=(2.022f-.38f*(2*v-1)*(2*v-1)+.241f*v)*u;
            return axle+V{s*span,span*span*.221f+.47f*sinf(u*Pi)*sinf(v*Pi)+.293f*u*v,
                (v-.5f)*(1.929f+1.039f*u)-span*.56f};
        };
        for(int i=0;i<8;i++)for(int j=0;j<8;j++){
            float a=i/8.f,b=(i+1)/8.f,c=j/8.f,d=(j+1)/8.f;
            V p=fan(a,c),q=fan(b,c),r=fan(b,d),t=fan(a,d);
            ribbon(p,q,r,t,i==6?Coral:i==7?Brass:(j/2)%2?Sail:Pearl);
            if(j%2==0)filament(p,q,.028,Copper);
            if(j==7)filament(t,r,.053,Brass);
            if(i==7)filament(q,r,.033,Brass);
        }
        lantern(fan(1,1),.67,Glow);
    }
}
inline void create(){
    Scope hull({},10);
    switch(region){
        case 0:gondola();break;
        case 1:skiff();break;
        case 2:carpet();break;
        case 3:wings();break;
    }
}
}

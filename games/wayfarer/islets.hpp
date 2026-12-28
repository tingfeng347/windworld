#pragma once
#include "world.hpp"
namespace islets {
// Each radial direction has its own continuation through the cave. Its three
// portals follow the access trails. The vault has an open eye above the meteor.
inline void grotto(){
    V c=center(10);
    for(int i=0;i<24;i++){
        float a=T*i/24;
        V p=c+az(a)*5.95;
        if(clearAt(p,.74)){
            float h=4.23f+.44f*sinf(a*7);
            crag(p-Y*1.4,1.164,h+2.16f,Reef,.84f,7,.18);
            block(p,.85);
            cluster(p-az(a)*.94f,rnd(1.1,2.14));
        }
    }
    for(int i=0;i<33;i++){
        float a=T*i/33;
        V d=az(a),p=c+d*5.75+Y*5.52,b=c+d*2.24+Y*8.92;
        rod(p-d*.24,p+Y*.126+d*.46,.77,Reef,6,.82,.883);
        float length=rnd(.32,2.45);
        V hanging=p+Y*.57-d*.51;
        rod(hanging,hanging-Y*length,.118f+.222f*length,i%3?Violet:Crystal,6,.72,.009);
        if(i%5==1)lantern(b-Y*1.32,1.07,Glow);
        if(i%5==1)filament(b,b-Y*1.08,.04,Brass);
    }
    patch(48,14,[&](float u,float v){
        float a=T*u;
        float r=2.25f+4.69f*cosf(Pi*.5f*v)+.26f*sinf(a*7+v*5);
        return c+az(a)*r+Y*(4.33f+4.84f*sinf(Pi*.5f*v)+.28f*cosf(a*11+v*5));
    },Reef,.63,1,true);
    torus(c+Y*9.14,Y,2.31,.174,Brass,36,7);
    disc(c+Y*.03,Y,3.84,.071,Indigo,30);
    for(float r:{1.21f,2.28f,3.49f})rim(c+Y*.083,Y,r,.041,.045,Jade,32);
    for(int i=0;i<8;i++){
        float a=T*i/8;
        V q=c+Y*.116;
        V tip=q+az(a)*(i%2==0?3.243f:2.37f);
        triFace(q,q+az(a+.28f)*1.317f,tip,Brass);
        triFace(q,q+az(a-.28f)*1.317f,tip,Lapis);
        disc(q+az(a)*3.57,Y,.111,.047,Glow,9);
    }
    V center=c+Y*4.51;
    illuminate(center,-31.2);
    Scope falling({},spin(center,.23,Y));
    for(int k=0;k<5;k++){
        const V to=radial(T*k/5+Pi*.5);
        const V right=cross(to,Z),tip=center+to*2.15f;
        for(float s:signs){
            V corner=center+to*.82+right*(s*.587f);
            triFace(center+Z*.65,corner,tip,k%2?Crystal:Glow,1.16);
            triFace(center-Z*.65,corner,tip,k%2?Glow:Crystal);
            filament(corner,tip,.047,Brass);
        }
    }
    for(int k=0;k<3;k++)torus(center,norm(Z+az(k*2.061)*.46+Y*.36),2.24f+.118f*k,.062,Brass,40,5);
    for(int i=0;i<21;i++){
        V stone=center+az(i*2.47)*rnd(2.83,4.11)+Y*rnd(-1.233,1.784);
        rod(stone-Y*.23,stone+Y*.23,.147,i%3?Lapis:Glow,5,1,.018);
    }
}
// A hull under construction. Keel, ribs, rails, cradle and the two overhead
// sheaves are visible from the deck and from the walkway to the south.
inline void dock(){
    V c=center(6);
    for(float sign:signs){
        V p=c+X*5.68+Z*sign*2.34;
        rod(p-Y*6,p+Y*9.16,.21,Timber,9);
        beam(p+Y*8.42-X*2.61,p+Y*8.42+X*5.77,.355,Timber);
        beam(p+Y*5.64,p+Y*8.32+X*3.69,.287,Timber);
        beam(p+Y*6.31,p+Y*8.32-X*2.21,.225,Timber);
        for(float y:{.53f,5.24f,6.15f,8.26f})disc(p+Y*y,Y,.257,.19,Brass);
        V pin=p+X*2.07+Y*8.59;
        disc(pin,Z,.53,.317,Brass,21);
        disc(pin,Z,.194,.413,Indigo,16);
        for(float k:signs){
            V hook=pin+X*k*.476;
            filament(hook,p+X*(2.07+k*1.43)+Y*5.51,.062,Weave);
        }
        lantern(p+Y*8.11-X*2.31,1.21);
        filament(p+Y*9,p+Y*8.7+X*5.32,.076,Weave);
        if(clearAt(p,.21))block(p,.24);
    }
    V keel=c+X*7.72+Y*3.314;
    auto crossSection=[&](float z,float h,float s){
        const float r=powf(std::max(.023f,1-z*z),.653f);
        return keel+Z*z*5.777+Y*(z*z*.814f+2.42f*h*h)+X*s*(r*.3+r*1.69*sin(.5f*Pi*h));
    };
    for(float s:signs){
        for(int i=0;i<12;i++){
            float z=i/5.5f-1;
            strand(12,6,[&](float h){return crossSection(z,h,s);},[](float){return .103f;},Timber);
        }
        for(int j=0;j<9;j++){
            if(j>3&&j<8&&s<0)continue;
            float t=j/8.f;
            patch(28,2,[&](float u,float v){return crossSection(2*u-1,t+.107f*v,s);},j==8?Brass:j%2?Timber:Plank);
        }
    }
    beam(keel-Z*4.996,keel+Z*4.996,.27,Bark);
    for(float s:signs)beam(keel+Z*s*4.72,keel+Z*s*6.21+Y*3.97,.255,Brass);
}
inline void anchor(){
    V edge=center(19)+X*5.891;
    for(float s:signs){
        V p=edge+Z*s*2.33;
        beam(p-Y*3,p+Y*9.41,.441,Timber);
        beam(p+Y*6.83,p-Z*s*1.64+Y*8.97,.32,Timber);
        for(float t:{.21f,3.47f,6.76f,9.19f})disc(p+Y*t,Y,.38,.27,Brass);
        lamp(p+Y*9,1.46);
        if(clearAt(p,.39))block(p,.39);
    }
    beam(edge+Y*8.92-Z*2.88,edge+Y*8.92+Z*2.88,.479,Timber);
    V p=edge+Y*1.51;
    for(int i=0;i<9;i++)torus(p+Y*(5.13f+.297f*i),i%2?X:Z,.271,.065,Brass,10,5);
    torus(p+Y*4.644,X,.481,.134,Copper,24,6);
    rod(p,p+Y*4.27,.221,Metal,10,.96,.137);
    rod(p+Y*3.37+Z*1.18,p+Y*3.37-Z*1.18,.126,Copper);
    for(float s:signs){
        V q=p+Z*s*1.78+Y*1.65;
        cord(p,p+Z*s*1.234,q-Y*1.03,q,.19,Metal,21,8);
        triFace(q+Y*.49,q-Y*.38-Z*s*.611,q-Y*.37+Z*s*.397,Brass);
        ball(q+Y*.397,.106,Light,8);
    }
    ball(p,.296,Brass);
}


inline void semaphore(){
    V c=center(15)-Z*5.31;
    block(c,.38);
    rod(c,c+Y*15.46,.327,Timber,12,1,.139);
    for(int j=0;j<3;j++){
        V top=c+Y*(14.f-2.48f*j);
        rod(top-X*(2.14+j),top+X*(2.14+j),.124,Brass,7);
        for(float s:signs){
            V edge=top+X*s*(2.14+j);
            filament(edge,top+Y*1.376,.037,Weave);
            V end=edge+X*s*2.45;
            triFace(edge,edge-Y*1.89,end-Y*.79,j%2?FlagBlue:Flag);
            lantern(edge-Y*.217,.83);
        }
    }
    ball(c+Y*15.54,.287,Light,14);
    for(int i=0;i<11;i++){
        V p=c+Y*(7.44+.49*i)+X*1.91-Z*2;
        filament(c+Y*(14.76-.49*i),p,.032,Weave);
    }
}
inline void hornBank(){
    Scope platform(move(center(20))*turn(Y,-Pi*.5));
    V p=-Z*4.83;
    for(int j=0;j<7;j++){
        const float h=4.28f+2.71f*cosf(Pi*(j-3)/7.f);
        V root=p+X*(j-3)*1.22;
        block(root,.382);
        disc(root+Y*.19,Y,.564,.416,Indigo,11);
        rod(root,root+Y*(h-.12),.282,Copper,12,.94,.19);
        V mouth=root+Y*h;
        cord(mouth-Y*.53,mouth+Y*.341,mouth+Z*.031+Y*.487,mouth+Z*.734+Y*.487,.223,Copper,10,10);
        V face=mouth+Y*.487+Z*.69;
        lathe(face,Z,{{.216,0},{.242,.54},{.392,.82},{.524,.89},{.49,.924},{.322,.795},{.131,.23}},Brass,16);
        disc(face+Z*.24,Z,.141,.116,Shadow,12);
        torus(face+Z*.93,Z,.512,.029,Wick,15,5);
        for(float y:{.94f,2.11f,3.21f,h-.64f})disc(root+Y*y,Y,.282,.162,Brass,10);
    }
    for(float s:signs)lamp(p+X*s*4.64,2.456);
}
inline void lookout(V c) {
    disc(c-Y*.19,Y,4.41,.361,Deck,24);
    disc(c-Y*.43,Y,4.38,.166,Brass,24);
    for(int i=0;i<24;i++){
        V d=az(T*i/24),e=az(T*(i+1)/24);
        V a=c+d*4.32-Y*.414,b=c+e*4.32-Y*.414;
        V m=c+d*(2.12f+.31f*sinf(i*1.2))-Y*3.17;
        V n=c+e*(2.12f+.31f*sinf((i+1)*1.2))-Y*3.17;
        ribbon(a,b,n,m,Reef,rnd(.69,.95));
        triFace(m,n,c-Y*6.324,Reef,rnd(.57,.97));
        if(i%2==0)rod(a-d*.12,a-Y*2.56-d*1.82,.159,Timber,7);
        V p=c+d*4.14,q=c+e*4.14;
        if(!clearAt(p,.26))continue;
        rod(p-Y*.1,p+Y*1.12,.079,Timber,7);
        disc(p+Y*1.114,Y,.091,.124,Brass,8);
        if(i%4==0)lantern(p+Y*1.37,.763);
        if(clearAt(q,.26))for(float h:{.46f,1.02f})rod(p+Y*h,q+Y*h,.044,Weave,6);
        scatter(i%2?BellFlower:PurpleFlower,p-d*.227,i,.63,.85);
    }
    // The brass spotting scope faces out over the northern edge of the world.
    V p=c+V{-1.27,0,-2.43},hinge=p+Y*1.63;
    block(p,.68);
    for(int j=0;j<3;j++){
        V foot=p+az(T*j/3)*.697;
        rod(foot,hinge,.084,Timber,8);
        rod(foot,foot+(hinge-foot)*.23,.089,Brass,8);
        rod(hinge+(foot-hinge)*.585,hinge-Y*.87,.037,Copper,6);
    }
    disc(hinge,Y,.25,.27,Brass,15);
    V d=norm(V{-.694,.25,-1}),axis=norm(cross(d,Y)),tube=hinge+Y*.193;
    disc(tube,axis,.219,.68,Copper,16);
    rod(tube-d*.92,tube+d*1.12,.151,Indigo,16,1,.293);
    for(float t:{-.94f,-.49f,.25f,.84f,1.1f})disc(tube+d*t,d,.237f+t*.073f+.041f,.141,Brass,16);
    disc(tube-d*1.017,d,.138,.023,Jade,16);
    disc(tube+d*1.18,d,.279,.041,Crystal,16);
    V mast=c-X*3.61+Z*1.28;
    block(mast,.185);
    rod(mast,mast+Y*6.44,.153,Timber,8,1,.061);
    ball(mast+Y*6.42,.146,Brass,11);
    for(int j=0;j<3;j++){
        V p=mast+Y*(6.17f-.931f*j);
        triFace(p,p-Y*.766,p-X*2.61-Y*.41,j==1?Sail:Flag);
    }
}
inline void rung(){
    const V c=center(21);
    const V a=center(17)-Z*(sites[17].radius+.12f),b=c+Z*(sites[21].radius+.12f);
    lookout(c);
    for(float sign:signs){
        V u=a+X*sign*1.032,v=b+X*sign*1.032;
        rod(u+Z*.264-Y*.19,u+Z*.264+Y*1.37,.121,Timber,7);
        rod(v-Z*.312-Y*.41,v-Z*.312+Y*1.214,.121,Timber,7);
        for(V root:{u,v})lantern(root+Y*1.44,.794);
        rod(u,v,.075,Weave,7);
        rod(u+Y*1.22+Z*.21,v+Y*1.22-Z*.31,.05,Weave,6);
        for(int i=0;i<8;i++){
            V q=mixLinear(u,v,i/7.f);
            rod(q,q+Y*1.21,.052,Timber,6);
            disc(q+Y*1.214,Y,.093,.123,Brass,8);
        }
    }
    for(int i=0;i<=28;i++){
        V q=mixLinear(a,b,i/28.f);
        box(q-Y*.042+Z*.074,{2.28,.129,.18},i%3?Plank:Timber);
        for(float sign:signs)disc(q+X*1.03*sign+Z*.064,X,.111,.132,Weave,7);
    }
    for(V p:{a+Z*.365,b-Z*.391})box(p-Y*.126,{2.42,.222,.941},Timber);
}
inline void misc(){
    V p=center(7)-X*4.27-Z*2.46;
    if(clearAt(p,.71)){
        block(p,.681);
        rod(p,p+Y*2.61,.559,Vermilion,16);
        orb(p+Y*2.594,{.585,.43,.586},Copper,15);
        box(p+Y*1.97+X*.55,{.109,.391,.713},Indigo);
        box(p+Y*1.992+X*.61,{.139,.124,.57},Shadow);
        V seal=p+X*.581+Y*1.342;
        box(seal,{.091,.421,.667},Linen);
        for(float side:signs)filament(seal+X*.051+Y*.189+Z*side*.332,seal+X*.051-Y*.045,.019,Leather);
        disc(seal+X*.069-Y*.046,X,.082,.045,Vermilion,11);
        rod(p+Y*3.02,p+Y*3.88,.046,Brass,7);
        ball(p+Y*3.894,.099,Brass,10);
        triFace(p+Y*3.797,p+Y*3.315,p+Y*3.58-Z*.738,Flag);
        for(float h:{.21f,.41f,2.42f})disc(p+Y*h,Y,.629,.119,Brass,16);
    }
    V foot=center(3)-X*5.366;
    rod(foot,foot+Y*7,.142,Timber,8,.79,.056);
    ball(foot+Y*7,.117,Light);
    for(int j=0;j<8;j++){
        patch(12,3,[&](float u,float v){
            const float t=(v+j)/8.f;
            V d=Y*cosf(u*T)+Z*sinf(u*T);
            return foot+Y*(6.27f-.667f*t)+X*(t*4.27f+.18f)+d*(.663f-.377f*t);
        },j%2?Linen:Flag);
    }
    V a=center(14)+Y*.041;
    disc(a,Y,3.47,.076,Indigo,36);
    rim(a+Y*.044,Y,3.46,.16,.08,Brass,54);
    for(int k=0;k<16;k++){
        V p=a+Y*.081,d=az(T*k/16.f);
        V tip=p+d*(k%2?1.79f:3.08f);
        triFace(p,tip,p+az(T*(k+.84f)/16),k%2?Copper:Chalk);
        triFace(p,tip,p+az(T*(k-.84f)/16),k%2?Jade:Brass);
    }
}
inline void enrich(){
    grotto();dock();anchor();semaphore();hornBank();rung();misc();
}
}

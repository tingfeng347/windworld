#pragma once
#include "world.hpp"

namespace windcraft {
inline void bobbin(V p,float r,float h,int color){
    rod(p,p+Y*h,r,color,13);
    for(float k:{.05f,.95f}){
        disc(p+Y*(k*h),Y,1.209*r,.068,Bark,14);
        torus(p+Y*(k*h),Y,1.193*r,.017,Brass,14,5);
    }
    for(int j=0;j<7;j++)torus(p+Y*(h*(j+1)/8),Y,r,.016,color,12,5);
    rod(p+Y*h,p+Y*(h+.126),.042,Timber,8);
}
inline void paperKite(V p,float scale,float tilt,int main,int tail,bool fly){
    Scope canopy(move(p)*turn(Z,tilt),fly?18:0);
    V top=Y*(scale*1.091),low=-Y*(scale*1.546);
    V left=-X*scale,right=X*scale;
    V tip=Z*(.159*scale);
    triFace(top,left,tip,main);triFace(top,tip,right,Sail);
    triFace(tip,left,low,Sail);triFace(tip,low,right,main);
    for(V v:{top,left,low,right})filament(tip,v,.023*scale,Brass);
    for(V v:{left,right}){
        filament(v,top,.021*scale,Weave);
        filament(v,low,.023*scale,Weave);
    }
    disc(tip+Z*.014,Z,.232*scale,.061,Brass,11);
    disc(tip+Z*.054,Z,.177*scale,.032,Indigo,11);
    disc(tip+Z*.091,Z,.076*scale,.033,Light,8);
    for(float sign:signs){
        V a=Y*.157*scale+X*(.523*sign*scale)+Z*(.111*scale);
        disc(a,Z,.147*scale,.061,sign>0?main:Calico,11);
        disc(a+Z*.047,Z,.079*scale,.046,Midnight,10);
        ball(a+Z*.08+Y*.029,.039*scale,Linen,6);
    }
    if(!fly)return;
    V a=low;
    for(int i=0;i<13;i++){
        V b=low+V{.073f*i+.182f*sinf(i*.64f),-.242f*(i+1),-.069f*i}*scale;
        filament(a,b,.021*scale,Sail);
        if(i%3==0){
            for(float s:signs){
                V end=a+X*(.21*s*scale);
                triFace(a,end-Y*.088*scale,end+Y*.104*scale,i%2?tail:main);
            }
        }
        a=b;
    }
}
inline void workshop(){
    V c=center(8);
    {
        Scope shed(move(c+X*5.63)*turn(Y,-Pi*.5));
        for(int i=-4;i<=4;i++)block({i*.741f,0,0},.756);
        for(float sign:signs){
            V p=X*sign*2.911;
            for(float s:signs){
                V leg=p+Z*s*.469;
                box(leg+Y*.593,{.176,1.219,.176},Timber);
                rod(leg+Y*.72,leg+Y*4.94,.087,Bark,7);
                disc(leg+Y*4.62,Y,.148,.215,Brass,9);
            }
            lantern(p+Y*3.418+Z*.796,1.03);
            filament(p+Y*3.564+Z*.796,p+Y*4.271+Z*.796,.029,Weave);
            beam(p-Z*.469+Y*4.49,p+Z*1.566+Y*4.138,.122,Timber);
        }
        for(int i=-5;i<=5;i++){
            V p=X*(i*.584);
            V a=p-Z*.651+Y*4.63,b=p+Z*1.532+Y*4.204;
            int mat=i%2?Sail:Coral;
            ribbon(a-X*.292,a+X*.292,b+X*.292,b-X*.292,mat);
            triFace(b-X*.309,b+X*.296,b-Y*.47,mat);
            filament(b-X*.286,b+X*.286,.039,Brass);
            if(abs(i)>1)box(p+Y*.549,{.555,1.104,1.033},Plank,i%2?.88:1.01);
        }
        beam({-3.1,4.641,-.512},{3.1,4.641,-.512},.129,Bark);
        box({0,1.196,0},{6.352,.26,1.223},Timber);
        box({0,.087,0},{6.216,.147,1.223},Plank);
        for(int j=-2;j<=2;j++){
            float h=(j%2?.443f:.681f)+.068f*j;
            bobbin({j*.628f-1.236f,1.313,.113},.24,h,j<0?(j%2?FlagBlue:Coral):j%2?Sail:Jade);
            filament({j*.628f-1.236f,1.41f+h,.113},{j*.374f-1.263f,4.578f,-.363f},.014,Sail);
        }
        paperKite({1.56,2.826,.196},.824,.174,Coral,Weave,false);
        paperKite({-1.83,3.01,.12},.601,-.305,FlagBlue,Sail,false);
        box({-.526f,2.682f,-.209f},{.046,.057,1.28},Brass);
        V spindle={-.509,2.692,.247};
        {
            Scope reel({},spin(spindle,1.27,Z,8));
            disc(spindle,Z,.446,.581,Weave,15);
            for(float s:signs){
                V a=spindle+Z*(s*.284);
                torus(a,Z,.644,.063,Copper,18,6);
                for(int j=0;j<8;j++)beam(a,a+radial(T*j/8)*.681,.046,Brass);
                disc(a,Z,.194,.09,Bark,10);
                rod(a+X*.484,a+X*.484+Z*.268*s,.057,Midnight,7);
            }
        }
        for(int j=0;j<3;j++)bobbin({(j-1)*.446f,.18,.167},.163,.714,j%2?Sail:Bloom);
    }
    // Seven individual paper kites share the same wind field as their
    // curved tethers. The lower ends of the strings remain tied to the rail.
    for(int j=0;j<7;j++){
        V q=c+V{8.316f+sinf(j*3.568f)*6.23f,9.68f+(j*13)%12+2.42f*(j%2),(j-3)*5.172f};
        V anchor=c+V{6.171,4.67f,(j-3)*.793f};
        Scope airborne({},18);
        cord(anchor,anchor+Y*5-X*.65,q-X*4.151-Y*2.14,q,.023,Linen,18,4);
        paperKite(q,j%3?1.316:1.786,cosf(j*2.18f)*.446,j%3?Coral:FlagBlue,Silk,true);
    }
}

// A full-size swallow glider laid across two trestles. Bent spars support
// two layers of scalloped silk and the forked tail.
inline void drydock(){
    Scope shed(move(center(22))*turn(Y,-1.36));
    V keel=-Z*3.496+Y*2.217;
    for(float s:signs){
        V t=-Z*3.644+X*s*1.617;
        block(t,.764);
        for(float a:signs)beam(t+Z*a*.63,t+Y*2.291,.152,Timber);
        beam(t+Y*.81+Z*.51,t+Y*.81-Z*.51,.141,Copper);
        box(t+Y*2.173,{.31,.132,1.386},Brass);
        V mast=-Z*2.76+X*s*4.381;
        if(clearAt(local(mast),.28)){
            block(mast,.245);
            rod(mast,mast+Y*6.18,.161,Timber,8,1,.082);
            for(float f:{.68f,2.007f,5.856f})disc(mast+Y*f,Y,.174,.129,Metal,9);
            lantern(mast+Y*6.29,1.233);
            triFace(mast+Y*5.86,mast+Y*4.91,mast+X*s*1.69+Y*5.43,Flag);
            filament(mast+Y*5.813,keel+X*s*3.431+Y*.716,.036,Weave);
        }
    }
    for(int j=-3;j<=3;j++)block({j*.621f,0,-3.713},.514);
    Scope wings({},19); // Stationary centerpiece, casts shadows and retains fine detail in ink.
    V prow=keel+Z*2.365+Y*.241;
    V stern=keel-Z*2.091;
    beam(prow,stern,.208,Copper);
    orb(keel+Z*.453,{.517,.475,1.646},Midnight,14);
    orb(prow-Z*.416,{.514,.583,.663},Lapis,14);
    orb(prow-Z*.282-Y*.273,{.438,.334,.57},Linen,12);
    rod(prow+Z*.114,prow+Z*.742,.26,Brass,6,1,.02);
    for(float s:signs){
        V eye=prow-Z*.181+X*s*.378+Y*.12;
        ball(eye,.146,Linen,9);
        ball(eye+Z*.069+X*s*.054,.107,Shadow,8);
        ball(eye+Z*.15+Y*.032+X*s*.066,.037,Light,7);
        auto wing=[&](float u,float v){
            float side=s*(.189f+4.353f*u);
            float sweep=(1.227f+.83f*sinf(u*Pi)-2.86f*u*u);
            float chord=(2.367f+.121f*cosf(u*Pi*10))*(1-u*u*.867f);
            return keel+V{side,.103f+1.38f*u*u+.312f*sinf(Pi*v)+.16f*sinf(T*u),sweep-v*chord};
        };
        for(int i=0;i<20;i++)for(int j=0;j<8;j++){
            float u=i/20.f,v=j/8.f;
            V a=wing(u,v),b=wing(u+.05,v),c=wing(u+.05,v+.125),d=wing(u,v+.125);
            int mat=j==0?Copper:j<=2?Lapis:j==3?Brass:j<6?Linen:i%4==0?Coral:FlagBlue;
            ribbon(a,b,c,d,mat);
            if(j==0||j==7)filament(a,b,.057,Brass);
            if(i%2==0)filament(a,d,.031,Timber);
        }
        V tip=stern-Z*1.784+X*s*1.766+Y*1.693;
        V outer=keel-Z*1.374+X*s*.93;
        triFace(tip,outer,stern,Lapis);
        triFace(keel,outer,stern,FlagBlue);
        beam(tip,outer,.07,Brass);beam(tip,stern,.086,Timber);
        for(int i=0;i<5;i++){
            V q=wing(.31f+i*.092f,.059);
            filament(q-Y*.022,keel-Y*.781,.019,Sail);
        }
    }
    orb(keel-Y*.921,{.83,.39,.69},Leather,12);
    torus(keel-Y*.751,Y,.706,.085,Brass,22,5);
    lantern(keel-Y*1.321,.62);
}
inline void chime(V a,float length,float r){
    Scope axle({},spin(a,.72+r*1.143,X,WindChime));
    V bell=a-Y*length;
    filament(a,bell+Y*r*.977,.037,Weave);
    lathe(bell,Y,{{r,.068f*r},{.947f*r,.261f*r},{.698f*r,.547f*r},
        {.652f*r,1.254f*r},{.472f*r,1.526f*r},{.143f*r,1.734f*r}},Brass,16);
    torus(bell+Y*.177*r,Y,r,.057*r,Copper,16,6);
    torus(bell+Y*.519*r,Y,.771*r,.064*r,Indigo,16,6);
    for(int j=0;j<9;j++){
        V p=bell+az(j*T/9)*r*.686+Y*r*.883;
        ball(p,.087*r,j%2?Glow:Midnight,7);
    }
    V tip=bell-Y*.389*r;
    filament(bell+Y*.861*r,tip,.041,Copper);
    ball(tip,.196*r,Light,11);
    V paper=tip-Y*.781;
    filament(tip,paper,.014,Weave);
    ribbon(paper-X*.108,paper+X*.108,paper+X*.16-Y*.58,paper-X*.088-Y*.58,Coral);
    box(paper-Y*.367,{.196,.05,.065},Calico);
}
inline void reef(){
    Scope perch(move(center(23))*turn(Y,-1.389));
    // Curled tusks between the surf and the sky cradle a row of wind bells.
    auto rail=[](float u){
        return V{4.931f*(2*u-1),5.43f+2.182f*sinf(Pi*u),-3.525f+.821f*sinf(Pi*u)};
    };
    for(float s:signs){
        V p{4.471f*s,0,-3.163};
        V end=rail(s<0?0:1);
        V tip=end+Y*2.032+X*1.447*s;
        if(clearAt(local(p),.534)){
            block(p,.531);
            disc(p+Y*.16,Y,.742,.342,Lapis,11);
            cord(p,p+Y*2.346-X*s*1.217,end-Y*1.237,end,.461,Plume,17,9,1,.227);
            for(float k:{.467f,.897f})disc(p+Y*k-X*s*.23,Y,.486,.177,Brass,12);
        }else{
            V f={3.271f*s,0,-4.263};
            block(f,.598);
            cord(f,f+Y*3.156,end-Y*1.247,end,.491,Plume,18,9,1,.251);
        }
        cord(end,end+Y*.86,tip-X*s*.82,tip,.249,Plume,10,9,.96,.047);
        lantern(tip,.99);
        beam(end-Y*.934,rail(s<0?.17:.83),.166,Brass);
    }
    strand(36,8,rail,[](float t){return .177f+.061f*sinf(t*Pi);},Timber);
    for(int j=0;j<9;j++){
        V q=rail(.073f+j*.10675f);
        float r=(j==4?.95f:.369f+.122f*(j%2));
        disc(q,X,r*.541,.122,Brass,10);
        chime(q,j==4?3.834f:1.986f+.749f*cosf(2.43f*j),r);
    }
    V plate=-Z*3.25;
    block(plate,1.11);
    disc(plate+Y*.164,Y,1.22,.327,Indigo,18);
    disc(plate+Y*.37,Y,1.017,.15,Brass,19);
    disc(plate+Y*.631,Y,.82,.43,Timber,18);
    torus(plate+Y*.851,Y,.738,.054,Glow,21,5);
    illuminate(plate+Y*1.517,-4.271);
    for(int i=0;i<36;i++){
        V p=az(T*i/36)*5.913;
        if(!clearAt(local(p),.32))continue;
        for(int j=0;j<5;j++){
            V d=az(i*.26+j*T/5);
            blade(p,p+d*.713+Y*rnd(.21,1.18),cross(Y,d)*.198,.211,j%2?Grass:Sprig);
        }
        if(i%3)scatter(BellFlower,p,i,.971,1.42);
    }
}
inline void build(){
    seed=771320;
    workshop();drydock();reef();
}
}

#pragma once
#include "shelters.hpp"

namespace wilds::miller {
using namespace craft;
constexpr float radius=5.63f;
const V spindle{.181f,1.553f,-1.612f};
const V chute=spindle+V{-.642f,-.583f,1.589f};
inline void layout(){foundation(26,-16,.124f,radius,radius,4.574);shelter.circular=true;}
inline void linkUp(){
    shelterStop("麦穗风磨",{.476,0,1.474},{-3.286,2.346,1.245},spindle,chute);
    path(15,shelter.id,{shelter.base({0,0,8.43}),shelter.base({0,0,4.11})},1.203);
}
inline void sails(){
    // The shaft is above the head-clearance envelope even at six o'clock.
    const V hub{0,17.53,6.811};
    rod(hub-Z*7,hub,.731,Timber,18);
    disc(hub,Z,.931,.572,Brass,18);
    Scope wheel({},spin(hub,1,Z,MillTrain));
    for(int k=0;k<4;k++){
        Scope blade(move(hub)*turn(Z,k*Pi/2));
        V u{0,2.562,0},v{0,13.39,0};
        beam(O,v,.327,Bark,X,.302);
        beam(u+X*1.421,v+X*3.284,.181,Timber,X,.119);
        for(int i=0;i<14;i++){
            float f=i/13.f;
            V a=mixLinear(u,v,f),b=a+X*mixLinear(1.421f,3.284f,f);
            beam(a,b,i%3?.087:.13,Timber,Z,.11);
            for(int j=0;j<2;j++)disc((j?b:a)+Z*.116,Z,.088,.073,Patina,9);
        }
        auto cloth=[&](float t,float f){
            V a=mixLinear(u,v,t);
            float w=mixLinear(1.421f,3.284f,t);
            return a+X*w*f+Z*(.296f*sinf(Pi*f)*(1+.081f*sinf(t*13*Pi))+.031f);
        };
        for(int j=0;j<4;j++){
            float f0=j==0?.012f:j==1?.08f:j==2?.167f:.801f;
            float f1=j==0?.08f:j==1?.167f:j==2?.801f:.982f;
            patch(34,7,[&](float x,float y){return cloth(x,mixLinear(f0,f1,y));},j==0?CrimsonSail:j==3?Jade:Sail,.98,-1);
        }
        for(int j=1;j<9;j++){
            float t=j*.104f;
            V a=cloth(t,.892)+Z*.027,b=cloth(t+.057,.892)+Z*.027;
            V mid=(a+b)*.5;
            ribbon(a,mid-X*.163,b,mid+X*.163,Enamel);
        }
        for(float t:{.191f,.228f,.854f,.912f})for(int j=1;j<13;j++){
            float f=j/14.f;
            filament(cloth(t,f)+Z*.023,cloth(t,f+.069f)+Z*.023,.049,j>10?Weave:t>.88?Brass:Rug);
        }
    }
    disc(hub+Z*.231,Z,.836,.639,Bark,24);
    rim(hub+Z*.594,Z,.79,.153,.177,Brass,24);
    for(int k=0;k<10;k++){
        auto a=hub+Z*.677+radial(k*T/10)*.73;
        bolt(a,Z,.063,Patina);
    }
    orb(hub+Z*.544,{.45,.45,.351},Brass,16);
}
inline void tower(){
    disc({0,-.64,0},Y,5.726,1.332,Stone,48,.79);
    disc({0,.019,0},Y,5.427,.059,Plank,48,.978);
    for(int i=-11;i<=11;i++){
        float x=i*.433f,gap=sqrtf(5.187f*5.187f-x*x);
        box({x,.049,0},{.012f,.007f,2*gap},Bark,.595);
    }
    // Each opening spans whole wall segments. Edge trims are separate
    // solids. A wide southwest bay faces the moored balloon.
    constexpr int steps=56;
    float step=T/steps;
    for(int i=-28;i<28;i++){
        float a=(i+.5f)*step;
        V n=az(a),across=cross(Y,n);
        V p=n*5.442;
        auto wall=[&](float low,float high){
            box(p+Y*((low+high)*.5),{.65f,high-low,.479},Chalk,rnd(.879,1.037),across,Y,n);
        };
        if(i>=-3&&i<3){
            wall(3.592,6.527);
        }else if((i>=-13&&i< -4)||(i>=5&&i<10)||(i>=21&&i<27)){
            wall(-.414,.923);wall(5.376,6.574);
            for(float y:{.871f,5.351f})box(p+Y*y,{.714,.173,.787},Bark,.79,across,Y,n);
            if(i>0&&i%2==0)box(p+Y*2.94,{.068,4.862,.147},Patina,1,across,Y,n);
        }else{
            wall(-.457,6.547);
            box(p+Y*.278,{.673,.447,.521},Stone,.911,across,Y,n);
        }
    }
    for(int i:{-24,-18,-13,-4,4,10,15,21,27}){
        auto n=az(step*i);
        box(n*5.259+Y*3.26,{.243,6.622,.321},Timber,.733,cross(Y,n),Y,n);
        beam(n*5.19+Y*4.261,n*3.751+Y*6.024,.168,Bark);
        box(n*5.251+Y*.238,{.389,.423,.435},Patina,.735,cross(Y,n),Y,n);
    }
    for(float s:signs){
        auto a=V{1.868f*s,1.814f,5.187f};
        box(a,{.367,3.824,.67},Mahogany);
        for(float y:{.014f,3.33f})box({a.x,y,a.z},{.493,.287,.751},Patina);
        auto lamp=a+X*s*.481+Z*.467+Y*.726;
        lantern(lamp,1.14);
        rod(lamp+Y*.277,lamp+Y*.277-Z*.981,.053,Bark,6);
    }
    box({0,3.642f,5.28f},{4.63,.316,.794},Timber,.696);
    box({0,4.276f,5.602f},{2.747,.891,.29},Jade,.806);
    for(float s:signs)box({0,4.276f+s*.423f,5.747f},{2.8,.059,.032},Enamel);
    vaults::palace::star({0,4.298,5.771},X,Y,.394,Weave,4);
    for(float y:{5.692f,6.047f,6.466f})
        rim(Y*y,Y,5.413,.289,.216,Timber,48,.81);
    disc(Y*6.418,Y,5.671,.389,Plank,48,.748);
    rod(Y*6.438,Y*18.737,5.586,Chalk,32,.95,3.877);
    for(float y:{6.417f,10.717f,12.08f,17.741f,18.71f}){
        float r=5.736f-(y-6.4f)*.136f;
        rim(Y*y,Y,r,.314,.271,Bark,36,.855);
        rim(Y*(y+.234),Y,r,.229,.119,Timber,36,.93);
    }
    skyport::gallery(Y*10.72,5.714,32,false);
    for(int k=0;k<12;k++){
        V n=az(k*T/12),s=cross(Y,n);
        V p=n*5.238+Y*8.583;
        box(p,{1.391,1.841,.281},Bark,.78,s,Y,n);
        box(p+n*.167,{1.163,1.653,.104},Light,.614,s,Y,n);
        box(p+n*.222,{.093,1.661,.122},Timber,.71,s,Y,n);
        box(p+n*.222,{1.351,.089,.101},Timber,.71,s,Y,n);
        box(p-Y*.93,{1.637,.217,.813},Timber,.672,s,Y,n);
        if(k%3==1){
            for(int j=0;j<3;j++)scatter(Thicket,p-Y*.691+n*.448+s*(j-1)*.52,k,.712,.533);
            scatter(HangingLeaf,p-Y*.732+n*.613,k,.741,.871);
        }
    }
    disc(Y*18.764,Y,5.02,.319,Mahogany,42);
    for(int j=0;j<7;j++){
        V a=Y*(18.924+j*.896),b=a+Y*1.126;
        rod(a,b,4.995-.691*j,j%2?Brick:Leather,40,1,4.188-.682*j);
        rim(a+Y*.041,Y,4.981-.691*j,.051,.093,Timber,42,.871);
    }
    rod(Y*24.91,Y*27.32,.062,Patina,8);
    ball(Y*27.12,.193,Brass,11);
    triFace({0,27.108,0},{0,25.795,0},{3.361,26.184,.612},Flag);
    sails();
}

// The two pitch circles touch. Every 32-tooth turn advances the pinion
// through exactly two revolutions, with an initial half-tooth offset.
inline void cog(V center,float r,int count,float speed,float registerAngle=0){
    Scope gear(move(center)*turn(Y,registerAngle),spin(center,speed,Y,MillTrain));
    float width=T*r*.428f/count;
    disc(O,Y,r*.217,.591,Bark,24);
    for(float s:signs){
        disc(Y*s*.314,Y,r*.197,.094,Patina,24);
        rim(Y*s*.156,Y,r*.861,.069,.047,Brass,48);
    }
    for(int i=0;i<8;i++){
        V n=az(i*T/8);
        beam(n*r*.171,n*r*.899,r*.093,Timber,Y,.216,.761);
        for(float s:signs)bolt(n*r*.823+Y*s*.146,Y*s,.048,Patina);
    }
    rim(O,Y,r-.186,.291,.302,Timber,48,.792);
    for(int j=0;j<count;j++){
        V n=az(j*T/count),v=cross(Y,n);
        box(n*(r-.027),{width,.291,.274},j%4?Timber:Bark,.946,v,Y,n);
        disc(n*(r-.083)-Y*.165,Y,.031,.047,Copper,7);
    }
}
inline void sack(V p,float r,float h,bool flour){
    lathe(p,Y,{{.673f*r,0},{.873f*r,h*.126f},{r,h*.617f},{.839f*r,h*.876f},
        {.876f*r,h*.989f},{.676f*r,h*.986f},{.596f*r,h*.82f},{0,h*.82f}},Weave,19,.901);
    for(int i=0;i<3;i++)torus(p+Y*h*(.896+.044*i),Y,r*.853,.014,Leather,19,5);
    if(flour && h<.7f){
        // Only the bag under the chute fills. Keep the sack mesh still.
        Scope flourLevel({},31);
        orb(p+Y*h*.893,{r*.741f,h*.221f,r*.741f},Linen,23);
    }else orb(p+Y*h*.871,{r*.71f,h*.19f,r*.72f},flour?Linen:Wheat,16);
    if(!flour)for(int k=0;k<82;k++){
        V ear=az(k*2.399)*r*rnd(.182,.625);
        ear+=p+Y*h*(1.075-.34*sq(flat(ear)/r));
        orb(ear,{.041,.039,.064},k%2?Flax:Calico,6,rnd(.69,1.038));
    }
    for(float sign:signs){
        V side=norm(V{sign*.17f,.98,0});
        rod(p+Z*r*.98+Y*h*.398,p+Z*r*.97+Y*h*.558+X*sign*.091,.018,Leather,6);
        for(int k=0;k<4;k++){
            V a=p+Z*r*.989+Y*h*(.462+.068*k);
            blade(a,a+Y*.077+X*sign*.105,side*.029,.018,Patina);
        }
    }
}
inline void wheat(V base){
    for(int j=0;j<22;j++){
        V d=az(j*2.384f);
        V a=base+d*rnd(.081,.296),b=base+Y*rnd(1.06,1.389)+d*rnd(.243,.398);
        rod(a,b,.016,Flax,5);
        for(int i=0;i<8;i++){
            V t=b+Y*(.064*i);
            V w=az(i*2.399f+j);
            V tip=t+w*.074+Y*.074;
            egg(t,tip,.037,.031,i%3?Wheat:Calico,6);
            rod(tip,tip+Y*.144+w*.054,.006,Wheat,4);
        }
    }
    for(int i=0;i<4;i++)torus(base+Y*(.47+.037*i),Y,.329,.019,Rug,22,5);
}
inline void millwork(){
    const V large{spindle.x,4.021f,spindle.z};
    const V small=large+X*3.03;
    // Vertical main shaft, side pinion, closed wooden hopper and stone bed.
    for(V v:{large,small}){
        V base=v-Y*v.y;
        auto ratio=v.x<1?1.f:-2.f;
        {
            Scope drive({},spin(base,ratio,Y,MillTrain));
            float r=v.x<1?.206f:.142f;
            rod(base,base+Y*6.614,r,Bark,8,.69);
            for(float h:{.33f,.916f,1.502f,2.099f,3.311f,4.792f,5.751f}){
                disc(base+Y*h,Y,r*1.362,.136,Patina,12);
                for(int i=0;i<4;i++){
                    V a=az(i*Pi/2);
                    bolt(base+Y*h+a*r*1.348,a,.042,Brass);
                }
            }
        }
    }
    cog(large,2.02,32,1);
    cog(small,1.01,16,-2,Pi/16);
    for(float h:{4.9f,5.383f}){
        V o{0,h,spindle.z};
        box(o,{9.67,.242,.29},Bark);
        for(V v:{large,small})disc({v.x,h,v.z},Y,.437,.423,Timber,12);
    }
    V base=spindle-Y*spindle.y;
    disc(base+Y*.522,Y,1.41,.889,Stone,28,.863);
    for(float y:{.29f,.869f,.996f})rim(base+Y*y,Y,1.411,.046,.112,Patina,28);
    for(int j=0;j<24;j++){
        float a=j*T/24;
        V n=az(a),v=cross(Y,n);
        box(base+n*1.418+Y*.59,{.023,.506,.038},Ash,.826,v,Y,n);
        bolt(base+n*1.451+Y*.899,n,.033,Brass);
    }
    disc(base+Y*1.041,Y,1.461,.109,Bark,32);
    disc(base+Y*1.139,Y,1.27,.204,Chalk,32,.796);
    {
        Scope stone({},spin(spindle,1,Y,MillTrain));
        disc(spindle-Y*.094,Y,1.254,.398,Stone,32,1.082);
        disc(spindle+Y*.118,Y,1.223,.039,Chalk,32,.761);
        rim(spindle-Y*.112,Y,1.251,.043,.144,Copper,32,.768);
        for(float r:{.376f,1.043f,1.194f})rim(spindle+Y*.147,Y,r,.019,.022,Patina,42);
        for(int i=0;i<32;i++){
            V n=az(i*T/32),v=cross(Y,n);
            V a=spindle+Y*.144+n*.336;
            V b=spindle+Y*.144+n*.938+v*.416;
            rod(a,b,.009,Ash,4);
            if(i%2==0)bolt(spindle+n*1.291-Y*.107,n,.042,Brass);
        }
        // Handle projects inside the radius of the stationary base.
        V o=spindle+V{.717,.156,.716};
        rod(o,o+Y*.612,.078,Timber,12);
        disc(o+Y*.032,Y,.119,.084,Patina,12);
        disc(o+Y*.523,Y,.108,.276,Bark,12);
        rim(o+Y*.632,Y,.108,.013,.039,Brass,12);
    }
    // Wood flour chute with separately modelled side boards and spout.
    V channel=norm(horizontal(chute-spindle)),across=cross(Y,channel);
    V a=base+channel*1.072+Y*1.203;
    beam(a,chute,.322,Timber,Y,.062);
    for(float s:signs)beam(a+across*s*.171+Y*.068,chute+across*s*.171+Y*.068,.042,Bark,Y,.149);
    sack(chute+channel*.156-Y*.909,.446,.648,true);
    wheat({-2.682,.045,-3.359});
    wheat({-2.863,.045,-2.629});
    sack({-3.511,.048,-1.94},.617,1.061,false);
    sack({-2.398,.05,-1.64},.501,.868,false);
    sack({-.363,.05,-4.217},.412,.771,true);
}
// The two drawings are pinned to the inner face above head height.
// The elevation and the paired pitch circles describe this very machine.
inline void plans(float theta,bool elevation){
    V outward=az(theta);
    Scope page(move(outward*5.064+Y*3.021)*turn(Y,theta+Pi));
    int paper=elevation?Vellum:Lapis,ink=elevation?Patina:Flax;
    box(O,{1.84f,1.66f,.014f},paper,elevation?.88:.74);
    for(float s:signs){
        rod({-.99f,.843f*s,0},{.99f,.843f*s,0},.041,Timber,10);
        for(float t:signs)disc({s*.838f,.756f*t,.017},Z,.029,.021f,Brass,10);
        rod({.795f*s,.882f,0},{0,1.247f,-.101f},.011,Bark,6);
        panel(Y*s*.709+Z*.014,X*1.619,Y*.013,ink);
        panel(X*s*.809+Z*.014,X*.013,Y*1.414,ink);
    }
    auto trace=[&](V a,V b,float w=.009f){
        filament(a+Z*.027,b+Z*.027,w,ink,.811);
    };
    if(elevation){
        const V c=Y*.178+Z*.028;
        for(float sign:signs){
            trace(X*sign*.291-Y*.572,X*sign*.197+Y*.275);
            trace(X*sign*.257+Y*.286,Y*.544);
            trace(X*sign*.075-Y*.572,X*sign*.075-Y*.326);
        }
        for(float y:{-.572f,-.243f,-.205f,.26f})trace(Y*y-X*.375,Y*y+X*.375);
        for(int a=0;a<4;a++){
            V d=radial(a*T*.25+.439),side=cross(Z,d);
            trace(c,c+d*.614,.017);trace(c+d*.113+side*.05,c+d*.613+side*.109);
            for(int j=1;j<6;j++){
                auto s=c+d*(.113+.1*j);
                trace(s,s+side*(.041+.014*j),.007);
            }
        }
        disc(c+Z*.029,Z,.069,.016,Amber,12);
        for(int i=0;i<4;i++){
            auto s=X*.419-Y*(.344+.051*i);
            trace(s,s+X*(i%2?.193:.283),.008);
        }
    }else{
        const V c1=-X*.237+Y*.038,c2=c1+X*.657;
        for(int i=0;i<2;i++){
            const V c=i?c2:c1;
            float r=i?.219f:.438f;
            for(float k:{1.f,.84f,.193f})rim(c+Z*.027,Z,r*k,.013,.014,ink,36,.862);
            for(int j=0;j<(i?16:32);j++){
                V n=radial(T*j/(i?16:32)+(i?Pi/16:0));
                trace(c+n*r*.998,c+n*(r+.04),.011);
                if(j%4==0)trace(c+n*r*.193,c+n*r*.84);
            }
        }
        for(int i=0;i<4;i++){
            V o=X*.248+Y*(.412+.051*i);
            trace(o,o+X*(i%2?.384:.23));
        }
        trace(c1-Y*.56,c2-Y*.56,.006);
        for(V c:{c1,c2})trace(c-Y*.497,c-Y*.611,.008);
    }
}
inline void office(){
    Scope desk(move({3.76,0,1.563})*turn(Y,-2.13));
    table(O,2.256,1.116,.92);
    stool({.565,0,.975});
    paper({.31,.922,-.021},-.242,.689,Letter);
    V map{-.287,.966,.171};
    panel(map,X*.912,-Z*.663,Vellum);
    for(int j=0;j<7;j++){
        auto o=map+X*(j-3)*.104+Y*.004;
        rod(o-Z*.245,o+Z*.244,.004,Patina,5);
        rod(map+Z*(j-3)*.074-X*.376+Y*.007,map+Z*(j-3)*.074+X*.371+Y*.007,.004,Patina,5);
    }
    vaults::palace::star(map+Y*.012,X,Z,.215,Lazuli,8);
    rim(map+Y*.015,Y,.179,.011,.009,Leather,28);
    lantern({-.861,1.27,-.137},.736);
    vase({.881,.931,-.144},.193,.357,Jade);
    lanternGrass({.881,1.279,-.144},Marigold);
}
inline void build(){
    Workshop frame;
    tower();millwork();office();
    plans(-15.51*T/56,true);plans(18.02*T/56,false);
    pendant({1.229,3.071,2.966},3.481,.881);
    pendant({-2.47,2.631,-.463},4.025,.858);
    cask({2.072,0,-3.741},1.137);
    cask({3.046,0,-2.913},.846);
    chest({-2.631,.063,3.418},2.49,1.721);
    for(int i=0;i<3;i++){
        V p{2.756f+.849f*i,0,4.941f-i*.194f};
        sack(p,.381,.869f-.11f*i,false);
    }
}
}

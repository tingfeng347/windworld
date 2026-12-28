#pragma once
#include "wilds.hpp"
#include "dyehouse.hpp"

// The roofed lanes and the two northern terraces sit on a single continuous
// walking surface. Both gates can be crossed, even outside their marked route.
namespace wilds::bazaar {
inline float level(float x,float z){
    return .83f+3.79f*ease(9,26,-z)+1.83f*ease(31,44,abs(x))
        +1.07f*ease(38,53,-z)+.68f*ease(44,57,z);
}
inline void layout(){
    land(Clay,Sand,-4.18,level,[](float x,float z,float){
        return std::max(abs(x),abs(z))<57.21;
    });
    rock=Steps;water=Oasis;dye::layout();
    stop(-1,43,"染布街");
    viewfinder(-3,29,"水花广场","十二道水声",at(3,21,2.15),4.27,
        "池边的铜杯被人摸得发亮。不管从哪一边舀水，都能盛起一小块天空。");
    stop(-1,14,"朱花门");stop(0,0,"乳香道");
    viewfinder(-11,-11,"釉坊阶前","碧蓝穹顶",at(11,-24,16.17),14.16,
        "远看像一整片蓝，走近才发现，一块块釉砖的蓝都不一样。");
    stop(-27,-4,"灯匠巷");stop(-29,16,"驼铃客栈");stop(-20,29,"彩毯间");
    stop(-29,43,"薄荷茶座");stop(-48,30,"城墙影");stop(-49,0,"织毯作坊");
    viewfinder(-43,-27,"铜匠台","风里的铜铃",at(-27,-28,6.67),6.87,
        "最大的铃里住了一窝小鸟。铜匠把铃舌拆走，等它们飞远。");
    stop(-19,-30,"金工廊");stop(-2,-45,"蜜枣摊");stop(26,-44,"北街水塔");
    stop(33,-20,"廊下香铺");stop(47,0,"东边茶楼");stop(29,4,"小陶窑");
    stop(25,23,"铜壶铺");stop(44,38,"无花果庭");stop(21,44,"干花铺");stop(-49,-47,"高墙望台");
    path(0,1);path(0,20,{{5,0,51},{16,0,51}});path(0,8,{{-7,0,50},{-21,0,50}});
    path(1,2);path(1,7);path(1,18,{{10,0,29},{18,0,28}});
    path(2,3);path(2,6,{{-14,0,16}});path(2,17,{{12,0,14},{25,0,13}});
    path(3,4);path(3,5,{{-14,0,0}});path(3,17,{{14,0,0}});
    path(4,12,{{-12,0,-24}});path(4,5,{{-22,0,-10}});
    path(5,6);path(5,10);path(5,12,{{-23.718f,0,-17},{-23.714f,0,-22},{-20,0,-23}});
    path(6,7,{{-29,0,25}});path(6,9,{{-45,0,16}});path(7,8,{{-24,0,37}});path(8,9,{{-46,0,44}});
    path(9,10,{{-52,0,22}});path(10,11);path(11,21,{{-48,0,-29}});
    path(11,12,{{-27,0,-28}});path(12,13,{{-18,0,-42}});path(13,21,{{-28,0,-50}});
    path(13,14);path(14,15);path(15,16,{{46,0,-17}});path(15,17);
    path(16,17);path(16,19,{{51,0,18}});path(17,18,{{29,0,15}});path(18,19,{{41,0,23}});
    path(18,20);path(19,20,{{35,0,44}});dye::linkUp();
}

// Sawn sandstone with inset turquoise and ivory chevrons. The voussoir
// pattern wraps all the way through the throat of each arch.
inline void gateway(V foot,float yaw,bool bells){
    Scope gate(move(foot)*turn(Y,yaw));
    for(float s:signs){
        V p=X*6.56*s;
        box(p+Y*1.24,{4.28,9.66,3.92},Chalk,.89);
        for(int n=-2;n<10;n++){
            float y=n*.53f;
            box(p+Y*y,{4.38,.5,4.02},n%4?Chalk:Steps,.8);
        }
        for(float a:signs){
            V q=p-X*(s*1.86)+Z*a*1.94;
            vaults::palace::pier(q-Y*1.87,7.72,.391);
            lantern(q+Z*a*.71+Y*3.54,1.76);
        }
        for(int k=0;k<25;k++){
            float t0=k/25.f,t1=(k+1)/25.f;
            auto edge=[&](float t,float v,float z){
                V a=cubic({4.36,5.31,0},{4.58,8.42,0},{2.27,9.73,0},{0,11.78,0},t);
                V b=cubic({8.69,5.31,0},{8.69,12.62,0},{7.61,13.28,0},{0,13.28,0},t);
                V c=mixLinear(a,b,v);
                return V{s*c.x,c.y,z};
            };
            auto quadAt=[&](float l,float r,float z,int m){
                ribbon(edge(t0,l,z),edge(t1,l,z),edge(t1,r,z),edge(t0,r,z),m);
            };
            for(float a:signs){
                float z=a*2.03f;
                quadAt(0,.13,z,k%2?Indigo:Steps);quadAt(.13,.18,z,Brass);
                quadAt(.18,.52,z,k%2?Lapis:Jade);
                quadAt(.52,.586,z,Brass);quadAt(.586,1,z,Chalk);
                ribbon(edge(t0,.33,z*1.01f),edge((t0+t1)/2,.50,z*1.01f),
                    edge(t1,.33,z*1.01f),edge((t0+t1)/2,.21,z*1.01f),k%3?Porcelain:Brass);
                rod(edge(t0,0,z),edge(t1,0,z),.098,Brass,7);
            }
            ribbon(edge(t0,0,-2.03),edge(t0,0,2.03),edge(t1,0,2.03),edge(t1,0,-2.03),k%2?Chalk:Steps);
        }
        box(p+Y*9.18,{4.27,7.53,3.99},Steps,.846);
    }
    box(Y*12.64,{17.46,1.67,4.08},Chalk,.82);
    for(int n=0;n<4;n++)box(Y*(13.38+.233*n),{17.76f+.21f*n,.237,4.26f+.107f*n},n%2?Steps:Lapis);
    for(int n=-11;n<=11;n++){
        V c=X*n*.75+Y*14.42;
        box(c,{.483,.71,4.12},Chalk);
        for(float a:signs)box(c+Z*a*1.94+Y*.399,{.263,.51,.26},Brass);
    }
    if(bells){
        rod({-5,9.06,0},{5,9.06,0},.167,Bark);
        for(int j=-2;j<=2;j++){
            float r=j==0?1.31f:abs(j)==1?.684f:.431f;
            V top=Y*9.06+X*1.68*j;
            Scope hanging({},spin(top,1.421+j*.138,Z,WindChime));
            V p=top-Y*(1.07f+.3f*abs(j));
            rod(top,p,.056,Brass);
            patch(28,11,[&](float u,float v){
                float b=.065f+.55f*sqrtf(v)+.271*powf(v,6.f);
                return p+(az(u*T)*b-Y*(1.51*v))*r;
            },Brass,.941,1,true);
            for(float d:{.22f,1.24f,1.49f})torus(p-Y*r*d,Y,(.332+d*.296)*r,.063*r,Copper,24,6);
            if(j){rod(p,p-Y*1.67*r,.061,Patina);ball(p-Y*1.67*r,.18*r,Patina);}
        }
    }
}

inline void fountain(V o){
    Scope frame(move(o));
    for(int i=0;i<3;i++){
        V p=Y*(i?i==1?1.83:3.39:0);
        float r=i==0?3.56f:i==1?1.76f:.83f;
        rod(p-Y*.04,p+Y*.31,r,Chalk,24,.974,r+.17);
        rim(p+Y*.39,Y,r,.147,.403,Lapis,24);
        torus(p+Y*.63,Y,r,.104,Porcelain,48,8);
        disc(p+Y*.5,Y,r-.061,.093,Oasis,36);
        if(i!=2){
            rod(p+Y*.52,p+Y*1.56,.67-i*.146,Chalk,12,.847,.39);
            rod(p+Y*1.46,p+Y*(i==0?1.84:1.57),.382,Steps,16,.98,r*.41);
            for(float t:{.69f,1.357f})disc(p+Y*t,Y,.597,.083,Brass,14);
        }
        for(int j=0;j<24;j++){
            V d=az((j+.5f)*T/24);
            V a=p+d*(r+.075)+Y*.431;
            V f=cross(Y,d)*(.094*r);
            ribbon(a-f,a+Y*.13,a+f,a-Y*.131,j%2?Jade:Brass);
            if(i==0||j%2)continue;
            V start=p+d*(r-.055)+Y*.619;
            V end=Y*(i==1?.544:2.38)+d*r*1.61;
            auto flow=[&](float t){
                return cubic(start,start+Y*.34+d*r*.462,end+Y*.98,end,t);
            };
            strand(17,6,flow,[](float t){return .074f+.026f*sinf(t*T);},Falls,.928);
            rim(end+Y*.04,Y,.175,.021,.041,Foam,12);
        }
    }
    rod(Y*3.83,Y*4.84,.27,Brass,11,.83,.11);
    ball(Y*4.788,.19,Light,12);
    for(int i=0;i<11;i++){
        V a=az(i*T/11);
        strand(14,5,[&](float t){
            return Y*(4.801-.82*t+3.51*t*(1-t))+a*t*.627;
        },[](float t){return .046f-.018f*t;},Falls);
    }
    illuminate(Y*2.11,-5.8);
}
inline void palace(){
    auto base=at(11,-24);Scope temple(move(base));
    rod(-Y*5,Y*10.7,10.47,Chalk,24,.95,10.46);
    for(float h:{.13f,.56f,7.92f,8.47f,10.15f,10.74f})
        disc(Y*h,Y,10.82,.31,h>10?Lapis:Steps,48);
    for(int i=0;i<24;i++){
        float a=T*(i+.5f)/24;
        Scope bay(turn(Y,a));
        V step=Z*10.43;
        for(float s:signs)vaults::palace::pier(step+X*s*1.25-Y*3.14,10.97,.136);
        box(step+Y*2.31,{1.82,5.41,.082},Indigo);
        for(int n=0;n<11;n++){
            V d=radial(Pi*(n+.5f)/11);
            box(step+Y*4.98+d*1.015,{.251f,.291f,.272f},n%2?Lapis:Jade,.9,cross(d,Z),d,Z);
            triFace(step+Y*4.98,step+Y*4.98+radial(n*Pi/11)*.924,step+Y*4.98+radial((n+1)*Pi/11)*.924,Indigo);
        }
        for(int j=-2;j<=2;j++)rod(step+X*j*.334+Z*.078-Y*.31,step+X*j*.334+Z*.078+Y*4.96,.025,Brass,5);
        vaults::palace::star(step+Y*6.98+Z*.124,X,Y,.58,Lapis);
        if(i%3==0)lantern(step+Z*.175+Y*3.76,1.92);
    }
    // Double-curved ribs and almost two thousand inlaid diamond tiles.
    auto tile=[&](float t,float k){
        float v=t*1.536f;
        float r=9.78f*cosf(v)*(1+.091f*sinf(v*2));
        return az(k*T)*r+Y*(10.97f+11.8f*sinf(v));
    };
    patch(88,29,tile,TealSilk,.957,1,true);
    auto cap=[&](int u,int v){
        return tile(v/29.f,u/128.f)+az(u*T/128)*.055+Y*v*.00247;
    };
    for(int j=1;j<29;j++){
        for(int i=j%2;i<128;i+=2){
            bool band=j==3||j==13||j==23;
            int m=band?Brass:(i+j)%12==0||(i-j)%12==0?Tile:(j+i)%8==0?Lapis:Lazuli;
            ribbon(cap(i-1,j),cap(i,j+1),cap(i+1,j),cap(i,j-1),m,rnd(.79,1.142));
        }
    }
    for(int k=0;k<16;k++)strand(28,5,[&](float t){return tile(t,k/16.f)+az(k*T/16)*.096;},
        [](float t){return .077f-.046f*t;},Brass);
    disc(Y*22.78,Y,.74,.63,Brass,17);rod(Y*22.65,Y*26.17,.22,Brass,12,1,.042);
    for(float y:{23.47f,24.46f,25.31f})ball(Y*y,.41-(y-23.47f)*.112f,WildGold);
}
inline void blossoms(V p,float length,float yaw){
    V h=az(yaw);
    for(int i=0;i<9;i++){
        V a=p+cross(Y,h)*rnd(-1.15,1.15)+h*rnd(.07,.69);
        float drop=rnd(.21,1)*length;
        auto pos=[&](float t){return a-Y*t*drop+h*(.28f*sinf(t*6.3f+i));};
        strand(14,4,pos,[](float t){return .068f-t*.061f;},ShadeLeaf);
        for(int k=0;k<14;k++){
            V b=pos(k/14.f);
            V s=az(i*2+k*1.2);
            blade(b,b+s*.468-Y*.297,cross(Y,s)*.167,.134,k%4?Sprig:Plume);
            if(k%3)orb(b+h*.153,{.215,.153,.197},(i+k)%3?Rose:Poppy,5,rnd(.814,1.24));
        }
    }
}

inline void sails(V p,float width,float depth,int cloth,float yaw=0){
    Scope pose(move(p)*turn(Y,yaw));
    auto textile=[&](float u,float v){
        float sag=1.87f*sinf(Pi*u);
        return X*((u-.5f)*width)+Z*(v*depth)+Y*(-sag+.157*sinf(v*11+3.27*u)-v*.37f);
    };
    patch(28,15,textile,cloth,1,-1);
    for(float t:{.047f,.092f,.904f,.961f}){
        strand(28,5,[&](float u){return textile(u,t)-Y*.027;},
            [](float){return .052f;},t<.08||t>.94?Brass:Indigo);
    }
    for(int n=0;n<34;n++){
        float t=(n+.5f)/34;
        V a=textile(t,1);
        V across=X*(width/68);
        V center=a-Y*.349;
        triFace(a-across,a+across,center,n%2?Flax:cloth);
        if(n%4==1)rod(center,center-Y*.29,.021,Brass,4,.971,.047);
        if(n%7==0)lantern(center-Y*.53,.69);
        V f=textile(t,.704)-Y*.061;
        ribbon(f-across,f-Z*.234,f+across,f+Z*.234,n%2?Brass:Chalk);
    }
}
inline void house(float x,float z,float w,float d,int floors,int color=Steps,bool workshop=false){
    auto p=at(x,z);
    float h=4.186f*floors;
    Scope block(move(p));
    float base=workshop?dye::h:-4.62f;
    box(Y*((h+base)*.5f),{w,h-base,d},color,rnd(.81,1.015));
    for(int k=workshop?1:0;k<floors;k++){
        float y=(k+1)*4.186f;
        box(Y*(y-.17),{w+.408f,.239,d+.408f},k%2?Steps:Chalk);
        box(Y*(y-.44),{w+.276f,.113,d+.276f},k%2?Lapis:Brick);
        for(int j=0;j<4;j++){
            float yaw=j*Pi*.5f;
            Scope wall(turn(Y,yaw));
            float span=(j%2?d:w),depth=(j%2?w:d);
            int count=std::max(1,int(floorf(span/3.57)));
            for(int i=0;i<count;i++){
                float t=span*((i+.5f)/count-.5f);
                V o=Y*(y-2.487)+Z*(depth*.5+.059)+X*t;
                scatter(LatticeWindow,o,yaw,1,1,rnd(.793,1.158));
                if(!k&&i==0)lantern(o+X*1.47+Y*.31+Z*.219,1.21);
                if(k>0&&i%3==0&&j<2&&floors>2){
                    box(o-Y*.86+Z*.373,{2.71,.22,1.26},Bark);
                    for(float s:signs)beam(o-Y*1.61+X*s*.933,o-Y*.998+Z*.764+X*s*.933,.146,Bark);
                    box(o+Z*.971,{2.446,.109,.143},Timber);
                    for(int u=-4;u<=4;u++)rod(o+X*u*.284+Z*.977,o+X*u*.284+Z*.977-Y*.83,.038,Timber,5);
                    if(j==0&&k==1&&i==0)blossoms(o+Z*.89,1.64,0);
                }
            }
        }
    }
    for(int j=0;j<4;j++){
        float a=j*Pi*.5f;
        float span=(j%2?d:w),depth=(j%2?w:d);
        int count=int(span/1.14);
        for(int i=0;i<count;i++){
            V o=az(a)*(depth*.5-.24)+cross(Y,az(a))*span*((i+.5f)/count-.5f)+Y*(h+.31);
            box(o,{.578,.78,.553},Chalk,.918);
        }
    }
}

inline void city(){
    palace();fountain(at(3,21));
    gateway(at(0,8.22),0,false);gateway(at(-27,-28),-Pi*.5,true);
    for(float side:signs){
        blossoms(at(side*6.234,11.06,13.74),5.31,0);
        blossoms(at(side*7.71,11.06,14.13),6.71,0);
    }
    // Four freestanding market blocks and the narrow alleys between them.
    house(-14.8,38.31,10.6,12,3,Clay);
    house(12.9,38.5,10.52,12.13,2,Chalk);
    house(-13.1,21.96,9.98,6.27,2,Chalk);
    house(15.8,20,8.62,7.87,3);
    house(-15.43,7.67,12.6,8.779,3,Steps,true);dye::build();
    house(15,6.44,11.74,6.21,2,Clay);
    house(-18.62,-17.26,7.43,6.21,2);
    house(-35.21,-13.41,8.206,12.12,2,Chalk);
    house(-39.13,6.34,9.36,11.12,3,Clay);
    house(-37.47,30.43,9.72,19.71,2);
    house(-34.74,-40.719,16.93,9.26,2,Clay);
    house(9.18,-48.92,13,4.78,2,Chalk);
    house(37.02,-38.17,11.92,13.87,3);
    house(39.342,-8.94,7.16,10.82,3,Chalk);
    house(40.359,11.819,12.05,13.81,2,Clay);
    house(32.484,35.04,12.35,9.25,2,Chalk);
    house(-5.674,-33,9.458,7.19,1,Chalk);
    for(float s:signs){
        meridian::minaret(at(11+s*12.81,-31.21,-2),23.71,1.95);
        meridian::minaret(at(s*53.23,-32.14,-2),25.72,2.41);
    }
    sails(at(.27,33,8.795),18.98,3.03,Damask,.27);
    sails(at(-.72,40,9.583),18.63,3.827,TealSilk,-.17);
    sails(at(-25,22,7.76),17.213,3.343,Lacquer,-.17);
    sails(at(28,17,7.32),17.811,3.654,Lapis,.59);
    sails(at(-34,-28,13.81),19.71,3.36,Lazuli,Pi*.5);
    for(int i=0;i<4;i++){
        V o=i==0?at(-7.91,41):i==1?at(6.16,36):i==2?at(6.14,42):at(-7.91,35);
        meridian::shop(o,i==0||i==3?Pi*.5:-Pi*.5,i%2?Lacquer:TealSilk);
        float s=i==0||i==3?1.f:-1.f;
        meridian::carpet(o+X*s*2.77+Y*.038,Pi*.5,3.462,2.917,i%2?Lapis:Rug);
    }
    meridian::shop(at(15.24,25.88),0,Damask);meridian::shop(at(-13,26.75),0,Lapis);
    meridian::shop(at(23.189,6),Pi*.5,TealSilk);meridian::shop(at(-23.25,1),-Pi*.5,Calico);
    meridian::shop(at(4,-40.13),Pi,Damask);meridian::shop(at(-31,-33.66),0,TealSilk);
    for(V p:{at(-6.188,18.9),at(9.41,18.313),at(-36.73,19.52),at(34.672,20.311),at(44,26.94),
             at(23.08,-2.24),at(-55.24,-18.35),at(24.24,-39.02),at(-33.911,45.71),at(22.44,50.81),
             at(-19.19,46.31),at(-43.47,-31.87),at(-35.64,-23.11),at(47.28,-42.41)}){
        float r=rnd(1.11,1.67);
        disc(p-Y*.633,Y,r,1.98,Steps,12);disc(p+Y*.386,Y,r+.091,.173,Lapis,12);
        disc(p+Y*.488,Y,r-.11,.124,Mud,12);meridian::palm(p+Y*.392,rnd(8.6,12.7));
        for(int j=0;j<17;j++)scatter(Bracken,p+az(j*2.4)*.76+Y*.407,j,.775,.796);
    }
    // Chimneys, clustered clay jars, and signs project into the side lanes.
    for(V p:{at(-6.8,38.09),at(5.838,39.02),at(9.81,24.085),at(-9.183,16.992),at(22.71,28.609),
             at(-23.5,7.52),at(-20.042,-44.61),at(40.539,28.784),at(-40.559,40.836),at(42.51,-15.703)}){
        for(int i=0;i<8;i++){
            V a=at(p+az(i*2.413)*(.527+.177*i));
            float r=rnd(.591,1.073);
            if(nearest(a)<1.39)continue;
            scatter(ClayPot,a,i,r,r*rnd(.934,1.631));solid(a,r*.442);
        }
    }
    for(float s:signs){
        box({s*59.31f,5,0},{3.647,26,118},Steps,.793);
        box({0,5,s*59.31f},{118,26,3.647},Chalk,.867);
        for(int k=-4;k<=4;k++){
            meridian::minaret({s*60.78f,1.48,k*13.44f},rnd(17.1,24.89),2.69,k%2);
            meridian::minaret({k*13.44f,2.81,s*60.78f},rnd(15.1,23.14),2.23,k%3);
        }
    }
    bakeObstacles();
}
inline void backdrop(){
    Scope far({},126);
    for(int k=0;k<67;k++){
        V a=az(T*k/67.f);
        V p=a*rnd(79,114);
        float h=rnd(11,39);
        box(p+Y*(h*.5),{rnd(9,23),h,rnd(11,19)},k%2?Steps:Brick,.863);
        if(k%4==0)meridian::minaret(p+Y*(h-.119),rnd(5,17),rnd(2.14,4.76));
        if(k%9==0)orb(p+Y*h,{6.21,7.911,6.21},k%2?Jade:Brass);
    }
}
inline void build(){layout();markGrain();city();finishFloor();skin();backdrop();}
}

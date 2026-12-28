#pragma once
#include "wilds.hpp"
#include "teahouse.hpp"

namespace wilds::marsh {
inline float rise(float x,float z){
    float channel=1.83f*sinf(z*.117f)+1.42f*cosf(z*.15f);
    float shore=abs(x-channel);
    float floor=1.18f+1.26f*noise2(x*.076f,z*.067f)+.62f*cosf(.11f*z+.074f*x);
    float hill=ease(14,59,abs(x))*(2.31f+4.27f*noise2(z*.049f,x*.062f));
    float h=-.64f+(1.27f+floor+hill)*ease(3.76f,13.48f,shore);
    h+=.073f*(noise2(x*.38f,z*.31f)-.5f);
    for(float ford:{30.f,5.f,-21.f,-44.f}){
        float w=abs(z-ford);
        h=std::max(h,.32f*(1-ease(1,2.35f,w))-.74f*ease(1.74f,3.64f,w));
    }
    if(z> -2&&z<32)h=std::max(h,.326f-.47f*ease(1.36f,2.671f,abs(x+1.5f)));
    const float edge=std::max(abs(x),abs(z));
    h+=ease(50,68,edge)*(4.26f+10.67f*noise2(x*.11,z*.152));
    return h;
}
inline void layout(){
    land(Moss,Mud,.13f,rise,[](float x,float z,float h){
        return std::max(abs(x),abs(z))<58.3f&&h>.145f;
    });
    rock=Grove;water=Pool;tea::layout();
    stop(-8,48,"花溪渡");
    viewfinder(-14,30,"莲叶汀","水边凉亭",at(16,23,3.2),6.3,
               "檐下系着半只干葫芦。风来了，它就轻轻碰一下竹竿。");
    stop(-31,34,"蝉声径");stop(-47,15,"山茶坡");stop(-36,-4,"流萤林");stop(-47,-27,"蜜色菌圃");
    viewfinder(-23,-40,"碎石径","藤缠旧门",at(-36,-40,5.1),5.07,
               "一扇门在这里等了很久，终于有一根藤从这头长到了那头。");
    stop(-13,-21,"水草湾");stop(13,-44,"翠蝉滩");stop(39,-37,"蕨海");stop(44,-12,"树蛙坡");
    stop(29,5,"小石坪");stop(34,35,"风穿竹");stop(12,30,"荷风亭");
    viewfinder(-1.5,21,"浅溪心","老树的拱门",V{1,8.2,4.2},9.8,
               "我从根下经过，抬头时看见一只蜗牛，也往同一个方向赶路。");
    stop(-1.5,5,"树根洞");stop(-19,6,"蝶翅台");
    stop(15,-21,"东汊");stop(-1.5,30,"圆石浅滩");
    path(0,1,{{-12,0,40}});path(0,2,{{-21,0,44}});path(0,12,{{-6,0,55},{8,0,55},{18,0,45}});
    path(1,2);path(1,18);path(18,13);path(1,16,{{-19,0,19}});
    path(2,3,{{-33,0,21}});path(2,16);
    path(3,4);path(3,16,{{-37,0,11}});path(4,16);
    path(4,5);path(4,7,{{-25,0,-13}});path(5,6,{{-36,0,-31}});
    path(6,7);path(6,8,{{-13,0,-44}});path(7,16,{{-19,0,-6}});
    path(7,17);path(17,8);path(17,10,{{31,0,-14}});
    path(8,9,{{29,0,-48}});path(9,10,{{48,0,-24}});path(9,11,{{26,0,-22}});
    path(10,11);path(10,12,{{51,0,9},{43,0,27}});
    path(11,12,{{33,0,19}});path(11,13,{{19,0,8},{20,0,16},{23,0,26}});
    path(12,13);path(18,14);path(14,15);path(15,16,{{-12,0,5}});
    tea::linkUp();
}
inline void awning(V p,float yaw){
    Scope home(move(p)*turn(Y,yaw));
    for(int i=0;i<8;i++){
        V d=az(T*i/8),e=az(T*(i+1)/8);
        V a=d*3.65,b=e*3.65;
        rod(a-Y*3,a+Y*3.68,.16,Bark,9,.76,.115);
        for(float v:{.05f,.33f,2.98f,3.27f})disc(a+Y*v,Y,.209,.162,Brass,9);
        rod(a+Y*3.41,b+Y*3.41,.14,Timber,7);
        if(i%2==1){
            for(float h:{.43f,.78f})rod(a+Y*h,b+Y*h,.074,Timber,7);
            for(int k=1;k<6;k++){
                V t=mixLinear(a,b,k/6.f);
                rod(t,t+Y*.93,.04,Bark,6);
            }
        }
        if(i%2==0)lantern((a+b)*.5+Y*2.81,1.48);
        V tip=Y*7.56;
        for(int j=0;j<19;j++){
            float t=j/19.f;
            V start=mixLinear(a,b,t)*rnd(1.29,1.41)+Y*rnd(3.19,3.47);
            V mid=start*.663+Y*.46+tip*.284;
            int m=j%7?Flax:Weave;
            float tone=rnd(.52,.93);
            rod(start,mid,.194,m,5,tone,.163);
            rod(mid,tip,.175,m,5,tone,.065);
            rod(start,start-Y*rnd(.11,.47),.034,Weave,4,.77,.009);
        }
        rod(d*5.19+Y*3.76,d*3.4+Y*3.98,.143,Trunk,8);
        rod(d*3.4+Y*3.98,Y*7.96,.13,Timber,7);
        box(a*.584+Y*.567,{1.364,.137,.58},Timber,.93,cross(Y,d),Y,d);
        for(float sign:signs)rod(a*.584+Y*.57+cross(Y,d)*(.41*sign),a*.584-Y*1.4+cross(Y,d)*(.41*sign),.064,Bark,7);
    }
    for(int i=0;i<6;i++)disc(Y*(7.36+i*.103),Y,.677f-.093f*i,.129,i%2?Copper:Brass,19);
    rod(Y*7.69,Y*8.85,.136,Brass,9,.83,.025);
    ball(Y*8.28,.193,Light);
}
inline void shelf(V p,float yaw,float r){
    Scope pose(move(p)*turn(Y,yaw));
    // A thin luminous rim and radial gills on the underside.
    patch(17,9,[&](float u,float v){
        float theta=(u-.5f)*3.84f;
        V d=az(theta);float rim=.96f+.06f*sinf(7*theta);
        return (d*(v*rim)+Y*(.27f*sqrtf(1-v)+.041f*sinf(11*theta)*v))*r;
    },Marigold,.91,1,true);
    for(int j=0;j<30;j++){
        float a=3.84f*(j/30.f-.5f),b=a+3.84f/30.f;
        auto edge=[&](float t){return (az(t)*(.96f+.06f*sinf(7*t))+Y*(.041f*sinf(11*t)))*r;};
        V c=edge(a),d=edge(b),root=-Y*(.164*r);
        triFace(root,c-Y*.087*r,d-Y*.087*r,Gill,1);
        rod(c,d,r*.051,Light,6,.81);
        rod(root,c-Y*(r*.124),.019f*r,j%4?WildGold:Wick,3,1,.018);
    }
    illuminate(Z*r*.58-Y*.33,3.21*r);
}
inline void limb(V a,V b,V c,V d,float weight){
    auto atT=[&](float u){float v=1-u;return a*(v*v*v)+b*(3*v*v*u)+c*(3*v*u*u)+d*(u*u*u);};
    auto thickness=[&](float t){return weight*(.62f+.47f*t+.093f*sinf(6.12*t));};
    auto skinAt=[&](float u,float v){
        V l=norm(atT(std::min(1.f,u+.01f))-atT(std::max(0.f,u-.01f)));
        V x=norm(cross(l,Z)),y=cross(x,l);
        float t=T*v+u*1.21f;
        float wr=1+.103f*sinf(t*8+4*u)+.063f*noise2(t*3,29*u);
        return atT(u)+(x*cosf(t)+y*sinf(t))*thickness(u)*wr;
    };
    patch(43,51,skinAt,Trunk,.93,1,true);
    for(int k=0;k<9;k++){
        float phase=k/9.f;
        strand(26,5,[&](float u){return skinAt(u,phase+.031f*sinf(u*6+phase*14));},
            [&](float t){return weight*(.081f+.033f*cosf(12*t));},k%3?Grove:Bark);
    }
    for(int k=1;k<=22;k++){
        float t=k/24.f;
        V p=atT(t)+Y*thickness(t)*.83;
        scatter(Thicket,p,k*2.4,rnd(.67,1.73),rnd(.32,.92),rnd(.57,1.19));
        if(k%2==0&&atT(t).y>8){
            V h=atT(t)+Z*thickness(t)*1.04;
            forest::hanging(h,rnd(1.83,4.78));scatter(HangingLeaf,h,k*2.29,rnd(.55,1.38),rnd(.7,1.28));
        }
    }
}
inline void grandfather(){
    V trunk=at(11,-4,-1.47);
    forest::treeBase(trunk,5.27,38,false,true);
    limb(at(-12,12,-1.2),{-9,13,8},{3,10,8},{11,16,-4},2.2);
    limb(at(-12,11,-1.46),{-10,15,12},{9,11,6},{10,25,-4},1.06);
    limb(at(26,14,-.9),{22,12,9},{19,11,3},{12,13,-4},2.42f);
    limb(at(5,-14,-1.16),{0,6,-10},{7,9,-12},{11,13,-3},1.93f);
    for(int k=0;k<19;k++){
        float h=3.3f+.907f*k;
        float a=.67f*sinf(k*.38f)+.33f;
        shelf(trunk+az(a)*(5.23-.056*k)+Y*h,a,rnd(1.04,2.56));
    }
    for(int k=0;k<6;k++){
        V p=V{-10.3f+k*.94f,5.81f+1.226f*k,12.81f};
        shelf(p,k*.39f,rnd(.77,1.69));
    }
    for(int i=0;i<21;i++){
        float x=rnd(-.81,11.84),z=rnd(-9.1,6.18);
        int m=i%3?Grove:FernTip;
        V base=trunk+Y*rnd(14,28);
        V far={x-14.f,rnd(18,29),z+10.31f};
        cord(base,base-Y*4,far-X*1.1,far,1.24,m,16,8,.72,.26);
        scatter(Thicket,far,i+3.27,4.4,4.6,.85);
    }
}

inline void ruins(){
    Scope gate(move(at(-36,-40,-.13))*turn(Y,Pi*.5));
    for(float side:signs){
        V post=X*side*3.87;
        for(int k=-3;k<11;k++){
            float h=k*.51f;
            box(post+Y*h,{k%4?1.79f:2.11f,.48,2.33},Grove,rnd(.83,1.13));
            if(k%3==0)box(post+Y*(h+.225),{1.91,.113,2.51},Brass,.71);
        }
        box(post+Y*5.53,{2.44,.694,2.67},Moss);
        lantern(post+Z*1.39+Y*3.54,1.66,Glow);
    }
    for(int k=0;k<21;k++){
        float a=(k+.5f)*Pi/21;
        V d={cosf(a),sinf(a),0};
        V p=Y*5.74+d*3.82;
        box(p,{.55f,1.48f,1.91f},k%3?Trunk:Grove,.91,cross(d,Z),d,Z);
        if(k%2==0)box(p+Z*.966,{.21,.421,.04},Glow,1,cross(d,Z),d,Z);
        scatter(Thicket,p+Y*.73,a,.98,.68);
        if(k%3==0)scatter(HangingLeaf,p+Z*.94,k,.59,.47);
    }
    cord({-3.2f,-1,1.4f},{-6.8f,4,1.6f},{-1.7f,14,1.8f},{4.38f,7.23f,.66f},.387,Trunk,23,6,1,.18);
}
inline void scenery(){
    awning(at(16,23),-.29);grandfather();ruins();tea::build();
    for(int i=0;i<16;i++){
        float t=i*2.39f;
        V p=at(-41+8.2f*sinf(t),-19+6.1f*cosf(t));
        if(clearAt(p,1.5))forest::toadstool(p,rnd(1.61,4.57));
    }
    for(auto p:{at(-26,15),at(23,34),at(-24,-7),at(34,-19),at(-25,43),at(-54,9),at(49,31),at(33,-48)}){
        if(!clearAt(p,2.21))continue;
        forest::giant(p-Y*1.7,2.171,rnd(17,27));solid(p,2.54);
        for(int j=0;j<7;j++){
            float a=1.21f+sinf(j*.76f);
            shelf(p+az(a)*1.82+Y*(3.f+j*1.18),a,rnd(1.18,2.22));
        }
    }
    for(int i=0;i<210;i++){
        float x=rnd(-67,67),z=rnd(-67,67);
        V p=at(x,z);float r=rnd(1.06,3.82);
        if((abs(x)<23&&abs(z)<52)||(x< -20&&z< -33&&z> -47))continue;
        if(shelter.contains(p,r+1.72f)||!clearAt(p,r+.63)||nearest(p)<r+.23)continue;
        Scope edge({},std::max(abs(x),abs(z))>59?126:0);
        forest::treeBase(p-Y*2,r,rnd(18,32),true,true);solid(p,r*1.007);
        if(i%9==0)for(int j=0;j<4;j++)shelf(p+Y*(2.65+j*1.21)-X*r,-1.33,rnd(.6,1.47));
    }
    for(int i=0;i<168;i++){
        V p=at(rnd(-56,56),rnd(-55,55));float r=rnd(.617,2.094);
        if(shelter.contains(p,r+.746f)||!clearAt(p,r+.36)||abs(p.x)<8||p.y<.4)continue;
        scatter(ForestRock,p-Y*.073,rnd(0,T),r,r*.838);solid(p,.826*r);
        scatter(Bracken,p+Y*(r*.473),i,r*.53,r*.57,1.17);
    }
    bakeObstacles();
}
inline void details(){
    panel({0,sea,0},X*141,-Z*141,Pool);
    Scope beyond({},126);
    for(int k=0;k<76;k++){
        float a=T*k/76;
        V p=az(a)*rnd(79,94)-Y*5;
        float r=rnd(2.5,4.61);
        forest::treeBase(p,r,rnd(32,57),true);
        crag(p,r*3.5,rnd(9,22),Grove,.43,11,.194,.81);
    }
    {
        Scope back({},0);
        for(int i=0;i<215;i++){
            float x=rnd(-8.6,8.6),z=rnd(-49,49);
            if(height(x,z)>sea-.06)continue;
            V p={x,sea+.037f,z};float r=rnd(.49,1.33);
            scatter(LilyPad,p,rnd(0,T),r,r,rnd(.77,1.18));
            if(i%3==1)scatter(WaterLily,p+Y*.083,i*.7,r*.894,r);
            if(i%23==0)scatter(TreeFrog,p+Y*.053,i*.92,r,r);
        }
        for(int j=0;j<15;j++){
            float z=6.92f+j*1.481;
            float x=-1.54f+.29f*sinf(j*1.86f);
            V p=at(x,z,-.216);
            orb(p,{1.16,.292,.683},Grove,11,rnd(.78,1.11));
            orb(p+Y*.056,{1.073,.24,.614},Moss,10,rnd(.73,1.01));
        }
        for(int i=0;i<2600;i++){
            float x=rnd(-58,58),z=rnd(-58,58);V p=at(x,z);
            if(shelter.contains(p,.729f)||p.y<.18||beaten(x,z)>.31f)continue;
            float r=rnd(.39,1.28);
            scatter(i%7==0?Bracken:i%8==1?BellFlower:Reed,p,i*1.05,r,r,rnd(.79,1.18));
        }
        for(int j=0;j<260;j++){
            float x=rnd(-9,8.5),z=rnd(-48,48);V p=at(x,z);
            if(p.y<.17||p.y>1.89||beaten(x,z)>.51f)continue;
            float r=rnd(.43,.97);
            scatter(j%3?Reed:Bracken,p,j,r,r,rnd(.89,1.26));
        }
    }
}
inline void build(){layout();markGrain();scenery();finishFloor();skin();details();}
}

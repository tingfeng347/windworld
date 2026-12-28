#pragma once
#include "souk.hpp"

namespace meridian {
void layout(){
    ground=Sand;rock=Clay;road=Steps;water=Oasis;sea=-1.35;
    site({-3,6,64},7.4,"南部驿门");                                                       // 0
    site({-25,4,43},9,"靛蓝集市","翻开染匠的布样","最深的蓝只用在篷顶。白天挡沙，入夜后给旅人留一片星空。");
    site({-48,6,24},8,"琉璃窑","拾起一枚釉片","碎片上画着两道拱桥，一道在水下，一道在天上。");
    site({-30,3,12},6,"石榴巷口");                                                     // 3
    site({-54,11,-4},8,"西城台阶");                                                   // 4
    site({-26,13,-16},7,"高渠渠首","拉开旧水闸","石槽边留下半寸深的水痕。渠水曾经流过半座城。");
    site({-3,4,19},8,"三拱桥");                                                       // 6
    site({-4,6,-10},9,"午影广场","沿日晷描出一道线","铜针投下两重影子，一道来自月亮，一道来自水中的月亮。");
    site({21,1,41},8,"椰枣绿洲","浇一瓢水","细沙从树根下退去，露出一块蓝瓷砖。");
    site({31,4,15},8,"旧水车","推一下木轮","木轮带起一排陶罐，其中一只长着青苔。");
    site({55,7,32},9,"香料货栈","闻一闻木箱里的种子","种子闻起来像橙皮和雨。箱盖内侧印着一朵云。");
    site({58,12,2},8,"南风长廊");                                                     // 11
    site({30,14,-13},7,"东渠闸口");                                                   // 12
    site({13,6,-32},7,"刻石林");                                                      // 13
    site({-9,11,-37},7.2,"千柱殿","点亮柱间的油灯","柱顶的鸟群被刻成许多不同的姿势。绕着看一圈，鸟就飞了起来。");
    site({-41,8,-38},7,"地下泉眼","掬一捧清水","水凉得像雪，细沙里的白贝壳比指甲还小。");
    site({-67,13,-30},8,"陶片坡");                                                    // 16
    site({-34,17,-64},8,"天井");                                                     // 17
    site({0,18,-67},10,"日轮门","转动黄铜日轮","圆孔里正好盛得下一整轮月。那条细线，是对面山上的旧路。");
    site({37,19,-58},9,"月井","转下井口的绳盘","绳子收尽了，木桶里只有一片湿漉漉的月光。");
    site({65,19,-35},7,"砂岩回廊");                                                   // 20
    site({13,3,3},5,"花砖渡口");                                                     // 21
    site({-62,3,55},7,"驼铃歇脚处");                                                // 22
    site({62,8,-63},7.86,"月影水殿");
    link(0,1,3.47,Trail,{{-16,0,57}});link(0,6,2.91,Arcade,{{-6,0,40}});
    link(0,8,3.25,Trail,{{12,0,52}});
    link(1,2,3.11,Trail,{{-42,0,40}});link(1,3,3.23,Trail);
    link(1,6,2.46,Arcade,{{-15,0,30}});link(1,22,2.88,Trail);
    link(2,22,2.52,Trail,{{-66,0,39}});
    link(2,3,2.49,Trail);link(2,4,3.15,Stair);
    link(3,6,2.53,Canal);link(3,5,2.73,Stair,{{-37,0,-2}});
    link(3,7,2.35,Trail,{{-18,0,5}});
    link(4,5,2.49,Arcade);link(4,16,3.01,Trail);
    link(4,15,2.46,Tunnel,{{-49,0,-25}});
    link(5,12,2.68,Canal,{{0,0,-15}});
    link(5,15,2.26,Stair);link(5,14,2.22,Stair,{{-13,0,-24}});
    link(6,7,3.3,Arcade);link(6,9,2.54,Arcade,{{13,0,19}});
    link(6,21,2.28,Trail);link(7,21,2.36,Trail);
    link(7,14,2.96,Stair);link(7,13,2.73,Trail);
    link(8,9,3.23,Trail,{{31,0,30}});link(8,10,2.7,Trail,{{38,0,45}});
    link(9,10,2.64,Trail);link(9,12,2.43,Stair,{{38,0,2}});
    link(9,21,2.42,Trail);
    link(10,11,2.96,Stair);link(11,12,2.6,Arcade);
    link(11,20,3.04,Trail,{{72,0,-16}});
    link(12,19,2.55,Trail,{{48,0,-29}});link(12,13,2.27,Stair);
    link(13,18,3,Stair,{{18,0,-46}});
    link(13,19,2.26,Stair,{{30,0,-38}});
    link(14,15,2.79,Tunnel);link(14,17,2.41,Stair);
    link(14,18,3.61,Stair);
    link(15,16,2.58,Tunnel);link(15,17,2.59,Trail,{{-46,0,-53}});
    link(17,18,2.5,Arcade);link(18,19,2.6,Arcade);
    link(19,20,2.29,Trail);
    link(19,23,2.11,Stair,{{45,0,-70},{50,0,-73},{55,0,-71}});
    link(23,20,2.26,Tunnel,{{71,0,-56},{73,0,-51},{71,0,-45}});
}
void palm(V p,float h){
    V d=az(rnd(0,T)),top=p+Y*h+d*.123*h;
    auto stem=[&](float t){return mixLinear(p,top,t)+d*(.058f*h*sinf(t*Pi));};
    strand(19,11,stem,[&](float t){return h*(.047f-t*.023f);},Bark,.84);
    for(int k=0;k<21;k++){
        V a=stem(k/21.f),b=stem((k+.47f)/21);
        rod(a,b,h*(.048-.0011*k),Timber,9,.57,h*(.052-.0012*k));
    }
    for(int j=0;j<15;j++){
        float s=rnd(.67,1.02)*h*.124;
        scatter(PalmLeaf,top+Y*(j*.049f),j*2.4f,s,s*rnd(.61,1.34),rnd(.71,1.07));
        if(j%3==0)orb(top+az(j*2.4f)*.347-Y*.25,{.214,.328,.224},Copper,8);
    }
}
void minaret(V p,float h,float r,bool dome=true){
    rod(p-Y*2,p+Y*h,r,Clay,12,1,r*.89);
    for(int i=0;i<10;i++){
        V a=p+az(i*T/10)*r*.96;
        rod(a+Y*h*.26,a+Y*h*.81,r*.129,Brick,6);
        rod(a+Y*h*.67,a+Y*h*.78,r*.132,Light,6);
        box(a+Y*h,{.24f*r,1.18,.25f*r},Sand);
    }
    for(float t:{.08f,.60f,.91f})disc(p+Y*t*h,Y,r*1.06,.43,Sand,16);
    if(joint!=126){
        for(int k=0;k<48;k++){
            V d=az(k*T/48),a=p+d*r*1.034+Y*h*.542;
            V across=cross(Y,d)*r*.063;
            ribbon(a-across,a+Y*.489,a+across,a-Y*.489,k%2?Lapis:Brass);
        }
        for(float t:{.49f,.566f,.83f,.869f})torus(p+Y*t*h,Y,r*.957,.096,Lapis,32,4);
        for(int k=0;k<10;k++){
            V d=az(k*T/10),a=p+d*r*1.09+Y*h*.725;
            beam(a-Y*.076*h,a+Y*.076*h,.105,Brick);
            beam(a-cross(d,Y)*.149*r,a+cross(d,Y)*.149*r,.074,Brick);
        }
    }
    if(dome){
        orb(p+Y*h,{r*.87f,r*1.17f,r*.87f},Brass,16);
        rod(p+Y*h,p+Y*(h+2.1*r),.12,Brass);
        ball(p+Y*(h+1.97*r),.22,Light,6);
    }
}
void shop(V p,float angle,int cloth){
    Scope scope(move(p)*turn(Y,angle));
    box({0,.58,-.64},{4.2,1.16,1.51},Timber);
    for(float s:signs){
        for(float e:signs)rod({s*2,0,e*1.3f},{s*2,3.73,e*1.3f},.1,Bark,6);
        lantern({s*1.89f,2.49,1.27},1.1);
    }
    for(int j=0;j<9;j++){
        float x=j*.5f-2.25f;
        int m=j%3==0?Weave:cloth;
        for(int k=0;k<6;k++){
            auto at=[](float z){return V{0,3.17f+.22f*z*z-.29f*z,z};};
            V a=at(.5f*k-1.5f)+X*x,b=at(.5f*k-1)+X*x;
            ribbon(a,a+X*.5,b+X*.5,b,m);
        }
        triFace({x,3.24,1.5},{x+.5f,3.24,1.5},{x+.25f,2.81,1.5},m);
        V shelf={x+.25f,1.202f,-.35};
        disc(shelf,Y,.222,.086,Timber,9);
        for(int k=0;k<8;k++){
            auto tint=(j%4==0?Rose:j%4==1?Copper:j%4==2?Weave:Scarlet);
            ball(shelf+az(k*2.4f)*(.135f-.012f*k)+Y*(.112f+.02f*k),.074,tint,6);
        }
        filament({x,3.06,1.32},{x,3.53,1.31},.021,Weave);
        if(j%3==1)lantern({x,2.84,1.32},.57);
    }
}
void sunGate(V p){
    V hub=p+Y*12;
    for(float r:{9.f,9.5f,13.6f,14.6f}){
        torus(hub,Z,r,.34,Brass,64,6);
        torus(hub-Z*.66,Z,r,.43,Clay,64,6);
    }
    for(float s:signs){
        minaret(p+X*16*s-Y*8,35,3.28);
        box(p+X*s*20+Y*3-Z*3,{10,26,7},Clay);
        minaret(p+X*25*s-Y*12,27,3.52,false);
    }
    Scope wheel({},spin(hub,.074,Z,18));
    for(int i=0;i<44;i++){
        V up=radial(i*T/44),right=cross(Z,up);
        V bead=hub+up*11.47+Z*.11;
        V a=bead-right*.81,b=bead+up*1.76,c=bead+right*.81,d=bead-up*1.68;
        ribbon(a,b,c,d,i%4?Lapis:Cobalt);
        filament(a,b,.082,Brass);filament(b,c,.082,Brass);
        filament(c,d,.082,Brass);filament(d,a,.082,Brass);
        disc(bead+Z*.113,Z,i%4?.236:.427,.286,Brass,12);
        disc(bead+Z*.289,Z,i%4?.153:.34,.152,i%4?Jade:Light,12);
        V tip=hub+up*14.41+Z*.16;
        triFace(tip-right*.46,tip+up*(i%4?.81:1.72),tip+right*.46,Brass);
        rod(hub+up*9.4,hub+up*13.65,i%4?.135:.31,i%4?Copper:Brass,6);
        if(i%4==0)disc(hub+up*13.6+Z*.47,Z,.77,.34,Light,10);
    }
}
void wheel(V p){
    for(float side:signs)beam(p-Z*side-Y*6,p+Z*side,.42,Timber);
    rod(p-Z*2,p+Z*2,.42,Brass);
    Scope motion({},spin(p,-.36,Z,9));
    for(float side:signs)torus(p+Z*side*.67,Z,5.47,.29,Timber,36,5);
    for(int i=0;i<16;i++){
        V v=radial(T*i/16);
        rod(p,p+v*5.67,.138,Timber,6);
        rod(p+v*5.74-Z*.91,p+v*5.74+Z*.91,.44,Clay,8);
    }
}
void scenery(){
    joint=126;
    for(int j=0;j<56;j++){
        V p=az(j*T/56)*rnd(109,145)-Y*6;
        // Maintain a skyline behind the water hall without letting the
        // underside of the red sandstone buttress break through its floor.
        if(distance2D(p,center(23))<46)p+=norm(horizontal(p))*23;
        // Continue the northwestern ridge behind the outer aqueduct.
        if(p.x< -13&&p.z< -20)p+=norm(horizontal(p))*46;
        // A natural notch behind the far aqueduct. Retain the same seeded
        // relief everywhere else, including the rocks beneath the city.
        float gap=std::abs(p.x+86);
        float profile=p.z< -96?mixLinear(.27f,1.f,ease(18,56,gap)):1;
        crag(p,rnd(14,28),abs(p.x)<24?18:rnd(22,56)*profile,j%3?Brick:Dune,rnd(.31,.84),13,.23,.87);
    }
    for(int j=0;j<148;j++){
        V p{rnd(-82,82),sea-.4f,rnd(-77,71)};
        float gap=nearest(p);
        if(gap<4||abs(p.x)<19||(abs(p.x)<24&&p.z>0))continue;
        float r=std::min(5.6f,gap*.57f);
        minaret(p,rnd(6,19),r,j%3==0);
    }
    joint=0;
    sunGate(center(18)-Z*6);
    for(float side:signs){
        for(int i=0;i<9;i++){
            V p{side*9.2f-4,sea,-26.f+6.1f*i};
            if(i>=5&&side>0)continue;
            if(nearest(p,false)<1.4)continue;
            rod(p,p+Y*9,.66,Clay,8);
            disc(p+Y*9,Y,1.14,.58,Brass,8);
        }
    }
    for(int j=0;j<8;j++){
        V p{-22.5f+j*6.65f,sea,-15};
        arch(p,X,3.325,13.75,.45,Clay,Sand,12);
    }
    for(int i=0;i<9;i++){
        V p{-72,sea,42.f-i*9.9f};
        arch(p,Z,4.95,22,.77,Clay,Sand,14);
        box(p+Y*22.51,{2.6,1.42,10},Dune);
    }
    for(int j=0;j<3;j++)arch({-3.4f,sea,-4.f+8.8f*j},Z,4.4,4.53,.36,Clay,Sand);
    for(int k:{0,1,2,3,8,9,10,11,15,17,19,21,22}){
        auto& s=sites[k];
        for(int j=0;j<10;j++){
            V p=s.p+az(T*j/10)*s.radius;
            if(!clearAt(p,.8))continue;
            if(j%3==0){palm(p,rnd(5.7,10.8));block(p,.34);}
            else {
                orb(p,{1.36,.76,1.26},Fern,8);
                for(int l=0;l<9;l++)ball(p+az(2.4f*l)*.91+Y*rnd(.31,.87),.268,Rose,5);
            }
        }
    }
    for(int j=0;j<4;j++){
        box({-33.f-j*4.72f,1.f-.20f*j,51.52f+j*1.53f},{6,6,5.3},Clay);
        box({-18.f-j*3.f,.01f+.32f*j,61.f-j*4.8f},{5.2,6,5.2},Clay);
        shop({-18.f-j*3.f,3.f+.32f*j,61.f-j*4.8f},2.22,j%2?Rose:Silk);
        shop({-33.f-j*4.72f,4.f-.20f*j,51.52f+j*1.53f},3.46,j%2?Silk:Rose);
    }
    shop(center(10)+X*5,-1.5,Silk);
    shop(center(10)+Z*6,Pi,Rose);
    wheel(center(9)+V{-9,2.61,11.3});
    for(int k:{4,11,14,20}){
        V p=center(k);
        for(int i=-2;i<=2;i++){
            if(k==20&&i==1)continue; // The dial occupies the western bay.
            V q=p+Z*i*3;
            if(clearAt(q+X*5.13,.57)&&clearAt(q-X*5.13,.57)){
                arch(q,X,5.13,9,.41,Clay,Brass);
                if(i%2==0){
                    filament(q+Y*8,q+Y*9,.051,Weave);
                    lantern(q+Y*8,1.37);
                }
                for(float s:signs){
                    V p=q+X*5.13*s;
                    for(float y:{.79f,1.14f,3.26f,3.54f}){
                        rim(p+Y*y,Y,.467,.118,.162,y<1?Jade:Brass,12);
                    }
                }
            }
        }
    }
    disc(center(7)+Y*.037,Y,4.43,.15,Tile,18);
    for(int j=0;j<16;j++)beam(center(7)+Y*.12,center(7)+az(j*T/16)*4.26+Y*.12,.14,Brass);
    {
        V p=center(15)+V{0,0,-4.5};
        torus(p+Y*.18,Y,2.33,.21,Clay);
        disc(p+Y*.12,Y,2.27,.11,Oasis);
        arch(p,Z,2.52,6,.21,Timber,Brass);
    }
    for(int j=0;j<14;j++){
        V p=center(13)+az(T*j/14)*6.51;
        if(clearAt(p,.58))crag(p,.86,rnd(3.1,8.8),Brick,.62,6);
    }
    for(int i=0;i<9;i++){
        V p=center(2)+az(T*i/9)*6.23;
        if(clearAt(p,.45))lathe(p,Y,{{.58,0},{.75,.69},{.32,1.18},{.39,1.33}},i%2?Tile:Clay,9);
    }
    for(int lane:{-1,1}){
        V o=center(0)+X*lane*6.59;
        for(int i=0;i<4;i++){
            V p=o+Z*(1.72f*i-1.8f);
            rod(p,p+Y*4.45,.103,Bark,6);
            lantern(p+Y*3.55,1.25);
        }
        for(int j=0;j<10;j++){
            V p=o+Z*(.59f*j-2.25f)+Y*4.41;
            V end=p+X*lane*6+Y*2;
            V mid=mixLinear(p,end,.47)-Y*1.17;
            int color=j%4==0?Rose:Silk;
            ribbon(p,p+Z*.59,mid+Z*.59,mid,color);
            ribbon(mid,mid+Z*.59,end+Z*.59,end,color);
        }
        for(int j=0;j<6;j++){
            V p=o+Z*(.79f*j-1.1f)-X*lane*.46;
            lathe(p,Y,{{.28,0},{.42,.62},{.32,.93},{.19,1.14},{.26,1.25}},j%2?Tile:Clay,10);
        }
    }
    souk();
    for(int i=0;i<3;i++)minaret({62.f+i*5,0,39.f-i*10},15-i,2.54);
}
}

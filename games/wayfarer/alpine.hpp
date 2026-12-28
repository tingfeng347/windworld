#pragma once
#include "ranges.hpp"

namespace alpine {
void layout(){
    ground=Snow;rock=Cliff;road=Track;water=Water;sea=-5;
    site({0,17,67},4.6,"风雪垭口");                                               // 0
    site({-10,15,41},6,"松针岔路");                                            // 1
    site({-30,18,26},10,"炊烟坳","翻看门前的客簿","末页有一行铅笔字，写着山背面那条小路冬天也能走。");
    site({-57,18,17},8,"白桦坡");                                              // 3
    site({-48,20,-8},9,"旧缆车站","拨动缆车的铜铃","空吊厢在峡谷上晃了晃，铃舌上还粘着一根松针。");
    site({-21,17,-21},7,"北风台");                                            // 5
    site({-14,16,12},7,"悬索桥头");                                            // 6
    site({10,19,-11},7,"巡山人的石门");                                         // 7
    site({21,12,42},7,"冰川脚下");                                              // 8
    site({35,8,18},8.2,"蓝冰厅","把灯贴近冰壁","冰下包着一串气泡，从脚边一直通向山腹。");
    site({57,2,-3},8,"镜湖","拂去冰面上的雪","湖面浮出倒悬的圆顶。沿着它的影子就能找到上山的路。");
    site({33,9,-15},7,"冰裂隙");                                               // 11
    site({53,15,-33},8,"鹿角岩","系上一根红线","两根石角间已经系了许多结。山下的木屋小得像几粒火星。");
    site({19,23,-35},7,"回折坡");                                             // 13
    site({-7,27,-43},8,"听风廊","转动风向标","薄铜片在风里轻颤，指向对面一线金光。");
    site({-38,30,-54},9,"雪松灯塔","擦亮塔灯","隔着山谷，缆车站的玻璃也亮了一下。");
    site({4,33,-65},7,"星盘阶");                                              // 16
    site({32,38,-69},12,"极光观星台","校准星盘","穹顶的缝隙刚好框住北极星。雪地上多了一道细长的光。");
    site({60,25,-60},7,"双峰鞍部");                                           // 18
    site({-65,23,-35},7,"藏信洞","拆开冻住的信封","里面只有四枚压平的叶子，最小的那枚还带着绿色。");
    site({30,5,1},5.3,"透明溪谷");                                              // 20
    site({-39,13,58},7,"守林棚");                                             // 21
    site({-84,18,-20},6.21,"沉蓝冰窟");
    site({-73,29,-57},7.33,"风雪邮局");
    link(0,1,2.76,Trail,{{-8,0,56}});
    link(0,8,2.75,Trail,{{11,0,55}});
    link(0,21,2.6,Trail,{{-22,0,71}});
    link(1,2,3,Stair);link(2,21,2.8,Trail,{{-42,0,47}});
    link(2,3,3.15,Trail,{{-48,0,29}});link(3,4,2.55,Ridge,{{-60,0,4}});
    link(2,6,2.28,Timberway,{{-26,0,14}});link(1,6,3.05,Trail,{{-7,0,26}});
    link(6,7,1.93,Span);link(6,4,1.7,Span);
    link(4,5,2.48,Trail,{{-37,0,-21}});link(5,7,2.25,Trail);
    link(5,14,2.52,Stair,{{-9,0,-29}});
    link(5,15,2.58,Trail,{{-33,0,-35}});
    link(4,19,2.56,Tunnel,{{-62,0,-18}});link(19,15,2.48,Trail,{{-54,0,-50}});
    link(15,14,1.87,Span);link(14,16,2.56,Stair,{{-12,0,-58}});
    link(16,17,3,Trail,{{15,0,-75}});link(14,13,2.24,Trail);
    link(7,13,2.9,Stair,{{22,0,-20}});
    link(13,17,2.6,Arcade,{{15,0,-45},{25,0,-54}});
    link(7,11,2.4,Trail,{{19,0,-8}});
    link(8,9,3.2,Trail,{{33,0,37}});
    link(8,20,2.32,Trail,{{18,0,28},{26,0,15}});
    link(9,20,2.3,Trail);link(9,10,2.9,Tunnel,{{54,0,13}});
    link(20,11,2.51,Tunnel);link(10,11,2.61,Ridge);
    link(10,12,2.7,Stair,{{61,0,-14},{60,0,-23}});link(11,12,2.1,Stair);
    link(12,18,2.6,Trail,{{63,0,-45}});link(18,17,2.5,Stair,{{47,0,-69}});
    link(12,13,1.84,Span);
    link(19,22,1.92,Tunnel);
    link(19,23,1.82,Stair);
    link(22,23,1.87,Ridge,{{-91,0,-36},{-87,0,-49}});
    link(23,15,1.72,Timberway,{{-57,0,-72},{-39,0,-69}});
}
void fir(V p,float h){
    bool far=joint==126;
    if(!far)rod(p,p+Y*h*.96,.026*h,Bark,8,.81,.008*h);
    float f=h/8;
    auto kind=far?Spruce:(noise2(p.x,p.z)>.48?FrostFir:BlueFir);
    scatter(kind,p,rnd(0,T),f*rnd(.87,1.14),f,rnd(.8,1.07));
}
void lodge(V p,float a,float scale=1){
    Scope scope(move(p)*turn(Y,a));
    float w=scale*2.58f,d=scale*2.05f,h=scale*3.24f;
    block(O,w*1.12);
    for(float s:signs)illuminate({0,h*.55f,(d+.32f)*s},5.2f*scale);
    box({0,h*.47f,0},{w*2,h*1.02f,d*2},Bark);
    for(float s:signs){
        for(float t:signs){
            box({s*w,h*.5f,t*d},{.19,h,.19},Timber);
            box({s*w*.616f,h*.52f,t*d*1.01f},{w*.43f,h*.34f,.09},Light);
            box({s*w*.616f,h*.52f,t*d*1.04f},{.093,h*.35f,.113},Bark);
            box({s*w*.616f,h*.54f,t*d*1.04f},{w*.47f,.093,.094},Bark);
            box({t*w,h*.52f,s*d*.47f},{.09,h*.34f,w*.39f},Light);
        }
        beam({0,h*1.61f,0},{s*w*1.19f,h*.89f,0},.31,Timber,Z,2*d+.81);
        beam({0,h*1.67f,0},{s*w*1.19f,h*.95f,0},.31,Snow,Z,2*d+.91);
        triFace({-w,h*.97f,d*s},{w,h*.97f,d*s},{0,h*1.61f,d*s},Timber);
        box({0,h*1.18f,d*s},{.79,.76,.1},Light);
    }
    for(int i=0;i<6;i++)box({0,h*i*.15f,d},{2*w,.076,.052},Timber);
    for(float s:signs){
        for(int k=0;k<5;k++){
            float x=s*w*(.32f+k*.158f);
            float y=h*(1.62f-.57f*fabsf(x)/w);
            rod({x,y,d+.37f},{x,y-.14f*(k%3+1),d+.37f},.075,Ice,5,.89,.019);
        }
        beam({0,h*1.61f,d+.23f},{s*1.15f*w,h*.96f,d+.23f},.14,Brass);
    }
    box({0,h*.36f,d*1.04f},{w*.41f,h*.72f,.18},Leather);
    box({0,h*.5f,d*1.08f},{w*.25f,h*.26f,.07},Light);
    box({-w*.58f,h*1.43f,-.51},{.57,h*.64f,.62},Stone);
    box({-w*.58f,h*1.77f,-.51},{.78,.21,.81},Snow);
    for(int i=0;i<12;i++){
        float y=(i+.5f)*h*.078f;
        for(float s:signs){
            V a={s*(w+.008f),y,-d-.17f},b={s*(w+.008f),y,d+.17f};
            rod(a,b,h*.031,Bark,7,.72+.17*(i%2));
            disc(b,Z,h*.032,.03,Timber,8);
        }
    }
    for(float s:signs){
        V window={s*w*.616f,h*.52f,d+.093f};
        for(float t:signs){
            box(window+X*t*w*.246,{.098f,h*.391f,.133f},Timber);
            box(window+Y*t*h*.194,{w*.59f,.11,.16},Timber);
            box({s*w*1.036f,h*.512f,t*d*.47f},{.099f,h*.38f,.093f},Bark);
            box({s*w*1.032f,h*.525f,t*d*.47f},{.119f,.067f,w*.433f},Bark);
        }
        box(window-Y*h*.153,{w*.59f,.062,.181},Snow);
        box({0,h*1.18f,d*s+s*.077f},{.83,.078,.082},Bark);
        box({0,h*1.18f,d*s+s*.077f},{.067,.78,.097},Bark);
    }
    for(float s:signs)for(int j=0;j<18;j++){
        float z=(j/17.f-.5f)*(2*d+.79f);
        V p={s*w*1.17f,h*.945f,z};
        orb(p,{.15,.122,.214},Snow,7);
        float drop=noise2(j,2.48f)*.63+.05;
        rod(p-Y*.08,p-Y*drop,.055,Ice,6,.89,.004);
    }
    for(int i=0;i<3;i++)box({0,.1f-i*.048f,d+.21f+i*.27f},{1.82f+i*.13f,.17,.29},Timber);
    box({0,h*.775f,d+.18f},{1.56,.15,.49},Timber);
    box({0,h*.817f,d+.22f},{1.67,.13,.58},Snow);
    for(float s:signs)box({s*w*.226f,h*.366f,d+.138f},{.13f,h*.741f,.133f},Timber);
    ball({w*.136f,h*.316f,d+.206f},.071,Brass,9);
    lantern({.87,h*.64f,d*1.15f},.85);
}
void tower(V p,float height,int base=Stone){
    block(p,2.07);
    illuminate(p+Y*(height+1),26);
    rod(p,p+Y*height,2.07,base,12,1,1.41);
    disc(p+Y*height,Y,1.89,.44,Brass,12);
    rod(p+Y*height,p+Y*(height+2),1.3,Light,12);
    for(int i=0;i<8;i++)rod(p+Y*height+az(i*T/8)*1.38,p+Y*(height+2)+az(i*T/8)*1.38,.097,Timber,5);
    rod(p+Y*(height+2),p+Y*(height+4.6),1.99,Copper,12,1,.08);
    ball(p+Y*(height+4.7),.22,Light);
}
void planetarium(V p){
    float r=6.58;
    illuminate(p+Z*6.9+Y*3,22);
    rod(p-Y*2,p+Y*5,r,Stone,32,1,r*.91);
    for(int i=0;i<24;i++){
        V a=p+az(i*T/24)*r*.98;
        rod(a,a+Y*5,.24,Metal,8);
        V w=p+az((i+.5)*T/24)*r*.97;
        rod(w+Y,w+Y*4.38,.31,Light,6);
    }
    for(float h:{.28f,.67f,4.37f,4.81f})rim(p+Y*h,Y,r*.99,.49,.158,Brass,48,.83);
    for(int i=0;i<24;i++){
        V d=az(i*T/24),n=cross(Y,d),q=p+d*6.43;
        disc(q+Y*.52,Y,.354,.254,Stone,12);
        disc(q+Y*4.37,Y,.335,.31,Brass,12);
        for(int k=0;k<3;k++)beam(q+Y*(1+k*.73),q+Y*(1+k*.73)+n*1.62,.038,Ash);
    }
    for(float s:signs){
        V q=p+Z*6.75+X*s*1.31;
        rod(q,q+Y*3.32,.196,Stone,12);
        lantern(q+Y*3.43,1.39);
        beam(p+Z*6.72+Y*4.28,q+Y*3.16,.209,Brass);
    }
    box(p+Z*6.48+Y*1.45,{2.29,2.91,.46},Indigo);
    for(float s:signs){
        disc(p+Z*6.735+Y*1.67+X*s*.57,Z,.327,.081,Brass,13);
        disc(p+Z*6.811+Y*1.67+X*s*.57,Z,.181,.076,Jade,13);
    }
    box(p+Z*6.71+Y*1.458,{.052,2.91,.028},Light);
    for(int i=0;i<5;i++)box(p+Z*(6.89f+.279f*i)+Y*(.246f-i*.066f),{3.47f+i*.22f,.171,.345},Stone);
    disc(p+Y*5,Y,r*1.06,.57,Brass);
    for(int i=0;i<48;i++){
        V q=p+Y*5.44+az(i*T/48)*r*1.03;
        disc(q,Y,.082,.721,Metal,6);
        ball(q+Y*.357,.073,i%3?Brass:Light,7);
    }
    torus(p+Y*5.67,Y,r*1.03,.048,Brass,64,6);
    orb(p+Y*5,{r,r*.95f,r},Brass,32);
    for(int i=0;i<12;i++)torus(p+Y*5,az(T*i/24),r,.084,Timber,36,5);
    rod(p+Y*11,p+Y*13.7,.1,Brass);
    ball(p+Y*13.8,.34,Light);
    V a=p+X*10+Y*5.18;
    rod(a-Y*7,a,.24,Brass);
    Scope pivot({},spin(a,.19,Y,17));
    torus(a,norm(Z+X*.25),4.29,.19,Brass);
    torus(a,norm(Y+X*.7),3.69,.12,Light);
    rod(a-V{2,4,0},a+V{2,4,0},.11,Brass);
    ball(a,1.15,Light);
    for(int i=0;i<48;i++){
        V d=az(T*i/48);
        V q=a+d*3.68;
        rod(q,q+d*(i%4?.19:.47),i%4?.027:.064,Brass,5);
        if(i%8==0)ball(q+d*.63,.14,i%16==0?Glow:Light,8);
    }
}
void scenery(){
    ranges::landscape();
    seed=728501;
    joint=0;
    for(int k:{0,1,2,3,4,5,6,7,14,15,21}){
        for(int i=0;i<15;i++){
            V p=center(k)+az(T*i/15)*(sites[k].radius-.36f);
            if(k==3||(k==5&&p.z<center(k).z-3.83))continue;
            if(clearAt(p,1.18)&&k!=0&&k!=1&&k!=6){
                fir(p,rnd(3.8,9.4));block(p,.34);
            }
        }
    }
    for(int k:{9,10,11,20}){
        for(int i=0;i<13;i++){
            V p=center(k)+az(T*i/13)*(sites[k].radius-.24);
            if(clearAt(p,.48))cluster(p,rnd(1.7,4.3)*(k==20?.403f:k==11?.64f:1.f));
        }
    }
    for(float side:signs){
        lamp(center(0)+V{3.91f*side,0,-2.1},2.35);
        fir(center(0)+V{6.13f*side,-1.4f,-1.32},side<0?9.3:6.9);
        for(int j=0;j<3;j++)orb(center(0)+V{side*(3.54f+.41f*j),0,-2.1f+.48f*j},{.88,.56,.95},Snow,7);
    }
    for(int i=0;i<6;i++){
        fir(center(1)+az(1.87f+.083f*i)*6.52f,rnd(3.3,5.3));
    }
    V village=center(2);
    lodge(village+V{-7,0,-4},.59,1.14);
    lodge(village+V{6,0,-5},-.16,.9);
    lodge(village+V{3,0,8},-1.59,.83);
    lodge(center(21)+V{-2.3,0,4},Pi,.89);
    lodge(center(4)+V{-6,0,0},1.77,.82);
    tower(center(15)+V{-4,0,-3},12);
    planetarium(center(17)+V{-1,0,-10});
    block(center(17)+V{-1,0,-10},6.2);
    arch(center(7)+V{7,5,-8},norm(V{.6,0,.8}),4.1,7.9,.54,Stone,Light);
    for(int i=0;i<5;i++)arch(center(14)+X*(i-2)*2.43,Z,3.4,6.1,.24,Timber,Brass);
    V top=center(12);
    for(float s:signs){
        V a=top+X*2.20*s+Z*5.92;
        crag(a,.773f,9.61f,Cliff,.33,9);
        block(a,.69);
        for(int i=0;i<3;i++)rod(a+Y*(4+i*1.6),a+Y*(6.3+i*1.55)+X*(2.2*s),.42,Stone,6,1,.1);
    }
    // A lower blue chamber, open at both ends with a side entrance.
    V mouth=center(9);
    for(int i=0;i<4;i++){
        V p=mouth+V{.54f*i,0,5.f-1.51f*i};
        arch(p,X,8.27,13.6,1.62,Cliff,Ice,16);
        for(int j=-6;j<=6;j++){
            V q=p+X*j+Y*(12.57-.073*j*j);
            rod(q,q-Y*rnd(1.6,5.3),rnd(.25,.82),Ice,6,1,.03);
        }
    }
    flatPad(center(10)+Y*.031,7.35,Ice);
}
}

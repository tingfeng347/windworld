#pragma once
#include "canopy.hpp"

namespace forest {
void layout(){
    ground=Moss;rock=Grove;road=Mud;water=Pool;sea=-.84;
    site({0,3,62},7,"入林浅滩");                                                      // 0
    site({-19,2,46},8,"苔藓径");                                                       // 1
    site({-28,4,30},6,"树洞茶舍","摊开茶舍里的旧地图","一圈圈年轮绕着茶舍，最外一圈延伸成了盘树的木阶。");
    site({-45,9,11},5,"藤梯转角");                                                     // 3
    site({-21,15,6},6,"树冠灯市","给树屋挂一盏灯","对面的枝头也亮起了灯，连成一条跨过瀑布的小径。");
    site({-53,2,38},8,"蛙鸣池","捡起一片落叶","叶背有两粒金黄的蛙卵，放回池里时，一尾小鱼飞快游开。");
    site({-67,3,8},8,"盘根拱门");                                                      // 6
    site({-51,6,-14},8,"孢子温室","掀开一片菌盖","细碎的光从菌褶里升起来，飘向更高的枝头。");
    site({-29,1,-21},7,"绿潭石堤");                                                    // 8
    site({0,1,-18},8,"水帘背后","摸一摸石壁上的刻痕","石头上刻着一排横线。最上面那条，刚好齐到我的眉毛。");
    site({-1,0,22},5,"浮叶汀");                                                       // 10
    site({16,2,40},7,"萤火湾","打开空玻璃瓶","几只萤火虫在瓶口绕了一圈，又飞回水面。");
    site({32,5,23},9,"绯伞坡","拨开一丛蕨叶","巨伞底下还藏着一片小小的伞林，每一朵都顶着一滴水。");
    site({23,13,3},6,"悬枝台");                                                       // 13
    site({47,10,-9},9,"空心树巷");                                                     // 14
    site({27,3,-24},7,"瀑布东岸");                                                     // 15
    site({61,7,32},8,"蝶眠丘","抬起枯枝","半边树枝忽然散开，化成了许多对扑闪的翅膀。");
    site({66,9,3},6,"蕨谷");                                                         // 17
    site({-48,10,-48},8,"雨水花园");                                                  // 18
    site({-16,16,-53},9,"古树书屋","抽出一卷树皮书","一只干枯的蝉蜕粘在卷尾，透明的背上还留着一道裂缝。");
    site({15,9,-48},7,"碎泉阶");                                                     // 20
    site({47,17,-49},9,"林海望台","放飞纸鸢","风把纸鸢送出树梢。第一次看见，头顶的森林也有起伏的波浪。");
    site({-4,20,-3},5,"飞瀑索桥");                                                    // 22
    site({-76,2,-33},7.01,"菌丝摇篮");
    link(0,1,3.19,Trail,{{-10,0,57}});link(0,11,2.63,Trail);
    link(0,10,1.85,Timberway,{{3,0,47},{-4,0,35}});
    link(1,2,3,Stair);link(1,5,2.7,Trail,{{-38,0,50}});
    link(2,5,2.34,Timberway);
    link(2,3,1.97,Timberway,{{-37,0,29},{-44,0,23}});
    link(3,4,1.95,Timberway,{{-42,0,6},{-35,0,2},{-28,0,2}});
    link(3,6,2.3,Span);link(4,22,1.83,Span);
    link(5,6,2.37,Hollow,{{-69,0,27}});link(6,7,2.48,Trail,{{-65,0,-9}});
    link(3,7,1.93,Timberway);link(7,8,2.5,Trail);link(7,18,2.73,Hollow,{{-56,0,-31}});
    link(8,9,2.31,Trail,{{-17,0,-20}});link(8,18,2.24,Stair);
    link(8,10,2.02,Timberway,{{-13,0,-4},{-10,0,17}});
    link(4,19,1.77,Span,{{-28,0,-30}});
    link(9,15,2.48,Trail,{{13,0,-16}});link(9,20,2.43,Stair,{{-4,0,-36}});
    link(10,11,2.05,Timberway);link(10,12,2.4,Trail,{{14,0,24}});
    link(11,12,2.82,Stair);link(11,16,2.45,Trail,{{38,0,48},{52,0,46}});
    link(12,13,2.25,Timberway,{{22,0,11}});link(12,16,2.69,Trail);
    link(12,14,2.37,Hollow,{{45,0,16},{46,0,4}});
    link(13,14,2.35,Span);link(13,22,1.96,Span);
    link(14,15,2.6,Stair);link(14,17,2.33,Trail);link(14,21,2.45,Timberway,{{56,0,-29}});
    link(15,20,2.57,Trail);link(15,21,2.39,Stair,{{39,0,-37}});
    link(16,17,2.67,Trail,{{56,0,14}});link(18,19,2.34,Timberway);
    link(19,20,2.65,Trail,{{1,0,-56}});link(20,21,2.5,Stair);
    link(7,23,1.86,Hollow);
    link(23,18,1.94,Stair);
    link(23,6,1.88,Trail,{{-84,0,-17},{-82,0,-5}});
}
void toadstool(V p,float h){
    V c=p+Y*h+X*(.127*h);
    rod(p,c,h*.109f,Weave,8,.88,h*.067);
    float w=h*.65f;
    orb(c,{w,h*.117f,w},Gill,24);
    for(int i=0;i<34;i++){
        V d=az(i*T/34);
        V a=c-Y*h*.117+d*w*.13;
        V b=c+d*w*.972-Y*h*.033;
        cord(a,a+d*w*.32-Y*h*.032,b-d*w*.27-Y*h*.043,b,h*.009f,i%5?Coral:Spore,6,4,.95,h*.003f);
    }
    illuminate(c-Y*.18*h,std::min(6.f,h*1.35f));
    lathe(c,Y,{{w*.97f,0},{w,.12f*h},{w*.89f,.243f*h},{.51f*w,.377f*h},{0,.416f*h}},Cap,26);
    for(int i=0;i<12;i++){
        float radius=i%2?.63:.84;
        V t=c+az(i*2.4f)*(w*radius)+Y*h*(i%2?.334:.26);
        ball(t,.041*h,Linen,5);

    }
}
void hanging(V p,float length){
    V tip=p-Y*length;
    cord(p,p+V{.6f,-1,0},tip+V{-.4f,1,0},tip,.085,Grove,6,4,1,.03);
    for(int i=0;i<4;i++){
        V q=tip+Y*length*(.2*i);
        triFace(q,q+V{.18,-.27,.2},q+V{-.09,-.62,0},Moss,rnd(.67,1.22));
    }
}
void giant(V p,float r,float h,bool distant=false){
    // Leave a pocket of sky for the lotus and its three parallax rings.
    if(distant){
        auto delta=horizontal(p-center(28));
        auto gap=flat(delta);
        if(gap<19+r)p+=norm(delta)*(19+r-gap);
    }
    treeBase(p,r,h,distant);
}
void door(V p,float a){
    Scope door(move(p)*turn(Y,a));
    eaves();
    box({0,1.49,0},{2.53,3.02,.26},Light);
    disc(Y*3,Z,1.27,.24,Light,20);
    arch(O,X,1.38,4.35,.185,Timber,Brass);
    for(int j=-2;j<3;j++)box({j*.44f,1.92,.22},{.09,3.85,.14},Bark);
    for(float s:signs){
        lantern({s*1.95f,2.55,.12},1.05);
        V w{s*3.23f,2.18,-.44};
        window(w,Z,.71);
        torus(w+Z*.17,Z,.73,.105,Timber,18,5);
        box(w+Z*.22,{.09,1.41,.12},Bark);
    }
    for(int i=0;i<5;i++)box({0,.48f-.106f*i,.21f+.34f*i},{3.24,.17,.42},Timber);
}
void waterfall(){
    V p{0,0,-10};
    // A high shelf feeds a segmented curtain, broken a second time by the
    // ledges six metres above the basin. Keep the trail behind the water open.
    for(float sign:signs){
        V q=p+X*9.7*sign-Y;
        crag(q,4.74,32.6,Trunk,.71,17,.154,.72);
        for(int i=0;i<6;i++){
            float y=i*4.78f;
            V a=q+Y*y+X*(.4f*sinf(i)*sign)+Z*.45;
            float w=3.75f+.43f*sinf(i*1.7f);
            scatter(ForestRock,a,i,w*1.18,5.2);
            scatter(Bracken,a+Y*1.88+Z*2.86,i,2.16,2.88);
            if(i%2)scatter(HangingLeaf,a+Y*1.23+Z*3.54,i,2.41,2.41);
        }
        for(int i=0;i<7;i++)hanging(p+X*(sign*(5.7+.57*i))+Y*31,rnd(8,22));
        scatter(Thicket,q+Y*32,sign,7.8,5.46);
    }
    for(int i=0;i<9;i++){
        V q=p+X*(i-4)*2.41+Y*32.4-Z*2.1;
        orb(q,{2.86,1.54,2.63},Grove,9,.84);
        scatter(Thicket,q+Y*1.3,i,3.43,3.54);
        if(i%2==1)scatter(HangingLeaf,q+Y*1.41+Z*2.39,i,1.29,1.09);
    }
    for(int i=0;i<39;i++){
        float x=(i-19)*.327f;
        float width=rnd(.174,.467);
        float band=1.42f*noise2(i*.2f,3.27f);
        float toRock=4.92f+1.54f*sinf(i*.313f)+.47f*cosf(i*.719f);
        bool cascade=fabsf(x)>.93f&&fabsf(x)<4.92f;
        auto sheet=[&](V start,float h,float velocity,float spread,float w){
            auto fall=[&](float u,float v){
                float time=sqrtf(v);
                float drift=velocity*time;
                float rim=.011f*sinf(u*19+i);
                V flutter=az(time*2.5+i)*(.07f+.22f*v);
                return start+X*((u-.5f)*w*(1+spread*v))+Z*(drift+rim)+flutter-Y*(v*h);
            };
            patch(3,12,fall,Falls,rnd(.57,1.16));
        };
        V head=p+V{x,32.72f+.266f*cosf(i),-2.85f};
        if(cascade){
            V lip=p+V{x,toRock,-1.54f+band*.74f};
            sheet(head,head.y-toRock+.49f,lip.z-head.z,.43f,width);
            if(i%3==0){
                V foot=lip-Y*(lip.y+1.24f);
                rod(foot,lip-Y*.71,1.38,Grove,8,.72,.93);
                rod(foot-Z*.42,lip-Y*1.48,1.81,Trunk,7,.66,1.17);
                orb(lip-Y*.74,{1.36f,1.26f,1.48f},Grove,9,.81);
                scatter(ForestRock,lip+Z*.42f,i,1.36,1.04);
                scatter(HangingLeaf,lip-Z*.62f,i,.72,.89);
            }
            sheet(lip+Z*.75+Y*.28,toRock+1.36f,1.57f+band*.5f,1.39f,width);
        }else sheet(head,34,2.19f+band,.88f,width);
        for(int j=0;j<3;j++){
            V drop=p+X*x+Z*rnd(.42,2.26)-Y*.58;
            float rad=rnd(.38,1.19);
            orb(drop,{rad,.26f+.46f*rad,rad*.91f},Foam,7,rnd(.74,1.21));
        }
    }
    for(int i=0;i<16;i++){
        V q=p+X*(i-7.5f)*.997f+Z*(3.12+noise2(12.4,i)*2.41);
        scatter(ForestRock,q-Y*.69,i,.64,1.12);
    }
}

void scenery(){
    forestBasin();
    joint=126;
    for(int i=0;i<68;i++){
        V p=az(T*i/68)*rnd(82,128)-Y*3;
        if(nearest(p)<9)p+=norm(horizontal(p))*18;
        giant(p,rnd(2.5,6.1),rnd(32,65),true);
    }
    for(int i=0;i<44;i++){
        V p{rnd(-78,78),-2,rnd(-69,75)};
        float gap=nearest(p);
        if(gap<4||abs(p.x)<16)continue;
        giant(p,std::min(5.4f,gap*.47f),rnd(24,48),true);
    }
    joint=0;
    V oak{-32,-2,16};
    giant(oak,7.91,47);
    door(oak+V{3.6,6,8.43},.43);
    door(oak+V{7.3,17,-2.8},1.96);
    for(int i=0;i<14;i++){
        V p=oak+az(.15f+i*.267f)*7.67+Y*(10+i*.9);
        window(p,norm(horizontal(p-oak)),.72);
    }
    waterfall();
    garden();
    // The lamp galleries perch on high roots beside the canopy paths.
    for(int k:{13,19,21}){
        V s=center(k);
        V p=s-Z*(sites[k].radius+3.55f);
        giant({p.x,-2,p.z},4.22,42);
        door(p+Z*4.17,0);
    }
    for(int k:{0,1,2,5,6,7,8,9,11,12,14,15,16,17,18,20}){
        auto& s=sites[k];
        for(int j=0;j<22;j++){
            V p=s.p+az(T*j/22)*(s.radius-rnd(0,.74));
            if(clearAt(p,.23)){
                float scale=rnd(.63,1.59);
                scatter(Bracken,p,j,scale,scale*.97);
            }
        }
        if(k==0||k==7||k==11||k==12||k==16||k==18){
            for(int j=0;j<10;j++){
                V p=s.p+az(T*j/10)*s.radius;
                if(clearAt(p,1.2)){
                    float size=rnd(.58,2.6);
                    if(k==16&&p.x>s.p.x&&p.z<=s.p.z+2)size*=.46f;
                    toadstool(p,size);
                }
            }
        }
    }
    for(V p:{V{2,-1,73},V{37,-1,38},V{52,-1,81},V{-70,-1,-16},V{-78,-1,-50}}){
        toadstool(p,9.7);
        for(int j=0;j<5;j++)toadstool(p+az(j*2.4f)*4.4,rnd(2.7,5.7));
    }
    for(V p:{V{-24,-1,55},V{31,-1,55},V{41,-1,3},V{-8,-1,-38},V{-62,-1,-5}})giant(p,3.18,36);
    for(int i=0;i<620;i++){
        V p{rnd(-79,79),sea+.08f,rnd(-70,70)};
        if(nearest(p)<.22)continue;
        float r=rnd(.4,1.65);
        disc(p,Y,r,.083,Fern,8);
        if(i%4==0)orb(p+Y*.32,{.47,.39,.47},Cap,6);
    }
    for(int i=0;i<26;i++)hanging({i*.83f-11,15.6,52},rnd(1,6.1));
    for(int i=0;i<19;i++){
        float a=i*.12f-1.04f;
        V b=V{-1,3,53}+V{sinf(a)*15,cosf(a)*12.45f,0};
        scatter(Thicket,b,i,1.97,1.84,1.08);
        scatter(HangingLeaf,b,i,1.43,1.04);
        hanging(b,1.3f+2.1f*noise2(i,1));
    }
    for(int j=0;j<22;j++){
        V p=cubic({-19,1,56},{-16,24,53},{12,18,52},{14,0,52},(j+.5f)/22.f);
        scatter(Thicket,p+Y*.71,j,2.37f,1.71f);
        if(j%2)scatter(HangingLeaf,p,j,1.63,1.45);
    }
    cord({-19,1,56},{-16,24,53},{12,18,52},{14,0,52},1.36,Trunk,19,8);
    for(int i=0;i<5;i++){
        V b=center(6)+Z*(i-2)*1.74;
        arch(b,X,6.44,9.4,.49,Trunk,Fern);
    }
}
}

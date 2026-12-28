#pragma once
#include "aerodrome.hpp"
namespace skyport {
void layout(){
    ground=Grass;rock=Reef;road=Deck;water=Cloud;sea=-60;
    site({0,7,66},7,"风帆渡");                                                     // 0
    site({-25,7,47},8,"云莓花田","翻看花田的木牌","木牌背面画着潮汐。这里的云每天傍晚也会涨潮。");
    site({-46,10,20},9,"晚潮灯塔","点亮引航灯","一束金光扫过云面，把几座岛的影子接在了一起。");
    site({-12,6,25},6,"东风桥头");                                                  // 3
    site({8,13,5},10,"大风车","松开叶轮的绳结","叶尖掠过草地时，成片的云莓都朝一个方向低了头。");
    site({30,4,39},9,"白帆号","翻开船长日志","最后一页没有航线，只有一张手绘的日落。画上的两座岛仍在原处。");
    site({51,0,17},7,"浮石船坞");                                                 // 6
    site({34,5,-8},6,"送信栈道");                                                 // 7
    site({65,12,-14},8,"风筝作坊","试一试线轴","丝线伸向云层背面。远方有只橙色的小鸟，和风筝飞得一样高。");
    site({-33,5,-1},8,"雾钟坪","拉动钟绳","脚下浮岛轻轻一晃，岸边的铁链落下一小阵锈。");
    site({-61,0,-15},6,"坠星石窟");                                                 // 10
    site({-44,17,-35},9,"西风磨坊","转动磨盘","石槽里积着一层蓝灰色的粉，像磨碎的夜空。");
    site({-9,13,-32},8,"鲸骨桥");                                                 // 12
    site({19,18,-43},8,"长风邮局","寄出一张空白明信片","风把明信片带向远山。落地时，收信人也许会看到一片雪。");
    site({48,21,-49},8,"指南针坡");                                                // 14
    site({-21,26,-65},8,"北天桅杆");                                                // 15
    site({11,30,-76},12,"落日星港","拨动星港的仪环","四条细线短暂交在一起。环里的小灯，像背包上那一盏。");
    site({-65,13,-58},7,"绳梯码头");                                               // 17
    site({-10,-5,-4},6,"倒悬花园","采下一片羽叶","花茎从岩缝垂向云海，花朵却都朝上。");
    site({18,-2,22},6,"云底锚地");                                                  // 19
    site({64,5,45},6,"铜哨岛");                                                   // 20
    site({-65,23,-73.3},4.35,"晚风眺台");                                         // 21
    for(int i=0;i<24;i++)sites[21].outline.push_back(center(21)+az(T*i/24)*4.35);
    // The playable deck and hull use exactly the same convex waterline.
    for(int side:{-1,1})for(int i=0;i<=22;i++){
        float f=side<0?i/22.f:1.f-i/22.f;
        sites[5].outline.push_back(center(5)+X*((f-.5f)*23)+Z*side*(3.96f*sinf(Pi*f)+1.13f));
    }
    site({82,16,12},6.43,"燕尾坞");
    site({86,4,-33},6.41,"悬铃礁");
    link(0,1,2.48,Timberway);link(0,3,2.03,Span,{{-4,0,51}});
    link(0,5,2.7,Timberway,{{18,0,59}});
    link(1,2,1.94,Span);link(1,3,2.22,Span);
    link(2,9,2.23,Span);link(2,10,1.72,Span,{{-66,0,6}});
    link(3,4,2.46,Span);link(3,9,2.21,Timberway);
    link(3,18,1.8,Timberway,{{-9,0,7}});
    link(4,7,2.1,Span);link(4,12,1.93,Span);
    link(4,13,2.16,Span,{{22,0,-21}});
    link(5,6,2.18,Span);link(5,19,2.36,Span);link(5,20,2.04,Timberway);
    link(6,7,2.38,Timberway);link(6,8,1.81,Span,{{66,0,7}});link(6,20,1.83,Span);
    link(7,19,2.27,Span);
    link(7,8,2.12,Span);link(7,13,2.22,Timberway,{{32,0,-27}});
    link(8,14,2.04,Span);link(9,10,2.24,Timberway);
    link(9,11,1.87,Span);link(9,18,1.88,Span,{{-25,0,-9},{-17,0,-11}});
    link(10,17,2.5,Timberway,{{-72,0,-38}});
    link(11,17,2.15,Span);link(11,12,2.19,Span);link(11,15,2.24,Timberway);
    link(12,13,2.16,Span);link(12,15,1.96,Span);
    link(13,14,2.04,Timberway);link(13,16,2.56,Span);
    link(14,16,1.92,Span,{{32,0,-71}});
    link(15,16,2.06,Span);link(18,19,1.9,Span);
    link(17,21,1.17,Climb);
    link(21,15,1.7,Span,{{-48,0,-79}});
    link(8,22,1.79,Timberway);
    link(22,20,1.84,Span,{{89,0,38},{79,0,58},{68,0,59}});
    link(22,6,1.64,Span);
    link(8,23,1.78,Span);
    link(23,14,1.72,Timberway,{{72,0,-55}});
    link(22,23,1.66,Span,{{92,0,-7}});
}
void mill(V p,float s){
    if(joint!=126)block(p,3.34*s);
    float height=10.8f*s,r=3.33f*s;
    rod(p,p+Y*height,r,Linen,16,.9,r*.68);
    rod(p+Y*height,p+Y*(height+4.36*s),r*.91,Copper,16,1,.18);
    for(int i=0;i<10;i++){
        V a=p+az(T*i/10)*r*.9;
        rod(a+Y*s*3.5,a+Y*s*5.78,.32*s,Light,6);
        rod(a+Y*s*6.1,a+Y*s*6.6,.39*s,Bark,5);
    }
    for(float k:{.12f,.58f,.91f})disc(p+Y*height*k,Y,r*(1.05-k*.31),.34*s,Timber,16);
    if(joint!=126){
        gallery(p+Y*height*.641,r*1.044,24,false);
        portico(p,r,height,norm(V{1,0,.61}));
        disc(p+Y*height,Y,r*.982,.438,Timber,20);
        for(int i=0;i<18;i++){
            V d=az(T*i/18);
            beam(p+d*r*.92+Y*height,p+Y*(height+4.36*s),.098*s,Leather);
        }
    }
    V hub=p+Y*height*.92+Z*r;
    rod(hub-Z*r,hub+Z*.32,.57*s,Timber,10);
    ball(hub+Z*.28,.57*s,Brass,8);
    Scope rotor({},spin(hub,.54f/s,Z,distance2D(p,center(4))<9?4:distance2D(p,center(11))<8?11:Continuous));
    for(int i=0;i<4;i++){
        V d=radial(i*Pi*.5),w=cross(d,Z);
        V a=hub+d*1.86*s,b=hub+d*8.48*s;
        beam(hub,b,.19*s,Timber);
        ribbon(a,b,b+w*2.08*s,a+w*1.14*s,Sail);
        beam(a+w*1.14*s,b+w*2.08*s,.13*s,Bark);
        for(int j=0;j<7;j++){
            V u=mixLinear(a,b,j/6.f);filament(u,u+w*(1.14+.94*j/6)*s,.063*s,Timber);
        }
    }
}
void ship(V p){
    // Main deck shares its level and placement with the walkable ship site.
    V keel=p-Y*4;
    for(int i=0;i<22;i++){
        float t=i/22.f,t1=(i+1)/22.f;
        auto at=[](V p,float f,float side){
            return p+X*((f-.5)*23)+Z*side*(3.96*sin(Pi*f)+1.13);
        };
        V a=at(p,t,-1),b=at(p,t,1),c=at(p,t1,1),d=at(p,t1,-1);
        ribbon(a,b,c,d,Deck,.91+.07*(i%2));
        for(float s:signs){
            V l=at(p,t,s),h=at(p,t1,s);
            V lo=at(keel,t,.39*s),hi=at(keel,t1,.39*s);
            ribbon(l,h,hi,lo,Leather);
            filament(l-Y*.47,h-Y*.47,.145,Brass);
            if(i%3==0)lantern(l-Y*1.58,.74);
            if(i%2==0&&clearAt(l,.18))rod(l,l+Y*.76,.074,Timber,5);
            if(clearAt(l,.16))filament(l+Y*.76,h+Y*.76,.049,Timber);
        }
    }
    for(int i=0;i<2;i++){
        V a=p+X*(i?4:-4)-Z*1.17;
        float h=i?18.6f:14.2f;
        block(a,.238);
        rod(a,a+Y*h,.24,Bark,11,1,.1);
        for(float t:{.07f,.24f,.52f,.84f,.94f})disc(a+Y*h*t,Y,.284,.13,Brass,11);
        disc(a+Y*h*.749,Y,.836,.197,Timber,14);
        for(float side:signs)filament(a+Y*(h-.24),p+X*8*side-Z*2.69,.046,Timber);
        V top=a+Y*(h-.76),low=a+Y*3.55;
        V outer=low+X*(i?7.93:-8.76)+Z*2.72-Y*1.25;
        for(int j=0;j<12;j++){
            V l=mixLinear(top,outer,j/12.f),r=mixLinear(top,outer,(j+1)/12.f);
            V l2=mixLinear(top,low,j/12.f),r2=mixLinear(top,low,(j+1)/12.f);
            float a1=sin(j*Pi/12)*1.38f,a2=sin((j+1)*Pi/12)*1.38f;
            ribbon(l+Z*a1,l2+Z*a1,r2+Z*a2,r+Z*a2,(j>9||j==0)?Dawn:Sail);
        }
        beam(outer,low,.16,Brass);
        V flag=a+Y*h;
        patch(14,4,[&](float u,float v){
            return flag+X*(3.62f*u)+Z*(.54f*sinf(u*T))+Y*((v-.9f)*(1-.91f*u)*1.68f+.28f*sinf(8*u));
        },Flag);
        for(int j=2;j<=6;j++)filament(p+X*7+Z*3.75,a+Y*(h*j/7),.038,Weave);
    }
    for(int i=0;i<4;i++){
        V a=p+X*(i+1)*1.09+Z*3.59;
        barrel(a,1.02);
        block(a,.412);
    }
    for(float s:signs){
        for(int i=0;i<17;i++){
            float t=(i+2)/20.f;
            V a=p+X*((t-.5f)*23)+Z*s*(3.96f*sinf(t*Pi)+1.13f);
            V row=a-Y*1.316-Z*s*.81;
            disc(row,Z,.29,.328,Light,12);
            torus(row+Z*s*.173,Z,.29,.066,Brass,15,5);
            if(i%3==0&&clearAt(a,.27))mooring(a);
        }
        for(int i=0;i<13;i++){
            float t=(i+1)/14.f;
            V a=keel+X*((t-.5f)*23)+Z*s*(3.96f*sinf(t*Pi)+1.13f)*.39;
            V b=p+X*((t-.5f)*23)+Z*s*(3.96f*sinf(t*Pi)+1.13f);
            beam(a,b,.117,Timber);
        }
        V bow=p+X*11.42*s;
        beam(bow-Y*4,bow+Y*.34,.423,Brass);
        beam(bow,bow+X*s*2.44+Y*1.06,.243,Timber);
        filament(bow+X*s*2.44+Y*1.06,p+X*4*s+Y*11.68-Z*1.17,.048,Weave);
        lantern(bow+X*s*2.44+Y*1.09,.85);
    }
}
void beacon(V p){
    block(p,3.24);
    for(int i=0;i<6;i++)rod(p+Y*2.5*i,p+Y*2.5*(i+1),3.24-.224*i,i%2?Scarlet:Linen,14,.9,3.02-.224*i);
    portico(p,3.18,15,norm(X+Z*.68));
    gallery(p+Y*14.8,2.92,24,true);
    for(int i=0;i<6;i++)rim(p+Y*i*2.5,Y,3.252-.224*i,.116,.081,Ash,24);
    disc(p+Y*15,Y,2.63,.66,Metal,14);
    rod(p+Y*15.24,p+Y*18,1.75,Light,12);
    for(int i=0;i<8;i++)rod(p+Y*15+az(T*i/8)*1.83,p+Y*18+az(T*i/8)*1.83,.118,Bark,6);
    rod(p+Y*18,p+Y*20.42,2.52,Copper,12,1,.13);
    ball(p+Y*20.52,.26,Light);
}
void scenery(){
    joint=126;
    for(int i=0;i<69;i++){
        V q=az(i*T/69)*rnd(94,172)+Y*rnd(-48,18);
        float r=rnd(2.4,10.8);
        crag(q-Y*r*1.88,r*.259,1.88*r,Reef,4.22,10,.24,.88);
        for(int k=0;k<7;k++)scatter(ShardModel,q+az(T*k/7)*r*.69-Y*.96,k,r*.212,r*.294,.83);
        disc(q,Y,r*1.05,.57,Grass,10);
        if(i%6==0)mill(q,.74);
    }
    joint=0;
    for(auto&r:roads){
        if(r.kind!=Timberway)continue;
        for(int j=0;j<int(r.points.size());j++){
            V p=r.points[j];
            if(flat(p-center(r.from))<sites[r.from].radius||flat(p-center(r.to))<sites[r.to].radius)continue;
            if(j%3==0)for(float s:signs)lamp(p+sideOf(r.points,j)*s*r.width,1.11);
        }
    }
    beacon(center(2)-X*6.1+Z*1.5);
    mill(center(4)+V{-6.93,0,-.66},1.24);
    mill(center(11)-X*5.7+Z*2,.83);
    mill(center(14)-Z*5.64,.71);
    ship(center(5)+Y*.036);
    for(int i=0;i<5;i++){
        if(i!=2)arch(center(12)+Z*(i-2)*2.31,X,4.53,7.41,.27,Linen,Weave,9);
    }
    V p=center(16)-Z*9.43;
    for(int j=0;j<9;j++)disc(p+Y*.36*j,Y,6.62-j*.33,.39,j%2?Violet:Brass);
    V hub=p+Y*9;
    for(int j=0;j<3;j++){
        V axis=norm(az(j*2.1)+Y*.4);
        Scope motion({},spin(hub,.17+.12*j,axis,16));
        torus(hub,az(j*2.1),6.7-j,.19,Brass);
        ball(hub+Y*(6.7-j),.52,Light,9);
    }
    ball(hub,2.4,Light);
    for(int k:{13,15,20}){
        V a=center(k)+X*5.5;
        rod(a,a+Y*8,.163,Timber);
        triFace(a+Y*8,a+Y*6.28,a+Y*7+X*3.76,Coral);
        lantern(a+Y*5,1.23);
    }
    V b=center(9)-Z*3.72;
    arch(b,X,2.74,6.2,.31,Timber,Brass);
    {Scope brassBell({},160+9);
    lathe(b+Y*2.9,Y,{{1.53,0},{1.46,.28},{1.23,.59},{.94,1.92},{.54,2.2},{.08,2.21}},Brass);
    filament(b+Y*5,b+Y*6.19,.111,Timber);
    ball(b+Y*2.917,.247,Metal,10); }
    for(int k:{0,1,2,3,4,6,8,9,11,13,14,18,20}){
        V a=center(k);
        for(int j=0;j<48;j++){
            V q=a+az(j*2.4f)*rnd(sites[k].radius*.71,sites[k].radius);
            if(!clearAt(q,.12))continue;
            float h=rnd(.48,1.15);
            filament(q,q+Y*h,.039,Fern);
            scatter(j%3?BellFlower:PurpleFlower,q,j,.74,h*1.22);
            orb(q+Y*h,{.101,.089,.111},j%3?Bloom:Lilac,7);
        }
    }
    portDetail();
}
}

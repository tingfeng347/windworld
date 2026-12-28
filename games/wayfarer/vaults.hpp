#pragma once
#include "world.hpp"

// Four interiors share the same walk-strip exporter as the landscape. Levels
// occupy their own local coordinates so raising the atlas never reveals the
// surrounding landscape through a floor. The chamber entrance is node 0.
namespace vaults {
struct Threshold {
    int outdoor;
    const char *name, *key, *hint, *completion;
    float low,mid;
};
inline const Threshold halls[]={
    {22,"冰脉回廊","冰簧","去冰下、北壁和上层吊桥，唤醒三支冰簧。","六瓣雪晶转了过来。冰壁里的光，沿裂纹一路亮到穹顶。",5.8,12.5},
    {14,"树心书库","书页","沿树根与悬梯，找回三张离开装订线的书页。","散页落回书脊。翻开第一页，里面画着你来时走的路。",6.7,13.9},
    {13,"漏刻水宫","时砂","追随三道水渠，把散落的时砂送回漏刻。","金砂再次穿过细颈。水里的拱门，比岸上多了一道。",5.6,12.6},
    {6,"悬帆船坞","风扣","沿坞底、桁架与船台转一圈，解开三枚风扣。","帆布吃满了风，船身轻轻离开托架。远处传来一声长哨。",5.9,13.7}
};
inline const Threshold& hall(){return halls[region];}
inline void frost(){
    sea=.05;water=Water;rock=Cliff;ground=Snow;road=Track;
    site({0,3,35},5.7,"霜门");
    site({-16,3.6,25},5.1,"左岸雪坡");
    site({17,4.8,25},5.3,"蓝晶滩");
    site({-4,2.2,15},4.6,"照雪台");
    site({-29,5,10},4.9,"藏风穴");
    site({32,3,7},5.7,"鹿蹄湾");
    site({-19,2,-4},5.4,"冰下浅井","拨动冰下的簧片","冰层里困着许多气泡。有一串气泡排成了歪歪扭扭的北斗。");
    site({0,1.6,-7},4.9,"融水心");
    site({18,3,-5},5.2,"寒潭岔口");
    site({32,8,-19},5.1,"银杉窗");
    site({-33,11,-17},5.1,"霜柱洞");
    site({-11,7,-30},5.7,"北壁冰瀑");
    site({13,13,-30},5.6,"垂冰琴","拂过倒挂的冰弦","第三根弦最短。手指刚一离开，脚下的积雪就簌簌地滑了下去。");
    site({-19,17,3},4.8,"折光台");
    site({-27,19,24},4.8,"拱顶栈道");
    site({0,16,38},5.6,"悬空雪桥","摇动悬桥上的冰簧","冰簧折出一小片日光。光斑落在掌心，融出一颗圆水珠。");
    site({22,17,16},4.9,"东壁哨口");
    site({21,15,-8},4.7,"双环观台");
    site({0,14,-18},4.8,"月牙脊");
    link(0,1,2.23,Trail,{{-9,0,33}});link(0,2,2.27,Trail,{{10,0,32}});
    link(0,3,2.54,Trail);link(1,3,1.9,Span);link(2,3,1.9,Timberway);
    link(1,4,2.21,Trail,{{-24,0,20}});link(2,5,2.19,Trail,{{28,0,19}});
    link(3,7,1.69,Timberway,{{-8,0,3},{-6,0,-3}});link(3,6,1.99,Trail,{{-13,0,8}});
    link(3,8,2.04,Trail,{{12,0,9}});link(4,6,2.02,Tunnel);link(5,8,2.12,Trail);
    link(6,7,1.94,Trail);link(7,8,1.96,Timberway);
    link(6,11,1.97,Tunnel,{{-17,0,-18}});link(8,9,1.87,Stair);
    link(4,10,2.14,Tunnel,{{-35,0,-1}});link(5,9,2.16,Stair,{{36,0,-5}});
    link(10,11,1.99,Trail,{{-24,0,-26}});link(11,12,2.03,Span,{{0,0,-33}});
    link(9,12,2.11,Stair);link(10,13,2.08,Stair,{{-27,0,-8}});
    link(10,14,2.12,Trail,{{-43,0,-15},{-43,0,-4},{-40,0,10},{-34,0,19}});
    link(13,14,1.86,Timberway);link(14,15,1.81,Span);link(15,16,1.92,Span);
    link(16,17,2.1,Trail,{{25,0,4}});link(17,9,2.06,Stair,{{29,0,-9}});
    link(17,18,1.98,Timberway);link(13,18,2.07,Trail,{{-15,0,-10}});
    link(18,12,1.97,Span);
}

inline void stacks(){
    sea=.04;water=Pool;rock=Trunk;ground=Plank;road=Deck;
    site({0,4,32},5.6,"年轮门");
    site({-18,5,24},5.4,"抄书间");
    site({17,3,24},4.9,"叶笺案");
    site({0,5,13},4.7,"装帧台");
    site({-28,2,5},5.6,"根下藏卷","取下卷筒上的书页","纸上有半枚小小的掌印，摊开来，正好是一只松鼠的前爪。");
    site({28,7,5},5.2,"橡果梯");
    site({-17,4,-11},5.1,"旧墨池");
    site({0,6,-4},6.2,"浮字台");
    site({18,5,-13},4.7,"羽毛笔架");
    site({-28,9,-16},4.5,"西侧回廊");
    site({-9,12,-27},5.3,"藏书印室");
    site({13,13,-25},5.6,"空白书脊","找回飘到窗边的一页","有一行字从背面透了过来。对着叶窗，才发现是去年的雨量。");
    site({29,14,-9},4.5,"绕枝阁");
    site({20,16,14},4.6,"卷轴天桥");
    site({1,18,21},4.9,"树冠索引");
    site({-19,19,14},5.3,"萤光阅览室","揭开灯罩上的纸片","纸上镂空的地方漏出细小的光。往墙上一照，是整座书库的剖面。");
    site({-19,16,-6},4.5,"悬空书签");
    site({0,18,-16},4.6,"顶楼天窗");
    link(0,1,2.14,Timberway,{{-10,0,30}});link(0,3,2.36,Timberway);
    link(0,2,2.2,Timberway,{{9,0,30}});link(1,3,1.92,Timberway);link(2,3,1.97,Span);
    link(1,4,2.12,Hollow,{{-25,0,17}});link(2,5,2.06,Timberway,{{25,0,15}});
    link(4,6,2,Hollow);link(3,6,1.82,Span,{{-13,0,3}});link(3,7,2.39,Timberway);
    link(3,8,1.96,Timberway,{{12,0,4}});link(5,8,2.15,Hollow);
    link(6,7,1.95,Timberway);link(8,7,1.89,Span);
    link(4,9,2.11,Timberway,{{-32,0,-5}});link(6,10,1.86,Timberway,{{-11,0,-19}});
    link(9,10,2,Timberway,{{-19,0,-24}});link(10,11,1.84,Span,{{2,0,-30}});
    link(8,11,2.11,Timberway,{{11,0,-16}});link(11,12,2.23,Timberway,{{25,0,-19}});
    link(12,13,2.13,Timberway,{{27,0,5}});link(5,12,1.85,Timberway,{{33,0,-3}});
    link(13,14,2.19,Timberway,{{12,0,20}});link(14,15,1.81,Span);
    link(15,16,1.88,Timberway,{{-22,0,4}});link(9,16,1.85,Timberway,{{-19,0,-16}});
    link(16,17,1.91,Timberway);link(17,13,1.8,Span,{{15,0,-4}});
    link(17,10,1.84,Timberway,{{-2,0,-26}});
}

inline void cistern(){
    sea=.01;water=Oasis;rock=Brick;ground=Steps;road=Steps;
    site({0,3,37},6.2,"铜渠门");
    site({-22,3,34},5.7,"蓝瓷渡");
    site({22,3,34},5.7,"水尺埠");
    site({0,3,19},5.4,"月纹前庭");
    site({-32,4,10},5.9,"西侧沉砂池","收起池底的时砂","湿砂在手心蜷成一条小鱼，尾巴一甩，沿着铜管游走了。");
    site({32,3,10},5.6,"七孔闸");
    site({-18,3,-3},5.2,"铜管岔口");
    site({0,7,-3},6.6,"漏刻心台");
    site({18,4,-3},5.3,"日影台阶");
    site({-31,7,-20},5.3,"长笛拱门");
    site({-12,9,-31},5.5,"回水院");
    site({11,7,-31},5.6,"夜渠","接住逆流而上的时砂","渠底落满了星星。抬头看看，原来是穹顶花窗上的小孔。");
    site({31,10,-20},5.1,"红幡石座");
    site({-19,14,17},5.3,"西廊天井");
    site({17,14,17},5.1,"引水长桥");
    site({-16,17,-9},5.2,"承露杯");
    site({16,17,-9},5.5,"天平室","倾斜秤盘倒出时砂","金砂终于流尽了。秤杆另一端静静地躺着一片鸽子羽毛。");
    site({0,15,-22},5.2,"星盘墙");
    link(0,1,2.56,Canal);link(0,2,2.56,Canal);link(0,3,2.48,Arcade);
    link(1,4,2.31,Arcade,{{-31,0,28}});link(2,5,2.31,Arcade,{{31,0,28}});
    link(1,3,2.11,Canal,{{-13,0,19}});link(2,3,2.11,Canal,{{13,0,19}});
    link(3,6,2.17,Arcade,{{-17,0,12}});link(3,7,2.55,Stair);link(3,8,2.17,Arcade,{{17,0,12}});
    link(4,6,2.03,Canal);link(5,8,2.03,Canal);
    link(6,7,2.27,Stair);link(7,8,2.27,Stair);link(4,9,2.29,Arcade);link(5,12,2.29,Arcade);
    link(6,9,2.09,Stair);link(8,11,2.13,Canal,{{15,0,-21}});
    link(9,10,2.17,Canal,{{-25,0,-30}});link(10,11,2.1,Canal);
    link(11,12,2.16,Arcade,{{25,0,-29}});link(9,15,2.17,Stair,{{-19,0,-22}});
    link(4,13,2.21,Stair,{{-41,0,13},{-40,0,22},{-26,0,25}});link(5,14,2.21,Stair,{{41,0,13},{40,0,22},{26,0,25}});
    link(13,15,2.14,Arcade);link(14,16,2.12,Arcade);link(15,17,2.28,Arcade);
    link(16,17,2.28,Arcade);link(17,10,2.07,Stair);link(16,12,2.11,Stair,{{19,0,-22}});
}

inline void drydock(){
    sea=-14;water=Cloud;rock=Bark;ground=Plank;road=Deck;
    site({0,6,38},5.7,"龙骨入口");
    site({-16,5,28},5.4,"红帆台");
    site({16,7,27},5.6,"桅杆架");
    site({0,4,17},5.3,"修船坞");
    site({-26,3,10},5.2,"盘绳轴");
    site({24,10,10},5.2,"绞车台");
    site({-12,2,-1},4.9,"船底暗舱","解开覆满盐霜的风扣","这条缆绳的末端系着一只小小的搪瓷杯，杯底藏着一粒海盐。");
    site({12,3,-1},4.9,"黄铜起重臂");
    site({-27,8,-12},5.3,"西梁岔口");
    site({27,7,-12},5.6,"缝帆棚");
    site({-19,12,-29},5.3,"落霞吊臂");
    site({0,10,-32},5.3,"云上船台","放开甲板边的风扣","一枚布满锈斑的铁锚慢慢升出云海。锚爪上，缠着半根淡紫色的羽毛。");
    site({19,13,-29},5.4,"星港望窗");
    site({-20,17,2},4.7,"鲸肋廊");
    site({-16,18,21},5.2,"旗语间");
    site({2,22,33},4.8,"风索桥");
    site({20,18,12},4.8,"桁架尽头","扳开桁架上的风扣","最后一面帆张开了。桅杆顶端那面小旗，朝着家乡的方向飘起来。");
    site({23,19,-9},4.9,"风帆观台");
    site({-3,4,-17},4.5,"云底栈桥");
    link(0,1,2.23,Timberway);link(0,2,2.25,Timberway);link(0,3,2.25,Timberway);
    link(1,3,2,Span);link(2,3,2.11,Timberway);link(1,4,2.02,Timberway);
    link(2,5,2.09,Timberway);link(3,6,1.99,Span);link(3,7,1.98,Timberway);
    link(4,6,1.89,Timberway);link(6,7,1.93,Span);
    link(4,8,2,Timberway);link(7,9,1.95,Timberway);link(5,9,2.02,Timberway);
    link(8,10,1.95,Timberway,{{-28,0,-22}});link(9,12,1.95,Timberway,{{27,0,-22}});
    link(10,11,1.88,Span);link(11,12,2,Timberway);link(6,18,1.89,Timberway);
    link(7,18,1.83,Span);link(18,11,1.95,Timberway);
    link(10,13,2.11,Timberway,{{-14,0,-22},{-11,0,-8}});link(8,13,1.97,Timberway,{{-18,0,-12}});
    link(13,14,1.94,Timberway);link(14,15,1.97,Span);link(15,16,1.87,Span);
    link(16,17,2.03,Timberway,{{24,0,2}});link(17,12,2.1,Timberway);
    link(5,16,1.97,Timberway,{{30,0,20},{20,0,23}});
}
inline void layout(){
    void (*build[])()={frost,stacks,cistern,drydock};
    build[region]();
}
} // namespace vaults

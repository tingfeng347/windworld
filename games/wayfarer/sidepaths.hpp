#pragma once
#include "terrain.hpp"

// An extra circuit along the outer edge of each main region. IDs 0..23
// and the existing edges stay in their original order for old journals.
// Upper and lower crossings do not share graph vertices.
namespace sidepaths {
constexpr int first=24, dais=28;
inline void snow(){
    site({43,17,51},5.6,"双铃坡");
    site({53,8,27},5.4,"雪井口");
    site({68,6,15},5.8,"冰阶下");
    site({76,14,34},5.4,"听雪亭");
    site({73,22,57},8.4,"鹤归台");
    site({53,11,71},5.4,"松风驿");
    link(8,24,2.29,Ridge,{{31,0,50}});
    link(24,25,1.92,Stair,{{42,0,37}});
    link(25,26,2.19,Ridge);
    link(26,10,2.1,Stair,{{63.5,0,4.2}});
    link(26,27,2.01,Stair,{{79,0,21}});
    link(27,28,1.94,Span);
    link(28,29,2.03,Stair,{{73,0,74},{63,0,76}});
    link(29,24,1.76,Span,{{43,0,66}});
    link(25,27,2.11,Tunnel,{{66,0,32}});
    link(24,28,1.78,Span);
    link(25,29,1.91,Timberway,{{57,0,44},{57,0,61}});
}
inline void grove(){
    site({22,4,62},6.1,"水萤滩");
    site({45,5,57},6.2,"莲梗汀");
    site({70,11,55},5.8,"垂花架");
    site({82,16,34},5.6,"高枝小筑");
    site({63,19,78},8.7,"莲生台");
    site({32,16,81},5.5,"藤环树屋");
    link(11,24,2.06,Timberway,{{14,0,44.9},{19,0,50},{21,0,56}});
    link(24,25,1.96,Timberway,{{32,0,61}});
    link(25,16,1.8,Span,{{60,0,47}});
    link(16,27,1.96,Timberway,{{75,0,24}});
    link(27,26,1.87,Span);
    link(26,28,1.9,Timberway,{{76,0,70}});
    link(28,29,1.92,Span);
    link(29,24,2.09,Timberway,{{17,0,79},{14,0,70}});
    link(25,26,2.14,Hollow,{{55,0,56}});
    link(29,26,1.74,Span,{{48,0,71},{66,0,67}});
    link(25,29,1.85,Span,{{35,0,67}});
}
inline void city(){
    site({-82,12,-49},5.6,"雁尾廊");
    site({-61,5,-51},6.1,"引泉渠");
    site({-43,8,-79},5.9,"溢水闸");
    site({-65,7,-85},5.2,"花砖埠");
    site({-83,9,-72},8.5,"鱼跃台");
    site({-59,18,-68},5.9,"高渠灯廊");
    link(16,24,1.94,Arcade,{{-73,0,-27.1},{-80,0,-29}});
    link(24,25,2.12,Stair);
    link(25,15,2.1,Canal,{{-53,0,-41}});
    link(25,16,1.9,Stair,{{-60,0,-40}});
    link(26,17,2.01,Stair,{{-30,0,-79}});
    link(26,27,2.13,Canal,{{-53,0,-87}});
    link(27,28,2.07,Arcade,{{-78,0,-86}});
    link(28,24,2.16,Arcade);
    link(25,27,2.02,Canal,{{-70,0,-62},{-71,0,-72}});
    link(29,24,1.89,Span);
    link(29,17,2.07,Arcade);
    link(29,28,1.78,Span);
}
inline void islands(){
    site({-45,13,61},6.5,"拂云港");
    site({-56,3,41},5.7,"下帆埠");
    site({-78,8,21},5.8,"远风岬");
    site({-80,21,46},5.7,"缎带坪");
    site({-72,20,71},8.2,"风鳐台");
    site({-37,1,82},5.7,"云下哨");
    link(1,24,1.94,Span);
    link(24,28,1.89,Timberway);
    link(24,2,1.95,Span,{{-39,0,41}});
    link(25,2,1.76,Timberway);
    link(25,26,1.91,Span,{{-73,0,34}});
    link(26,10,1.93,Span,{{-83,0,2}});
    link(26,27,1.94,Timberway,{{-89,0,34}});
    link(27,28,1.84,Span);
    link(28,29,1.97,Timberway,{{-60,0,87}});
    link(29,25,1.76,Span,{{-56,0,75}});
    link(29,1,2.03,Timberway,{{-21,0,72}});
    link(27,24,1.83,Span);
}
inline void extend(){
    assert(sites.size()==first);
    auto firstRoad=roads.size();
    auto state=seed;
    seed=701337+region;
    switch(region){case 0:snow();break;case 1:grove();break;case 2:city();break;case 3:islands();break;}
    baseTerrain(first);pathTerrain(firstRoad);
    seed=state;
}
}

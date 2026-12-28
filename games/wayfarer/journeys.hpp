#pragma once
#include "world.hpp"

namespace journeys {
// Curves are exported in world space. The player, its mount, the map trail and
// the clearance test all use the same samples, including the vertical lifts.
struct Flight {
    int from,to;
    const char* name;
    float duration;
    std::vector<V> line{};
    void curve(V b,V c,V d){
        V a=line.back();
        int count=std::max(12,int(ceilf((len(b-a)+len(c-b)+len(d-c))*2.85f)));
        for(int k=1;k<=count;k++)line.push_back(cubic(a,b,c,d,float(k)/count));
    }
};
inline Flight route;
inline V suspension(float t){
    return mixLinear(center(4),center(15),t)+Y*(7.6f-1.76f*t*(1-t));
}
inline void itinerary(){
    Flight& f=route;
    if(region==0){
        f={4,15,"雪谷缆车",15.2f};
        V a=center(f.from),b=center(f.to);
        f.line={a};
        // Hold the car under the overhead cable as the windlass takes up
        // slack. Both stations are flat and boarded at platform height.
        for(int i=1;i<=160;i++){
            float t=i/160.f;
            f.line.push_back(suspension(t)-Y*(7.6f-4.25f*sinf(.5f*Pi*sat(std::min(t,1-t)/.183f))));
        }
        f.line.back()=b;
    }else if(region==1){
        f={10,22,"借风浮叶",16.8f};
        f.line={center(f.from)};
        f.curve({-1,4.2,18.5},{10,10,17},{11,14.52,9});
        f.curve({12,19.04,1},{8,23.68,-7.3},{2,25.88,-7.3});
        f.curve({-1.2,27.05,-7.3},{-4,23.85,-4.6},center(f.to));
    }else if(region==2){
        f={6,17,"逐日飞毯",26.8f};
        f.line={center(f.from)};
        f.curve({-2,13,13},{13,22,6},{13,25,-17});
        f.curve({13,28,-40},{0,24,-46},{0,23.72,-65});
        f.curve({0,23.6,-78},{1,25,-90},{-13,33,-93});
        f.curve({-27,41,-96},{-34,47,-89},{-34,35,-69});
        f.curve({-34,32,-64},{-34,22,-64},center(f.to));
    }else{
        f={0,16,"信风翼舟",30.4f};
        f.line={center(f.from)};
        f.curve({-5,13,58},{-18,22,49},{-17,24,23});
        f.curve({-16,26,-3},{-13,34,-24},{16,37,-30});
        f.curve({45,40,-36},{48.5,48,-64},{36,46,-69});
        f.curve({23.5,44,-74},{17,37,-67},center(f.to));
    }
}

// An independent return line carries the empty cabin when the station bell
// rings. The passenger line on its west side runs directly over each stop.
inline void terminals(){
    if(region!=0)return;
    V forward=norm(horizontal(center(15)-center(4)));
    V right=cross(forward,Y);
    for(int index:{4,15}){
        V top=suspension(index==4?0:1);
        V pillar=top+right*5.41+Y*1.04;
        for(float side:signs){
            float x=index==4&&side<0?3.18f:5.41f;
            float z=side<0?-3.67f:(index==4?1.32f:2.814f);
            V foot=top+right*x+forward*z-Y*7.6;
            V head=foot+Y*8.64;
            if(!clearAt(foot,.274f))throw std::logic_error("cable pier blocks trail");
            block(foot,.27);
            rod(foot,head,.254,Timber,9,.87,.174);
            for(float h:{.29f,.908f,6.5f,8.105f})disc(foot+Y*h,Y,.294,.21,Ink,9);
            beam(head,pillar,.243,Timber);
            beam(head-Y*2.31,pillar-right*3.37,.169,Copper);
            beam(head-Y*3.15,pillar-Y*1.13,.157,Timber);
            lantern(head+Y*.26,1.01);
        }
        beam(pillar-Y*1.13,pillar,.292,Ink);
        beam(pillar+Y*1.16,pillar,.173,Timber);
        filament(pillar+Y*1.14,top-right*2.4+Y*1.33,.037,Metal);
        V left=top-right*2.97+Y*1.04,end=top+right*6.12+Y*1.04;
        beam(left,end,.33,Timber,Y,.46);
        beam(left+Y*.28,end+Y*.28,.42,Snow,Y,.143);
        for(float d:{0.f,3.15f}){
            V hub=top+right*d+Y*.354;
            disc(hub,right,.398,.31,Ink,13);
            for(float s:signs){
                disc(hub+right*s*.183,right,.451,.111,Copper,13);
                beam(hub+right*s*.272,hub+right*s*.272+Y*.697,.097,Brass);
            }
        }
    }
    for(float d:{0.f,3.15f}){
        Scope wire({},12);
        for(int k=0;k<18;k++)filament(suspension(k/18.f)+right*d,suspension((k+1)/18.f)+right*d,.041,Metal);
    }
    V c=suspension(.32)+right*3.15;
    Scope cabin(move(c)*turn(Y,atan2f(forward.x,forward.z)),164);
    rod(O,-Y,.065,Metal);
    box(-Y*1.74,{1.76,1.63,2.06},Copper);
    box(-Y*1.47,{1.8,.61,2.14},Light);
    box(-Y*.97,{2.013,.214,2.29},Metal);
    for(float r:signs)for(float f:signs){
        beam({.89f*r,-1.01f,1.03f*f},{.89f*r,-2.27f,1.03f*f},.123,Ash);
        box({.907f*r,-1.45f,.36f*f},{.13,.72,.119},Ash);
    }
}
}

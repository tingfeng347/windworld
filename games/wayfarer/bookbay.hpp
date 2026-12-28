#pragma once
#include "world.hpp"

namespace vaults::books {
// One carved bay in local coordinates. The inset wooden case and the
// individual curved spines are shared by the whole spiral book wall.
inline void shelf(int style){
    constexpr int colors[]={Brick,Midnight,Weave,Jade,Clay,Amber,Scarlet,Copper,Lapis,Leather,Vermilion,Bark,Indigo};
    box({0,2.16,-.29},{4.68,4.32,.125},Mahogany,.486);
    for(float s:signs){
        box({2.36f*s,2.13,0},{.135,4.31,.77},Bark);
        box({2.36f*s,2.12,.38},{.074,4.29,.051},Copper);
    }
    for(int i=0;i<6;i++){
        V y=Y*(.081+i*.83);
        box(y,{4.72,.162,.77},i==0?Timber:Leather,1.15);
        box(y+Z*.391,{4.73,.035,.036},i%2?Filigree:Timber);
        if(i==5)break;
        float x=-2.29f;
        int index=0;
        while(x<2.17f){
            float w=std::min(2.29f-x,rnd(.142,.343));
            int m=colors[(index*7+i*5+style*4+int(3*rnd()))%std::size(colors)];
            float h=rnd(.437,.676);
            V p=y+Y*.079+X*(x+w*.5)+Z*rnd(.187,.331);
            if(index%13==4)h*=.83;
            // A flat back is hidden against the wood. Two sloped faces catch
            // the lanterns on either side of a raised center of the binding.
            float r=w*.476;
            V tip=p+Y*h;
            for(float s:signs){
                V edge=X*r*s-Z*.031;
                ribbon(p,tip,tip+edge,p+edge,m,rnd(.69,1.086));
                ribbon(p+edge,tip+edge,tip+edge-Z*.38,p+edge-Z*.38,m,.614);
            }
            panel(tip-Z*.217,X*w,Z*.38,Vellum,.857);
            for(float f:{.21f,.78f})panel(p+Y*h*f+Z*.017,X*r*1.83,Y*.029,index%3?Filigree:Wick);
            if(index%3==0)panel(p+Y*h*.554+Z*.017,X*r*1.34,Y*.136,Vellum,.92);
            x+=w+.014f;index++;
        }
    }
}
} // namespace vaults::books

#pragma once
#include "windwork.hpp"

namespace parterre {
inline V dir(float degrees){return az(degrees*Pi/180);}
inline V rimPoint(int i,float degrees,float inset=1){
    return center(i)+dir(degrees)*(sites[i].radius-inset);
}
// Scenic balconies are walkable extensions of the main clearing. Both the
// fork and the circle at its end share the same unrounded construction data.
struct Alcove { V offset; const char* name; };
constexpr Alcove bays[][2]={
    {{{7.4f,0,-10.53f},"迎雪亭"},{{6.84f,0,10.34f},"晚钟亭"}},
    {{{-4.83f,0,-15.52f},"落萤楼"},{{6.94f,0,10.92f},"含苞暖房"}},
    {{{-11.93f,0,-4.61f},"引月水车"},{{8.78f,0,-6.99f},"月影回廊"}},
    {{{-10.66f,0,6.13f},"西风锚台"},{{4.9f,0,-11.62f},"游鸢台"}}
};
constexpr float balconyRadius=3.36f,bridgeWidth=1.337f;
inline V deck(int i){return center(sidepaths::dais)+bays[region][i].offset;}
inline bool nearBalcony(V p,float padding){
    V d=horizontal(p-center(sidepaths::dais));
    if(len(d)>19+padding||fabsf(p.y-center(sidepaths::dais).y)>2.11f)return false;
    for(auto bay:bays[region]){
        V v=bay.offset;
        if(len(d-v)<balconyRadius+padding||len(d-v*sat(dot(d,v)/dot(v,v)))<bridgeWidth+padding)return true;
    }
    return false;
}
// Arcs never cross a path. Check intermediate points as well as their ends,
// including the floor above or below when a path changes height.
inline bool room(V p,float width,float lo=-1.74f,float hi=3.41f){
    if(nearBalcony(p,width))return false;
    for(auto& e:roads)for(V q:e.points){
        float h=q.y-p.y;
        if(h>=lo&&h<=hi&&distance2D(p,q)<width+e.width)return false;
    }
    for(auto& b:walls)if(fabsf(b.p.y-p.y)<3&&distance2D(p,b.p)<width+b.r)return false;
    return true;
}
inline void join(V p,V axis,float h,float width,int m){
    rod(p,p+axis*h,width,m,9,.93f,width*.85f);
    for(float f:{.09f,.886f})disc(p+axis*(f*h),axis,width*1.214f,width*.51f,Brass,9);
}
// Concentric inlay, lying below the soles of the boots. A different motif
// for each circuit is repeated on the landings approaching the dais.
inline void rosette(V p,float r,bool large){
    int ink[]={Midnight,TealSilk,Lapis,Indigo};
    int rimColor[]={Ice,MintGlass,Tile,Stitch};
    int dye=ink[region];
    int n=large?24:12;
    disc(p-Y*.027f,Y,r,.069f,dye,n*2,.681f);
    auto pattern=[&](int i,float radius,float h=.018f){return p+az(T*i/(n*2))*(radius*r)+Y*h;};
    for(int i=0;i<n;i++){
        int k=i*2;
        float ratio=.761f+.107f*cosf(i*Pi);
        auto a=pattern(k,.973f),b=pattern(k+1,.936f),c=pattern(k+2,.973f);
        triFace(a,b,pattern(k+1,.796f),i%2?Brass:Patina);
        triFace(b,c,pattern(k+1,.796f),i%2?GoldLeaf:Chalk);
        auto tip=pattern(k,ratio),left=pattern(k-1,.326f),right=pattern(k+1,.326f);
        triFace(tip,left,pattern(k,.227f),i%2?dye:rimColor[region],1.09f);
        triFace(tip,pattern(k,.227f),right,i%2?Patina:Brass);
        if(large){
            beam(tip,left,.037f,GoldLeaf);
            beam(tip,right,.037f,GoldLeaf);
            V bead=pattern(k+1,.553f);
            disc(bead,Y,.083f,.031f,Light,6,.58f);
        }
    }
    for(float a:{.18f,.274f,.781f,.967f,1.f})
        rim(p+Y*.021f,Y,a*r,(large?.087f:.046f)*(a==.781f?1.41f:.72f),.026f,Brass,n*2);
    disc(p+Y*.018f,Y,r*.174f,.022f,rimColor[region],n);
}
inline void balcony(int i){
    V p=deck(i),origin=center(sidepaths::dais),forward=norm(p-origin),side=cross(Y,forward);
    int floor=region==0?Snow:region==1?Plank:region==2?Steps:Deck;
    int accent=region==0?Stone:region==1?Trunk:region==2?Clay:Bark;
    auto a=origin+forward*(sites[sidepaths::dais].radius-.724f);
    auto b=p-forward*2.287f;
    disc(p-Y*.192f,Y,balconyRadius,.384f,floor,28);
    disc(p-Y*.391f,Y,balconyRadius+.053f,.144f,accent,28);
    beam(a-Y*.19f,b-Y*.19f,bridgeWidth*2,accent,Y,.322f);
    int spans=int(ceilf(len(b-a)/.323f));
    for(int k=0;k<spans;k++){
        V l=mixLinear(a,b,(k+.46f)/spans);
        box(l-Y*.068f,V{bridgeWidth*2,.16f,len(b-a)*.967f/spans},floor,.889f+.118f*sinf(k*.731f),side,Y,forward);
    }
    for(float s:signs){
        V x=side*(s*(bridgeWidth-.02f)),start=a+forward*.38f+x,end=b-forward*.71f+x;
        rod(start-Y*.237f,end-Y*.237f,.156f,accent,7);
        for(float h:{.521f,.972f})beam(start+Y*h,end+Y*h,.089f,accent);
        for(int k=0;k<=2;k++){
            auto q=mixLinear(start,end,k*.5f);
            join(q,Y,1.057f,.084f,accent);
            if(k==2)lantern(q+Y*1.294f,.842f);
        }
    }
}
inline void dais(){
    V p=center(sidepaths::dais);
    rosette(p,4.36f,true);
    for(int i=0;i<2;i++)balcony(i);
    for(int i=24;i<30;i++)if(i!=sidepaths::dais){
        V q=center(i);
        V toward=norm(horizontal(p-q));
        q+=toward*1.88f;
        rosette(q,.593f,false);
        // The long arm points to the observatory at every fork.
        auto right=cross(Y,toward);
        V at=q+Y*.039f;
        triFace(at+right*.117f,at+toward*1.22f,at-toward*.18f,Light);
        triFace(at-toward*.18f,at+toward*1.22f,at-right*.117f,Brass);
    }
}
inline void stoneLight(V p){
    lathe(p,Y,{{.359f,-.164f},{.359f,.14f},{.231f,.241f},{.18f,.627f},{.308f,.72f},
             {.365f,.76f},{.365f,.858f},{.237f,.931f}},region==0?Stone:Clay,8);
    lantern(p+Y*1.214f,1.24f);
    lathe(p,Y,{{.082f,1.41f},{.538f,1.52f},{.289f,1.68f},{.086f,1.867f}},region?Tile:Midnight,6);
    if(!region)lathe(p,Y,{{.539f,1.543f},{.509f,1.648f},{.319f,1.77f},{.136f,1.948f}},Snow,6);
    ball(p+Y*1.952f,.124f,Brass,7);
    block(p,.283f);
}
inline void border(int i,int style){
    V hub=center(i);
    int count=i==sidepaths::dais?36:24;
    float radius=sites[i].radius-.097f;
    int stone=style==0?Stone:style==2?Clay:Bark;
    float height=style==0?.869f:style==2?1.08f:.945f;
    std::vector<bool> posts(count);
    for(int j=0;j<count;j++){
        auto at=[&](int k){return hub+az(k*T/count)*radius;};
        V a=at(j),b=at(j+1);
        if(!room(a,.182f)||!room(b,.182f)||!room((a+b)*.5f,.19f))continue;
        posts[j]=posts[(j+1)%count]=true;
        auto up=Y*height;
        if(style==0||style==2){
            beam(a+Y*.123f,b+Y*.123f,.27f,stone);
            beam(a+up,b+up,.137f,style?Brass:Stone);
            for(int k=1;k<4;k++){
                V bar=mixLinear(a,b,k/4.f);
                rod(bar,bar+up,style==2?.044f:.077f,style==2?Brass:Stone,6);
            }
            if(!style)beam(a+up+Y*.074f,b+up+Y*.074f,.145f,Snow,Y,.078f);
            else{
                V left=a+up*.53f,right=b+up*.53f,mid=(a+b)*.5f+up*.53f;
                for(float s:signs){
                    V top=mid+up*(s*.373f);
                    beam(left,top,.048f,Brass);
                    beam(right,top,.048f,Brass);
                }
            }
        }else for(float y:{.531f,.973f}){
            V h=up*y;
            if(style==1)rod(a+h,b+h,.067f,Trunk,6);
            else cord(a+h,a*.691f+b*.309f+h*.77f,b*.691f+a*.309f+h*.77f,b+h,.043f,Weave,6,4);
        }
    }
    for(int j=0;j<count;j++)if(posts[j]){
        V p=hub+az(j*T/count)*radius;
        bool end=!posts[(j+count-1)%count]||!posts[(j+1)%count];
        if((style==0||style==2)&&(end||j%5==0))stoneLight(p);
        else{
            join(p,Y,height+.238f,.119f,stone);
            if(style==0)orb(p+Y*(height+.24f),{.19f,.106f,.19f},Snow,6);
            if((style==1||style==3)&&end)lantern(p+Y*(height+.53f),.968f);
        }
    }
}
}

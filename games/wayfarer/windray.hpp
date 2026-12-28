#pragma once
#include "windwork.hpp"

namespace windfigures::kite {
// Two silk planes stretched between a laminated bamboo leading edge and
// the springy trailing line. Each triangular panel has its own camber.
inline V mantle(float s,float u,float v){
    float tip=sq(sq(u));
    float x=2.594f-2.02f*u-1.922f*tip*tip;
    float chord=(5.657f-2.086f*sinf(u*Pi))*(1-sq(tip));
    float height=.53f*(1-u)+2.27f*sq(tip)-.42f*sinf(Pi*u);
    float volume=(.571f-.326f*u)*sinf(Pi*v);
    float flare=(.023f+.167f*u)*sinf(Pi*2*v);
    float pitch=(.91f-u*.523f)*v;
    return {x-chord*v,height+volume+flare-pitch*(1-sq(tip)),s*(.14f+6.881f*u+.085f*sinf(v*Pi))};
}
inline void plane(float s){
    Scope wing({},s>0?156:157);
    constexpr int span=8,chord=5;
    int colors[]={Prussian,WindSilk,PastelSky,StarSilk,WindSilk,Hyacinth,Prussian,PastelSky};
    auto panel=[&](int i,int j,bool second){
        bool reverse=(i+j)%2;
        int dye=colors[(i*2+j*3+second+reverse*2)%8];
        if(j==0&&!second)dye=Prussian;
        if(j==4&&second)dye=((i+1)%3)?Hyacinth:StarSilk;
        auto tile=[&](float x,float y){
            float u=second?1-x:x;
            float v=second?1-(1-x)*y:(1-x)*y;
            if(reverse)u=1-u;
            auto p=mantle(s,(i+u)/span,(j+v)/chord);
            return p+Y*(x*(1-x)*y*(1-y)*.647f);
        };
        patch(4,4,tile,dye,.91f+.188f*cosf(i*1.11f+j*.704f+second*2.7f));
    };
    for(int i=0;i<span;i++)for(int j=0;j<chord;j++){
        panel(i,j,false);panel(i,j,true);
        wire(5,[&](float t){
            float u=(i+j)%2?t:1-t;
            return mantle(s,(i+u)/span,(j+t)/chord);
        },.0123f,GoldLeaf,1.037f,4);
    }
    for(int i=0;i<span;i++){
        wire(21,[&](float t){return mantle(s,i/float(span),t);},i%2?.023f:.034f,SunBrass,1,5);
        if(i%2==0)for(int j=1;j<chord;j+=2)
            ball(mantle(s,i/float(span),j/float(chord)),.053f,ArcGem,7);
    }
    for(int j=0;j<=chord;j++){
        bool rim=j==0||j==chord;
        wire(36,[&](float t){return mantle(s,t,j/float(chord));},rim?.069f:.018f,rim?SunBrass:GoldLeaf,1,5);
        if(rim)wire(33,[&](float t){return mantle(s,t,j/float(chord))+Y*.051f;},.028f,GoldLeaf,1.09f,5);
    }
    for(float y:{.023f,.954f})
        wire(36,[&](float t){return mantle(s,t,y);},.011f,GoldLeaf,1.1f,4);
    ball(mantle(s,1,0),.103f,ArcGem,8);
}
inline void streamer(float s){
    Scope tail({},158);
    auto furl=[=](float t,float v){
        float a=t*9.48f+.74f*s;
        float z=s*(.189f+1.383f*t)+.621f*sinf(t*8.72f+.39f);
        float wave=-.583f-.38f*t+.461f*sinf(a)+.213f*s;
        V p{-2.08f-7.387f*t,wave,z};
        float twist=.768f*cosf(t*6.89f+1.47f*s);
        return p+(Y*cosf(twist)+Z*sinf(twist))*((.53f+.32f*sinf(t*7.67f))*(v-.5f))
               +X*(t*t*t*.834f*fabsf(v-.5f));
    };
    int swatch[]={Prussian,WindSilk,PastelSky,Hyacinth,StarSilk};
    for(int i=0;i<13;i++){
        for(int k=0;k<2;k++){
            patch(4,4,[&](float u,float v){
                return furl((i+v)/13.f,k?1-(1-v)*u:v*u);
            },swatch[(i+2*k)%5],1.026f);
        }
        wire(7,[&](float u){return furl((i+u)/13.f,u);},.011f,GoldLeaf,1,4);
    }
    for(float v:{0.f,1.f})wire(44,[&](float t){return furl(t,v);},.017f,SunBrass,1,4);
}
inline void ray(){
    Scope hull({},body);
    egg({-3.272f,-.355f,0},{2.89f,.462f,0},.898f,.66f,Prussian,26);
    egg({-2.381f,-.578f,0},{2.717f,.284f,0},.812f,.418f,StarSilk,24);
    for(float s:signs){
        plane(s);streamer(s);
        V eye{1.753f,.107f,s*.723f},axis=norm(V{.126f,-.307f,s});
        disc(eye,axis,.38f,.129f,ClockBronze,22);
        disc(eye+axis*.069f,axis,.308f,.12f,Prussian,22);
        torus(eye+axis*.139f,axis,.327f,.061f,GoldLeaf,25,6);
        ball(eye+axis*.136f,.178f,AzureJewel,12);
        ball(eye+axis*.273f,.075f,ArcGem,10);
        V horn{2.401f,.34f,s*.61f};
        auto whisker=[&](float t){
            return cubic(horn,horn+V{1.21f,-.33f,s*.896f},horn+V{.431f,-1.731f,s*1.87f},horn+V{-.856f,-1.587f,s*1.42f},t);
        };
        strand(24,7,whisker,[](float t){return .081f+.127f*sinf(Pi*t)-.068f*t;},SunBrass);
        wire(21,[&](float t){return whisker(t)+Y*(.061f+.114f*sinf(Pi*t));},.028f,GoldLeaf);
        ball(whisker(1),.101f,ArcGem,9);
        V pin{-.947f,-.29f,s*.846f};
        gear(pin,axis,.558f,12);
        auto thread=[&](float t){
            return cubic(pin,pin+V{-.36f,-1.277f,s*.46f},pin+V{-3.711f,-1.43f,s*.54f},pin+V{-5.328f,-1.84f,s*2.32f},t);
        };
        wire(27,thread,.023f,GoldLeaf);
        for(int i=1;i<=7;i++){
            V gem=thread(i/7.f);
            ball(gem,.046f+(i%3)*.014f,i%2?SunBrass:ArcGem,7);
        }
    }
    wire(19,[](float u){return mantle(1,0,u)-Z*.14f+Y*.067f;},.104f,SunBrass);
    Scope tail({},159);
    auto string=[](float u){return cubic({-2.12f,-.36f,0},{-3.93f,-1.81f,.81f},{-4.69f,-.027f,-1.681f},{-6.51f,-2.39f,.87f},u);};
    wire(23,string,.034f,GoldLeaf);
    for(int i=1;i<6;i++)ball(string(i*.196f),.076f,ArcGem,7);
}
}

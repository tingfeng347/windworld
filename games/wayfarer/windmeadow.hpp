#pragma once
#include "wilds.hpp"
#include "bellsouk.hpp"
#include "flourmill.hpp"
namespace wilds::meadow {
inline float rimDistance(float x,float z){
    return 58.92f+1.86f*sinf(x*.134f+z*.074f)+3.06f*noise2(x*.136f,z*.093f)-hypotf(x,z);
}
inline float hillside(float x,float z){
    float distance=rimDistance(x,z);
    float knoll=8.48f+2.12f*cosf(x*.101f-z*.061f)+3.61f*noise2(x*.052f,z*.048f);
    float t=knoll+2.631f*cosf(z*.053f+.077f*x)+4.91f*bell((x-25)*.065f)*bell((z+14)*.069f);
    float plateau=1-ease(4.2f,13.f,hypotf(x-3,z+3));
    t=mixLinear(t,11.38f,plateau);
    t+=.102f*(noise2(x*.399f,z*.376f)-.5f);
    return mixLinear(t,-42.8f-5.46f*noise2(x*.291f,z*.354f),ease(-.123,4.93,-distance));
}
inline void layout(){
    land(Grass,Deck,-53,hillside,[](float x,float z,float){return rimDistance(x,z)>1.62f;});
    water=Cloud;rock=Reef;miller::layout();
    stop(-9,44,"山风小路");
    viewfinder(-9,25,"金盏坡","将起飞的夏天",at(3,-3,13.84),12.63,
        "缆绳绷直了好几回。最后一只野蜂终于飞出吊篮，这才可以起飞。");
    stop(3,7,"系缆场");stop(-11,4,"风向标");stop(-15,-13,"苇草径");
    viewfinder(-28,13,"虞美人径","蔷薇拱门",at(-29,-8,4.61),6.31,
        "攀上石头的蔷薇爬得很慢。守门的人在藤边画了十七道刻痕。");
    stop(-34,34,"花笺坪");stop(-48,8,"白绒坡");stop(-51,-14,"飞花崖");
    stop(-29,-25,"旧门北");stop(-18,-47,"邮差石台");stop(6,-38,"风车道口");
    stop(3,-15,"曳绳桩");stop(28,-39,"磨坊后山");stop(42,-23,"云海之上");
    viewfinder(22,7,"蒲公英坡","白帆风磨",at(26,-11.47f,13.76),14.94,
        "四片帆上各补过一块布。转起来时，那些针脚就连成了一个圈。");
    stop(46,5,"麦浪崖");stop(33,32,"露珠坡");stop(8,41,"黄花渡");stop(15,25,"木围场");
    path(0,1,{{-13,0,33}});path(0,6,{{-22,0,43}});path(0,18,{{-2,0,49}});
    path(1,6,{{-21,0,24}});path(1,5);path(1,2,{{1,0,18}});path(1,19,{{2,0,31}});
    path(2,3);path(2,15,{{9,0,12}});path(2,12,{{-3,0,1},{-4,0,-7}});path(2,19,{{12,0,15}});
    path(3,5);path(3,4);path(4,9);path(4,12);path(4,10,{{-9,0,-31}});
    path(5,6);path(5,7);path(5,9,{{-29,0,-8}});
    path(6,7,{{-44,0,25}});path(7,8);path(8,9);path(9,10,{{-32,0,-36}});
    path(10,11);path(11,12);path(11,13);path(12,13,{{16,0,-24}});path(12,15,{{12,0,-7}});
    path(13,14);path(14,15,{{39,0,-10}});path(14,16,{{50,0,-7}});
    path(15,16);path(15,19);path(16,17);path(17,18,{{23,0,43}});path(17,19);path(18,19);miller::linkUp();
}


// Each gore's seams take the load from the woven gondola. A changing
// panel boundary creates diamonds that are part of the envelope mesh.
inline void balloon(V start){
    Scope frame(move(start),19);
    constexpr int panels=20;
    auto envelope=[](float section,float v){
        float f=v*Pi*1.062f-.257f;
        float r=8.32f*powf(std::max(.001f,sinf(.304f+v*2.83f)),.667f)*(.659f+.391f*ease(0,.62,v));
        float puff=1.016f-.0312f*cosf(T*section);
        float h=5.59f+16.98f*(.49f*v+.51f*(sinf((v-.5f)*Pi)*.5f+.5f));
        return Y*h+az(section*T/panels)*(puff*r+.124f*sinf(f));
    };
    for(int k=0;k<panels;k++){
        float tint=rnd(.88,1.047);
        for(int c=0;c<5;c++){
            auto cloth=[&](float u,float v){
                float dent=(1-abs(u*2-1))*(k%2?1:-1);
                auto cut=[&](int n){
                    float rises[]={0.f,.238f,.387f,.671f,.773f,1.f};
                    return rises[n]+((n>0&&n<5)?dent*(n<3?.073f:-.074f):0);
                };
                return envelope(k+u,mixLinear(cut(c),cut(c+1),v));
            };
            int color=Porcelain;
            if(c==1||c==3)color=k%2?Vermilion:Marigold;
            if(c==2)color=k%2?Linen:CanvasSail;
            if(c==0||c==4)color=k%2?Marigold:Lacquer;
            patch(8,c==2?14:8,cloth,color,tint);
        }
        strand(50,5,[&](float v){return envelope(k,v);},[](float){return .042f;},Stitch);
        for(float v:{.022f,.077f,.864f,.927f}){
            strand(11,4,[&](float u){return envelope(k+u,v);},[](float){return .061f;},Braiding);
        }
        V d=az(k*T/panels);
        if(k%2==0){
            V point=Y*1.369+d*1.54;
            rod(point,envelope(k,0),.052,Braiding,6);
            rod(point,envelope(k,.238),.044,Bark,5);
            rod(point-Y*1.47,point,.072,Timber,6);
        }
    }
    for(float v:{5.48f,5.84f})torus(Y*v,Y,2.461,.118,Brass,34,7);
    orb(Y*22.553,{.582,.281,.582},Brass,14);
    disc(Y*22.673,Y,.39,.16,Timber,17);
    // Woven willow basket, crossed base straps and a brass burner frame.
    disc(Y*.023,Y,1.411,.39,Bark,20);
    for(int i=0;i<14;i++){
        float t=i/14.f;
        rim(Y*(.184+t*1.238),Y,1.472+t*.123,.183,.089,i%2?Timber:Weave,30);
    }
    torus(Y*1.437,Y,1.583,.107,Leather,38,7);
    disc(Y*1.928,Y,.511,.382,Brass,13);
    for(int i=0;i<10;i++){
        V d=az(i*T/10);
        V mount=d*1.47+Y*1.39;
        rod(mount,d*.51+Y*1.93,.048,Brass,5);
        if(i%2==0){
            lantern(d*1.86+Y*.987,.731);
            rod(mount+Y*.733,d*1.91+Y*1.17,.044,Braiding,5);
        }
    }
    for(int k=0;k<7;k++){
        float h=rnd(.472,1.14);
        rod(Y*2.076+az(k*2.4)*.236,Y*(2.07+h),.144,k%2?Light:Wick,6,1,.011);
    }
}
inline void moorings(){
    V p=at(3,-3);balloon(p);
    for(int k=0;k<8;k++){
        V d=az(T*k/8+.393);
        V q=at(p+d*4.17);
        rod(q-Y*.37,q+Y*1.17,.143,Timber,8);
        disc(q+Y*1.09,Y,.157,.157,Brass,8);
        V edge=p+d*1.453+Y*1.39;
        cord(q+Y*.96,q-d*.742+Y*.768,edge+d*.876-Y*.39,edge,.044,Weave,16,5);
    }
}
inline void oldArch(){
    V p=at(-29,-8);
    Scope gate(move(p));
    for(float s:signs){
        V a=X*4.43*s;
        for(int i=-6;i<10;i++){
            box(a+Y*i*.523,{2.16f+rnd(-.168,.228),.507,2.84},i%3?Chalk:Steps,rnd(.743,1.048));
        }
        for(float h:{.033f,4.987f})box(a+Y*h,{2.542,.58,3.17},Chalk,.88);
        for(float t:signs)lantern(a+Y*3.819+Z*t*1.438,1.53);
    }
    for(int j=0;j<29;j++){
        float angle=(j+.5f)*Pi/29;
        V d=radial(angle);
        V u=Y*5.167+d*4.389;
        box(u,{.444,1.856,2.603},j%3?Chalk:Steps,rnd(.712,1.14),cross(d,Z),d,Z);
        if(j%2==0)box(u+d*.86,{.406,.316,2.821},Moss,.81,cross(d,Z),d,Z);
        if(j%3==1)for(float s:signs)box(u+Z*1.316*s,{.131,.376,.137},Lapis,.928,cross(d,Z),d,Z);
        scatter(Thicket,u+d*.893,j,.762,.572);
        scatter(PoppyPatch,u+Z*.836+d*.92,j,.95,1.31);
        if(j%6==1)bazaar::blossoms(u+Z*1.413,rnd(1.23,3.878),0);
        if(j%5==1)scatter(HangingLeaf,u-Z*1.337,j*.282,.582,.572);
    }
    for(float s:signs){
        V post=X*4.387*s;
        strand(39,6,[&](float t){
            return post+az(t*17)*1.742+Y*(8.314*t-1);
        },[](float t){return .176f-.087f*t;},Bark);
    }
}
inline void paddock(V a,V b){
    int n=std::max(1,int(ceil(distance2D(a,b)/2.731f)));
    V prev;
    for(int i=0;i<=n;i++){
        V p=at(mixLinear(a,b,float(i)/n));
        float h=rnd(1.09,1.419);
        box(p+Y*(h*.5-.217),{.184,h+.434f,.201},Timber,.798);
        if(i)for(float v:{.367f,.856f})beam(p+Y*v,prev+Y*v,.143,Timber);
        if(i%5==0)lantern(p+Y*(h+.093),.631);
        prev=p;
    }
}
inline void weathercock(V p,float h){
    rod(p-Y*.47,p+Y*h,.157,Bark,8,.842,.118);
    ball(p+Y*h,.244,Brass,10);
    V top=p+Y*(h-.48);
    for(int i=0;i<8;i++){
        float t=i*.125f;
        float r=.49f-t*.283f;
        auto ring=[&](float a,float v){
            float s=t+v*.125f;
            return top+V{3.14f*s,-s*.51f-.46f,0}+V{0,sinf(a*T),cosf(a*T)}*(r-.044f*v);
        };
        patch(14,4,ring,i%2?Linen:Vermilion);
    }
    for(float v:signs)rod(top,top-Y*.46+Z*v*.49,.021,Braiding,5);
}


inline void countryside(){
    oldArch();moorings();
    miller::build();
    skyport::mill(at(-1,-47,-.92),.794);
    weathercock(at(-14,8),4.53);weathercock(at(8,3),6.1);
    weathercock(at(48,-16),5.14);
    paddock(at(-6,37),at(2,33));paddock(at(-20,31),at(-28,36));
    paddock(at(-16,16),at(-12,11));paddock(at(-3,24),at(4,20));
    paddock(at(18,-1),at(21,-12));paddock(at(23,20),at(33,23));
    paddock(at(-36,-14),at(-41,-17));paddock(at(14,-31),at(18,-30));
    for(int j=0;j<103;j++){
        float a=T*j/103;
        V p=az(a)*rnd(51,59.65);
        float r=rnd(1.06,2.86);
        p=at(p);
        if(nearest(p)<r+.82||p.y<3)continue;
        scatter(VioletRock,p-Y*.639,a,r,r*1.2);solid(p,.974*r);
        for(int k=0;k<5;k++){
            V a=at(p+az(k*2.41)*r);
            float w=rnd(.542,1.316);
            scatter(Thicket,a,k,w,w*.61,rnd(.812,1.18));
        }
    }
    bakeObstacles();
}
inline void meadows(){
    // Plant curved swaths rather than a uniform carpet. Four different
    // ground-cover meshes share the same world-space gusts.
    for(int k=0;k<33114;k++){
        float x=rnd(-59,59),z=rnd(-59,59);
        if(rimDistance(x,z)<1.1||hypotf(x-3,z+3)<4.59)continue;
        V p=at(x,z);
        float strip=z*.073f+.131f*sinf(.267f*x)+.547f*cosf(x*.084f+z*.086f);
        strip+=.34f*noise2(.086f*x,.132f*z)+rnd(-.051f,.051f);
        int band=int(floorf(strip*5+51))%9;
        float density=.351f+.859f*noise2(x*.143f,z*.139f);
        float wear=beaten(x,z);
        if(shelter.contains(p,.64f)||wear>.67||rnd()<wear*.93)continue;
        float r=rnd(.676,1.262)*(1-.512f*wear);
        int m=band==1||band==2?1:band==3||band==7?2:band==5?3:0;
        if(rnd()>=density)m=0;
        Species species=m==1?PoppyPatch:m==2?GoldPatch:m==3?PearlPatch:Grasses;
        float h=m==1?1.02f:m==3?1.17f:m==2?.878f:1.04f;
        scatter(species,p,rnd(0,T),r,h*r*rnd(.716,1.244),rnd(.77,1.18));
    }
    for(int k=0;k<376;k++){
        V p=at(rnd(-56,56),rnd(-56,56));
        if(shelter.contains(p,.791f)||rimDistance(p.x,p.z)<2||beaten(p.x,p.z)>.26||distance2D(p,at(3,-3))<4.9)continue;
        float r=rnd(.71,1.21);
        scatter(k%3?BellFlower:Bracken,p,k*1.219,r,r*.832);
    }
}
inline void skyline(){
    Scope distant({},126);
    for(int k=0;k<44;k++){
        float a=k*2.3921;
        float w=rnd(5.3,14.31);
        V p=az(a)*rnd(102,186)+Y*rnd(-11,32);
        crag(p-Y*w*2.1,w*.182,w*2.1,Shard,5.13,12,.273,.923);
        for(int j=0;j<10;j++){
            V q=p+az(T*j/10)*(.646*w)-Y*rnd(.13,1.436);
            scatter(ShardModel,q,k*2.1,w*.223,w*.359,.912);
            scatter(Thicket,q+Y*1.096,k+j*2.32,w*.193,w*.19);
        }
        disc(p,Y,w,.581,Grass,19);
        if(k%6==1)skyport::mill(p,.614);
        if(k%13==0)skyport::beacon(p);
    }
}
inline void build(){
    layout();markGrain();countryside();finishFloor();skin(-42);meadows();skyline();
}
}

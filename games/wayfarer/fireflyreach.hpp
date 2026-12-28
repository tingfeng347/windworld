#pragma once
#include "parterre.hpp"
#include "sporehouse.hpp"

namespace parterre::grove {
inline void pendant(V p,float drop,float size,bool cold=false){
    rod(p,p-Y*drop,.026f,Weave,5);
    auto tag=spin(p-Y*drop,1.46f+size*.837f,Z,WindChime);
    Scope swing(move(p-Y*drop)*Frame{X*size,Y*size,Z*size},tag);
    auto bottom=Y*(-.813f);
    egg(O,bottom,.267f,.267f,cold?Glow:Spore,10,1.031f);
    for(int i=0;i<5;i++){
        V v=az(i*T/5);
        cord(O,v*.431f-Y*.23f,v*.335f-Y*.572f,bottom,.017f,Brass,9,4);
    }
    torus(-Y*.333f,Y,.267f,.024f,GoldLeaf,12,4);
    ball(-Y*.858f,.069f,Brass,7);
    rod(bottom,-Y*1.064f,.016f,Weave,5);
    ball(-Y*1.097f,.041f,cold?Glow:Light,6);
}
inline void planter(V a,int number,float size){
    for(int j=0;j<number;j++){
        V d=az(j*2.4f),q=a+d*(.44f*size);
        blade(a,q+Y*(.491f*size),cross(Y,d)*.173f*size,.108f*size,j%2?Fern:Sprig);
        if(j%3==0){
            float h=rnd(.79f,1.2f)*size;
            V b=a+d*size*.47f+Y*h;
            cord(a,a+Y*.58f*size,b-d*.11f-Y*.38f,b,.032f,Sedge,8,4);
            scatter(WaterLily,b,j*2.184f,.351f*size,.521f*size);
        }
    }
}
inline void runnel(int site,float angle,bool tall){
    V p=rimPoint(site,angle,1.62f),d=dir(angle),along=cross(Y,d);
    float r=tall?1.86f:1.694f;
    disc(p-Y*.117f,Y,r,.327f,Pool,22);
    for(int k=0;k<10;k++){
        V a=p+az(k*T/10)*(r*.83f);
        scatter(ForestRock,a,k,.404f,rnd(.18f,.456f));
        if(k%2==0)scatter(Reed,a,k,.73f,rnd(.62f,1.09f));
    }
    for(int i=0;i<4;i++){
        V a=p+az(i*1.513f)*(.311f+.153f*i)+Y*.106f;
        scatter(LilyPad,a,i,.44f,.49f);
        if(i<2)scatter(WaterLily,a+Y*.073f,i,.739f,.86f);
    }
    for(int i=-1;i<=1;i++){
        V stem=p+d*.843f+along*(i*.819f);
        float h=tall?3.981f+.619f*i*i:1.878f-.861f*i;
        V end=stem+Y*h+along*.283f*i;
        cord(stem,stem+Y*.649f,end+d*.61f-Y*.643f,end,.072f,Grove,10,5);
        scatter(LilyPad,end,i,tall?1.481f:.934f,.93f);
        scatter(WaterLily,end+Y*.091f,i,1.34f,1.18f);
        illuminate(end+Y*.214f,2.28f);
        if(tall&&i)pendant(end-along*(i*.617f),.22f,.89f,true);
    }
    // A broken stone lip spills into the basin, then tips over the cliff.
    V top=p+d*1.846f+Y*.116f;
    for(int i=-6;i<=6;i++){
        V q=top+along*(i*.157f),end=q+d*(1.184f+.163f*sinf(i*1.641f));
        end.y=sea+.14f;
        cord(q,q+d*.619f+Y*.071f,end-Y*.016f+d*.135f+Y*2.f,end,.119f,i%3?Pool:Falls,13,5,.867f,.149f);
        scatter(LilyPad,end+d*.831f,i,.58f,.81f);
    }
}
// A sprung pergola in the long axis of the footpath. Each lamp is hung
// off the haunch of a branch so visitors can look straight up through it.
inline void pergola(){
    V p=center(26);
    Scope seat(move(p));
    auto archAt=[](int n,float t){
        V left=dir(80+21*n)*4.68f,right=dir(-151-14*n)*4.58f;
        float f=.5f-.5f*cosf(Pi*t);
        return mixLinear(left,right,f)+Y*(5.83f*std::max(0.f,sinf(t*Pi)));
    };
    for(int i=-1;i<=1;i++){
        auto arch=[=](float t){return archAt(i,t);};
        windfigures::wire(23,arch,.149f,Trunk,.93f,8);
        windfigures::wire(27,[&](float t){
            return arch(t)+V{.163f*sinf(t*39),-.061f,.191f*cosf(t*39)};
        },.062f,Grove);
        for(float t:{.0f,1.f})block(arch(t),.183f);
        for(int j=0;j<9;j++){
            float u=.209f+.071f*j;
            V a=arch(u);
            scatter(HangingLeaf,a,(i+j)*.624f,.637f,.56f);
            if(j%2==1){
                pendant(a,rnd(.44f,.96f),.7f+.13f*cosf(j*1.41f),j==1);
                illuminate(a-Y*1.13f,1.77f);
            }
            scatter(WaterLily,a+Y*.121f,j,.682f,.782f);
            if(i<1)rod(a,archAt(i+1,u),.059f,Timber,6);
        }
    }
}
// A small round shelter. The rail opens in the direction of the road,
// and the outer wall is made of high windows with overlapping shutters.
inline void bower(V p,float angle,bool leafy,bool loft){
    Scope room(move(p)*turn(Y,angle));
    float r=loft?2.44f:2.86f,h=leafy?4.01f:3.792f;
    int n=10;
    auto dir=[&](int i){return az((i+.5f)*T/n);};
    auto rib=[&](int i,float t){
        return dir(i)*(r*1.14f*cosf(1.41f*t))+Y*(h+2.327f*sinf(1.41f*t));
    };
    for(int i=0;i<n;i++){
        V a=dir(i)*r,b=dir(i+1)*r;
        if(i!=0&&i!=9){
            join(a,Y,h,.122f,Bark);
            block(a,.119f);
            beam(a+Y*.81f,b+Y*.81f,.122f,Timber);
            beam(a+Y*.31f,b+Y*.31f,.084f,Trunk);
            if(i!=8){
                for(float f:{.25f,.74f}){
                    V foot=mixLinear(a,b,f);
                    rod(foot,foot+Y*.817f,.041f,Brass,6);
                }
            }
        }
        beam(a+Y*h,b+Y*h,.182f,Timber);
        auto roof=[&](float u,float v){
            V outer=mixLinear(rib(i,v),rib(i+1,v),u);
            float scallop=sinf(Pi*u)*(.162f+.087f*cosf(3*v*Pi))*(1-v);
            return outer+Y*scallop;
        };
        if(leafy||i%3){
            patch(5,9,roof,leafy?(i%2?Grove:Fern):(i%2?TealSilk:GlazeGreen),.922f-.083f*(i%3));
        }
        windfigures::wire(10,[&](float t){return rib(i,t);},.062f,leafy?Trunk:Brass,1,6);
        if(i%2==0){
            V c=(a+b)*.45f+Y*h;
            pendant(c,.308f,.944f,!leafy);
            illuminate(c-Y*.718f,leafy?2.69f:-1.548f);
            scatter(HangingLeaf,rib(i,0),i*.657f,.86f,.77f);
        }
        if(leafy&&i>=2&&i<7){
            V v=norm(a+b),e=norm(b-a),at=(a+b)*.5f;
            float w=len(a-b)*.488f;
            for(float y:{.146f,.46f,.77f,3.24f,3.52f,3.81f}){
                box(at+Y*y,{2*w,.281f,.192f},y>.89f?Trunk:Bark,1,e,Y,v);
            }
            for(int k=-1;k<=1;k++){
                V edge=at+e*(w*k*.896f);
                beam(edge+Y*.882f,edge+Y*3.217f,.047f,Brass);
            }
            V eye=at+Y*2.061f;
            torus(eye,v,.682f,.067f,Brass,19,6);
            if(i%2==1)lantern(eye,.86f);
        }
        if(!leafy&&i>=2&&i<8&&i%2==0)
            sporehouse::growPots(a*.841f,float(i),.791f);
    }
    V top=Y*(h+2.369f);
    disc(top,Y,.573f,.179f,Brass,14);
    scatter(WaterLily,top+Y*.073f,0,1.697f,1.846f);
    if(leafy){
        for(int k=0;k<5;k++){
            float a=k*1.317f;
            scatter(Thicket,top+az(a)*.693f+Y*.317f,a,1.774f,.672f);
        }
    }
}
inline void trunk(V p,float r,float h){
    V root{p.x,sea-1,p.z},ledge=p-Y*.648f;
    rod(root,ledge,r*1.12f,Trunk,11,.839f,r*.892f);
    for(int i=0;i<7;i++){
        auto v=az(i*T/7);
        V tip=ledge+v*h;
        cord(root+v*r,ledge+v*.28f-Y*8,tip-Y*.422f,tip,r*.188f,Bark,9,6,.93f,.167f);
        scatter(HangingLeaf,tip,i,.629f,.637f);
    }
}
inline void decorate(){
    runnel(24,34,false);runnel(25,-144,true);
    pergola();
    for(int id:{27,29}){
        V house=rimPoint(id,id==27?77:1,2.8f),d=center(id)-house;
        bower(house,atan2f(d.x,d.z),true,true);
        trunk(house,1.511f,2.57f);
        for(int j=0;j<4;j++){
            V p=house+az(T*j/4)*2.74f;
            scatter(Thicket,p+Y*5.012f,j,1.836f,.974f);
        }
    }
    for(int i=0;i<2;i++){
        V q=deck(i),d=center(28)-q;
        trunk(q,1.818f,3.19f);
        bower(q,atan2f(d.x,d.z),i==0,false);
    }
    trunk(center(28),3.89f,7.86f);
    for(int i=24;i<30;i++){
        for(int k=0;k<19;k++){
            float degrees=k*360.f/19;
            V q=rimPoint(i,degrees,.332f);
            if(!room(q,.421f))continue;
            scatter(Bracken,q,k,.763f,.82f);
            if(k%3==1)planter(q,7,.843f);
            if(k%3==0&&i>=27){
                V a=q+dir(degrees)*.934f;
                cord(q-Y*.173f,a,a+Y*1.71f,a+Y*2.64f-dir(degrees)*.47f,.086f,Trunk,12,5,.83f,.057f);
                pendant(a+Y*2.64f-dir(degrees)*.47f,.373f,.84f,k%2);
            }
        }
        border(i,1);
    }
}
}

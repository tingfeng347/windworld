#pragma once
#include "terrain.hpp"

namespace forest {
void treeBase(V p,float r,float h,bool distant,bool crownOnMap=false){
    int treeLayer=joint;
    const float seed=dot(p,{.131,.75,.078});
    auto stem=[&](float u,float v){
        float a=T*u+v*.76f;
        V d=az(a);
        float swell=1+.061f*sinf(8*a+seed)+.028f*cosf(16*a-.39f*v);
        float factor=(1-.36f*v)*swell;
        float groove=.047f*(noise2(a*6,2*v)-.5f);
        V lean=V{.095f*sinf(6*v+seed),0,.084f*cosf(4*v-seed)}*r*v;
        return p+Y*(v*h)+d*r*(factor+groove)+lean;
    };
    patch(distant?13:38,distant?6:21,stem,Trunk,distant?.74f:1,1,true);
    if(!distant)for(int i=0;i<13;i++){
        V d=az(T*i/13+seed);
        V start=p+d*r*.83;
        V end=p+d*r*1.66-Y*.29;
        V exit=p+d*r*.59+Y*(r*2.1);
        if(nearest(end,false)<.91f||nearest(start,false)<.67f)continue;
        cord(end,end+Y*1.36,start+Y*r*.19,exit,r*.077,Trunk,9,6,.82,r*.273);
        scatter(ForestRock,end,i,r*.63,r*.61,.72);
    }
    Scope canopy({},126);
    for(int i=0;i<(distant?4:8);i++){
        V d=az(i*2.4f+seed);
        float hi=h*(.74f+.24f*noise2(seed*3,i+.35f));
        V start=p+Y*hi;
        V end=start+d*r*(1.78f+.73f*noise2(i,seed))+Y*r*.84;
        V fork=mixLinear(start,end,.66)+Y*r*.38;
        cord(start,start+d*r*.71-Y*.42,fork,end,.34*r,Trunk,6,6,.81,.091*r);
        scatter(Thicket,end,seed+i,r*1.73f,r*1.47f,.84);
        if(i%3==1)scatter(HangingLeaf,end,seed+i,r*.86f,distant?1.4f:2.04f);
    }
    Scope crown({},crownOnMap?treeLayer:126);
    scatter(Thicket,p+Y*h,.03+seed,r*1.43,r*1.39);
}
// The high walkways open into a second valley to the southeast.
float groveValley(V d){return ease(.18,.51,d.x)*ease(.09,.42,d.z);}
void forestBasin(){
    Scope basin({},126);
    patch(192,19,[](float u,float v){
        V d=az(u*T);
        float radius=77+104*v+groveValley(d)*39.f*(1-v);
        V p=d*radius;
        float k=noise2(p.x*.056,p.z*.067)+noise2(.2*p.x,.26*p.z)*.24f;
        p.y=-9+ease(79,106,radius)*(11+24*k)+ease(103,164,radius)*(16+33*k);
        return p;
    },Grove,.61,1,true);
    for(int i=0;i<166;i++){
        V p=az(i*2.39f)*(83.f+12.f*noise2(1.7f*i,4.8f));
        p+=az(i*2.39f)*(groveValley(az(i*2.39f))*39.f);
        float height=6+23*noise2(i,7.2);
        scatter(Thicket,p+Y*height,i,7.3,6.5,.72);
    }
}
void window(V p,V normal,float r){
    V across=norm(cross(Y,normal));
    disc(p,normal,r*1.129,.263,Bark,18);
    disc(p+normal*.114,normal,r,.171,Light,18);
    torus(p+normal*.224,normal,r,.093,Timber,19,5);
    for(int i=-1;i<=1;i++){
        V q=p+normal*.218+across*(r*i*.45f);
        float span=r*(1-.121f*abs(i));
        beam(q-Y*span,q+Y*span,.061,Ash);
    }
    beam(p+normal*.232-across*r,p+normal*.232+across*r,.071,Leather);
    beam(p-Y*(r+.036f)-across*r,p-Y*(r+.036f)+across*r,.116,Timber,Y,.113);
}
void eaves(){
    for(int i=-7;i<=7;i++){
        float x=i*.543f;
        auto high=[&](float x,float v){
            float h=4.74f-fabsf(x)*.347f-.77f*v+.234f*v*v;
            return V{x,h,.033f+v*2};
        };
        int m=i%2?Grove:Moss;
        for(int j=0;j<4;j++){
            V a=high(x-.285f,j*.25f),b=high(x+.283f,j*.25f);
            V c=high(x+.283f,(j+1)*.25f),d=high(x-.285f,(j+1)*.25f);
            ribbon(a,b,c,d,m,.78+.038*j);
            if(j==3){
                beam(c,d,.17,Bark);
                filament(c+Y*.11,d+Y*.11,.04,Brass);
            }
            if(i%2==0)beam(a-Y*.104,d-Y*.104,.077,Timber);
        }
    }
    for(float s:signs){
        V post=X*s*2.24+Z*1.7;
        rod(post,post+Y*3.5,.126,Timber,8);
        disc(post+Y*.39,Y,.182,.135,Brass,8);
        beam(post+Y*2.35,post+Y*3.63-X*s*.99,.108,Timber);
        lantern(post+Y*2.39+X*s*.27,.83);
    }
    box({0,2.64,.211},{2.44,.166,.13},Bark);
    for(int i=0;i<5;i++){
        float h=1.07+i*.263;
        box({0,h,.221},{2.41,.053,.128},Bark);
    }
}
void garden(){
    for(int k:{4,13,19,21,22}){
        auto& s=sites[k];
        for(int j=0;j<28;j++){
            V a=s.p+az(T*j/28)*(s.radius-.18);
            V b=s.p+az(T*(j+1)/28)*(s.radius-.18);
            if(!clearAt(a,.082)||!clearAt(b,.082))continue;
            rod(a,a+Y*1.06,.119,Bark,6,.82,.08);
            beam(a+Y*.91,b+Y*.91,.132,Timber);
            filament(a+Y*.51,b+Y*.51,.035,Weave);
            scatter(HangingLeaf,a-Y*.06,j,.61,.73);
            if(j%4==0)lantern(a+Y*1.24,.8);
        }
    }
    // An open shade house grown out of bent branches above the spore beds.
    for(int i=0;i<11;i++){
        V p=center(7)+az(T*i/11)*6.63;
        if(!clearAt(p,.41))continue;
        V tip=center(7)+Y*7.68;
        cord(p,p+Y*6,tip+az(T*i/11)*4.65,tip,.159,Trunk,12,5,.92,.058);
        scatter(Thicket,mixLinear(tip,p,.27)+Y*1.51,i,2.73,1.517);
        lantern(p+Y*4.22,.73);
    }
    for(int i=0;i<26;i++){
        V p=center(18)+az(T*i/26)*6.56;
        if(!clearAt(p,.25))continue;
        scatter(Bracken,p,i,1.42,1.36);
        scatter(BellFlower,p,i,.86,.87);
    }
    // A rope market with cloth pennants and framed display shelves.
    for(int k:{4,19}){
        V a=center(k);
        for(int i=0;i<4;i++){
            V n=az(i*Pi*.5f);
            V side=cross(Y,n);
            V p=a+n*(sites[k].radius-.93f);
            if(!clearAt(p,1.32f))continue;
            for(float s:signs)rod(p+side*s*1.39,p+side*s*1.39+Y*3.14,.083,Bark,6);
            for(int j=0;j<3;j++){
                V q=p+Y*(.55f+j*.57f);
                beam(q-side*1.45,q+side*1.45,.4,Timber,Y,.12);
                for(int b=0;b<12;b++){
                    V item=q+side*(.203f*b-1.14f);
                    float h=.204f+.24f*noise2(j*2.1,b);
                    box(item+Y*(.065f+h*.5f),{.156,h,.289},b%3?Weave:Brick,.89f,side,Y,n);
                }
            }
            lantern(p+Y*2.674,1);
            ribbon(p-side*1.5+Y*3.16+n*.55,p+side*1.5+Y*3.16+n*.55,p+side*1.5+Y*2.92-n,p-side*1.5+Y*2.92-n,Fern);
        }
    }
}
}

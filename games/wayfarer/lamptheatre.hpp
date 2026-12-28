#pragma once
#include "travellamp.hpp"

namespace waylamp {
// Relief carpentry. Two adjacent windows share a mitred corner. The
// backing is 13 mm behind the frame and the foreground is 1 mm behind it.
inline void facet(V a,V b,V c,int m,float f=1){
    V n=norm(cross(b-a,c-a));if(n.z<0)n=-n;
    auto id=point(a,n,m,f);point(b,n,m,f);point(c,n,m,f);tri(id,id+1,id+2);
}
inline void relief(V p,float w,float h,int m,float f=1){
    panel(p,X*w,Y*h,m,f);
}
inline void trace(V a,V b,float width=.227f,int m=Brass,float f=1.22f){
    rod(a+Z*.192f,b+Z*.192f,width,m,5,f,width,false);
}
inline void peak(V p,float w,float height,int m,bool snow=true){
    V summit=p+V{rnd(-2.1f,2.1f),height,.638f};
    for(float sign:signs){
        V foot=p+X*w*sign,prev=summit;
        for(int j=1;j<=8;j++){
            V q=mixLinear(summit,foot,j/8.f);
            if(j<8)q+=V{rnd(-1.22f,1.22f),rnd(-1,1),rnd(.1f,.7f)};
            facet(prev,q,p,m,rnd(.684f,1.1f)*(sign<0?1:.751f));
            if(snow&&j<=5){
                V side=mixLinear(prev,p,rnd(.156f,.365f))+Z*.279f;
                facet(prev+Z*.132f,q+Z*.132f,side,j==5?Track:Snow,sign<0?1.21f:.866f);
                V lower=mixLinear(side,p,rnd(.221,.694))+Z*.374;
                V fork=mixLinear(prev,q,rnd(.331,.81))+Z*.316;
                facet(fork,side+Z*.169,lower,sign<0?Track:Midnight,rnd(.77,1.18));
                trace(fork,lower,.193,sign<0?Snow:Track,1.22);
            }
            trace(prev,q,.157f,Brass,.98f);prev=q;
        }
    }
}
inline void fir(V p,float size,bool snow){
    rod(p-Y*size*.17f,p+Y*size,size*.046f,Bark,7,1,.117f);
    for(int k=0;k<5;k++){
        float h=size*k*.164f,r=(1-.141f*k)*.29f*size;
        V q=p+Y*h+Z*(.52f+.19f*k);
        for(float sign:signs){
            V t=q+Y*(.356f*size);
            V corner=q+V{sign*r,-r*.31f,.052f};
            facet(t,corner,q-Y*(size*.013f),Pine,sign<0?.82f:.633f);
            if(snow){
                V point=mixLinear(q,t,.793f)+Z*.141f;
                facet(t+Z*.155f,corner+Y*.429f+Z*.126f,q+Y*.269f+Z*.161f,Snow,sign>0?1.35f:.937f);
                trace(point,corner+Y*.33f,.19f,Brass,1.21f);
            }else trace(t,corner,.15f,Brass,.84f);
        }
    }
}
inline void garret(V p,float size){
    V top=p+Y*(size*.738f),gable=p+Y*(size*1.12f);
    box(p+Y*(size*.383f),{size,.766f*size,1.96f},Mahogany);
    facet(top-X*size*.55f+Z*1.01f,top+X*size*.55f+Z*1.01f,gable+Z*1.01f,Carob);
    for(float sign:signs){
        V corner=top+X*sign*(size*.587f)-Y*.321f;
        beam(corner,gable,size*.098f,Snow,Z,2.56f);
        trace(corner+Z*1.122f,gable+Z*1.122f,.237f);
        V pane=p+V{sign*size*.298f,size*.489f,1.062f};
        relief(pane,size*.228f,size*.263f,Candle);
        trace(pane-Y*(size*.158f),pane+Y*(size*.158f),.167f,Mahogany);
        trace(p+Z*1.187f+X*sign*(size*.494f),top+X*sign*(size*.494f)+Z*1.187f,.286f);
    }
    box(p+Y*size*.218f+Z*1.071f,{size*.22f,size*.436f,.254f},Copper,.731f);
    relief(p+Y*size*.224f+Z*1.262f,size*.118f,size*.289f,Light);
    disc(p+Y*(.873f*size)+Z*1.247f,Z,.056f*size,.189f,Light,12);
    box(p+V{-.329f*size,1.014f*size,0},{.12f*size,.293f*size,1.09f},Copper);
}
inline void winter(){
    for(int j=0;j<6;j++)peak({j*16.f-40,-12,34.63f+.183f*j},16,rnd(22,37),Midnight);
    peak({-10,-13,36.14f},38,45,Cliff);peak({27,-16,37.12f},27,37,Cobalt);
    // A swinging crescent cut from a narrow brass strip.
    V moon{21.4f,32.73f,37.82f};
    for(int i=0;i<24;i++){
        auto arc=[&](int k,bool inside){
            float a=Pi*(k/24.f*1.63f-1.345f);
            float u=sinf(k*Pi/24.f);
            return moon+radial(a)*(6.27f-(inside?3.14f*u:0.f));
        };
        face(arc(i,false),arc(i+1,false),arc(i+1,true),arc(i,true),Z,Light);
        trace(arc(i,false),arc(i+1,false),.216f);
    }
    trace(moon+V{1.15f,6,0},moon+V{1.15f,22,0},.161f);
    for(int i=0;i<7;i++)fir({i*12.42f-37,rnd(-17,-9),38.71f+.07f*i},rnd(7,16),false);
    for(int k=0;k<4;k++)fir({-35.f+k*7.363f,-7.72f+.48f*k,39.f+.262f*k},rnd(8,14.36),true);
    garret({26,-10,39.66f},11.86f);garret({6,-13,39.84f},9.132f);
    for(int j=0;j<3;j++){
        auto bank=[&](float t){return V{t*85-42.5f,-11-j*10.f+sinf(t*4.51f-1.66f*j)*5.1f,41.03f+j*1.9f};};
        for(int i=0;i<28;i++){
            V a=bank(i/28.f),b=bank((i+1)/28.f);
            face(a,b,{b.x,-45,b.z},{a.x,-45,a.z},Z,j%2?Cliff:Track);
            trace(a,b,j?.612f:.89f,Snow,1.51f);
        }
    }
    garret({18,-21.71f,42.32f},16.53f);
    fir({-29,-20.8f,42.22f},31.29f,true);
    fir({-16.41f,-23.25f,43.47f},18.67f,true);
    for(int i=0;i<10;i++){
        V p{14-i*1.47f,-22.f-i*1.582f,44.261f+.131f*i};
        box(p,{8.51f+i*.296f,1.628f,.592f},i%2?Bark:Copper);
        trace(p+V{-4.56f,.74f,.195f},p+V{4.56f,.74f,.195f},.22f,Snow);
    }
    for(float sign:signs)for(int j=0;j<3;j++){
        V a{14.f+sign*5.f-6.236f*j,-21.071f-7.71f*j,45.329f};
        trace(a,a+Y*4.119,.327,Copper);
        if(j<2)trace(a+Y*4.119,a+V{-6.236,-3.59,0},.216);
        if(j==0)ball(a+Y*4.119,.763,Candle,8);
    }
    for(float sign:signs)for(int i=0;i<7;i++){
        V p{(13.3f+i*5.1f)*sign,-40.f+i*1.08f,45.46f};
        orb(p,{7.54f,rnd(4.52f,8.7f),.394f},Indigo,9,rnd(.7f,1.1f));
        orb(p+Y*4.4f,{7.41f,rnd(1.16f,2.98f),.36f},Snow,10,1.16f);
    }
}
inline void toadstool(V p,float s){
    V a=p+Y*s*.82f;
    rod(p,a,s*.163f,Linen,12,1,s*.089f);
    V cap=a+Z*.492f;
    orb(cap+Y*s*.046f,{s*.51f,s*.23f,.94f},Poppy,22,1.233f);
    orb(cap-Y*s*.003f+Z*.763f,{s*.524f,s*.122f,.64f},Candle,22);
    for(int k=0;k<15;k++){
        float x=(k-7)/7.f;
        V tip=cap+Z*1.47f+V{s*x*.49f,s*(.03f+.019f*fabsf(x)),0};
        trace(cap-Y*(.097f*s)+Z*1.26f,tip,.14f,Vermilion,.921f);
    }
    wire([&](float t){return cap+radial(Pi*t)*s*.52f-Y*(.247f*s*sinf(t*Pi))+Z*.704f;},22,.211f,Brass);
    for(int i=0;i<7;i++)ball(cap+V{rnd(-.29f,.29f)*s,rnd(.087f,.185f)*s,.94f},rnd(.32f,.628f),Fleck,7);
}
inline void leafCluster(V p,float s){
    for(int j=0;j<7;j++){
        float a=.31f+j*.407f;
        V v=radial(a),t=radial(a-Pi*.5f);
        float r=rnd(.57f,1.18f)*s;
        V mid=p+v*r*.489f+Z*.295f;
        V left=mid+t*.181f*r,right=mid-t*.17f*r;
        V end=p+v*r;
        fillet(p,left,end,right,.193f,j%3?Plume:ShadeLeaf,1.05f);
    }
}
inline void rain(){
    for(int i=0;i<12;i++){
        V root{7.48f*i-40,-34,34.82f+i*.045f};
        rod(root,root+V{rnd(-8,8),102,0},rnd(1.1f,3.24f),Grove,6,rnd(.69f,1.41f),1.1f);
    }
    for(int j=0;j<3;j++){
        auto bow=[&](float t){return V{-44.75f+t*90,4+j*7.84f+26*sinf(t*Pi+.467f*j),36.14f+j*.84f};};
        for(int i=0;i<20;i++){
            V a=bow(i/20.f),b=bow((i+1)/20.f);
            rod(a,b,3.003f+(i<3),j==2?ShadeLeaf:Needle,7,1.01f,3.145f,false);
            trace(a+Y*2.714f,b+Y*2.714f,.31f,Brass);
        }
        for(int k=0;k<18;k++){
            V p=bow((k+.45f)/18)+Y*3.27+Z*1.16;
            float f=rnd(.7f,1.011f);
            orb(p,{rnd(1.95,4.03),rnd(1,3.22),.863},k%3?ShadeLeaf:Plume,8,f);
            if(k%4==0){
                V q=p+V{2,-3,.39};
                wire([&](float u){return q+X*(.761*sinf(u*5))-Y*(u*7.28);},6,.29,Needle);
                ball(q+V{-.71,-7.28,0},.518,Fleck,7);
            }
        }
        if(j==2)for(int i=0;i<5;i++){
            V p=bow(.214f+.1536f*i);
            V q=p-Y*(i%2?9.81f:17.7f);
            trace(p+Z*2.77f,q+Z*2.77f,.171f);q+=Z*2.77f;
            orb(q,{1.73f,2.82f,1.441f},Candle,10);
            for(int k=0;k<4;k++){
                V v=az(k*Pi*.5f)*1.791f;
                wire([&](float l){return q+v*sinf(l*Pi)+Y*(2.72f*cosf(l*Pi));},7,.174,Brass);
            }
            torus(q,Y,1.86f,.23f,Copper,10,4);
        }
    }
    for(int j=0;j<3;j++){
        V q{-24.f+j*9.17f,2.7f-j*13.63f,39.52f+j*1.69f};
        box(q-X*6-Y*10,{27,20,1.11f},Grove,.776f);
        orb(q-X*5,{16.56f,3.29f,.966f},ShadeLeaf,12,1.51f);
        for(int k=0;k<9;k++){
            orb(q-X*(1.721+k*2.452)+V{.0,rnd(-.82,1.95),1.477},{2.741,rnd(1.517,2.314),.692},
                k%4?ShadeLeaf:Plume,9,rnd(.831,1.25));
        }
        for(int i=0;i<10;i++){
            V a=q+V{-2.51f+i*.877f,2.19f-.026f*sq(i-4.17f),.578f};
            V b=a+V{1.61f,rnd(-17,-15),1.087f};
            wire([&](float k){
                return mixLinear(a,b,k)+V{0,2.895f*sinf(k*Pi),sinf(k*Pi)*.528f};
            },5,.52f,i%3?SeaGlass:Glaze,rnd(.71f,1.28f));
        }
        orb(q+V{2,-13.871f,1.041f},{8,1.343f,.553f},Rime,10);
    }
    toadstool({21,-23,41.52f},34.67f);
    toadstool({10.3f,-30,43.44f},14.71f);
    for(float side:signs)for(int j=0;j<4;j++){
        V root{side*(15.f+j*7.44f),-41+4.88f*j,45.73f};
        leafCluster(root,rnd(7.5f,13.81f));
        if(j==3)leafCluster(root+Y*18,10.26f);
    }
    for(int i=0;i<9;i++)
        trace({-23.f+rnd(-8,7),-39.f+i*.595f,45},{-3+rnd(-1,4),-39.f+i*.595f,45},.194f,SeaGlass,rnd(.92f,1.5f));
}

inline void arcade(V root,int n,float radius,int m){
    V a=root+X*radius;
    for(int k=0;k<n;k++,a+=X*radius*2.36f){
        for(float s:signs){
            V base=a+X*(radius*1.067f*s);
            box(base-Y*10,{radius*.262f,20,.873f},m);
            trace(base,base-Y*20,.208f);
            box(base,{radius*.461f,.921f,1.523f},Brass);
        }
        for(int i=0;i<14;i++){
            V b=a+radial(Pi*i/14)*radius,c=a+radial(Pi*(i+1)/14)*radius;
            V d{c.x,a.y+radius*1.31f,a.z},e{b.x,d.y,a.z};
            face(b,c,d,e,Z,m,.827f+(i%2)*.129f);
            trace(b,c,.3f);
        }
        box(a+Y*radius*1.24f,{radius*2.41f,.716f,1.39f},Brass);
    }
}
inline void palm(V p,float h){
    V top=p+V{h*.139f,h,0};
    rod(p,top,.976f,Bark,7,.69f,.514f);
    for(int i=0;i<10;i++){
        float x=(i%2?1.f:-1.f)*(.26f+i*.039f)*h;
        float y=(.222f-.062f*i)*h;
        V tail=top+V{x,y,rnd(-.164f,.481f)};
        auto curve=[&](float k){return mixLinear(top,tail,k)+Y*(.209f*h*sinf(Pi*k));};
        wire(curve,8,.258f,Brass);
        for(int j=0;j<6;j++){
            V q=curve(j/6.f),b=curve((j+1)/6.f);
            facet(q,b,(q+b)*.5f+V{x*.135f,-.145f*h,0},i%3?Pine:ShadeLeaf,.687f);
        }
    }
}
inline void sunCity(){
    for(int i=0;i<7;i++)peak({i*14.2f-42,-35,34.64f+i*.219f},20,rnd(42,55),Amber,false);
    V sun{9,14,36.631f};
    disc(sun,Z,8.062f,.538f,Light,32,1.38f);
    for(float r:{9.f,14.f,20.5f,25.5f}){
        torus(sun,Z,r,.671f,Brass,40,5);
        torus(sun+Z*.231f,Z,r-1.214f,.183f,Candle,40,4);
    }
    for(int i=0;i<18;i++){
        V u=radial(i*T/18);
        trace(sun+u*8.13f,sun+u*25.17f,.233f);
        ball(sun+u*20.514f,.944f,Light,8);
    }
    arcade({-32,3,37.729f},6,5.22f,Amber);
    for(int i=0;i<6;i++){
        float h=i%2?15:8;
        V p{(i%2?1.f:-1.f)*(19+(i/2)*9.313f),h*.98f-i*3.09f,38.44f+i*.477f};
        box(p-Y*20,{8.124f,40,1.62f},i%2?Clay:Patina);
        orb(p+Y*.56f,{4.04f,4.68f,1.37f},i%2?Lagoon:TealSilk,16,1.136f);
        box(p,{8.823f,1.221f,2.193f},Brass);
        trace(p,p+Y*7.04f,.314f);ball(p+Y*6.79f,.932f,Light,7);
        for(float a:{-1.f,0.f,1.f}){
            V b=p-Y*4+Z*1.019f+X*2.091f*a;
            relief(b,1.32f,4.16f,Mahogany);
            relief(b+Z*.056f,1.03f,3.66f,Candle);
        }
    }
    relief({0,-34,39.26f},47,18,Lagoon);
    for(int i=0;i<24;i++){
        V q{rnd(-19,16),rnd(-42,-25.79f),39.75f};
        trace(q,q+X*rnd(1.3f,9.04f),.194f,i%2?Light:Glaze,rnd(.91f,1.227f));
    }
    arcade({-31.34f,-17.08f,41.93f},4,7.04f,Steps);
    for(float sign:signs){
        V p{sign*26,-38.2f,43.21f};
        box(p+Y*6,{22,18,1.03f},Clay);
        palm(p,sign>0?25:33);
        for(int i=0;i<3;i++){
            V s=p+V{sign*(i*6.22f-2),2.01f*i,2.16f};
            orb(s,{10.8f,8.461f,.86f},Bark,10,.523f);
            wire([&](float t){return s+V{10.73f*cosf(Pi*t),8.48f*sinf(Pi*t),.44f};},13,.199f,Brass);
        }
    }
}
inline void windmill(V pivot){
    const V foot=pivot-Y*15;
    rod(foot,pivot,4.355f,Linen,12,.919f,2.381f);
    rod(pivot-Y*1.62f,pivot+Y*4.84f,4.03f,Lacquer,12,1,.138f);
    disc(foot+Y*2.761f,Y,4.178f,.92f,Copper);
    for(int i=0;i<4;i++){
        Scope rotor(turn(Z,T*i/4+.42f,pivot),43);
        V root=pivot+Z*4.81f;
        rod(root,root+Y*13.85f,.38f,Mahogany,6);
        V a=root+Y*4,b=root+Y*13.8f;
        face(a,b,b+X*2.962f,a+X*2.164f,Z,CanvasSail);
        trace(a+X*2.164f,b+X*2.962f,.172f);
        for(int k=0;k<6;k++)trace(a+Y*(k*1.83f),a+Y*(k*1.83f)+X*(2.07f+k*.156f),.117f,Copper);
        ball(root,.914f,Brass,7);
    }
}
inline void heavens(){
    for(int i=0;i<5;i++){
        const float x=i==0?15.85f:i==1?-26:i==2?34:i==3?-4:21;
        const float y=i==0?8.51f:i==1?26:i==2?-14.62f:i==3?18:-24;
        float r=i==0?13.33f:rnd(4.46f,8.71f);
        V p{x,y,35.63f+.842f*i};
        for(int j=0;j<8;j++){
            V a=p+X*((j-4)*r*.25f);
            facet(a,a+X*r*.266f,p+V{(j-3.721f)*r*.14f,-r*rnd(.67f,1.37f),.344f},j%2?Indigo:Violet);
        }
        orb(p,{r*1.147f,r*.225f,.862f},ShadeLeaf,14,1.36f);
        trace(p-X*r,p+X*r,.39f,Brass);
        if(!i)windmill(p+Y*16);
        else garret(p+Y*.529f,r*.706f);
    }
    for(int j=0;j<3;j++)for(int i=0;i<10;i++){
        V p{(i-4)*10.f+rnd(-3,2),-17.f-j*11+sinf(i+j)*7,40.35f+j*1.011f};
        float h=rnd(4.5f,9.22f);
        orb(p,{11,h,.581f},j==1?Lilac:Bloom,11,rnd(.68f,1.17f));
        wire([&](float t){return p+V{11.1f*cosf(Pi*t),h*sinf(Pi*t),.411f};},12,.177f,Brass);
    }
    V keel{-11,-16.4f,43.364f};
    auto hull=[&](float k){return keel+V{36*k-18,4.02f*sq(2*k-1),0};};
    for(int j=0;j<16;j++){
        V a=hull(j/16.f),b=hull((j+1)/16.f);
        V c=keel+(b-keel)*.821f-Y*5.14f,d=keel+(a-keel)*.821f-Y*5.14f;
        face(a,b,c,d,Z,Mahogany,1.09f);
        trace(a,b,.582f);trace(c,d,.377f);
        if(j%2)ball(mixLinear(a,c,.48f)+Z*.21f,.641f,Candle,7);
    }
    for(int j=0;j<2;j++){
        V p=keel+V{-8.7f+16*j,1.046f,.571f};
        float h=j?23:31;
        trace(p,p+Y*h,.419f,Amber);
        trace(p+Y*h,keel+X*(j?18:-18)+Y*4,.224f,Brass);
        for(int i=0;i<2;i++){
            V boom=p+Y*(i*.449f+.089f)*h;
            float w=(j?13.3f:15.46f)-i*2.91f;
            auto sail=[&](float u,float v){
                return boom+X*((u-.5f)*w*(1-.275f*v)-3.14f*sinf(Pi*v))+
                  Y*(v*.381f*h+1.159f*sq(2*u-1))+Z*(1.078f*sinf(Pi*v)+.13f);
            };
            patch(6,8,sail,CanvasSail,i?.96f:1.2f);
            for(float k:{0.f,1.f}){
                wire([&](float t){return sail(k,t);},8,.206f,Brass);
                wire([&](float t){return sail(t,k);},7,.236f,Brass);
            }
        }
        facet(p+Y*h,p+Y*(h-2.5f),p+Y*(h-1.6f)+X*5.191f,Vermilion);
    }
    for(int j=0;j<4;j++)trace(keel+V{-16.f+j*2.5f,3.816f,.728f},keel+V{-8.7,30.58,.576},.119,Copper);
    trace(keel-Y*5,keel-Y*9,.14f);
    orb(keel-Y*9,{1.274f,1.916f,1.05f},Light,10);
}
inline void assemble(){
    seed=7152;
    body();
    void (*scene[])()={winter,rain,sunCity,heavens};
    for(int i=0;i<4;i++){
        Scope face(turn(Y,Pi*.5f*i),100+i);
        {Scope sky({},30+i);panel({0,10,34},X*94,Y*116,Skylight);}
        scene[i]();
    }
}
} // namespace waylamp

#pragma once
#include "terrain.hpp"

namespace meridian {
inline void roundel(V p,float r,int count,int primary){
    // A compass rose made of tesserae. Build each ring explicitly to keep the
    // silhouette clean at both character-cell and full pixel resolution.
    disc(p-Y*.012,Y,r,.032,Indigo,count*3);
    for(int i=0;i<count;i++){
        V d=az(T*i/count),left=az(T*(i-.5f)/count),right=az(T*(i+.5f)/count);
        V a=p+Y*.023;
        V end=a+d*r*(i%2?.56:.746);
        V k=a+left*r*.312,j=a+right*r*.312;
        triFace(a,k,end,primary);
        triFace(a,j,end,i%2?Chalk:Brass);
        V middle=a+d*r*.785;
        V base=a+d*r*.91;
        ribbon(middle,a+left*r*.724,a+left*r*.891,base,i%2?Jade:Lapis);
        ribbon(middle,a+right*r*.724,a+right*r*.891,base,i%2?Cobalt:primary);
        ribbon(a+left*r*.918,a+d*r*.97,a+right*r*.918,a+d*r*.861,i%3?Chalk:Brass);
    }
    for(float s:{.168f,.346f,.893f,.979f})rim(p+Y*.038,Y,r*s,r*.012,.028,Brass,48);
    disc(p+Y*.045,Y,r*.159,.023,Jade,24);
}
inline void carpet(V center,float angle,float width,float length,int tint){
    Scope scope(move(center)*turn(Y,angle));
    float w=width*.5f,d=length*.5f;
    auto plane=[&](V p,float x,float z,int m){panel(p,X*x,-Z*z,m);};
    plane(O,width,length,tint);
    for(float s:signs){
        for(int k=0;k<3;k++){
            int color=k==1?Calico:Indigo;
            plane(X*(s*(w-.043f-.072f*k))+Y*.011f,.046,length,color);
            plane(Z*(s*(d-.043f-.072f*k))+Y*.011f,width,.046,color);
        }
        for(int j=0;j<21;j++){
            float x=(j*.1f-1)*(w-.061f);
            filament({x,.016f,s*d},{x+.031f,.021f,s*(d+.122f)},.012,j%2?Silk:Calico);
        }
        for(int i=0;i<8;i++){
            V p=X*s*(w-.327)+Z*((i-3.5f)*.25f*(d-.355f))+Y*.024;
            ribbon(p-X*.119,p-Z*.162,p+X*.119,p+Z*.162,i%2?Brass:Chalk);
        }
    }
    for(int j=-1;j<=1;j++){
        V p=Y*.032+Z*j*d*.526;
        V a=p+X*w*.62,b=p-Z*d*.253,c=p-X*w*.62,e=p+Z*d*.253;
        ribbon(a,b,c,e,Indigo);
        V q=p+Y*.019;
        for(int k=0;k<12;k++)triFace(q,q+az(k*T/12)*w*.323,q+az((k+.5f)*T/12)*w*.488,k%2?Jade:Calico);
    }
}
inline void awnings(int k,float y,float w){
    for(int row=0;row<3;row++){
        V centerline=center(k)+Z*(row-1)*3.36+Y*(y+.21f*row);
        auto line=[&](float t){
            return centerline+X*(w*(2*t-1))-Y*(1.14f*sinf(Pi*t))+Z*(.42f*sinf(t*T+row));
        };
        strand(21,5,line,[](float){return .028;},Timber);
        for(int i=1;i<20;i++){
            V a=line(i/20.f);
            if((i+row)%4==0){
                filament(a,a-Y*.48,.027,Brass);
                lantern(a-Y*.68,.72);
            }else{
                V l=line((i-.38f)/20),h=line((i+.38f)/20);
                V end=a-Y*(.58f+.265f*sinf(i*2.41f))+Z*.14;
                int colors[]={Lapis,Rug,Silk,Weave,Calico};
                triFace(l,h,end,colors[(i+row)%5]);
                filament(mixLinear(l,end,.77f),mixLinear(h,end,.77f),.011,Weave);
            }
        }
        for(float s:signs){
            V a=line(s<0?0:1);
            rod(a-Y*(y+1.31),a+Y*.32,.097,Bark,7);
            ball(a+Y*.42,.132,Brass,9);
        }
    }
}
inline void kiln(V p,float s){
    lathe(p,Y,{{2.08f*s,-.11},{2.16f*s,.32f*s},{1.92f*s,2.37f*s},
          {1.67f*s,3.06f*s},{.82f*s,3.86f*s},{.617f*s,5.39f*s},{.76f*s,5.47f*s},
          {.71f*s,5.65f*s},{.51f*s,5.68f*s},{.48f*s,5.13f*s}},Brick,22);
    for(float y:{.4f,.83f,2.08f,2.18f,2.51f})disc(p+Y*y*s,Y,(2.17-y*.087)*s,.12*s,Clay,22);
    for(int i=0;i<10;i++){
        V q=p+az(T*i/10)*1.964*s;
        rod(q+Y*2.29*s,q+Y*2.44*s,.128*s,Light,5);
    }
    V q=p+Z*2.09*s;
    arch(q,X,.774f*s,1.61f*s,.22f*s,Clay,Brass);
    box(q+Y*.484*s,{1.34f*s,.96f*s,.125f},Light);
    disc(q+Y*.845*s,Z,.665*s,.11,Light,15);
    illuminate(q+Y,6.2);
}
inline void dryWell(){
    V p=center(15);
    // A sunken blue spring receives narrow shafts of sky from its oculus.
    for(int i=0;i<16;i++){
        float t=i*T/16;
        V q=p+az(t)*7.14;
        if(clearAt(q,.71f)){
            rod(q,q+Y*5.52,.396,Clay,11,.91,.329);
            for(float h:{.27f,.671f,4.99f,5.455f})disc(q+Y*h,Y,.508,.176,h<1?Lapis:Brass,11);
        }
        V a=p+az(t)*7.42+Y*5.56,b=p+az(t)*2.23+Y*9.51;
        cord(a,a+Y*2,b+az(t)*3.45,b,.194,Calico,9,6,.94);
        if(i%2==0){
            V lamp=p+az(t)*2.38+Y*(5.04f+1.13f*cosf(t*3));
            filament(b,lamp,.038,Brass);
            lantern(lamp,.84,Glow);
        }
    }
    patch(48,12,[&](float u,float v){
        return p+Y*(5.46f+3.981f*sinf(v*Pi*.5f))+az(u*T)*(2.18f+5.58f*cosf(v*Pi*.5f));
    },Lapis,.79,1,true);
    torus(p+Y*9.43,Y,2.21,.27,Brass,32,7);
    torus(p+Y*5.54,Y,7.36,.28,Jade,44,7);
    illuminate(p+Y*1.45-Z*4.5,-16.9);
}
inline void souk(){
    V entry=center(0);
    roundel(entry+Y*.053,2.46,16,Jade);
    for(float s:signs){
        carpet(entry+V{s*4.124f,.046,1.21},.14*s,2.22,6.44,s<0?Rug:Cobalt);
        for(int i=0;i<5;i++){
            V a=entry+X*s*(5.66f+.37f*cosf(i))+Z*(3.68f+i*.69f);
            scatter(ClayPot,a,i,.84+i*.151,.74+.158*i);
        }
        V p=entry+X*s*6.58+Y*4.52;
        for(int j=0;j<17;j++){
            V a=p+Z*(j*.355f-2.11f);
            V b=a-X*s*(.446f+.137f*sinf(j*.71f));
            ribbon(a,a+Z*.377,b+Z*.377-Y*.16,b-Y*.16,j%4==1?Calico:Cobalt);
            triFace(b-Y*.16,b+Z*.37-Y*.16,b+Z*.186-Y*rnd(.45,.83),j%3?Lapis:Brass);
        }
    }
    carpet(center(1)+Y*.031,.26,3.91,8.56,Rug);
    awnings(1,6.39,8.01);
    awnings(10,6.68,7.41);
    roundel(center(2)+Y*.04,3.12,18,Lapis);
    roundel(center(21)+Y*.039,3.96,24,Cobalt);
    roundel(center(18)+Y*.038,6.82,32,Copper);
    roundel(center(17)+Y*.038,5.42,16,Clay);
    dryWell();
    for(int i=0;i<12;i++){
        float a=i*T/12;
        V p=center(2)+az(a)*7.04;
        if(clearAt(p,1.64f)){kiln(p,.89);block(p,1.92);break;}
    }
    for(int k:{1,2,3,6,10,11,12,16,17,20,22}){
        auto& site=sites[k];
        for(int i=0;i<23;i++){
            V p=site.p+az(i*2.4f)*(site.radius-.29f);
            if(!clearAt(p,.48))continue;
            float size=rnd(.54,1.15);
            if(i%3)scatter(ClayPot,p,i,size,size*1.14,.92);
            else scatter(Thicket,p,i,1.14,.92,.89);
        }
    }
}
}

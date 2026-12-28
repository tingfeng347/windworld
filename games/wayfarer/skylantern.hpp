#pragma once
#include "world.hpp"

// The ink lives on four planar paper windows. The octagonal corners and
// stepped canvas above and below are separate, so no UV seam can cut a
// brush stroke in half. Model units are centimetres in the close-up.
namespace lanternfest {
enum Part { Paper=1, Silk, Rib, Leaf, Wick, Thread, Jewel, Knot };
inline V axis(int k){
    switch(k&3){case 0:return Z;case 1:return X;case 2:return -Z;default:return -X;}
}
inline V corner(int k,float w,float r,float y){
    auto front=axis(k/2),right=axis(k/2+1);
    return front*r+right*((k&1)?w:-w)+Y*y;
}
inline void hoop(float y,float w,float r,float gauge,int material,float tone=1){
    for(int k=0;k<8;k++)
        rod(corner(k,w,r,y),corner(k+1,w,r,y),gauge,material,6,tone,gauge,false);
}
inline void band(float y0,float w0,float r0,float y1,float w1,float r1,int mat,bool seam=false){
    for(int k=0;k<8;k++){
        V a=corner(k,w0,r0,y0),b=corner(k+1,w0,r0,y0);
        V c=corner(k+1,w1,r1,y1),d=corner(k,w1,r1,y1);
        face(a,b,c,d,norm(cross(b-a,d-a))*(y1>y0?1.f:-1.f),k%2&&mat==Paper?Silk:mat,k%2?.84f:1);
        if(seam)rod(a,d,.46f,Leaf,5,1,.46f,false);
    }
}
// A folded hem, brass splines, small diamond punch-outs and a row of
// chased lotus leaves around each opening. All four sides carry the ink.
inline void hem(V right,V front,float s){
    auto p=[&](float x,float h,float z=40.81f){return right*x+Y*h*s+front*z;};
    for(float x:{-1.f,1.f}){
        V a=p(30.41f*x,29),b=p(30.41f*x,23);
        rod(a,b,.281f,Leaf,5);
        V prev=a;
        for(int j=1;j<=14;j++){
            float t=j/14.f,angle=t*5.55f;
            V q=p(x*(24.491f+5.91f*(1-t*.84f)*cosf(angle)),29.f-4.59f*(1-t*.84f)*sinf(angle));
            rod(prev,q,.28f,Leaf,4,1.38f,.28f,false);prev=q;
        }
    }
    for(int j=-4;j<=4;j++){
        float x=j*6.57f;
        V a=p(x,32.18f),b=p(x+2.85f,34,39.53f);
        V c=p(x,37.22f,37.73f),d=p(x-2.85f,34,39.53f);
        face(a,b,c,d,front,Leaf,1.2f);
        rod(c,p(x,38.17f,36.96f),.49f,Jewel,5,1.11f,.23f);
    }
}
inline void cord(V top,float size,bool tassel){
    const V bottom=top-Y*size;
    rod(top,bottom,.33f,Thread,6);
    ball(bottom,1.81f,Leaf,9);
    V p=bottom-Y*3;
    orb(p,{2.37f,3.45f,2.37f},Jewel,10);
    torus(p,Y,2.34f,.34f,Leaf,12,5);
    rod(p-Y*3,p-Y*5,1.32f,Leaf,8);
    if(!tassel)return;
    for(int j=0;j<11;j++){
        float a=j*T/11;
        V r=X*cosf(a)+Z*sinf(a);
        rod(p+r*1.07f-Y*5,p+r*2.49f-Y*(17.52f+1.31f*sinf(11*j)),.48f,j%4?Knot:Leaf,4,.87f,.27f,false);
    }
}
inline void closeUp(){
    band(-32,31,40,32,31,40,Paper);
    for(int k=0;k<8;k++){
        V a=corner(k,31,40,-32),b=corner(k,31,40,32);
        rod(a,b,1.22f,Rib,8);rod(a+norm(a+Y*32)*.99f,b+norm(b-Y*32)*.99f,.39f,Leaf,6);
    }
    for(auto s:signs){
        band(32*s,31,40,42*s,26,34,Silk,true);
        band(42*s,26,34,48*s,19,25,Silk,true);
        band(48*s,19,25,52*s,13,17,Silk,true);
        band(52*s,13,17,54*s,13,17,Rib);
        hoop(32*s,31,40,1.16f,Rib);hoop(30.81f*s,31,40,.47f,Leaf);
        hoop(41*s,26.58f,34.6f,.54f,Leaf);hoop(43*s,25,32.57f,.42f,Leaf);
        hoop(52*s,13,17,.76f,Leaf);hoop(54*s,13,17,.62f,Leaf);
        for(int k=0;k<4;k++)hem(axis(k+1),axis(k),s);
    }
    disc(Y*53,Y,21.32f,.82f,Silk,8);
    orb(Y*54,{6.9f,3.8f,6.9f},Leaf,14);
    ball(Y*58,2.59f,Jewel,10);
    torus(Y*62,Z,3.64f,.64f,Leaf,22,7);
    for(int j=0;j<4;j++){
        V d=norm(axis(j)+axis(j+1));
        cord(d*49.6f-Y*32,6.21f,true);
        rod(d*21.13f-Y*53,-Y*63+d*5,.41f,Thread,5);
    }
    // A cool firefly in a pierced cradle and a braided pendant.
    disc(-Y*63,Y,7.3f,1.76f,Rib,16);torus(-Y*62,Y,7.21f,.72f,Leaf,16,6);
    orb(-Y*56,{4.23f,6.46f,4.23f},Wick,12,1.47f);
    for(int j=0;j<4;j++){
        V a=axis(j),b=axis(j+1);
        rod(Y*-64,Y*-76+a*5.5f,.612f,Thread,6);
        rod(Y*-76+a*5.5f,Y*-85,.612f,Thread,6);
        rod(Y*-76+a*5.5f,Y*-76+b*5.5f,.49f,Leaf,5);
    }
    cord(-Y*84,3.31f,true);
}
inline void festival(){
    band(-31,31,40,32,31,40,Paper,true);
    band(32,31,40,50,14,19,Silk);
    band(-31,31,40,-50,14,19,Silk);
    band(30,32,41,33,32,41,Rib);
    band(-33,32,41,-30,32,41,Rib);
    disc(Y*50,Y,24,2,Leaf,8);disc(-Y*50,Y,24,2,Wick,8);
    rod(-Y*49,-Y*86,1.11f,Knot,4,1.1f,2.f,false);
}
inline void distant(){
    band(-29,31,40,32,31,40,Silk);
    band(32,31,40,50,15,21,Silk);
    band(-29,31,40,-48,15,21,Silk);
    disc(-Y*48,Y,25,.89f,Wick,6);
    disc(Y*50,Y,25,.89f,Leaf,6);
}
inline void build(const std::string& folder){
    std::ofstream s(folder+"/parade.json");s<<"[";
    for(int k=0;k<3;k++){
        size_t base=inds.size();
        joint=k;
        if(k==0)closeUp();
        if(k==1)festival();
        if(k==2)distant();
        if(k)s<<',';
        s<<'['<<base<<','<<(inds.size()-base)<<']';
    }
    s<<']';
    if(!s)throw std::runtime_error("cannot write lantern ranges");
}
}

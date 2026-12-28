#pragma once
#include "vaultcraft.hpp"

namespace vaults::yard {
constexpr V vessel{1.15f,14.94f,-2.83f};
constexpr float bearing=.243f;
constexpr float beamRadius=3.64f;
constexpr float halfLength=12.32f;

// Coordinates are measured from amidships. The entire rail, gun strakes,
// fenders, lights and the supports use this single fair hull definition.
inline V hull(float t,float h,float side){
    float cut=powf(fabsf(t),2.76f);
    float freeboard=(1.63f-.39f*t)*cut;
    float s=sqrtf(std::max(.001f,1-t*t));
    float breadth=beamRadius*(.06f+.94f*s)*(.938f+.101f*t);
    float width=.058f+.935f*sinf(h*1.976f)-.046f*sinf(h*Pi);
    float x=t*(halfLength-1.48f*(1-h)*sq(t));
    float y=freeboard-4.011f*(1-h)+.49f*cut*(1-h);
    return {x,y,breadth*side*width};
}
inline void hatch(V c,float w,float length){
    box(c+Y*.177,{length,.366f,w},Mahogany);
    box(c+Y*.358,{length+.133f,.123f,w+.129f},Amber);
    for(int j=0;j<7;j++){
        V p=c+X*((j/6.f-.5f)*length*.864)+Y*.431;
        beam(p-Z*w*.434,p+Z*w*.434,.056,Ink);
    }
    for(float s:signs)box(c+Y*.43+Z*w*.364*s,{length,.063f,.078f},Brass);
}
inline void hullPlates(){
    constexpr int count=34;
    // Planking flows into the bow and the raised transom. Narrow bright
    // strakes let the lower deck read at the coarser character resolution.
    for(int i=0;i<count;i++){
        float t=i*2.f/count-1,b=(i+1)*2.f/count-1;
        for(int k=0;k<12;k++){
            float u=k/6.f-1,v=(k+1)/6.f-1;
            ribbon(hull(t,1,u),hull(t,1,v),hull(b,1,v),hull(b,1,u),
                   k%3?Deck:Plank,.736f+.21f*(k%2));
        }
        beam(hull(t,0,0)-Y*.039,hull(b,0,0)-Y*.039,.237,Leather);
        for(float s:signs){
            for(int k=0;k<13;k++){
                float h=k/13.f,f=(k+1)/13.f;
                int mat=k==11?Amber:(k==8||k==2)?Indigo:k>8?Mahogany:k%2?Bark:Leather;
                ribbon(hull(t,h,s),hull(b,h,s),hull(b,f,s),hull(t,f,s),mat,
                       .754f+.04f*(k%3)+.062f*cosf(3*i+k));
            }
            for(float h:{.182f,.396f,.771f,.921f,1.f}){
                V a=hull(t,h,s),d=hull(b,h,s);
                filament(a,d,h>.90?.102:.054,h==.396f?Copper:Filigree);
            }
            V left=hull(t,1,s),right=hull(b,1,s);
            if(i%2==0||fabsf(t)>.81f){
                rod(left-Y*.041,left+Y*.825,.081,Amber,7,1,.068);
                disc(left+Y*.714,Y,.111,.057,Patina,7);
                if(i%6==0)ball(left+Y*.871,.118,Brass,8);
            }
            beam(left+Y*.777,right+Y*.777,.114,Amber);
            filament(left+Y*.462,right+Y*.462,.039,Weave);
            // Copper ribs and decorative scales across the wale.
            if(i%2==0){
                auto rib=[&](float h){return hull(t,h,s)+Z*.017*s;};
                strand(11,5,rib,[](float h){return .062f+.039f*h;},Leather);
                V o=hull(t,.529,s)+Z*.084*s;
                V axis=norm(Z*s+X*t*.49-Y*.377);
                disc(o,axis,.278,.112,Indigo,12);
                disc(o+axis*.081,axis,.235,.043,i%4?Candle:Lazuli,12);
                torus(o+axis*.116,axis,.275,.056,Patina,15,5);
            }
            if(i%4==1){
                V end=left+Y*.87;
                lantern(end,.774);
            }
        }
    }
    for(float end:signs){
        for(int i=0;i<8;i++){
            float u=i/8.f,v=(i+1)/8.f;
            ribbon(hull(end,u,-1),hull(end,u,1),hull(end,v,1),hull(end,v,-1),Mahogany);
            beam(hull(end,u,0),hull(end,v,0),.317,Patina);
        }
    }
    // Raised stern cabin. Arched brass windows face both galleries.
    V q={7.54f,.296f,0};
    box(q+Y*.831,{3.54,2.171,3.27},Mahogany);
    for(float s:signs){
        for(int k=-1;k<=1;k++){
            V o=q+X*k*1.026+Y*1.19+Z*1.651*s;
            box(o,{.741,.794,.091},Candle);
            disc(o+Y*.363,Z,.368,.093,Candle,13);
            beam(o+Z*.077*s-Y*.395,o+Z*.077*s+Y*.759,.062,Patina,Z);
            beam(o+Z*.077*s-X*.392+Y*.31,o+Z*.077*s+X*.392+Y*.31,.058,Timber,Z);
        }
        for(float j:signs){
            V a=q+X*1.805*j+Z*1.648*s;
            rod(a-Y*.313,a+Y*1.934,.138,Amber,9);
            disc(a+Y*.497,Y,.159,.157,Brass,11);
        }
    }
    box(q+Y*1.994,{4.216,.219,3.938},Patina);
    patch(14,4,[&](float u,float v){
        return q+V{(v-.5f)*4.26f,2.081f+.574f*sinf(u*Pi),3.891f*(u-.5f)};
    },Lazuli);
    for(int i=-1;i<=1;i++)
        strand(12,5,[&](float u){return q+V{2.09f*i,2.081f+.574f*sinf(u*Pi),3.891f*(u-.5f)};},
               [](float){return .051f;},Filigree);
    hatch(X*1.027,.98,1.48);
    hatch(X*(-6.851)+Y*.24,1.516,1.74);
    // Tiller, spokes and a long rudder under the fan of the stern.
    V hub=X*4.376+Y*1.22;
    rod(hub-Y*1.346,hub,.104,Bark,8);
    torus(hub,X,.56,.067,Patina,21,6);
    for(int j=0;j<8;j++){
        V d=Y*cosf(j*T/8)+Z*sinf(j*T/8);
        filament(hub,hub+d*.761,.037,Leather);
        ball(hub+d*.758,.064,Brass,6);
    }
    beam({11.37,-2.11,0},{12.67,-4.09,0},.291,Amber,Z,1.03);
    // A gilded, upturned prow with curled cheek pieces.
    V bow=hull(-1,1,0);
    V spar=bow-X*4.487+Y*1.41;
    rod(bow+X*1.77-Y*.426,spar,.152,Timber,9,1,.086);
    for(float s:signs){
        V scroll=bow+X*.153-Y*.358+Z*.347*s;
        cord(bow+X*.711-Y*2.11,scroll-X*1.44,scroll-X*1.77+Y*.83,spar,.182,Patina,19,7,1,.037);
        for(int k=0;k<2;k++){
            auto curve=[&](float u){
                float a=u*Pi*2.22f;
                return scroll+X*(k*.827+.259)+Z*(s*(.21+1.28*u))+
                       Y*(k*.863-.189)+radial(a)*(.112f+.579f*u);
            };
            strand(26,5,curve,[](float u){return .093f-.054f*u;},Filigree);
        }
    }
    lantern(spar,.89,Candle);
}


inline void lateen(V head,V tack,V clew,float amplitude,int color,bool emblem){
    // Barycentric weight is zero at every attachment point. Pack it in the
    // spare tint component on cloth and braid, so no rigid edge floats free
    // when the sail fills or the ship rides out the last catch.
    auto surface=[&](float a,float b,float offset=0.f){
        float q=1.f-a-b,belly=std::max(0.f,27.f*q*a*b);
        return head*q+tack*a+clew*b+Z*(offset+belly*amplitude)-
               Y*(.417*4*a*b)+X*(.177*4*b*q);
    };
    auto at=[&](float a,float b,float lift,int mat){
        V p=surface(a,b,lift);
        V n=norm(cross(surface(a+.001f,b,lift)-p,surface(a,b+.001f,lift)-p));
        float force=sat(27.f*a*b*(1-a-b));
        return point(p,n,mat,.219f+force*1.686f);
    };
    auto triangle=[&](int i,int j,bool second){
        const float f=1.f/34.f;
        float a=i*f,b=j*f;
        float x=(i+(second?.667f:.333f))*f,y=(j+(second?.667f:.333f))*f;
        float z=1.f-x-y;
        int m=CanvasSail;
        if(x<3.f/34||z<3.f/34||y<1.f/34)m=color;
        if((z>=3.f/34&&z<4.f/34)||i==3||j==1)m=Braiding;
        if(second)tri(at(a+f,b,0,m),at(a+f,b+f,0,m),at(a,b+f,0,m));
        else tri(at(a,b,0,m),at(a+f,b,0,m),at(a,b+f,0,m));
    };
    for(int i=0;i<34;i++)for(int j=0;i+j<34;j++){
        triangle(i,j,false);
        if(i+j<33)triangle(i,j,true);
    }
    if(emblem){
        // Transfer a compass rose from sail-plane meters into barycentric
        // coordinates. Its outline and stitches then ride the same billow.
        V s=tack-head,t=clew-head;
        float det=s.x*t.y-s.y*t.x;
        for(float side:signs){
            auto crest=[&](float angle,float r,int mat){
                V d=radial(angle)*r;
                return at(.356f+(d.x*t.y-d.y*t.x)/det,
                          .318f+(d.y*s.x-d.x*s.y)/det,.082f*side,mat);
            };
            for(int j=0;j<64;j++){
                float a=j*T/64,b=(j+1)*T/64;
                quad(crest(a,1.639,color),crest(b,1.639,color),
                     crest(b,1.759,color),crest(a,1.759,color));
                quad(crest(a,.329,Braiding),crest(b,.329,Braiding),
                     crest(b,.706,Braiding),crest(a,.706,Braiding));
                if(j%4==0){
                    float c=(j+2)*T/64,d=(j+4)*T/64;
                    tri(crest(a,.729,color),crest(c,j%16?1.26:1.529,color),crest(d,.729,color));
                }
            }
        }
    }
    // Raised sewn seams on each side of the sail.
    for(int k=1;k<9;k++)for(int j=0;j<12;j++){
        float b=k/9.f,x=j/12.f,y=(j+1)/12.f;
        for(float side:signs){
            float l=side*.015f,a=b-.0019f,h=b+.0019f;
            quad(at((1-a)*x,a,l,Stitch),at((1-a)*y,a,l,Stitch),
                 at((1-h)*y,h,l,Stitch),at((1-h)*x,h,l,Stitch));
        }
    }
    for(int i=0;i<3;i++){
        auto edge=[&](float u){
            return i==0?surface(u,0):i==1?surface(0,u):surface(u,1-u);
        };
        strand(18,5,edge,[](float){return .039f;},Weave);
    }
    for(V p:{head,tack,clew})ball(p,.123,Brass,8);
}
inline void spars(){
    V bow=hull(-1,1,0)-X*4.487+Y*1.41,stern=hull(1,1,0)+Y*.774;
    V fore{-3.43f,0,0},aft{4.51f,0,0};
    V peak=fore+Y*16.753+X*.379,mizzen=aft+Y*13.247+X*.281;
    for(int k=0;k<2;k++){
        V foot=k?aft:fore,tip=k?mizzen:peak;
        rod(foot-Y*.2,tip,.214,Timber,12,1,.09);
        for(float u:{.027f,.136f,.276f,.61f,.728f,.83f,.94f}){
            V p=mixLinear(foot,tip,u);
            disc(p,Y,.253f-.1f*u,.183,Patina,10);
        }
        V lookout=mixLinear(foot,tip,.748);
        rod(lookout-Y*.49,lookout,.313,Mahogany,12,1,.897);
        disc(lookout,Y,.931,.121,Brass,14);
        for(int j=0;j<8;j++){
            V post=lookout+az(T*j/8)*.887;
            filament(post,post+Y*.594,.037,Timber);
        }
        torus(lookout+Y*.578,Y,.884,.037,Patina,14,5);
        V peakLamp=tip+Y*.116;
        ball(peakLamp,.156,Candle,9);
        for(float side:signs){
            V low=hull(k?.553f:-.136f,1,side);
            for(float s:signs){
                V d=low+X*s*.667;
                filament(d,lookout+Z*side*.177,.042,Mahogany);
                ball(d,.141,Patina,7);
            }
            for(int j=0;j<18;j++){
                float v=(.61+j*.51)/(lookout.y-low.y);
                if(v>.968)break;
                V r=mixLinear(low,lookout+Z*side*.177,v);
                filament(r-X*(.713*(1-v)),r+X*(.713*(1-v)),.023,Weave);
            }
            V q=hull(k?.827f:-.818f,1,side);
            filament(q,tip,.039,Timber);
            ball(q,.131,Patina,8);
        }
        // The pennon keeps fluttering even at rest in the sling.
        patch(22,3,[&](float u,float v){
            return tip+X*(u*4.021f)+Y*((.15-v)*1.1*(1-.87*u)-.47+.023*sinf(T*u))
                   +Z*(.451*sinf(T*u*1.24f));
        },Streamer);
    }
    filament(bow,peak,.064,Leather);
    filament(peak,mizzen,.059,Leather);
    filament(mizzen,stern,.053,Leather);
    V a=fore+Y*1.873+Z*.592;
    V b=bow+X*1.641+Y*.067+Z*.618;
    rod(a+X*.673,b-X*.62,.075,Timber,9);
    lateen(peak-Y*1.056+Z*.592,a,b,1.26,CrimsonSail,true);
    V c=aft+Y*1.752+Z*.814,d=fore+Y*1.915+Z*1.219;
    rod(c+X*.49,d-X*.493,.069,Timber,8);
    lateen(mizzen+Z*.873-Y*1.13,c,d,1.082,CrimsonSail,false);
    lateen(mizzen-Y*1.836-Z*.813,aft+Y*2.933-Z*1.039,stern-Z*.731,.684,CrimsonSail,false);
    lateen(peak-Y*2.722-Z*1.79,bow+X*.417-Z*.736,bow+X*5.27-Z*.892,.807,CrimsonSail,false);
}
inline void craft(){
    Scope flying(move(vessel)*turn(Y,bearing),28);
    hullPlates();
    spars();
}
} // namespace vaults::yard

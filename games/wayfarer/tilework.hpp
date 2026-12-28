#pragma once
#include "world.hpp"

// The vault is assembled from locally modelled bays. Keep their indices in
// the same instancing library as the forest, so three tiers need one draw.
namespace vaults::palace {
constexpr float halfBay=5.16f;
constexpr float cornice=10.52f;
inline void pier(V p,float h,float r){
    rod(p,p+Y*h,r,Steps,12,.886,r*.821);
    for(float f:{.028f,.097f,.815f,.892f,.98f}){
        bool edge=f<.08f||f>.9f;
        disc(p+Y*h*f,Y,r*(edge?1.48:1.127),h*(edge?.074:.037),edge?Lazuli:Patina,12);
    }
    rod(p+Y*(h*.833),p+Y*(h*.999),r*.878,Chalk,8,.83,r*1.45);
    for(int i=0;i<8;i++){
        V d=az((i+.5f)*T/8);
        filament(p+Y*(h*.13)+d*r*.978,p+Y*(h*.787)+d*r*.86,r*.041,Patina);
    }
}
inline void star(V o,V a,V b,float r,int m,int rays=8){
    for(int i=0;i<rays;i++){
        float t=i*T/rays,theta=Pi/rays;
        V x=a*cosf(t)+b*sinf(t),y=a*(-sinf(t))+b*cosf(t);
        V u=o+x*(.49*r),v=o+x*r;
        V l=o+(x*cosf(theta)+y*sinf(theta))*(.41*r);
        V h=o+(x*cosf(theta)-y*sinf(theta))*(.41*r);
        triFace(l,u,v,m);triFace(v,u,h,m,.826);
    }
}
inline void bay(){
    pier(X*(-halfBay)-Y*.08,4.91,.704);
    // Two-centred lifted arch. The reveal, inlaid voussoirs, gold string
    // course and spandrel are distinct surfaces, visible from underneath.
    for(float sign:signs){
        V side=X*sign;
        auto arc=[&](float u,float t){
            V a=side*(4.19+.925*t)+Y*4.65;
            V b=side*(4.751+.635*t)+Y*6.76;
            V c=side*(3.33+.814*t)+Y*(8.005+.752*t);
            V d=Y*(9.37+.77*t);
            return cubic(a,b,c,d,u);
        };
        for(int j=0;j<15;j++){
            float u=j/15.f,v=(j+1)/15.f;
            V a=arc(u,0),b=arc(v,0),c=arc(v,1),d=arc(u,1);
            V f=Z*.817;
            ribbon(a-f,b-f,b+f,a+f,Clay,.85);
            V top=Y*cornice;
            ribbon(d+f,c+f,X*c.x+top+f,X*d.x+top+f,Steps,.538f+j*.018f);
            ribbon(a+f,b+f,c+f,d+f,j%2?Clay:Chalk,j%2?.904:1.04);
            ribbon(d-f,c-f,b-f,a-f,Brick);
            filament(a+f,b+f,.067,Patina);
            filament(d+f,c+f,.071,Filigree);
            filament(arc(u,.193)+f,arc(v,.193)+f,.048,Cobalt);
        }
        V p=side*3.736+Y*9.286+Z*.897;
        star(p,X,Y,.739,Filigree);
        disc(p,Z,.187,.052,Tile,8);
    }
    box(Y*cornice,{halfBay*2,.453,2.88},Steps);
    box(Y*(cornice-.249)+Z*1.013,{halfBay*2,.174,.314},Patina);
    box(Y*(cornice+.044)+Z*1.424,{halfBay*2,.141,.257},Tile);
    for(int i=0;i<17;i++){
        V p=X*(halfBay*(i/8.5f-.947f))+Y*(cornice-.52)+Z*.957;
        ribbon(p-X*.229,p+Y*.173,p+X*.229,p-Y*.173,i%2?Tile:Patina);
    }
}
// Kink the hanging cloth at each embroidered band; the crest is laid
// onto its actual folds so it reads from both sides of the crossing.
inline void pennant(V top,V right,float w,float h){
    V n=cross(right,Y);
    auto fold=[&](float u,float v,float lift=0){
        return top+right*(w*(u+.08f*sinf(v*3.36f)*v))
           -Y*(h*(v-.187f*powf(v,4.f)*fabsf(u)))+
           n*(lift+w*(.157*sinf(u*8+.627*v)+.16*sinf(4.1*v)));
    };
    for(int i=0;i<14;i++)for(int j=0;j<12;j++){
        float u=i/7.f-1,v=j/12.f;
        float a=(i+1)/7.f-1,b=(j+1)/12.f;
        ribbon(fold(u,v),fold(a,v),fold(a,b),fold(u,b),Damask,.89+.099*cosf(7.3*u));
        if(j==0||j==10||j==11){
            filament(fold(u,v,.024),fold(a,v,.024),.022*w,j==0?Patina:Filigree);
        }
        if(!i||i==13){
            float e=i?1:-1;
            filament(fold(e,v),fold(e,b),.024*w,Filigree);
        }
    }
    for(float face:signs)for(int i=0;i<12;i++){
        auto sun=[&](float a,float r){
            return fold(r*cosf(a),.392+.96*r*(w/h)*sinf(a),.044*w*face);
        };
        float a=i*T/12,b=(i+.5f)*T/12,c=(i+1)*T/12;
        filament(sun(a,.317),sun(b,i%3?.514:.773),.021*w,Filigree);
        filament(sun(b,i%3?.514:.773),sun(c,.317),.021*w,Filigree);
        filament(sun(a,.199),sun(c,.199),.026*w,Wheat);
    }
    rod(top-right*w*1.19,top+right*w*1.19,.077*w,Patina,9);
    for(float s:signs){
        ball(top+right*w*1.217*s,.126*w,Brass,8);
        V end=fold(.982*s,.994);
        filament(end,end-Y*w*.373,.029*w,Brass);
        ball(end-Y*w*.373,.079*w,Patina,7);
    }
}
} // namespace vaults::palace

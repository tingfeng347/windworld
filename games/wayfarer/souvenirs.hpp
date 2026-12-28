#pragma once
#include "world.hpp"

// All enamel work is modeled at unit radius. The same engraved geometry
// travels from the landscape onto the satchel, where each pin is 6 cm wide.
namespace souvenirs {
inline void enamel(int i){
    Scope tag({},14+i);
    int base[]={Cobalt,Plume,Indigo,Rug};
    disc({},Z,.966,.223,Brass,32);
    torus({},Z,.909,.094,Copper,32,6);
    for(float sign:signs){
        Scope side(turn(Y,sign<0?Pi:0));
        V front=Z*.117;
        disc(front,Z,.845,.064,base[i],32);
        torus(front,Z,.87,.058,Brass,32,6);
        for(int j=0;j<12;j++)ball(front+Z*.04+radial(T*j/12)*.767,.033,Calico,6);
        V c=Z*.177;
        if(i==0){
            // A letter with a coral wax seal.
            box(c,{1.073,.731,.083},Pearl);
            c+=Z*.052;
            for(float s:signs){
                beam(c+X*.493*s+Y*.302,c-Y*.055,.064,Lapis);
                beam(c+X*.462*s-Y*.29,c+X*.169*s-Y*.038,.052,Lapis);
            }
            disc(c-Y*.065+Z*.046,Z,.124,.061,Vermilion,12);
        }else if(i==1){
            // A fruiting mushroom and one broad cap.
            rod(c-Y*.553,c+Y*.21,.141,Linen,12,1,.075);
            orb(c+Y*.154,{.57,.367,.114},Coral,18);
            beam(c+Y*.059-X*.48,c+Y*.059+X*.48,.104,Wick);
            for(V v:{V{-.31,.266,.105},V{.051,.349,.106},V{.292,.245,.112}})
                ball(c+v,.071,Pearl,7);
            orb(c-Y*.461-X*.275,{.181,.086,.093},Moss,9);
        }else if(i==2){
            // A crescent bordering the spring's reflection.
            for(int j=0;j<22;j++){
                auto arc=[&](float a){return c+V{.452f*cosf(a),.052f+.497f*sinf(a),0};};
                float a=1.203f+j*.211f;
                rod(arc(a),arc(a+.214),.015+.145*sinf((j+.5f)*Pi/22),Wick,8);
            }
            V star=c+V{.235,.193,0};
            auto tip=[&](int j){return star+radial(T*j/8)*(j%2?.064f:.197f);};
            for(int j=0;j<8;j++)triFace(star+Z*.015,tip(j),tip(j+1),Light);
            beam(c+V{-.274,-.621,0},c+V{.274,-.621,0},.054,SeaGlass);
        }else{
            torus(c+Y*.418,Z,.127,.048,Light,10,5);
            orb(c+Y*.094,{.374,.339,.149},Honey,14);
            rod(c-Y*.203,c+Y*.116,.465,Brass,13,1,.36);
            torus(c-Y*.199,Y,.439,.052,Wick,14,5);
            ball(c-Y*.344,.106,Light,10);
            beam(c-Y*.41,c-Y*.609+X*.071,.079,Bloom);
        }
    }
}
inline void build(){
    for(int i=0;i<4;i++)enamel(i);
}
} // namespace souvenirs

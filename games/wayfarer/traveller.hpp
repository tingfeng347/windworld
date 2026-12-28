#pragma once
#include "world.hpp"

// Local forward is +Z. The walking pose, hanging lamp and scarf all share
// the same bind coordinates. Small pieces stay visible when zooming in.
namespace outfit {
inline void hood(){
    auto shell=[](float u,float v){
        float a=u*T;
        float bulge=.84f+.33f*sinf(Pi*v);
        float r=bulge*(1-.998f*powf(v,3.32f));
        r*=1+.026f*cosf(a*8+v*2)*v+.041f*cosf(3*a-.4f);
        float y=1.685f+(.221f+.032f*v)*cosf(a)*r+.034f*sinf(Pi*v)-.013f*v;
        float z=.239f-.594f*v+cosf(a)*.068f*(1-v)-v*v*.092f;
        return V{.24f*sinf(a)*r,y,z};
    };
    patch(42,18,shell,Linen,.995,1,true);
    orb({0,1.681,.155},{.209,.214,.111},Shadow,24,.62);
    for(float s:signs){
        orb({.074f*s,1.684,.261},{.018,.046,.014},Wick,12);
        orb({.078f*s,1.696,.27},{.006,.018,.007},Light,6);
    }
    auto seam=[&](float t){return shell(t,0)+Z*.008;};
    strand(43,7,seam,[](float t){return .027f+.007f*cosf(t*T);},Weave,1,Z);
    for(int i=0;i<41;i++){
        V p=seam(i/41.f);
        orb(p,{.031,.033,.033},i%4?Linen:Chalk,7,.92f+.095f*sinf(i*2.1f));
    }
    for(float u:{0.f,.25f,.5f,.75f}){
        strand(24,5,[&](float v){return shell(u,v)+V{sinf(T*u),cosf(T*u),0}*.004;},
               [](float){return .0075;},Weave,.91);
    }
    // Brass star clasp and wool tassel at the back of the hood.
    V end=shell(.5,1);
    torus(end-Z*.015,Z,.035,.009,Brass,14,5);
    for(int k=0;k<6;k++){
        V tip=end-Y*(.124+.012*(k%2))-Z*.078+az(T*k/6)*.035;
        rod(end-Y*.018-Z*.026,tip,.012,k%3?Weave:Scarlet,5,.87,.018);
    }
    ball(end-Z*.04-Y*.043,.028,Brass,9);
}
inline void coat(){
    auto cloth=[](float u,float v){
        float a=T*u;
        float folds=.021f*cosf(12*a+.41f*v)+.009f*sinf(6*a-.5f*v);
        float flare=.266f+.174f*(1-v)*(1-v)+.020f*sinf(6.36f*v);
        float r=(flare+folds*(1-.62f*v))*(1-.43f*ease(.85,1,v));
        float y=.489f+.937f*v+(.069f*cosf(2*a)+.037f*sinf(5*a+.29f))*(1-v);
        return V{sinf(a)*r,y,cosf(a)*r*(.8f+.04f*v)-.038f*(1-v)};
    };
    auto border=[&](float v0,float v1,float dist,int m,float value){
        patch(60,3,[&](float u,float v){
            return cloth(u,mixLinear(v0,v1,v))+az(T*u)*dist;
        },m,value,1,true);
    };
    patch(60,19,cloth,Linen,.96,1,true);
    border(-.007,.009,.005,Leather,.75);
    border(.016,.035,.006,Weave,1);
    border(.047,.112,.006,Indigo,1);
    border(.116,.128,.006,Brass,.95);
    border(.51,.588,.012,Leather,.84);
    for(int k=0;k<30;k++){
        auto pointOf=[&](float j,float v){
            float u=(k+j)/30.f;
            return cloth(u,v)+az(T*u)*.014f;
        };
        V a=pointOf(-.29f,.078),b=pointOf(0,.11),c=pointOf(.29f,.078),d=pointOf(0,.048);
        ribbon(a,b,c,d,k%3?Weave:Coral);
    }
    auto cape=[](float u,float v){
        float a=T*u;
        float radius=.455f-.252f*v+.028f*sinf(Pi*v)+.021f*(1-v)*cosf(9*a+v);
        float y=1.111f+.357f*v+(.075f*cosf(a)-.045f*cosf(4*a))*(1-v);
        return V{radius*sinf(a),y,radius*.771f*cosf(a)};
    };
    patch(52,13,cape,Linen,1.04,1,true);
    for(int j=0;j<2;j++)strand(58,5,[&](float t){
        return cape(t,.014f+j*.071f)+az(T*t)*.007;
    },[&](float){return j?.006f:.014f;},j?Weave:Indigo,.87);
    cord({-.14,1.15,.221},{-.053,1.06,.334},{.08,1.08,.337},{.16,1.22,.224},.011,Brass);
    disc({.015,1.129,.316},Z,.064,.021,Brass,12);
    disc({.015,1.129,.338},Z,.039,.017,Jade,8);
}
inline void bootsAndHands(){
    for(int i=0;i<2;i++){
        float s=i?1:-1;
        V hip{s*.137f,.79f,0},knee{s*.141f,.444f,.046f},heel{s*.144f,.129f,-.012f};
        {
            Scope thigh({},2+i*2);
            rod(hip,knee,.129,Ink,12,.74,.091);
            ball(knee,.096,Indigo,10);
        }
        {
            Scope shin({},3+i*2);
            rod(knee,heel,.107,Leather,14,.76,.084);
            for(float u:{.14f,.23f,.76f})disc(mixLinear(knee,heel,u),Y,.114-u*.021,.031,u<.2?Weave:Ash,13);
            orb(heel+Z*.068-Y*.026,{.11,.099,.183},Leather,16,.82);
            orb(heel+Z*.06-Y*.084,{.113,.043,.193},Ash,16,.75,X,Y,Z,.69);
            for(int k=0;k<3;k++)box(heel+Y*(.03f+k*.037f)+Z*.106,{.119,.014,.033},Weave,.812);
            disc(heel+X*s*.1+Y*.073,X,.029,.017,Brass,9);
        }
        {
            Scope arm({},6+i);
            V a{s*.28f,1.31f,0},b{s*.381f,1.035f,.04f},c{s*.402f,.87f,.184f};
            rod(a,b,.109,Linen,14,.95,.126);
            orb(b,{.125,.123,.131},Linen,14,.95);
            rod(b,c,.124,Linen,13,1,.096);
            V axis=norm(c-b);
            disc(c-axis*.051,axis,.116,.076,Indigo,14);
            disc(c-axis*.075,axis,.119,.016,Weave,13);
            disc(c-axis*.026,axis,.116,.021,Weave,13);
            orb(c+axis*.047,{.073,.089,.092},Leather,12,.74);
            ball(c+axis*.066+Z*.077-X*.043*s,.043,Leather,8);
        }
        cord({s*.165f,.94f,-.23f},{s*.35f,1.56f,-.35f},{s*.24f,1.48f,.23f},{s*.12f,.92f,.23f},.029,Leather,14,6);
    }
}
inline void satchel(){
    rounded({0,1.034,-.357},{.536,.496,.261},.07,Leather,.82,2);
    rounded({0,1.132,-.464},{.556,.217,.117},.049,Timber,.715,2);
    rounded({0,.921,-.487},{.294,.186,.091},.037,Leather,.94,2);
    for(float s:signs){
        rounded({s*.286f,.967,-.343},{.125,.249,.184},.043,Leather,1,1);
        box({s*.185f,1.022,-.527},{.049,.387,.028},Ash,.69);
        rounded({s*.186f,1.012,-.548},{.076,.086,.028},.013,Brass,.94,1);
        box({s*.186f,1.012,-.569},{.039,.041,.017},Leather);
        for(int j=0;j<7;j++)ball({s*.249f,1.061f+j*.021f,-.517f},.0075,Weave,5);
    }
    rod({-.326,1.30,-.417},{.326,1.30,-.417},.105,Weave,18,.84);
    for(float s:signs){
        disc({s*.191f,1.3,-.417},X,.112,.048,Leather,14);
        for(int k=0;k<3;k++)torus({s*.33f,1.30,-.417},X,.024+k*.029,.007,Leather,14,4);
    }
    V p{0,1.127,-.535};
    disc(p,Z,.086,.044,Brass,20);
    disc(p-Z*.029,Z,.069,.02,Indigo,18);
    // Facet the compass around a single boss so the tips never overlap.
    auto tip=[&](int i){
        float r=i%2?.019f:i%4?.043f:.065f;
        return p-Z*.049+radial(T*i/16)*r;
    };
    for(int i=0;i<16;i++)triFace(p-Z*.061,tip(i),tip(i+1),i%2?Brass:Wick);
    disc(p-Z*.061,Z,.012,.012,Copper,8);
    {
        Scope light({},9);
        const V lamp{.357,.869,-.422};
        torus(lamp+Y*.222,Z,.077,.012,Brass,16,5);
        rod(lamp-Y*.131,lamp+Y*.132,.096,Light,10);
        for(float s:signs){
            disc(lamp+Y*s*.133,Y,.128,.038,Ash,10);
            rim(lamp+Y*s*.108,Y,.105,.014,.017,Brass,10);
        }
        for(int i=0;i<6;i++){
            V q=lamp+az(i*T/6)*.106;
            rod(q-Y*.139,q+Y*.139,.011,Leather,5);
        }
        rod(lamp+Y*.15,lamp+Y*.201,.134,Brass,8,1,.043);
        disc(lamp-Y*.163,Y,.074,.034,Brass,9);
    }
}
inline void scarf(){
    for(int i=0;i<3;i++){
        auto at=[&](float u){
            float t=u*T;
            return az(t)*(.251f+.019f*cosf(t*2+i))+Y*(1.413f+.039f*i+.043f*sinf(t+.7f*i));
        };
        strand(34,7,at,[&](float u){return .049f+.009f*sinf(3*T*u);},Scarlet,.71f+i*.156f);
    }
    orb({-.209,1.479,-.203},{.096,.109,.092},Scarlet,14,.78);
    // The two flexible strips share joint 8. On this joint we store
    // (strip, signed breadth, distance) in bind space. The vertex stage
    // wraps both faces and the embroidery over the same bending spine.
    Scope cloth({},8);
    for(int k=0;k<2;k++){
        auto coords=[&](float u,float v,float lift=0.f){
            float cut=(1-std::abs(v))*ease(.87f,1.f,u)*.046f;
            return V{(k?.5f:-.5f)+lift,v,(u-cut)*1.5f};
        };
        // Give the hem a warm edge and use a darker warp on the return.
        for(int side:{-1,1}){
            patch(48,8,[&](float u,float v){
                return coords(u,2*v-1,side*.015625f);
            },Scarlet,(k?.814f:.978f)*(side>0?1.f:.871f),side);
            for(float s:signs){
                patch(44,1,[&](float u,float v){
                    return coords(u,s*(.921f+.042f*v),side*.03125f);
                },Coral,.951);
            }
            for(float a:{.839f,.879f})patch(2,10,[&](float u,float v){
                float dx=.026f*(1-std::abs(2*v-1));
                return coords(a+dx+u*.014f,2*v-1,side*.046875f);
            },Weave,1);
            for(int j=0;j<3;j++){
                float y=(j-1)*.54f;
                auto p=[&](float u,float v){return coords(u,y+v,side*.046875f);};
                ribbon(p(.759,0),p(.788,.196),p(.814,0),p(.788,-.196),j==1?Linen:Weave);
            }
        }
        for(float edge:signs)patch(48,1,[&](float u,float v){
            return coords(u,edge,(2*v-1)*.015625f);
        },Scarlet,.69);
        patch(1,10,[&](float u,float v){
            return coords(1,2*v-1,(2*u-1)*.015625f);
        },Scarlet,.726);
    }
}
}
inline void traveller(){
    Scope body({},1);
    outfit::bootsAndHands();
    outfit::coat();
    outfit::hood();
    outfit::satchel();
    outfit::scarf();
}

inline Frame walkingPose(int id,float t){
    float swing=sinf(t);
    if(id>=2&&id<=5){
        int i=(id-2)/2;
        float s=i?1:-1,phase=t+Pi*i;
        V hip{s*.137f,.79f,0},knee{s*.141f,.444f,.046f};
        // Heel lift is confined to the returning leg.
        float lift=std::max(0.f,cosf(phase));
        Frame leg=turn(X,-.52f*sinf(phase)-.32f*lift,hip);
        return id%2?leg*turn(X,.81f*lift,knee):leg;
    }
    if(id==6||id==7){
        float s=id==7?1:-1;
        return turn(X,-s*.51f*swing,{s*.28f,1.31f,0});
    }
    if(id==9)return turn(Z,.29f*swing,{.27,1.23,-.42});
    return turn(Y,.074f*swing,{0,.94,0});
}


// Alternate knees and contralateral hands. The climb phase is driven by the
// height of the feet, so descending retraces the same holds and pausing keeps
// all four limbs in the grip pose. Both sets of clips share the same skeleton.
inline Frame climbingPose(int id,float t){
    if(id>=2&&id<=5){
        int i=(id-2)/2;
        float s=i?1:-1,q=.5f+.5f*sinf(t+Pi*i);
        V hip{s*.137f,.79f,0},knee{s*.141f,.444f,.046f};
        Frame leg=turn(X,-.27f-1.15f*q,hip);
        return id%2?leg*turn(X,.46f+1.6f*q,knee):leg;
    }
    if(id==6||id==7){
        float s=id==7?1:-1;
        return turn(X,-1.48f-s*.523f*sinf(t),{s*.28f,1.31f,0});
    }
    if(id==9)return turn(Z,.19f*sinf(t),{.27,1.23,-.42});
    return turn(X,.079f,{0,.82f,0})*turn(Y,.045f*sinf(t),{0,.94,0});
}

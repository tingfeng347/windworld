#pragma once
#include "windwork.hpp"

namespace windfigures::fish {
// Tangents run from mouth to tail. Use the same curved frame for skin,
// individual scales, gill plates and the roots of the fins.
inline V spine(float t){
    V crown{2.86f,1.493f,.368f},middle{-1.846f,.41f,-.186f},tail{-.713f,-2.319f,.16f};
    if(t<.57f)return cubic(crown,{1.516f,2.301f,.137f},{-1.139f,3.657f,-.314f},middle,t/.57f);
    return cubic(middle,{-2.379f,-2.039f,-.09f},{-1.47f,-2.155f,.291f},tail,(t-.57f)/.43f);
}
inline float girth(float t){
    return .185f+.918f*powf(std::max(0.f,sinf(Pi*powf(sat(t),.638f))),.696f)*(1-.21f*t);
}
inline Frame crossSection(float t){
    V v=norm(spine(t+.001f)-spine(t-.001f)),d=norm(cross(v,Z));
    return {d,cross(d,v),v,spine(t)};
}
inline V skin(float t,float phi,float dy=0){
    float r=girth(t)+dy;
    return crossSection(t)({r*cosf(phi),r*.768f*sinf(phi),0});
}
inline void scales(){
    patch(22,38,[](float u,float v){return skin(v,T*u);},KoiRed,.813f,1,true);
    for(int row=-5;row<=6;row++){
        float phi=row*T/12;
        int n=12;
        for(int i=0;i<n;i++){
            float t=.218f+(i+.56f*(row%2!=0))*.0604f;
            int material=abs(row)==6?ScalePearl:abs(row)==5?Orpiment:((i+row*row)%5<2?KoiRed:Orpiment);
            if(abs(row)>=2&&(i+row*row)%7==1)material=ScalePearl;
            auto scallop=[=](float u,float v){
                float a=(v-.5f)*Pi;
                float q=t+.026f*u+.033f*u*cosf(a);
                return skin(q,phi+.31f*sinf(a),.011f+.047f*u*(1.3f-.4f*fabsf(sinf(a))));
            };
            patch(3,5,scallop,material,.933f+.149f*sinf(i*1.971f+phi));
            wire(6,[&](float t){return scallop(1,t);},.0159f,GoldLeaf,1.22f,4);
        }
    }
    for(float s:signs){
        patch(10,12,[&](float u,float v){
            return skin(u*(.172f+.092f*sinf(Pi*v)),s*Pi*v,.032f);
        },ScalePearl,.965f);
        patch(9,8,[&](float u,float v){
            return skin(u*(.229f+.017f*cosf(v*Pi)),s*v*1.359f,.056f);
        },KoiRed);
        wire(14,[&](float t){return skin(.189f+.063f*sinf(t*Pi),s*t*Pi,.056f);},.043f,SunBrass);
        wire(11,[&](float t){return skin(.174f+.058f*sinf(t*Pi),s*t*Pi,.056f);},.021f,GoldLeaf);
        V p=skin(.091f,s*1.487f);
        V facing=norm(V{.246f,.123f,s});
        ball(p,.214f,KoiRed,12);
        disc(p+facing*.138f,facing,.18f,.087f,RavenPaper,18);
        torus(p+facing*.161f,facing,.175f,.033f,GoldLeaf,22,5);
        orb(p+facing*.172f,V{.113f,.118f,.076f},Visor,12);
        ball(p+facing*.242f+V{.033f,.049f,0},.033f,ArcGem,7);
        V start=skin(.017f,s*2.36f);
        cord(start,start+V{.771f,-.319f,s*.18f},start+V{.376f,-1.167f,s*.64f},
             start+V{-.214f,-1.213f,s*1.047f},.036f,GoldLeaf,16,5,1.22f,.004f);
    }
    V face=-crossSection(0).z;
    disc(spine(0),face,.174f,.069f,ClockBronze,12);
    torus(spine(0),face,.171f,.04f,Orpiment,16,6);
}

// Interpolate three cubic splines across each silk fin. Fine raised
// rays run from a common joint to the scalloped, gold-edged tips.
inline void fin(V root,V middle,V edge,V left,V right,V bend,int m,float thickness=1){
    auto sail=[&](float u,float v){
        float k=2*v-1;
        V p=cubic(root,middle+left*(k*.47f),edge+left*k,edge+right*k,u);
        return p+bend*(u*(.4f-.71f*k*k)+.15f*sinf(v*6*Pi)*u)
            +(middle-root)*(.127f*u*u*cosf(k*Pi*1.3f));
    };
    patch(18,14,sail,m,1.041f);
    for(int i=0;i<=6;i++){
        bool outer=i==0||i==6;
        wire(16,[&](float t){return sail(t,i/6.f);},(outer?.031f:.014f)*thickness,
             outer?GoldLeaf:Orpiment,outer?1.18f:1,4);
    }
    wire(16,[&](float v){return sail(1,v);},.016f*thickness,GoldLeaf,1.12f,4);
}
inline void koi(){
    Scope fish({},body);
    scales();
    fin(skin(.214f,0),{.097f,5.076f,-.423f},{-2.54f,3.596f,-.139f},
        {.309f,1.007f,.171f},{-.912f,.486f,.184f},{.381f,.627f,-.833f},KoiRed);
    fin(skin(.423f,0),{-3.289f,2.873f,.142f},{-3.346f,.271f,.214f},
        {-.679f,-.233f,.36f},{.097f,-.96f,.261f},{-1.28f,.471f,.258f},FinRose);
    fin(skin(.63f,0),{-3.558f,-.186f,-.087f},{-2.517f,-2.271f,.151f},
        {-.38f,-.032f,.139f},{.479f,-.563f,.368f},{-.843f,.491f,.047f},KoiRed);
    for(float s:signs){
        Scope pectoral({},s<0?156:157);
        V a=skin(.257f,s*2.03f);
        fin(a,a+V{-.219f,-.85f,s*.981f},a+V{-1.193f,-1.437f,s*1.379f},
            {.467f,-.29f,s*.37f},{.674f,-.691f,s*.592f},{-.723f,-.65f,s*.43f},Orpiment,.81f);
        V b=skin(.651f,s*2.35f);
        fin(b,b+V{.47f,-.34f,s*.721f},b+V{.942f,-1.42f,s*.613f},
            {.372f,.266f,s*.401f},{.353f,.317f,s*.04f},{.326f,.665f,s*.422f},FinRose,.69f);
    }
    V a=spine(1);
    Scope tail({},158);
    ball(a,.251f,SunBrass,11);
    fin(a,{1.22f,-1.951f,.613f},{3.417f,-1.965f,.947f},
             {-.131f,.884f,.352f},{.957f,-.396f,.591f},{-.312f,1.64f,-.434f},KoiRed);
    fin(a,{1.461f,-2.56f,.238f},{2.93f,-3.175f,.009f},
             {.332f,.558f,-.411f},{.93f,.18f,.267f},{-.492f,.597f,.743f},Orpiment);
    fin(a,{1.155f,-3.171f,-.362f},{1.927f,-4.641f,-.684f},
             {.616f,.128f,-.54f},{.72f,.278f,-.174f},{.898f,.271f,-.853f},FinRose);
}
}

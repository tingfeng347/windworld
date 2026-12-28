#pragma once
#include "windwork.hpp"

namespace windfigures {
// A folded blade with a central ridge. The leading and trailing edges are
// separate from the silhouette so adjacent feathers cast slivers of shadow.
inline void feather(V root,V end,V span,V lift,int m,float tone,bool gilt=false){
    auto sheet=[=](float t,float v){
        float g=powf(std::max(.001f,sinf(t*Pi)),.654f),u=2*v-1;
        return mixLinear(root,end,t)+span*((.12f*(1-t)+g)*u)
               +lift*(g*(1-.83f*fabsf(u))-.19f*t);
    };
    patch(7,4,sheet,m,tone);
    if(gilt)wire(8,[&](float t){return sheet(t,1);},.011f,GoldLeaf,.828f,4);
}
inline void fan(float s){
    Scope wing({},s>0?156:157);
    if(s<0){local=local*move({0,0,-.46f})*Frame{X,Y,Z*1.144f}*move({0,0,.46f});}
    V shoulder{.346f,.283f,s*.46f},elbow{.34f,.691f,s*2.89f};
    V mid{.913f,.704f,s*4.02f},tip{.12f,.912f,s*6.56f};
    auto front=[&](float t){return cubic(shoulder,elbow,mid,tip,t);};
    auto cover=[&](float t,float v){
        return front(t)+V{-1.59f*v*(1.f-.66f*t),.086f*sinf(v*Pi)-.27f*v,s*(-.24f*v+.113f*sinf(t*Pi))};
    };
    patch(16,6,cover,DovePaper,.94f);
    wire(16,front,.063f,SunBrass);
    wire(15,[&](float t){return front(t)+Y*.05f;},.021f,GoldLeaf);
    for(int i=0;i<11;i++){
        float t=(float(i)+.44f)/11;
        V base=cover(.061f+.632f*t,.29f);
        V end=V{-1.66f-1.235f*sinf(t*Pi)+1.71f*t, -.627f+1.38f*t*t, s*(1.08f+5.88f*t)};
        feather(base,end,V{-.45f*t,0,s*(.567f-.39f*t)},Y*.256f,i%4==1?DovePaper:MoonPaper,.81f+.21f*t,i%3==1);
    }
    for(int i=0;i<9;i++){
        float t=(i+.47f)/9;
        V base=front(.024f+.784f*t)+Y*.047f;
        V end=V{-1.267f-.61f*sinf(t*Pi)+1.393f*t, -.365f+1.074f*t*t, s*(1.116f+5.3f*t)};
        feather(base,end,V{-.338f*t,0,s*(.455f-.19f*t)},Y*.338f,MoonPaper,.923f-.12f*(i%3),i%2==0);
        feather(base-Y*.044f,end-Y*.112f,V{-.31f*t,0,s*(.424f-.18f*t)},-Y*.242f,MoonPaper,.86f-.08f*(i%3));
    }
    for(int i=0;i<7;i++){
        float t=i/7.f;
        V a=front(.016f+.773f*t);
        V e=cover(.157f+.75f*t,.82f)+Y*.112f;
        feather(a,e,V{-.21f*t,0,s*.463f},Y*.239f,i%3?MoonPaper:DovePaper,1.047f,true);
    }
    gear(shoulder+Z*(s*.208f),Z*s,.349f,8);
    cord(shoulder,elbow,mid,tip,.032f,GoldLeaf);
    for(int i=1;i<5;i++)ball(front(i/5.f),.082f,GoldLeaf,6);
}
inline void sash(float s){
    Scope cloth({},158);
    auto fabric=[=](float t,float v){
        float shift=t*7.75f+s*.912f;
        V p{-1.4f-8.21f*t,.18f-.69f*t+.441f*sinf(shift)+s*.346f*t,s*(.25f+.76f*t)+.293f*sinf(shift-.883f)};
        float phase=-.38f+.57f*sinf(shift);
        return p+(Y*cosf(phase)+Z*sinf(phase))*((v-.5f)*(.264f+.238f*sinf(Pi*t)))
               +V{.213f*fabsf(v-.48f)*t,0,.031f*sinf(Pi*v)};
    };
    patch(38,6,fabric,RedSilk,s>0?1.15f:.87f);
    for(float edge:{.046f,.896f})
        wire(34,[&](float t){return fabric(t,edge);},.0103f,GoldLeaf,.84f,4);
}
inline void crane(){
    Scope hull({},body);
    orb(O,{1.637f,.73f,.734f},DovePaper,24,.79f);
    // Down, shell plates and an exposed gear around the shoulder axle.
    egg({-.887f,.176f,0},{1.74f,.247f,0},.796f,.827f,MoonPaper,24,1.034f);
    for(float s:signs){
        V axis=Z*s;
        V anchor{-.444f,-.179f,.748f*s};
        disc(anchor,axis,.734f,.105f,ClockBronze,32);
        torus(anchor,axis,.723f,.052f,GoldLeaf,32,6);
        gear(anchor+axis*.107f,axis,.635f,16);
        for(int i=0;i<5;i++){
            float z=s*(.21f+i*.132f);
            V a{1.21f,.068f,z*.7f},e{-.68f+i*.203f,-.857f+i*.072f,z};
            feather(a,e,V{.015f,.042f,s*.131f},-Y*.326f,i%2?MoonPaper:DovePaper,1.09f,true);
        }
        for(int i=0;i<5;i++){
            float t=i/4.f;
            V a{.913f,.55f-.63f*t,s*.45f};
            V e{-.411f+.653f*t,-.36f-.587f*t,s*(.78f-.39f*t)};
            feather(a,e,V{.032f,.26f,s*.075f},Z*(s*.228f),MoonPaper,1.f-.09f*t,true);
        }
        // Two jointed, trailing legs with three linear toes.
        V p{-.268f,-.27f,s*.363f},jointP{-1.36f,-.94f,s*.319f},ankle{-3.24f,-1.55f,s*.51f};
        rod(p,jointP,.096f,ClockBronze,8,.96f,.055f);
        ball(jointP,.138f,GoldLeaf,9);
        rod(jointP,ankle,.055f,SunBrass,7,1,.032f);
        ball(ankle,.078f,GoldLeaf,7);
        for(int i=-1;i<=1;i++)
            cord(ankle,ankle-X*.186f,ankle+V{-.31f,-.13f,i*.062f},ankle+V{-.51f,-.102f+.051f*i,i*.147f},
                 .029f,GoldLeaf,5,4,1,.002f);
        fan(s);sash(s);
    }
    for(int k=-3;k<=3;k++){
        float t=k/3.f;
        feather({-.742f,.235f,.21f*t},{-2.776f+.63f*t*t,.656f-.624f*fabsf(t),1.05f*t},
                {-.042f,0,.31f},Y*.361f,k%2?DovePaper:MoonPaper,.973f,true);
    }
    // An S neck. The two halves share position and tangent at the elbow.
    auto neck=[](float t){
        V a{.82f,.29f,0},b{2.07f,1.839f,0},c{2.57f,3.138f,0};
        return t<.5f?cubic(a,{1.76f,.277f,0},{2.55f,.88f,0},b,2*t):
                     cubic(b,{1.59f,2.798f,0},{1.84f,3.184f,0},c,2*t-1);
    };
    auto width=[](float t){return .144f+.41f*sq(1-t)*sq(1-t)+.079f*ease(.79f,1,t);};
    strand(42,14,neck,width,MoonPaper,1.04f,Z);
    for(float s:signs){
        wire(26,[&](float t){return neck(t)+Z*(s*width(t));},.032f,RavenPaper);
        wire(24,[&](float t){return neck(t)+Z*(s*width(t)*.946f)+X*.06f;},.014f,GoldLeaf);
    }
    torus(neck(.42f),norm(neck(.43f)-neck(.41f)),width(.42f),.029f,GoldLeaf,18,5);
    V head=neck(1);
    orb(head,{.472f,.284f,.284f},MoonPaper,18);
    orb(head+V{-.017f,.219f,0},{.349f,.132f,.209f},RedSilk,16,1.2f);
    for(float s:signs){
        V eye=head+V{.151f,.049f,s*.248f};
        egg(head+V{-.391f,.053f,.169f*s},eye+X*.133f,.04f,.114f,RavenPaper,12);
        ball(eye,.089f,GoldLeaf,11);
        ball(eye+Z*(s*.041f),.071f,Visor,10);
        ball(eye+V{.025f,.026f,s*.084f},.016f,ArcGem,6);
        cord(head,head-X*.602f,head+V{-.802f,.26f,s*.133f},head+V{-1.34f,.071f,s*.312f},.063f,MoonPaper,15,6,1.12f,.001f);
    }
    V tip=head+V{1.71f,.067f,0};
    rod(head+X*.331f,tip,.142f,GoldLeaf,8,1.19f,.009f);
    rod(head+V{.318f,-.068f,0},tip-Y*.019f,.091f,ClockBronze,7,1,.007f);
}
}

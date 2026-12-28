#pragma once
#include "shelters.hpp"
#include "souk.hpp"

namespace wilds::post {
using namespace craft;
constexpr float rx=5.24f,rz=4.52f,wall=4.68f;
inline void layout(){foundation(-20,14,.431f,rx,rz);}
inline void linkUp(){
    shelterStop("雪线邮局",{.27,0,.08},{.73,1.63,-3.76},{2.04,1.069,-3.02},{-2.698,8.18,-3.787});
    path(1,shelter.id,{shelter.base({0,0,6.82}),shelter.base({0,0,3.34})},1.24f);
}
inline void logs(float left,float right,int lo=0,int hi=12){
    float w=right-left;
    for(int i=lo;i<hi;i++){
        V a{left,(i+.5f)*wall/12,0},b=a+X*w;
        rod(a,b,.214,i%4?Timber:Bark,10,rnd(.59,.821));
    }
}
inline void window(float center,float w){
    Scope arch(move(X*center));
    logs(-w,w,0,3);logs(-w,w,10);
    for(float s:signs){
        box({s*w,2.534f,0},{.191,2.94,.546},Mahogany);
        box({0,2.535f+s*1.336f,0},{2*w+.47f,.186f,.613f},Bark);
        box({0,2.535f+s*1.198f,.055},{2*w,.079f,.194},Timber);
        box({s*w*.471f,2.53,0},{.063,2.391,.092},Timber,.76);
    }
    box({0,2.53,0},{.093,2.391,.128},Bark);
    box({0,2.924,0},{2*w,.061f,.116},Bark);
    box({0,1.26,.28},{2*w+.44f,.104f,.214},Snow);
    box({0,1.107,-.22},{2*w+.69f,.155f,.42},Timber);
}
inline void shell(){
    // The mail office and its ice-arch view share one foundation. The
    // window jambs, corner posts and roof all cast real directional shadows.
    boards(rx,rz);
    for(float s:signs){
        for(float t:signs){
            auto p=X*rx*s+Z*rz*t;
            box(p+Y*2.423,{.44,4.97,.44},Bark,.715);
            for(float h:{.44f,3.937f})box(p+Y*h,{.47,.19,.471},Patina,.61);
        }
        Scope facade(move(Z*s*rz)*turn(Y,s>0?0:Pi));
        if(s>0){
            for(float t:signs){
                logs(t<0?-rx:1.68f,t<0?-1.68f:rx);
                box({t*1.68f,1.86,0},{.292,3.78,.59},Mahogany);
                box({t*1.564f,1.78,.188},{.112,3.51,.22},Timber);
                for(float h:{.22f,3.29f})box({t*1.705f,h,0},{.46,.179,.61},Patina);
                Scope leaf(move({t*1.632f,0,.318})*turn(Y,-t*1.12));
                V center=X*t*.771+Y*1.74;
                for(int k=-2;k<=2;k++)box(center+X*k*.308,{.3,3.431,.151},Timber,.69+.025*k);
                for(float h:{-.97f,.971f}){
                    V beam=center+Y*h;
                    box(beam,{1.6,.179,.19},Bark);
                    for(float x:{-.581f,.577f})disc(beam+X*x+Z*.098,Z,.062,.029,Patina,9);
                }
                for(float r:signs)torus(center+X*t*.57+Z*r*.176,Z,.096,.022,Brass,16,5);
            }
            logs(-1.69f,1.69f,9);
            box({0,3.551,0},{3.88,.27,.613},Bark,.76);
        }else logs(-rx,rx);
        for(int i=0;i<9;i++){
            float half=rx*(1-(i+.13f)/9.f);
            box({0,wall+(i+.5f)*.381f,0},{2*half,.375f,.287},Timber,rnd(.54,.72));
        }
        box({0,wall,0},{2*rx+.41f,.394f,.516},Mahogany);
        if(s<0)continue;
        // A wax-sealed envelope rather than lettering on the fascia.
        box({0,4.32,.312},{3.18,.984,.206},Rug);
        for(float t:signs)box({0,4.32f+t*.481f,.41},{3.29,.076,.126},Brass);
        {
            Scope sign(move({0,4.331,.446})*turn(X,Pi*.5f));
            paper(O,0,1.154,Letter);
        }
        for(float t:signs){
            V a{t*2.29f,3.18,.675};
            rod(a-Z*.731+Y*.162,a+Y*.162,.043,Patina,8);
            lantern(a-Y*.32,1.06);
        }
    }
    for(float s:signs){
        Scope side(move(X*rx*s)*turn(Y,s*Pi/2));
        if(s>0){
            logs(-rz,-2.43);logs(2.43,rz);
            window(0,2.43);
        }else{
            logs(-rz,-2.82);logs(.42,rz);
            window(-1.2,1.62);
        }
    }
    for(float s:signs){
        for(int i=0;i<22;i++){
            V ridge=Y*7.91+Z*((i-10.5f)*.491f);
            V eave=Y*4.211+X*s*6.182+Z*ridge.z;
            V up=norm(Y*6.182+X*s*3.699);
            beam(ridge,eave,.171,Plank,Z,.482,rnd(.58,.814));
            beam(ridge+up*.226,eave+up*.226,.328,Snow,Z,.497,rnd(.88,1.03));
        }
        for(int i=0;i<7;i++){
            float z=(i-3)*1.784f;
            V ridge{0,7.862f,z},eave{s*6.186f,4.116f,z};
            beam(ridge,eave,.326,Bark,Z,.264,.83);
            if(i%2){
                beam({s*rx,3.332f,z},{s*3.81f,4.532f,z},.19,Bark);
                box({s*5.02f,2.22f,z},{.31,4.73,.293},Mahogany);
                box({0,4.54f,z},{10.69f,.302f,.25},Bark,.745);
            }
        }
        box({s*6.128f,4.219f,0},{.33,.39,10.989},Bark);
        for(int k=0;k<39;k++){
            V p=X*6.221*s+Z*rnd(-5.39,5.39)+Y*4.32;
            rod(p,p-Y*rnd(.32,1.071),rnd(.033,.084),Ice,6,.96,.004);
        }
        for(int k=0;k<22;k++){
            float f=rnd(.049f,.981f);
            V tip{6.14f*s*f,7.912f-3.674f*f,5.352f};
            rod(tip,tip-Y*rnd(.362,.93),rnd(.036,.09),Glacial,6,1,.004);
        }
    }
    rod({0,8.163,-5.464},{0,8.163,5.464},.221,Snow,12);
    box({0,7.736,0},{.52,.411,11.151},Mahogany);
    for(float x:{-3.22f,.218f,3.372f})pendant({x,3.274,1.784},1.244,.97);
}

inline void hearth(){
    Scope left(move({-2.698,0,-3.787}));
    for(int row=0;row<23;row++){
        float y=row*.34f+.17f;
        int n=(row<8?8:row<11?6:4)+(row&1);
        float w=row<8?3.42f:(row<11?6.68f-.419f*row:1.764f);
        for(int i=0;i<n;i++){
            float x=w*((i+.5f)/n-.5f);
            float inset=row>1&&row<7&&abs(x)<1.051?1.24f:row>10?.286f:.017f;
            float d=1.516f-inset+rnd(-.024,.034);
            rounded({x,y,(d-1.42f)*.5f},{w/n-.009f,.338f,d},.042,Stone,rnd(.58,.91),1);
        }
    }
    box({0,8.017f,0},{2.013,.407,1.563},Ash);
    box({0,8.251f,0},{2.069,.106,1.653},Snow);
    box({0,8.312f,0},{1.36,.044,.972},Shadow,.28);
    box({0,2.736,.61},{3.8,.3,.937},Mahogany);
    box({0,.376,.838},{3.492,.341,1.141},Ash);
    box({0,.584,.762},{3.646,.142,1.374},Stone,.89);
    for(int j=0;j<11;j++){
        float a=.027f+j*.091f;
        V radial=norm(X*cosf(Pi*a)+Y*sinf(Pi*a));
        box(Y*1.43+radial*1.055+Z*.838,{.327,.468,.273},Stone,rnd(.728,1.07),cross(Z,radial),radial,-Z);
    }
    for(int i=0;i<66;i++){
        V p{rnd(-.92,.92),.689f,rnd(.089,1.107)};
        orb(p,{.131,.079,.097},i%4?Ember:Light,6,rnd(.61,1.42));
    }
    for(int i=0;i<8;i++){
        float s=i%2?-1.f:1.f;
        V a{s*.839f,.719f+i*.015f,.437f+.14f*(i%4)},b{-s*.51f,.828f+i*.049f,.842f-.14f*(i%4)};
        rod(a,b,.107,Ash,9,.64);
        disc(a,norm(a-b),.096,.021,Timber,9,.81);
    }
    {
        Scope fire({},30);
        for(int i=0;i<37;i++){
            V p{rnd(-.842,.842),.694f,rnd(.21,.984)};
            float h=rnd(.439,1.28)*(1-.486*abs(p.x)),r=rnd(.084,.182);
            patch(6,5,[&](float a,float k){
                return p+Y*k*h+X*(h*.148f*k*sinf(k*6+i))+az(a*T)*r*(.71+.343*sinf(4*k))*(1-k);
            },i%3?Light:Ember,rnd(.72,1.132),1,true);
        }
    }
    illuminate({0,1.34,1.09},6.18);
    for(int i=0;i<3;i++){
        V p{-.893f+i*.279f,2.901,.674};
        float h=.292f+.106f*i;
        rod(p,p+Y*h,.083,Linen,9);
        orb(p+Y*(h+.088),{.051,.109,.051},Light,8);
    }
    vase({.931,2.905,.687},.194,.44,Jade);
    lanternGrass({.931,3.274,.687},Damask);
    // Stack of split wood, under the narrow window.
    for(int j=0;j<5;j++)for(int i=0;i<6-j;i++){
        V a{-1.92f,j*.232f+.19f,1.621f+i*.28f+j*.133f};
        float d=rnd(.691,1.142);
        rod(a,a+X*d,.151,Bark,9);
        disc(a+X*d,X,.123,.021,Timber,9);
    }
}
inline void sorting(){
    table({2.01,0,-3.456},4.132,1.444,1.037);
    // Recessed sorting slots in the back wall. Individual packets share
    // the same seal as the animated envelope under the hand press.
    V origin{2.089f,1.071f,-3.926f};
    box(origin+Y*1.328-Z*.232,{4.241,2.659,.112},Mahogany,.527);
    for(int k=0;k<=5;k++){
        box(origin+Y*k*.517,{4.29,.084,.73},Timber,.721);
        if(k==5)break;
        for(int j=-3;j<=3;j++){
            V a=origin+X*(j*.589)+Y*(k*.517+.055);
            if((k+j+6)%6==3)continue;
            if((k*3+j+6)%5==2){
                parcel(a-Z*.013,.11,.453,.284,.442,Calico);
                continue;
            }
            for(int t=0;t<1+(13+j+k*3)%4;t++){
                box(a+Y*(.041*t+.027)+Z*rnd(.081,.212),{rnd(.356,.5),.041,rnd(.26,.351)},t%2?Weave:Letter);
            }
            if((k*2+j+4)%4==1){
                Scope envelope(move(a+Y*.247+Z*.351)*turn(X,1.25));
                paper(O,.051,.516);
            }
        }
    }
    for(int k=0;k<=7;k++)box(origin+Y*1.31+X*(k-3.5)*.589,{.084,2.789,.648},Bark);
    for(int j=0;j<4;j++)parcel(origin+Y*2.65+X*(j*1.02-1.47),j*.055-.074,rnd(.671,.848),rnd(.413,.66),.51);
    auto pad=V{2.04,1.037,-3.02};
    box(pad+Y*.013,{1.217,.035,.76},Jade,.61);
    {
        Scope letter({},29);
        paper(pad+Y*.036,-.081,.748,Letter,false);
        Scope seal({},31);
        disc(pad+Y*.082+Z*.089,Y,.066,.023,Lacquer,14);
        rim(pad+Y*.098+Z*.089,Y,.052,.009,.006,Brass,12);
        disc(pad+Y*.104+Z*.089,Y,.022,.003,Brass,6);
    }
    for(float s:signs){
        for(float t:signs){
            V corner=pad+X*.539*s+Z*.308*t+Y*.034;
            rim(corner,Y,.042,.006,.004,Filigree,16);
            disc(corner,Y,.014,.006,Brass,6);
        }
        box(pad+Z*.343*s+Y*.032,{1.148,.004,.009},Brass);
        box(pad+X*.575*s+Y*.032,{.01,.004,.691},Brass);
    }
    auto stamp=pad+Z*.089+Y*.442;
    {
        Scope press({},28);
        disc(stamp,Y,.092,.093,Patina,18);
        lathe(stamp,Y,{{.094,.046},{.103,.096},{.036,.119},{.058,.198},{.102,.272},{.088,.339},{0,.37}},Lacquer,14);
        for(float y:{.012f,.103f})rim(stamp+Y*y,Y,.093,.009,.015,Brass,14);
    }
    V shaft=stamp-Z*.414;
    for(float t:signs){
        rod(stamp+X*.084*t+Y*.032,shaft+X*.116*t+Y*.032,.018,Brass,7);
        bolt(stamp+X*.084*t+Y*.032,Z,.024,Patina);
    }
    rod(shaft-X*.116+Y*.032,shaft+X*.116+Y*.032,.026,Patina,9);
    rod(shaft+Y*.153,shaft-Y*.416,.039,Patina,9);
    disc(shaft-Y*.384,Y,.091,.046,Brass,15);
    disc(shaft+Y*.152,Y,.058,.031,Brass,15);
    // Inlaid tulips on the lacquer handle.
    {
        Scope grip({},28);
        for(float y:{.128f,.319f})rim(stamp+Y*y,Y,y>.2?.096f:.046f,.008,.019,Brass,18);
        for(int j=0;j<8;j++){
            V u=az(j*T/8),v=cross(u,Y);
            V p=stamp+Y*.251+u*.094;
            ribbon(p-v*.022,p+Y*.043+u*.012,p+v*.022,p-Y*.061-u*.034,Filigree);
        }
    }
    for(int i=0;i<6;i++)paper(pad+Y*(.009+i*.041)+X*1.132-Z*.066,-.348f+i*.123f,.634,i%2?Vellum:Letter,i==5);
    for(int i=0;i<3;i++)paper(pad+Y*(.009+i*.044)-X*.813-Z*.073,-.273f+i*.237f,.519,i%2?Weave:Letter,i==2);
    auto p=pad-X*1.452-Z*.241;
    vase(p,.127,.264,Indigo);
    for(int i=0;i<3;i++){
        V b=p+X*(-.231+i*.221)+Y*(.826-i*.089)+Z*rnd(.061,.198);
        rod(p+Y*.141,b,.009,Bark,5);
        blade(b-(b-p)*.51,b+Y*.15,X*.064,.076,i==1?FlagBlue:Letter);
    }
    stool({1.309,0,-2.139});
    lantern({1.429,2.604,-3.31},.67);
    rod({1.429,2.78,-3.31},{1.429,3.061,-3.66},.022,Patina,6);
}

inline void build(){
    Workshop office;
    shell();hearth();sorting();
    meridian::carpet({.011,.052,.419},.071,5.24,4.24,Rug);
    for(int k=0;k<5;k++){
        float w=rnd(.56,.95);
        V c{4.338f,0,.64f*(k-1)};
        parcel(c,k*.084f,w,.62,.587);
        if(k%2==0)parcel(c+Y*.642,-.218,w*.832,.38,.504,Calico);
    }
    chest({-3.67,0,3.674},2.931,1.798);
    cask({3.676,0,3.161},1.37);
    for(int k=0;k<5;k++)parcel({4.408f,.455f*k,-2.788f},.06f*k,.911,.449,.724);
    for(int k=0;k<3;k++)cask({-4.464f,0,1.106f+k*.816f},1.043);
    V mail{-2.811,0,5.487};
    rod(mail,mail+Y*1.33,.13,Bark,9);
    box(mail+Y*1.837,{.922,1.076,.582},Lacquer);
    rod(mail+Y*2.281-Z*.323,mail+Y*2.281+Z*.323,.468,Lacquer,24);
    for(float s:signs)box(mail+Y*(1.786+.491*s),{.961,.068,.631},Patina);
    box(mail+Y*2.176+Z*.309,{.611,.121,.031},Shadow);
    box(mail+Y*1.746+Z*.288,{.524,.311,.041},Vellum);
    {
        Scope seal(move(mail+Y*1.741+Z*.321)*turn(X,Pi*.5f));paper(O,0,.48);
    }
    orb(mail+Y*2.681,{.489,.171,.409},Snow,12);
    cask({3.871,0,5.389},1.24);
    cask({2.903,0,5.19},.876);
    for(int j=0;j<3;j++){
        V p{-4.441f+.214f*j,0,5.19f+.84f*j};
        rod(p-Y*.62,p+Y*1.062,.09,Timber,7);
        disc(p+Y*1.08,Y,.127,.09,Snow,8);
        if(j<2)rod(p+Y*.77,p+V{.214,.74,.84},.051,Bark,7);
    }
}
}

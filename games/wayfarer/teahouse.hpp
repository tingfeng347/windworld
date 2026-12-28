#pragma once
#include "shelters.hpp"

namespace wilds::tea {
using namespace craft;
constexpr float radius=5.42f,heading=-1.217f;
const V tray{-2.114f,.789f,1.079f};
const V spout{-.183f,.532f,-.092f};
inline void layout(){foundation(21.97f,-32.f,heading,5.24,5.14,2.69);shelter.circular=true;}
inline void linkUp(){
    shelterStop("树根茶舍",{.819,0,-.928},{-1.48,1.349,1.763},tray,tray+turn(Y,Pi).vec(spout));
    V front=shelter.base({0,0,6.656});
    path(17,shelter.id,{front,shelter.base({.39,0,3.41})},1.16);
    path(8,shelter.id,{V{13,0,-34},front,shelter.base({.39,0,3.41})},1.067);
}
inline void rib(V a,V b,V c,V d,float r,float end,int material){
    strand(18,9,[&](float t){return cubic(a,b,c,d,t);},
        [=](float t){return mixLinear(r,end,t)*(1+.044f*sinf(21*t));},material,rnd(.64,.986),Z);
}
inline void spray(V root,float length,int tint,bool flowers){
    float w=rnd(.044,.156);
    auto line=[=](float t){return root-Y*length*t+X*(w*sinf(t*7.41f))+Z*(.114f*sinf(t*3));};
    int n=int(6.14f*length)+1;
    for(int i=0;i<n;i++){
        V a=line(float(i)/n),b=line(float(i+1)/n);
        filament(a,b,.012,Sedge);
        V d=az(i*2.4f),q=a+d*rnd(.113,.26)-Y*.211;
        blade(a,q,cross(d,Y)*.116,.098,i%4?tint:Sprig,rnd(.74,1.156));
        if(flowers&&i%3==1){
            V tip=q-Y*.094;
            for(int k=0;k<5;k++){
                V s=az(k*T/5);
                blade(q,tip+s*.067,cross(Y,s)*.048,.045,k==4?Pearl:Petal);
            }
            orb(tip,{.025,.041,.025},Spore,6);
        }
    }
}
inline void shade(V p,float r,float height){
    V top=p+Y*(r*1.086);
    filament(top,p+Y*height,.021,Bark);
    float a=r*.66f;
    disc(top,Y,a,.084,Bark,14);
    disc(p-Y*r,Y,a,.084,Bark,14);
    orb(p,{r,r*1.261f,r},Wick,16,1.14);
    for(int i=0;i<12;i++){
        V d=az(i*T/12);
        strand(11,4,[&](float t){return p+d*r*(.639+.383*sinf(t*Pi))+Y*(2*t-1)*r;},
            [](float){return .017;},Bark,.691);
        for(float h:{-.485f,.477f}){
            float b=i*T/12;
            rod(p+d*.944*r+Y*h*r,p+az(b+Pi/6)*.944*r+Y*h*r,.017,Timber,5);
        }
    }
    V k=p-Y*r*1.31;
    torus(k,Z,r*.227,.018,Patina,12,5);
    rod(k-Y*.051,k-Y*.273,.039,Flag,8,1,.084);
    illuminate(p,3.91f);
}
inline void entrance(){
    // Vertical sides are live bark; the arch has a second layer of bent
    // branches and two leaf-shaped woven screens either side of the door.
    for(float s:signs){
        V a{s*3.376f,-.37f,4.174f},b{s*3.456f,2.162f,4.231f};
        V c{s*2.621f,5.934f,4.781f},d{0,5.761f,4.717f};
        for(int i=0;i<4;i++){
            auto line=[&](float u){
                return cubic(a,b,c,d,u)+Z*(.372f*cosf(8.194f*u+1.571f*i))
                    +V{s*(1-u),u,.0}*(.512f*sinf(8.194f*u+1.571f*i));
            };
            strand(25,9,line,[=](float t){return (.393f-i*.044f)*(.91+.379*(1-t));},i%2?Bark:Trunk,.71);
        }
        for(int j=0;j<13;j++){
            float t=.274f+j*.055f;
            V o=cubic(a,b,c,d,t)+Z*.612;
            float reach=std::min(rnd(.56,2.32),o.y-.271f);
            if(abs(o.x)<1.6)reach=std::min(reach,o.y-3.421f);
            if(reach>.13)spray(o,reach,ShadeLeaf,j%3==0);
        }
        V base{s*1.776f,0,4.394f},peak{s*1.684f,4.293f,4.577f};
        V far{s*3.29f,3.624f,4.37f};
        rib(base,base-X*s*.134+Y*1.37,peak-X*s*.124-Y*.71,peak,.11,.067,Timber);
        for(int j=0;j<6;j++){
            V tip=base+Y*(.45f+j*.597f);
            V outer=mixLinear(a+Y*1.17,far,j*.197f);
            rib(tip,tip+Y*.49,outer-X*s*.762,outer,.039,.035,Patina);
            blade(tip,tip+Y*.612+X*s*.537,{-s*.096f,.107,0},.074,j%2?FernTip:Wheat,.81);
        }
        auto root=V{s*2.671f,0,4.18f};
        for(int j=0;j<6;j++){
            V sprout=root+X*rnd(-.56,.48)+Z*rnd(-.12,.862);
            for(int k=0;k<9;k++){
                V d=az(k*2.399f);
                blade(sprout,sprout+Y*rnd(.61,1.51)+d*rnd(.26,.55),cross(Y,d)*.158,.083,k%2?FernTip:Grove);
            }
            if(j%2==0){
                V p=sprout+Y*rnd(.53,1.185);
                rod(sprout,p,.036,Linen,7);
                orb(p,{.301,.122,.301},j%3?Gill:Cap,12);
                orb(p+Y*.061,{.249,.116,.249},j%3?Sunlight:Bloom,12);
                illuminate(p-Y*.184,1.1);
            }
        }
    }
    for(int j=0;j<4;j++)rod({-1.71f,4.11f+j*.129f,4.351f},{1.71f,4.11f+j*.129f,4.351f},.049,Timber,7);
    for(float s:signs)for(int i=0;i<3;i++)filament({s*(.096f+i*.712f),4.093f,4.429f},{s*(.096f+i*.712f),5.52f,4.429f},.014,Weave);
}
inline void hollow(){
    // An elliptical floor and a bent living trunk. The hole through the
    // trunk is a sector in the mesh, so both light and travelers fit.
    disc({0,-.092,0},Y,5.331,.258,Plank,64,.916);
    for(int j=0;j<17;j++){
        float x=(j-8)*.586f;
        box({x,.039,0},{.014f,.009f,2*sqrtf(26.24f-x*x)},Bark,.67);
    }
    for(float r:{4.6f,4.83f,4.895f})rim(Y*.054,Y,r,.036,.017,Timber,64,.59);
    auto point=[](float theta,float h,float r){
        float bulge=.354f*sinf(4*theta+.59f*h)+.243f*cosf(7*theta-.51f*h);
        float f=ease(5,18,h);
        float k=(r+.463f*bulge)*(1-.562f*f);
        return az(theta)*k+Y*h-X*(f*.524f)+Z*(1.079f*f*sinf(h*.376f));
    };
    constexpr int steps=72;
    for(int j=0;j<steps;j++){
        float a=.666f+(T-1.332f)*j/steps,b=.666f+(T-1.332f)*(j+1)/steps;
        for(int k=0;k<12;k++){
            float y=k*.829f-.684f,y1=y+.836f;
            float r=radius+.181f*cosf(3*a);
            if(((j>=11&&j<22)||(j>=50&&j<61))&&k>=2&&k<=5){
                if(k==2||k==5){
                    float h=k==2?y:y1;
                    ribbon(point(a,h,4.69),point(a,h,6.226),point(b,h,6.226),point(b,h,4.69),Timber,.7);
                }
                if(j%3==0)rod(point(a,y,r),point(a,y1,r),.052,Bark,7);
                continue;
            }
            V c=point(a,y,r),d=point(a,y1,r);
            if(k<10)rod(c,d,.448f,Bark,8,rnd(.58,.87));
            auto out=[&](float t,float h){return point(t,h,radius+.388f+.091f*sinf(23*t));};
            ribbon(out(a,y),out(a,y1),out(b,y1),out(b,y),j%5?Trunk:Bark,rnd(.61,1.074));
        }
        if(j%5==0){
            V u=point(a,-.214,radius-.596),v=point(a+.064,6.381,radius-.781);
            if(j<12||j>=62||(j>22&&j<50))
                rib(u,point(a-.068,1.947,radius-.553),point(a+.173f,4.66,radius-.66),v,.369,.201,Bark);
            rib(v,point(a+.184,6.42,4.2),point(a+.57,6.84,2.1),Y*6.84,.247,.179,Bark);
            if(j%2==0)spray(v,rnd(1.16,3.59),Sprig,j%3==1);
        }
    }
    disc({0,6.841,0},Y,5.696,.262,Bark,38,.71);
    for(int j=0;j<42;j++){
        float a=T*j/42;
        V base=point(a,6.52,5.24);
        rib(base,point(a-.19,11,5.24),point(a+.16,14.8,4.543),point(a+.63,22,3.872),.71f,.492f,Trunk);
        if(j%3!=0)continue;
        V tip=az(a)*rnd(8.83,14.34)+Y*rnd(14.6,23.75);
        rib(point(a,11.2,2.34),point(a,14.82,5.719),tip-Y*4,tip,1.196,.37,Bark);
        for(int k=0;k<8;k++){
            auto p=tip+randV()*3.1;
            scatter(Thicket,p,j+k,rnd(2.63,5.163),rnd(1.73,3.4),rnd(.61,1.079));
            if(k%2==0)scatter(HangingLeaf,p-Y*.49,j,rnd(1.2,2.05),rnd(1.82,3.11));
        }
    }
    for(int j=0;j<21;j++){
        float a=T*j/21;
        if(j<3||j>18)continue;
        V base=az(a)*rnd(6.82,9.665)-Y*2.136;
        rib(base,base+Y*3.87,az(a+.13f)*5.33+Y*1.91,az(a)*5.32+Y*4.63,.591,.42,Bark);
        auto peak=az(a+.022)*5.216+Y*rnd(5.39,6.544);
        scatter(Thicket,peak,a,2.09,1.386,.87);
        scatter(HangingLeaf,peak-Y*.589,a,rnd(.476,1.48),1.68);
    }
    entrance();
    shade({2.67,2.881,1.42},.393,3.99);
    shade({-1.86,3.19,1.03},.387,3.68);
    shade({.23,3.209,-2.72},.429,3.664);
    for(int j=0;j<13;j++){
        V p=az(j*2.391)*rnd(2.27,4.26)+Y*5.681;
        scatter(Thicket,p,j,1.36,.73,.831);
        spray(p,rnd(.65,1.76),ShadeLeaf,j%2==0);
    }
}
inline void cabinet(V p,float yaw){
    Scope frame(move(p)*turn(Y,yaw));
    box({0,1.516,-.315},{2.768,2.937,.091},Bark,.51);
    for(float t:signs)box({t*1.321f,1.51,0},{.144,3.013,.696},Timber,.78);
    for(int j=0;j<=4;j++){
        float y=.247f+j*.669f;
        box({0,y,0},{2.709,.101,.669},Bark);
        for(int k=0;k<4;k++){
            V q{(k-1.5f)*.617f,y+.052f,rnd(-.047,.084)};
            if(j==4){
                if(k%2==0){
                    vase(q,.214,.462,Jade);
                    lanternGrass(q+Y*.431,k?Petal:WildGold);
                }else parcel(q,.12,.39,.27,.461);
            }else{
                int m=(k*3+j)%5;
                float h=rnd(.29,.483);
                if(m==0){vase(q,.22,h,Jade);continue;}
                rod(q,q+Y*h,.18,m==1?Patina:m==2?Weave:m==3?Jade:Clay,16);
                disc(q+Y*h,Y,.193,.051,Timber,14);
                rim(q+Y*h*.24,Y,.185,.008,.013,Brass,14);
                box(q+Y*h*.538+Z*.181,{.169,.135,.015},Letter);
                disc(q+Y*h*.538+Z*.193,Z,.042,.014,Damask,9);
            }
        }
    }
}
inline void cup(V q,float scale,int color,bool receive=false){
    const float r=.127f*scale;
    auto up=[&](float h){return q+Y*h*r;};
    lathe(q,Y,{{.41f*r,0},{.44f*r,.2f*r},{.823f*r,.431f*r},{r,1.161f*r},{.886f*r,1.16f*r},
               {.761f*r,.47f*r},{.41f*r,.29f*r},{0,.29f*r}},color,24);
    rim(up(1.12),Y,r,.009,.015,Brass,24);
    rim(up(.39),Y,r*.775,.011,.017,Enamel,24);
    disc(q,Y,r*1.266,.018,color,24,.814);
    rim(q+Y*.014,Y,r*1.248,.011,.026,Brass,24);
    {
        Scope liquid({},receive?31:-1);
        disc(up(.969),Y,r*.844,.012,Amber,24);
        blade(up(.999)-X*.049,up(.983)+X*.054,Z*.023,.006,Sedge);
    }
}
inline void teaPot(){
    Scope set(move(tray)*turn(Y,Pi));
    disc({0,-.021,0},Y,1.133,.046,Bark,46);
    for(float r:{.955f,1.041f,1.096f})rim(O,Y,r,.012,.009,Filigree,64);
    for(int j=0;j<16;j++){
        float a=T*j/16;
        V p=az(a)*.994+Y*.006;
        V e=az(a+Pi*.5);
        ribbon(p-e*.094,p+az(a)*.031,p+e*.094,p-az(a)*.031,Enamel);
    }
    const V o{.424f,.024f,-.093f};
    {
        Scope pouring({},28);
        lathe(o,Y,{{.122,0},{.249,.061},{.294,.169},{.311,.242},{.287,.347},{.226,.433},
                   {.179,.467},{.167,.518},{0,.519}},Jade,36);
        for(auto [h,r]:std::array<UV,4>{{{.07,.258},{.155,.296},{.296,.306},{.479,.183}}})
            rim(o+Y*h,Y,r,.009,.015,Enamel,28);
        disc(o+Y*.519,Y,.186,.032,Porcelain,28);
        rod(o+Y*.531,o+Y*.56,.178,Jade,23,1,.069);
        ball(o+Y*.583,.044,Brass);
        for(int j=0;j<22;j++){
            float a=T*j/22;
            V e=az(a),d=az(a+Pi*.5f),u=o+e*.312+Y*.237;
            ribbon(u-e*.011-Y*.062,u-d*.034,u-e*.011+Y*.052,u+d*.034,j%2?TealSilk:Porcelain);
        }
        V p=o-X*.203+Y*.189,q=spout;
        strand(17,12,[&](float t){return cubic(p,p-X*.316+Y*.05,q+X*.177-Y*.058,q,t);},
            [](float t){return .116-.072*ease(0,.73f,t)+.018*ease(.81,1,t);},Jade);
        auto d=norm(-X+Y*.293);
        rim(q,d,.066,.012,.023,Brass,16);
        disc(q+d*.007,d,.053,.013,Shadow,16);
        ::cord(o-X*.196+Y*.317,o-X*.318+Y*1.051,o+X*.472+Y*1.087,o+X*.268+Y*.331,.037,Timber,26,8);
        for(float s:signs)disc(o+Y*.397+X*s*.224,Y,.065,.048,Brass,12);
        for(int j=0;j<5;j++)torus(o+Y*.883+X*(.064+.033*(j-2)),X,.041,.007,Braiding,9,4);
    }
    cup({-.271,.02,-.092},1.38,Porcelain,true);
    cup({-.523,.02,.387},1.125,Jade);cup({.147,.019,.682},1.063,Jade);
    {
        Scope tea({},29);
        strand(16,7,[&](float t){return spout-X*(.103f*t)-Y*(.412f*t*t);},
            [](float f){return .026-.013*f;},Honey);
    }
    disc({-.654,.022,-.486},Y,.231,.021,Porcelain,24);
    for(int j=0;j<4;j++){
        V p=V{-.654,.041,-.486}+az(j*1.57)*.123;
        orb(p,{.081,.076,.084},j%2?Petal:Linen,10);
        disc(p+Y*.066,Y,.036,.019,Amber,7);
    }
}

inline void build(){
    Workshop room;
    hollow();cabinet({2.52,0,-3.099},-.706);cabinet({.026,0,-4.071},0);
    V base=tray-Y*tray.y;
    disc(base+Y*.071,Y,2.4,.041,Weave,64,.696);
    for(int j=0;j<36;j++)rim(base+Y*.092,Y,.087+j*.063,.022,.012,j%4?Wheat:Timber,52,.89);
    for(int k=1;k<4;k++){
        V p=base+az(2.049f+k*Pi*.5f)*1.741+Y*.152;
        orb(p,{.491,.151,.491},k==1?Wheat:Weave,19,.874);
        for(int j=0;j<5;j++)torus(p+Y*(j*.025),Y,.45-j*j*.011,.018,Braiding,22,5);
    }
    rod(base,base+Y*.689,.564,Trunk,19,.91,.294);
    disc(tray-Y*.103,Y,1.331,.156,Timber,42,.832);
    rim(tray-Y*.114,Y,1.334,.053,.109,Bark,41);
    teaPot();
    V p={3.421,.051,.523};
    table(p,1.476,1.183,.934);
    vase(p+Y*.935,.311,.78,Jade);
    lanternGrass(p+Y*1.625,Bloom);
    for(int i=0;i<3;i++)cup(p+Y*.968+az(1.381*i)*.547,.91,Porcelain);
    chest({-2.819,0,-2.762},.736,1.483);
    for(float s:signs){
        auto a=V{s*3.121f,.118f,2.934f};
        orb(a,{.782,.352,.754},Grove,9);
        for(int k=0;k<4;k++)lanternGrass(a+az(k*1.57)*.414+Y*.147,k%2?Petal:FernTip);
    }
}
}

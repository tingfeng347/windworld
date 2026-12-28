#pragma once
#include "world.hpp"
#include "wilds.hpp"
#include "teahouse.hpp"

// The four signatories sit on seats that already participate in the
// collision bake. Their local origin is the top of the seat. +Z is forward.
// The bind pose is packed at 32 times normal precision, like the guides.
namespace keepers {
enum Part { Coat=155, Cowl, Eyes, Left, Right };
inline int cloth(){return std::array{Carmine,Myrtle,Cerulean,Ochre}[region];}
inline int edge(){return std::array{Fleece,Celadon,Periwinkle,Chalk}[region];}
inline void trim(V a,V b,float r,int m=Gilt,float t=1){
    rod(a,b,r,m,6,t,r,false);
}
inline void links(V p,float size,int m=Gilt){
    V last=p+Y*size;
    for(int k=1;k<=4;k++){
        float a=T*k/4;
        V pt=p+(X*sinf(a)+Y*cosf(a))*size;
        trim(last,pt,size*.093f,m);
        last=pt;
    }
}
inline void asterisk(V p,float size,int m){
    for(int i=0;i<6;i++){
        V d=radial(T*i/6)*size,l=cross(Z,d);
        trim(p,p+d,size*.068f,m);
        for(float s:signs)trim(p+d*.572f,p+d*.794f+l*s*.208f,size*.051f,m);
    }
}
inline void shearling(V p,float radius,int k=8){
    orb(p,{radius*1.037f,radius*.937f,radius},Fleece,k,rnd(.92,1.089));
}
inline void boot(float s){
    int m=region==2?Cerulean:region==1?Myrtle:Chestnut;
    int breeches=region==3?Chalk:region==0?Carmine:m;
    float f=region==1?.522f:1;
    V seat{s*.132f,.097f,.039f};
    V knee{s*(region==1?.249f:.158f),.024f,.393f};
    V heel{s*(region==1?.097f:.155f),-.428f*f,.46f+.049f*s};
    V toe=heel+V{.041f*s,-.048f,.146f};
    egg(seat-Z*.109,knee+Z*.109,.148,.137,breeches,13,.795,Y,.85);
    egg(knee+Y*.129,mixLinear(knee,heel,.91),.136,.139,breeches,12,.89,Y,.797);
    V start=mixLinear(knee,heel,.586),axis=norm(heel-knee);
    rod(start,heel,.102,m,13,.775,.084);
    disc(start,axis,.115,.087,m,13);
    rim(start-axis*.035,axis,.116,.009,.014,Gilt,13,.86);
    orb((toe+heel)*.5,{.113,.099,.191},m,16,.97,X,Y,Z,.741);
    orb((toe+heel)*.5-Y*.077,{.117,.039,.199},Ash,13,.682,X,Y,Z,.574);
    trim(heel+Y*.091+Z*.093+X*.058,heel+Y*.091+Z*.093-X*.058,.0099,Gilt);
    box(heel+Y*.09+Z*.094,{.047,.038,.014},Gilt);
    box(heel+Y*.09+Z*.099,{.031,.021,.014},m);
}
inline void outfit(){
    int dye=cloth();
    for(float s:signs)boot(s);
    // Full, gathered tunic from the shoulders to the seated waist.
    auto coat=[&](float u,float v){
        float a=u*T,fold=.017f*cosf(13*a+.72f*v)+.009f*sinf(9*a+.43f-v);
        float girth=(region==0?1.082f:region==1?.957f:1.f);
        float r=.303f-.039f*sinf(v*Pi)-.076f*powf(v,4.1f)+.041f*sinf(v*Pi*3);
        r=girth*(r+fold*(1-.641f*v));
        return V{sinf(a)*r,.694f*v+.036f,cosf(a)*r*.912f};
    };
    patch(44,15,coat,dye,.94,1,true);
    auto hem=[&](float v){return [=](float t){return coat(t,v)+az(t*T)*.012;};};
    for(float h:{.106f,.374f,.923f}){
        int fabric=h==.374f?(region==2?Coral:Leather):edge();
        strand(47,6,hem(h),[=](float){return h==.374f?.044f:.015f;},fabric,.93,Y);
    }
    if(region==0){
        for(int i=0;i<29;i++){
            float u=i/29.f;
            if(cosf(T*u)<.91f)shearling(hem(.061)(u),.052,7);
        }
        orb({0,.129,.223},{.328,.102,.203},Carmine,16);
        for(int i=-5;i<=5;i++){
            V p{.052f*i,.121f,.435f-.0032f*i*i};
            shearling(p,.035,7);
            if(i%3==0)asterisk(p+Y*.061+Z*.003,.032,Fleece);
        }
        for(int i=0;i<2;i++){
            V p{0,.405f+.131f*i,.323f};
            for(float s:signs){
                ball(p+X*s*.067,.018,Fleece,7);
                trim(p+X*s*.107,p,.011,Fleece);
            }
            rod(p-X*.042,p+X*.042,.019,Gilt,8);
        }
        V a{.219,.703,.174},b{-.265,.219,.263};
        strand(16,7,[&](float t){
            float x=mixLinear(a.x,b.x,t);
            return V{x,mixLinear(a.y,b.y,t),.326f-.11f*sq((x+.028f)*3.262f)};
        },[](float){return .035;},Chestnut);
        V buckle{.075,.558,.333};
        Scope trimLoop(move(buckle)*turn(Z,-.699f));
        for(float side:signs){
            box({side*.046f,0,0},{.011,.073,.016},Gilt);
            box({0,side*.033f,0},{.093,.01,.016},Gilt);
        }
        trim({0,-.031,.011},{0,.015,.011},.005,Gilt);
    }
    if(region==1||region==2||region==3){
        const int front=region==3?Chestnut:region==1?Vellum:Cerulean;
        for(float s:signs){
            V top{s*.121f,.61,.248},end{s*.204f,.711f,-.125f};
            beam(top,end,.044,front,Y,.021);
            disc(top,Z,.029,.019,Gilt,10);
        }
        // Curved apron drapes over both knees. The border follows the
        // same parametric surface as the embroidered motifs.
        auto apron=[](float u,float v){
            float x=(2*u-1)*(.328f-.192f*v);
            float z=.292f+.271f*(1-ease(.067f,.457f,v))+.059f*(1-v);
            float y=.04f+.56f*v+.097f*bell((v-.218f)*8.5f)-.082f*sq(x*2.682f);
            return V{x,y,z-.329f*x*x+.012f*sinf(u*16.88f)};
        };
        patch(25,17,apron,front,1,1);
        for(float v:{.049f,.148f,.919f}){
            strand(25,5,[=](float u){return apron(u,v)+Z*.006;},[](float){return .006;},Gilt,1,Y);
        }
        for(float u:{.034f,.966f}){
            strand(21,5,[=](float v){return apron(u,v)+Z*.007;},[](float){return .005;},Gilt,1,X);
        }
        if(region==2){
            for(int j=1;j<=7;j++){
                auto p=apron(.125f*j,.088)+Z*.011;
                links(p,.021);ball(p,.007,j%2?GlazeGreen:Coral,6);
                auto a=apron(j*.119f,.013f);
                rod(a,a-Y*.069,.008,Gilt,6,.946,.022);
                disc(a-Y*.019,Y,.014,.048,j%2?Coral:GlazeGreen,6);
            }
        }
        if(region==3){
            for(int j=0;j<88;j++){
                auto p=apron(rnd(.08,.93),rnd(.16,.769))+Z*.006;
                ball(p,rnd(.002,.009),Fleece,4,.844);
            }
        }
        V sash{0,.348,.293};
        if(region!=3){
            int rib=region==1?Myrtle:Vermilion;
            orb(sash,{.302,.064,.079},rib,15,1,X,Y,Z,.72);
            for(float s:signs){
                V a=sash+V{.181f*s,0,.014f},b=a+V{s*.078f,-.132f,.162f};
                rod(a,b,.014,rib,7,1,.036);
                rod(b,b-Y*.215,.038,rib,9,1,.056);
                disc(b-Y*.216,Y,.06,.029,Gilt,8);
                for(int k=-2;k<=2;k++)rod(b-Y*.22+X*.017*k,b-Y*.32+X*.021*k,.008,rib,6);
            }
        }
    }
    for(int k=0;k<2;k++){
        int m=region==0?Carmine:region==3?Sail:cloth();
        auto loop=[=](float t){
            float a=t*T,r=.25f+.019f*k;
            return V{r*sinf(a),.704f-.021f*k+.045f*sinf(2*a+k*3.02f),.978f*r*cosf(a)};
        };
        strand(39,9,loop,[=](float){return k?.063f:.072f;},m,.96,Y);
    }
}

// The eye mesh is separate from the face to let both eyelids close.
// Preserve a deep unlit oval even when standing next to the fireplace.
inline void hood(){
    Scope head({},Cowl);
    auto mouth=[](float a){
        float c=cosf(a),s=sinf(a);
        float width=.301f*(1-.056f*c)+.021f*sinf(3*a);
        return V{s*width,.997f+.283f*c,.24f-.052f*c*c+.026f*sinf(2*a)};
    };
    int m=cloth();
    auto shell=[&](float u,float t){
        float a=T*u;
        float f=sinf(t*Pi);
        V p=mouth(a);
        float tail=region==0?.109f:region==3?.046f:.013f;
        float r=.984f+.304f*f-.982f*powf(t,2.78f);
        r+=.031f*sinf(a*7+t*2.3f)*f;
        return V{p.x*r-t*t*tail,.998f+(p.y-.998f)*r+t*t*tail+.019f*f,
                 p.z-.573f*t-.055f*f};
    };
    patch(46,19,shell,m,.945,1,true);
    auto rimPoint=[&](float t){return mouth(T*t)+Z*.007;};
    strand(42,8,rimPoint,[](float){return .024f;},region==0?Fleece:edge(),1,Z);
    if(region!=0){
        strand(46,5,[&](float t){return rimPoint(t)+Z*.019;},[](float){return .0061f;},Gilt,1,Z);
    }
    // Close the aperture exactly along the piping. An ellipsoid big
    // enough to seal the rim would show through the side of the fabric.
    patch(44,10,[=](float u,float v){
        V a=mouth(T*u);
        float s=1-v;
        return V{a.x*s,.997f+(a.y-.997f)*s,.284f+(a.z-.284f)*s*s};
    },Visor,1,1,true);
    {
        Scope face({},Eyes);
        for(float s:signs){
            orb({s*.084f,1.008,.284},{.021,.049,.012},Firefly,14);
            orb({s*.084f-.005f,1.026,.296},{.009,.014,.003},White,8);
        }
    }
    if(region==0){
        // A padded peak and a pompom, with two intersecting rows of fur
        // tufts that stop just above the scarf.
        V top{-.19,1.466,-.174};
        patch(23,10,[&](float u,float v){
            float a=u*T,rad=(1-v*v)*.326f;
            return mixLinear(V{0,1.132f,-.064f},top,v)+az(a)*rad*(1+.047f*sinf(7*a));
        },Carmine,1,1,true);
        for(int k=0;k<37;k++){
            V p=mouth(T*k/37);
            shearling(p+Z*.015,rnd(.052,.073),9);
            for(int j=0;j<2;j++)shearling(p+randV()*.02+Z*.067,rnd(.014,.038),6);
        }
        shearling(top,.093,12);
        for(int i=0;i<21;i++)shearling(top+randV()*.077,rnd(.021,.063),7);
        asterisk({-.092,1.362,.139},.051,Fleece);
    }
    if(region==2){
        // Overlapping bands with their own raised selvages. The large
        // crescent sits above the brow, away from the glowing eyes.
        for(int k=0;k<5;k++){
            float slope=(k%2?.15f:-.153f);
            auto wrap=[=](float u,float v){
                float a=u*T;
                float r=.352f+.028f*sinf(Pi*v)-.009f*k+.012f*cosf(a*8+k*.27f);
                return V{r*sinf(a),1.144f+.047f*k+.096f*v+slope*sinf(a),-.049f+r*.884f*cosf(a)};
            };
            patch(45,6,wrap,k%2?Periwinkle:Cerulean,.979,1,true);
            if(k==1||k==3)strand(49,6,[&](float t){return wrap(t,.183f)+az(T*t)*.004;},[](float){return .006;},Gilt);
        }
        orb({0,1.35,-.04},{.297,.108,.267},Cerulean,22);
        V c{.059,1.324,.302};
        strand(25,7,[&](float t){
            float a=Pi*(1.314f*t-.657f);
            return c+V{.085f*sinf(a),-.083f*cosf(a),0};
        },[](float t){return .003f+.022f*sinf(Pi*t);},Gilt,1,Z);
        for(float s:signs){
            V e=c+X*(s*.039f)-Y*.09;
            trim(e,e-Y*.033,.0036f);
            ball(e-Y*(s>0?.044f:.032f),.0136f,Gilt,9);
            V a{.343f*s,.868,.089};
            ball(a,.027,Gilt,10);
            torus(a-Y*.069,norm(Z+s*X*.316),.064,.016,Gilt,18,7);
        }
    }
}
inline void petal(V base,V tip,float width,int m,float f=1){
    V delta=tip-base;
    V side=norm(cross(delta,Y));
    patch(6,6,[&](float u,float v){
        float h=sinf(Pi*v),a=(u-.5f)*2;
        return mixLinear(base,tip,v)+side*(width*h*a)+Y*((a*a*.45f-.46f)*width*h);
    },m,f);
}
inline void lotus(V p,float size){
    Scope bloom({X*size,Y*size,Z*size,p});
    for(int i=0;i<12;i++){
        float a=i*2.401f;
        petal(O,az(a)*(i<7?.099f:.057f)+Y*(i<7?.067f:.099f),.043,i<7?Rose:Bloom,1.12);
    }
    for(int i=0;i<11;i++){
        V tip=az(2.413f*i)*.024+Y*rnd(.058,.102);
        trim(O,tip,.0029f);ball(tip,.0065,Honey,6);
    }
}
inline void leafHat(){
    Scope hat(move({-.038,1.409,-.073})*turn(Z,.124)*turn(X,-.067),Cowl);
    auto edge=[](float a,float v){
        float r=(.556f+.023f*sinf(a*9)+.021f*sinf(4*a-.71f))*v;
        float height=-.113f*sq(v)+v*v*(.042f*sinf(5*a+.44f)+.016f*sinf(a*11.1f));
        return az(a)*r+Y*height;
    };
    patch(66,13,[=](float u,float v){return edge(T*u,v);},Myrtle,1.164,-1,true);
    strand(69,6,[=](float t){return edge(T*t,1);},[](float){return .0074f;},Celadon);
    for(int k=0;k<16;k++){
        float a=T*k/16;
        V b=O;
        for(int j=1;j<=8;j++){
            V p=edge(a,j*.124)+Y*.003;
            trim(b,p,.0049f,Celadon);b=p;
        }
        if(k==4||k==5||k==13){
            V q=edge(a,.996f),e=q-Y*(k==5?.042:.103);
            rod(q,e,.0031,GlazeGreen,5);
            egg(e+Y*.013,e-Y*.026,.013,.013,Glacial,9);
            ball(e+Z*.012,.0051,White,7);
        }
    }
    auto flower=edge(-.865f,.609f);
    lotus(flower-Y*.012,1.379);
    V p{-.305,-.508,.156};
    torus(p,Z,.053,.012,Gilt,17,6);
    rod(p-Y*.053,p-Y*.172,.0124,Gilt,9,1,.04);
    for(int j=0;j<7;j++)rod(p-Y*.159+az(j)*.022,p-Y*.245+az(j)*.031,.0067,Gilt,5);
}
inline void strawHat(){
    Scope hat(move({0,1.366,-.077})*turn(Z,-.076)*turn(X,-.122),Cowl);
    patch(42,15,[](float u,float v){
        float a=T*u,r=.321f*(1-powf(v,2.52));
        V p=az(a)*(r+.013f*sinf(a*9)*r);
        return p+V{.049f*v,.259f*v,-.061f*v};
    },Chestnut,1.404,1,true);
    auto surface=[](float t,float v){
        float a=T*t,r=.207f+.311f*v;
        return az(a)*r+Y*(.038f*sin(5*a+2*v)*v-.121f*v*v+.019f);
    };
    patch(46,8,surface,Chestnut,1.369,-1,true);
    strand(45,5,[=](float t){return surface(t,1);},[](float){return .013;},Wheat);
    for(float f:{.063f,.092f}){
        strand(34,7,[=](float t){return az(T*t)*.321f+Y*(f+.019f*sinf(T*t));},[](float){return .027;},Chalk);
    }
    V base{.236,.047,.207},end{.503,.348,.21};
    V d=norm(end-base),n=cross(d,Z);
    trim(base-Y*.087,end,.0062,Honey);
    for(int k=0;k<13;k++){
        float s=k%2?1:-1;
        V p=mixLinear(base,end,.289f+.049f*k);
        egg(p,p+d*.081f+n*(s*.032f),.017,.017,k%3?Honey:Wheat,8);
        trim(p,p+d*.111f+n*(s*.061f),.0029f,Wheat);
    }
}

inline void envelope(V p,float size,float a){
    Scope mail(move(p)*turn(Z,a));
    float w=size,h=size*.631f;
    box(O,{w*2,h*2,.029f},Letter,.96);
    for(float s:signs){
        trim({s*w,h,.016},{0,-.019,.016},.003f,Plank);
        trim({s*w,-h,.016},{s*w*.417f,.019,.016},.0028f,Plank);
    }
    disc({0,-.016,.022},Z,w*.224,.014,Lacquer,15);
    torus({0,-.016,.031},Z,w*.183,.004,Gilt,13,5);
}
inline void postBag(){
    Scope bag(move({-.338,.091,.368})*turn(Y,-.306));
    orb(O,{.194,.163,.112},Chestnut,15,1,X,Y,Z,.298);
    envelope({-.043,.137,.015},.098,.202);
    envelope({.062,.174,-.031},.092,-.047);
    orb({0,.03,.119},{.183,.104,.037},Leather,12,1,X,Y,Z,.312);
    asterisk({-.066,.049,.166},.057,Fleece);
    box({.072,-.046,.169},{.052,.063,.02},Gilt);
    for(int j=0;j<14;j++)box({.022f*j-.141f,-.113,.119},{.011,.004,.005},Wheat);
}
inline void kettle(V center){
    Scope teapot(move(center));
    V lid=Y*.085f;
    orb(O,{.139,.101,.104},GlazeGreen,19,1,X,Y,Z,.852);
    disc(-Y*.088,Y,.068,.026,GlazeGreen,17);
    disc(lid,Y,.098,.019,Gilt,17);
    orb(lid+Y*.012,{.094,.027,.078},GlazeGreen,16);
    ball(lid+Y*.054,.026,Gilt,10);
    torus({-.134,.023,0},Z,.063,.012,GlazeGreen,15,6);
    torus({-.134,.023,.002},Z,.058,.004,Gilt,15,5);
    auto spout=[](float t){
        return cubic({.099,-.033,0},{.202,0,0},{.134,.136,0},{.217,.112,0},t);
    };
    strand(15,8,spout,[](float v){return .047f-.03f*v;},GlazeGreen,1,Z);
    disc(spout(1),X,.018,.01,Gilt,11);
    for(int k=-2;k<=2;k++){
        V a{0,-.024,.105};
        V b=a+V{.051f*sinf(k*.648f),.062f*cosf(k*.648f),0};
        egg(a,b,.012,.007,Fleece,6);
    }
}
inline void spool(){
    Scope shuttle(move({0,.517,.529})*turn(Z,.207)*turn(X,.072));
    auto bow=[](float a){
        return V{.299f*cosf(a),.098f*sinf(a),.023f*cosf(2*a)};
    };
    strand(31,7,[=](float t){return bow(T*t);},[](float t){return .015f+.018f*sq(cosf(T*t));},Chestnut,1.15,Z);
    trim(-X*.298,X*.298,.013,Timber);
    rod(-X*.124,X*.124,.058,Jade,13);
    for(int k=-13;k<=13;k++){
        disc(X*(k*.009f),X,.067f-.006f*sq(k/14.f),.0067,k%3?GlazeGreen:Tile,14);
    }
    for(float s:signs){
        disc(X*s*.134f,X,.067,.019,Gilt,15);
        ball(X*s*.281,.035,Timber,9);
    }
}
inline void boule(){
    V p{0,.579,.486};
    auto crust=[](float u,float v){
        float a=T*u,b=Pi*(v-.5f);
        float radius=.994f+.009f*sinf(11*a+6*b)*cosf(b*16-a*3);
        return V{.284f*powS(cosf(b)*sinf(a),.861f),.166f*powS(sinf(b),.861f),
                 .22f*powS(cosf(b)*cosf(a),.861f)}*radius;
    };
    auto first=verts.size();
    patch(35,20,[&](float u,float v){return p+crust(u,v);},Wheat,1,1,true);
    for(size_t k=first;k<verts.size();++k){
        auto q=verts[k].p.xyz()/32.f-p;
        float toast=.866f+.287f*ease(-.113f,.099f,q.y)+.114f*noise2(q.x*15,q.z*17);
        verts[k].n.w=toast;
    }
    // Scoring on the warm loaf, with a narrow pale edge of torn crust.
    for(int k=-1;k<=1;k++){
        auto slash=[=](float t){
            float a=(t-.39f)*1.8f;
            float x=k*.372f+.179f*cosf(t*Pi);
            float radius=powf(1-powf(fabsf(x),2.323f),.43f);
            return p+V{x*.284f,.167f*powS(cosf(a),.861f)*radius,.222f*powS(sinf(a),.861f)*radius};
        };
        strand(17,8,slash,[](float t){return .005f+.021f*sinf(Pi*t);},Fleece,1,X);
        strand(17,5,[&](float t){return slash(t)-X*.019+Y*.006;},[](float t){return .011f*sinf(Pi*t);},Leather,.857,X);
    }
    for(int k=0;k<37;k++){
        float a=rnd(0,T),b=rnd(.01,1.16);
        V q=p+V{.286f*powS(sinf(b)*cosf(a),.861f),.169f*powS(cosf(b),.861f),
                .223f*powS(sinf(b)*sinf(a),.861f)};
        ball(q,rnd(.002,.0063),Fleece,5);
    }
}
inline void arms(){
    for(float s:signs){
        Scope limb({},s<0?Left:Right);
        bool free=region<2&&s<0;
        V shoulder{s*.247f,.539,.021};
        V elbow{s*(region==1?.403f:.387f),free?.274f:.308f,.222f};
        V hand{.203f*s,.432,.481};
        if(region==0)hand=s<0?V{-.438,.287,.413}:V{.467,.61,.428};
        if(region==1)hand=s<0?V{-.343,.301,.42}:V{.417,.556,.433};
        if(region==2)hand={s*.219f,.491f+s*.051f,.518};
        if(region==3)hand={s*.21f,.496,.589};
        V axis=norm(hand-elbow),wrist=hand-axis*.109;
        int wool=region==3?Sail:cloth();
        egg(shoulder+Y*.059,elbow-axis*.019,.14,.144,cloth(),13,.986,Y,.812);
        orb(elbow,{.135,.128,.124},wool,12,.934);
        rod(elbow,wrist,.125,wool,15,.993,region==0?.109:.153);
        disc(wrist,axis,region==0?.12:.157,.044,edge(),16,.956);
        disc(wrist-axis*.029,axis,.149,.017,Gilt,16);
        if(region==0){
            for(int i=0;i<12;i++){
                V p=along(elbow,wrist).vec(radial(T*i/12));
                shearling(wrist+p*.124,.036,7);
            }
        }
        V crosswise=norm(cross(axis,Y));
        int glove=region==3?Fleece:region==1?ShadeLeaf:region==0?Chestnut:Shadow;
        V fingers=hand+axis*.085;
        egg(wrist-axis*.035,fingers,.081,.072,glove,12,1,Y,.782);
        V base=hand+Y*.033+crosswise*s*.038f;
        egg(base-axis*.074,base+axis*.06+Y*.026,.036,.031,glove,9);
        if(s>0){
            if(region==0)envelope(hand+V{-.011,.111,.015},.132,-.117);
            if(region==1)kettle(hand+V{.015,.134,.022});
            if(region==2)spool();
            if(region==3)boule();
        }
    }
}
// Local ambient visibility, baked only for the seated figures. Forty small
// orthographic depth maps sample the upper and lower surroundings. We do
// not depend on triangle winding for either the open cuffs or the hat brim.
// The result shares the existing tone byte with the artist's tint.
inline void shadeFolds(size_t first,size_t face){
    constexpr int dim=160,views=40;
    auto n=verts.size()-first;
    std::vector<float> depth(dim*dim),sky(n);
    std::vector<V> samples(n);
    for(int k=0;k<views;k++){
        float v=(k+.5f)/views;
        float a=2.399963f*k,y=2*v-1;
        V z=az(a)*sqrtf(1-y*y)+Y*y;
        V x=norm(cross(Y,z)),up=cross(z,x);
        std::fill(depth.begin(),depth.end(),-10.f);
        for(size_t j=0;j<n;j++){
            V p=verts[j+first].p.xyz()/32.f-Y*.51-Z*.085;
            samples[j]={dot(p,x)*60+dim*.5f,dot(p,up)*60+dim*.5f,dot(p,z)};
        }
        for(size_t i=face;i<inds.size();i+=3){
            V a=samples[inds[i]-first],b=samples[inds[i+1]-first],c=samples[inds[i+2]-first];
            int x0=std::max(0,int(std::min({a.x,b.x,c.x})));
            int y0=std::max(0,int(std::min({a.y,b.y,c.y})));
            int x1=std::min(dim-1,int(std::max({a.x,b.x,c.x})));
            int y1=std::min(dim-1,int(std::max({a.y,b.y,c.y})));
            V l=b-a,r=c-a;
            float det=l.x*r.y-l.y*r.x;
            if(fabsf(det)<.00001f)continue;
            for(int j=y0;j<=y1;j++)for(int m=x0;m<=x1;m++){
                float dx=m+.5f-a.x,dy=j+.5f-a.y;
                float u=(dx*r.y-dy*r.x)/det,t=(l.x*dy-l.y*dx)/det;
                if(u<0||t<0||u+t>1)continue;
                auto& w=depth[j*dim+m];
                w=std::max(w,a.z+l.z*u+r.z*t);
            }
        }
        for(size_t i=0;i<n;i++){
            V p=samples[i];
            auto x=std::clamp(int(p.x),0,dim-1),y=std::clamp(int(p.y),0,dim-1);
            float delta=depth[y*dim+x]-p.z;
            float lit=1-ease(.016,.052,delta);
            sky[i]+=lit*(.83f+.52f*z.y+.187f*z.z-.073f*z.x);
        }
    }
    for(size_t i=0;i<n;i++){
        auto& v=verts[i+first];
        if(int(v.p.w)==Firefly||int(v.p.w)==Visor)continue;
        float fill=.33f+1.023f*ease(.027,.584,sky[i]/views);
        v.n.w*=fill;
    }
}
inline void make(){
    auto& room=wilds::shelter;
    // The snow post's stool, the northern cushion of the tea tray, the
    // shuttle stool and the mill's drawing desk, all in the workshop frame.
    const V seats[]={{1.309,.6195,-2.139},wilds::tea::tray+az(2.049f+Pi*.5f)*1.741f+Y*(.294f-wilds::tea::tray.y),
                     {-2.528,.6425,-1.557},move({3.76,.6195,1.563})(turn(Y,-2.13).vec({.565,0,.975}))};
    const float heading[]={-.543f,1.454f,1.047f,-1.332f};
    room.keeper=room.base(seats[region]);
    room.facing=room.yaw+heading[region];
    seed=34009+region*119;
    Scope model({X*32,Y*32,Z*32,O},Coat);
    auto vertex=verts.size(),index=inds.size();
    outfit();
    hood();
    if(region==0)postBag();
    else if(region==1)leafHat();
    else if(region==3)strawHat();
    arms();
    shadeFolds(vertex,index);
}
} // namespace keepers

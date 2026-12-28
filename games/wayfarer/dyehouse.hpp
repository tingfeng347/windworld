#pragma once
#include "shelters.hpp"
#include "tilework.hpp"

namespace wilds::dye {
using namespace craft;
using vaults::palace::star;
constexpr float w=6.3f,d=4.39f,h=5.47f;
const V loom{-4.108,1.532,-.271};
inline void layout(){foundation(-15.43f,7.67f,Pi,w,d);}
inline void linkUp(){
    shelterStop("蓝花染坊",{1.38,0,1.86},{-2.77,2.056,6.254},loom,loom+X*.72);
    path(4,shelter.id,{shelter.base({-.15,0,7.3}),shelter.base({0,0,3.27})},1.32);
}
// Eight-point stars and small gold-edged lozenges, repeated in a hand-laid
// border without laying a solid quad across any of the actual openings.
inline void band(float length,float breadth){
    box({0,0,0},{length,breadth,.049},Lazuli);
    float r=breadth*.346f;
    int n=std::max(1,int(length/(r*2.57f)));
    for(float s:signs){
        box({0,s*breadth*.368f,.027f},{length,.023f,.018},Lapis);
        box({0,s*breadth*.476f,.027f},{length,.019f,.019},Enamel);
    }
    for(int j=0;j<n;j++){
        V p=Z*.036+X*length*((j+.5f)/n-.5f);
        star(p,X,Y,r,j%3?Enamel:Porcelain);
        star(p+Z*.011,X,Y,r*.56,j%3?Tile:Enamel,5);
        if(!j)continue;
        V q=p-X*(length*.5/n);
        ribbon(q-X*r*.36,q+Y*r*.651,q+X*r*.36,q-Y*r*.651,Tile);
    }
}
inline void arcade(){
    for(float s:signs){
        V a{4.396f*s,h*.5f,0};
        box(a,{3.839f,h,.488},Chalk);
        V b{2.533f*s,1.426f,0};
        box(b,{.315,2.89,.713},Steps);
        for(float y:{.17f,.413f,2.311f,2.528f})
            box({b.x,y,0},{.596,.143,.864},y<.3f?Lapis:Patina);
        for(float t:signs){
            Scope border(move({s*3.441f,h*.5f,t*.269f})*turn(Y,t>0?0:Pi)*turn(Z,Pi/2));
            band(h,1.258);
        }
    }
    auto curve=[](float t,float f,float z){
        float a=t*Pi,b=.153f*sinf(9*Pi*t);
        float r=2.329f+f*.534f-abs(b)*(1-f);
        return V{r*cosf(a),2.617f+(.88f*r)*sinf(a),z};
    };
    for(int j=0;j<54;j++){
        float a=j/54.f,b=(j+1)/54.f;
        int m=j/3%2?Steps:Chalk;
        ribbon(curve(a,0,.367),curve(a,0,-.367),curve(b,0,-.367),curve(b,0,.367),m,.93);
        for(float s:signs){
            V p=curve(a,1,.237*s),q=curve(b,1,.237*s);
            ribbon(p,q,{q.x,h,q.z},{p.x,h,p.z},Chalk);
            ribbon(curve(a,0,.367*s),curve(b,0,.367*s),curve(b,1,.273*s),curve(a,1,.273*s),m);
            ribbon(curve(a,.634,.336*s),curve(b,.634,.336*s),curve(b,.887,.329*s),curve(a,.887,.329*s),j%2?Tile:Lapis);
            rod(curve(a,.15,.378*s),curve(b,.15,.378*s),.025,Enamel,6);
        }
    }
    for(float t:signs){
        Scope top(move({0,h-.218f,t*.295f})*turn(Y,t>0?0:Pi));band(12.42,.579);
    }
}
inline void architecture(){
    // The market apartments remain above the arched shop. At eye level
    // the player can look out to the dome and the opposite lane.
    {
        Scope gate(move(Z*d));
        arcade();
    }
    for(float s:signs){
        Scope side(move(X*s*w)*turn(Y,s*Pi/2));
        box(Y*.524,{2*d,1.162,.34},Steps);
        box(Y*4.761,{2*d,1.53,.39},Chalk);
        for(float t:signs){
            box({t*3.234f,2.489f,0},{2.323,3.146,.422},Chalk);
            for(float k:{1.087f,3.997f})box({0,k,0},{4.972,.158,.671},Lazuli);
            {
                Scope inner(move({t*2.336f,2.56f,-.271f})*turn(Y,Pi)*turn(Z,Pi/2));
                band(3.677,.428);
            }
            for(int i=0;i<3;i++){
                float x=t*(.405f+i*.821f);
                box({x,2.51f,0},{.049,3.012,.072},Mahogany);
            }
        }
        for(int j=0;j<10;j++){
            V b{-2.081f+j*.448f,3.847f,0};
            rod(b-X*.247,b-Y*.484,.031,Patina,6);
            rod(b-Y*.484,b+X*.237,.031,Patina,6);
        }
    }
    box({0,h*.5f,-d},{w*2,h,.421f},Chalk);
    for(float y:{.487f,3.779f,4.758f}){
        Scope inset(move({0,y,-d+.232f}));
        band(12.37,y>.64f?.753:.422);
    }
    for(float s:signs){
        for(float t:signs){
            box({s*5.984f,2.712f,t*4.053f},{.413,h,.462},Mahogany);
            beam({s*5.99f,3.61f,t*4.057f},{s*4.267f,5.161f,t*4.057f},.315,Bark);
        }
        for(int i=0;i<4;i++)box({s*(i+.5f)*1.571f,5.275f,0},{.217,.37,2*d+.357f},Bark,.726);
    }
    box({0,h-.037f,0},{2*w+.361f,.21,2*d+.37f},Steps);
    for(float t:signs){
        Scope rear(move({t*5.316f,2.88f,-d+.251f}));
        for(int sign:{-1,1}){
            Scope inset(move(X*sign*.581)*turn(Z,Pi*.5));
            band(3.88,.182);
        }
        for(int j=0;j<2;j++){
            V p=Y*(-1.194+1.363*j);
            box(p,{1.052,1.32,.033},Lapis);
            star(p+Z*.031,X,Y,.527,Enamel,12);
            star(p+Z*.044,X,Y,.412,Lazuli,8);
            star(p+Z*.058,X,Y,.317,Porcelain,8);
            star(p+Z*.07,X,Y,.241,Tile,6);
        }
    }
    // Sandstone floor with a ring of lapis points and ceramic corner tiles.
    for(int j=0;j<10;j++)for(int k=0;k<14;k++){
        V p{(k-6.5f)*.887f,.009f,(j-4.5f)*.854f};
        box(p,{.879f,.05f,.844f},(k+j)%5?Steps:Chalk,rnd(.74,.921));
        if(j==0||k==0||k==13||j==9){
            V q=p+Y*.032;
            star(q,X,Z,.383,Lapis);
            star(q+Y*.003,X,Z,.27,Tile,4);
        }
    }
    meridian::carpet({.313,.044,-.286},-.019,4.311,5.784,Lapis);
    for(V a:{V{2.95f,3.084f,.39f},V{-.74f,3.719f,-1.36f},V{-1.816f,3.536f,2.445f},V{-3.416f,3.773f,1.75f}}){
        rod(a,a+Y*(h-a.y),.016,Patina,6);
        orb(a,{.271,.407,.271},Light,12);
        for(float s:signs){
            disc(a+Y*.376*s,Y,.176,.065,Brass,12);
            rod(a+Y*.389*s,a+Y*.513*s,.164,Bark,10,1,.016);
        }
        for(int k=0;k<12;k++){
            V n=az(k*T/12);
            strand(11,5,[&](float t){return a+Y*(2*t-1)*.381+n*(.127+.158*sinf(Pi*t));},
                [](float){return .016;},Patina,.841);
        }
        for(float y:{-.149f,.148f})rim(a+Y*y,Y,.27,.016,.039,Patina,12);
        illuminate(a-Y*.21,3.13);
    }
}

inline void skeins(V p,float width,float yaw){
    Scope rack(move(p)*turn(Y,yaw));
    int n=int(width/.424f);
    rod(X*(-width*.57),X*(width*.57),.063,Timber,9);
    for(float s:signs)rod(X*s*width*.488,X*s*width*.488+Y*.643,.041,Shadow,7);
    const int dye[]={CrimsonSail,Damask,Rose,Flag,WildGold,Flax,Fern,Jade,Lapis,Cobalt,Silk,Violet};
    for(int i=0;i<n;i++){
        int m=dye[i%12];
        auto a=X*width*((i+.5)/n-.5);
        float h=rnd(.776,1.522);
        for(int k=-2;k<=2;k++){
            V start=a+X*k*.071;
            strand(15,6,[&](float t){
                float f=Pi*2*t;
                return start+Z*(.117f*sinf(f)+.029f*cosf(k+f*3))
                     +Y*(.143-.5*h*(1.-cosf(f)))+X*.037*sinf(k+f*2);
            },[](float f){return .046+.01*sinf(Pi*f);},m,rnd(.74,1.054));
        }
        for(float f:{.311f,.779f}){
            auto c=a+Y*(.143f-h*f);
            torus(c,Y,.186,.018,Enamel,12,4);
            torus(c+Y*.037,Y,.187,.015,Weave,12,4);
        }
    }
}
inline void weaving(){
    Scope work(move(loom)*turn(Y,Pi/2));
    for(float s:signs){
        for(float t:signs){
            auto a=V{s*1.846f,-1.511f,t*.714f};
            float high=t<0?3.457f:2.319f;
            box(a+Y*(high*.5),{.193f,high,.185f},Timber,.76);
            for(float h:{.25f,1.25f,high-.189f}){
                box(a+Y*h,{.233,.11,.234},Patina);
                bolt(a+Y*h+Z*.114,Z,.052,Brass);
            }
            box(a+Y*.093,{.298,.217,.367},Bark);
        }
        beam({s*1.846f,-.586f,1.17},{s*1.846f,1.128f,-.746},.136,Bark);
        box({s*1.826f,-.996f,0},{.163,.169,2.484},Bark);
        box({s*1.845f,.55f,0},{.176,.171,1.63},Bark);
    }
    for(V a:{V{0,1.694,-.714},V{0,.98,-.714},V{0,-.408,.843},V{0,-1.271,.841}}){
        rod(a-X*2.138,a+X*2.138,.104,Timber,17);
        for(float s:signs){
            disc(a+X*s*2.034,X,.138,.076,Brass,16);
            disc(a+X*s*2.156,X,.071,.116,Patina,12);
        }
    }
    // Individual warp threads go over the heddles and around the forward
    // cloth beam. The shuttle and the beater are separate rigid parts.
    for(int k=0;k<89;k++){
        float x=(k-44)*.0373f;
        int m=k%7==0?Wheat:k%4==0?Enamel:Letter;
        V a{x,1.714f,-.642f},b{x,.05f,-.282f},c{x,-.292f,.886f};
        Scope strand({},k%2?30:0);
        filament(a,b,.008,m,rnd(.647,1.04));
        filament(b,c,.008,m,.796);
    }
    {
        Scope reed({},29);
        for(float y:{.293f,.684f})box({0,y,-.158f},{3.489,.047,.061},Bark);
        for(int k=-21;k<=21;k++){
            V a=X*k*.076-Z*.158;
            rod(a+Y*.308,a+Y*.682,.009,Patina,5);
        }
        for(float s:signs){
            filament(X*s*1.568+V{0,.681,-.159},X*s*1.628+V{0,1.698,-.714},.016,Weave);
        }
    }
    box({0,-.137f,.261f},{3.758,.089,.388},Mahogany);
    {
        Scope shuttle({},28);
        V p{0,.013f,.295f};
        orb(p,{.427,.106,.131},Timber,21,1.14);
        box(p+Z*.11,{.554,.092,.031},Jade);
        box(p+Y*.092,{.526,.036,.127},TealSilk);
        for(float s:signs){
            disc(p+X*.231*s,X,.119,.031,Patina,12);
            disc(p+X*.409*s,X,.051,.061,Brass,12);
        }
        for(int j=-3;j<=3;j++)rim(p+X*j*.052,X,.136,.01,.017,SeaGlass,13);
    }
    // Earlier red-and-gold motif, then four individually laid green picks.
    box({0,-.833,.952},{3.327,1.056,.051},Rug);
    box({0,-.324,.949},{3.358,.07,.071},Braiding);
    for(float s:signs){
        for(int j=0;j<3;j++)box({s*(1.594f-j*.072f),-.811f,.991f},{.032,1.049,.021},j==1?Lapis:Enamel);
    }
    for(float y:{-.431f,-1.113f,-1.315f}){
        box({0,y,.981f},{2.82f,.024f,.014f},Braiding);
        box({0,y+.031f,.981f},{2.82f,.013f,.014f},Tile);
    }
    for(int j=0;j<15;j++){
        V p=X*(j-7)*.183+V{0,-1.214f,.987f};
        star(p,X,Y,.094,j%2?Calico:Amber,6);
        star(p+Z*.007,X,Y,.051,j%2?Lazuli:TealSilk,4);
    }
    for(int j=0;j<104;j++){
        V p{(j-51.5f)*.0318f,-1.341f,.976f};
        filament(p,p-Y*rnd(.068,.167)+X*.009,.008,j%3?Weave:Chalk);
    }
    {
        Scope threads({},31);
        for(int j=0;j<4;j++){
            float y=-.5925f-.155f*j;
            box({0,y,1.008f},{2.842,.144,.014},j%2?Jade:TealSilk);
            for(int i=-8;i<=8;i++){
                V p{.166f*i,y,1.031f};
                V l=Y*.064,r=X*.076;
                ribbon(p-l,p-r,p+l,p+r,(i+j)%2?Enamel:SeaGlass);
                star(p+Z*.007,X,Y,.038,j%2?Lazuli:Weave,4);
            }
        }
    }
    skeins({0,2.614,-.902},4.582,0);
    craft::stool({1.286,-1.509,1.58});
}
inline void vat(V p,float r,float h,int tint){
    lathe(p,Y,{{.713f*r,0},{r,h*.581f},{r*.886f,h*.767f},{.761f*r,h*.924f},
        {.781f*r,h},{.673f*r,h},{.709f*r,h*.688f},{0,h*.631f}},Copper,21,.723);
    for(float f:{.263f,.618f,.971f})rim(p+Y*h*f,Y,r*(f<.3?.839:f>.7?.78:1),.032,.057,Patina,24);
    disc(p+Y*h*.873,Y,r*.716,.027,tint,28);
    V a=az(p.x*3.981f);
    rod(p+Y*h*.822+a*r*.197,p+Y*h*1.637+a*r*.725,.043,Timber,9);
    for(float s:signs)torus(p+X*s*r*.905+Y*h*.61,Z,r*.26,.037,Brass,17,6);
}
inline void build(){
    Workshop room;architecture();weaving();
    skeins({.47,4.633,-3.693},8.351,0);
    table({.57,0,-3.424},5.68,1.36,1.047);
    for(int i=0;i<19;i++){
        int pigment[]={Jade,Rose,TealSilk,CrimsonSail,Porcelain,Amber};
        V p=V{(i%10-4.5f)*.493f+.53f,1.057f,i<10?-3.652f:-3.174f};
        spool(p,rnd(.119,.186),rnd(.291,.633),pigment[i%6]);
    }
    for(int j=0;j<4;j++){
        int mats[]={Damask,WildGold,TealSilk,Jade};
        V o={4.673f-.26f*sinf(j*2.473f),0,(j-1.5f)*1.643f};
        vat(o,.709,.998f-.16f*(j%2),mats[j]);
        vase(o-X*.942+Z*.49,.263,.673,mats[(j+1)%4]);
    }
    // Bolt ends and rolled rugs rest against the rear wall.
    for(int j=0;j<5;j++){
        int m=j%2?TealSilk:Damask;
        V a={-3.56f+j*.286f,.06f,-3.819f};
        V b=a+V{-.036f,1.352f+j*.153f,.22f};
        rod(a,b,.157,m,13);
        for(float t:{.16f,.221f,.861f,.917f})disc(mixLinear(a,b,t),norm(b-a),.164,.032,Brass,13);
        disc(b,norm(b-a),.076,.021,Weave,11);
        disc(b+Y*.024,norm(b-a),.051,.026,Shadow,11);
    }
    for(float s:signs){
        V o{s*4.37f,0,3.492f};
        vase(o,.546,1.08,Lapis);
        for(int i=0;i<4;i++)lanternGrass(o+Y*.896+az(i*1.76)*.187,i%2?Rose:Bloom);
        V e{s*3.466f,0,5.018f};
        lantern(e+Y*2.53,1.17);
        rod(e+Y*2.89,e+V{0,3.135,-.65},.041,Patina,6);
        vase(e,.453,.882,Jade);lanternGrass(e+Y*.81,WildGold);
    }
    chest({2.526,0,2.999},-.691,1.338);
}
}

#pragma once
#include "world.hpp"

// Snow collected on the upward side of a twig, interrupted black lenticels
// and a few dried berry clusters keep these trees distinct from the cedars.
namespace snowdrifts {
inline void birch(){
    auto trunk=[](float v){
        return Y*(8.21f*v)+X*(.261f*v-.114f*sinf(v*7))+Z*(.069f*sinf(4.7f*v));
    };
    auto bark=[](float v){return .239f-.211f*v;};
    strand(15,9,trunk,bark,Pearl);
    for(int i=0;i<68;i++){
        float u=rnd(0,.89),a=rnd(0,T);
        V p=trunk(u);float r=bark(u)+.008;
        V q=p+az(a)*r;
        V left=p+az(a-.71f)*r,right=p+az(a+.43f)*r;
        triFace(q+Y*r*.206,left,q-Y*r*.139,Ash);
        triFace(q+Y*r*.206,right,q-Y*r*.139,Ash);
        if(i%5==0)rod(q,q+az(a)*.083+Y*.12,r*.28,Ash,6,1,r*.224);
    }
    for(int k=0;k<15;k++){
        float v=.29f+.045f*k;
        V a=trunk(v),d=az(k*2.41f),l=cross(d,Y);
        float w=rnd(1.27,2.23)*(.95f-v*.41f),r=rnd(.051,.093)*(.95f-v*.39f);
        V b=a+d*w*.57+Y*rnd(.37,.93),c=b+d*w*.46+Y*rnd(.36,.79)+l*.19;
        rod(a,b,r,Pearl,6,.89,r*.683);rod(b,c,r*.68,Ash,5,.93,.021);
        if(k%3!=1)rod(a+Y*r*.77,b+Y*r*.84,r*1.37,Snow,6,.93,r*.69);
        for(float sign:signs){
            V e=b+l*sign*rnd(.26,.76)+Y*rnd(.31,.9)+d*w*.34;
            rod(b,e,.037,Ash,5,.97,.012);
            V tip=e+d*.35-Y*rnd(.12,.54);
            rod(e,tip,.018,Leather,5,1,.009);
            if(k%4==2)for(int j=0;j<5;j++)
                orb(e+az(T*j/5)*.066-Y*rnd(.061,.166),{.061,.071,.061},Scarlet,5);
        }
        if(k%2==0)rod(c,c+Y*.51+d*.18,.028,Ash,5,1,.008);
    }
}
inline void grove(){
    V c=center(3);
    for(int i=0;i<23;i++){
        V p=c+az(T*i/23)*(i%3?7.65f:6.33f);
        if(!clearAt(p,.73))continue;
        float s=rnd(.82,1.33);
        scatter(SilverBirch,p,i*2.4,s,rnd(.79,1.38));
        block(p,.245*s);
        scatter(SnowBoulder,p,i,.89,.96);
        if(i%4==0){
            V q=p-Y*.027;
            disc(q+Y*1.912,Y,.239*s,.154,Scarlet,10);
            filament(q+Y*1.95,q+Y*2.04+Z*.497,.045,Scarlet);
        }
    }
}
inline void fingerpost(int where,V pos){
    if(!clearAt(pos,.54))return;
    block(pos,.23);
    rod(pos,pos+Y*3.641,.139,Timber,7,1,.123);
    for(float h:{.25f,1.39f,3.57f})disc(pos+Y*h,Y,.178,.125,Brass,10);
    orb(pos+Y*3.752,{.213,.155,.209},Snow,10);
    scatter(SnowBoulder,pos,.34,.781,.63);
    int j=0;
    for(auto& path:roads){
        if(path.from!=where&&path.to!=where)continue;
        auto& line=path.points;
        V d=norm(horizontal((path.from==where?line.at(1):line[line.size()-2])-center(where)));
        V n=cross(d,Y),p=pos+Y*(3.19f-.461f*j);
        int m=j==0?Vermilion:j==1?Indigo:Leather;
        V tip=p+d*1.92,l=p-d*.23,r=p+d*1.671;
        beam(l,r,.367,m,Y,.134);
        for(float s:signs){
            V shift=n*(s*.067f);
            triFace(r+shift+Y*.19,r+shift-Y*.19,tip+shift,m);
            for(int k=0;k<=j;k++)disc(p+shift+d*(.33f+.221f*k),n,.073,.019,Snow,6);
            V arr=r+shift+n*s*.013-d*.089;
            for(float t:signs)filament(arr,arr-d*.15+Y*(.101*t),.023,Linen);
        }
        rod(l+Y*.187,r+Y*.192,.071,Snow,7,.86,.054);
        j++;
    }
    lamp(pos+X*.294,1.09);
}
inline void vane(){
    V p=center(5)-Z*6.15;
    block(p,.58);
    disc(p+Y*.245,Y,.91,.492,Stone,11);
    disc(p+Y*.523,Y,.881,.122,Snow,12);
    for(float s:signs)rod(p+X*.55*s+Y*.47,p+Y*4.47,.12,Timber,7);
    rod(p+Y*.45,p+Y*6.49,.16,Timber,9,1,.081);
    for(float h:{.63f,3.11f,5.37f,6.46f})disc(p+Y*h,Y,.203,.17,Brass);
    ball(p+Y*6.63,.262,Light,14);
    V c=p+Y*5.63;
    Scope motion({},spin(c,1.13,Y));
    for(int j=0;j<3;j++){
        V d=az(T*j/3),x=cross(d,Y),b=c+d*1.28;
        rod(c,b,.058,Brass,7);
        lathe(b,x,{{.009,-.32},{.19,-.268},{.295,-.18},{.336,0},{.308,0},{.152,-.147},{.013,-.22}},Copper,14);
        torus(b,x,.332,.032,Wick,14,5);
    }
}
inline void cairn(V p,float height,int n=7){
    if(!clearAt(p,.94))return;
    block(p,.72);
    float u=height/n;
    for(int j=0;j<n;j++){
        float r=1.f-.667f*j/n;
        V q=p+Y*(j+.39)*u+az(2.4*j)*r*.102;
        orb(q,{r*.79f,u*.624f,r*.653f},j%3==2?Stone:Cliff,8,rnd(.66,1.01));
        orb(q+Y*(u*.365f),{r*.672f,u*.348f,r*.563f},Snow,9);
    }
    lantern(p+Y*(height+.245),1.08);
    for(float s:signs)scatter(SnowBoulder,p+Z*.858*s,s,.96,.98);
}

inline void pass(){
    V c=center(18);
    V a=c+V{-5.32,0,2.87},b=c+V{5.85,0,-.63};
    cairn(a,2.11);cairn(b,2.93,8);
    a+=Y*3.625;b+=Y*4.429;
    for(V q:{a,b}){
        rod(q-Y*2,q+Y*1.02,.082,Timber,6);
        ball(q+Y*1.06,.144,Brass,10);
    }
    auto line=[&](float t){return mixLinear(a,b,t)-Y*(1.72f*t*(1-t));};
    strand(24,5,line,[](float){return .036;},Weave);
    for(int k=0;k<17;k++){
        float u=(k+.15f)/17;
        V p=line(u),q=line(u+.044),wind=X*.327+Z*.225-Y*rnd(.432,.73);
        const int cloth[]={FlagBlue,Sail,Flag,Lapis,Dapple};
        ribbon(p,q,q+wind,p+wind-Z*.13,cloth[k%5]);
        rod(p,q,.042,Weave,6);
    }
}
// Water flash-frozen in a meander through the lower pass. Thinner fractures
// feather off each main seam. The whole surface remains walkable.
inline void brook(){
    V c=center(20)+Y*.066;
    auto edge=[&](float v,float side){
        float z=v*4.9f;
        float r=(1.49f+.48f*cosf(3*v))*(1-v*v*.54f);
        return c+Z*z+X*(.873f*sinf(3.45f*v)+side*r);
    };
    for(int i=0;i<30;i++){
        float u=i/15.f-1,v=(i+1)/15.f-1;
        ribbon(edge(u,-1),edge(u,1),edge(v,1),edge(v,-1),Ice);
        for(float s:signs){
            V p=edge(u,s),q=edge(v,s);
            rod(p,q,.131,Frost,6,.86,.16);
            if(i%4==0)orb(p+X*.19*s,{.34,.146,.368},Snow,8);
            if(i%8==3)scatter(WinterRush,p+X*s*.53,i,.511,.52);
        }
    }
    for(int j=0;j<12;j++){
        float f=rnd(-.91,.94);
        V a=edge(f,j%2?.981:-.981)+Y*.009;
        for(int k=0;k<4;k++){
            V b=a+X*(j%2?-1:1)*rnd(.146,.45)+Z*rnd(-.359,.214);
            filament(a,b,.014,Frost);
            if(k==1)filament(b,b+Z*.416-X*.169,.011,Pearl);
            a=b;
        }
    }
}
inline void rift(){
    V c=center(11);
    for(int i=0;i<9;i++){
        V d=az(-1.89f-.162f*i),q=c+d*6.45;
        if(!clearAt(q,.56))continue;
        float h=6.33f+2.57f*sinf(i*.59f);
        crag(q-Y*.526,1.02,h,AlpineWall,.77,8,.14);
        V rim=q+Y*(h-.67f);
        orb(rim,{1.095,.411,1.21},Snow,10);
        for(int j=0;j<4;j++){
            V root=rim-d*.981+X*rnd(-.661,.623);
            rod(root,root-Y*rnd(1.173,3.78),rnd(.158,.33),Ice,6,.92,.013);
        }
        block(q,.771);
    }
}
inline void chart(){
    V c=center(16)+Y*.063;
    disc(c-Y*.041,Y,4.56,.083,Indigo,48);
    for(float r:{1.77f,3.167f,4.46f})rim(c,Y,r,.055,.059,Brass,60);
    for(int j=0;j<36;j++){
        V d=az(T*j/36);
        rod(c+d*4.381,c+d*(j%3==0?3.84f:4.189f),.026,Copper,6);
        if(j%3==0)disc(c+d*3.72,Y,.088,.059,Light,9);
    }
    const V stars[]={{-2.61,0,-1.76},{-1.339,0,-1.974},{-.819,0,-.593},{-1.601,0,.161},
        {.396,0,-.638},{1.43,0,.032},{2.025,0,1.237},{2.6,0,2.337}};
    for(int i=0;i<8;i++){
        V a=c+stars[i]+Y*.022;
        float r=i%3?.143f:.209f;
        disc(a,Y,r,.064,Glow,9);
        torus(a,Y,r+.07,.022,Brass,11,4);
        if(i)rod(a,c+stars[i-1]+Y*.022,.022,Brass,6);
    }
    for(int k=0;k<2;k++){
        V p=c+az(k==0?-2.38:.45)*5.96;
        cairn(p,1.49f,5);
    }
}
inline void sledge(V c){
    if(!clearAt(c,1.27))return;
    block(c,1.19);
    Scope yaw(move(c)*turn(Y,-.39));
    for(float s:signs){
        V p=X*(s*.621f)+Y*.124;
        rod(p+Z*1.33,p-Z*1.32,.055,Metal,7);
        cord(p-Z*1.32,p-Z*1.92,p-Z*1.83+Y*.637,p-Z*1.33+Y*.582,.058,Metal,9,6);
        for(float t:signs)beam(p+Z*t*.87,p+Z*t*.87+Y*.38,.142,Leather);
    }
    for(int i=0;i<7;i++)box(V{0,.531f,(i-3)*.38f},{1.556,.13,.342},Plank);
    box({.013,.936,.434},{1.24,.739,.91},Timber);
    for(float s:signs){
        box({.439f*s,.932,.43},{.092,.795,.969},Indigo);
        box({0,.947f+s*.28f,.43},{1.291,.082,.968},Leather);
    }
    rod({-.676,.82,-.43},{.676,.82,-.43},.29,Scarlet,14);
    for(float s:signs)disc({.449f*s,.82,-.43},X,.307,.071,Weave,14);
    cord({-.687,.545,-1.628},{-.456,.12,-2.34},{.616,.123,-2.653},{.687,.545,-1.628},.042,Weave,15,5);
}
inline void enrich(){
    seed=216547;
    grove();vane();pass();brook();rift();chart();
    fingerpost(1,center(1)+V{4.42,0,.821});
    fingerpost(13,center(13)+V{4.32,0,-4.104});
    sledge(center(6)+V{-1.14,0,-5.11});
    cairn(center(8)+V{-5.667,0,-1.81},2.764);
    cairn(center(8)+V{3.05,0,5.287},1.92,6);
}
}

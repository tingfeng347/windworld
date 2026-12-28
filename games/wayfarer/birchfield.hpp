#pragma once
#include "wilds.hpp"
#include "posthouse.hpp"

namespace wilds::birch {
inline float stream(float z){return 8.41f+7.3f*sinf(z*.062f+.16f)-.027f*z;}
inline float slope(float x,float z){
    float hill=2.21f+.86f*sinf(z*.093f)+.67f*sinf(x*.19f-z*.085f)+noise2(.087*x,.09*z);
    float drop=4.67f*ease(31,61,-x)+4.2f*ease(24,66,-z)+2.75f*ease(26,62,x);
    float bank=2.47f+1.67f*noise2(z*.21f,2);
    float q=abs(x-stream(z));
    float h=1.87f+(hill+drop)*ease(bank+.23f*sinf(z*1.46f),bank+15,q);
    float gap=(1-ease(0,14,abs(x+5)))*ease(36,48,z);
    float rim=ease(49+9*gap,68,std::max(abs(x),abs(z)))*(10+9*noise2(x*.109f,z*.094f));
    return std::max(h,2.0f)+rim;
}
inline void layout(){
    land(Snow,Track,2.017f,slope,[](float x,float z,float){return std::max(abs(x),abs(z))<58+2*noise2(x*.194,z*.15);});
    water=Water;rock=Cliff;post::layout();
    stop(-5,51,"晨雾山口");
    viewfinder(-11,33,"红绳道标","两家炊烟",at(-22.66f,15,3.43f),8.8,
               "一扇窗亮了，又一扇。屋顶上的烟拧成了一股。");
    stop(-36,31,"白桦洼");stop(-47,5,"雪莓坡");stop(-21,-1,"木屋后径");
    stop(-43,-27,"风旗阵");
    viewfinder(-14,-32,"霜枝垭口","清晨的守望",at(-31,-44,8.37f),8.47f,
               "天亮之后，守塔人还把那一盏灯留给最迟回家的人。");
    stop(5,-49,"溪源");stop(29,-36,"断冰坡");stop(45,-13,"蓝影台");stop(39,13,"松鸦林");
    viewfinder(15,30,"冻河湾","青色的桥",V{12,11.12,7},14.71f,
               "水在桥下睡着了。冰壁透亮，里面还留着夏天的泡沫。");
    stop(12,7,"冰拱之下");stop(7,-16,"雪线");stop(-10,7,"驮马道");stop(36,39,"猎户窝棚");
    path(0,1,{{-6,0,42}});path(0,11,{{3,0,43}});path(0,15,{{16,0,49}});
    path(1,2,{{-23,0,30}});path(1,14,{{-8,0,20}});path(1,11,{{-1,0,32}});
    path(2,3,{{-39,0,16}});path(2,4,{{-32,0,12}});path(3,4,{{-36,0,1}});
    path(3,5,{{-50,0,-12}});path(4,14);path(4,5,{{-26,0,-14}});path(4,6,{{-15,0,-16}});
    path(5,6,{{-31,0,-31}});path(6,7,{{-8,0,-43}});path(6,13);path(7,8);path(7,13,{{3,0,-31}});
    path(8,9,{{41,0,-30}});path(8,13,{{19,0,-30}});path(9,13,{{28,0,-17}});
    path(9,10,{{43,0,3}});path(10,15);path(10,11,{{28,0,23}});path(11,15);
    path(11,12,{{14,0,17}});path(12,13,{{10,0,-8}});path(13,14,{{-5,0,-6}});
    path(11,14,{{3,0,21},{-8,0,17}});
    post::linkUp();markGrain();
}
inline void glacialBridge(){
    Scope localBridge(move({12,1.42,7}));
    auto archPoint=[](float u,float v){
        float a=u*Pi;
        V radial={cosf(a),sinf(a),0};
        float t=cosf(T*v),q=sinf(T*v);
        float d=.83f*noise2(t*1.84f+q,u*17)+.88f*noise2(t+q*4,u*8);
        float width=2.19f+.65f*cosf(2*a)+d;
        float r=12.58f+t*width;
        float shelf=ease(-.78f,.83f,t);
        float shatter=1.42f*noise2(q*4.36f,27*u)+.54f*noise2(q*9.2f,62*u);
        float sweep=sinf(a)*(.56f-.483f*cosf(a*2.4f));
        float loft=shelf*(1.63f+5.67f*cosf(a)+sinf(a*5.8f)*.596f);
        float ceiling=10.8f*sinf(a)+2.66f*sinf(a*2.f)+.45f*cosf(4.81f*a);
        float ledge=2.81f*shelf+std::max(-.39f,loft+shatter-.69f);
        float y=ceiling+(t+1)*1.946f+ledge;
        return V{r*radial.x-.73f*sinf(3*a)+sweep*1.51f+.54f*(d-.8f),y-.38f,
                 q*(width+1.26f)+1.68f*cosf(3.7f*u)+shatter*.84f};
    };
    patch(113,32,archPoint,BlueIce,.95,-1,true);
    for(int j=0;j<52;j++){
        float u=rnd(.031,.924),b=rnd(.041,.252);
        V p=archPoint(u,b);
        V dir=norm(V{.31f*cosf(Pi*u)+.19f,1,.07f});
        float radius=rnd(.52,1.29);
        V top=p+dir*rnd(.19,1.63);
        int m=j%3?BlueIce:Glacial;
        rod(p-dir*rnd(.94,3.42),top,radius,m,6,rnd(.71,1.15),radius*.77);
        rod(top-dir*.43,top+Y*.23,radius*.81,Snow,7,rnd(.83,1.06),radius*.67);
    }
    patch(97,23,[&](float u,float v){
        float f=.022f+u*.965f;
        V p=archPoint(f,v*.465f-.216f);
        return p+V{cosf(f*Pi)*.128f,.31f+.51f*noise2(p.x*.62,p.z*.56),.16f};
    },Snow,1.04,1,true);
    for(int j=0;j<276;j++){
        float u=rnd(.079,.908),v=j%2?rnd(.22,.375):rnd(.71,.82);
        V a=archPoint(u,v),b=a+V{rnd(-.13,.13),-rnd(.36,2.73),rnd(-.18,.16)};
        if(a.y<5.89)continue;
        float s=rnd(.056,.246);
        rod(a+Y*.284,b,s,j%3?BlueIce:Frost,5,rnd(.67,1.21),s*.035);
        if(j%9==0)rod(a+Y*.18,a-Y*.42,s*1.11,Snow,7,.85,s*.12);
    }
    // Wind-scoured overhangs at each foot flare beyond the arch's span.
    for(float sign:signs){
        for(int j=0;j<16;j++){
            V q=X*sign*(13.6f+rnd(-1.1,3.18))+az(j*2.4)*rnd(.72,4.3)-Y*1.5;
            float h=rnd(3.61,8.2),w=rnd(.67,1.78);
            rod(q,q+Y*h-X*sign*rnd(.07,1.4),w,BlueIce,6,rnd(.58,1.12),w*.23);
        }
        for(int k=0;k<4;k++)illuminate({sign*(8.f+.31f*k),4.f+1.453f*k,1.14f},-19);
    }
}
inline void cord(V p,V q){
    float span=len(p-q);
    int n=std::max(7,int(roundf(span/.79f)));
    auto line=[&](float t){return mixLinear(p,q,t)-Y*(.041f*span*4*t*(1-t));};
    auto dir=norm(q-p);
    for(int j=0;j<n;j++){
        float u=float(j)/n;V a=line(u),b=line(float(j+1)/n);
        filament(a,b,.024,Leather);
        V center=(a+b)*.5f;
        if(j%5==1)lantern(center-Y*.27,.67);
        else{
            int m=j%3?Flag:Calico;
            V end=center+V{.03,-rnd(.51,.875),rnd(.07,.29)};
            triFace(center-dir*.243,center+dir*.243,end,m);
        }
    }
}
inline void cabin(float x,float z,float angle,float scale){
    V p=at(x,z);
    alpine::lodge(p,angle,scale);
    box(p-Y*1.22,{5.3f*scale,2.43f,4.22f*scale},Cliff,1,az(angle+Pi/2),Y,az(angle));
    solid(x,z,2.59f*scale,2.05f*scale,angle);
    V front=az(angle),right=cross(Y,front);
    for(float s:signs){
        V a=p+front*2.42f*scale+right*s*2.195f*scale;
        rod(a-Y*2,a+Y*3*scale,.073,Timber,7);lantern(a+Y*1.88*scale,1.01);
    }
}
inline void scenery(){
    glacialBridge();
    post::build();cabin(-27,19,.74,.96);
    cabin(-43,-7,.96,.88);cabin(45,41,-2.25,1.08);
    V tower=at(-31,-44);
    alpine::tower(tower,12.22);
    for(int i=0;i<16;i++){
        V a=az(i*T/16),b=az((i+1)*T/16);
        V p=tower+a*2.39+Y*11.8;
        V q=tower+b*2.39+Y*11.8;
        rod(p,p+Y*1.16,.064,Bark,6);
        for(float y:{.47f,1.1f})rod(p+Y*y,q+Y*y,.052,Timber,6);
        rod(p,tower+a*1.46+Y*9.63,.086,Timber,6);
        if(i%4==0)lantern(p-Y*.23,1.04);
        for(int j=0;j<4;j++){
            V center=tower+a*(1.976-j*.15)+Y*(2.94+j*2.36);
            if((i+2*j)%4==0){
                box(center,{.64,1.06,.13},Ash,1,cross(Y,a),Y,a);
                box(center+a*.084,{.447,.853,.083},Light,.86,cross(Y,a),Y,a);
                rod(center-Y*.53+a*.13,center+Y*.54+a*.13,.039,Timber,6);
            }
        }
    }
    disc(tower+Y*11.63,Y,2.52,.28,Timber,24);
    disc(tower+Y*11.77,Y,2.56,.144,Snow,24);
    for(float y:{1.14f,4.4f,9.01f}){
        float r=2.19f-y*.053f;
        disc(tower+Y*y,Y,r,.32,Bark,20);
        disc(tower+Y*(y+.16),Y,r+.051,.127,Snow,20);
    }
    rod(tower+Y*14.44,tower+Y*16.95,2.34,Scarlet,16,.89,.163);
    rod(tower+Y*14.49,tower+Y*14.72,2.42,Snow,16,.93,2.21);
    rod(tower+Y*15.73,tower+Y*16.92,1.23,Snow,16,.93,.17);
    rod(tower+Y*16.79,tower+Y*19.4,.063,Brass,6);
    ball(tower+Y*19.43,.16,Light,9);
    V mast=tower+Y*19.08;
    triFace(mast,mast-Y*1.1,mast+Z*3.1-Y*.74,Flag);
    for(int k=0;k<3;k++){
        V p=at(-35.f-1.28*k,-37+1.44*k);
        rod(p,p+Y*(4.5-.67*k),.053,Bark,7);
        lantern(p+Y*(4.68-.67*k),.91);
        triFace(p+Y*(4.3-.67*k),p+Y*(3.43-.67*k),p+Z*2+Y*(3.6-.67*k),Flag);
    }
    for(int j=0;j<2;j++){
        float x=j?3.4f:-6.2f,z=j?32.f:27.5f;
        V p=at(x,z);
        rod(p,p+Y*5.6,.104,Bark,8,1,.084);
        disc(p+Y*5.36,Y,.169,.185,Brass);
        lantern(p+Y*5.74,1.37);
    }
    cord(at(-6.2,27.5,5.34),at(3.4,32,5.34));
    for(auto p:{at(-.62f,43),at(-31,29),at(-28,-25),at(20,23),at(29,-9),at(46,8)}){
        snowdrifts::cairn(p,rnd(1.67,2.27),6);
        rod(p+Y*1.34,p+Y*1.47,.685,Scarlet,11);
        triFace(p+Z*.67+Y*1.35,p+Z*.67+Y*1.51,p+X*1.56+Y*.526+Z*.73,Flag);
    }
    for(V p:{at(-14,49),at(-12,45),at(3,47),at(-38,-17),at(23,36),at(-41,37)}){
        scatter(SilverBirch,p-Y*.14,rnd(0,T),1.45,1.49);solid(p,.43);
    }
    {
        Scope background({},126);
        ranges::backbone();
        for(int i=0;i<108;i++){
            V p=az(T*i/108)*rnd(77,104);
            float h=rnd(14,39),w=rnd(8,26);
            crag(p-Y*4,w,h,Cliff,.32,13,.29,.78);
            crag(p+Y*h*.19,w*.88,h*.75,Peak,.2,12,.29);
        }
    }
    for(int i=0;i<810;i++){
        float x=rnd(-67,67),z=rnd(-67,67);V p=at(x,z);
        if(shelter.contains(p,1.48f)||abs(x-stream(z))<6||beaten(x,z)>.013||!clearAt(p,1.11))continue;
        if(x> -28&&x<32&&z> -8&&z<55)continue;
        if(abs(x)<53&&abs(z)<53&&noise2(x*.093,z*.074)<.49)continue;
        Scope edge({},std::max(abs(x),abs(z))>60?126:0);
        float h=rnd(.74,1.76);
        if(i%5==0&&abs(z)<57&&abs(x)<57){
            scatter(SilverBirch,p-Y*.15,rnd(0,T),h,h*1.08);
            solid(p,h*.31f);
        }else if(i%13==0&&abs(x)<56&&abs(z)<56){
            alpine::fir(p-Y*.13,h*8);solid(p,h*.68f);
        }else{
            scatter(Spruce,p-Y*.13,rnd(0,T),h,h*.86f,rnd(.74,1.18));solid(p,h*.61f);
        }
    }
    for(int j=0;j<150;j++){
        float x=rnd(-54,54),z=rnd(-54,54);
        if(shelter.contains(at(x,z),1.48f)||abs(x-stream(z))<3.52||!clearAt(at(x,z),1.06))continue;
        V p=at(x,z);
        float size=rnd(.54,1.36);
        scatter(SnowBoulder,p,rnd(0,T),size,size);solid(p,.76*size);
    }
    bakeObstacles();
}
inline void details(){
    panel({0,sea,0},X*136,-Z*136,Ice);
    for(int i=0;i<1220;i++){
        float x=rnd(-57,57),z=rnd(-57,57);V p=at(x,z);
        if(beaten(x,z)>.281f||p.y<2.4)continue;
        float h=rnd(.33,.92);if(shelter.contains(p,.38f))continue;scatter(WinterRush,p,rnd(0,T),h,h);
    }
}
inline void build(){layout();scenery();finishFloor();skin();details();}
}

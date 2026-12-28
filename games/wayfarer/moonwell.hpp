#pragma once
#include "world.hpp"

namespace moonwell {
// A true hollow crescent, with a gold lip along its inner and outer arcs.
inline void crescent(V p,float radius,int mat){
    const int N=36;
    auto arc=[&](float t,bool inner){
        float a=-2.14f+4.28f*t;
        V v={-cosf(a),sinf(a),0};
        if(inner)v.x+=.683f*sinf(Pi*t);
        return p+v*radius;
    };
    V front=Z*(radius*.081);
    for(int i=0;i<N;i++){
        float t=i/float(N),s=(i+1)/float(N);
        V a=arc(t,false),b=arc(s,false),c=arc(s,true),d=arc(t,true);
        ribbon(a+front,b+front,c+front,d+front,mat);
        ribbon(a-front,b-front,c-front,d-front,mat);
        ribbon(a+front,b+front,b-front,a-front,Brass);
        ribbon(c+front,d+front,d-front,c-front,Brass);
        filament(a+front,b+front,.021*radius,Calico);
        filament(c+front,d+front,.021*radius,Calico);
    }
}
inline void star(V p,float size,int mat){
    for(int i=0;i<8;i++){
        V d=radial(T*i/8);
        V side=cross(d,Z);
        V a=p+d*(size*(i%2?.68:1.02));
        triFace(p+side*(.161*size),p-side*(.161*size),a,mat);
    }
}
inline void well(){
    V pivot=center(19)-X*1.989-Z*5.76;
    block(pivot,1.94);
    Scope frame(move(pivot)*turn(Y,.217));
    for(int j=0;j<4;j++){
        for(int k=0;k<18;k++){
            float a=(k+.5f*(j%2))*T/18;
            Scope brick(turn(Y,a));
            V q=Z*1.466+Y*(.147+j*.304);
            box(q,{.527,.287,.46},j==2?Lapis:j==1?Clay:Sand,rnd(.83,1.041));
            if(j==2)star(q+Z*.249,.131,k%3?Brass:Glow);
        }
    }
    for(float h:{.131f,.61f,.918f,1.165f}){
        torus(Y*h,Y,1.711,.041,Brass,32,5);
    }
    torus(Y*1.23,Y,1.532,.183,Indigo,32,6);
    torus(Y*1.289,Y,1.393,.036,Light,32,5);
    disc(Y*.666,Y,1.33,.063,Oasis,28);
    illuminate(Y*1.238,-8.63);
    // Open A-frame, spindle, a helical rope winding and a handled bucket.
    for(float side:signs){
        V t=X*1.487*side+Y*4.832;
        for(float sign:signs)beam(X*1.487*side+Z*.682*sign+Y*1.186,t,.196,Timber);
        rod(t-Y*.62,t+Y*.61,.182,Indigo,8);
        for(float y:{-.481f,.166f,.561f})disc(t+Y*y,Y,.249,.164,Brass,10);
        disc(t-Y*.431,X,.318,.273,Copper,12);
        filament(t+Y*.493,t+Y*.947,.043,Brass);
        lantern(t+Y*.946,.97);
    }
    beam({-1.852,5.216,0},{1.852,5.216,0},.177,Indigo);
    for(int i=-5;i<=5;i++){
        V p=Y*5.124+X*(i*.223);
        V a=p-Y*(.352+.142*cosf(i*.942));
        filament(p,a,.018,Brass);
        ball(a,.066,i%2?Brass:Glow,7);
    }
    crescent(Y*5.854,.613,Light);
    star({.256,5.921,.084},.231,Glow);
    V hub=Y*4.403;
    {
        Scope winding({},spin(hub,2.262,X,19));
        rod(hub-X*2.19,hub+X*2.19,.146,Timber,11);
        for(int i=-8;i<=8;i++)torus(hub+X*(i*.067),X,.212,.038,Weave,13,5);
        for(float side:signs){
            V p=hub+X*1.997*side;
            disc(hub+X*.657*side,X,.36,.138,Indigo,13);
            torus(p,X,.683,.073,Brass,18,6);
            for(int i=0;i<8;i++)filament(p,p+turn(X,T*i/8).vec(Y)*.646,.037,Timber);
            rod(p+Y*.68,p+Y*.68+X*side*.36,.073,Leather,7);
        }
    }
    {
        Scope bucket({},179);
        V p=Z*.211+Y*1.61;
        rod(p,p+Y*.71,.347,Timber,12,.83,.477);
        for(float k:{.042f,.61f})torus(p+Y*k,Y,k<.3?.358:.469,.048,Brass,13,6);
        disc(p+Y*.701,Y,.427,.084,Glow,15);
        for(float s:signs)filament(p+Y*.64+X*(s*.437),p+Y*1.129,.033,Weave);
        filament(p+Y*1.129,hub+Z*.211,.042,Weave);
        crescent(p+Y*1.14+Z*.174,.334,Light);
    }
}

inline void arcade(V c){
    const int count=20;
    for(int i=0;i<count;i++){
        V d=az(i*T/count),q=c+d*7.52;
        if(clearAt(q,.46)){
            block(q,.461);
            disc(q+Y*.224,Y,.647,.44,Indigo,9);
            rod(q+Y*.45,q+Y*6.189,.457,Brick,10,1,.347);
            for(float h:{.556f,1.198f,5.326f,5.863f,6.087f})disc(q+Y*h,Y,.498,.197,h==5.326f?Tile:Brass,10);
            for(int j=0;j<7;j++){
                V t=az(T*j/7);
                filament(q+t*.426+Y*1.24,q+t*.35+Y*5.23,.046,Lapis);
            }
            if(i%4==1){
                V bracket=q+Y*4.486;
                beam(bracket,bracket-d*1.406,.115,Brass);
                filament(bracket-d*1.307,bracket-d*1.307-Y*1.186,.046,Brass);
                lantern(bracket-d*1.307-Y*1.236,1.287);
            }
        }
        if((i>=4&&i<=10)||i>=15||i==0){
            // Deep blue recesses screen the rough rock outside the hall.
            V mid=az((i+.5f)*T/count);
            V floor=c+mid*7.831;
            Scope niche(move(floor)*turn(Y,(i+.5f)*T/count+Pi));
            box({0,3.851,-.111},{2.573,8.05,.223},Indigo);
            for(float side:signs){
                beam({.962f*side,.316,.152},{.962f*side,5.431,.152},.144,Lapis);
                beam({.962f*side,5.431,.152},{0,6.72,.152},.153,Brass);
            }
            for(int k=0;k<5;k++){
                V a=Y*(.87+1.042*k)+Z*.089;
                ribbon(a-X*.737,a+Y*.673,a+X*.737,a-Y*.673,k%2?Lapis:Cobalt);
                star(a+Z*.063,k%2?.313:.178,k%2?Wick:Glow);
            }
            beam({-1.3,.44,.144},{1.3,.44,.144},.124,Brass);
        }
        // Scalloped upper gallery, intentionally open where the stairs meet it.
        Scope roof({},13);
        V next=c+az((i+1)*T/count)*7.52;
        V a=q+Y*6.16,b=next+Y*6.16;
        cord(a-Y*.314,a+Y*2.13,b+Y*2.13,b-Y*.314,.162,Lapis,11,6);
        cord(a,a+Y*2.274,b+Y*2.274,b,.059,Light,11,6);
        beam(a+Y*1.74,b+Y*1.74,.46,Clay);
        beam(a+Y*1.51,b+Y*1.51,.25,Brass);
        V tip=c+Y*13.844+d*2.11;
        V last=c+Y*13.844+az((i+1)*T/count)*2.11;
        auto panelPoint=[](V a,V b,float u){
            float t=u*Pi*.5f;
            return V{mixLinear(a.x,b.x,1-cosf(t)),mixLinear(a.y,b.y,sinf(t)),mixLinear(a.z,b.z,1-cosf(t))};
        };
        for(int k=0;k<7;k++){
            float t=k/7.f,v=(k+1)/7.f;
            V p0=panelPoint(a+Y*1.87,tip,t),p1=panelPoint(a+Y*1.87,tip,v);
            V p2=panelPoint(b+Y*1.87,last,v),p3=panelPoint(b+Y*1.87,last,t);
            if(k!=4||i%2==0)ribbon(p0,p1,p2,p3,i%2?Lapis:Indigo);
            beam(p0,p1,.118,Brass);
            if(k==3||k==5)filament(p0,p3,.062,k==3?Tile:Light);
            if(k==4&&i%2){
                V point=(p0+p1+p2+p3)*.25;
                filament(point,p0,.033,Brass);filament(point,p3,.033,Brass);
                filament(point,p1,.033,Brass);filament(point,p2,.033,Brass);
                ball(point,.19,Glow,9);
            }
        }
        beam(tip,last,.199,Brass);
        filament(tip-Y*.186,last-Y*.186,.052,Glow);
    }
}
inline void hall(){
    const V c=center(23);
    arcade(c);
    disc(c+Y*.025,Y,7.469,.042,Oasis,48);
    disc(c+Y*.052,Y,2.724,.066,Indigo,32);
    torus(c+Y*.081,Y,2.665,.053,Brass,36,5);
    for(int i=0;i<36;i++){
        V d=az(T*i/36),q=c+d*2.329+Y*.097;
        V right=cross(d,Y);
        ribbon(q-right*.131,q+d*.292,q+right*.131,q-d*.291,i%2?Jade:Brass);
    }
    for(const auto& path:roads)if(path.from==23||path.to==23){
        V s=path.points[path.from==23?1:path.points.size()-2];
        V d=norm(horizontal(s-c)),side=cross(d,Y);
        for(int j=0;j<8;j++){
            V p=c+d*(2.742+j*.647)+Y*.058;
            box(p,{3.02,.08,.583},j%3?Lapis:Tile,.872,side,Y,d);
            for(float sign:signs)box(p+side*sign*1.534,{.128,.123,.591},Brass,1,side,Y,d);
        }
    }
    V d=az(2.289),p=c+d*4.85;
    block(p,1.52);
    Scope centerpiece(move(p)*turn(Y,2.289+Pi));
    for(int j=0;j<4;j++){
        disc(Y*(.194+j*.284),Y,1.431-j*.182,.284,j%2?Brass:Midnight,18);
    }
    torus(Y*1.03,Y,.986,.084,Glow,24,6);
    rod(Y*1.14,Y*2.22,.342,Indigo,12,.941,.086);
    V hub=Y*3.911;
    crescent(hub,1.826,Linen);
    for(int k=0;k<24;k++){
        V d=radial(k*T/24);
        V s=hub+d*2.721;
        star(s-Z*.241,k%3?.18:.34,k%3?Glow:Light);
        filament(hub+d*2.416-Z*.253,s-Z*.253,.027,Brass);
    }
    torus(hub-Z*.253,Z,2.42,.076,Brass,42,6);
    torus(hub-Z*.201,Z,2.169,.043,Glow,48,6);
    V center=hub+X*.486;
    Scope dial({},spin(center,-.16,Z));
    star(center,.731,Light);
    disc(center,Z,.19,.092,Glow,12);
    for(int i=0;i<7;i++){
        V a=radial(i*T/7);
        filament(center+a*.673,center+a*.851,.019,Copper);
        ball(center+a*.881,.066,i%2?Glow:Light,6);
    }
}
inline void build(){
    seed=190001;
    well();hall();
    illuminate(center(23)+az(2.289)*3.17+Y*3.72,-11.6);
    illuminate(center(23)+Y*2.722,-4.63);
}
}

#pragma once
#include "tilework.hpp"
#include "vaultcraft.hpp"

namespace vaults::palace {
constexpr V axisPoint{0,15.85,-3};
inline size_t glassAt=0,glassCount=0;
inline float bottle(float h){
    float w=ease(.043f,3.49f,h);
    float neck=.108f+3.461f*powf(w,1.126f);
    return neck-.829f*ease(3.49f,5.24f,h);
}
inline void hourglass(){
    V c=axisPoint;
    // The two bells are one surface of revolution. Save its submesh so the
    // WebGPU player can draw the two interfaces after all opaque surfaces.
    {
        Scope shell({},30);
        glassAt=inds.size();
        patch(72,86,[&](float u,float v){
            float y=10.24f*(v-.5f);
            return c+Y*y+az(T*u)*bottle(fabsf(y));
        },Hourglass,1,1,true);
        patch(72,86,[&](float u,float v){
            float y=10.24f*(v-.5f);
            return c+Y*y+az(T*u)*(bottle(fabsf(y))-.046f);
        },Hourglass,.357,-1,true);
        glassCount=inds.size()-glassAt;
    }
    // Shape the charge to the inside wall. A concave surface drains at the
    // neck while grains form a shallow cone in the lower bulb.
    for(float s:signs){
        float h=s>0?2.89f:3.82f;
        patch(56,19,[&](float u,float v){
            V d=az(T*u);
            float depth=s>0?(.018f+(h-.018f)*v):h+(5.074f-h)*v;
            return c+Y*(s*depth)+d*(bottle(depth)-.068f);
        },QuickSand,1,1,true);
        patch(56,11,[&](float u,float v){
            V d=az(T*u);float r=.003f+v*.997f;
            float rise=s>0?-.379f*sq(1-r):1.507f*powf(1-r,1.15f);
            float granularity=.057f*sinf(4.93f*d.x+6.31f*r)*r*(1-r);
            return c+Y*(s*h+rise+granularity)+d*(r*(bottle(h)-.068f));
        },QuickSand,1,-1,true);
        // Turned bronze caps, beaded lip and a ring with sixty divisions.
        V crown=c+Y*(s*5.113);
        disc(crown,Y,3.021,.332,Lazuli,48);
        rim(crown-Y*.073*s,Y,2.904,.282,.257,Filigree,52);
        for(int j=0;j<3;j++){
            float radius=3.33+.446*j;
            disc(crown+Y*(s*(.177+.192*j)),Y,radius,.238,j==1?Patina:Lazuli,48);
            torus(crown+Y*(s*(.269+.192*j)),Y,radius,.067,Brass,48,6);
        }
        for(int j=0;j<60;j++){
            V d=az((j+.5)*T/60);
            V k=crown+Y*(s*.698);
            float inset=j%5?.19f:.355f;
            beam(k+d*(4.17-inset),k+d*4.19,j%5?.036:.098,j%5?Patina:Filigree,Y,.081);
            if(j%5==0)ball(k+d*3.699,.103,Candle,7);
        }
        illuminate(crown-Y*s*.874,6.826);
    }
    // Four engraved ribs keep the view through the center clear, even
    // when the camera stands on the western and eastern stair landings.
    for(int j=0;j<4;j++){
        V d=az((j+.5f)*T/4),a=c+d*4.51;
        V t=cross(Y,d);
        rod(a-Y*5.88,a+Y*5.88,.153,Patina,10);
        for(float s:signs){
            rod(a+Y*4.66*s,a+Y*5.842*s,.141,Filigree,10,1,.357);
            disc(a+Y*4.62*s,Y,.221,.117,Brass,10);
            ball(a+Y*4.31*s,.199,Candle,8);
            V q=a+Y*(s*5.55);
            beam(q,q-d*.883,.293,Patina,Y);
            cord(a+Y*4.118*s,a+Y*4.984*s+d*.52,q+d*.723,q-d*.08,.044,Brass,13,6);
            cord(a+Y*4.035*s,a+Y*4.452*s+t*.462,q+t*.775,q-t*.047,.041,Brass,13,6);
        }
        ball(a,.281,Filigree,12);
        torus(a,d,.62,.057,Patina,19,5);
        star(a+d*.083,t,Y,.54,Brass,6);
        V p=center(7)+d*4.51;
        pier(p,2.933,.393);
        block(p,.547);
    }
    for(int j=0;j<2;j++){
        Scope planet({},spin(c, j?.466f:-.28f,Y,Clockwork));
        V d=az(j*Pi+.432f),perp=cross(Y,d);
        V a=c+d*3.19;
        torus(a,d,.817,.036,Patina,30,5);
        torus(a,norm(Y+perp*.39),.804,.052,Brass,30,5);
        torus(a,norm(perp-d*.58),.691,.037,Filigree,27,5);
        ball(a,.328,Candle,12);
        for(float s:signs)rod(a-Y*.92*s,a-Y*.786*s,.049,Brass,7);
    }
    {
        Scope rimTurn({},spin(c,.217f,Y,Clockwork));
        torus(c,Y,3.19,.029,Filigree,48,4);
        for(int j=0;j<36;j++){
            V d=az(T*j/36);
            ball(c+d*3.19,j%3?.043:.102,j%3?Patina:Light,6);
        }
    }
    illuminate(c,7.72);
}


inline void hemisphere(){
    Scope room({},126);
    // The drum wall is recessed behind the open arcade. Light comes through a
    // separate perforated dome so the book vault and cistern have different skies.
    patch(96,4,[](float u,float v){
        return az(T*u)*55.42+Y*(32.77*v-.594);
    },Midnight,.273,-1,true);
    for(int k=0;k<3;k++){
        float level=.033f+k*cornice;
        float radius=50.72f-.915f*k;
        const int n=30;
        for(int i=0;i<n;i++){
            float theta=i*T/n;
            V d=az(theta),x=cross(d,Y);
            V base=d*radius+Y*level;
            float fit=radius*tanf(Pi/n)/halfBay;
            scatter(CourtBay,base,theta+Pi,fit,1,rnd(.814,1.097));
            if((i+2*k)%4==1){
                V q=d*(radius+3.213)+Y*(level+4.99);
                panel(q,x*4.75,Y*7.391,k==2?Skylight:Tile,.91);
                for(int j=-2;j<=2;j++)rod(q+x*j*1.144-Y*3.73-d*.147,q+x*j*1.144+Y*3.76-d*.147,.079,Patina,7);
                for(int j=-3;j<=3;j++)beam(q-Y*j*1.169-x*2.376-d*.271,q-Y*j*1.169+x*2.376-d*.271,.123,Lazuli,Z);
            }
            if((i+k)%3==1){
                V q=base-d*1.38+Y*7.05;
                filament(q,q+Y*2.32,.032,Brass);
                lantern(q,2.437);
                Scope flame({},0);
                illuminate(q-d*.41,18.54);
            }
        }
        rim(Y*(level+cornice),Y,radius+2.367,6.09,.248,Clay,90);
        torus(Y*(level+cornice-.059),Y,radius-.698,.136,Patina,90,5);
    }
    // Azure tiles laid between tapered gold ribs; the ring at the summit
    // contains an eight-lobed pierced sun window.
    auto vault=[](float u,float v){
        V d=az(T*u);
        float r=50.f-40.21f*v;
        return d*r+Y*(31.41f+14.39f*sinf(1.532*v));
    };
    patch(120,22,vault,Lazuli,.91,-1,true);
    for(int j=0;j<30;j++){
        float u=j/30.f;
        strand(19,6,[&](float v){return vault(u,v)-Y*.18;},
                [](float v){return .37-.26*v;},j%3?Patina:Chalk,1);
        V p=vault(u,.316)-Y*1.984;
        V d=az(u*T);
        filament(p,p+Y*2.23,.086,Patina);
        orb(p,{.547,.753,.547},Candle,9);
        for(float s:signs){
            rod(p+Y*(s*.462),p+Y*(s*.872),.469,Patina,8,1,.118);
            disc(p+Y*(.468*s),Y,.484,.106,Filigree,8);
        }
        for(int i=0;i<6;i++){
            V q=p+az(T*i/6)*.454;
            filament(q-Y*.535,q+Y*.538,.042,Patina);
        }
        // A pair of pointed gilded leaves climbs every meridian.
        for(int k=0;k<2;k++){
            float f=.237+k*.369;
            auto seam=[&](float t,float sign){
                V pos=vault(u+sinf(Pi*t)*.0126f*sign,f+t*(k?.284f:.32f));
                return pos-Y*.163-d*.194;
            };
            for(float s:signs)for(int i=0;i<8;i++){
                filament(seam(i/8.f,s),seam((i+1)/8.f,s),.076,Patina);
            }
            V a=vault(u+1.f/60,f+.149)-Y*.177-d*.103;
            V right=cross(Y,d),up=norm(vault(u+.016,f+.166)-vault(u+.016,f+.138));
            star(a,right,up,k?1.03f:1.575f,Filigree);
            ball(a,.147,Candle,7);
        }
        if(j%3==0)pennant(vault(u,.109)-d*1.67-Y*.37,cross(d,Y),1.929,10.38);
    }
    for(float t:{.188f,.567f,.829f})torus(Y*(vault(0,t).y-.086),Y,vault(0,t).z,.17,Filigree,90,5);
    V o=Y*45.72;
    rim(o,Y,9.997,.73,.964,Filigree,60);
    disc(o+Y*1.785,Y,11.84,.17,Skylight,61);
    for(int j=0;j<16;j++){
        V a=az(T*j/16),b=az(T*(j+.5)/16),d=az(T*(j+1)/16);
        beam(o+a*8.99,o+b*3.91,.284,Patina);
        beam(o+b*3.91,o+d*8.99,.284,Patina);
        beam(o+a*.881,o+a*9.791,.163,Lazuli);
        beam(o+b*3.91,o+b*9.786,.096,Filigree);
        torus(o+b*7.61,Y,1.318,.119,Patina,14,5);
    }
    torus(o,Y,3.974,.227,Filigree,49,7);
    // A brass spring dial high above the rear channel. Indigo back catches
    // the moving silhouettes of the arms and the hanging spheres.
    V dial{0,17.824,-45.58};
    disc(dial,Z,14.422,1.65,Lazuli,60,.63);
    V center=dial+Z*.936;
    for(float r:{14.24f,13.716f,10.634f,9.9f,6.333f,3.391f}){
        rim(center,Z,r,.151,.271,Patina,53);
        torus(center+Z*.168,Z,r,.053,Filigree,57,4);
    }
    for(int j=0;j<72;j++){
        V d=radial(T*j/72);
        filament(center+d*13.34,center+d*(j%3?12.89:12.52),j%6?.057:.129,Filigree);
        if(j%6==0){
            star(center+d*11.681,X,Y,.786,Brass);
            filament(center+d*3.23,center+d*10.55,.072,Patina);
        }
        if(j%6==3)ball(center+d*10.27,.179,Candle,7);
    }
    for(int j=0;j<3;j++){
        Scope hand({},spin(center,-.09f*(j+1),Z,Clockwork));
        V d=radial(.213+j*2.616);
        V side=cross(d,Z);
        V q=center+Z*(j+1)*.29;
        float l=11.23-1.867*j;
        beam(q-d*1.75,q+d*l,.226,Filigree,Z);
        ribbon(q+d*(l-1.56),q+d*(l-.667)+side*.481,q+d*(l+.481),q+d*(l-.667)-side*.481,Filigree);
        ball(q+d*(l*.722),.334,Light,9);
    }
    disc(center+Z*.771,Z,1.31,.672,Patina,21);
    star(center+Z*1.146,X,Y,2.37,Filigree,12);
}
inline void channel(V source,V outward,float w){
    V x=cross(Y,outward);
    float h=source.y;
    box(source-outward*1.116,{w+.549f,.593,3.76},Lazuli,1,x,Y,outward);
    beam(source-x*w*.549+Y*.339,source+x*w*.549+Y*.339,.163,Filigree);
    for(float sign:signs){
        V edge=source+x*w*.5*sign;
        rod(edge+Y*.267-outward*2.856,edge+Y*.276+outward*.875,.247,Chalk,8);
        disc(edge+Y*.267+outward*.883,outward,.252,.129,Brass,8);
    }
    auto cascade=[&](float a,float t){
        float edge=.66f+.36f*sinf(a*4.52f+1.63f);
        float x0=w*(a-.5f)*(1+.17f*t);
        float protrusion=.314f*(1-cosf(a*9.14f))+.078f*sinf(t*8.77f+a*12.47f);
        return source+x*x0+outward*(.833f+protrusion+sqrtf(t)*2.351f*edge)+Y*(.424-h*t);
    };
    patch(26,15,cascade,Falls,1);
    for(int j=0;j<13;j++){
        float u=j/12.f;
        strand(10,5,[&](float v){return cascade(u,v);},
               [j](float v){return .017f+.031f*(j%2)+v*.042f;},j%3?Falls:Foam,.921);
    }
    V foot=cascade(.5,1);
    for(int i=0;i<23;i++){
        V p=foot+x*rnd(-w*.695,w*.695)+outward*rnd(-.914,1.74);
        p.y=rnd(.07,.331);
        orb(p,{rnd(.224,.664),rnd(.092,.347),rnd(.221,.666)},Foam,7,.83);
    }
    Scope lamps({},0);
    for(int i=0;i<3;i++){
        V p=cascade(.5,i*.421+.09)+outward*.926;
        illuminate(p,-4.76);
    }
}


// Alternating voussoirs below the high crossings. The segmented arch
// follows the sloped deck; omit an arch if a lower passage needs its space.
inline void spandrels(){
    Scope trim({},13);
    for(auto& e:roads){
        if(e.kind!=Arcade||center(e.from).y<11||center(e.to).y<11)continue;
        V a=center(e.from),b=center(e.to);
        V right=cross(Y,norm(horizontal(b-a)));
        float length=distance2D(a,b);
        float r=sites[e.from].radius-.57,t=length-sites[e.to].radius+.57;
        auto mid=[&](float u){
            float x=mixLinear(r,t,u);
            V p=mixLinear(a,b,x/length);
            p.y=mixLinear(a.y,b.y,ramp(sites[e.from].radius+.12f,length-sites[e.to].radius-.12f,x));
            return p;
        };
        for(float sign:signs){
            V offset=right*(e.width-.169)*sign;
            auto under=[&](float u){
                float curve=powf(fabsf(2*u-1),2.33f);
                return mid(u)+offset-Y*(1.3f+3.32f*curve);
            };
            bool gap=true;
            for(int j=0;j<=15;j++){
                V p=under(j/15.f);
                if(!clearDrop(mid(j/15.f)+offset,p.y-.44f,.67,&e))gap=false;
            }
            if(!gap)continue;
            for(int j=0;j<20;j++){
                float u=j/20.f,v=(j+1)/20.f;
                V h=mid(u)+offset-Y*.52,k=mid(v)+offset-Y*.52;
                V p=under(u),q=under(v);
                ribbon(h,k,q,p,j%2?Brick:Clay);
                ribbon(p,q,q-right*sign*.33,p-right*sign*.33,Chalk);
                V face=right*sign*.029;
                ribbon(p+face,q+face,q+face+Y*.382,p+face+Y*.382,j%2?Chalk:Steps);
                filament(p,q,.096,Brass);
                filament(h,k,.144,Patina);
            }
            for(float u:{.039f,.961f}){
                V p=under(u);
                if(clearDrop(p,0,.642)){
                    pier(V{p.x,-.22f,p.z},p.y+.366,.431);
                }else{
                    rod(p-Y*.63,p+Y*.21,.067,Patina,7,1,.504);
                }
            }
        }
    }
}
inline void decorate(){
    // Paired gates viewable from both the canal and the elevated gallery.
    for(float s:signs){
        V d=X*s;
        for(float z:{-24.66f,-13.44f,-2.22f}){
            V at=d*43.614+Z*z;
            {
                Scope wall({},126);
                V p=at+Y*10.53;
                scatter(CourtBay,at,-s*Pi*.5,1.088,1);
                scatter(CourtBay,p,-s*Pi*.5,1.088,1);
                box(at+d*2.86+Y*10.52,{5.61,21.141,11.233},Midnight,.49);
                if(z< -7)channel(p-d*1.263,-d,3.26);
            }
            if(z> -8)pennant(at+Y*20.744-d*1.861,Z*s,1.77,8.87);
        }
        V post=d*43.614+Z*3.391;
        for(float y:{0.f,10.52f})pier(post+Y*y,4.92,.716);
        for(int id:{1,2,4,5,9,12,13,14,15,16}){
            V p=center(id);
            if(p.x*s<0)continue;
            float r=sites[id].radius;
            // Place a pennant on the outer edge, away from the main sightline.
            V q=p+norm(d+Z*((id==1||id==2||id==9||id==12)?.46f:id>=15?.89f:-.53f))*(r-.288);
            if(!clearAt(q,1.047))continue;
            rod(q,q+Y*4.84,.096,Patina,9);
            ball(q+Y*4.999,.188,Brass,9);
            block(q,.231);
            pennant(q+Y*4.72,Z*s,.707,2.739);
        }
        // Flank the approach with a close pair of carved pylons. Inward
        // banners are high enough to walk under in either direction.
        V c=center(0)+d*5.361+Z*1.714;
        pier(c,8.43,.489);
        block(c,.606);
        pennant(c+Y*8.379+d*1.09+Z*.16,X,1.344,4.823);
        lantern(c+Y*3.115-d*.828,1.496);
        V w=center(3)+d*3.91-Z*3.26;
        if(clearAt(w,.94)){
            pier(w,1.4,.233);
            lantern(w+Y*1.88,1.331);
        }
    }
    for(float s:signs){
        V d=az(Pi+s*.529);
        for(int i=0;i<2;i++){
            V side=cross(Y,d);
            Scope outer({},126);
            channel(d*47.38+side*(s*7*i)+Y*(i?10.47:20.973),-d,4.167);
        }
    }
    // Radial floor compass under the hourglass.
    for(int i=0;i<16;i++){
        V d=az(T*(i+.5)/16),x=cross(Y,d);
        V p=center(7)+Y*.052;
        ribbon(p+d*.331,p+d*1.91+x*.459,p+d*3.64,p+d*1.91-x*.459,i%2?Lazuli:Tile);
        filament(p+d*3.68,p+d*1.91+x*.491,.027,Brass);
        filament(p+d*3.68,p+d*1.91-x*.491,.027,Brass);
        if(i%2==0)star(p+d*5.24,d,x,.516,Patina);
    }
    for(int id:{3,13,14,17}){
        V p=center(id)+Y*.041;
        star(p,X,Z,sites[id].radius*.647,Patina,12);
        torus(p,Y,sites[id].radius*.687,.042,Lazuli,41,5);
    }
}
inline void build(){
    hemisphere();
    hourglass();
    spandrels();
    decorate();
}
} // namespace vaults::palace

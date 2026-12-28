#pragma once
#include "skyship.hpp"
#include "loft.hpp"
#include "dockprops.hpp"

namespace vaults::yard {
inline void crane(V foot,V outward,float h,float reach){
    V x=outward,n=cross(x,Y);
    auto timber=[&](V a,V b,float w,int m){beam(a,b,w,m,n);};
    V ring=foot+Y*h;
    V latch=ring+x*reach;
    for(float s:signs){
        V d=n*s*.426;
        timber(foot+d,ring+d,.362,Amber);
        timber(foot+d+Y*h*.61,ring+d+x*reach*.65,.311,Timber);
        timber(ring+d-x*2.3,latch+d,.376,Amber);
        for(int j=0;j<9;j++){
            V p=foot+d+Y*(h*(j+.061)*.101);
            timber(p,p+Y*(h*.101)+n*(-s*.853),.11,Bark);
        }
        for(int j=0;j<11;j++){
            V p=ring+d+x*(j*reach/11);
            timber(p,p+x*(reach*.081)+Y*(.574f*(j%2?-1:1)),.135,Leather);
        }
        timber(ring+d-x*2.066+Y*.483,latch+d+Y*.483,.161,Timber);
        V p=ring+d+Y*.891;
        filament(p,latch+d-Y*.09,.049,Weave);
        filament(foot+d-Y*.136,ring+d-x*2.17,.059,Weave);
    }
    for(int j=0;j<5;j++)
        box(foot+Y*h*(.134+j*.207),{.492,.211,1.41},Patina,1,x,Y,n);
    float yaw=atan2f(n.x,n.z);
    scatter(GrooveWheel,latch,yaw,1.21,1.21);
    scatter(GrooveWheel,ring,yaw,1.46,1.46);
    scatter(GrooveWheel,foot+Y*h*.68,yaw,.83,.83);
    V load=latch-Y*h*.42;
    for(float s:signs)
        filament(latch+x*s*.534,load+x*s*.231,.049,Weave);
    scatter(GrooveWheel,load,yaw,.736,.736);
    rod(load,load-Y*.563,.096,Brass,7);
    strand(12,6,[&](float u){
        float a=u*Pi*1.58;
        return load-Y*.836+(x*cosf(a)+Y*sinf(a))*.306;
    },[](float u){return u<.11?.027f:.072f;},Copper);
    lantern(ring+Y*1.184,1.43);
}
inline void structure(){
    Scope outside({},126);
    for(float z:{-38.f,-23.4f,-8.8f,5.8f,20.4f,35.f,49.6f})scatter(HangarBend,Z*z,0,1,1);
    for(float s:signs){
        V side=X*s;
        // Empty bays with sash bars leave the real sky visible through
        // the roof. The keel hall opens onto the sunset at the west end.
        for(int k=0;k<23;k++){
            float a=k/23.f,b=(k+1)/23.f;
            V from=rib(s,a,-.617),to=rib(s,b,-.617);
            V begin=from-Z*38.42,end=from+Z*50.14;
            if(k==14||k==8){
                for(int j=0;j<43;j++){
                    V at=Z*(j*2.06-38.31);
                    beam(from+at,to+at,.142,Amber,Z);
                }
                V middle=(from+to)*.5;
                beam(middle-Z*38.41,middle+Z*50.14,.193,Amber);
                beam(to-Z*38.41,to+Z*50.14,.347,Amber);
            }else{
                ribbon(begin,end,to+Z*50.14,to-Z*38.42,k%3?Mahogany:Bark,.72+.079*(k%4));
            }
            if(k%2==0)beam(begin,end,.283,Amber);
        }
        for(float y:{-8.8f,2.66f,16.84f,26.29f}){
            V p=side*(y>25?36.8:38.76)+Y*y;
            beam(p-Z*38.71,p+Z*50.13,1.187,Mahogany);
            beam(p-Z*38.71-Y*.47,p+Z*50.13-Y*.47,.311,Patina);
        }
        for(int i=0;i<6;i++){
            V p=side*39.636+Z*(-30.7+i*14.6);
            for(int j=0;j<12;j++){
                float y=j*2.434-12.61;
                if((j>6&&j<10)&&(i%3!=0))continue;
                box(p+Y*y,{.63,2.411,14.59},j%3?Bark:Mahogany,.78);
            }
            for(int k=-2;k<=2;k++){
                V rail=p+Z*(k*2.379)-side*.457;
                beam(rail+Y*3.47,rail+Y*11.781,.166,Timber);
            }
            // Two levels of sail lofts, with stores along the open front.
            for(int k=0;k<2;k++){
                V q=p-side*2.976+Y*(k*11.99+.761);
                box(q,{6.734,.882,14.63},Amber);
                beam(q-side*3.448+Z*7.397,q-side*3.448-Z*7.397,.311,Leather);
                for(int j=0;j<5;j++){
                    V n=q-side*3.183+Z*(j*3.37-6.71);
                    rod(n,n+Y*1.622,.093,Timber,7);
                    disc(n+Y*1.491,Y,.149,.083,Brass,8);
                    if(j%2==0){
                        lantern(n+Y*1.881,1.27);
                        Scope light({},0);
                        illuminate(n+Y*1.83,5.41);
                    }
                    if(j%3==1){
                        for(int k=0;k<4;k++)
                            scatter(OakBarrel,n+Y*.455+Z*(k*1.18-1.24)+side*1.237,k,1.184,rnd(1.11,1.46));
                    }
                }
                for(float y:{.98f,1.43f})
                    beam(q-side*3.16+Z*7.3+Y*y,q-side*3.16-Z*7.3+Y*y,.116,Timber);
                for(float z:signs){
                    V base=q+side*1.87+Z*z*6.1-Y*6.17;
                    beam(base,q-side*2.931+Z*z*6.1,.661,Amber,Z);
                }
            }
        }
        // An overhead gallery and a great open loading door toward the sea.
        V base=side*33.39-Z*36.23+Y*.96;
        crane(base,-side,21.078,11.873);
        for(int k=-1;k<=1;k++){
            V foot=side*(20.91+k*10.393)+Z*49.54;
            beam(foot-Y*12,foot+Y*32,1.179,Amber);
            beam(foot+Y*11-Z*1.46,foot+Y*18-Z*1.46,.632,Patina);
        }
        for(int k=0;k<7;k++){
            V p=side*(4.21+5*k)+Z*50.54;
            box(p+Y*7.33,{5.019,41.39,.879},k%2?Bark:Mahogany);
            for(float y:{3.46f,15.94f,25.6f}){
                V light=p+Y*y-Z*.616;
                box(light,{3.81,5.376,.277},Candle,.587);
                for(int j=-1;j<=1;j++)beam(light+Y*2.83+X*j-Z*.217,light-Y*2.83+X*j-Z*.217,.144,Timber);
                for(int j=-2;j<=2;j++)beam(light+X*1.97+Y*j-Z*.232,light-X*1.97+Y*j-Z*.232,.132,Leather);
            }
        }
    }
    // Close the rear gable, leaving one round rosette high on the wall.
    for(float side:signs)for(int k=0;k<22;k++){
        V arm=rib(side,k/22.f)+Z*51.26;
        V next=rib(side,(k+1)/22.f)+Z*51.26;
        ribbon(arm,next,{next.x,24.11f,51.26f},{arm.x,24.11f,51.26f},Bark,.518);
    }
    box({0,9.316,51.24},{5.31,42.885,.81},Mahogany);
    for(int i=-2;i<=2;i++){
        V p=Y*31.436+Z*49.861+X*(i*5.42);
        beam(p-Y*3.13,p+Y*10.74,.863,Amber);
        for(int j=0;j<4;j++){
            V q=p+Y*(j*2.69-1.14);
            box(q,{5.33,2.69,.541},j%2?Bark:Amber,.72);
        }
    }
    V dial{0,32.01f,48.722f};
    disc(dial,Z,6.12,.823,Patina,39);
    disc(dial-Z*.46,Z,5.771,.118,Indigo,39);
    for(int i=0;i<16;i++){
        V o=dial-Z*.563,d=radial(i*T/16);
        V side=cross(Z,d);
        ribbon(o+d*.35,o+d*2+side*.422,o+d*(i%2?3.47:5.03),o+d*2-side*.422,i%2?Patina:Wheat);
        ball(o+d*5.384,.149,Candle,7);
    }
    torus(dial-Z*.659,Z,3.792,.096,Brass,38,6);
    // Timbers tie the lowest galleries together well below the footpaths.
    for(int j=0;j<6;j++){
        V p=Z*(j*14.6-32.78);
        beam(p-X*38-Y*9.864,p+X*38-Y*9.864,.97,Amber);
    }
    for(float x:{-24.f,-10.f,9.f,24.f}){
        V p=X*x-Y*9.292;
        beam(p+Z*47,p-Z*38,.742,Timber);
    }
}


inline void tackle(){
    // Each pair of suspending cables is anchored at 39.36m. The lower
    // sheaves follow the keel while the high timber and its wheels stay put.
    Frame world=move(vessel)*turn(Y,bearing);
    for(float t:{-.529f,.557f}){
        V axis=world(X*(t*halfLength));
        V support{axis.x,39.36f,axis.z};
        V arm=X*27.119;
        {
            Scope gantry({},126);
            beam(support-arm,support+arm,1.006,Mahogany);
            beam(support-arm+Y*.63,support+arm+Y*.63,.472,Amber);
            for(float side:signs){
                V top=support+X*side*19.04;
                beam(top,top+X*side*16.1-Y*15.28,.629,Amber,Z);
                beam(top-X*side*3.96,top+X*side*12.29-Y*9.91,.341,Leather);
            }
        }
        for(float s:signs){
            V hinge=world(hull(t,1,s)+Z*(s*.466)+Y*1.247);
            V top={hinge.x,39.36f,hinge.z};
            {
                Scope tackle({},126);
                beam(support,top,.39,Amber);
                scatter(GrooveWheel,top,bearing,1.82,1.82);
            }
            {
                Scope tackle({},31);
                for(float k:signs){
                    V u=X*k*.438;
                    filament(top+u*1.86,hinge+u,.067,Weave);
                }
                for(int i=0;i<4;i++)disc(hinge+Y*(.676+i*.224),Y,.11,.151,Patina,7);
            }
            {
                Scope ship({},28);
                disc(hinge,Z,.492,.389,Leather,12);
                for(float k:signs)torus(hinge+Z*(k*.221),Z,.402,.052,Brass,14,5);
                V rail=world(hull(t,1,s)+Z*(s*.466));
                rod(rail,hinge,.161,Amber,8);
                strand(14,7,[&](float h){
                    return world(hull(t,h,s)+Z*(s*(.17+.296*h))-Y*(.29*(1-h)));
                },[](float){return .108f;},Weave);
            }
        }
        // The carriage remains behind when the last catch is released.
        for(float s:signs){
            V top=world(hull(t,.413,s)+Z*(s*.589)-Y*.37);
            V root=world(hull(t,0,0)-Y*.758);
            beam(root,top,.458,Amber);
            disc(top,Y,.311,.13,Brass,8);
            beam(root,root+Z*s*4.61,.422,Mahogany);
            V q=root+Z*s*4.61;
            if(clearDrop(q,-9,.43)){
                Scope brace({},13);
                beam(q,V{q.x,-9.28f,q.z},.46,Timber);
                beam(q,q-Y*2.79-Z*s,.27,Amber);
            }else{
                Scope brace({},13);
                beam(q,q-Y*.631,.331,Patina);
            }
        }
    }
}

inline void beyond(){
    Scope remote({},126);
    for(V p:{V{-28,12,-93},V{17,2,-82},V{-8,23,-133},V{37,29,-149},V{-53,3,-116},V{49,6,-114}}){
        float r=rnd(3.38,7.616),h=rnd(9.376,18.423);
        crag(p-Y*h,r*.127,h,Reef,7.64,15,.38,.68);
        crag(p-Y*1.9,r*.886,1.93,Reef,1.091,15,.22,.94);
        disc(p,Y,r,.463,Grass,17,.81);
        for(int k=0;k<9;k++){
            V q=p+az(k*T/9)*r*.714;
            float length=rnd(4,16);
            crag(q-Y*length,.259,length,Reef,6.231f,7,.26,.76);
            scatter(CoralBush,q,k,1.39,1.16);
        }
        if(p.y>7)skyport::mill(p,r*.092);
        else{
            for(int i=0;i<3;i++){
                V q=p+az(i*T/3)*(r*.52);
                rod(q,q+Y*2.146,1.079,Linen,7);
                rod(q+Y*2.131,q+Y*4.154,1.44,Copper,8,1,.041);
                lantern(q+Y+Z*1.09,.794);
            }
        }
    }
}
inline void build(){
    craft();
    structure();
    tackle();
    workbenches();
    beyond();
}
} // namespace vaults::yard

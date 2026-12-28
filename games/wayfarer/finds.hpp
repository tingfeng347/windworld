#pragma once
#include "world.hpp"

// Small automata on the three landings of each chamber. Their local +Z
// faces the approach from the middle of the landing. Every pivot is baked
// into world space and animated by that landing's own discovery timer.
namespace vaults::finds {
enum Motion { Swing=32, Wheel=64, Tip=96, LevelPan=128 };
inline int hinge(int id,V point,V axis,float amount,Motion kind=Swing){
    return spin(point,amount,axis,kind+id);
}
inline void plinth(int stone,int metal,int inlay,int n,int stage){
    disc(Y*.062,Y,.638,.122,stone,n,.75);
    rim(Y*.139,Y,.563,.124,.077,metal,n);
    rod(Y*.108,Y*.357,.536,stone,n,1,.346);
    disc(Y*.356,Y,.389,.051,metal,n);
    rod(Y*.326,Y*.733,.333,stone,n,1,.262);
    for(int k=0;k<n;k++){
        V d=az((k+.5f)*T/n);
        rod(d*.339+Y*.311,d*.269+Y*.71,.024,metal,5);
    }
    rod(Y*.646,Y*.811,.264,metal,n,1,.521);
    disc(Y*.847,Y,.594,.091,stone,n);
    rim(Y*.871,Y,.584,.053,.062,metal,n);
    rim(Y*.898,Y,.429,.019,.011,inlay,24);
    // One, two, or three enamel pips identify the individual instrument.
    for(int k=-stage;k<=stage;k+=2){
        V d=az(k*.274f);
        ball(d*.341+Y*.497,.062,metal,8);
        ball(d*.382+Y*.497,.043,inlay,7);
    }
    disc(Y*.097,Y,.651,.022,Beacon,n);
}
inline void spear(V a,V b,float r,int mat){
    V d=b-a;
    rod(a,a+d*.386,r*.19,mat,5,1,r);
    rod(a+d*.386,b,r,mat,5,1.12,.0067);
}
inline void bow(V c,V x,V up,float r,float thick,int mat,int n=17){
    V a=c+x*r;
    for(int i=1;i<=n;i++){
        float u=Pi*i/n;
        V b=c+(x*cosf(u)+up*sinf(u))*r;
        rod(a,b,thick,mat,6);
        a=b;
    }
}
inline void frost(int id,int stage){
    plinth(Vein,Patina,Rime,8,stage);
    if(!stage){
        // Frozen well. Unequal pipes sit on a spun copper wind chest.
        disc(Y*.953,Y,.495,.124,Glacial,12);
        Scope spinChest({},hinge(id,Y,Y,-.68,Wheel));
        for(int k=-3;k<=3;k++){
            V a=Y*1.02+X*(.145*k)+Z*(.143*cosf(k*1.884));
            V b=a+Y*(.65+.209*(3-abs(k))+.086*sinf(7.f*k));
            rod(a,b,.082,k%2?Glacial:Rime,6);
            spear(b,b+Y*.217,.102,Crystal);
            for(float y:{0.f,.107f})disc(b-Y*(.151+y),Y,.092,.031,Patina,8);
            disc(b-Z*.047-Y*.165,Z,.037,.017,Vein,6);
        }
        return;
    }
    if(stage==1){
        // A little bowed harp mirrors the long icicles on the wall.
        V q=Y*1.012-X*.43;
        rod(q,q+X*.973,.105,Patina,9);
        cord(q,q-X*.268,q-X*.396+Y*1.47,q+Y*1.495,.107,Glacial,19,8,1,.067);
        cord(q+Y*1.486,q+X*.367+Y*1.57,q+X*.821+Y*.783,q+X*1.03+Y*.907,.078,Patina,20);
        rod(q+X*1.03+Y*.907,q+X*.931,.082,Patina,7,1,.106);
        for(int k=0;k<7;k++){
            V p=q+X*(.016+k*.137f);
            V b=p+Y*(1.499-.611*smooth(k/6.f));
            ball(b,.074,Brass,7);
            Scope wire({},hinge(id,b,Z,(k%2?-.057:.041)));
            rod(p,b,k==2?.024:.016,k==2?Beacon:Rime,5);
            spear(b-Y*.139,b-Y*(.26f+(k%3)*.059),.053,Glacial);
        }
        return;
    }
    // The bridge chime. Each pendant swings from its own eyelet.
    for(float s:signs){
        V p=Y*.924+X*(.491*s);
        rod(p,p+Y*1.29,.044,Patina,7);
        spear(p,p+Y*.57,.128,Glacial);
    }
    rod(Y*2.219-X*.684,Y*2.219+X*.684,.086,Brass,8);
    bow(Y*2.188,X,Y,.309,.037,Patina);
    for(int i=-2;i<=2;i++){
        V top=Y*2.15+X*(i*.19);
        Scope swing({},hinge(id,top,X,i%2?-.47:.31));
        V p=top-Y*(.136+.141*abs(i));
        torus(top,Z,.053,.014,Brass,12,4);
        rod(top,p,.014,White,5);
        rod(p,p-Y*.079,.033,Brass,7,1,.094);
        spear(p-Y*.067,p-Y*(.817-.147*abs(i)),.087,i%2?Rime:Glacial);
        disc(p-Y*.166,Y,.089,.034,Patina,7);
    }
}
inline void quill(V p,V up,V side,int mat){
    V end=p+up*.881;
    rod(p,end,.019,Filigree,6,1,.006);
    for(int k=0;k<12;k++)for(float s:signs){
        float along=.251f+k*.046f;
        float w=(.039f+.113f*sinf(Pi*k/12.f))*(s>0?1:.69);
        V a=p+up*along;
        V b=a+side*(s*w)+up*.143;
        ribbon(a,b,b+up*.047,a+up*.041,k%4?mat:Vellum);
    }
}
inline void paper(V p,float width,float height){
    // A sewn, curled sheet, printed on the physical surface on both sides.
    auto sheet=[&](float x,float y){
        return p+X*(width*(x-.5f))+Y*(height*(y-.5f))+Z*(.082f*sinf(T*x+.4f*y)+.075f*y*y);
    };
    patch(14,5,sheet,Vellum);
    for(int k=1;k<7;k++){
        float y=k*.097f+.071f;
        for(float s:signs)for(int j=1;j<(k==1?5:8);j++){
            V q=Z*(s*.009f);
            ribbon(q+sheet(j*.104,y),q+sheet((j+1)*.104,y),
                   q+sheet((j+1)*.104,y+.024),q+sheet(j*.104,y+.024),Mahogany,.77);
        }
    }
    disc(sheet(.5,.829),Z,width*.121,.042,Damask,10);
    rim(sheet(.5,.829)+Z*.024,Z,width*.089,.011,.022,Brass,11);
}
inline void shelf(int id,int stage){
    plinth(Mahogany,Filigree,Spore,12,stage);
    if(!stage){
        // Twin spool manuscript with a winding handle and a brass pen rest.
        for(float s:signs){
            V p=Y*.925+X*(s*.419);
            rod(p,p+Y*1.17,.117,Vellum,13);
            for(float y:{.016f,1.186f}){
                disc(p+Y*y,Y,.154,.065,Mahogany,10);
                disc(p+Y*(y+.041),Y,.083,.047,Filigree,8);
            }
            Scope winding({},hinge(id,p,Y,s*1.21,Wheel));
            rod(p+Y*1.27,p+Y*1.27+Z*.177,.037,Patina,6);
            ball(p+Y*1.27+Z*.177,.06,Spore,8);
        }
        paper(Y*1.571+Z*.069,.755,1.05);
        quill(Y*.917+Z*.312-X*.353,norm(V{.8,1,0}),norm(V{1,-.8,0}),Fern);
        return;
    }
    if(stage==1){
        // A book with the spine missing, held open on a lectern.
        for(int k=0;k<2;k++){
            Scope tilt(turn(Y,(k-.5)*.426));
            rounded(Y*(.959+k*.146),{.904,.146,.581},.029,k?TealSilk:Damask,1,1);
            box(Y*(.967+k*.146)+Z*.038,{.921,.094,.496},Vellum);
        }
        V c=Y*1.217-Z*.024;
        disc(c,Y,.329,.11,Patina,11);
        for(float s:signs){
            Scope covers(turn(X,-.32,c)*turn(Y,-s*.31,c));
            Scope open({},hinge(id,c,Y,-s*.336,Tip));
            V mid=c+Y*.572+s*X*.281;
            rounded(mid,{.58,1.035,.174},.036,s>0?Jade:Damask,1,1);
            for(float h:{-.417f,.417f})box(mid+Y*h-Z*.097,{.571,.047,.022},Filigree);
            paper(mid+Z*.183,.52,.903);
        }
        return;
    }
    // Reading lamp: overlapping translucent-looking sheets, a shade with
    // a rolled lip and a tiny moth perched beside the chimney.
    disc(Y*.993,Y,.393,.208,Mahogany,11);
    rod(Y*1.08,Y*1.81,.073,Filigree,8);
    for(int j=0;j<6;j++){
        V a=az(T*j/6),b=az(T*(j+1)/6);
        V p=Y*1.316,q=Y*2.121;
        ribbon(p+a*.492,p+b*.492,q+b*.263,q+a*.263,j%2?Vellum:Candle);
        rod(p+a*.492,q+a*.263,.022,Patina,6);
    }
    for(int i=0;i<2;i++){
        V p=Y*(i?2.121:1.316);
        torus(p,Y,i?.263:.492,.034,Filigree,6,6);
    }
    Scope moth({},hinge(id,O,Y,1.192,Wheel));
    V c=Y*1.836+Z*.406;
    for(float s:signs){
        V w=norm(X*s+Y*.653+Z*.663);
        orb(c+w*.125,{.176,.098,.037},TealSilk,9,1,w,cross(Z,w),Z);
        ball(c+w*.205+Z*.029,.041,Spore,7);
    }
    rod(c-Y*.137,c+Y*.113,.027,Amber,6);
}
inline void fish(V c,float f){
    Scope size(Frame{X*f,Y*f,Z*f,c});
    orb(O,{.397,.171,.134},Patina,13);
    for(float s:signs){
        triFace(-X*.293,-X*.618+Y*(.231*s),-X*.509,Filigree);
        triFace(-X*.214,Y*(.309*s)-X*.192,X*.187,Patina);
        ball(X*.223+Z*(.119*s)+Y*.037,.044,Midnight,7);
        ball(X*.238+Z*(.15*s)+Y*.043,.021,Spore,5);
        for(int i=-2;i<=1;i++){
            V p=Z*(.139*s)+X*(i*.079);
            cord(p+Y*.068,p-X*.065+Y*.043,p-X*.065-Y*.043,p-Y*.068,.012,Filigree,6,4);
        }
    }
}
inline void sand(int id,int stage){
    plinth(Lazuli,Filigree,Candle,12,stage);
    if(!stage){
        // A blue basin. Twin gilded carp circle a jet of sand.
        lathe(Y*.887,Y,{{.187,0},{.42,.108},{.653,.363},{.649,.424},{.574,.403},{.296,.122}},Lazuli,24);
        disc(Y*1.23,Y,.571,.074,Tile,24);
        for(int k=0;k<3;k++)torus(Y*(1.276-.092*k),Y,.648-.076*k,.027,Filigree,24,5);
        rod(Y*1.25,Y*1.737,.097,Patina,8,1,.057);
        Scope turntable({},hinge(id,O,Y,1.88,Wheel));
        for(int j=0;j<2;j++){
            Scope pair(turn(Y,Pi*j));
            rod(Y*1.662,Y*1.593+Z*.387,.031,Filigree,6);
            Scope tilt(move(Y*1.629+Z*.389)*turn(Z,.46));
            fish(O,.831);
        }
        for(int i=0;i<11;i++){
            float f=i/11.f;
            ball(az(i*1.138)*(.091+.196*f)+Y*(1.813+.531*f),.062-.018*f,Candle,7);
        }
        return;
    }
    if(stage==1){
        // An overshot water wheel of tiny scoops. A counter at the axle
        // feeds drops into the turning ring from below.
        const V c=Y*1.664;
        for(float s:signs){
            V foot=Y*.899+X*(s*.363)-Z*.151;
            rod(foot,c-Z*.151,.074,Lazuli,8,1,.051);
            disc(foot,Y,.094,.127,Patina,7);
        }
        disc(c,Z,.111,.561,Filigree,9);
        Scope wheel({},hinge(id,c,Z,.992,Wheel));
        for(float s:signs)rim(c+Z*(s*.122),Z,.552,.072,.039,Filigree,36);
        for(int i=0;i<12;i++){
            V d=radial(i*T/12),t=cross(Z,d),p=c+d*.568;
            if(i%2)rod(c,p,.028,Patina,6);
            disc(p,t,.104,.086,Lazuli,8);
            disc(p-t*.053,t,.084,.036,Candle,8);
            spear(c+d*.14,c+d*.412,.051,Filigree);
        }
        ball(c+Z*.212,.129,Candle,10);
        return;
    }
    V root=Y*1.961;
    rod(Y*.904,root+Y*.163,.064,Patina,10);
    for(float y:{.954f,1.123f,1.336f,2.148f})disc(Y*y,Y,.109,.061,Filigree,10);
    spear(root+Y*.15,root+Y*.43,.097,QuickSand);
    disc(root,Z,.114,.19,Filigree,12);
    Scope balance({},hinge(id,root,Z,.511,Tip));
    Scope heavy(turn(Z,-.217,root));
    for(float s:signs){
        V q=root+X*(s*.542);
        rod(root,q,.061,Filigree,7,1,.037);
        torus(q,Z,.072,.029,Patina,10,5);
        // A rigid pan follows the moving beam end without inheriting its roll.
        // Encode the original lever direction and signed length in this pivot.
        Scope pan({},hinge(id,q,X,s*.542,LevelPan));
        Scope level(turn(Z,.217,q));
        V plate=q-Y*.532;
        for(int i=0;i<3;i++){
            V end=plate+az(T*i/3)*.228;
            rod(q,end,.012,Patina,5);
        }
        rod(plate-Y*.082,plate,.096,Lazuli,12,1,.243);
        torus(plate,Y,.236,.019,Filigree,12,5);
        if(s<0)orb(plate,{.18,.081,.18},QuickSand,9);
        else{
            V up=norm(X*.68+Y*.739);
            quill(plate-X*.171,up,cross(Z,up),White);
        }
    }
}
inline void anchor(V c,float size,int mat){
    Scope form(Frame{X*size,Y*size,Z*size,c});
    torus(Y*.512,Z,.116,.047,Filigree,14,6);
    rod(Y*.427,-Y*.494,.074,mat,7,1,.102);
    rod(Y*.24-X*.371,Y*.24+X*.371,.059,Filigree,7);
    ball(-Y*.451,.122,Filigree,7);
    for(float s:signs){
        V x=X*s;
        V q=x*.459-Y*.181;
        cord(-Y*.451,-Y*.451+x*.219,x*.397-Y*.372,q,.071,mat,11,6);
        triFace(q+x*.103+Y*.214,q+x*.09-Y*.11,q-x*.177,Filigree);
        ball(x*.37+Y*.24,.083,mat,7);
    }
}
inline void ship(int id,int stage){
    plinth(Amber,Patina,CanvasSail,10,stage);
    if(!stage){
        // The little white enamel cup hangs from the windlass cradle.
        V axle=Y*1.577;
        for(float s:signs){
            V q=X*(s*.443);
            rod(Y*.911+q,axle+q,.068,Amber,8);
            disc(axle+q,X,.136,.16,Patina,8);
        }
        Scope drum({},hinge(id,axle,X,-1.91,Wheel));
        disc(axle,X,.209,1.221,Amber,12);
        for(int i=-3;i<=3;i++)torus(axle+X*(i*.087),X,.253,.047,Braiding,18,6);
        for(float s:signs){
            V q=axle+X*(.555*s);
            torus(q,X,.399,.054,Patina,20,6);
            for(int i=0;i<8;i++){
                V d=az(i*Pi*.25);d={0,d.x,d.z};
                rod(q,q+d*.513,.037,Brass,6);ball(q+d*.538,.049,Amber,6);
            }
        }
        V cup=axle+Z*.364-X*.136;
        torus(cup+X*.162,norm(Y+Z),.091,.026,White,13,5);
        rod(cup-Y*.112,cup+Y*.112,.116,White,12,1,.162);
        disc(cup+Y*.114,Y,.161,.028,Midnight,12);
    }else if(stage==1){
        // A suspended hook rises when the chain is released.
        for(float s:signs){
            rod(Y*.9+X*s*.487,Y*2.214+X*s*.48,.069,Amber,8);
            disc(Y*1.06+X*s*.486,Y,.096,.121,Braiding,8);
        }
        bow(Y*2.152,X,Y*.541,.49,.059,Patina);
        for(int k=0;k<3;k++){
            V q=Y*(2.347-k*.109);
            torus(q,k%2?X:Z,.081,.024,Braiding,10,5);
        }
        Scope hook({},hinge(id,Y*2.127,Z,.311));
        anchor(Y*1.589,.826,Patina);
        for(int k=0;k<3;k++)torus(Y*(1.541+k*.064),Y,.092,.033,Braiding,10,4);
    }else{
        // A shipwright's wind vane. The mast is also its working axle.
        rod(Y*.901,Y*1.302,.082,Patina,8);
        Scope vane({},hinge(id,O,Y,.891,Wheel));
        for(float s:signs){
            V p=X*(s*.065)+Y*1.271;
            egg(p-X*.56,p+X*.56,.219,.138,Amber,14);
            cord(p-X*.582+Y*.128,p-X*.37,p+X*.284,p+X*.61+Y*.128,.053,Braiding,15);
        }
        rod(Y*1.343,Y*2.377,.033,Amber,7,1,.021);
        for(float s:signs){
            patch(14,7,[&](float x,float y){
                float h=s>0?.909f:.703f;
                return Y*(1.411+h*(1-y))+X*(s*(.046+x*y*.526))+Z*(sinf(Pi*x)*.177*y);
            },s>0?CrimsonSail:CanvasSail);
            rod(Y*1.422,Y*1.422+X*(s*.581),.027,Brass,5);
        }
        triFace(Y*2.377,Y*2.246,Y*2.318-X*.348,Streamer);
    }
}
inline void instrument(V p,int id){
    int stage=0;
    for(int i=0;i<id;i++)stage+=!sites[i].action.empty();
    V front=norm(center(id)-p);
    Scope basis(Frame{cross(Y,front),Y,front,p},128+id);
    if(!region)frost(id,stage);
    if(region==1)shelf(id,stage);
    if(region==2)sand(id,stage);
    if(region==3)ship(id,stage);
    illuminate(Y*1.971,region==0?-3.291:2.731);
    // Every collectible is solid geometry, including the star cut-out in
    // the wind catch. These pieces travel from their stands to the core.
    Scope token(move(Y*2.96),152+stage);
    if(!region){
        for(int i=0;i<6;i++){
            V d=radial(i*T/6+Pi/2),t=cross(d,Z);
            spear(O,d*.436,.057,Crystal);
            for(float s:signs)rod(d*.158,d*.234+t*s*.121,.016,Rime,5);
        }
        ball(O,.084,Rime,7);
    }
    if(region==1)paper(O,.47,.612);
    if(region==2)fish(O,.767);
    if(region==3){
        rim(O,Z,.292,.072,.069,Filigree,24);
        for(int i=0;i<4;i++)spear(O,radial(Pi/2*i)*.399,.074,i?CanvasSail:CrimsonSail);
        ball(O,.093,Bloom,9);
    }
}
} // namespace vaults::finds

#pragma once
#include "world.hpp"
#include "bookbay.hpp"
#include "tilework.hpp"
#include "loft.hpp"
#include <stdexcept>

#include "rainwood.hpp"
#include "snowdrifts.hpp"

namespace flora {
// A single hanging fan of needles, with a shaded central stem and paired
// tapered tips. All points use the parent tree's bind frame. The independent
// phase keeps the fine and coarse versions on the same sequence of branches.
inline void needleFan(V root,V tip,V across,float value,float phase){
    V along=tip-root;
    float w=len(across);
    V normal=norm(cross(across,along));
    if(normal.y<0)normal=-normal;
    const V mid=mixLinear(root,tip,.473f)+Y*(w*.31f);
    V flank=norm(across);
    auto a=point(root,normal,Needle,value*.53f);
    point(mid-across*.431f,norm(normal-flank*.47),Needle,value*.92f);
    point(mid+across*.431f,norm(normal+flank*.47),Needle,value*.86f);
    point(tip+along*.082f,normal,Needle,value*1.09f);
    tri(a,a+1,a+2);tri(a+1,a+3,a+2);
    for(float sign:signs){
        V n=norm(normal+sign*flank*.291f);
        auto base=point(mixLinear(root,mid,.29f),n,Pine,value*.71f);
        for(int k=0;k<4;k++){
            float f=.249f*k+.154f;
            float jitter=sinf(k*11.13f+phase+sign*2.1f);
            V q=mixLinear(root,tip,f)+Y*(w*.291f*sinf(f*Pi));
            float span=(1.131f-.705f*f)*(.984f+.17f*jitter);
            V b=q+along*(.213f+.037f*jitter)+across*(span*sign)-Y*(w*(.516f+.36f*jitter));
            auto at=point(b,norm(n+flank*(sign*.42)),Pine,value*(1.21f+.19f*jitter));
            point(q+along*.194f+across*(.171f*sign),n,Pine,value*.862f);
            tri(base,at,at+1);base=at+1;
        }
    }
}
// A thin mound of snow follows the twig and tapers around the hanging end.
inline void rimedTwig(V root,V tip,V across,float value){
    const V mid=mixLinear(root,tip,.479f)+Y*.052;
    const V edge=mixLinear(root,tip,.89f)+Y*.021;
    auto a=point(root,Y,Frost,value*.71f);
    V n=norm(across);
    for(float sign:signs)point(mid+across*sign,norm(Y+sign*n*.72),Frost,value);
    for(float sign:signs)point(edge+across*sign*.425,norm(Y+sign*n*.63),Frost,value*1.083f);
    point(tip-Y*.018,Y,Frost,value);
    tri(a,a+1,a+2);quad(a+1,a+3,a+4,a+2);tri(a+3,a+5,a+4);
}
inline void pine(bool close,int variant,bool coarse=false){
    const int layers=close?10:7;
    const float height=8;
    if(!close)rod(O,Y*height,.182,Bark,7,.69,.039);
    for(int i=0;i<layers;i++){
        float f=float(i)/layers,y=.84f+f*6.96f;
        int branches=close?(i>7?6:10):7;
        for(int j=0;j<branches;j++){
            float a=T*(j+.331f*i)/branches+rnd(-.107,.107);
            V d=az(a),s=cross(Y,d);
            float w=(1.87f-1.57f*f)*rnd(.79,1.16)*(variant==1?.87f:1.f);
            V start=Y*(y+.94f+rnd(-.16,.17));
            V tip=Y*(y+rnd(-.32,.37))+d*w;
            V elbow=mixLinear(start,tip,.7)+Y*rnd(-.12,.16);
            if(!close){
                V edge=s*(w*.29f),snow=Y*.135;
                triFace(start+Y*.41,elbow-edge,tip-Y*.28,Needle,rnd(.55,.94));
                triFace(start+Y*.41,tip-Y*.28,elbow+edge,Pine,.71);
                triFace(start+Y*.52,elbow-edge+snow,tip+snow,Frost,rnd(.65,1.17));
                triFace(start+Y*.52,tip+snow,elbow+edge+snow,Snow,rnd(.47,1.03));
                continue;
            }
            float value=rnd(.62,1.13);
            blade(start,tip-Y*.377,s*w*.189,.011,Needle,value*.69);
            for(int k=0;k<5;k++){
                float u=k*.164f+.18f;
                V root=mixLinear(start,tip,u);
                float spread=(1-u*.69f)*w*.379f;
                for(float side:signs){
                    V out=d*(w*.21f)+s*(side*spread);
                    V end=root+out-Y*rnd(.21,.48);
                    V crosswise=norm(cross(Y,out));
                    float rad=.062f+w*.069f;
                    if(coarse)triFace(root-crosswise*rad,root+crosswise*rad,end,Needle,value);
                    else needleFan(root,end,crosswise*rad*.936f,value,a*7.3f+k*11.2f);
                    for(int h=0;h<3;h++){
                        V b=mixLinear(root,end,rnd(.32,.83));
                        V l=b+crosswise*rnd(-.13,.12)+out*.17-Y*rnd(.15,.33);
                        float fade=value*rnd(.56,1.42);
                        if(!coarse&&h==2)triFace(b-crosswise*.022,b+crosswise*.033,l,Needle,fade);
                    }
                    if(rnd()<.28+.28*f){
                        if(coarse)triFace(root+Y*.113-crosswise*rad,root+Y*.113+crosswise*rad,end+Y*.152,Frost,value*1.24f);
                        else rimedTwig(root+Y*.113,end+Y*.152,crosswise*rad*.693f,value*1.21f);
                    }
                }
            }
            // A soft, uneven pillow of wind-packed snow on top of each bough.
            if(rnd()<.112)continue;
            auto snow=[&](float u,float v){
                float cap=.371f+.613f*sinf(Pi*u)+.094f*sinf(9*u+a);
                float half=cap*w*(.181f+.042f*sinf(6*u+float(i)));
                float lateral=cosf(v*Pi);
                float rise=sinf(v*Pi)*(.127f+.067f*w)+.062f*sinf(u*4.2f)-.041f*u*u;
                V center=mixLinear(start,tip,u)+Y*(.082f+.05f*sinf(a+5*u));
                return center+s*(half*lateral)+Y*(rise*cap)+d*(.056f*cosf(v*6.5f+a));
            };
            patch(coarse?3:6,coarse?2:4,snow,rnd()<.24?Frost:Snow,rnd(.77,1.19));
            V edge=tip+Y*.123;
            for(float sign:signs){
                V end=edge+s*sign*w*.092;
                triFace(edge+Y*.058,end,edge+d*.046-Y*rnd(.05,.149),Frost,.96);
            }
        }
    }
    rod(Y*7.48,Y*8.43,.164,Needle,6,.75,.006);
    for(int i=0;i<8;i++)blade(Y*8.28,Y*7.56+az(T*i/8)*.29,az(T*i/8+Pi*.5)*.085,.014,Snow,.84);
}
inline void rush(bool dry){
    for(int i=0;i<27;i++){
        V d=az(i*2.4f),s=cross(Y,d);
        V a=d*rnd(.018,.246);
        V b=a+d*rnd(.054,.36)+Y*rnd(.175,.76);
        float width=rnd(.017,dry?.042:.054);
        int m=dry?(i%3?Weave:Ash):(i%3?Sedge:Sprig);
        float value=rnd(.68,1.18);
        if(i%4==0){
            V stem=(b-a)*.25;
            blade(a,b,s*width*.64,.053,m,value);
            blade(b-stem,b+stem*.56,s*width,.034,dry?Frost:Moss,value);
        }else triFace(a-s*width,a+s*width,b,m,value);
    }
}
inline void fern(bool coarse=false){
    for(int j=0;j<7;j++){
        float a=j*2.4f;
        V d=az(a),s=cross(Y,d);
        float scale=rnd(.81,1.22);
        auto at=[&](float t){
            return (d*t+Y*(sinf(t*2.41f)*.65f+t*.17f))*scale;
        };
        if(coarse){
            for(int i=0;i<4;i++){
                V a=at(i*.25f),b=at((i+1)*.25f);
                float w=i==0?.036f:.123f,r=i==3?.014f:.123f;
                ribbon(a-s*w,a+s*w,b+s*r,b-s*r,i%3?Sprig:Fern,.949);
            }
            for(int i=0;i<20;i++)rnd();
            continue;
        }
        for(int i=1;i<=11;i++){
            V begin=at((i-1)/11.f),p=at(i/11.f);
            auto edge=s*.011;
            ribbon(begin-edge,begin+edge,p+edge,p-edge,Sprig,.91);
            if(i<2)continue;
            float spread=.231f*sinf(Pi*(i-.85f)/11.25f);
            for(float sign:signs)blade(p,p+s*sign*spread+d*(.094f+spread*.218f)-Y*.057,s*.034+d*.064,.031,
                i%3?Sprig:Fern,rnd(.74,1.34));
        }
        blade(at(.89),at(1.13),s*.065,.044,Moss,.94);
    }
}
inline void flowers(int color,bool coarse=false){
    for(int i=0;i<5;i++){
        V d=az(i*2.4f),a=d*rnd(.034,.21);
        float h=rnd(.38,.94);
        V top=a+Y*h+d*rnd(.14,.29);
        if(coarse)triFace(a-X*.022,a+X*.022,top,Sprig,.88);
        else rod(a,top,.014,Sprig,3,.92,.007,false);
        for(int j=0;j<3;j++){
            V p=mixLinear(a,top,j*.21f+.11f);
            V dir=az(2.1f*j+i);
            if(!coarse)blade(p,p+dir*.29+Y*.17,cross(Y,dir)*.072,.056,Sedge);
            else triFace(p,p+dir*.28+Y*.16,p+cross(Y,dir)*.107,Sedge);
        }
        for(int k=0;k<6;k++){
            V q=az(T*k/6);
            V tip=top+q*rnd(.091,.168)+Y*rnd(-.028,.081);
            float tone=rnd(.8,1.22);
            const auto side=cross(Y,q)*.055;
            if(coarse)triFace(top-Y*.019,tip-side,tip+side,color,tone);
            else blade(top-Y*.018,tip,cross(Y,q)*.048,.012,color,tone);
        }
        if(coarse)triFace(top-Z*.056-X*.043,top+X*.064,top+Y*.051+Z*.041,Stamen);
        else ball(top+Y*.021,.045,Stamen,5);
    }
}
inline void crown(bool coarse=false){
    // The crown has a shadowed heart, an uneven silhouette, and leaf fans on
    // the sunward side. Use a single shared mesh for hundreds of branches.
    for(int i=0;i<6;i++){
        V center=az(2.4f*i)*rnd(.19,.79)+Y*rnd(-.157,.274);
        float w=rnd(.44,.77);
        float value=rnd(.56,1.06);
        if(coarse){
            // Preserve the generator sequence and all six clump positions.
            // At this scale the radial fans reduce to the foliage volume.
            patch(5,3,[&](float u,float v){
                float a=(v-.5f)*3.137f;
                return center+(az(T*u)*cosf(a)*1.14+Y*sinf(a)*.64)*w;
            },i%2?Grove:ShadeLeaf,value,1,true);
        }else orb(center,{w,.59f*w,w*.91f},i%2?Grove:ShadeLeaf,7,value);
        for(int j=0;j<12;j++){
            V d=az(j*2.41f+i*.714f);
            V edge=center+d*w*rnd(.58,1)+Y*w*rnd(-.31,.38);
            V t=cross(Y,d)*rnd(.09,.19);
            V end=edge+d*rnd(.19,.47)-Y*rnd(.01,.27);
            int color=j%3?ShadeLeaf:j%2?Sprig:Fern;
            float front=rnd(.74,1.16),side=rnd(.71,1.42);
            if(!coarse){
                blade(edge-d*.147,end,t,.074,color,front);
                blade(edge-d*.117,end+t*.74+Y*.104,t*.74,.068,color,side);
            }
        }
    }
}
inline void vine(){
    for(int k=0;k<3;k++){
        float length=rnd(1.62,4.9);
        V off=az(2.4f*k)*rnd(.25,1.04);
        auto at=[&](float v){return off-Y*(length*v)+az(v*7+k)*(.12+.04f*k);};
        strand(12,4,at,[](float u){return .037-.022*u;},Grove,.9);
        for(int j=0;j<12;j++){
            V p=at(.079*j);
            V d=az(j*2.41f+k);
            V end=p+d*rnd(.129,.271)-Y*rnd(.23,.47);
            blade(p,end,cross(Y,d)*rnd(.079,.171),.032,j%3?Sprig:Moss,rnd(.74,1.18));
        }
    }
}
inline void palmFrond(){
    auto at=[](float u){return Z*(4.22f*u)+Y*(sinf(Pi*u)*1.71f-.92f*u);};
    strand(15,5,at,[](float t){return .113f-.098f*t;},Sedge,.79);
    for(int i=0;i<19;i++){
        float u=i/19.f;
        V p=at(u);
        float spread=(.19f+.817f*sinf(Pi*u))*rnd(.77,1.18);
        for(float side:signs){
            V end=p+X*side*spread+Z*rnd(.36,.69)-Y*rnd(.33,.91);
            blade(p,end,Z*.14+Y*.046,.13,i%3?Sprig:Fern,rnd(.54,1.16));
        }
    }
}
inline void vase(){
    lathe(O,Y,{{.224,0},{.264,.056},{.245,.113},{.316,.216},{.382,.596},
       {.37,.764},{.265,.894},{.184,.922},{.172,1.103},{.227,1.139},
       {.225,1.18},{.163,1.183},{.13,1.07},{.12,.916}},Lapis,18);
    for(float h:{.265f,.385f,.79f,1.137f})torus(Y*h,Y,h>1?.221:h>.7?.36:h>.3?.355:.33,.021,Brass,18,5);
    disc(Y*.918,Y,.12,.03,Shadow,14);
    for(int i=0;i<16;i++){
        V d=az(i*T/16),t=cross(Y,d),p=Y*.561+d*.389;
        ribbon(p+t*.066,p+Y*.156-d*.008,p-t*.066,p-Y*.161-d*.026,i%2?Chalk:Jade);
    }
    for(float side:signs)cord({side*.165f,1.084,0},{side*.54f,1.086,0},{side*.478f,.714,0},{side*.323f,.69,0},.044,Copper,9,5);
}
inline void boulder(int m,bool coarse=false){
    for(int j=0;j<4;j++){
        V pos=az(j*2.4f)*rnd(.03,.62)-Y*rnd(.046,.143);
        float r=rnd(.144,.566);
        float h=rnd(.63,1.34)*r;
        auto shape=[&](float u,float v){
            V d=az(T*u);
            float f=noise2(d.x*2.03f+v+7*j,d.z*1.75f-v*.77f);
            float a=v*Pi*.5f;
            return pos+d*r*powf(std::max(.0001f,cosf(a)),.66f)*(.73f+f*.49f)
                +Y*h*(sinf(a)*(.76f+.26f*f)) + X*r*v*.19;
        };
        patch(coarse?6:9,coarse?2:4,shape,m,rnd(.58,1.06),1,true);
        int top=m==Cliff?Snow:m==Reef?Grass:Moss;
        patch(coarse?6:9,coarse?2:4,[&](float u,float v){
            auto q=shape(u,.41f+.59f*v);
            return q+(horizontal(q-pos)*.104)+Y*(.13f*r);
        },top,rnd(.77,1.16),1,true);
    }
}
}


inline void dressLandscape(){
    seed=18026+region;
    for(auto& place:sites){
        if(!place.outline.empty())continue;
        const bool deck=region==1&&(place.p.y>=13||place.p.x==-45);
        if(deck)continue;
        for(int i=0;i<72;i++){
            V direction=az(2.4f*i+rnd(-.02,.02));
            V p=place.p+direction*(place.radius-rnd(-.06f,1.42f))-Y*.018;
            if(!clearAt(p,.02))continue;
            float size=rnd(.37,1.27);
            if(region==0){
                if(i%4==0)scatter(SnowBoulder,p,i,size,size);
                else scatter(WinterRush,p,i,size,size*.55f,rnd(.57,.93));
            }else if(region==1){
                if(i%4==0)scatter(Bracken,p,i,size*.824f,size);
                if(i%3==0)scatter(ForestRock,p,i,size,size);
                scatter(Reed,p,i,size,size);
            }else if(region==2){
                if(i%3)scatter(Reed,p,i,size*.64f,size*.68f,.81);
                else scatter(BellFlower,p,i,size*.69f,size*.61f);
            }else{
                if(i%2==0)scatter(i%4?BellFlower:PurpleFlower,p,i,size,size);
                scatter(Reed,p,i,size,size*.74f);
            }
        }
    }
    for(auto& path:roads){
        if(path.kind==Climb||path.kind==Span||path.kind==Arcade||path.kind==Timberway||path.kind==Canal)continue;
        for(int i=1;i+1<int(path.points.size());i++){
            V p=path.points[i];
            if(distance2D(p,center(path.from))<sites[path.from].radius||
               distance2D(p,center(path.to))<sites[path.to].radius)continue;
            for(float sign:signs){
                V edge=p+sideOf(path.points,i)*sign*(path.width+.33)-Y*.068;
                float size=rnd(.31,.89);
                if(region==0&&path.kind!=Tunnel){
                    if(i%3==0)scatter(SnowBoulder,edge,i,size*1.68,size*1.42);
                    else scatter(WinterRush,edge,i,size*.73,size*.61,.83);
                }else if(region==1){
                    scatter(Reed,edge,i,size,size*.94);
                    if(i%3==0)scatter(Bracken,edge,i,size*.76,size*1.12);
                }else if(region==3)scatter(i%4?Reed:BellFlower,edge,i,size,size);
            }
        }
    }
}
inline void lanternFrame(bool coarse=false){
    const int sides=8;
    // Hand-cut glass, brass corner posts, smoke vent and the hanging ring.
    rod(-Y*.225,Y*.20,.174,Light,sides,.88,.199,false);
    if(coarse){
        lathe(O,Y,{{.01,-.306},{.226,-.235},{.182,-.206}},Ash,6);
        lathe(O,Y,{{.2,.187},{.259,.234},{.062,.371}},Copper,6);
        for(int k=0;k<4;k++){
            V d=az(T*k/4),h=cross(Y,d)*.022;
            ribbon(d*.179-Y*.214-h,d*.179-Y*.214+h,d*.209+Y*.193+h,d*.209+Y*.193-h,Ash);
        }
        return;
    }
    for(int k=0;k<sides;k++){
        V d=az(k*T/sides);
        filament(d*.177-Y*.247,d*.202+Y*.218,.015,Ash,.88);
        if(k%2==0)filament(d*.196+Y*.069,az((k+1)*T/sides)*.207+Y*.155,.009,Brass);
    }
    lathe(O,Y,{{.025,-.307},{.126,-.277},{.227,-.252},{.229,-.217},{.172,-.206}},Ash,sides);
    lathe(O,Y,{{.194,.186},{.223,.212},{.259,.241},{.241,.256},{.137,.341},{.076,.356}},Copper,sides);
    disc(Y*.375,Y,.081,.05,Ash,sides);
    torus(Y*.43,Z,.061,.013,Brass,12,4);
    rim(Y*.009,Y,.189,.012,.02,Brass,sides);
    rim(-Y*.186,Y,.181,.014,.019,Brass,sides);
}
inline void rockSpur(){
    for(int j=0;j<4;j++){
        V q=az(2.4f*j)*rnd(.23f,.62f)-Y*rnd(.12,.87);
        float height=rnd(4.68,9.31),radius=rnd(.56,1.24);
        float top=rnd(.058,.34);
        auto at=[&](float a,float v){
            V d=az(a*T);
            float strike=noise2(d.x*3+j,d.z*4);
            float fracture=noise2(d.z*5.1f+v*4.52f,d.x*3.6f-v*2.36f);
            V point=q-Y*(v*height)+Z*(.119f*height*v);
            return point+d*radius*(.69f+.48f*strike+.29f*fracture)*mixLinear(top,1,ease(0,.34,v));
        };
        patch(9,5,at,Cliff,.92,1,true);
        patch(9,3,[&](float u,float v){
            V p=at(u,v*.128f);
            return p+Y*(.12f-.06f*v)+az(T*u)*(.05f+.031f*v);
        },Frost,rnd(.68,1.06),1,true);
        orb(q+Y*.113,{radius*top,.078,radius*top},Snow,7);
    }
}
inline void latticeWindow(bool coarse=false){
    box(O,{1.719,2.054,.218},Bark,.72);
    box(Z*.134,{1.426,1.837,.133},Indigo,.659);
    if(coarse){
        for(float h:{-.61f,0.f,.61f})box(Y*h+Z*.242,{1.446,.156,.073},Timber,.8);
        for(float s:signs){
            box(Y*s*1.073+Z*.107,{2.023,.147,.543},Timber);
            box(X*s*1.069+Z*.179,{.382,2.041,.103},Bark,.87);
        }
        return;
    }
    for(int i=-2;i<3;i++){
        V a=X*i*.275+Z*.269;
        rod(a-Y*.916,a+Y*.916,.041,Timber,5);
        for(int j=-1;j<2;j++){
            V center=a+Y*j*.531;
            ribbon(center-X*.112,center+Y*.227,center+X*.112,center-Y*.227,
                (i+j)%2?Calico:Lapis,.654);
        }
    }
    for(float s:signs){
        box(Y*s*1.073+Z*.107,{2.023,.147,.543},Timber);
        box(X*s*1.069+Z*.179,{.382,2.041,.103},Bark,.871);
        for(int j=-4;j<=4;j++)box(Y*j*.199+X*s*1.067+Z*.227,{.367,.074,.107},Timber,.913);
    }
    for(int j=0;j<4;j++){
        float t=j*.091;
        box(Y*(1.211+t)+Z*(.124+t*.328),{2.524f-t*4.25f,.109,.41},j%2?Lapis:Steps);
    }
}
// A few blossoms per clump. The stem height is also a wind weight in the
// shared vertex stage, so a flower head stays attached as it nods.
inline void hillsideFlowers(int color,bool coarse=false){
    for(int i=0;i<5;i++){
        V a=az(i*2.402)*(.112f+.149f*i)-Y*.177;
        V d=az(i*2.427f+1.683f);
        float h=rnd(.442f,1.147f),r=rnd(.103f,.191f);
        V tip=a+Y*h+d*.158f;
        V wide=cross(Y,d);
        if(coarse){
            triFace(a-wide*.026,a+wide*.026,tip,Sedge,.91);
            for(int j=0;j<4;j++){
                V b=tip+(az(j*T/4)+Y*.292)*r,c=tip+(az((j+1)*T/4)+Y*.292)*r;
                triFace(tip+Y*.052,b,c,color,.953);
            }
            continue;
        }
        ribbon(a-wide*.014,a+wide*.014,tip+wide*.011,tip-wide*.011,Sedge,.837);
        for(float s:signs){
            V b=mixLinear(a,tip,.433f+.152f*s);
            triFace(b-d*.043,b+d*.043,b+wide*s*.179+Y*.181,Sprig);
        }
        int n=color==Poppy?5:7;
        for(int j=0;j<n;j++){
            float t=j*T/n;
            V f=az(t)+Y*(.295f+.217f*sinf(t+i*4));
            V side=cross(Y,f);
            V p=tip+f*r;
            float w=color==Poppy?.68f:.441f;
            V b=p+r*w*side-f*.191*r,c=p-r*w*side-f*.191*r;
            ribbon(tip,b,p+f*.089*r,c,color,.874f+.031f*j);
        }
        V up=tip+Y*.068;
        for(int k=0;k<5;k++)triFace(up,tip+az(k*T/5)*r*.51,tip+az((k+1)*T/5)*r*.51,Stamen,1.136);
    }
}
inline void grassTussock(){
    for(int i=0;i<14;i++){
        V f=az(i*2.413);
        V start=f*(.058*i)-Y*.132;
        V tip=start+Y*rnd(.371,.924)+f*.275;
        V s=cross(f,Y)*rnd(.026,.087);
        int m=i%2?Sedge:FernTip;
        triFace(start-s,start+s,tip,m,rnd(.72,1.21));
        if(i%3==0){
            V a=tip-f*.056-Y*.11;
            ribbon(a-s*.57,a+s*.57,tip+Y*.107+f*.025+s*.12,tip+Y*.111+f*.025-s*.12,Flax);
        }
    }
}
// Reuse the same placements and space occupied by a clump. The low-detail
// index ranges have their own tags at the end of the 64-slot model table.
inline void exportModels(){
    int nextTag=63;
    for(int i=0;i<SpeciesCount;i++){
        auto& batch=library[i];
        if(batch.instances.empty())continue;
        seed=413241+i*23;
        auto first=verts.size();
        batch.begin=inds.size();
        Scope scope({},192+i);
        switch(i){
            case LatticeWindow: latticeWindow();break;
            case PoppyPatch: hillsideFlowers(Poppy);break;
            case GoldPatch: hillsideFlowers(WildGold);break;
            case PearlPatch: hillsideFlowers(Porcelain);break;
            case Grasses: grassTussock();break;
            case LampFrame: lanternFrame();break;
            case CourtBay: vaults::palace::bay();break;
            case HangarBend: vaults::yard::bent();break;
            case OakBarrel: vaults::yard::barrel();break;
            case GrooveWheel: vaults::yard::blockWheel();break;
            case ShelfOne:case ShelfTwo:case ShelfThree:
                vaults::books::shelf(i-ShelfOne);break;
            case SilverBirch: snowdrifts::birch();break;
            case WaterLily: rainwood::lotus();break;
            case LilyPad: rainwood::pad();break;
            case TreeFrog: rainwood::bullfrog();break;
            case Spur: rockSpur();break;
            case ShardModel:
                for(int j=0;j<3;j++){
                    V tip=az(j*2.4f)*.485-Y*rnd(2.41,5.28);
                    float width=rnd(.58,1.39);
                    crag(tip,width*.39f,-tip.y,Shard,2.31f,7,.31,.84);
                }
                break;
            case FrostFir: case BlueFir: flora::pine(true,int(i));break;
            case Spruce: flora::pine(false,0);break;
            case WinterRush: flora::rush(true);break;
            case Reed: flora::rush(false);break;
            case Bracken: flora::fern();break;
            case PurpleFlower: flora::flowers(Lilac);break;
            case BellFlower: flora::flowers(Petal);break;
            case SnowBoulder: flora::boulder(Cliff);break;
            case PalmLeaf: flora::palmFrond();break;
            case ClayPot: flora::vase();break;
            case Thicket: flora::crown();break;
            case CoralBush:
                for(int j=0;j<8;j++){
                    V q=az(2.4*j)*(.41f+.26f*cosf(j))+Y*(.57f+.366f*sinf(j));
                    rod(O,q,.049,Amber,5,1,.017);
                    orb(q,{.461,.386,.451},j%3?Coral:Rose,7,.84);
                }
                break;
            case HangingLeaf: flora::vine();break;
            case ForestRock: flora::boulder(Grove);break;
            case VioletRock: flora::boulder(Reef);break;
            default: throw std::logic_error("missing vegetation model");
        }
        batch.length=inds.size()-batch.begin;
        {
            batch.farBegin=inds.size();
            Scope far({},192+nextTag);
            seed=413241+i*23;
            switch(i){
                case FrostFir:case BlueFir: flora::pine(true,i,true);batch.switchPixels=193;break;
                case Thicket: flora::crown(true);batch.switchPixels=124;break;
                case LampFrame: lanternFrame(true);batch.switchPixels=39;break;
                case BellFlower:case PurpleFlower:
                    flora::flowers(i==BellFlower?Petal:Lilac,true);batch.switchPixels=47;break;
                case SnowBoulder:case ForestRock:case VioletRock:
                    flora::boulder(i==SnowBoulder?Cliff:i==ForestRock?Grove:Reef,true);
                    batch.switchPixels=51;break;
                case LilyPad:rainwood::pad(true);batch.switchPixels=86;break;
                case Bracken: flora::fern(true);batch.switchPixels=78;break;
                case LatticeWindow: latticeWindow(true);batch.switchPixels=46;break;
                case PoppyPatch:case GoldPatch:case PearlPatch:
                    hillsideFlowers(i==PoppyPatch?Poppy:i==GoldPatch?WildGold:Porcelain,true);
                    batch.switchPixels=62;break;
            }
            if(inds.size()>batch.farBegin){
                if(nextTag<SpeciesCount)throw std::runtime_error("Out of model slots");
                batch.farTag=nextTag--;batch.farLength=inds.size()-batch.farBegin;
            }
        }
        float low=0,high=0;
        for(auto j=first;j<verts.size();j++){
            low=std::min(low,verts[j].p.y);high=std::max(high,verts[j].p.y);
        }
        batch.mid=Y*((low+high)*.5f);
        for(auto j=first;j<verts.size();j++)
            batch.radius=std::max(batch.radius,len(verts[j].p.xyz()-batch.mid));
    }
}

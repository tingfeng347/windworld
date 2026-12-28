#pragma once
#include "vaults.hpp"
#include "terrain.hpp"
#include "finds.hpp"

namespace vaults {
inline int brasswork(){return std::array{Copper,Brass,Brass,Copper}[region];}
inline int light(){return std::array{Glacial,Glow,Sunlight,Bloom}[region];}
inline void threshold(V p){
    // Flush brass inlay can be walked on from all directions. A second,
    // upright mark floats above head height and keeps the exits identifiable.
    p+=Y*.061;
    for(float r:{1.57f,1.84f}){
        torus(p,Y,r,.041,brasswork(),36,5);
        torus(p+Y*.026,Y,r+.063,.017,light(),36,4);
    }
    for(int i=0;i<24;i++){
        V d=az(T*i/24),q=p+d*1.721;
        beam(q-d*.072,q+d*.073,i%6?.046:.147,i%3?Brass:light(),Y,.054);
        if(i%3==0){
            V t=cross(Y,d);
            ribbon(p+d*.33,p+d*.86+t*.16,p+d*1.42,p+d*.86-t*.16,Brass);
        }
    }
    const V c=p+Y*2.93;
    illuminate(c,-2.3f);
    Scope rotate({},spin(c,.482,Y));
    torus(c,Z,.53,.043,Brass,32,5);
    torus(c,Z,.444,.022,light(),32,4);
    for(int i=0;i<4;i++){
        V a=radial(T*(i+.5f)/4),b=radial(T*(i+1.5f)/4);
        beam(c+a*.341,c+b*.341,.052,Wick,Z);
    }
    ball(c,.142,Glow,9);ball(c-Y*.642,.066,Brass,7);
}

// The overhead galleries cross the lower galleries in plan. Test each
// column against *every* strip below it before adding a support.
inline bool clearDrop(V p,float bottom,float radius,const Path* supported=nullptr){
    const float y=p.y-.52;
    for(auto& s:sites)
        if(s.p.y<y&&s.p.y>bottom-3.f&&distance2D(p,s.p)<radius+s.radius)return false;
    for(auto& e:roads)if(&e!=supported)for(V v:e.points)
        if(v.y<y&&v.y>bottom-3.f&&distance2D(p,v)<radius+e.width+.47f)return false;
    return true;
}
inline void footing(V p,float radius){
    Scope under({},13);
    V base{p.x,sea-.64f,p.z};
    if(p.y<sea+.5||!clearDrop(p,base.y,radius*1.63f))return;
    int m=region==0?AlpineWall:region==1?Trunk:region==2?Clay:Timber;
    if(region==3){
        // Tie the columns into the lower transverse trusses. The deck
        // paths on the level below have already been excluded by clearDrop.
        V foot{p.x,-9.466f,p.z};
        V side=norm(cross(Y,horizontal(p)));
        beam(foot,p,radius*1.36,Amber);
        for(float s:signs){
            V edge=p+side*s*1.667-Y*.184;
            if(clearDrop(edge,p.y-3.23,.47))
                beam(p-Y*2.867,edge,.218,Timber);
        }
        for(float y:{1.75f,2.06f}){
            box(p-Y*y,{radius*1.65f,.168f,radius*1.65f},y<2?Indigo:Patina);
        }
        float z=-32.78f+14.6f*roundf((p.z+32.78f)/14.6f);
        if(fabsf(p.z-z)>.28f)beam(foot,V{p.x,-9.81f,z},.371,Amber);
        return;
    }
    if(region==1&&p.y>7.5){
        // Slim oak struts fork into the underside of the canopy decks.
        V side=norm(cross(horizontal(p),Y));
        rod(base,p,radius*.89,m,9,.9,radius*.68);
        for(float s:signs){
            V tip=p+side*s*.98-Y*.102;
            if(!clearDrop(tip,p.y-2.5,.46))continue;
            cord(p-Y*2.6,p-Y*1.34,tip-Y*.82,tip,.249,Trunk,7,6,1,.153);
        }
        disc(p-Y*2.36,Y,radius*.91,.109,Brass,9);
    }else rod(base,p,radius,m,region==2?10:8,.76,radius*.81);
    if(region==0){
        rod(p-Y*1.58,p,radius*.83,Cliff,7,.82,radius*1.59);
        for(int i=0;i<4;i++){
            V root=p+az(i*T*.25)*radius;
            rod(root,root-Y*rnd(1,2.3),radius*.18,Glacial,5,.87,.013);
        }
    }else{
        for(float y:{.08f,.27f,.73f})disc(p-Y*y,Y,radius*(1.42f-.54f*y),.163,region==2?Brick:Bark,10);
        disc(p-Y*.61,Y,radius*1.16,.083,Brass,10);
        disc(base+Y*1.05,Y,radius*1.32,.84,m,10);
    }
}
inline void galleries(){
    if(region!=3){
        Scope background({},126);
        panel({0,sea,0},X*165,-Z*165,water);
    }
    for(auto& s:sites){
        s.surface=ground;
        const float r=s.radius+.19f;
        const bool wood=region==1||region==3;
        V p=s.p;
        disc(p-Y*.257,Y,r,.486,wood?Timber:rock,44);
        disc(p-Y*.048,Y,r+.056,.096,ground,44);
        disc(p-Y*.51,Y,r-.147,.152,wood?Bark:rock,44);
        torus(p-Y*.371,Y,r,.042,wood?Copper:region==2?Brass:Ice,44,4);
        if(region!=0){
            torus(p+Y*.021,Y,r-.329,.044,region==2?Tile:Brass,44,4);
            torus(p+Y*.019,Y,r-.513,.021,Copper,44,4);
        }
        if(region==0){
            for(int j=0;j<37;j++){
                V q=p+az(j*T/37)*(r-.106);
                float depth=rnd(.48,1.925);
                rod(q-Y*.1,q-Y*depth,rnd(.31,.73),Cliff,6,.81,.081);
                if(clearAt(q,.012))orb(q-Y*.051,{.54,.293,.57},Snow,6,.951);
            }
        }
        for(int i=0;i<8;i++){
            V d=az(T*i/8),q=p+d*(r-.136);
            if(!(i%2))footing(p+d*r*.692-Y*.195,.517f);
            if(clearAt(q,.21)){
                if(&s==&sites[0]&&(!i||i==7))continue;
                if(region==0 && &s==&sites[15] && !i)continue;
                if(i%2 && region==0)cluster(q,1.247);
                else if(i%2 && region==1)scatter(Bracken,q,i,1.16,1.37);
                else {
                    lamp(q,region==2?1.21:1.52);
                    if(region!=0)block(q,.144);
                }
            }
        }
    }
    for(auto& e:roads){
        auto& pts=e.points;
        float w=e.width+.123f;
        const bool wood=e.kind==Timberway||e.kind==Span||region==1||region==3;
        const int base=wood?Timber:region==2?Clay:rock;
        const int floor=wood?Plank:region==2?Steps:Track;
        e.surface=floor;
        const bool rail=wood||region==2||e.kind==Stair;
        for(int i=1;i<int(pts.size());i++){
            V a=pts[i-1],b=pts[i],m=(a+b)*.5;
            float gap=std::min(distance2D(m,center(e.from))-sites[e.from].radius,
                               distance2D(m,center(e.to))-sites[e.to].radius);
            if(gap<-.09f)continue;
            V at=sideOf(pts,i-1),bt=sideOf(pts,i),sa=at*w,sb=bt*w;
            float deep=wood?.293f:region==0?.89f:.67f;
            ribbon(a-sa-Y*deep,a+sa-Y*deep,b+sb-Y*deep,b-sb-Y*deep,base,.84);
            ribbon(a-sa-Y*.049,a+sa-Y*.049,b+sb-Y*.049,b-sb-Y*.049,base,.82);
            int slats=wood?std::max(1,int(ceilf(len(a-b)/.495f))):1;
            for(int j=0;j<slats;j++){
                float u=float(j)/slats,v=(j+(wood?.97f:1.f))/slats;
                V l=mixLinear(a,b,u),r=mixLinear(a,b,v),x=mixLinear(sa,sb,u),y=mixLinear(sa,sb,v);
                ribbon(l-x,l+x,r+y,r-y,floor,rnd(.867,1.082));
            }
            if(i%6==2&&gap>.9f)footing(m-Y*.14,region==2?.827:.52);
            for(float sign:signs){
                V q=a+sa*sign,t=b+sb*sign;
                ribbon(q,t,t-Y*deep,q-Y*deep,base,.83);
                if(region==2){
                    beam(q,t,.311,Tile,Y,.102);
                    beam(q-at*(.312*sign),t-bt*(.312*sign),.103,Brass,Y,.047);
                }
                if(!wood&&region==0){
                    rod(q,t,.232,Snow,6,.99,.207);
                    if(i%2)rod(q-Y*.318,q-Y*rnd(.739,2.439),rnd(.123,.341),Glacial,5,1,.018);
                }
                if(gap<.49f||!clearAt(q+at*sign*.531,.01))continue;
                if(rail){
                    float post=e.kind==Span?1.15f:.87f;
                    if(i%2==0||region==2){
                        rod(q-Y*.21,q+Y*(post+.12),region==2?.127:.078,base,7);
                        disc(q+Y*(post+.114),Y,.113,.068,Brass,6);
                    }
                    for(float k:{.34f,1.f}){
                        beam(q+Y*(post*k),t+Y*(post*k),k>.5?.093:.055,
                             region==2?Lazuli:e.kind==Span?Weave:Bark,Y);
                        if(k>.5&&region==2)beam(q+Y*.94,t+Y*.94,.142,Patina,Y,.05);
                    }
                    if(region==2){
                        V mid=(q+t)*.5+Y*.572;
                        V x=(q-t)*.364;
                        for(float s:signs){
                            filament(mid+x,mid+Y*(s*.27),.036,Steps);
                            filament(mid-x,mid+Y*(s*.27),.036,Steps);
                        }
                    }
                }
                if(i%7==2&&sign==(i%14==2?1:-1))lamp(q,1.432);
            }
        }
    }
    journalStands(finds::instrument,.613f);
    threshold(center(0)-X*3.39+Z*.68);
}
} // namespace vaults

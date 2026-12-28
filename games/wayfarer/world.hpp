#pragma once
#include "mesh.hpp"
#include <fstream>
#include <sstream>
#include <cassert>
#include <string>
#include <limits>

// Mesh materials are generated into WGSL alongside this palette by build.py.
#define COLORS(X) \
 X(Snow,    c5ddff) X(Track,   87b1ea) X(Cliff, 5269a3) X(Pine,  25768d) \
 X(Bark,    825145) X(Timber,  c88b5b) X(Linen, fff2cb) X(Light, ffca57) \
 X(Scarlet, ff3925) X(Ink,     424373) X(Brass, f6ac48) X(Ice,   37dfff) \
 X(Crystal, 6cf5ff) X(Water,   229ac6) X(Stone, 77789a) X(Metal, 9baecd) \
 X(Moss,    8fce49) X(Fern,    29b465) X(Trunk, 965049) X(Grove, 436c49) \
 X(Pool,    1cc4ab) X(Falls,   99ffea) X(Cap,   ff618d) X(Spore, ffea89) \
 X(Clay,    c57339) X(Sand,    f8bc62) X(Dune,  ea8844) X(Rose,  e4507d) \
 X(Tile,    28c4be) X(Silk,    8472fa) X(Oasis, 19c2d1) X(Brick, a04a34) \
 X(Violet,  8f66b8) X(Lilac,   ca9deb) X(Dawn,  ff9989) X(Sail,  ffe2b4) \
 X(Grass,   aebe63) X(Reef,    775c97) X(Deck,  e4aa81) X(Cloud, d384bc) \
 X(Beacon,  fff3ae) X(Glow,    50ffe2) X(Coral, ff7463) X(Bloom, ffaadb) \
 X(Plank,   b48568) X(Mud,     a68856) X(Copper,dc6c39) X(Steps, eab073) \
 X(Shadow,  292845) X(Leather, 9b4c2a) X(Weave, e1b681) X(White, ffffff) X(Verge, 9a998a) \
 X(Needle, 184c54) X(Sprig, 57975e) X(Frost, 94b6d4) X(ShadeLeaf, 254e32) \
 X(Petal, ffaaca) X(Stamen, ffc849) X(Sedge, 678e4e) X(Ash, 4b4044) \
 X(Chalk, e7ccac) X(Indigo, 25385a) X(Jade, 009d99) X(Wick, ffd589) X(Peak, 6d8ab9) X(AlpineWall, 67869f) X(Guide, 4fffea) X(Foam, b9f4ee) X(Gill, ffac73) X(Cobalt, 2946a1) X(Rug, 8e2943) X(Lapis, 167399) X(Calico, f3d18e) X(Plume, 4da87a) X(Shard, 806384) X(Haze, ecc3de) X(Flag, ff6642) X(Dapple, fcc864) X(FlagBlue, 4a81ca) X(Wing, 6ee7db) X(Feather, 263450) X(Letter, fff0c4) X(Fleck, fffc8f) X(Sunlight, ffac32) \
 X(Pearl, f1f5fa) X(Honey, f8b233) X(Velvet, 221837) X(Ember, e24a19) X(Midnight, 244288) \
 X(SeaGlass, 2ec9b9) X(TealSilk, 155f96) X(Wheat, d7934b) X(Vermilion, f54836) X(Glacial, 4c9fc4) X(Lagoon, 30aeb6) X(Enamel, e8cd82) \
 X(Vein, 2d829e) X(Permafrost, 16619b) X(Rime, 91eafa) X(Skylight, c1f6ff) X(Patina, c28844) \
 X(Vellum, ffe5a4) X(Mahogany, 5b2e22) X(Filigree, db9e46) X(Damask, bd3342) X(Lazuli, 0a5393) \
 X(Hourglass, fbdca2) X(QuickSand, f8b542) X(Candle, ffd17d) X(Amber, b4672e) X(CanvasSail, fff2ca) \
 X(CrimsonSail, d63232) X(Braiding, e6ac47) X(Stitch, 824632) X(Streamer, f3342b) X(Loam, 978360) X(BlueIce, 3eb8ee) X(WildGold, ffbc3a) X(FernTip, a1c858) X(Poppy, f66686) X(Marigold, ff970b) X(Porcelain, f6e6b6) X(Flax, f4d593) X(Lacquer, b6361e) \
 X(Arctic, dadff2) X(SilverFur, 827f96) X(Alabaster,fff5e2) X(Tangerine, dd7131) X(Carob,50414a) X(Soot,201b29) \
 X(Turquoise,087179) X(Iris,da8424) X(Jasper,9ccd4c) X(Glaze,fffffc) X(Blush,e1a099) X(EarRose,ba6567) \
 X(Russet,984c47) X(Fawn,c78953) X(CalicoHide,e48539) X(CatTail,6a403e) X(KingBlue,178dba) X(Marine,12507b) \
 X(Carmine, ad2538) X(Myrtle,387450) X(Celadon,89b475) X(Cerulean,35388a) X(Periwinkle,5056c1) \
 X(Ochre, f2a336) X(Chestnut,783f29) X(Fleece,ffdfae) X(Visor,130f1a) X(Firefly,ffce48) X(Gilt,efb748) X(GlazeGreen,2fa399) \
 X(QuillRed,ef3a2d) X(QuillGreen,16c79e) X(QuillBlue,496cfa) X(QuillGold,ffbb19) \
 X(SunBrass,eb9c35) X(GoldLeaf,ffda7c) X(ClockBronze,754225) X(ArcGem,ffebae) X(AzureJewel,80edff) \
 X(MoonPaper,fdfaff) X(DovePaper,bdcdef) X(RavenPaper,192443) X(RedSilk,dc1833) X(Hibiscus,ffa1a9) \
 X(RoseGlass,ffd4e9) X(BudGlass,c874aa) X(TeaGlass,29a783) X(MintGlass,a1f5bf) X(WaterSilk,61d5f5) \
 X(KoiRed,f94729) X(Orpiment,ff9c2f) X(ScalePearl,fff0c7) X(FinRose,ff6557) X(Prussian,243c92) \
 X(WindSilk,5176d7) X(Hyacinth,9362c8) X(PastelSky,80c5ef) X(StarSilk,ffcb90)
#define AS_ENUM(name,color) name,
enum Material {COLORS(AS_ENUM) Count};
#undef AS_ENUM

// Local XZ is the walking plane. The route samples exported here drive both
// collision and the map, including stacked paths at different elevations.
struct Clearing {
    V p;float radius;
    std::string name,action,memory;
    std::vector<V> outline{};
    int surface=-1;
};
enum Way { Trail, Span, Timberway, Stair, Tunnel, Arcade, Ridge, Canal, Hollow, Climb };
struct Path {
    int from,to;
    float width;
    Way kind;
    std::vector<V> points;
    int surface=-1;
};
struct Obstacle { V p; float r; };
enum PivotMotion { MillTrain=-5, Clockwork=-4, Horizon=-3, WindChime=-2, Continuous=-1 };
struct Pivot { V p; float rate; V axis; int activation; };
inline std::vector<Clearing> sites;
inline std::vector<V> markers;
inline std::vector<Path> roads;
inline std::vector<Obstacle> walls;
inline std::vector<Pivot> hinges;
struct Emitter { V p; float energy; };
inline std::vector<Emitter> emitters;
// Signed flux distinguishes cool glacial lights from oil lamps.
inline void illuminate(V p,float energy){
    if(joint==0||(joint>=128&&joint<160))emitters.push_back({local(p),energy});
}
// Repeated C++ models occupy a single vertex range. A placement uses two
// vec4s in the GPU scene. Tags 192..255 select the corresponding range.
enum Species {
    FrostFir, BlueFir, Spruce, Thicket, WinterRush, Reed, Bracken, ForestBud,
    BellFlower, PurpleFlower, Creeper, HangingLeaf, PalmLeaf, SnowBoulder,
    VioletRock, CoralBush, PineTrunk, LampFrame, ClayPot, ForestRock, SunDisk, Spur, ShardModel, SilverBirch, LilyPad, WaterLily, TreeFrog, ShelfOne, ShelfTwo, ShelfThree, CourtBay, HangarBend, OakBarrel, GrooveWheel, LatticeWindow, PoppyPatch, GoldPatch, PearlPatch, Grasses, SpeciesCount
};
static_assert(SpeciesCount<=64);
struct Instance {V p; float yaw,radius,height,tone; int tag;};
struct ModelBatch {
    std::vector<Instance> instances;
    size_t begin=0, length=0;
    int farTag=-1;
    size_t farBegin=0,farLength=0;
    float switchPixels=0;
    V mid{};float radius=0;
};
inline ModelBatch library[SpeciesCount];
inline void scatter(Species id,V p,float yaw,float horizontalScale,float verticalScale,float shade=1){
    if(joint!=0&&joint!=126)return;
    library[id].instances.push_back({local(p),yaw,horizontalScale,verticalScale,shade,joint});
}
inline int region=0;
inline int ground,rock,road,water;
inline float sea;
inline const float signs[]={-1,1};
inline float flat(V a){return std::hypot(a.x,a.z);}
inline V horizontal(V v){return {v.x,0,v.z};}
inline float distance2D(V a,V b){return flat(a-b);}
inline V center(int i){return sites.at(i).p;}
inline void block(V p,float r){walls.push_back({local(p),r});}
inline int spin(V p,float rate,V axis=Z,int activation=Continuous){
    hinges.push_back({local(p),rate,local.vec(axis),joint==126?Horizon:activation});
    return int(hinges.size())+31;
}
inline void site(V p,float r,std::string name="",std::string action="",std::string memory=""){
    sites.push_back({p,r,name,action,memory});
}
inline float smooth(float u){return u*u*(3-2*u);}
inline void link(int a,int b,float width,Way kind=Trail,std::initializer_list<V> bends={}){
    std::vector<V> poly{center(a)};
    poly.insert(poly.end(),bends.begin(),bends.end());
    poly.push_back(center(b));
    Path path{a,b,width,kind,{}};
    // Keep junctions level. Do not slope the ground through a plaza.
    float total=0;
    for(size_t i=1;i<poly.size();i++)total+=distance2D(poly[i],poly[i-1]);
    float extA=sites[a].radius+.12f,extB=sites[b].radius+.12f;
    float scale=std::min(1.f,total*.95f/(extA+extB));
    extA*=scale;extB*=scale;
    float alongPath=0;
    for(size_t i=1;i<poly.size();i++){
        V start=poly[i-1],end=poly[i];
        float length=distance2D(start,end);
        int n=std::max(1,int(ceilf(length/1.45f)));
        std::vector<float> cuts;
        for(int j=0;j<n;j++)cuts.push_back(float(j)/n);
        for(float boundary:{extA,total-extB}){
            float f=(boundary-alongPath)/length;
            if(f>.001f&&f<.999f&&fabsf(roundf(f*n)-f*n)>.01f)cuts.push_back(f);
        }
        // Dense cuts on steep runs keep a step between samples below one
        // meter in 3D, even for a short horizontal span and a long climb.
        if(kind==Climb){
            int intervals=std::max(1,int(ceilf(len(V{total-extA-extB,center(a).y-center(b).y,0}))));
            for(int k=1;k<intervals;k++){
                float f=(extA+(total-extA-extB)*k/intervals-alongPath)/length;
                if(f>.001f&&f<.999f&&fabsf(roundf(f*n)-f*n)>.01f)cuts.push_back(f);
            }
        }
        std::sort(cuts.begin(),cuts.end());
        for(float f:cuts){
            V p=mixLinear(start,end,f);
            float u=ramp(extA,total-extB,alongPath+length*f);
            p.y=mixLinear(center(a).y,center(b).y,u);
            if(kind==Span){
                float slope=fabsf(center(a).y-center(b).y)/(total-extA-extB);
                float sag=std::min(2.f,(total-extA-extB)*.075f);
                p.y-=4*u*(1-u)*sag*(1-ease(.24,.82,slope)*.83);
            }
            path.points.push_back(p);
        }
        alongPath+=length;
    }
    path.points.push_back(center(b));
    roads.push_back(path);
}
inline V sideOf(const std::vector<V>& pts,int i){
    V a=pts[std::max(0,i-1)],b=pts[std::min(int(pts.size()-1),i+1)];
    return norm(cross(Y,b-a));
}
inline float nearest(V p,bool includePlazas=true){
    float best=999;
    if(includePlazas)for(auto&s:sites)best=std::min(best,distance2D(p,s.p)-s.radius);
    for(auto&r:roads)for(auto&b:r.points)best=std::min(best,distance2D(p,b)-r.width);
    return best;
}
inline bool clearAt(V p,float margin){
    for(auto&r:roads)for(auto&b:r.points)
        if(fabsf(b.y-p.y)<5&&distance2D(p,b)<r.width+margin)return false;
    for(auto&b:walls)if(fabsf(b.p.y-p.y)<5&&distance2D(p,b.p)<b.r+margin)return false;
    return true;
}
// A connected strip with a raised central vein. The split blade catches side
// light all the way to its tip without billboarded foliage.
inline void blade(V p,V tip,V across,float bow,int m,float f=1){
    V mid=mixLinear(p,tip,.43f)+Y*bow;
    V left=mid-across,right=mid+across;
    V spine=mid+Y*(.27f*len(across));
    auto i=point(p,Y,m,f*.74f);
    point(left,norm(Y-across*.29),m,f);
    point(spine,Y,m,f*1.11f);
    point(right,norm(Y+across*.29),m,f*.93f);
    point(tip,Y,m,f*1.27f);
    tri(i,i+1,i+2);tri(i,i+2,i+3);tri(i+2,i+1,i+4);tri(i+3,i+2,i+4);
}

inline void triFace(V a,V b,V c,int m,float tone=1){
    V n=norm(cross(b-a,c-a));
    auto id=point(a,n,m,tone);
    point(b,n,m,tone);point(c,n,m,tone);tri(id,id+1,id+2);
}
inline void ribbon(V a,V b,V c,V d,int m,float f=1){
    V n=norm(cross(b-a,d-a)); if(n.y<0)n=-n;
    face(a,b,c,d,n,m,f);
}
inline void filament(V a,V b,float r,int m,float f=1){
    rod(a,b,r,m,5,f,r,false);
}
// Faceted strata used for mountains, rocks, terraced cliffs and suspended islands.
inline void crag(V p,float rad,float h,int m,float top=.08f,int n=11,float rough=.23f,float value=1){
    float offset=rnd(0,Pi);
    std::vector<V> prev(n),cur(n);
    V shift=az(offset)*rad*rnd(.04,.27);
    for(int layer=0;layer<=4;layer++){
        float t=.25f*layer;
        for(int i=0;i<n;i++){
            float a=T*i/n;
            float rr=rad*mixLinear(1,top,t)*(1+rough*(.7f*sinf(3*a+offset)+rnd(-.65,.65)));
            cur[i]=p+az(a)*rr+shift*t+Y*h*(t+((layer==0||layer==4)?0:rnd(-.057,.057)));
        }
        if(layer>0)for(int i=0;i<n;i++){
            int k=(i+1)%n;
            int mat=(m==Cliff&&layer==4&&h>10)?Snow:m;
            float v=value*rnd(.8,1.09);
            triFace(prev[i],prev[k],cur[k],mat,v);
            triFace(prev[i],cur[k],cur[i],mat,v*.94f);
        }
        prev.swap(cur);
    }
    for(int i=0;i<n;i++)triFace(p+shift+Y*h,prev[i],prev[(i+1)%n],m,value);
}
inline void lantern(V p,float size=1,int glow=Light){
    float a=.21f*size;
    illuminate(p,(glow==Glow||glow==Crystal?-1.f:1.f)*size*size*2.8f);
    if(glow==Light&&(joint==0||joint==126)){
        scatter(LampFrame,p,.26f,size,size);
        return;
    }
    rod(p-Y*a*1.24,p+Y*a*1.24,a,glow,6,1,a*.91);
    for(float s:signs)disc(p+Y*a*s*1.28,Y,a*1.18,a*.21,Brass,6);
    rod(p+Y*a*1.32,p+Y*a*1.92,a*1.4,Bark,6,1,.03);
}
inline void lamp(V p,float h=1.55f,int m=Light){
    rod(p,p+Y*h,.076,Bark,6,1,.054);
    lantern(p+Y*h,.92,m);
}
inline void crystal(V p,float h,int m=Crystal){
    V d=norm(Y+az(rnd(0,T))*rnd(.04,.48));
    rod(p,p+d*h*.81,h*.155,m,5,rnd(.65,1.04),h*.1);
    rod(p+d*h*.81,p+d*h,h*.1,m,5,1.2,.004);
}
inline void cluster(V p,float h,int m=Crystal){
    illuminate(p+Y*h*.48,-1.2f*h);
    for(int i=0;i<7;i++)crystal(p+az(2.4*i)*rnd(0,h*.45),h*rnd(.23,1),m);
}
inline void flatPad(V p,float r,int surface){
    disc(p-Y*.16,Y,r,.32,surface,36);
}
inline void arch(V p,V across,float w,float height,float thick,int m,int rimMat,int count=14){
    V h=Y*(height-w);
    for(float s:signs){
        V a=p+across*w*s;
        rod(a,a+h,thick,m,8);
        disc(a+h,Y,thick*1.38,thick*.56,rimMat,8);
        disc(a+Y*.22,Y,thick*1.4,.44,rimMat,8);
    }
    for(int i=0;i<count;i++){
        auto at=[&](float a){return p+h+(across*cosf(a)+Y*sinf(a))*w;};
        beam(at(i*Pi/count),at((i+1)*Pi/count),thick*2,i==count/2?rimMat:m,cross(Y,across),thick*2.45,rnd(.87,1.1));
    }
}
inline void pedestal(V p,int id){
    // Small in-world journal stands. Per-site flags animate the brass petals.
    Scope base(move(p),128+id);
    rod(O,Y*.13,.47,rock,8,1,.4);
    rod(Y*.13,Y*.91,.27,region==2?Clay:Timber,8,1,.19);
    for(float y:{.18f,.81f,.94f})disc(Y*y,Y,.30,.075,Brass,8);
    rod(Y*.96,Y*1.13,.36,Brass,8,1,.20);
    for(int i=0;i<4;i++)rod(Y+az(T*i/4)*.27,Y*1.43+az(T*i/4)*.23,.044,Brass,5);
    lantern(Y*1.32,.95,Beacon);
    torus(Y*1.98,Z,.28,.031,Beacon,16,4);
    ball(Y*1.98,.091,Beacon,6);
}

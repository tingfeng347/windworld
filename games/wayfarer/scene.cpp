#include "traveller.hpp"
#include "souvenirs.hpp"
#include "skyport.hpp"
#include "meridian.hpp"
#include "forest.hpp"
#include "alpine.hpp"
#include <iostream>
#include <iomanip>
#include "clearance.hpp"
#include "snowdrifts.hpp"
#include "rainwood.hpp"
#include "understory.hpp"
#include "discoveries.hpp"
#include "sightings.hpp"
#include "islets.hpp"
#include "caravan.hpp"
#include "celestial.hpp"
#include "journeys.hpp"
#include "carriers.hpp"
#include "papercrane.hpp"
#include "winterpost.hpp"
#include "sporehouse.hpp"
#include "moonwell.hpp"
#include "windcraft.hpp"
#include "oriel.hpp"
#include "vaultcraft.hpp"
#include "icehall.hpp"
#include "heartwood.hpp"
#include "timekeeper.hpp"
#include "dockyard.hpp"
#include "wilds.hpp"
#include "trailmates.hpp"
#include "birchfield.hpp"
#include "reedmarsh.hpp"
#include "bellsouk.hpp"
#include "windmeadow.hpp"
#include "lamptheatre.hpp"
#include "skylantern.hpp"
#include "keepers.hpp"
#include "windfigures.hpp"
#include "hangingcity.hpp"
#include "chimepass.hpp"
#include "fireflyreach.hpp"
#include "waterstairs.hpp"
#include "kiteharbour.hpp"
#include "chart.hpp"

std::ostream& operator<<(std::ostream& s,V p){
    return s<<'['<<p.x<<','<<p.y<<','<<p.z<<']';
}
template <class List, class Fn>
void array(std::ostream& s,const List& list,Fn write){
    s<<'[';
    bool first=true;
    for(const auto& item:list){
        if(!first)s<<',';
        first=false;
        write(item);
    }
    s<<']';
}

size_t actorStart=0,actorCount=0;
void atlas(std::ostream& s,bool interior,bool field){
    s<<std::fixed<<std::setprecision(3)<<"{\"sea\":"<<sea<<",\"sites\":";
    array(s,sites,[&](auto& a){
        s<<"{\"p\":"<<a.p<<",\"r\":"<<a.radius<<",\"surface\":"<<a.surface<<",\"name\":"<<std::quoted(a.name)
          <<",\"action\":"<<std::quoted(a.action)<<",\"note\":"<<std::quoted(a.memory)<<",\"outline\":";
        array(s,a.outline,[&](V p){s<<p;});s<<'}';
    });
    const auto& v=vaults::hall();
    if(field){
        wilds::saveFloor(s);
        s<<",\"mate\":["<<friends::first<<','<<friends::count<<']';
    }
    else if(interior){
        if(region==2)s<<",\"glass\":["<<vaults::palace::glassAt<<','<<vaults::palace::glassCount<<']';
        s<<",\"inside\":true,\"name\":"<<std::quoted(v.name)<<",\"portal\":0"
         <<",\"item\":"<<std::quoted(v.key)<<",\"hint\":"<<std::quoted(v.hint)
         <<",\"finish\":"<<std::quoted(v.completion)<<",\"cuts\":["<<v.low<<','<<v.mid<<']';
    }else{
        s<<",\"portal\":"<<v.outdoor<<",\"fieldGate\":"<<wilds::areas[region].entrance;
        s<<",\"sight\":";sightings::exportSight(s);
        s<<",\"dial\":{\"site\":"<<oriel::instruments[region].site<<",\"p\":"<<oriel::pivot
         <<",\"rotation\":"<<oriel::rotation<<",\"name\":"<<std::quoted(oriel::names[region])<<'}';
        s<<",\"court\":{\"site\":"<<sidepaths::dais<<",\"p\":"<<windfigures::origin()
         <<",\"yaw\":"<<-windfigures::facing[region]<<",\"pitch\":"<<windfigures::incline[region]
         <<",\"range\":"<<windfigures::distance<<",\"radius\":"<<windfigures::radius
         <<",\"depth\":"<<windfigures::depth<<",\"bays\":[";
        for(int i=0;i<2;i++){
            if(i)s<<',';
            s<<"{\"p\":"<<parterre::deck(i)<<",\"name\":"<<std::quoted(parterre::bays[region][i].name)
             <<",\"r\":"<<parterre::balconyRadius<<",\"w\":"<<parterre::bridgeWidth<<'}';
        }
        s<<"]}";
        const auto& flight=journeys::route;
        s<<",\"flight\":{\"from\":"<<flight.from<<",\"to\":"<<flight.to
         <<",\"name\":"<<std::quoted(flight.name)<<",\"duration\":"<<flight.duration<<",\"line\":";
        array(s,flight.line,[&](V p){s<<p;});s<<'}';
    }
    s<<",\"actor\":["<<actorStart<<','<<actorCount<<']';
    s<<",\"markers\":";
    array(s,markers,[&](V p){s<<p;});
    if(!interior&&!field){s<<",\"celestial\":";celestial::Chart{}.emit(s,region);}
    s<<",\"paths\":";
    array(s,roads,[&](auto& r){
        s<<"{\"a\":"<<r.from<<",\"b\":"<<r.to<<",\"w\":"<<r.width<<",\"style\":"<<r.kind<<",\"surface\":"<<r.surface<<",\"line\":";
        array(s,r.points,[&](V p){s<<p;});s<<'}';
    });
    s<<",\"walls\":";
    array(s,walls,[&](auto& w){s<<"{\"p\":"<<w.p<<",\"r\":"<<w.r<<'}';});
    s<<",\"batches\":[";
    bool first=true;
    for(int k=0;k<SpeciesCount;k++){
        auto& b=library[k];
        if(b.instances.empty())continue;
        if(!first)s<<',';
        first=false;
        s<<"{";
        if(b.farTag>=0)s<<"\"far\":["<<b.farTag<<','<<b.farBegin<<','<<b.farLength<<','<<b.switchPixels<<"],";
        s<<"\"id\":"<<k<<",\"at\":"<<b.begin<<",\"n\":"<<b.length<<",\"mid\":"<<b.mid<<",\"r\":"<<b.radius
         <<",\"conifer\":"<<int(k==FrostFir||k==BlueFir||k==Spruce)<<",\"objects\":";
        array(s,b.instances,[&](auto& i){
            s<<'['<<i.p.x<<','<<i.p.y<<','<<i.p.z<<','<<i.yaw<<','<<i.radius<<','<<i.height<<','<<i.tone<<','<<i.tag<<']';
        });
        s<<'}';
    }
    s<<"],\"lights\":";
    array(s,emitters,[&](auto& a){s<<'['<<a.p<<','<<a.energy<<']';});
    s<<",\"hinges\":";
    array(s,hinges,[&](auto& a){s<<'['<<a.p<<','<<a.rate<<','<<a.axis<<','<<a.activation<<']';});
    s<<'}';
}

// Fixed point packing keeps the four worlds small enough for a single HTML.
// xyz use 1/128 m steps, surface normals and tint occupy four bytes together.
struct Packed { uint32_t xy,zm,normal; };
uint32_t pos(float x){
    if(!std::isfinite(x)||fabsf(x)>=256)throw std::runtime_error("position out of range");
    return uint32_t(lroundf(x*128)+32768);
}
uint32_t unit(float x){return unsigned(lroundf(255*sat(x*.5f+.5f)));}
void saveMesh(const std::string& path){
    std::ofstream bin(path+".mesh",std::ios::binary);
    uint32_t n=verts.size();
    bin.write((char*)&n,4);
    // Store a lossless delta stream beside the direct GPU data. Each byte
    // lane is contiguous so repeated normals and sequential indices are
    // visible to the HTML packer's gzip window. Keep the original .mesh as
    // the reference for the culling and round-trip checks.
    std::vector<uint8_t> bytes(12*n+inds.size());
    Packed previous{};
    size_t i=0;
    for(auto& v:verts){
        auto& p=v.p;auto& a=v.n;
        if(v.a.z>255||p.w>=float(Count))throw std::runtime_error("bad tag");
        Packed unitVertex{
            pos(p.x)|(pos(p.y)<<16),
            pos(p.z)|(unsigned(p.w)<<16)|(unsigned(lroundf(sat(a.w*.5f)*255))<<24),
            unit(a.x)|(unit(a.y)<<8)|(unit(a.z)<<16)|(unsigned(v.a.z)<<24)};
        bin.write((char*)&unitVertex,sizeof(unitVertex));
        // Coordinates wrap independently at 16 bits. The six remaining
        // attributes use one byte each. No new quantization is involved.
        auto lanes=[&](size_t lane,uint32_t value,uint32_t prior){
            for(int a=0;a<4;a++)bytes[(lane+a)*n+i]=uint8_t((value>>(8*a))-(prior>>(8*a)));
        };
        auto coordinate=[&](int lane,uint32_t value,uint32_t prior){
            // Fold the sign into bit zero, leaving the high lane zero for
            // small moves in either direction, including across a 16-bit wrap.
            uint32_t change=(value-prior)&65535u;
            uint32_t d=(change<<1)^(0u-(change>>15));
            bytes[lane*n+i]=uint8_t(d);bytes[(lane+1)*n+i]=uint8_t(d>>8);
        };
        lanes(8,unitVertex.normal,previous.normal);
        coordinate(0,unitVertex.xy,previous.xy);
        coordinate(2,unitVertex.xy>>16,previous.xy>>16);
        coordinate(4,unitVertex.zm,previous.zm);
        bytes[6*n+i]=uint8_t((unitVertex.zm>>16)-(previous.zm>>16));
        bytes[7*n+i]=uint8_t((unitVertex.zm>>24)-(previous.zm>>24));
        previous=unitVertex;++i;
    }
    bin.write((char*)inds.data(),inds.size()*4);
    if(!bin)throw std::runtime_error("cannot write mesh");
    // A signed byte covers the local edges of most primitives. Keep the rare
    // long edges in their own four planes so repeated topology stays adjacent.
    std::vector<uint32_t> wide;
    uint32_t prior=0;
    for(size_t j=0;j<inds.size();j++){
        uint32_t index=inds[j],delta=index-prior;
        if(index>=n)throw std::runtime_error("mesh index out of range");
        if(delta+127u<=254u)bytes[12*n+j]=uint8_t(delta);
        else {bytes[12*n+j]=128;wide.push_back(delta);}
        prior=index;
    }
    for(int bit=0;bit<32;bit+=8)for(uint32_t d:wide)bytes.push_back(uint8_t(d>>bit));
    std::ofstream stream(path+".wmesh",std::ios::binary);
    uint32_t indices=inds.size();
    stream.write("WWP2",4);
    stream.write((char*)&n,4);
    stream.write((char*)&indices,4);
    stream.write((char*)bytes.data(),bytes.size());
    if(!stream)throw std::runtime_error("cannot write mesh streams");
}
void save(const std::string& path,bool interior=false,bool field=false){
    saveMesh(path);
    std::ofstream json(path+".json");atlas(json,interior,field);
    std::cout<<(field?"Open field ":interior?"Chamber ":"Region ")<<region+1<<"  "<<sites.size()<<" sites / "<<roads.size()<<" trails / "
        <<verts.size()<<" vertices / "<<inds.size()/3<<" triangles\n";
    if(!json)throw std::runtime_error("cannot write atlas");
}

void palette(const std::string& path){
    std::ofstream f(path+"/palette.wgsl");
#define AS_CONST(name,color) f<<"const "#name" = "<<int(name)<<";\n";
    COLORS(AS_CONST)
#undef AS_CONST
    f<<"const palette=array<vec3f,"<<Count<<">(\n"<<std::fixed<<std::setprecision(4);
#define AS_COLOR(name,color) {unsigned c=0x##color; f<<"vec3f("<<(c>>16)/255.f<<","<<((c>>8)&255)/255.f<<","<<(c&255)/255.f<<"),\n";}
    COLORS(AS_COLOR)
#undef AS_COLOR
    f<<");\n";
    std::ofstream clip(path+"/gait.bin",std::ios::binary);
    for(auto motion:{walkingPose,climbingPose})for(int i=0;i<48;i++)for(int j=0;j<10;j++){
        Frame pose=motion(j,T*i/48);
        clip.write((char*)&pose,sizeof(pose));
    }
}
int main(int argc,char**argv) try {
    if(argc!=2&&argc!=3)return 1;
    std::string folder=argv[1];
    {
        windfilm::MeshScope scope;
        waylamp::assemble();
        saveMesh(folder+"/lantern");
        std::cout<<"Journey lamp  "<<verts.size()<<" vertices / "<<inds.size()/3<<" triangles\n";
    }
    {
        windfilm::MeshScope scope;
        lanternfest::build(folder);
        saveMesh(folder+"/parade");
        std::cout<<"Paper lanterns  "<<verts.size()<<" vertices / "<<inds.size()/3<<" triangles\n";
    }
    if(argc==3)return std::string(argv[2])=="--lamp-only"?0:1;
    palette(folder);
    void (*layouts[])()={alpine::layout,forest::layout,meridian::layout,skyport::layout};
    void (*scenery[])()={alpine::scenery,forest::scenery,meridian::scenery,skyport::scenery};
    for(region=0;region<int(std::size(layouts));region++){
        windfilm::MeshScope scope;
        sites.clear();roads.clear();walls.clear();hinges.clear();emitters.clear();seed=87631+region;
        for(auto& b:library)b={};
        layouts[region]();
        baseTerrain();pathTerrain();sidepaths::extend();scenery[region]();
        journalStands(pedestal,.385f,sidepaths::first);discoveries::build();sightings::place();
        if(region==0)snowdrifts::enrich();
        if(region==1)rainwood::enrich();
        if(region==2){caravan::enrich();meridian::hangingCity();}
        if(region==3)islets::enrich();
        if(region==0)winterpost::build();
        if(region==1)sporehouse::build();
        if(region==2)moonwell::build();
        if(region==3)windcraft::build();
        oriel::build();vaults::threshold(center(vaults::hall().outdoor));
        journeys::itinerary();journeys::terminals();
        parterre::dais();
        if(region==0)parterre::winter::decorate();
        if(region==1)parterre::grove::decorate();
        if(region==2)parterre::canal::decorate();
        if(region==3)parterre::harbour::decorate();
        clearance::check(journeys::route.line,oriel::pivot,az(oriel::rotation));
        actorStart=inds.size();traveller();actorCount=inds.size()-actorStart;
        souvenirs::build();carriers::create();papercrane::create();sightings::model();windfigures::model();dressLandscape();exportModels();
        starchart::survey();
        save(folder+"/"+std::to_string(region));
    }
    {
        windfilm::MeshScope scope;
        starchart::assemble();
        saveMesh(folder+"/chart");
        std::cout<<"Sky chart  "<<verts.size()<<" vertices / "<<inds.size()/3<<" triangles\n";
    }
    for(region=0;region<4;region++){
        windfilm::MeshScope scope;
        sites.clear();roads.clear();walls.clear();hinges.clear();emitters.clear();seed=46329+region;
        for(auto& b:library)b={};
        vaults::layout();
        vaults::galleries();
        if(region==0)vaults::ice::build();
        if(region==1)vaults::books::build();
        if(region==2)vaults::palace::build();
        if(region==3)vaults::yard::build();
        clearance::check({},O,Z);
        actorStart=inds.size();traveller();actorCount=inds.size()-actorStart;
        souvenirs::build();papercrane::create();exportModels();
        save(folder+"/hall"+std::to_string(region),true);
    }
    void (*outdoors[])()={wilds::birch::build,wilds::marsh::build,wilds::bazaar::build,wilds::meadow::build};
    for(region=0;region<int(std::size(outdoors));region++){
        windfilm::MeshScope scope;
        sites.clear();markers.clear();roads.clear();walls.clear();hinges.clear();emitters.clear();
        seed=734716+region*496;
        for(auto& b:library)b={};
        outdoors[region]();
        clearance::check({},O,Z);
        actorStart=inds.size();traveller();actorCount=inds.size()-actorStart;
        souvenirs::build();papercrane::create();friends::make();keepers::make();exportModels();
        save(folder+"/field"+std::to_string(region),false,true);
    }
    return 0;
}catch(const std::exception& e){
    std::cerr<<e.what()<<"\n";
    return 1;
}

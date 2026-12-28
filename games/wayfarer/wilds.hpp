#pragma once
#include "world.hpp"
#include <array>
#include <queue>
#include <iomanip>
#include <stdexcept>

// The four open landscapes have a walkable height mesh and genuine gaps in
// the terrain. Trails are references for the atlas, never a movement fence.
// The same 1/128 m heights, diagonal and world origin are used by the player.
namespace wilds {
constexpr int half=68,side=2*half,span=side*2;
struct Area {
    int entrance;
    std::string name,clue,closing;
    float yaw,pitch,distance;
};
inline const Area areas[]={
    {3,"白桦雪原","穿过冰拱，沿雪上的红布条寻找三处取景地。","屋顶升起了炊烟。雪地上的第一行脚印，已经被晨光染红。",0,.039f,7.74f},
    {6,"青莲林泽","踩过浅水里的石滩，收下三幅树荫里的光。","一阵风从老树的根下穿过，三片倒影便连成了夏天。",0,.035f,7.86f},
    {3,"铜铃集市","巷子深处的铜铃、穹顶和水声，各留下一幅光景。","穿街的风把遮阳布吹得鼓鼓的，像一排正要起航的船。",0,-.038f,7.64f},
    {21,"长风花坡","沿花田绕过风磨与系缆桩，寻找三幅云上的光景。","风把草浪吹向山顶。气球升起来时，整个夏天轻了一点。",0,.012f,7.82f}
};
// A shelter occupies a patch of the SAME field. Store world-space anchors
// for walking, looking at the workbench, operating it, and its local FX.
struct Shelter {
    Frame base;
    float yaw=0,rx=0,rz=0;
    int id=-1;
    bool circular=false;
    V look{},bench{},vent{},keeper{};
    float facing=0;
    bool contains(V p,float margin=0) const {
        const V delta=p-base.o;
        return std::abs(dot(delta,base.x))<rx+margin&&std::abs(dot(delta,base.z))<rz+margin;
    }
};
inline Shelter shelter;
struct Subject {int site;V focus;float radius;std::string title;};
inline std::vector<Subject> subjects;
inline std::array<int16_t,(side+1)*(side+1)> heights;
inline std::array<uint8_t,span*span> mask;
inline std::array<float,(side+1)*(side+1)> wear;
inline int baseMat,trackMat;
inline int vtx(int x,int z){return (x+half)+(z+half)*(side+1);}
inline int cell(float x,float z){return int(floorf((x+half)*2))+int(floorf((z+half)*2))*span;}
inline float axis(int u){return (u+.5f)*.5f-half;}
inline float top(int x,int z){
    return heights[vtx(std::clamp(x,-half,half),std::clamp(z,-half,half))]/128.f;
}
inline float height(float x,float z){
    int i=int(floorf(x)),j=int(floorf(z));
    float u=x-i,v=z-j,a=top(i,j),b=top(i+1,j),c=top(i+1,j+1),d=top(i,j+1);
    return u>v ? a+u*(b-a)+v*(c-b) : a+v*(d-a)+u*(c-d);
}
inline V at(float x,float z,float offset=0){return {x,height(x,z)+offset,z};}
// Project onto the earth. Re-projecting a point must preserve its height.
inline V at(V p){return at(p.x,p.z);}
inline V gradient(int x,int z){
    return norm(V{top(x-1,z)-top(x+1,z),2,top(x,z-1)-top(x,z+1)});
}
template<class H,class Bounds>
inline void land(int m,int trail,float waterY,H altitude,Bounds walkable){
    subjects.clear();shelter={};wear.fill(0);
    ground=baseMat=m;road=trackMat=trail;sea=waterY;
    for(int z=-half;z<=half;z++)for(int x=-half;x<=half;x++)
        heights[vtx(x,z)]=int16_t(lroundf(altitude(x,z)*128));
    for(int j=0;j<span;j++)for(int i=0;i<span;i++){
        float x=axis(i),z=axis(j);
        mask[j*span+i]=i>1&&j>1&&i<span-2&&j<span-2&&walkable(x,z,height(x,z));
    }
}
inline void stop(float x,float z,std::string name,float r=3.17f){
    site(at(x,z),r,name);sites.back().surface=trackMat;
}
// Grade the foundation BEFORE creating paths, without opening cells in
// streams or on cliff edges. Vertices at the threshold are exactly coplanar.
inline void foundation(float x,float z,float yaw,float rx,float rz,float falloff=3.8f){
    auto p=at(x,z);p.y=roundf(p.y*128)/128;
    auto frame=move(p)*turn(Y,yaw);
    shelter={frame,yaw,rx,rz};
    for(int j=-half;j<=half;j++)for(int i=-half;i<=half;i++){
        auto delta=V{float(i),0,float(j)}-p;
        auto dx=std::max(0.f,std::abs(dot(delta,frame.x))-rx);
        auto dz=std::max(0.f,std::abs(dot(delta,frame.z))-rz);
        float d=std::hypot(dx,dz);
        if(d>=1.48f+falloff)continue;
        heights[vtx(i,j)]=int16_t(lroundf(128*mixLinear(p.y,top(i,j),ease(1.48f,1.48f+falloff,d))));
    }
}
inline void shelterStop(std::string name,V standing,V look,V bench,V vent){
    auto& s=shelter;
    s.id=int(sites.size());s.look=s.base(look);s.bench=s.base(bench);s.vent=s.base(vent);
    auto p=s.base(standing);
    stop(p.x,p.z,name,2.86f);
}
inline void viewfinder(float x,float z,std::string name,std::string title,V focus,float radius,std::string note){
    int id=int(sites.size());
    stop(x,z,name,3.38f);
    auto& s=sites.back();s.action="拍下"+title;s.memory=note;
    subjects.push_back({id,focus,radius,title});
}
// Bends define the center of a dirt trace or a run of flagstones. Subdivide
// before sampling the ground, so arrows and footprints follow rolling hills.
inline void path(int a,int b,std::initializer_list<V> bends={},float width=1.39f,int m=-1){
    std::vector<V> poly{center(a)};
    for(auto p:bends)poly.push_back(at(p.x,p.z));
    poly.push_back(center(b));
    Path route{a,b,width,Trail,{poly.front()},m<0?trackMat:m};
    for(size_t j=1;j<poly.size();j++){
        auto p=poly[j-1],q=poly[j];
        int n=int(ceilf(distance2D(p,q)/.87f));
        if(n==0)continue;
        for(int k=1;k<=n;k++){
            auto p0=mixLinear(p,q,float(k)/n);
            route.points.push_back(at(p0.x,p0.z));
        }
    }
    route.points.back()=center(b);roads.push_back(std::move(route));
}
inline void markGrain(){
    auto mark=[](V p,float r){
        const int n=ceilf(r+2);
        for(int z=int(p.z)-n;z<=int(p.z)+n;z++)for(int x=int(p.x)-n;x<=int(p.x)+n;x++){
            if(abs(x)>half||abs(z)>half)continue;
            float& w=wear[vtx(x,z)];
            float d=std::hypot(x-p.x,z-p.z);
            w=std::max(w,1-ease(r*.34f,r*1.59f+.36f,d));
        }
    };
    for(auto& e:roads)for(auto p:e.points)mark(p,e.width);
    for(auto& s:sites)mark(s.p,2.49f);
}
inline float beaten(float x,float z){
    if(fabsf(x)>half||fabsf(z)>half)return 0;
    return wear[vtx(int(roundf(x)),int(roundf(z)))];
}
inline void skin(float bottom=-240){
    const float freq[]={.12,.17,.19,.11};
    int offset=int(verts.size());
    for(int z=-half;z<=half;z++)for(int x=-half;x<=half;x++){
        V p=at(x,z);float d=wear[vtx(x,z)];
        float a=noise2(x*freq[region],z*freq[region]);
        float b=noise2(x*.053f+6,z*.053f);
        // Face normals are shared across tile edges. Surface paths are
        // painted in the material shader using the interpolated vertex tone.
        float paint=.15f+.5f*d+.061f*a+.028f*b;
        point(p,gradient(x,z),Loam,paint);
    }
    for(int z=0;z<side;z++)for(int x=0;x<side;x++){
        if(std::max({top(x-half,z-half),top(x-half+1,z-half),top(x-half,z-half+1),top(x-half+1,z-half+1)})<bottom)continue;
        int a=offset+x+z*(side+1),b=a+1,d=a+side+1,c=d+1;
        tri(a,d,c);tri(a,c,b);
    }
    if(region==3)return;
    // A thin vertical cut section appears only on the desk map. Sample
    // each edge at tile boundaries to meet the real terrain without cracks.
    Scope section({},12);
    for(int side=0;side<4;side++){
        V n=az(side*Pi*.5f),s=cross(n,Y);
        for(int k=-63;k<63;k++){
            V a=n*63+s*k,b=a+s;
            V topA=at(a),topB=at(b);
            V kneeA=a-Y*2.17,kneeB=b-Y*2.17;
            ribbon(topA,topB,kneeB,kneeA,region==0?Cliff:region==1?Grove:Steps,.631f);
            ribbon(kneeA,kneeB,b-Y*2.63,a-Y*2.63,Patina);
            ribbon(a-Y*2.63,b-Y*2.63,b-Y*4.37,a-Y*4.37,Bark,.572);
        }
    }
}


// Rasterize waist-height collisions from the scenery. Roofs, arches and tree
// roots can span an open floor. A rectangular footprint would close them off.
template<class Test>
inline void obstruct(float x0,float z0,float x1,float z1,Test test){
    auto idx=[](float p){return std::clamp(int(floorf((p+half)*2)),0,span-1);};
    for(int j=idx(z0);j<=idx(z1);j++)for(int i=idx(x0);i<=idx(x1);i++){
        auto& v=mask[i+span*j];
        if(v&&test(axis(i),axis(j)))v=0;
    }
}
inline void solid(float x,float z,float rx,float rz,float angle=0){
    float s=sinf(angle),c=cosf(angle),r=hypotf(rx,rz)+.58f;
    obstruct(x-r,z-r,x+r,z+r,[=](float u,float v){
        return fabsf((u-x)*c-(v-z)*s)<rx+.36f&&fabsf((u-x)*s+(v-z)*c)<rz+.36f;
    });
}
inline void solid(V p,float r){
    r+=.39f;
    obstruct(p.x-r,p.z-r,p.x+r,p.z+r,[=](float x,float z){
        return sq(x-p.x)+sq(z-p.z)<sq(r);
    });
}
inline void screenTriangle(V a,V b,V c){
    const float skirt=.472f;
    // Clip a slanted face against the bottom and top of the player capsule
    // before projecting to XZ. Interpolate height relative to the terrain.
    std::array<V,8> input{a,b,c},clipped;
    int n=3;
    for(int k=0;k<3;k++)input[k].y-=height(input[k].x,input[k].z);
    for(float h:{.26f,1.96f}){
        int count=0;
        for(int k=0;k<n;k++){
            V x=input[k],y=input[(k+1)%n];
            bool p=h<1?x.y>=h:x.y<=h,q=h<1?y.y>=h:y.y<=h;
            if(p)clipped[count++]=x;
            if(p!=q)clipped[count++]=mixLinear(x,y,(h-x.y)/(y.y-x.y));
        }
        if(!count)return;
        n=count;
        std::copy_n(clipped.begin(),n,input.begin());
    }
    float x0=input[0].x,x1=x0,z0=input[0].z,z1=z0;
    for(int i=1;i<n;i++){
        x0=std::min(x0,input[i].x);x1=std::max(x1,input[i].x);
        z0=std::min(z0,input[i].z);z1=std::max(z1,input[i].z);
    }
    obstruct(x0-skirt,z0-skirt,x1+skirt,z1+skirt,[&](float x,float z){
        bool pos=false,neg=false;
        for(int i=0;i<n;i++){
            auto p=input[i],q=input[(i+1)%n];
            float dx=x-p.x,dz=z-p.z,u=q.x-p.x,v=q.z-p.z;
            float side=dx*v-dz*u;
            pos|=side>0;neg|=side<0;
            float t=sat((dx*u+dz*v)/std::max(1.e-10f,u*u+v*v));
            if(sq(dx-u*t)+sq(dz-v*t)<sq(skirt))return true;
        }
        return !(pos&&neg);
    });
}
inline void bakeObstacles(size_t from=0){
    for(size_t i=from;i<inds.size();i+=3){
        auto& a=verts[inds[i]];
        int tag=int(a.a.z),m=int(a.p.w);
        if(tag==126||tag>=192||m==Light||m==Water||m==Pool||m==Glow||m==Flag||m==Spore)continue;
        screenTriangle(a.p.xyz(),verts[inds[i+1]].p.xyz(),verts[inds[i+2]].p.xyz());
    }
    for(const auto& e:walls)solid(e.p,e.r);
}
inline void finishFloor(){
    // Only keep the walkable component reachable from the entrance. This
    // also excludes closed hollow buildings and inaccessible rock interiors.
    const auto start=center(0);
    const int first=cell(start.x,start.z);
    if(!mask[first])throw std::runtime_error("Field spawn obstructed");
    std::queue<int> frontier;
    frontier.push(first);mask[first]=2;int total=1;
    while(!frontier.empty()){
        int i=frontier.front();frontier.pop();
        for(int d:{-1,1,-span,span})if(mask[i+d]==1){
            mask[i+d]=2;frontier.push(i+d);total++;
        }
    }
    for(auto& n:mask)n=n==2;
    std::cout<<areas[region].name<<"  "<<total*.25<<" square meters open\n";
    if(total<14000)throw std::runtime_error("Field unusually small");
    std::ostringstream failures;
    for(auto& e:roads)for(size_t j=1;j<e.points.size();j++)for(int k=0;k<=9;k++){
        auto p=mixLinear(e.points[j-1],e.points[j],k/9.f);
        if(!mask[cell(p.x,p.z)]){
            failures<<"Field road "<<e.from<<" to "<<e.to<<" blocked at "<<p.x<<","<<p.z;
            failures<<"\n";j=e.points.size();break;
        }
    }
    if(!failures.str().empty())throw std::runtime_error(failures.str());
    if(subjects.size()!=3)throw std::runtime_error("Expected three photo opportunities");
    markers.clear();
    for(auto& s:sites)markers.push_back(s.p);
}
inline void saveFloor(std::ostream& out){
    const auto& section=areas[region];
    out<<",\"open\":true,\"name\":"<<std::quoted(section.name)<<",\"portal\":0"
       <<",\"hint\":"<<std::quoted(section.clue)<<",\"finish\":"<<std::quoted(section.closing)
       <<",\"arrival\":["<<section.yaw<<','<<section.pitch<<','<<section.distance<<"],\"fieldSize\":"<<half;
    out<<",\"heights\":[";
    for(size_t i=0;i<heights.size();i++)out<<(i?",":"")<<heights[i];
    // Signed runs in scanline order. Positive is walkable.
    out<<"],\"clear\":[";
    for(size_t i=0;i<mask.size();){
        size_t next=i+1;
        while(next<mask.size()&&mask[i]==mask[next])next++;
        out<<(i?",":"")<<int(next-i)*(mask[i]?1:-1);
        i=next;
    }
    {
        auto put=[&](V v){out<<'['<<v.x<<','<<v.y<<','<<v.z<<']';};
        auto& s=shelter;
        out<<"],\"shelter\":{\"id\":"<<s.id<<",\"center\":";put(s.base.o);
        out<<",\"yaw\":"<<s.yaw<<",\"rx\":"<<s.rx<<",\"rz\":"<<s.rz;
        out<<",\"circular\":"<<(s.circular?"true":"false");
        out<<",\"look\":";put(s.look);
        out<<",\"bench\":";put(s.bench);
        out<<",\"vent\":";put(s.vent);
        out<<",\"keeper\":";put(s.keeper);out<<",\"facing\":"<<s.facing;
        out<<"},\"subjects\":[";
    }
    for(size_t i=0;i<subjects.size();i++){
        const auto& f=subjects[i];
        auto p=f.focus;
        out<<(i?",":"")<<"{\"id\":"<<f.site<<",\"p\":["<<p.x<<','<<p.y<<','<<p.z<<"],\"r\":"<<f.radius
           <<",\"name\":"<<std::quoted(f.title)<<'}';
    }
    out<<']';
}
}

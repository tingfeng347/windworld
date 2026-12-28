#pragma once
#include "world.hpp"
#include "parterre.hpp"
#include <map>
#include <stdexcept>

namespace clearance {
// Ray-triangle test for the static scenery. Independently check the exported
// center of each walk strip, not just connectivity of the navigation graph.
inline bool intersects(V p,V q,V a,V b,V c){
    V d=q-p,e=b-a,f=c-a;
    V x=cross(d,f);
    float det=dot(e,x);
    if(fabsf(det)<1e-8f)return false;
    V r=p-a;
    float u=dot(r,x)/det;
    if(u<0||u>1)return false;
    V v=cross(r,e);
    float t=dot(d,v)/det;
    if(t<0||t+u>1)return false;
    float z=dot(f,v)/det;
    return z>0&&z<=1;
}
inline void check(const std::vector<V>& flight,V dial,V normal){
    using Key=std::pair<int,int>;
    std::map<Key,std::vector<int>> cells;
    auto cell=[](float x){return int(floorf(x/4));};
    auto vertex=[](int i){return verts[inds[i]].p.xyz();};
    for(int i=0;i<int(inds.size());i+=3){
        // Flight meshes are local to a shader-controlled swarm, not solid geometry.
        int mat=int(verts[inds[i]].p.w);
        if(mat==Wing||mat==Feather||mat==Letter)continue;
        V a=vertex(i),b=vertex(i+1),c=vertex(i+2);
        for(int x=cell(std::min({a.x,b.x,c.x}));x<=cell(std::max({a.x,b.x,c.x}));x++)
            for(int z=cell(std::min({a.z,b.z,c.z}));z<=cell(std::max({a.z,b.z,c.z}));z++)
                cells[{x,z}].push_back(i);
    }
    auto trace=[&](V a,V b,const std::string& label){
        for(int x=cell(std::min(a.x,b.x));x<=cell(std::max(a.x,b.x));x++)
            for(int z=cell(std::min(a.z,b.z));z<=cell(std::max(a.z,b.z));z++)
                for(int i:cells[{x,z}]){
                    if(!intersects(a,b,vertex(i),vertex(i+1),vertex(i+2)))continue;
                    std::ostringstream msg;
                    msg<<"Scenery intersects "<<label<<" at "<<a.x<<","<<a.y<<","<<a.z
                       <<" (material "<<verts[inds[i]].p.w<<", tag "<<verts[inds[i]].a.z<<")";
                    throw std::runtime_error(msg.str());
                }
    };
    for(auto& e:roads){
        const std::string name=sites[e.from].name+" to "+sites[e.to].name;
        for(int k=1;k<int(e.points.size());k++){
            for(float offset:{-.23f,0.f,.23f})for(float h:{.68f,1.25f,1.65f,1.88f}){
                V a=e.points[k-1]+Y*h+sideOf(e.points,k-1)*offset;
                V b=e.points[k]+Y*h+sideOf(e.points,k)*offset;
                trace(a,b,name);
            }
        }
    }
    if(flight.empty())return;
    for(int i=0;i<2;i++){
        V a=center(sidepaths::dais),b=parterre::deck(i),edge=norm(cross(Y,b-a));
        for(float h:{.64f,1.28f,1.91f})for(float side:{-.38f,0.f,.38f}){
            V offset=Y*h+edge*side;
            trace(a+offset,b+offset,"balcony to "+std::string(parterre::bays[region][i].name));
        }
    }
    // A clear road is not enough. The camera must see the plates through
    // every arcade, including their edges and the fixed index at the top.
    const V eye=dial+normal*5,right=cross(Y,normal);
    for(int y=-13;y<=16;y++)for(int x=-13;x<=13;x++){
        if(x*x+y*y>13*13 && !(y>0&&abs(x)<2))continue;
        trace(eye,dial+(right*x+Y*y)*.125+normal*.269,"dial aperture");
    }
    // The deck and its wingtips are wider than the traveler. Include the
    // hoist above the snow gondola and the hull below the flying boat.
    const std::string name="flight in region "+std::to_string(region);
    const float spans[]={1.14f,1.63f,1.25f,3.08f};
    const float span=spans[region];
    const float draft[]={.313f,.08f,.16f,.481f};
    for(int k=1;k<int(flight.size());k++){
        for(int j=-5;j<=5;j++){
            float offset=span*j/5.f;
            V left=flight[k-1]+sideOf(flight,k-1)*offset;
            V right=flight[k]+sideOf(flight,k)*offset;
            bool wingtip=region==3&&abs(j)>1;
            for(float h:{.177f,.53f,1.08f,1.44f,1.83f,2.03f}){
                if(abs(offset)>1.2f&&!wingtip&&h>1.f)continue;
                trace(left+Y*h,right+Y*h,name);
            }
            if(region==0&&abs(j)<5)trace(left+Y*2.53,right+Y*2.53,name);
            if(wingtip||len(left-flight[0])<2.93||len(right-flight.back())<2.93)continue;
            trace(left-Y*draft[region],right-Y*draft[region],name);
        }
    }
}
}

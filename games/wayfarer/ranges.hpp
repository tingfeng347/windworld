#pragma once
#include "terrain.hpp"

namespace ranges {
// A radial watershed outside the playable loop. Intersecting ridges, eroded
// gullies and several snow lines replace the old individual mountain cones.
inline float ridge(float x,float z){
    return 1.f-fabsf(2.f*noise2(x,z)-1);
}
inline float crest(V p){
    float x=p.x*.028f,z=p.z*.028f;
    float a=.59f*ridge(x,z)+.26f*ridge(2.1f*x,2.1f*z)+.15f*ridge(5.4f*x,5.4f*z);
    float b=noise2(1.7f*z-1.4f,x*1.5f+1.5f);
    return .67f*a+.33f*b;
}
inline void backbone(){
    constexpr int samples=768,rows=68;
    const size_t start=verts.size();
    patch(samples,rows,[](float u,float v){
        V d=az(T*u);
        float radius=83+v*148;
        V p=d*radius;
        float gap=noise2(5.3*d.x,5.3*d.z+9);
        float channel=noise2(8.6*d.z+3,8.6*d.x);
        float fold=cosf(.069*radius+d.z*15+3.4f*gap);
        float shelf=ease(85,133,radius);
        float peaks=crest(p);
        float level=.67f+.31f*gap+.13f*channel;
        // Keep a low saddle behind the summit observatory.
        float saddle=1-.41f*ease(.79f,.97f,dot(d,norm(V{.21f,0,-1})));
        saddle*=1-.37f*ease(.93f,.998f,dot(d,norm(V{-.81f,0,-1})));
        // The trailhead lies furthest south. Lower the near bank behind
        // it and let the second range show above it from a walking height.
        float notch=ease(.295f,.91f,d.z);
        float layer=.276f+.462f*ease(139,202,radius);
        float height=(27+75*peaks+13*fold+19*noise2(d.x*8,d.z*8+31))*level*saddle*
                     mixLinear(1.f,layer,notch);
        // Erode tributaries down the face of the mountains. They follow
        // each radial valley instead of being scattered at every vertex.
        float across=37.f*d.x+8.7f*d.z+1.6f*peaks+.014f*radius;
        float chute=.63f*ridge(across,d.z*37.f+.03f*radius)+
                    .37f*ridge(across*2.3f,d.z*89.f+.049f*radius);
        float tooth=7.74f*(chute-.55f)+3.8f*(ridge(p.x*.174f,p.z*.183f)-.53f);
        p.y=-17+(height+17+tooth)*shelf+ease(164,220,radius)*21;
        return p;
    },Peak,1,1,true);
    // Bake the portion of the surrounding sky visible from each point.
    // The mountain range extends beyond the near shadow atlas. Keeping
    // this in the tone channel avoids a second, distant shadow pass.
    auto at=[&](int i,int j)->V{
        return verts[start+std::clamp(j,0,rows)*(samples+1)+(i+samples)%samples].p.xyz();
    };
    for(int j=0;j<=rows;j++)for(int i=0;i<=samples;i++){
        const V p=at(i,j);
        float sky=0;
        for(int dx=-1;dx<=1;dx++)for(int dz=-1;dz<=1;dz++){
            if(!dx&&!dz)continue;
            float horizon=0;
            for(int step: {1,2,4,8,15,24}){
                V d=at(i+dx*step,j+dz*step)-p;
                horizon=std::max(horizon,d.y/sqrtf(.05f+dot(d,d)));
            }
            sky+=1-horizon;
        }
        verts[start+j*(samples+1)+i].n.w=.22f+1.12f*(sky/8.f);
    }
}
constexpr int N=193;
constexpr float pitch=1.13;
struct Field{
    struct Cell {float h=-20.f; float limit=109.f;};
    std::vector<Cell> grid=std::vector<Cell>(N*N);
    V origin{-pitch*(N-1)*.5f,0,-pitch*(N-1)*.5f};
    V at(int i,int j)const{return origin+V{pitch*i,grid[j*N+i].h,pitch*j};}
    void imprint(V p,float radius,float falloff,bool mass){
        int x=int(roundf((p.x-origin.x)/pitch)),z=int(roundf((p.z-origin.z)/pitch));
        int side=int((radius+(mass?34:6))/pitch)+1;
        for(int j=std::max(0,z-side);j<=std::min(N-1,z+side);j++){
            for(int i=std::max(0,x-side);i<=std::min(N-1,x+side);i++){
                float gap=std::max(0.f,distance2D(at(i,j),p)-radius);
                Cell& q=grid[j*N+i];
                if(mass){
                    float base=p.y-1.05f-gap*falloff;
                    q.h=std::max(q.h,base);
                }
                if(gap<6.5f)q.limit=std::min(q.limit,p.y-1.3f+std::max(0.f,gap-1.64f)*1.37f);
            }
        }
    }
    void generate(){
        for(auto& s:sites)imprint(s.p,s.radius,1.84f,true);
        for(auto& r:roads){
            bool raised=r.kind==Span||r.kind==Arcade||r.kind==Timberway;
            for(auto p:r.points)imprint(p,r.width,2.52f,!raised);
        }
        for(int j=0;j<N;j++)for(int i=0;i<N;i++){
            V p=at(i,j);
            Cell& q=grid[j*N+i];
            float d=flat(p);
            float detail=crest(p+V{3.5,0,12});
            float threshold=noise2(p.x*.076,p.z*.086);
            float foothills=-23+ease(64,118,d)*(18+detail*59);
            float outcrop=(detail-.49f)*8+(threshold-.5f)*2.1f;
            float seam=ease(94,108,std::max(abs(p.x),abs(p.z)));
            q.h=std::min(q.limit,std::max(foothills,q.h)+outcrop);
            q.h=mixLinear(q.h,-15,seam);
        }
        auto start=verts.size();
        for(int j=0;j<N;j++)for(int i=0;i<N;i++){
            V p=at(i,j);
            V dx=at(std::min(i+1,N-1),j)-at(std::max(0,i-1),j);
            V dz=at(i,std::min(j+1,N-1))-at(i,std::max(0,j-1));
            point(p,norm(cross(dz,dx)),AlpineWall,.84f+.31f*noise2(p.x*.64,p.z*.57));
            if(i&&j){
                auto id=MeshKey(start+j*N+i);
                quad(id-N-1,id-N,id,id-1);
            }
        }
    }
    void woods(){
        for(int k=0;k<1870;k++){
            V p=at(int(rnd(3,N-3)),int(rnd(3,N-3)));
            if(p.y<sea-.42||p.y>26||flat(p)>103)continue;
            if(nearest(p)<1.73f)continue;
            float size=rnd(.39f,1.38f)*(.75f+.46f*noise2(p.x*.078,p.z*.075));
            if(p.x>8 && p.x<66 && p.z<39 && p.z> -24)size*=.48f;
            scatter(Spruce,p-Y*.55,rnd(0,T),size,size*.91f,rnd(.63,1.12));
        }
    }
};

inline void landscape(){
    Scope scope({},126);
    seed=217001;
    backbone();
    Field field;
    field.generate();
    field.woods();
    // Put broken rock shelves under the rim of the paths, keeping the spaces
    // directly under footbridges open to the water below.
    for(auto& s:sites){
        int count=int(s.radius*3.43f);
        for(int i=0;i<count;i++){
            float a=T*i/count;
            V p=s.p+az(a)*(s.radius+rnd(1.14f,1.94f))-Y*rnd(.73,1.86);
            if(nearest(p,false)<1.54f)continue;
            float w=rnd(.67,1.37),h=rnd(.82,1.91);
            scatter(Spur,p,a,w,h,rnd(.6,1.07));
        }
    }
}
}

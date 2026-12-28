#pragma once
#include "mesh.hpp"
#include <stdexcept>

// Build indexed geometry in metres, independently of the active MeshScope.
// Rings start at the same seam and run in the same direction.
namespace windfilm::loft {
struct Sample {
    V p,n;
    float u,v,tone,mask;
};
struct Part {
    std::vector<Sample> samples;
    std::vector<uint32_t> index;
};
// One contour is a contiguous run, including the one-point rings at a pole.
struct Ring {
    uint32_t first,count;
    uint32_t operator[](uint32_t i)const{return first+i%count;}
};
struct Loft {
    Part mesh;
    explicit Loft(size_t capacity = 0){
        mesh.samples.reserve(capacity);
        mesh.index.reserve(6*capacity);
    }
    void point(V position, float u=0, float v=0, float tone=1, float mask=0) {
        mesh.samples.push_back({position,O,u,v,tone,mask});
    }
    void mm(double x,double y,double z,double u=0,double v=0,double tone=1,double mask=0){
        point({float(.001*x),float(.001*y),float(.001*z)},
                                float(u),float(v),float(tone),float(mask));
    }
    template<class Add> Ring ring(uint32_t count,Add add){
        if (!count || count == 2 || mesh.samples.size() > UINT32_MAX-count)
            throw std::invalid_argument("Expected a pole or a closed ring");
        auto first=uint32_t(mesh.samples.size());
        try {
            for(uint32_t i=0;i<count;i++) add(i);
            if(mesh.samples.size()!=first+count) throw std::logic_error("Wrong ring size");
        } catch (...) {
            mesh.samples.resize(first);
            throw;
        }
        return {first,count};
    }
    // Smooth by corner angle on the original polygon. Triangulation alone
    // must not change the highlight when the contour resolution doubles.
    template<size_t N> void face(const std::array<uint32_t,N>& v){
        static_assert(N==3 || N==4);
        for(auto index:v) if(index>=mesh.samples.size()) throw std::out_of_range("Bad vertex");
        for(size_t i=0;i<N;++i)
            for(size_t j=0;j<i;++j)
                if(v[i]==v[j]) throw std::invalid_argument("Repeated face vertex");
        auto p=[&](size_t j){return mesh.samples[v[j]].p;};
        V diagonal=p(2)-p(0);
        V normal=cross(diagonal,p(N-1)-p(1));
        if(!(len(normal)>0) || !std::isfinite(len(normal))) throw std::invalid_argument("Degenerate face");
        V n=normalized(normal);
        for(size_t i=0;i<N;i++){
            V a=p((i+N-1)%N)-p(i),b=p((i+1)%N)-p(i);
            mesh.samples[v[i]].n+=n*std::atan2(len(cross(a,b)),dot(a,b));
        }
        if constexpr(N==3){
            mesh.index.insert(mesh.index.end(),v.begin(),v.end());
        }else{
            V a=cross(p(1)-p(0),diagonal),b=cross(diagonal,p(3)-p(0));
            if(dot(a,b)<0)
                mesh.index.insert(mesh.index.end(),{v[0],v[1],v[3],v[1],v[2],v[3]});
            else
                mesh.index.insert(mesh.index.end(),{v[0],v[1],v[2],v[0],v[2],v[3]});
        }
    }
    void bridge(Ring inner,Ring outer,bool reverse=false){
        for(auto r:{inner,outer})
            if(!r.count || r.count==2 || uint64_t(r.first)+r.count>mesh.samples.size())
                throw std::invalid_argument("Invalid ring");
        if(inner.count==1 && outer.count==1) throw std::invalid_argument("Two poles");
        // Advance the next angular boundary; ties make a quad. Use integer
        // fractions so even coprime ring sizes close at exactly one turn.
        uint32_t i=0,j=0;
        while(i<inner.count || j<outer.count){
            auto a=inner[i], b=inner[i+1], c=outer[j+1], d=outer[j];
            uint64_t left=uint64_t(i+1)*outer.count, right=uint64_t(j+1)*inner.count;
            if(left==right && a!=b && c!=d){
                if(reverse) std::swap(b,d);
                face<4>({a,d,c,b});
            }else{
                auto last=(left<right || c==d) ? b : c;
                if(reverse) std::swap(d,last);
                face<3>({a,d,last});
            }
            i+=left<=right;
            j+=right<=left;
        }
    }
    Part finish(V origin=O){
        for(const auto& s:mesh.samples)
            if(!(len(s.n)>0) || !std::isfinite(len(s.n)) || !std::isfinite(len(s.p-origin)))
                throw std::logic_error("Invalid vertex or undefined normal");
        for(auto& s:mesh.samples){
            s.p-=origin;
            s.n=windfilm::normalized(s.n);
        }
        return std::move(mesh);
    }
};
} // namespace windfilm::loft

#pragma once
#include "loft.hpp"
#include <numeric>
#include <unordered_map>

namespace windfilm::loft {
// CPU checks for one connected, outward-oriented shell. Genus is unrestricted.
// This does not test self-intersections or certify a solid for manufacturing.
inline double closedVolume(const Part& part) {
    const auto& vertices = part.samples;
    const auto& indices = part.index;
    if (vertices.empty() || indices.size()%3 || vertices.size()>UINT32_MAX)
        throw std::invalid_argument("Invalid mesh size");
    std::vector<uint32_t> parent(vertices.size());
    std::iota(parent.begin(), parent.end(), 0u);
    auto root = [&](uint32_t v) {
        while (v != parent[v]) v = parent[v] = parent[parent[v]];
        return v;
    };
    for (const auto& v : vertices)
        if (!(std::abs(dot(v.n,v.n)-1)<1e-5f)) throw std::invalid_argument("Invalid normal");
    struct Edge { int uses=0, winding=0; };
    std::unordered_map<uint64_t,Edge> edges;
    double volume = 0;
    const V origin = vertices.front().p;
    for (size_t t=0; t<indices.size(); t+=3) {
        for (int i=0; i<3; ++i) {
            auto a=indices[t+i], b=indices[t+(i+1)%3];
            if (a>=vertices.size() || b>=vertices.size() || a==b)
                throw std::invalid_argument("Invalid triangle index");
            auto& e=edges[(uint64_t(std::min(a,b))<<32) | std::max(a,b)];
            ++e.uses;
            e.winding += a<b ? 1 : -1;
            parent[root(a)]=root(b);
        }
        V a=vertices[indices[t]].p, b=vertices[indices[t+1]].p, c=vertices[indices[t+2]].p;
        V normal=cross(b-a,c-a);
        if (!(len(normal)>0)) throw std::invalid_argument("Degenerate triangle");
        volume+=double(dot(a-origin,normal))/6;
    }
    for (auto& [key,e]:edges)
        if (e.uses!=2 || e.winding) throw std::invalid_argument("Open or inconsistent edge");
    for (uint32_t i=1; i<parent.size(); ++i)
        if (root(i)!=root(0)) throw std::invalid_argument("Disconnected shell");
    if (!(volume>0 && std::isfinite(volume))) throw std::invalid_argument("Invalid signed volume");
    return volume;
}
}

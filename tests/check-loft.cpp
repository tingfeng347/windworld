#include "mesh-validation.hpp"

using namespace windfilm::loft;

static Part drum(unsigned lower, unsigned upper, bool reverse=true) {
    Loft shape;
    auto ring=[&](unsigned n, double z) {
        return shape.ring(n,[&](unsigned i){
            V p=radial(T*i/n)*(n==1 ? 0.f : 10.f);
            shape.mm(p.x,p.y,z);
        });
    };
    auto bottom=ring(1,0), a=ring(lower,0), b=ring(upper,20), top=ring(1,20);
    shape.bridge(bottom,a,reverse);
    shape.bridge(a,b,reverse);
    shape.bridge(b,top,reverse);
    return shape.finish();
}

static void reject(auto operation) {
    try { operation(); }
    catch (const std::logic_error&) { return; }
    throw std::runtime_error("Accepted a broken mesh");
}

int main() {
    auto part=drum(4,4);
    if (std::abs(closedVolume(part)-4e-6)>1e-11) return 1;
    for (auto [a,b]:{std::pair{4u,8u},{8u,4u},{7u,11u},{11u,7u}}) {
        auto p=drum(a,b);
        if (p.index.size()!=6*(a+b) || closedVolume(p)<=0) return 2;
    }
    reject([] { closedVolume(drum(4,4,false)); });
    reject([&] { auto p=part; p.index.resize(p.index.size()-3); closedVolume(p); });
    reject([&] { auto p=part; p.index[0]=999; closedVolume(p); });
    reject([&] { auto p=part; p.samples.push_back(p.samples[0]); closedVolume(p); });
    reject([&] { auto p=part; p.samples[0].n=O; closedVolume(p); });
    reject([&] { auto p=part; std::swap(p.index[1],p.index[2]); closedVolume(p); });
    // Two outward tetrahedra joined at just one vertex are not a single shell.
    reject([] {
        Part pinched;
        for (V p : {O,X,Y,Z,-X,-Y,-Z}) pinched.samples.push_back({p,Z});
        pinched.index={0,2,1, 0,1,3, 0,3,2, 1,2,3,
                       0,4,5, 0,6,4, 0,5,6, 4,6,5};
        closedVolume(pinched);
    });
    Loft mesh;
    reject([&] { mesh.ring(0,[](unsigned){}); });
    reject([&] { mesh.ring(3,[](unsigned){}); });
    reject([&] { mesh.bridge({0,0},{0,3}); });
    mesh.point(O); mesh.point(X); mesh.point(Y);
    reject([&] { mesh.face<4>({0,1,2,0}); });
    mesh.face<3>({0,1,2});
    reject([&] { mesh.finish({NAN,0,0}); });
    if (mesh.finish().index.size()!=3) return 3;
}

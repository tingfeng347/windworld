#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <vector>

namespace windfilm {
struct FaceRay { double x, y, z; };
// Local horizontal, image down and depth in rludfb order.
inline std::array<FaceRay,6> faceRays(double x, double y, double z) {
    return {{{-z,-y,x}, {z,-y,-x}, {x,z,y}, {x,-z,-y}, {x,-y,z}, {-x,-y,-z}}};
}

// Integer face boundaries fall halfway between pixel centres. Compare two
// bilinear samples along each shared ray before cross-fading the faces.
class SeamAudit {
    using Axis = std::array<double,3>;
    std::ofstream csv;
    int size, active;
    Axis sample(const std::array<uint16_t,4>* pixels, int face, Axis ray) const {
        auto [x,y,z] = ray;
        auto [u,v,w] = faceRays(x,y,z)[face];
        double sx = (size-1 + active*u/w)*.5, sy = (size-1 + active*v/w)*.5;
        int a = int(sx), b = int(sy);
        Axis rgb{};
        for (int j=0; j<2; ++j) for (int i=0; i<2; ++i) {
            double weight = (i ? sx-a : 1-(sx-a)) * (j ? sy-b : 1-(sy-b));
            auto& p = pixels[(face*size+b+j)*size+a+i];
            for (int c=0; c<3; ++c) rgb[c] += weight*p[c]/257.;
        }
        return rgb;
    }
public:
    SeamAudit(int face, int border, const char* file) : size(face), active(face-2*border) {
        if (!file) return;
        csv.exceptions(std::ios::badbit | std::ios::failbit);
        csv.open(file);
        csv << "frame,edge,points,mean,rms,bias,p99,max,position,over10\n"
            << std::fixed << std::setprecision(5);
    }
    void measure(const std::array<uint16_t,4>* pixels, int frame) {
        if (!csv.is_open()) return;
        const char names[] = "rludfb";
        int n = active+1;
        std::vector<double> errors(n);
        for (int f=0; f<6; ++f) for (int g=f+1; g<6; ++g) {
            if (f/2 == g/2) continue;
            Axis ray{}, sum{};
            ray[f/2] = f%2 ? -1 : 1;
            ray[g/2] = g%2 ? -1 : 1;
            double total=0, squares=0, peak=0;
            int position=0, over=0;
            for (int t=0; t<n; ++t) {
                ray[3-f/2-g/2] = 2.*t/active-1;
                auto a=sample(pixels,f,ray), b=sample(pixels,g,ray);
                double e=0;
                for (int c=0; c<3; ++c) {
                    sum[c]+=a[c]-b[c];
                    e=std::max(e,std::abs(a[c]-b[c]));
                }
                errors[t]=e;
                total+=e;
                squares+=e*e;
                if (e>peak) { peak=e; position=t; }
                if (e>10) ++over;
            }
            double bias=0;
            for (double s:sum) bias=std::max(bias,std::abs(s/n));
            int k=int(std::ceil(.99*active));
            std::nth_element(errors.begin(),errors.begin()+k,errors.end());
            csv << frame << ',' << names[f] << names[g] << ',' << n << ',' << total/n << ','
                << std::sqrt(squares/n) << ',' << bias << ',' << errors[k] << ',' << peak << ','
                << position << ',' << over << '\n';
        }
    }
    void finish() { if (csv.is_open()) csv.close(); }
};
}

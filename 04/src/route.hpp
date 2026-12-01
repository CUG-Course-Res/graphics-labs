#pragma once
#include <algorithm>
#include <array>
#include <cmath>

struct V { double x,z; };
inline V operator+(V a,V b){return {a.x+b.x,a.z+b.z};}
inline V operator-(V a,V b){return {a.x-b.x,a.z-b.z};}
inline V operator*(V a,double k){return {a.x*k,a.z*k};}
inline double len(V a){return std::hypot(a.x,a.z);}
struct Cubic {
    V a,b,c,d;
    V at(double u) const {
        double v=1-u;
        return a*(v*v*v)+b*(3*v*v*u)+c*(3*v*u*u)+d*(u*u*u);
    }
    V tangent(double u) const {
        double v=1-u;
        return (b-a)*(3*v*v)+(c-b)*(6*v*u)+(d-c)*(3*u*u);
    }
};
constexpr Cubic legs[]={{{-8,-2.8},{-5,-3.2},{1.8,-3.2},{3,-1.6}},
                        {{3,-1.6},{4.2,0},{5.7,3.9},{3.3,5.1}}};
constexpr double pi=3.141592653589793;
struct Route {
    static constexpr int n=512;
    std::array<double,2*n+1> s{};
    Route(){
        for(int i=1;i<=2*n;++i){
            const auto &c=legs[(i-1)/n]; int j=(i-1)%n;
            s[i]=s[i-1]+len(c.at((j+1.)/n)-c.at(double(j)/n));
        }
    }
    double param(double fraction)const{
        double d=std::clamp(fraction,0.,1.)*s.back();
        auto it=std::lower_bound(s.begin()+1,s.end(),d);
        int i=int(it-s.begin());
        return (i-1+(d-s[i-1])/(s[i]-s[i-1]))/n;
    }
};
// Constant cruise to 6 s, then linear braking to rest at 10 s.
inline double distanceFraction(double t){
    t=std::clamp(t,0.,10.); double b=std::max(0.,t-6);
    return (t-b*b/8)/8;
}
struct Pose { V p,f; };
inline Pose pose(const Route &r,double t){
    double u=r.param(distanceFraction(t)); int k=std::min(1,int(u));
    auto f=legs[k].tangent(u-k);
    return {legs[k].at(u-k),f*(1/len(f))};
}
constexpr V wall[]={{-11,1.1},{-5,0},{.15,-.35}};
constexpr V tower={-3.8,-.08};
constexpr double lampY=3.85;
inline double beamAngle(double t){return (.04-(t-3.2)*.16);}

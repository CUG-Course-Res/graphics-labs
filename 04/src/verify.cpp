#include "route.hpp"
#include <cstdio>
#include <cstdlib>

void require(bool ok,const char *what){
    printf("%s %s\n",ok?"PASS":"FAIL",what);if(!ok)std::exit(1);
}
double pointSegment(V p,V a,V b){
    V v=b-a,w=p-a;double u=(v.x*w.x+v.z*w.z)/(v.x*v.x+v.z*v.z);
    return len(w-v*std::clamp(u,0.,1.));
}
int main(){
    Route r;auto &c=legs[0];
    require(len(c.at(0)-c.a)+len(c.at(1)-c.d)<1e-10,"Bezier endpoints");
    // (P0+3P1+3P2+P3)/8, evaluated independently.
    auto mid=c.at(.5);
    printf("first cubic midpoint (%.6f, %.6f)\n",mid.x,mid.z);
    require(len(mid-V{-1.825,-2.95})<1e-10,"hand midpoint");
    require(len(c.tangent(0)-V{9,-1.2})<1e-10,"initial tangent");
    require(len(legs[1].a-c.d)+len(legs[1].tangent(0)-c.tangent(1))<1e-10,"C1 join");
    for(size_t i=1;i<r.s.size();++i)if(!(r.s[i]>r.s[i-1]))return 1;
    require(r.param(0)==0&&r.param(1)==2,"strict increasing distance table and inverse bounds");
    double clearance=100,ref=0;
    for(auto &leg:legs)for(int i=1;i<=8192;++i){
        V a=leg.at((i-1)/8192.),p=leg.at(i/8192.);
        ref+=len(p-a);
        // Hull lies inside radius 1.58. Rounded wall envelope includes caps.
        for(int j=0;j<2;++j)clearance=std::min(clearance,pointSegment(p,wall[j],wall[j+1])-1.58-.66);
    }
    printf("L512=%.7f L8192=%.7f clearance_lower=%.5f\n",r.s.back(),ref,clearance-.003);
    require(std::abs(ref-r.s.back())<.0001&&clearance>.003,"reference length and conservative hull clearance");
    double last=100;
    for(int t=6;t<10;++t){
        double v=(distanceFraction(t+1)-distanceFraction(t))*r.s.back();
        printf("[%d,%d] mean speed %.5f\n",t,t+1,v);
        require(v>0&&v<last,"braking");last=v;
    }
    require(distanceFraction(10)==distanceFraction(11),"stationary after arrival");
    for(double t:{.65,3.2,4.8,9.6}){
        auto p=pose(r,t); printf("t=%.2f P=(%.4f, %.4f) heading=%.2f deg\n",
            t,p.p.x,p.p.z,atan2(p.f.z,p.f.x)*180/pi);
    }
}

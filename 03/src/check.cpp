#include "geometry.hpp"
#include <iostream>
int main() {
    const int expected[3][4][2]={
        {{2,0},{2,0},{0,0},{1,1}},
        {{2,-1},{2,-2},{0,-2},{1,-2}},
        {{-1,0},{-2,0},{-2,0},{-2,1}}
    };
    for(int v=0;v<3;v++) for(int i=0;i<4;i++) {
        auto e=expected[v][i]; Point p=applyMatrix(tetra[i],projection(v));
        if(p!=Point{double(e[0]),0,double(e[1]),1}) return 1;
    }
    Point p{-2,3,1,1};
    if(applyMatrix(p,projection(1,0))!=Point{-2,0,-3,1}) return 2;
    for(int i=0;i<3;i++) {
        auto q=applyMatrix(p,compose(rotation(i,.7),rotation(i,-.7)));
        for(int j=0;j<4;j++) if(std::abs(p[j]-q[j])>1e-12) return 3;
    }
    std::cout<<"PASS: 12 projected points, zero gap, 3 inverse rotation pairs\n";
}

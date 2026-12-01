#pragma once
#include <array>
#include <cmath>
using Point = std::array<double, 4>;
using Matrix = std::array<Point, 4>;
inline Point applyMatrix(Point p, const Matrix& m) {
    Point q{};
    for (int j=0; j<4; ++j)
        for (int k=0; k<4; ++k) q[j] += p[k]*m[k][j];
    return q;
}
inline constexpr std::array<Point,4> tetra{{
    {2,0,0,1}, {2,1,0,1}, {0,1,0,1}, {1,1,1,1}
}};
inline constexpr int edges[6][2] =
    {{0,1},{0,2},{0,3},{1,2},{1,3},{2,3}};
inline Matrix projection(int view, double gap=1) {
    Matrix m{};
    m[3][3]=1;
    if (view==0) { m[0][0]=1; m[2][2]=1; }
    if (view==1) { m[0][0]=1; m[1][2]=-1; m[3][2]=-gap; }
    if (view==2) { m[1][0]=-1; m[3][0]=-gap; m[2][2]=1; }
    return m;
}
inline Matrix identity() {
    Matrix m{};
    for(int i=0;i<4;++i) m[i][i]=1;
    return m;
}
inline Matrix compose(Matrix a,const Matrix& b) {
    for(auto& row:a) row=applyMatrix(row,b);
    return a;
}
inline Matrix rotation(int axis,double radians) {
    Matrix m=identity();
    int u=(axis+1)%3,v=(axis+2)%3;
    m[u][u]=m[v][v]=std::cos(radians);
    m[u][v]=std::sin(radians); m[v][u]=-m[u][v];
    return m;
}

#include "practice.hpp"
#include "route.hpp"
constexpr GLfloat control[][3]={{-.8f,-.5f,0},{-.2f,1,0},{.4f,-.9f,0},{.8f,.65f,0}};
void draw(){
    glEnable(GL_MAP1_VERTEX_3);glMap1f(GL_MAP1_VERTEX_3,0,1,3,4,&control[0][0]);
    glMapGrid1f(100,0,1);rgb(1,.8,.4);glLineWidth(3);glEvalMesh1(GL_LINE,0,100);
}
bool verify(){
    auto point=[](int i){return V{control[i][0],control[i][1]};};
    Cubic c={point(0),point(1),point(2),point(3)};V p=c.at(.5);
    int x=int((p.x+1)*210),y=int((p.z+1)*210);
    for(int i=-2;i<=2;++i)for(int j=-2;j<=2;++j)if(red(x+i,y+j)>200)return true;
    return false;
}
int main(int argc,char **argv){return practice(argc,argv,"Assignment evaluator example");}

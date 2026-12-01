#include "geometry.hpp"
#include "window.hpp"
Matrix model=identity();
const char* capture=nullptr;
Matrix operation(unsigned char k) {
    Matrix m=identity();
    if(k=='t') m[3][0]=.3;
    if(k=='s') m[0][0]=1.2;
    if(k=='m') m[0][0]=-1;
    if(k=='h') m[1][0]=.3;
    if(k=='r') m=rotation(1,.25);
    return m;
}
void display() {
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    gluLookAt(4,3,5,0,0,0,0,1,0);
    glColor3f(.1,.22,.4); glBegin(GL_LINES);
    for(int i=0;i<8;++i) for(int bit:{1,2,4}) if(!(i&bit))
        for(int j:{i,i|bit}) {
            auto q=applyMatrix({j&1?1.:-1.,j&2?1.:-1.,j&4?1.:-1.,1},model);
            glVertex3dv(q.data());
        }
    glEnd(); if(capture) frameFile(capture); glutSwapBuffers();
    if(capture) std::exit(0);
}
void reshape(int w,int h) {
    glViewport(0,0,w,h); glMatrixMode(GL_PROJECTION); glLoadIdentity();
    gluPerspective(45.,double(std::max(1,w))/std::max(1,h),.1,100.);
}
void key(unsigned char k,int,int) {
    if(k==27 || k=='q') std::exit(0);
    model=k=='0'?identity():compose(model,operation(k)); glutPostRedisplay();
}
int main(int argc,char** argv) {
    if(argc==4 && std::string(argv[1])=="--capture") {
        capture=argv[2]; for(char k:std::string(argv[3])) model=compose(model,operation(k));
    }
    argc=1; glutInit(&argc,argv); glutInitDisplayMode(GLUT_RGB|GLUT_DOUBLE|GLUT_DEPTH);
    glutInitWindowSize(600,500); glutCreateWindow("Cube | 3D transforms");
    glClearColor(1,1,1,1); glEnable(GL_DEPTH_TEST); glutDisplayFunc(display);
    glutReshapeFunc(reshape); glutKeyboardFunc(key); glutMainLoop();
}

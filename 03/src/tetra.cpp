#include "geometry.hpp"
#include "window.hpp"
#include <map>
using XY=std::pair<double,double>;
const char* capture=nullptr;
bool labels=true;
void line(XY a,XY b) {
    glBegin(GL_LINES); glVertex2d(a.first,a.second);
    glVertex2d(b.first,b.second); glEnd();
}
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(.62f,.65f,.68f); glLineWidth(1);
    line({-2.7,0},{2.7,0}); line({0,-2.65},{0,1.65});
    text(-2.76,.08,"X"); text(.08,1.62,"Z"); text(.07,.08,"O");
    const char* titles[]={"Front (V)","Top (H)","Side (W)"};
    for(int v=0;v<3;++v) {
        std::array<XY,4> xy;
        std::map<XY,std::string> names;
        for(int i=0;i<4;++i) {
            Point q=applyMatrix(tetra[i],projection(v));
            xy[i]={-q[0],q[2]}; // Positive drawing x points left.
            auto& s=names[xy[i]];
            if(!s.empty()) s+="/";
            s+=char('A'+i);
        }
        glColor3f(.09f,.24f,.36f); glLineWidth(2);
        for(auto& e:edges) line(xy[e[0]],xy[e[1]]);
        glPointSize(6); glBegin(GL_POINTS);
        for(auto& entry:names) glVertex2d(entry.first.first,entry.first.second);
        glEnd();
        if(labels) for(auto& [p,s]:names)
            text(p.first+.055,p.second+(p.second==0?-.18:.065),s);
        glColor3f(.10f,.39f,.34f);
        text(v==2?1.05:-1.85,v==1?-2.42:1.39,titles[v]);
    }
    if(capture) frameFile(capture);
    glutSwapBuffers();
    if(capture) std::exit(0);
}
void resize(int w,int h) {
    w=std::max(w,1); h=std::max(h,1);
    glViewport(0,0,w,h);
    double unit=std::min(w/6.0,h/4.8);
    glMatrixMode(GL_PROJECTION); glLoadIdentity();
    glOrtho(-w/(2*unit),w/(2*unit),-.48-h/(2*unit),-.48+h/(2*unit),-1,1);
    glMatrixMode(GL_MODELVIEW); glLoadIdentity();
}
void key(unsigned char k,int,int) {
    if(k==27 || k=='q') std::exit(0);
    if(k=='l') labels=!labels;
    glutPostRedisplay();
}
int main(int argc,char** argv) {
    if(argc>1 && std::string(argv[1])=="--trace") {
        for(int v=0;v<3;++v) for(int i=0;i<4;++i) {
            auto p=applyMatrix(tetra[i],projection(v));
            std::cout<<"VHW"[v]<<" "<<char('A'+i)<<" "<<p[0]<<" "<<p[2]<<"\n";
        }
        return 0;
    }
    if(argc>=3 && std::string(argv[1])=="--capture") capture=argv[2];
    bool tall=argc==4 && std::string(argv[3])=="--tall";
    argc=1; glutInit(&argc,argv); glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGB);
    glutInitWindowSize(tall?540:900,tall?800:680);
    glutCreateWindow("T7.7 | Tetrahedron");
    glClearColor(1,1,1,1); glutReshapeFunc(resize);
    glutDisplayFunc(display); glutKeyboardFunc(key); glutMainLoop();
}

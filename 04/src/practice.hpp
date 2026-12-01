#pragma once
#include "gl.hpp"
#include <cstdio>
#include <cstring>
inline bool alternate=false,test=false;
void draw();
bool verify();
inline void setup(){
    glClearColor(.08,.12,.17,1);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_PROJECTION);glLoadIdentity();glOrtho(-1,1,-1,1,-1,1);
    glMatrixMode(GL_MODELVIEW);glLoadIdentity();
}
inline void display(){
    setup();draw();
    if(test){
        bool pass=verify()&&glGetError()==GL_NO_ERROR;
        printf("%s display and comparison\n",pass?"PASS":"FAIL");std::exit(pass?0:1);
    }
    glutSwapBuffers();
}
inline void keyboard(unsigned char k,int,int){
    if(k=='q'||k==27)std::exit(0);
    if(k==' '){alternate=!alternate;glutPostRedisplay();}
}
inline int practice(int argc,char **argv,const char *name){
    test=argc==2&&!strcmp(argv[1],"--check");int n=1;glutInit(&n,argv);
    glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGB|GLUT_DEPTH);glutInitWindowSize(420,420);
    glutCreateWindow(name);glutDisplayFunc(display);glutKeyboardFunc(keyboard);glutMainLoop();return 0;
}
inline int red(int x,int y){
    unsigned char p[4];glReadPixels(x,y,1,1,GL_RGBA,GL_UNSIGNED_BYTE,p);return p[0];
}

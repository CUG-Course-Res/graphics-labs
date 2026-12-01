#include "practice.hpp"
void draw(){
    if(alternate)glDisable(GL_DEPTH_TEST);else glEnable(GL_DEPTH_TEST);
    rgb(.9,.52,.2);glBegin(GL_TRIANGLES);glVertex3d(-.8,-.6,.5);
    glVertex3d(.8,-.6,.5);glVertex3d(0,.85,.5);glEnd();
    rgb(.12,.52,.66);glRectd(-.65,-.25,.65,.55);
}
bool verify(){
    int front=red(210,210);alternate=true;setup();draw();int last=red(210,210);
    printf("depth on/off red=%d/%d\n",front,last);return front>190&&last<50;
}
int main(int argc,char **argv){return practice(argc,argv,"Depth test");}

#include "practice.hpp"
void draw(){
    static GLuint texture=0;
    if(!texture){
        GLubyte tex[]={240,220,152, 60,132,155, 60,132,155, 240,220,152};
        glGenTextures(1,&texture);glBindTexture(GL_TEXTURE_2D,texture);glPixelStorei(GL_UNPACK_ALIGNMENT,1);
        glTexImage2D(GL_TEXTURE_2D,0,GL_RGB,2,2,0,GL_RGB,GL_UNSIGNED_BYTE,tex);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
    }
    glEnable(GL_LIGHTING);glEnable(GL_LIGHT0);glEnable(GL_COLOR_MATERIAL);
    GLfloat light[]={-.5f,.6f,1,0};glLightfv(GL_LIGHT0,GL_POSITION,light);
    glEnable(GL_TEXTURE_2D);rgb(1,1,1);glNormal3d(0,0,1);
    glBegin(GL_QUADS);
    for(int i=0;i<4;++i){
        int x=i==1||i==2,y=i>=2;glTexCoord2i(4*x,4*y);
        glVertex2d((2*x-1)*.84,(2*y-1)*.84);
    }glEnd();glDisable(GL_TEXTURE_2D);glDisable(GL_LIGHTING);
    if(!alternate){
        glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
        glColor4d(.96,.2,.18,.5);glRectd(-.48,-.46,.51,.48);glDisable(GL_BLEND);
    }
}
bool verify(){
    int mixed=red(200,210);alternate=true;setup();draw();int bg=red(200,210),other=red(235,210);
    printf("texture red=%d/%d; blended red=%d\n",bg,other,mixed);
    return abs(bg-other)>50&&abs(mixed-(bg+245)/2)<3;
}
int main(int argc,char **argv){return practice(argc,argv,"Light / texture / alpha");}

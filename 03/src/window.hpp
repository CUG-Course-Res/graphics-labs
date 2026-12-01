#pragma once
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <cstdlib>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
inline void text(double x,double y,const std::string& s) {
    glRasterPos2d(x,y);
    for(unsigned char c:s) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18,c);
}
inline void frameFile(const char* name) {
    GLint vp[4]; glGetIntegerv(GL_VIEWPORT,vp);
    const int w=vp[2],h=vp[3];
    std::vector<unsigned char> pixels(3*w*h);
    glPixelStorei(GL_PACK_ALIGNMENT,1); glReadBuffer(GL_BACK);
    glReadPixels(0,0,w,h,GL_RGB,GL_UNSIGNED_BYTE,pixels.data());
    std::ofstream out(name,std::ios::binary);
    out<<"P6\n"<<w<<" "<<h<<"\n255\n";
    for(int y=h-1;y>=0;--y)
        out.write((const char*)pixels.data()+3*y*w,3*w);
    out.close();
    if(!out || glGetError()!=GL_NO_ERROR) std::exit(2);
    std::cout<<"frame "<<w<<"x"<<h<<" -> "<<name<<std::endl;
}

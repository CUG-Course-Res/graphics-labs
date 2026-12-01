#pragma once
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <cmath>
#include <cstdlib>
inline void box(double x,double y,double z,double w,double h,double d){
    glPushMatrix(); glTranslated(x,y,z); glScaled(w,h,d);
    glutSolidCube(1); glPopMatrix();
}
inline void rgb(double r,double g,double b){glColor3d(r,g,b);}

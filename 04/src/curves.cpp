#include "practice.hpp"
#include "route.hpp"
const Cubic c={{-.85,-.5},{-.45,.95},{.48,-.85},{.85,.5}};
V hermite(double t){
    V m0=(c.b-c.a)*3,m1=(c.d-c.c)*3;double t2=t*t,t3=t2*t;
    return c.a*(2*t3-3*t2+1)+m0*(t3-2*t2+t)+c.d*(-2*t3+3*t2)+m1*(t3-t2);
}
void draw(){
    rgb(.38,.46,.51);glBegin(GL_LINE_STRIP);
    for(V p:{c.a,c.b,c.c,c.d})glVertex2d(p.x,p.z);
    glEnd();rgb(alternate?.4:1,.8,.34);glLineWidth(3);glBegin(GL_LINE_STRIP);
    for(int i=0;i<=160;++i){V p=alternate?hermite(i/160.):c.at(i/160.);glVertex2d(p.x,p.z);}
    glEnd();
}
bool verify(){
    double err=0;for(int i=0;i<=160;++i)err=std::max(err,len(hermite(i/160.)-c.at(i/160.)));
    printf("Hermite vs Bezier max error %.3g\n",err);return err<1e-12;
}
int main(int argc,char **argv){return practice(argc,argv,"Hermite / Bezier");}

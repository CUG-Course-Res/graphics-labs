#include "gl.hpp"
#include "route.hpp"
#include <chrono>
#include <cstdio>
#include <cstring>
#include <vector>

using Clock=std::chrono::steady_clock;
Route route;
Clock::time_point start;
double frozen=0; bool paused=false,beam=true,mist=true;
const char *capture=nullptr;
int width=1000,height=620;
double angle=0;
void surface(V p,double y,V normal,double ny){
    V d=p-tower;double dy=y-lampY,l=std::hypot(len(d),dy);
    double alignment=(d.x*cos(angle)+d.z*sin(angle)-.53*dy)/(l*std::hypot(1.,.53));
    double cone=std::clamp((alignment-cos(pi/10))/(1-cos(pi/10)),0.,1.);
    double diffuse=std::max(0.,-(d.x*normal.x+d.z*normal.z+dy*ny)/l);
    double k=beam?cone*(.32+.68*diffuse):0;
    GLfloat e[]={float(.56*k),float(.41*k),float(.20*k),1};
    glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION,e);
}
void unlitSpot(){GLfloat e[]={0,0,0,1};glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION,e);}
double now(){return paused?frozen:std::fmod(std::chrono::duration<double>(Clock::now()-start).count(),12.);}
void seek(double t){frozen=t;start=Clock::now()-std::chrono::duration_cast<Clock::duration>(std::chrono::duration<double>(t));}
void post(double x,double y,double z,double r,double top,double h){
    static GLUquadric *q=gluNewQuadric();
    glPushMatrix();glTranslated(x,y,z);glRotated(-90,1,0,0);
    gluCylinder(q,r,top,h,32,1);glTranslated(0,0,h);gluDisk(q,0,top,32,1);glPopMatrix();
}
void segment(V a,V b,double y,double w,double h){
    V d=b-a;glPushMatrix();glTranslated((a.x+b.x)/2,y,(a.z+b.z)/2);
    glRotated(-std::atan2(d.z,d.x)*180/pi,0,1,0);box(0,0,0,len(d),h,w);glPopMatrix();
}
void coast(){
    for(int k=0;k<2;++k){
        V a=wall[k],d=wall[k+1]-a;
        for(int j=0;j<15;++j){
            surface(a+d*((j+.5)/15.),.84,{0,0},1);
            double c=.36+.035*std::sin(j*11.3);
            rgb(c,.96*c,1.04*c);
            segment(a+d*(j/15.),a+d*((j+.99)/15.),.40,.86,.94);
            rgb(.62,.62,.60);segment(a+d*(j/15.),a+d*((j+.97)/15.),.89,.92,.1);
        }
    }
    unlitSpot();
    double x=tower.x,z=tower.z;
    rgb(.81,.76,.65);post(x,.92,z,.51,.36,1.85);
    rgb(.69,.22,.16);post(x,1.72,z,.455,.416,.47);
    rgb(.22,.29,.32);post(x,2.77,z,.57,.57,.13);
    rgb(.89,.79,.61);post(x,2.90,z,.34,.33,.64);
    rgb(.19,.26,.28);post(x,3.54,z,.49,.49,.10);
    rgb(1,.84,.39);post(x,3.64,z,.33,.33,.42);
    for(int i=0;i<8;++i){double a=i*pi/4;rgb(.28,.28,.26);post(x+.33*cos(a),3.64,z+.33*sin(a),.024,.024,.43);}
    rgb(.61,.20,.16);post(x,4.06,z,.49,.04,.34);
    for(V p: {V{1.55,4.5},V{6.55,4.5}}){
        rgb(.28,.39,.40);post(p.x,0,p.z,.23,.17,.90);
        rgb(.74,.73,.60);post(p.x,.90,p.z,.12,.12,.48);
        rgb(1,.81,.39);post(p.x,1.38,p.z,.16,.13,.22);
        rgb(.19,.27,.28);post(p.x,1.60,p.z,.18,.04,.12);
    }
}
void hull(Pose p){
    // Taper both ends, leaving the squared stern narrower than the beam.
    double x[]={-1.32,-.94,.40,.94,1.48};
    double w[]={.32,.51,.53,.41,.012};
    for(int i=0;i<4;++i){
        for(int side:{-1,1}){
            double dx=x[i+1]-x[i],dw=w[i+1]-w[i];
            V sideDir={-p.f.z*side,p.f.x*side};
            surface(p.p+p.f*((x[i]+x[i+1])*.5)+sideDir*((w[i]+w[i+1])*.5),.35,sideDir,0);
            glNormal3d(-dw,.18,side*dx);
            for(int band=0;band<3;++band){
                double y[]={.02,.26,.37,.55};
                if(band==0)rgb(.29,.12,.12);
                if(band==1)rgb(.85,.48,.21);
                if(band==2)rgb(.14,.35,.39);
                glBegin(GL_QUADS);
                for(auto ix:{i,i+1})glVertex3d(x[ix],y[band],side*w[ix]*(.75+.45*y[band]));
                for(auto ix:{i+1,i})glVertex3d(x[ix],y[band+1],side*w[ix]*(.75+.45*y[band+1]));
                glEnd();
            }
        }
        surface(p.p+p.f*((x[i]+x[i+1])*.5),.55,{0,0},1);
        rgb(.71,.63,.48);glNormal3d(0,1,0);glBegin(GL_QUADS);
        glVertex3d(x[i],.55,w[i]);glVertex3d(x[i+1],.55,w[i+1]);
        glVertex3d(x[i+1],.55,-w[i+1]);glVertex3d(x[i],.55,-w[i]);glEnd();
    }
    rgb(.16,.31,.34);box(-1.31,.31,0,.025,.46,.59);
    surface(p.p-p.f*.14,.87,{0,0},1);
    rgb(.85,.78,.64);box(-.14,.87,0,1.16,.64,.75);
    unlitSpot();
    glDisable(GL_LIGHTING);
    for(int s:{-1,1})for(int i=0;i<3;++i){
        rgb(1,.68,.23);
        box(-.52+.36*i,1.01,s*.379,.28,.22,.014);
    }
    rgb(1,.72,.32);
    box(.447,1.01,0,.018,.23,.57);
    glEnable(GL_LIGHTING);
    rgb(.23,.33,.34);box(-.14,1.22,0,1.34,.09,.89);
    rgb(.83,.73,.52);post(-.24,1.26,0,.034,.025,.55);
    rgb(.92,.42,.24);box(-.37,1.68,0,.23,.12,.02);
    rgb(.35,.29,.27);post(-.91,.55,0,.13,.12,.58);
}
void sky(){
    glDisable(GL_LIGHTING);glDisable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);glLoadIdentity();glMatrixMode(GL_MODELVIEW);glLoadIdentity();
    glBegin(GL_QUADS);rgb(.84,.58,.52);glVertex2d(-1,-1);glVertex2d(1,-1);
    glVertex2d(1,.57);glVertex2d(-1,.57);
    glVertex2d(-1,.57);glVertex2d(1,.57);
    rgb(.20,.33,.52);glVertex2d(1,1);glVertex2d(-1,1);glEnd();
}
void water(double t){
    glDisable(GL_LIGHTING);
    glBegin(GL_QUADS);rgb(.21,.36,.45);glVertex3d(-150,-.025,22);glVertex3d(150,-.025,22);
    rgb(.48,.53,.61);glVertex3d(150,-.025,-48);glVertex3d(-150,-.025,-48);glEnd();
    glBegin(GL_LINES);
    for(int i=0;i<850;++i){
        double x=std::fmod(i*13.713,44.)-22,z=std::fmod(i*8.271,34.)-23;
        double k=.5+.5*sin(i*71.3+t*1.6);rgb(.26+.07*k,.41+.055*k,.50+.035*k);
        glVertex3d(x,.001,z);glVertex3d(x+.06+.42*k,.001,z);
    }
    for(V p:{tower,V{1.55,4.5},V{6.55,4.5}})for(int j=0;j<14;++j){
        double f=j/14.,k=.05+.14*(1-f),x=p.x+.09*sin(2*t+j*2.5);
        rgb(.53-.21*f,.53-.13*f,.45+.03*f);
        glVertex3d(x-k,.008,p.z+.28+j*.10);glVertex3d(x+k,.008,p.z+.28+j*.10);
    }
    glEnd();
}
void lights(double t){
    glEnable(GL_LIGHTING);glEnable(GL_LIGHT0);
    GLfloat ambient[]={.43f,.49f,.58f,1},sun[]={.64f,.6f,.54f,1},dir[]={-4,7,5,0};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT,ambient);
    glLightfv(GL_LIGHT0,GL_DIFFUSE,sun);glLightfv(GL_LIGHT0,GL_POSITION,dir);
    angle=beamAngle(t);
}
void shaft(double t){
    if(!mist)return;
    double a=beamAngle(t),pitch=atan(.53),r=12*tan(18*pi/180);
    glPushMatrix();glTranslated(tower.x,lampY,tower.z);
    glRotated(-a*180/pi,0,1,0);glRotated(-pitch*180/pi,0,0,1);
    glDisable(GL_LIGHTING);glDepthMask(GL_FALSE);glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glBegin(GL_TRIANGLE_FAN);glColor4d(1,.87,.55,.17);glVertex3d(0,0,0);
    for(int i=0;i<=48;i++){double b=i*pi/24;glColor4d(1,.86,.56,.002);glVertex3d(12,r*cos(b),r*sin(b));}
    glEnd();glDisable(GL_BLEND);glDepthMask(GL_TRUE);glPopMatrix();
}
void frame(){
    double t=now();glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);sky();
    double aspect=double(width)/height;
    glMatrixMode(GL_PROJECTION);glLoadIdentity();
    gluPerspective(2*atan(tan(16*pi/180)*std::max(1.,1.61/aspect))*180/pi,aspect,.1,180);
    glMatrixMode(GL_MODELVIEW);glLoadIdentity();gluLookAt(1,6,20, .0,1.3,.0,0,1,0);
    glEnable(GL_DEPTH_TEST);water(t);lights(t);
    auto p=pose(route,t);
    auto boatMatrix=[&](){glTranslated(p.p.x,0,p.p.z);glRotated(-atan2(p.f.z,p.f.x)*180/pi,0,1,0);};
    coast();glPushMatrix();boatMatrix();
    hull(p);
    glDisable(GL_LIGHTING);glBegin(GL_LINES);rgb(.55,.65,.66);
    for(int side:{-1,1}){
        double k=1-distanceFraction(t);
        glVertex3d(-1.24,.015,side*.32);glVertex3d(-1.24-1.6*k,.015,side*(.32+.44*k));
    }glEnd();glPopMatrix();shaft(t);
    double fade=std::max(std::clamp((t-10.65)/.8,0.,1.),std::max(0.,1-t/.4));
    if(fade>0){
        glDisable(GL_DEPTH_TEST);glDisable(GL_LIGHTING);glMatrixMode(GL_PROJECTION);glLoadIdentity();
        glMatrixMode(GL_MODELVIEW);glLoadIdentity();glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
        glColor4d(.10,.16,.22,fade);glRectd(-1,-1,1,1);glDisable(GL_BLEND);
    }
    if(capture){
        std::vector<unsigned char> pixels(width*height*3);
        glReadBuffer(GL_BACK);glPixelStorei(GL_PACK_ALIGNMENT,1);
        glReadPixels(0,0,width,height,GL_RGB,GL_UNSIGNED_BYTE,pixels.data());
        auto f=fopen(capture,"wb");if(!f)std::exit(2);
        fprintf(f,"P6\n%d %d\n255\n",width,height);
        for(int y=height-1;y>=0;--y)fwrite(&pixels[y*width*3],3,width,f);
        fclose(f);std::exit(glGetError()==GL_NO_ERROR?0:3);
    }
    glutSwapBuffers();
}
void resize(int w,int h){width=w;height=std::max(1,h);glViewport(0,0,w,h);}
void key(unsigned char c,int,int){
    if(c==' '){double t=now();paused=!paused;seek(t);}
    if(c=='r'){paused=false;seek(0);}
    if(c>='1'&&c<='3'){paused=true;seek(c=='1'?.65:c=='2'?4.8:9.6);}
    if(c==27||c=='q')std::exit(0);
    glutPostRedisplay();
}
void tick(int){glutPostRedisplay();glutTimerFunc(16,tick,0);}
void windowTest(int step){
    auto check=[](bool ok){if(!ok)std::exit(4);};
    if(step==0){check(now()>0);key(' ',0,0);check(paused);frozen=2;}
    if(step==1){check(now()==2);key(' ',0,0);check(!paused);}
    if(step==2){
        check(now()>2);key('2',0,0);check(now()==4.8);
        key('r',0,0);check(!paused&&now()<.1);glutReshapeWindow(540,760);
    }
    if(step==3){
        check(width==540&&height==760);frame();check(glGetError()==GL_NO_ERROR);
        puts("PASS window clock, pause/resume, seek, replay, live resize 540x760, exit callback");
        key('q',0,0);
    }
    glutTimerFunc(200,windowTest,step+1);
}
int main(int argc,char **argv){
    bool test=false;
    for(int i=1;i<argc;i++){
        if(!strcmp(argv[i],"--time")&&i+1<argc){paused=true;frozen=atof(argv[++i]);}
        else if(!strcmp(argv[i],"--capture")&&i+1<argc)capture=argv[++i];
        else if(!strcmp(argv[i],"--no-light"))beam=false;
        else if(!strcmp(argv[i],"--no-shaft"))mist=false;
        else if(!strcmp(argv[i],"--portrait")){width=540;height=760;}
        else if(!strcmp(argv[i],"--test-window"))test=true;
        else return 2;
    }
    int ac=1;glutInit(&ac,argv);glutInitDisplayMode(GLUT_RGB|GLUT_DOUBLE|GLUT_DEPTH|GLUT_MULTISAMPLE);
    glutInitWindowSize(width,height);glutCreateWindow("Breakwater Light");
    glEnable(GL_NORMALIZE);glEnable(GL_COLOR_MATERIAL);
    glutDisplayFunc(frame);glutReshapeFunc(resize);glutKeyboardFunc(key);
    glutTimerFunc(0,tick,0);if(test)glutTimerFunc(150,windowTest,0);
    start=Clock::now();glutMainLoop();
}

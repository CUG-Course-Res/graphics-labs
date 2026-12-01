// Included before the original teaching example (converted to UTF-8 at build time).
#include "window.hpp"
#include <cstring>
inline void exampleSwap() {
    static int frame=0;
    if(const char* stem=std::getenv("CG03_CAPTURE")) {
        if(frame==5 || frame==7)
            frameFile((std::string(stem)+std::to_string(frame-5)+".ppm").c_str());
        if(frame++==7) std::exit(0);
    }
    glutSwapBuffers();
}
#define glutSwapBuffers exampleSwap

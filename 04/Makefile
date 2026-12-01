CXX := clang++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Wpedantic
ifeq ($(shell uname -s),Darwin)
CPPFLAGS += -DGL_SILENCE_DEPRECATION -Wno-deprecated-declarations
GL := -framework OpenGL -framework GLUT
else
GL := -lglut -lGLU -lGL
endif
all: build/harbor
build/%: src/%.cpp $(wildcard src/*.hpp) Makefile
	@mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< -o $@ $(GL)
run: build/harbor
	./build/harbor
clean:
	rm -rf build
.PHONY: all run clean

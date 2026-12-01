CXX := c++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2
ifeq ($(shell uname -s),Darwin)
GL := -framework OpenGL -framework GLUT
CXXFLAGS += -DGL_SILENCE_DEPRECATION
else
GL := -lglut -lGLU -lGL
endif
BIN := build
ASSETS := docs/report/assets
STEM := 191242-20241003223-孙泽龙
.PHONY: all run cube view model check trace evidence report package verify-package clean
all: $(BIN)/tetra $(BIN)/cube $(BIN)/example1 $(BIN)/example2
$(BIN):
	mkdir -p $@
$(BIN)/tetra $(BIN)/cube: $(BIN)/%: src/%.cpp src/geometry.hpp src/window.hpp | $(BIN)
	$(CXX) $(CXXFLAGS) $< $(GL) -o $@
$(BIN)/check: src/check.cpp src/geometry.hpp | $(BIN)
	$(CXX) $(CXXFLAGS) $< -o $@
$(BIN)/example%.cpp: docs/assignment/CG03_%.cpp | $(BIN)
	iconv -f GB18030 -t UTF-8 $< | sed -E '/^#include <(gl\/glut.h|Windows.h)>/d' > $@
$(BIN)/example%: $(BIN)/example%.cpp src/example.hpp src/window.hpp
	$(CXX) $(CXXFLAGS) -Wno-unused-parameter -include src/example.hpp $< $(GL) -o $@
run: $(BIN)/tetra
	./$<
cube: $(BIN)/cube
	./$<
view: $(BIN)/example1
	./$<
model: $(BIN)/example2
	./$<
trace: $(BIN)/tetra
	./$< --trace
check: $(BIN)/check
	./$<
evidence: all check
	./build/tetra --trace > results/coordinates.txt
	./build/tetra --capture build/views.ppm
	./build/tetra --capture build/tall.ppm --tall
	./build/cube --capture build/cube0.ppm 0
	./build/cube --capture build/cube1.ppm trshm
	CG03_CAPTURE=build/view ./build/example1
	CG03_CAPTURE=build/model ./build/example2
	python3 docs/frames.py
report: docs/report/report.pdf
docs/report/report.pdf: docs/report/report.tex $(wildcard $(ASSETS)/*.png) src/tetra.cpp src/geometry.hpp src/window.hpp Makefile
	mkdir -p build/report
	cd docs/report && latexmk -xelatex -interaction=nonstopmode -halt-on-error -outdir=../../build/report report.tex
	cp build/report/report.pdf $@
package: report
	python3 docs/package.py
verify-package:
	mkdir -p build
	python3 docs/package.py --verify
clean:
	rm -rf build

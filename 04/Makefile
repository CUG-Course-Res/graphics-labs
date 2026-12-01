CXX := clang++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Wpedantic
ifeq ($(shell uname -s),Darwin)
CPPFLAGS += -DGL_SILENCE_DEPRECATION -Wno-deprecated-declarations
GL := -framework OpenGL -framework GLUT
else
GL := -lglut -lGLU -lGL
endif
PRACTICES := curves depth material evaluator
all: build/harbor $(addprefix build/,$(PRACTICES))
build/%: src/%.cpp $(wildcard src/*.hpp) Makefile
	@mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< -o $@ $(GL)
run: build/harbor
	./build/harbor
check: build/verify
	./build/verify
check-window: build/harbor
	./build/harbor --test-window
	python3 docs/light_check.py
evidence: build/harbor
	@mkdir -p docs/report/assets
	@for item in early:.65 sweep:4.8 port:9.6; do \
		n=$${item%:*}; t=$${item#*:}; \
		./build/harbor --time $$t --capture build/$$n.ppm && \
		sips -s format png build/$$n.ppm --out docs/report/assets/$$n.png || exit 1; done
clean:
	rm -rf build
practice-check: $(addprefix build/,$(PRACTICES))
	@for n in $(PRACTICES); do echo $$n; ./build/$$n --check || exit 1; done
$(PRACTICES): %: build/%
	./build/$@
.PHONY: all run clean check evidence
report:
	@mkdir -p build/report
	@cd docs/report && for pass in 1 2 3; do \
		xelatex -halt-on-error -interaction=batchmode -output-directory=../../build/report report.tex || exit 1; done
	cp build/report/report.pdf docs/report/report.pdf
package: report
	python3 docs/package.py
verify-package:
	python3 docs/package.py --verify
.PHONY: report package verify-package practice-check check-window $(PRACTICES)

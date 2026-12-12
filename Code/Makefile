# make test             run every test
# make test NAME=Trie   run one test
# make demo             run the demo

CXX ?= c++
CXXFLAGS ?= -std=c++17 -O2 -pthread

NAME ?= *
TESTS = $(wildcard */$(NAME)_test.cpp)
BINS = $(addprefix build/,$(notdir $(TESTS:.cpp=)))

test: $(BINS)
	@for b in $(BINS); do echo "$$(basename $$b): $$(./$$b | grep -c @@PASS) passed, $$(./$$b | grep -c @@FAIL) failed"; done

build/%_test: $(wildcard */*.hpp) academy_test.hpp
	@mkdir -p build
	@$(CXX) $(CXXFLAGS) -I. $(wildcard */$*_test.cpp) -o $@

demo:
	@mkdir -p build
	@$(CXX) $(CXXFLAGS) demo/main.cpp -o build/demo && ./build/demo

clean:
	rm -rf build

.PHONY: test demo clean

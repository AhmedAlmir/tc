CXX ?= g++
CXXFLAGS ?= -std=c++17 -O3 -march=native -Wall -Wextra
HDR = $(wildcard src/*.hpp)

all: graphstats test_correctness benchmark

graphstats: src/main.cpp $(HDR)
	$(CXX) $(CXXFLAGS) -o $@ $<

test_correctness: tests/test_correctness.cpp $(HDR)
	$(CXX) $(CXXFLAGS) -o $@ $<

benchmark: src/benchmark.cpp $(HDR)
	$(CXX) $(CXXFLAGS) -o $@ $<

test: test_correctness
	./test_correctness

clean:
	rm -f graphstats test_correctness benchmark

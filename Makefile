CXX ?= g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -O2
.PHONY: all test clean
all: campusnav
campusnav: main.cpp graph.cpp graph.hpp
	$(CXX) $(CXXFLAGS) main.cpp graph.cpp -o campusnav
tests: tests.cpp graph.cpp graph.hpp
	$(CXX) $(CXXFLAGS) tests.cpp graph.cpp -o tests
test: tests
	./tests
clean:
	rm -f campusnav tests campusnav.exe tests.exe

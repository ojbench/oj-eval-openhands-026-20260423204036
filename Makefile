CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall

code: test.cpp calc.h visitor.h
	$(CXX) $(CXXFLAGS) -o code test.cpp

clean:
	rm -f code

.PHONY: clean

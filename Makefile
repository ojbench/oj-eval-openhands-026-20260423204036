CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall

code: calculator.cpp
	$(CXX) $(CXXFLAGS) -o code calculator.cpp

clean:
	rm -f code

.PHONY: clean

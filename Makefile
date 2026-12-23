CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2

.PHONY: all clean run

all: demo

demo: main.cpp
	$(CXX) $(CXXFLAGS) main.cpp -o demo

run: demo
	./demo

clean:
	rm -f demo

CXX = g++
CXXFLAGS = -g -Wall -std=c++17

# Every .cpp file except the two that contain main() is shared by both programs.
SHARED_SRCS = $(filter-out main.cpp tests.cpp, $(wildcard *.cpp))
HEADERS = $(wildcard *.h)

all: mainexe testexe

mainexe: main.cpp $(SHARED_SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) main.cpp $(SHARED_SRCS) -o mainexe

testexe: tests.cpp $(SHARED_SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) tests.cpp $(SHARED_SRCS) -o testexe

run: mainexe
	./mainexe

test: testexe
	./testexe

clean:
	rm -rf mainexe testexe *.dSYM

.PHONY: all run test clean

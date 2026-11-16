CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g

# .cpp files used by both the REPL and the tests (for example city.cpp).
COMMON_SRCS =

# Every header file, so a change to any of them triggers a rebuild.
HEADERS = timer.h

.PHONY: all run test clean

all: mainexe testexe

mainexe: main.cpp $(COMMON_SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) -o $@ main.cpp $(COMMON_SRCS)

testexe: tests.cpp $(COMMON_SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) -o $@ tests.cpp $(COMMON_SRCS)

run: mainexe
	./mainexe

test: testexe
	./testexe

clean:
	rm -f mainexe testexe

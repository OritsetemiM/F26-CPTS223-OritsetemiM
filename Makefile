SOURCE = $(wildcard *.cpp)

main:
	g++ -std=c++11 -Wall -g $(SOURCE) -o main

clean:
	rm -f main
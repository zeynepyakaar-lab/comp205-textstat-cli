CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

all: textstat

textstat: main.o textstat.o
	$(CXX) $(CXXFLAGS) -o textstat main.o textstat.o

main.o: main.cpp textstat.h
	$(CXX) $(CXXFLAGS) -c main.cpp

textstat.o: textstat.cpp textstat.h
	$(CXX) $(CXXFLAGS) -c textstat.cpp

clean:
	rm -f *.o textstat

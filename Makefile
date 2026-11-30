CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra

SOURCES = Person.cpp GroupSubstitution.cpp Vigenere.cpp Playfair.cpp DiffieHellman.cpp
HEADERS = Person.h GroupSubstitution.h Vigenere.h Playfair.h DiffieHellman.h

.PHONY: all run test clean

all: messenger

messenger: main.cpp $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) main.cpp $(SOURCES) -o messenger

run: messenger
	./messenger

tests: tests.cpp $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) tests.cpp $(SOURCES) -o tests

test: tests
	./tests

clean:
	rm -f messenger tests
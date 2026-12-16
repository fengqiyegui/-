CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -O2

.PHONY: all test run clean

all: studyroom extension_vector

studyroom: main.cpp study_session.h
	$(CXX) $(CXXFLAGS) main.cpp -o $@

extension_vector: extension_vector.cpp study_session.h
	$(CXX) $(CXXFLAGS) extension_vector.cpp -o $@

run: studyroom
	./studyroom

test: studyroom extension_vector
	./studyroom --test
	./extension_vector

clean:
	rm -f studyroom extension_vector

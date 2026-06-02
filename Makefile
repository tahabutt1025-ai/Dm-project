CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

# Main program
main: ProjectCode.cpp sorting_algorithms.cpp sorting_algorithms.h
	$(CXX) $(CXXFLAGS) -o sorting_visualizer ProjectCode.cpp sorting_algorithms.cpp

# Unit tests
test: tests/test_sorting.cpp sorting_algorithms.cpp sorting_algorithms.h
	$(CXX) $(CXXFLAGS) -o run_tests tests/test_sorting.cpp sorting_algorithms.cpp -lgtest -lgtest_main -pthread
	./run_tests

clean:
	rm -f sorting_visualizer run_tests

.PHONY: test clean

# Compiler and Flags
CXX      = c++
CXXFLAGS = -Wall -Wextra -Wpedantic -g -std=c++17 -Iinclude

# Sources and Output
SRC = $(wildcard src/*.cpp)
OUT = witchertracker

# Default target
default: build

# Build target
build:
	$(CXX) $(CXXFLAGS) -o $(OUT) $(SRC)

# Run program interactively
run: build
	./$(OUT)

# Grade with input/output test cases (don't touch this)
grade: build
	python3 test/grader.py ./$(OUT) test-cases

# Clean build output (don't remove grading files)
clean:
	rm -f $(OUT) *.o


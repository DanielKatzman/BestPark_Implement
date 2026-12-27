CXX := /usr/bin/clang++
CXXFLAGS := -std=c++17 -g -Wall -Wextra -MMD -MP
SOURCES := $(wildcard *.cpp)
OBJECTS := $(SOURCES:%.cpp=build/%.o)
TARGET := build/BestPark

.PHONY: all compile run
all: $(TARGET)

compile: $(OBJECTS)

$(TARGET): $(OBJECTS) Makefile
	$(CXX) $(OBJECTS) -o $@

build/%.o: %.cpp Makefile
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: all
	./$(TARGET)

-include $(OBJECTS:.o=.d)

\
# Simple Makefile to build monitor
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -I.
LDFLAGS = -lncurses

SOURCES = main.cpp system.cpp linux_parser.cpp processor.cpp process.cpp ncurses_display.cpp format.cpp
OBJECTS = $(SOURCES:.cpp=.o)
TARGET = monitor

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJECTS) $(TARGET)

.PHONY: all clean

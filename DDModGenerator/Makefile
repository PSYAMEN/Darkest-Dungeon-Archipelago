
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++23

TARGET = main
SOURCES = src/main.cpp src/ModGenerator.cpp
OBJECTS = $(SOURCES:.cpp=.o)
HEADERS = src/ModGenerator.hpp

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: all clean

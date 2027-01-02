CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++23
LDFLAGS = -LAPCpp/build -Wl,-rpath,'$$ORIGIN/APCpp/build'
LDLIBS = -lAPCpp -lssl -lcrypto -lz -pthread

TARGET = main
APLIB = APCpp/build/libAPCpp.so
SOURCES = src/main.cpp src/ModGenerator.cpp src/SaveModifier.cpp src/Client.cpp
OBJECTS = $(SOURCES:.cpp=.o)
HEADERS = src/ModGenerator.hpp src/SaveModifier.hpp src/Client.hpp APCpp/Archipelago.h

all: $(TARGET)

$(TARGET): $(OBJECTS) $(APLIB)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJECTS) $(LDFLAGS) $(LDLIBS)

# builds APCpp only when the library is missing
$(APLIB):
	cmake -S APCpp -B APCpp/build
	cmake --build APCpp/build

%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: all clean
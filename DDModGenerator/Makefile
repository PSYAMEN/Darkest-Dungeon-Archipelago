CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++23
CPPFLAGS = -DASIO_STANDALONE -DAP_NO_SCHEMA \
	-isystem third_party/apclientpp \
	-isystem third_party/wswrap/include \
	-isystem third_party/json/include \
	-isystem third_party/websocketpp \
	-isystem third_party/asio/asio/include
LDLIBS = -lssl -lcrypto -lz -pthread

TARGET = main
SOURCES = src/main.cpp src/ModGenerator.cpp src/Client.cpp src/SaveModifier.cpp
OBJECTS = $(SOURCES:.cpp=.o)
HEADERS = src/ModGenerator.hpp src/Client.hpp src/SaveModifier.hpp

all: $(TARGET)

# websocketpp 0.8.2 does not build as C++23
src/Client.o: CXXFLAGS = -Wall -Wextra -std=c++17

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS) $(LDLIBS)

%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: all clean
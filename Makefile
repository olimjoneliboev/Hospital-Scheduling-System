
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude

TARGET = build/hospital
SOURCES = $(wildcard src/*.cpp)
HEADERS = $(wildcard include/*.h)

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS) | directories
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

directories:
	mkdir -p build data

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
SOURCES = main.cpp Geometry.cpp
TARGET = geometry

ifeq ($(OS),Windows_NT)
TARGET := $(TARGET).exe
endif

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SOURCES) Geometry.h
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $@

run: $(TARGET)
	./$(TARGET)

clean:
ifeq ($(OS),Windows_NT)
	cmd /C "if exist $(TARGET) del /Q $(TARGET)"
else
	rm -f $(TARGET)
endif

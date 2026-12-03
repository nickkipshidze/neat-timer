CXX = clang++
CXXFLAGS = -std=c++23 -Wall -Wextra
LDLIBS = -lSDL3 -lSDL3_image -lSDL3_ttf

TARGET = main
SRC = $(wildcard ./src/*.cpp)

.PHONY: run clean

$(TARGET): $(SRC)
	mkdir -p ./build/
	$(CXX) $(CXXFLAGS) $(SRC) -o ./build/$(TARGET) $(LDLIBS)

run: $(TARGET)
	./build/$(TARGET)

clean:
	rm ./build/*

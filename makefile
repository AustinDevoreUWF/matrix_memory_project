CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O0
TARGET = matrix
SRC = matrix.cpp

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
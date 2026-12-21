CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra
TARGET = california
SRC = src/main.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run-small: $(TARGET)
	./$(TARGET) data/roadNet-CA.txt 10000

run-scale: $(TARGET)
	./$(TARGET) data/roadNet-CA.txt 1000
	./$(TARGET) data/roadNet-CA.txt 10000
	./$(TARGET) data/roadNet-CA.txt 100000
	./$(TARGET) data/roadNet-CA.txt 1000000

clean:
	rm -f $(TARGET) $(TARGET).exe
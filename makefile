CXX = g++
CXXFLAGS = -Wall -std=c++17
TARGET = matrix_ops
SRC = matrix_ops.cpp

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
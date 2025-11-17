CXX = clang++
CXXFLAGS = -std=c++11 -Wall
BUILD_DIR = build
TARGET = app
OBJS = $(BUILD_DIR)/main.o $(BUILD_DIR)/add.o

all: $(TARGET) run

$(TARGET): $(BUILD_DIR) $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET)

$(BUILD_DIR)/main.o: main.cpp add.h
	$(CXX) $(CXXFLAGS) -c main.cpp -o $(BUILD_DIR)/main.o

$(BUILD_DIR)/add.o: add.cpp add.h
	$(CXX) $(CXXFLAGS) -c add.cpp -o $(BUILD_DIR)/add.o

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

.PHONY: all run clean
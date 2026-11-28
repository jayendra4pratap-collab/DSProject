CXX = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude -O2

SRC_DIR = src
INC_DIR = include
OBJ_DIR = obj
BIN_DIR = bin
TEST_DIR = test

SRCS = $(SRC_DIR)/FoodItem.cpp \
       $(SRC_DIR)/User.cpp \
       $(SRC_DIR)/MealLog.cpp \
       $(SRC_DIR)/FoodDatabase.cpp \
       $(SRC_DIR)/Utils.cpp \
       $(SRC_DIR)/MealActionStack.cpp \
       $(SRC_DIR)/MealReminderQueue.cpp \
       $(SRC_DIR)/FoodHashTable.cpp \
       $(SRC_DIR)/FoodBST.cpp \
       $(SRC_DIR)/FoodHeap.cpp

OBJS = $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SRCS))

TARGET = $(BIN_DIR)/diet_tracker
TEST_TARGET = $(BIN_DIR)/test_runner

.PHONY: all clean run test

all: $(TARGET)

$(TARGET): $(OBJ_DIR)/main.o $(OBJS) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(TEST_TARGET): $(OBJ_DIR)/test_runner.o $(OBJS) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/main.o: $(SRC_DIR)/main.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/test_runner.o: $(TEST_DIR)/test_runner.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

run: $(TARGET)
	./$(TARGET)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

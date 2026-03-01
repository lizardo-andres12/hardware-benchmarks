CXX = g++
CXX_FLAGS = -std=c++20 -Wall -Wextra -I./lib/benchmark/include/
LDFLAGS = -lbenchmark -lbenchmark_main -lpthread -L./lib/benchmark/build/src/

SRC_DIR = ./src
SRC_FILE = mem_latency.cpp
BUILD_DIR = ./build

TARGET_O3 = bench_O3
TARGET_O2 = bench_O2
TARGET_O0 = bench_O0

.PHONY: all clean run

all: $(TARGET_O3) $(TARGET_O2) $(TARGET_O0)

$(TARGET_O3): $(SRC)
	$(CXX) $(CXX_FLAGS) -O3 $(SRC_DIR)/$(SRC_FILE) -o $(BUILD_DIR)/$(TARGET_O3) $(LDFLAGS)

$(TARGET_O2): $(SRC)
	$(CXX) $(CXX_FLAGS) -O2 $(SRC_DIR)/$(SRC_FILE) -o $(BUILD_DIR)/$(TARGET_O2) $(LDFLAGS)

$(TARGET_O0): $(SRC)
	$(CXX) $(CXX_FLAGS) -O0 $(SRC_DIR)/$(SRC_FILE) -o $(BUILD_DIR)/$(TARGET_O0) $(LDFLAGS)

run: $(TARGET_O0)
	$(BUILD_DIR)/$(TARGET_O0)

clean:
	rm -rf $(BUILD_DIR)/*


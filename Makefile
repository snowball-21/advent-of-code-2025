CXX := g++
CXXFLAGS := -std=c++17 -O2
BUILD_DIR := build

SRCS := $(sort $(wildcard day*/part*.cpp))
BINS := $(patsubst %.cpp,$(BUILD_DIR)/%,$(SRCS))

.PHONY: all run clean

all: $(BINS)

$(BUILD_DIR)/%: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $< -o $@

run: all
	python3 runner.py

clean:
	rm -rf $(BUILD_DIR)

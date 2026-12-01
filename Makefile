BUILD_DIR := build
SRC := $(wildcard *.cpp)
OBJ := $(patsubst %.cpp, $(BUILD_DIR)/%.o, $(SRC))
TARGETS := $(patsubst %.cpp, $(BUILD_DIR)/%, $(SRC))

all: $(TARGETS)

$(BUILD_DIR)/%: $(BUILD_DIR)/%.o
	g++ -o $@ $<

$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(BUILD_DIR)
	g++ -c $< -o $@

.SECONDARY: $(OBJ)

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean


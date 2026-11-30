BUILD_DIR ?= build
MAKEFLAGS += --no-print-directory

.PHONY: all configure build run clean rebuild format

all: build

configure:
	cmake -S . -B $(BUILD_DIR)

# configure and compile
build: configure
	cmake --build $(BUILD_DIR)

# build and launch
run: build
	./$(BUILD_DIR)/exiftoolgui

# remove compiled outputs
clean:
	cmake --build $(BUILD_DIR) --target clean

# clean then compile
rebuild:
	cmake --build $(BUILD_DIR) --target clean
	cmake --build $(BUILD_DIR)

# format all C++ source files
format:
	clang-format -i $$(find src -type f \( -name '*.cpp' -o -name '*.hpp' -o -name '*.c' -o -name '*.h' \))

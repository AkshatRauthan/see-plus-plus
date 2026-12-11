
CC := clang

CFLAGS := -std=c11 -Wall -Wextra -Wpedantic \
          -Wconversion -Wshadow -g

SAN_FLAGS := -fsanitize=address,undefined \
             -fno-sanitize-recover=undefined \
             -O0 -g -fno-omit-frame-pointer

BUILD_DIR := build
SAN_DIR := $(BUILD_DIR)/san

SHELL := /bin/bash
.SHELLFLAGS := -eu -o pipefail -c

.PHONY: all build run san test clean

all: build

# Build every C source file independently.
# Null-delimited filenames safely handle spaces.
build:
	@mkdir -p "$(BUILD_DIR)"
	@count=0; \
	while IFS= read -r -d '' file; do \
		output="$(BUILD_DIR)/$${file#./}"; \
		output="$${output%.c}"; \
		echo "Building: $$file"; \
		$(CC) $(CFLAGS) "$$file" -o "$$output"; \
		count=$$((count + 1)); \
	done < <(find . -maxdepth 1 -type f -name '*.c' -print0); \
	echo "Built $$count exercise(s)."

# Build all exercises and execute one selected exercise.
# Usage: make run FILE="1. Function Pointer Fundamentals.c"
run: build
	@test -n "$(FILE)" || { \
		echo 'Usage: make run FILE="filename.c"'; \
		exit 1; \
	}
	@test -f "$(FILE)" || { \
		echo "Source file not found: $(FILE)"; \
		exit 1; \
	}
	@output="$(BUILD_DIR)/$(FILE)"; \
	output="$${output%.c}"; \
	test -x "$$output" || { \
		echo "Executable not found: $$output"; \
		exit 1; \
	}; \
	echo "Running: $(FILE)"; \
	"$$output"

# Compile and execute one selected exercise with sanitizers.
# Usage: make san FILE="10. Function Pointers and Structures.c"
san:
	@test -n "$(FILE)" || { \
		echo 'Usage: make san FILE="filename.c"'; \
		exit 1; \
	}
	@test -f "$(FILE)" || { \
		echo "Source file not found: $(FILE)"; \
		exit 1; \
	}
	@mkdir -p "$(SAN_DIR)"
	@output="$(SAN_DIR)/$(FILE)"; \
	output="$${output%.c}"; \
	echo "Building with sanitizers: $(FILE)"; \
	$(CC) $(CFLAGS) $(SAN_FLAGS) "$(FILE)" -o "$$output"; \
	echo "Running with sanitizers: $(FILE)"; \
	"$$output"

# Execute every successfully compiled exercise.
test: build
	@count=0; \
	while IFS= read -r -d '' executable; do \
		echo ""; \
		echo "Running: $$executable"; \
		"$$executable"; \
		count=$$((count + 1)); \
	done < <(find "$(BUILD_DIR)" -maxdepth 1 -type f -executable -print0); \
	echo ""; \
	echo "Executed $$count exercise(s)."

# Remove all generated binaries.
clean:
	rm -rf "$(BUILD_DIR)"

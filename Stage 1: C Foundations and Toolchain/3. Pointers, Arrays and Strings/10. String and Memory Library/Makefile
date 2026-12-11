
# Compiler
CC := clang

# Compiler flags
CFLAGS := -std=c11 -Wall -Wextra -Wpedantic \
          -Wconversion -Wshadow -g

# Sanitizer flags
SANFLAGS := -O0 -g -fno-omit-frame-pointer \
            -fsanitize=address,undefined \
            -fno-sanitize-recover=undefined

# Build directory
BUILD_DIR := build

# Shell with null-delimited find support
SHELL := /bin/bash

# Source files are discovered automatically.
# Filenames containing spaces are supported.

.PHONY: all build run san test clean check-file

# Default target
all: build

# Build every numbered C exercise.
build:
	@mkdir -p "$(BUILD_DIR)"
	@set -e; \
	find . -maxdepth 1 -type f -name '[0-9]*.c' -print0 | \
	while IFS= read -r -d '' source; do \
		name="$$(basename "$$source" .c)"; \
		echo "Compiling: $$source"; \
		$(CC) $(CFLAGS) -MMD -MP \
			-MF "$(BUILD_DIR)/$$name.d" \
			"$$source" \
			-o "$(BUILD_DIR)/$$name"; \
	done
	@echo "All exercises compiled successfully."

# Ensure FILE was provided and exists.
check-file:
	@if [[ -z "$(FILE)" ]]; then \
		echo 'Usage: make run FILE="filename.c"'; \
		echo '   or: make san FILE="filename.c"'; \
		exit 1; \
	fi
	@if [[ ! -f "$(FILE)" ]]; then \
		echo "Source file not found: $(FILE)"; \
		exit 1; \
	fi

# Build everything and run one selected exercise.
run: build check-file
	@name="$${FILE%.c}"; \
	if [[ ! -x "$(BUILD_DIR)/$$name" ]]; then \
		echo "Executable not found: $$name"; \
		exit 1; \
	fi; \
	echo "Running: $$name"; \
	"./$(BUILD_DIR)/$$name"

# Compile and run one selected exercise with sanitizers.
san: check-file
	@mkdir -p "$(BUILD_DIR)"
	@name="$${FILE%.c}"; \
	echo "Building with AddressSanitizer and UBSan: $(FILE)"; \
	$(CC) $(CFLAGS) $(SANFLAGS) \
		"$(FILE)" \
		-o "$(BUILD_DIR)/$$name" && \
	"./$(BUILD_DIR)/$$name"

# Compile all exercises as a build verification.
test: build
	@echo "Compilation checks passed."

# Remove generated executables and dependency files.
clean:
	rm -rf "$(BUILD_DIR)"


SHELL := /bin/bash

CC := clang

CFLAGS := -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -g
SANFLAGS := -fsanitize=address,undefined -fno-sanitize-recover=undefined

BUILD_DIR := build
SAN_DIR := $(BUILD_DIR)/san

# Final integrated application.
MAIN_SOURCE := 12. Wordfreq Integration.c
MAIN_EXECUTABLE := $(BUILD_DIR)/12-Wordfreq-Integration

# Edge-case test exercise.
TEST_SOURCE := 11. Error Handling and Edge Cases.c
TEST_EXECUTABLE := $(BUILD_DIR)/11-Error-Handling-and-Edge-Cases

.PHONY: all build run san test clean list

all: build

# Compile every C exercise independently.
build:
	@mkdir -p "$(BUILD_DIR)"
	@set -e; \
	while IFS= read -r -d '' source; do \
		filename="$$(basename "$${source%.c}")"; \
		output="$$(printf '%s' "$$filename" | sed 's/[^A-Za-z0-9_-]/-/g')"; \
		echo "Compiling: $$source"; \
		$(CC) $(CFLAGS) "$$source" -o "$(BUILD_DIR)/$$output"; \
	done < <(find . -maxdepth 1 -type f -name '*.c' -print0 | sort -z)
	@echo "All exercises compiled successfully."

# Run the integrated Wordfreq application.
run: build
	@"$(MAIN_EXECUTABLE)" $(ARGS)

# Build every exercise with AddressSanitizer and UBSan.
san:
	@mkdir -p "$(SAN_DIR)"
	@set -e; \
	while IFS= read -r -d '' source; do \
		filename="$$(basename "$${source%.c}")"; \
		output="$$(printf '%s' "$$filename" | sed 's/[^A-Za-z0-9_-]/-/g')"; \
		echo "Sanitizing: $$source"; \
		$(CC) $(CFLAGS) $(SANFLAGS) "$$source" -o "$(SAN_DIR)/$$output"; \
	done < <(find . -maxdepth 1 -type f -name '*.c' -print0 | sort -z)
	@echo "All sanitizer builds completed."

# Run the edge-case test suite.
test: build
	@"$(TEST_EXECUTABLE)" --test

# Display all source files.
list:
	@find . -maxdepth 1 -type f -name '*.c' -print | sort

# Remove generated executables and build artifacts.
clean:
	rm -rf "$(BUILD_DIR)"
	@echo "Build directory removed."

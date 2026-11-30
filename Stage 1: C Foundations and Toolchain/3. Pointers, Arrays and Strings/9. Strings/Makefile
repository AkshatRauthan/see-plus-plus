
CC = clang

CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow \
        -g -O0

SAN_FLAGS = -fsanitize=address,undefined \
            -fno-sanitize-recover=undefined \
            -fno-omit-frame-pointer

BUILD_DIR = build

N ?=

.PHONY: all build run san clean help

# Build every exercise.
all: build

build:
	@mkdir -p $(BUILD_DIR)
	@for source in *.c; do \
		name="$${source%.c}"; \
		output="$(BUILD_DIR)/$${name}"; \
		echo "Compiling: $$source"; \
		$(CC) $(CFLAGS) "$$source" -o "$$output" || exit 1; \
	done

# Build a single exercise by number.
build-one:
	@if [ -z "$(N)" ]; then \
		echo "Usage: make build N=1"; \
		exit 1; \
	fi
	@mkdir -p $(BUILD_DIR)
	@source=$$(ls "$(N)."*.c 2>/dev/null | head -n 1); \
	if [ -z "$$source" ]; then \
		echo "No source file found for exercise $(N)"; \
		exit 1; \
	fi; \
	output="$(BUILD_DIR)/$${source%.c}"; \
	echo "Compiling: $$source"; \
	$(CC) $(CFLAGS) "$$source" -o "$$output"

# Alias for the individual build target.
build: build-one

# Build and run a specific exercise.
run: build-one
	@source=$$(ls "$(N)."*.c 2>/dev/null | head -n 1); \
	output="$(BUILD_DIR)/$${source%.c}"; \
	"$$output"

# Build and run with AddressSanitizer and UndefinedBehaviorSanitizer.
san:
	@if [ -z "$(N)" ]; then \
		echo "Usage: make san N=1"; \
		exit 1; \
	fi
	@mkdir -p $(BUILD_DIR)
	@source=$$(ls "$(N)."*.c 2>/dev/null | head -n 1); \
	if [ -z "$$source" ]; then \
		echo "No source file found for exercise $(N)"; \
		exit 1; \
	fi; \
	output="$(BUILD_DIR)/$${source%.c}"; \
	echo "Sanitizer build: $$source"; \
	$(CC) $(CFLAGS) $(SAN_FLAGS) "$$source" -o "$$output" && "$$output"

# Remove generated binaries.
clean:
	rm -rf $(BUILD_DIR)

# Show available targets.
help:
	@echo "Available targets:"
	@echo "  make              Build all exercises"
	@echo "  make build N=1     Build exercise number 1"
	@echo "  make run N=1      Build and run exercise number 1"
	@echo "  make san N=1      Run exercise number 1 with sanitizers"
	@echo "  make clean        Remove build directory"

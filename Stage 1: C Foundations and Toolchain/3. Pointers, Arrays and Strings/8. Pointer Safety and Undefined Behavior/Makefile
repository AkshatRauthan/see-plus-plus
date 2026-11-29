CC = clang

CFLAGS = -std=c11 -Wall -Wextra -Wpedantic \
         -Wconversion -Wshadow -g -O0

SAN_FLAGS = -fsanitize=address,undefined \
            -fno-sanitize-recover=undefined \
            -fno-omit-frame-pointer

MSAN_FLAGS = -fsanitize=memory \
             -fno-omit-frame-pointer \
             -O1

BUILD_DIR = build

N ?=

.PHONY: all build run san msan clean help

# Build every exercise.
all:
	@mkdir -p "$(BUILD_DIR)"
	@for source in *.c; do \
		[ -f "$$source" ] || continue; \
		name=$${source%.c}; \
		output="$(BUILD_DIR)/$$name"; \
		echo "Building: $$source"; \
		$(CC) $(CFLAGS) "$$source" -o "$$output" || exit $$?; \
	done
	@echo "All exercises built successfully."

# Build one exercise: make build N=5
build:
	@if [ -z "$(N)" ]; then \
		echo "Usage: make build N=5"; \
		exit 1; \
	fi
	@set -- "$(N)."*.c; \
	if [ ! -f "$$1" ]; then \
		echo "Exercise $(N) not found."; \
		exit 1; \
	fi; \
	if [ "$$#" -ne 1 ]; then \
		echo "Multiple matching source files found for exercise $(N)."; \
		exit 1; \
	fi; \
	source="$$1"; \
	name=$${source%.c}; \
	mkdir -p "$(BUILD_DIR)"; \
	echo "Building: $$source"; \
	$(CC) $(CFLAGS) "$$source" -o "$(BUILD_DIR)/$$name"

# Build and run one exercise: make run N=5
run: build
	@set -- "$(N)."*.c; \
	source="$$1"; \
	name=$${source%.c}; \
	echo "Running: $$source"; \
	"./$(BUILD_DIR)/$$name"

# Build and run with AddressSanitizer and UBSan.
san:
	@if [ -z "$(N)" ]; then \
		echo "Usage: make san N=5"; \
		exit 1; \
	fi
	@set -- "$(N)."*.c; \
	if [ ! -f "$$1" ] || [ "$$#" -ne 1 ]; then \
		echo "Exercise $(N) not found or ambiguous."; \
		exit 1; \
	fi; \
	source="$$1"; \
	name=$${source%.c}; \
	mkdir -p "$(BUILD_DIR)"; \
	echo "Building with ASan and UBSan: $$source"; \
	$(CC) $(CFLAGS) $(SAN_FLAGS) "$$source" \
		-o "$(BUILD_DIR)/$$name" || exit $$?; \
	echo "Running with sanitizers..."; \
	"./$(BUILD_DIR)/$$name"

# Build and run with MemorySanitizer.
msan:
	@if [ -z "$(N)" ]; then \
		echo "Usage: make msan N=16"; \
		exit 1; \
	fi
	@set -- "$(N)."*.c; \
	if [ ! -f "$$1" ] || [ "$$#" -ne 1 ]; then \
		echo "Exercise $(N) not found or ambiguous."; \
		exit 1; \
	fi; \
	source="$$1"; \
	name=$${source%.c}; \
	mkdir -p "$(BUILD_DIR)"; \
	echo "Building with MemorySanitizer: $$source"; \
	$(CC) $(CFLAGS) $(MSAN_FLAGS) "$$source" \
		-o "$(BUILD_DIR)/$$name" || exit $$?; \
	echo "Running with MemorySanitizer..."; \
	"./$(BUILD_DIR)/$$name"

# Remove generated executables.
clean:
	rm -rf "$(BUILD_DIR)"

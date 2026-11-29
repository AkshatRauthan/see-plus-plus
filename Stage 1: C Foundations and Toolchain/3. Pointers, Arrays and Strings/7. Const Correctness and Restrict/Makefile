CC := clang

CFLAGS := -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -g
SAN_FLAGS := -fsanitize=address,undefined -fno-sanitize-recover=undefined

SRC_DIR := src
BUILD_DIR := build

SOURCES := $(wildcard $(SRC_DIR)/*.c)
OBJECTS := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SOURCES))
DEPS := $(OBJECTS:.o=.d)

# Bash arrays safely handle source filenames containing spaces.
SHELL := /bin/bash
.SHELLFLAGS := -eu -o pipefail -c

.PHONY: all build run san test clean list

all: build

build: $(OBJECTS)

$(BUILD_DIR):
	mkdir -p "$@"

# Compile each source file into its own executable.
define COMPILE_TEMPLATE
$(BUILD_DIR)/$(1).o: $(SRC_DIR)/$(1).c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -MMD -MP "$$<" -o "$$@"
endef

$(foreach source,$(SOURCES),$(eval $(call COMPILE_TEMPLATE,$(patsubst $(SRC_DIR)/%.c,%,$(source)))))

# Run a selected exercise: make run N=1
run:
	@if [[ -z "$(N)" ]]; then \
		echo "Usage: make run N=<exercise-number>"; \
		exit 1; \
	fi
	@matches=(); \
	for source in "$(SRC_DIR)"/*.c; do \
		filename=$${source##*/}; \
		number=$${filename%%.*}; \
		if [[ "$$number" == "$(N)" ]]; then \
			matches+=("$$source"); \
		fi; \
	done; \
	if [[ $${#matches[@]} -ne 1 ]]; then \
		echo "Exercise $(N) not found or ambiguous."; \
		exit 1; \
	fi; \
	name=$${matches[0]##*/}; \
	name=$${name%.c}; \
	"$(BUILD_DIR)/$$name"

# Compile and run a selected exercise with sanitizers.
san:
	@if [[ -z "$(N)" ]]; then \
		echo "Usage: make san N=<exercise-number>"; \
		exit 1; \
	fi
	@matches=(); \
	for source in "$(SRC_DIR)"/*.c; do \
		filename=$${source##*/}; \
		number=$${filename%%.*}; \
		if [[ "$$number" == "$(N)" ]]; then \
			matches+=("$$source"); \
		fi; \
	done; \
	if [[ $${#matches[@]} -ne 1 ]]; then \
		echo "Exercise $(N) not found or ambiguous."; \
		exit 1; \
	fi; \
	name=$${matches[0]##*/}; \
	name=$${name%.c}; \
	mkdir -p "$(BUILD_DIR)"; \
	$(CC) $(CFLAGS) $(SAN_FLAGS) "$${matches[0]}" -o "$(BUILD_DIR)/$$name"; \
	"$(BUILD_DIR)/$$name"

# List available exercises.
list:
	@for source in "$(SRC_DIR)"/*.c; do \
		echo "$${source##*/}"; \
	done

clean:
	rm -rf "$(BUILD_DIR)"

-include $(DEPS)

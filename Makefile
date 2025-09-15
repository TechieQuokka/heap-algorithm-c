# Heap Algorithm Implementation Makefile

CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -pedantic -O2
DEBUG_FLAGS = -g -DDEBUG -O0
INCLUDE_DIR = include
SRC_DIR = src
TEST_DIR = tests
EXAMPLE_DIR = examples
BUILD_DIR = build

# Source files
SOURCES = $(wildcard $(SRC_DIR)/*.c)
OBJECTS = $(SOURCES:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)

# Test files
TEST_SOURCES = $(wildcard $(TEST_DIR)/*.c)
TEST_OBJECTS = $(TEST_SOURCES:$(TEST_DIR)/%.c=$(BUILD_DIR)/%.o)
TEST_EXECUTABLES = $(TEST_OBJECTS:$(BUILD_DIR)/%.o=$(BUILD_DIR)/%)

# Example files
EXAMPLE_SOURCES = $(wildcard $(EXAMPLE_DIR)/*.c)
EXAMPLE_OBJECTS = $(EXAMPLE_SOURCES:$(EXAMPLE_DIR)/%.c=$(BUILD_DIR)/%.o)
EXAMPLE_EXECUTABLES = $(EXAMPLE_OBJECTS:$(BUILD_DIR)/%.o=$(BUILD_DIR)/%)

# Library
LIBRARY = $(BUILD_DIR)/libheap.a

.PHONY: all clean test examples debug help

# Default target
all: $(LIBRARY) test examples

# Create build directory
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Compile source files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c $< -o $@

# Compile test files
$(BUILD_DIR)/%.o: $(TEST_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c $< -o $@

# Compile example files
$(BUILD_DIR)/%.o: $(EXAMPLE_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c $< -o $@

# Create static library
$(LIBRARY): $(OBJECTS)
	ar rcs $@ $^

# Build test executables
$(BUILD_DIR)/heap_test: $(BUILD_DIR)/heap_test.o $(LIBRARY)
	$(CC) $(CFLAGS) $< -L$(BUILD_DIR) -lheap -o $@

# Build example executables
$(BUILD_DIR)/int_heap_example: $(BUILD_DIR)/int_heap_example.o $(LIBRARY)
	$(CC) $(CFLAGS) $< -L$(BUILD_DIR) -lheap -o $@

$(BUILD_DIR)/string_heap_example: $(BUILD_DIR)/string_heap_example.o $(LIBRARY)
	$(CC) $(CFLAGS) $< -L$(BUILD_DIR) -lheap -o $@

# Build all tests
test: $(BUILD_DIR)/heap_test
	@echo "=== Running Tests ==="
	./$(BUILD_DIR)/heap_test

# Build all examples
examples: $(BUILD_DIR)/int_heap_example $(BUILD_DIR)/string_heap_example
	@echo "=== Examples built successfully ==="
	@echo "Run: ./$(BUILD_DIR)/int_heap_example"
	@echo "Run: ./$(BUILD_DIR)/string_heap_example"

# Debug build
debug: CFLAGS += $(DEBUG_FLAGS)
debug: clean all

# Run examples
run-examples: examples
	@echo "=== Running Integer Heap Example ==="
	./$(BUILD_DIR)/int_heap_example
	@echo ""
	@echo "=== Running String Heap Example ==="
	./$(BUILD_DIR)/string_heap_example

# Memory check with valgrind (if available)
valgrind: test
	@if command -v valgrind >/dev/null 2>&1; then \
		echo "=== Running Valgrind Memory Check ==="; \
		valgrind --leak-check=full --show-leak-kinds=all ./$(BUILD_DIR)/heap_test; \
	else \
		echo "Valgrind not found, skipping memory check"; \
	fi

# Static analysis with cppcheck (if available)
static-analysis:
	@if command -v cppcheck >/dev/null 2>&1; then \
		echo "=== Running Static Analysis ==="; \
		cppcheck --enable=all --std=c99 --platform=native \
		         --inconclusive --suppress=missingIncludeSystem \
		         -I$(INCLUDE_DIR) $(SRC_DIR)/ $(TEST_DIR)/ $(EXAMPLE_DIR)/; \
	else \
		echo "Cppcheck not found, skipping static analysis"; \
	fi

# Format code (if clang-format is available)
format:
	@if command -v clang-format >/dev/null 2>&1; then \
		echo "=== Formatting Code ==="; \
		find $(SRC_DIR) $(INCLUDE_DIR) $(TEST_DIR) $(EXAMPLE_DIR) \
		     -name "*.c" -o -name "*.h" | xargs clang-format -i; \
		echo "Code formatted successfully"; \
	else \
		echo "clang-format not found, skipping code formatting"; \
	fi

# Clean build directory
clean:
	rm -rf $(BUILD_DIR)

# Create documentation (if doxygen is available)
docs:
	@if command -v doxygen >/dev/null 2>&1; then \
		echo "=== Generating Documentation ==="; \
		doxygen Doxyfile 2>/dev/null || echo "Doxyfile not found"; \
	else \
		echo "Doxygen not found, skipping documentation generation"; \
	fi

# Install library (simple install to /usr/local)
install: $(LIBRARY)
	@echo "=== Installing Heap Library ==="
	sudo mkdir -p /usr/local/lib /usr/local/include
	sudo cp $(LIBRARY) /usr/local/lib/
	sudo cp $(INCLUDE_DIR)/*.h /usr/local/include/
	@echo "Library installed to /usr/local/"

# Uninstall library
uninstall:
	@echo "=== Uninstalling Heap Library ==="
	sudo rm -f /usr/local/lib/libheap.a
	sudo rm -f /usr/local/include/heap.h /usr/local/include/heap_error.h
	@echo "Library uninstalled from /usr/local/"

# Show help
help:
	@echo "Heap Algorithm Implementation - Build System"
	@echo ""
	@echo "Available targets:"
	@echo "  all              - Build library, tests, and examples (default)"
	@echo "  $(LIBRARY)      - Build static library only"
	@echo "  test             - Build and run tests"
	@echo "  examples         - Build example programs"
	@echo "  run-examples     - Build and run all examples"
	@echo "  debug            - Build with debug symbols and no optimization"
	@echo "  valgrind         - Run tests with Valgrind memory checking"
	@echo "  static-analysis  - Run static code analysis with cppcheck"
	@echo "  format           - Format code with clang-format"
	@echo "  docs             - Generate documentation with Doxygen"
	@echo "  clean            - Remove all build files"
	@echo "  install          - Install library to /usr/local"
	@echo "  uninstall        - Remove library from /usr/local"
	@echo "  help             - Show this help message"
	@echo ""
	@echo "Build configuration:"
	@echo "  CC = $(CC)"
	@echo "  CFLAGS = $(CFLAGS)"
	@echo "  BUILD_DIR = $(BUILD_DIR)"

# Show project structure
tree:
	@echo "Project Structure:"
	@find . -type f -name "*.c" -o -name "*.h" -o -name "Makefile" -o -name "*.md" | \
	 grep -v "$(BUILD_DIR)" | sort | sed 's|^./||' | \
	 awk 'BEGIN{print "."} {split($$0,a,"/"); for(i=1;i<=NF-1;i++) printf "  "; print "├── " a[NF]}'
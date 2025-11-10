# Makefile for Custom Linux Shell
# Author: Advanced Shell Project
# Description: Build system for myshell

# ==================== Configuration ====================

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c99 -pedantic -D_POSIX_C_SOURCE=200809L -D_GNU_SOURCE
CFLAGS_DEBUG = $(CFLAGS) -g -O0 -DDEBUG
CFLAGS_RELEASE = $(CFLAGS) -O2 -DNDEBUG

# Directories
SRC_DIR = src
INC_DIR = include
BUILD_DIR = build
TEST_DIR = tests
OBJ_DIR = $(BUILD_DIR)/obj

# Output
TARGET = $(BUILD_DIR)/myshell
TARGET_DEBUG = $(BUILD_DIR)/myshell_debug

# Source files
SOURCES = $(wildcard $(SRC_DIR)/*.c)
OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SOURCES))
OBJECTS_DEBUG = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%_debug.o,$(SOURCES))

# Libraries (readline and dl for dynamic loading)
LDFLAGS = -lreadline -ldl

# Colors for output
COLOR_RESET = \033[0m
COLOR_GREEN = \033[32m
COLOR_YELLOW = \033[33m
COLOR_BLUE = \033[34m
COLOR_RED = \033[31m

# ==================== Targets ====================

.PHONY: all clean debug release test rebuild help install valgrind

# Default target
all: release

# Release build
release: $(TARGET)
	@echo "$(COLOR_GREEN)✓ Release build complete: $(TARGET)$(COLOR_RESET)"

# Debug build
debug: $(TARGET_DEBUG)
	@echo "$(COLOR_GREEN)✓ Debug build complete: $(TARGET_DEBUG)$(COLOR_RESET)"

# Link executable (release)
$(TARGET): $(OBJECTS) | $(BUILD_DIR)
	@echo "$(COLOR_BLUE)Linking $(TARGET)...$(COLOR_RESET)"
	@$(CC) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

# Link executable (debug)
$(TARGET_DEBUG): $(OBJECTS_DEBUG) | $(BUILD_DIR)
	@echo "$(COLOR_BLUE)Linking $(TARGET_DEBUG)...$(COLOR_RESET)"
	@$(CC) $(OBJECTS_DEBUG) -o $(TARGET_DEBUG) $(LDFLAGS)

# Compile source files (release)
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	@echo "$(COLOR_YELLOW)Compiling $<...$(COLOR_RESET)"
	@$(CC) $(CFLAGS_RELEASE) -I$(INC_DIR) -c $< -o $@

# Compile source files (debug)
$(OBJ_DIR)/%_debug.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	@echo "$(COLOR_YELLOW)Compiling $< (debug)...$(COLOR_RESET)"
	@$(CC) $(CFLAGS_DEBUG) -I$(INC_DIR) -c $< -o $@

# Create build directories
$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

# ==================== Testing ====================

test: $(TARGET)
	@echo "$(COLOR_BLUE)Running tests...$(COLOR_RESET)"
	@chmod +x $(TEST_DIR)/*.sh
	@$(TEST_DIR)/run_all_tests.sh
	@echo "$(COLOR_GREEN)✓ All tests complete$(COLOR_RESET)"

# Memory leak detection with valgrind
valgrind: debug
	@echo "$(COLOR_BLUE)Running valgrind memory check...$(COLOR_RESET)"
	@valgrind --leak-check=full --show-leak-kinds=all \
		--track-origins=yes --verbose \
		--log-file=valgrind_report.txt \
		$(TARGET_DEBUG) -c "echo 'Memory check'; exit"
	@echo "$(COLOR_GREEN)✓ Valgrind report saved to valgrind_report.txt$(COLOR_RESET)"

# ==================== Installation ====================

install: release
	@echo "$(COLOR_BLUE)Installing myshell...$(COLOR_RESET)"
	@sudo cp $(TARGET) /usr/local/bin/myshell
	@sudo chmod 755 /usr/local/bin/myshell
	@echo "$(COLOR_GREEN)✓ Installed to /usr/local/bin/myshell$(COLOR_RESET)"

uninstall:
	@echo "$(COLOR_BLUE)Uninstalling myshell...$(COLOR_RESET)"
	@sudo rm -f /usr/local/bin/myshell
	@echo "$(COLOR_GREEN)✓ Uninstalled from /usr/local/bin/myshell$(COLOR_RESET)"

# ==================== Cleaning ====================

clean:
	@echo "$(COLOR_RED)Cleaning build artifacts...$(COLOR_RESET)"
	@rm -rf $(BUILD_DIR)
	@rm -f valgrind_report.txt
	@rm -f *.o *.out *.log
	@echo "$(COLOR_GREEN)✓ Clean complete$(COLOR_RESET)"

# Rebuild from scratch
rebuild: clean all

# ==================== Utility ====================

# Display help
help:
	@echo "$(COLOR_BLUE)Custom Linux Shell - Build System$(COLOR_RESET)"
	@echo ""
	@echo "Available targets:"
	@echo "  $(COLOR_GREEN)all$(COLOR_RESET)       - Build release version (default)"
	@echo "  $(COLOR_GREEN)release$(COLOR_RESET)   - Build optimized release version"
	@echo "  $(COLOR_GREEN)debug$(COLOR_RESET)     - Build debug version with symbols"
	@echo "  $(COLOR_GREEN)test$(COLOR_RESET)      - Run test suite"
	@echo "  $(COLOR_GREEN)valgrind$(COLOR_RESET)  - Run memory leak detection"
	@echo "  $(COLOR_GREEN)install$(COLOR_RESET)   - Install to /usr/local/bin"
	@echo "  $(COLOR_GREEN)uninstall$(COLOR_RESET) - Remove from /usr/local/bin"
	@echo "  $(COLOR_GREEN)clean$(COLOR_RESET)     - Remove build artifacts"
	@echo "  $(COLOR_GREEN)rebuild$(COLOR_RESET)   - Clean and build from scratch"
	@echo "  $(COLOR_GREEN)help$(COLOR_RESET)      - Show this help message"
	@echo ""
	@echo "Examples:"
	@echo "  make              # Build release version"
	@echo "  make debug        # Build with debugging symbols"
	@echo "  make test         # Run all tests"
	@echo "  make clean        # Clean build files"
	@echo "  make install      # Install system-wide"

# Print configuration
config:
	@echo "$(COLOR_BLUE)Build Configuration:$(COLOR_RESET)"
	@echo "  CC:           $(CC)"
	@echo "  CFLAGS:       $(CFLAGS)"
	@echo "  LDFLAGS:      $(LDFLAGS)"
	@echo "  SRC_DIR:      $(SRC_DIR)"
	@echo "  INC_DIR:      $(INC_DIR)"
	@echo "  BUILD_DIR:    $(BUILD_DIR)"
	@echo "  TARGET:       $(TARGET)"
	@echo "  SOURCES:      $(words $(SOURCES)) files"

# Display source file list
sources:
	@echo "$(COLOR_BLUE)Source Files:$(COLOR_RESET)"
	@for src in $(SOURCES); do echo "  - $$src"; done

# Check dependencies
check-deps:
	@echo "$(COLOR_BLUE)Checking dependencies...$(COLOR_RESET)"
	@which $(CC) > /dev/null || (echo "$(COLOR_RED)✗ GCC not found$(COLOR_RESET)" && exit 1)
	@echo "$(COLOR_GREEN)✓ GCC found: $$($(CC) --version | head -1)$(COLOR_RESET)"
	@which make > /dev/null || (echo "$(COLOR_RED)✗ Make not found$(COLOR_RESET)" && exit 1)
	@echo "$(COLOR_GREEN)✓ Make found: $$(make --version | head -1)$(COLOR_RESET)"
	@if ldconfig -p | grep -q libreadline; then \
		echo "$(COLOR_GREEN)✓ Readline library found$(COLOR_RESET)"; \
	else \
		echo "$(COLOR_RED)✗ Readline library not found$(COLOR_RESET)"; \
		echo "  Install with: sudo apt-get install libreadline-dev"; \
		exit 1; \
	fi
	@echo "$(COLOR_GREEN)✓ All dependencies satisfied$(COLOR_RESET)"

# Code statistics
stats:
	@echo "$(COLOR_BLUE)Code Statistics:$(COLOR_RESET)"
	@echo "  Source files:  $(words $(SOURCES))"
	@echo "  Total lines:   $$(cat $(SOURCES) | wc -l)"
	@echo "  Code lines:    $$(cat $(SOURCES) | grep -v '^\s*//' | grep -v '^\s*$$' | wc -l)"
	@echo "  Comments:      $$(cat $(SOURCES) | grep '^\s*//' | wc -l)"
	@echo "  Blank lines:   $$(cat $(SOURCES) | grep '^\s*$$' | wc -l)"

# Format code (requires clang-format)
format:
	@echo "$(COLOR_BLUE)Formatting source code...$(COLOR_RESET)"
	@if which clang-format > /dev/null; then \
		clang-format -i $(SOURCES) $(wildcard $(INC_DIR)/*.h); \
		echo "$(COLOR_GREEN)✓ Code formatted$(COLOR_RESET)"; \
	else \
		echo "$(COLOR_YELLOW)⚠ clang-format not found, skipping$(COLOR_RESET)"; \
	fi

# Static analysis (requires cppcheck)
analyze:
	@echo "$(COLOR_BLUE)Running static analysis...$(COLOR_RESET)"
	@if which cppcheck > /dev/null; then \
		cppcheck --enable=all --suppress=missingIncludeSystem \
			-I$(INC_DIR) $(SOURCES); \
		echo "$(COLOR_GREEN)✓ Analysis complete$(COLOR_RESET)"; \
	else \
		echo "$(COLOR_YELLOW)⚠ cppcheck not found, skipping$(COLOR_RESET)"; \
	fi

# ==================== Dependencies ====================

# Header dependencies (simplified)
$(OBJ_DIR)/main.o: $(SRC_DIR)/main.c $(INC_DIR)/shell.h $(INC_DIR)/signals.h $(INC_DIR)/history.h
$(OBJ_DIR)/shell.o: $(SRC_DIR)/shell.c $(INC_DIR)/shell.h $(INC_DIR)/parser.h $(INC_DIR)/executor.h $(INC_DIR)/jobs.h
$(OBJ_DIR)/parser.o: $(SRC_DIR)/parser.c $(INC_DIR)/parser.h
$(OBJ_DIR)/executor.o: $(SRC_DIR)/executor.c $(INC_DIR)/executor.h $(INC_DIR)/builtins.h $(INC_DIR)/parser.h $(INC_DIR)/shell.h
$(OBJ_DIR)/builtins.o: $(SRC_DIR)/builtins.c $(INC_DIR)/builtins.h $(INC_DIR)/shell.h
$(OBJ_DIR)/jobs.o: $(SRC_DIR)/jobs.c $(INC_DIR)/jobs.h
$(OBJ_DIR)/signals.o: $(SRC_DIR)/signals.c $(INC_DIR)/signals.h
$(OBJ_DIR)/history.o: $(SRC_DIR)/history.c $(INC_DIR)/history.h

# ==================== Special Rules ====================

# Prevent make from deleting intermediate files
.PRECIOUS: $(OBJ_DIR)/%.o

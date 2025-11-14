# Makefile for Sherlock Holmes GC-MS Mystery Novel
# Uses C23 standard

CC = gcc
CFLAGS = -std=c2x -Wall -Wextra -O2 -pedantic -D_DEFAULT_SOURCE
LDFLAGS = -lm
TARGET = sherlock_mystery
SOURCES = mystery.c gcms.c
HEADERS = gcms.h
OBJECTS = $(SOURCES:.c=.o)

# Colors for output
BLUE = \033[0;34m
GREEN = \033[0;32m
NC = \033[0m # No Color

.PHONY: all clean run help test

all: $(TARGET)
	@echo "$(GREEN)✓ Build complete!$(NC)"
	@echo "$(BLUE)Run './$(TARGET)' to start the mystery.$(NC)"

$(TARGET): $(OBJECTS)
	@echo "$(BLUE)Linking $(TARGET)...$(NC)"
	$(CC) $(OBJECTS) $(LDFLAGS) -o $(TARGET)

%.o: %.c $(HEADERS)
	@echo "$(BLUE)Compiling $<...$(NC)"
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	@echo "$(BLUE)Cleaning build files...$(NC)"
	rm -f $(OBJECTS) $(TARGET)
	@echo "$(GREEN)✓ Clean complete$(NC)"

run: $(TARGET)
	@echo "$(GREEN)Starting The Chemist's Demise...$(NC)"
	@./$(TARGET)

help:
	@echo "$(BLUE)═══════════════════════════════════════════════════════════════$(NC)"
	@echo "$(GREEN)  Sherlock Holmes GC-MS Mystery - Build System$(NC)"
	@echo "$(BLUE)═══════════════════════════════════════════════════════════════$(NC)"
	@echo ""
	@echo "Available targets:"
	@echo "  $(GREEN)make$(NC)        - Build the mystery novel executable"
	@echo "  $(GREEN)make run$(NC)    - Build and run the interactive mystery"
	@echo "  $(GREEN)make clean$(NC)  - Remove all build files"
	@echo "  $(GREEN)make test$(NC)   - Run compiler version checks"
	@echo "  $(GREEN)make help$(NC)   - Show this help message"
	@echo ""
	@echo "Requirements:"
	@echo "  - GCC 12.0+ (for C23 support)"
	@echo "  - Standard C library with math support"
	@echo ""
	@echo "$(BLUE)═══════════════════════════════════════════════════════════════$(NC)"

test:
	@echo "$(BLUE)Checking compiler and C23 support...$(NC)"
	@$(CC) --version | head -n 1
	@echo ""
	@echo "$(BLUE)Testing C23 features:$(NC)"
	@echo '#include <stdio.h>' > /tmp/test_c23.c
	@echo 'int main(void) { int *p = nullptr; return 0; }' >> /tmp/test_c23.c
	@if $(CC) $(CFLAGS) /tmp/test_c23.c -o /tmp/test_c23 2>/dev/null; then \
		echo "$(GREEN)✓ C23 nullptr support: OK$(NC)"; \
		rm -f /tmp/test_c23 /tmp/test_c23.c; \
	else \
		echo "$(RED)✗ C23 support not available. Please use GCC 12.0 or later.$(NC)"; \
		rm -f /tmp/test_c23.c; \
	fi
	@echo ""
	@echo "$(GREEN)Ready to build!$(NC)"

# Dependencies
mystery.o: mystery.c gcms.h
gcms.o: gcms.c gcms.h

# Compiler and flags
CC          = gcc
CFLAGS      = -Wall
DEBUG_FLAGS = -g -DDEBUG

BIN_DIR     = bin
EXEC        = $(BIN_DIR)/partition
OBJ         = $(BIN_DIR)/main.o $(BIN_DIR)/partition.o

TEST_DIR    = testcases

.PHONY: all nova nebula supernova clean

# Default build (no debug)
all: nova

# Normal build: compiles and links the executable
nova: $(BIN_DIR) $(OBJ)
	$(CC) $(OBJ) -o $(EXEC)

# Create bin directory if needed
$(BIN_DIR):
	mkdir -p $(BIN_DIR)

# Pattern rule for .c -> .o
$(BIN_DIR)/%.o: %.c | $(BIN_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Debug build: adds -g -DDEBUG and then builds
nebula: CFLAGS += $(DEBUG_FLAGS)
nebula: nova

# Run all testcases in testcases/ with the correct flag
supernova: nova
	@for testfile in $(TEST_DIR)/*; do \
		echo "Running $$testfile..."; \
		./$(EXEC) -f $$testfile; \
	done

# Clean up build artifacts
clean:
	rm -rf $(BIN_DIR)

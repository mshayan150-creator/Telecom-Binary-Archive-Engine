# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g

# Source files
SRC = main.c migration.c archive.c analytics.c linked_list.c

# Object files
OBJ = $(SRC:.c=.o)

# Final executable
TARGET = telecom_archive

# Default rule: build executable
all: $(TARGET)

# Link object files into final executable
$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ)

# Compile .c files into .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean rule
clean:
	rm -f $(OBJ) $(TARGET) *.bin

# Phony targets
.PHONY: all clean
# Makefile for Bank Management System
# Just type "make" to compile and "make run" to execute

CC = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET = bank_management
SRC = bank_management.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)
	@echo "Compilation successful! Run ./$(TARGET) to start"

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) *.o
	@echo "Cleaned!"

# Remove all data files also (fresh start)
clean-all: clean
	rm -f accounts.dat transactions.dat
	@echo "All data files removed. Fresh start ready!"

.PHONY: all run clean clean-all

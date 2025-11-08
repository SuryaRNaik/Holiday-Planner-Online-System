# Makefile for Holiday Planner Online System

CC = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET = holiday_planner
OBJS = main.o plan.o bst.o heap.o graph.o fileio.o

# Default target
all: $(TARGET)

# Link object files to create executable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)
	@echo "Build successful! Run with: ./$(TARGET)"

# Compile main.c
main.o: main.c plan.h bst.h heap.h graph.h fileio.h
	$(CC) $(CFLAGS) -c main.c

# Compile plan.c
plan.o: plan.c plan.h bst.h heap.h graph.h
	$(CC) $(CFLAGS) -c plan.c

# Compile bst.c
bst.o: bst.c bst.h
	$(CC) $(CFLAGS) -c bst.c

# Compile heap.c
heap.o: heap.c heap.h
	$(CC) $(CFLAGS) -c heap.c

# Compile graph.c
graph.o: graph.c graph.h
	$(CC) $(CFLAGS) -c graph.c

# Compile fileio.c
fileio.o: fileio.c fileio.h plan.h graph.h
	$(CC) $(CFLAGS) -c fileio.c

# Clean build files
clean:
	rm -f $(OBJS) $(TARGET) $(TARGET).exe
	@echo "Cleaned build files"

# Clean data files
cleandata:
	rm -f plans.dat graph.dat
	@echo "Cleaned data files"

# Run the program
run: $(TARGET)
	./$(TARGET)

.PHONY: all clean cleandata run

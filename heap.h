#ifndef HEAP_H
#define HEAP_H

#define MAX_HEAP_SIZE 100

// Structure for an expense
typedef struct {
    char activityName[100];
    float cost;
} Expense;

// Max Heap structure
typedef struct {
    Expense data[MAX_HEAP_SIZE];
    int size;
} MaxHeap;

// Function prototypes
MaxHeap* createMaxHeap();
void insertHeap(MaxHeap* heap, const char* activity, float cost);
void heapifyDown(MaxHeap* heap, int index);
void heapifyUp(MaxHeap* heap, int index);
void displayTop3Expenses(MaxHeap* heap);
void freeHeap(MaxHeap* heap);

#endif

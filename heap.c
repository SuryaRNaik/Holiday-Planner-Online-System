#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "heap.h"

// Create a new max heap
MaxHeap* createMaxHeap() {
    MaxHeap* heap = (MaxHeap*)malloc(sizeof(MaxHeap));
    if (!heap) {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    heap->size = 0;
    return heap;
}

// Heapify up (for insertion)
void heapifyUp(MaxHeap* heap, int index) {
    if (index == 0) return;
    
    int parent = (index - 1) / 2;
    
    if (heap->data[index].cost > heap->data[parent].cost) {
        // Swap
        Expense temp = heap->data[index];
        heap->data[index] = heap->data[parent];
        heap->data[parent] = temp;
        
        heapifyUp(heap, parent);
    }
}

// Heapify down (for deletion)
void heapifyDown(MaxHeap* heap, int index) {
    int largest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;
    
    if (left < heap->size && heap->data[left].cost > heap->data[largest].cost) {
        largest = left;
    }
    
    if (right < heap->size && heap->data[right].cost > heap->data[largest].cost) {
        largest = right;
    }
    
    if (largest != index) {
        // Swap
        Expense temp = heap->data[index];
        heap->data[index] = heap->data[largest];
        heap->data[largest] = temp;
        
        heapifyDown(heap, largest);
    }
}

// Insert expense into heap
void insertHeap(MaxHeap* heap, const char* activity, float cost) {
    if (heap->size >= MAX_HEAP_SIZE) {
        printf("Heap is full!\n");
        return;
    }
    
    strcpy(heap->data[heap->size].activityName, activity);
    heap->data[heap->size].cost = cost;
    
    heapifyUp(heap, heap->size);
    heap->size++;
}

// Display top 3 expenses
void displayTop3Expenses(MaxHeap* heap) {
    if (heap->size == 0) {
        printf("No expenses recorded.\n");
        return;
    }
    
    // Create a temporary copy to avoid modifying original heap
    MaxHeap tempHeap;
    tempHeap.size = heap->size;
    for (int i = 0; i < heap->size; i++) {
        tempHeap.data[i] = heap->data[i];
    }
    
    int count = (tempHeap.size < 3) ? tempHeap.size : 3;
    
    for (int i = 0; i < count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, 
               tempHeap.data[0].activityName, tempHeap.data[0].cost);
        
        // Remove top element
        tempHeap.data[0] = tempHeap.data[tempHeap.size - 1];
        tempHeap.size--;
        heapifyDown(&tempHeap, 0);
    }
}

// Free heap
void freeHeap(MaxHeap* heap) {
    if (heap) {
        free(heap);
    }
}

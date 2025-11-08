#ifndef PLAN_H
#define PLAN_H

#include "bst.h"
#include "heap.h"
#include "graph.h"

// Structure for a Holiday Plan
typedef struct Plan {
    int planID;
    char planName[100];
    char startDate[20];
    char endDate[20];
    float budget;
    
    // Data structures for each plan
    BSTNode* itinerary;        // BST for places
    MaxHeap* expenses;         // Max heap for expenses
    int* destinations;         // Array of destination IDs (subset of graph)
    int destCount;             // Number of destinations in this plan
    
    struct Plan* next;         // Next plan in linked list
} Plan;

// Linked list head
extern Plan* planHead;

// Function prototypes
Plan* createPlan(int id, const char* name, const char* start, const char* end, float budget);
void insertPlan(Plan** head, Plan* newPlan);
Plan* searchPlanByID(Plan* head, int id);
Plan* searchPlanByName(Plan* head, const char* name);
void displayPlan(Plan* plan);
void displayAllPlans(Plan* head);
void freePlan(Plan* plan);
void freeAllPlans(Plan* head);
void addDestinationToPlan(Plan* plan, int destID);

#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "plan.h"

Plan* planHead = NULL;

// Create a new plan
Plan* createPlan(int id, const char* name, const char* start, const char* end, float budget) {
    Plan* newPlan = (Plan*)malloc(sizeof(Plan));
    if (!newPlan) {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    
    newPlan->planID = id;
    strcpy(newPlan->planName, name);
    strcpy(newPlan->startDate, start);
    strcpy(newPlan->endDate, end);
    newPlan->budget = budget;
    
    // Initialize data structures
    newPlan->itinerary = NULL;
    newPlan->expenses = createMaxHeap();
    newPlan->destinations = (int*)malloc(MAX_DESTINATIONS * sizeof(int));
    newPlan->destCount = 0;
    newPlan->next = NULL;
    
    return newPlan;
}

// Insert plan at the end of linked list
void insertPlan(Plan** head, Plan* newPlan) {
    if (*head == NULL) {
        *head = newPlan;
        return;
    }
    
    Plan* temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newPlan;
}

// Search plan by ID
Plan* searchPlanByID(Plan* head, int id) {
    Plan* temp = head;
    while (temp != NULL) {
        if (temp->planID == id) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}

// Search plan by name
Plan* searchPlanByName(Plan* head, const char* name) {
    Plan* temp = head;
    while (temp != NULL) {
        if (strcmp(temp->planName, name) == 0) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}

// Display a single plan
void displayPlan(Plan* plan) {
    if (!plan) {
        printf("Plan not found!\n");
        return;
    }
    
    printf("\n========================================\n");
    printf("Plan ID: %d\n", plan->planID);
    printf("Plan Name: %s\n", plan->planName);
    printf("Start Date: %s\n", plan->startDate);
    printf("End Date: %s\n", plan->endDate);
    printf("Budget: $%.2f\n", plan->budget);
    printf("========================================\n");
    
    // Display itinerary (BST inorder traversal)
    printf("\n--- Itinerary (Places to Visit) ---\n");
    if (plan->itinerary == NULL) {
        printf("No places added yet.\n");
    } else {
        inorderTraversal(plan->itinerary);
    }
    
    // Display top 3 expenses
    printf("\n--- Top 3 Expensive Activities ---\n");
    displayTop3Expenses(plan->expenses);
    
    // Display destinations
    printf("\n--- Destinations in this Plan ---\n");
    if (plan->destCount == 0) {
        printf("No destinations added yet.\n");
    } else {
        for (int i = 0; i < plan->destCount; i++) {
            int destID = plan->destinations[i];
            if (globalGraph && destID < globalGraph->destCount) {
                printf("%d. %s (ID: %d)\n", i + 1, 
                       globalGraph->destinations[destID].name, destID);
            }
        }
    }
    printf("========================================\n");
}

// Display all plans
void displayAllPlans(Plan* head) {
    if (head == NULL) {
        printf("No plans available.\n");
        return;
    }
    
    printf("\n========== ALL HOLIDAY PLANS ==========\n");
    Plan* temp = head;
    int count = 1;
    while (temp != NULL) {
        printf("\n%d. Plan ID: %d | Name: %s | Budget: $%.2f\n", 
               count++, temp->planID, temp->planName, temp->budget);
        printf("   Dates: %s to %s\n", temp->startDate, temp->endDate);
        temp = temp->next;
    }
    printf("========================================\n");
}

// Add destination to plan
void addDestinationToPlan(Plan* plan, int destID) {
    if (!plan) return;
    
    // Check if destination already exists in plan
    for (int i = 0; i < plan->destCount; i++) {
        if (plan->destinations[i] == destID) {
            printf("Destination already added to this plan.\n");
            return;
        }
    }
    
    if (plan->destCount < MAX_DESTINATIONS) {
        plan->destinations[plan->destCount++] = destID;
        printf("Destination added to plan successfully!\n");
    } else {
        printf("Maximum destinations reached for this plan.\n");
    }
}

// Free a single plan
void freePlan(Plan* plan) {
    if (!plan) return;
    
    freeBST(plan->itinerary);
    freeHeap(plan->expenses);
    free(plan->destinations);
    free(plan);
}

// Free all plans
void freeAllPlans(Plan* head) {
    Plan* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        freePlan(temp);
    }
}

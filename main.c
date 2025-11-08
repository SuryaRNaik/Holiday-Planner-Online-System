#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "plan.h"
#include "bst.h"
#include "heap.h"
#include "graph.h"
#include "fileio.h"

// Function prototypes for menu operations
void displayMainMenu();
void insertNewPlan();
void searchAndDisplayPlan();
void addItineraryToplan();
void addExpenseToPlan();
void addDestinationAndBuildGraph();
void findBestRoute();
void displayAllPlansMenu();
void displayGraphMenu();

int main() {
    // Initialize global graph
    globalGraph = createGraph();
    
    // Load data from files
    printf("========================================\n");
    printf("  HOLIDAY PLANNER ONLINE SYSTEM\n");
    printf("========================================\n\n");
    printf("Loading saved data...\n");
    loadAllData(&planHead, globalGraph);
    printf("\n");
    
    int choice;
    
    while (1) {
        displayMainMenu();
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            while (getchar() != '\n');  // Clear input buffer
            continue;
        }
        while (getchar() != '\n');  // Clear newline
        
        switch (choice) {
            case 1:
                insertNewPlan();
                break;
            case 2:
                searchAndDisplayPlan();
                break;
            case 3:
                addItineraryToplan();
                break;
            case 4:
                addExpenseToPlan();
                break;
            case 5:
                addDestinationAndBuildGraph();
                break;
            case 6:
                findBestRoute();
                break;
            case 7:
                displayAllPlansMenu();
                break;
            case 8:
                displayGraphMenu();
                break;
            case 9:
                printf("\nSaving all data...\n");
                saveAllData(planHead, globalGraph);
                printf("Thank you for using Holiday Planner!\n");
                printf("Goodbye!\n\n");
                
                // Cleanup
                freeAllPlans(planHead);
                freeGraph(globalGraph);
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
        
        printf("\nPress Enter to continue...");
        getchar();
    }
    
    return 0;
}

void displayMainMenu() {
    printf("\n========================================\n");
    printf("       HOLIDAY PLANNER - MAIN MENU\n");
    printf("========================================\n");
    printf("1. Insert New Plan\n");
    printf("2. Search / Display Plan\n");
    printf("3. Add Place to Itinerary (BST)\n");
    printf("4. Add Expense (Max Heap)\n");
    printf("5. Add Destination + Build Graph\n");
    printf("6. Find Best Route (Dijkstra)\n");
    printf("7. Display All Plans\n");
    printf("8. Display Destination Graph\n");
    printf("9. Save & Exit\n");
    printf("========================================\n");
}

void insertNewPlan() {
    int id;
    char name[100], start[20], end[20];
    float budget;
    
    printf("\n--- Insert New Holiday Plan ---\n");
    
    printf("Enter Plan ID: ");
    scanf("%d", &id);
    while (getchar() != '\n');
    
    // Check if ID already exists
    if (searchPlanByID(planHead, id) != NULL) {
        printf("Error: Plan with ID %d already exists!\n", id);
        return;
    }
    
    printf("Enter Plan Name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;
    
    printf("Enter Start Date (DD/MM/YYYY): ");
    fgets(start, sizeof(start), stdin);
    start[strcspn(start, "\n")] = 0;
    
    printf("Enter End Date (DD/MM/YYYY): ");
    fgets(end, sizeof(end), stdin);
    end[strcspn(end, "\n")] = 0;
    
    printf("Enter Budget: $");
    scanf("%f", &budget);
    while (getchar() != '\n');
    
    Plan* newPlan = createPlan(id, name, start, end, budget);
    if (newPlan) {
        insertPlan(&planHead, newPlan);
        printf("\nPlan created successfully!\n");
        printf("Plan ID: %d | Name: %s\n", id, name);
    }
}

void searchAndDisplayPlan() {
    int searchType;
    
    printf("\n--- Search Plan ---\n");
    printf("1. Search by ID\n");
    printf("2. Search by Name\n");
    printf("Enter choice: ");
    scanf("%d", &searchType);
    while (getchar() != '\n');
    
    Plan* plan = NULL;
    
    if (searchType == 1) {
        int id;
        printf("Enter Plan ID: ");
        scanf("%d", &id);
        while (getchar() != '\n');
        plan = searchPlanByID(planHead, id);
    } else if (searchType == 2) {
        char name[100];
        printf("Enter Plan Name: ");
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\n")] = 0;
        plan = searchPlanByName(planHead, name);
    } else {
        printf("Invalid choice!\n");
        return;
    }
    
    if (plan) {
        displayPlan(plan);
    } else {
        printf("Plan not found!\n");
    }
}

void addItineraryToplan() {
    int id;
    
    printf("\n--- Add Place to Itinerary ---\n");
    printf("Enter Plan ID: ");
    scanf("%d", &id);
    while (getchar() != '\n');
    
    Plan* plan = searchPlanByID(planHead, id);
    if (!plan) {
        printf("Plan not found!\n");
        return;
    }
    
    char place[100], desc[200];
    int priority;
    
    printf("Enter Place Name: ");
    fgets(place, sizeof(place), stdin);
    place[strcspn(place, "\n")] = 0;
    
    printf("Enter Priority (visit order): ");
    scanf("%d", &priority);
    while (getchar() != '\n');
    
    printf("Enter Description: ");
    fgets(desc, sizeof(desc), stdin);
    desc[strcspn(desc, "\n")] = 0;
    
    BSTNode* newNode = createBSTNode(place, priority, desc);
    if (newNode) {
        plan->itinerary = insertBST(plan->itinerary, newNode);
        printf("Place added to itinerary successfully!\n");
    }
}

void addExpenseToPlan() {
    int id;
    
    printf("\n--- Add Expense ---\n");
    printf("Enter Plan ID: ");
    scanf("%d", &id);
    while (getchar() != '\n');
    
    Plan* plan = searchPlanByID(planHead, id);
    if (!plan) {
        printf("Plan not found!\n");
        return;
    }
    
    char activity[100];
    float cost;
    
    printf("Enter Activity Name: ");
    fgets(activity, sizeof(activity), stdin);
    activity[strcspn(activity, "\n")] = 0;
    
    printf("Enter Cost: $");
    scanf("%f", &cost);
    while (getchar() != '\n');
    
    insertHeap(plan->expenses, activity, cost);
    printf("Expense added successfully!\n");
}

void addDestinationAndBuildGraph() {
    printf("\n--- Add Destination & Build Graph ---\n");
    printf("1. Add New Destination\n");
    printf("2. Add Edge (Connection) Between Destinations\n");
    printf("3. Add Destination to Existing Plan\n");
    printf("Enter choice: ");
    
    int choice;
    scanf("%d", &choice);
    while (getchar() != '\n');
    
    if (choice == 1) {
        char name[100];
        printf("Enter Destination Name: ");
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\n")] = 0;
        
        addDestination(globalGraph, name);
        
    } else if (choice == 2) {
        if (globalGraph->destCount < 2) {
            printf("Need at least 2 destinations to add an edge!\n");
            return;
        }
        
        displayGraphMenu();
        
        int src, dest, cost;
        printf("\nEnter Source Destination ID: ");
        scanf("%d", &src);
        
        printf("Enter Destination ID: ");
        scanf("%d", &dest);
        
        printf("Enter Cost/Distance: ");
        scanf("%d", &cost);
        while (getchar() != '\n');
        
        addEdge(globalGraph, src, dest, cost);
        
    } else if (choice == 3) {
        int planID, destID;
        
        printf("Enter Plan ID: ");
        scanf("%d", &planID);
        
        Plan* plan = searchPlanByID(planHead, planID);
        if (!plan) {
            printf("Plan not found!\n");
            return;
        }
        
        displayGraphMenu();
        
        printf("\nEnter Destination ID to add to plan: ");
        scanf("%d", &destID);
        while (getchar() != '\n');
        
        if (destID >= 0 && destID < MAX_DESTINATIONS && 
            globalGraph->destinations[destID].isActive) {
            addDestinationToPlan(plan, destID);
        } else {
            printf("Invalid destination ID!\n");
        }
        
    } else {
        printf("Invalid choice!\n");
    }
}

void findBestRoute() {
    if (globalGraph->destCount < 2) {
        printf("Need at least 2 destinations to find a route!\n");
        return;
    }
    
    printf("\n--- Find Best Route ---\n");
    displayGraphMenu();
    
    int src, dest;
    printf("\nEnter Source Destination ID: ");
    scanf("%d", &src);
    
    printf("Enter Destination ID: ");
    scanf("%d", &dest);
    while (getchar() != '\n');
    
    dijkstra(globalGraph, src, dest);
}

void displayAllPlansMenu() {
    displayAllPlans(planHead);
}

void displayGraphMenu() {
    displayGraph(globalGraph);
}

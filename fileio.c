#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fileio.h"

// Helper function to save BST nodes (preorder)
void saveBSTHelper(BSTNode* root, FILE* fp) {
    if (root == NULL) {
        fprintf(fp, "-1\n");  // Marker for NULL
        return;
    }
    
    fprintf(fp, "%d\n", root->priority);
    fprintf(fp, "%s\n", root->placeName);
    fprintf(fp, "%s\n", root->description);
    
    saveBSTHelper(root->left, fp);
    saveBSTHelper(root->right, fp);
}

// Helper function to load BST nodes
BSTNode* loadBSTHelper(FILE* fp) {
    int priority;
    if (fscanf(fp, "%d\n", &priority) != 1 || priority == -1) {
        return NULL;
    }
    
    char place[100], desc[200];
    fgets(place, sizeof(place), fp);
    place[strcspn(place, "\n")] = 0;  // Remove newline
    
    fgets(desc, sizeof(desc), fp);
    desc[strcspn(desc, "\n")] = 0;
    
    BSTNode* node = createBSTNode(place, priority, desc);
    if (node) {
        node->left = loadBSTHelper(fp);
        node->right = loadBSTHelper(fp);
    }
    
    return node;
}

// Save all plans to file
void savePlans(Plan* head) {
    FILE* fp = fopen(PLANS_FILE, "w");
    if (!fp) {
        printf("Error: Could not open file for saving plans.\n");
        return;
    }
    
    Plan* temp = head;
    int planCount = 0;
    
    // Count plans
    while (temp != NULL) {
        planCount++;
        temp = temp->next;
    }
    
    fprintf(fp, "%d\n", planCount);
    
    temp = head;
    while (temp != NULL) {
        // Save basic plan info
        fprintf(fp, "%d\n", temp->planID);
        fprintf(fp, "%s\n", temp->planName);
        fprintf(fp, "%s\n", temp->startDate);
        fprintf(fp, "%s\n", temp->endDate);
        fprintf(fp, "%.2f\n", temp->budget);
        
        // Save BST (itinerary)
        saveBSTHelper(temp->itinerary, fp);
        
        // Save heap (expenses)
        fprintf(fp, "%d\n", temp->expenses->size);
        for (int i = 0; i < temp->expenses->size; i++) {
            fprintf(fp, "%s\n", temp->expenses->data[i].activityName);
            fprintf(fp, "%.2f\n", temp->expenses->data[i].cost);
        }
        
        // Save destinations
        fprintf(fp, "%d\n", temp->destCount);
        for (int i = 0; i < temp->destCount; i++) {
            fprintf(fp, "%d\n", temp->destinations[i]);
        }
        
        temp = temp->next;
    }
    
    fclose(fp);
    printf("Plans saved successfully!\n");
}

// Load all plans from file
void loadPlans(Plan** head) {
    FILE* fp = fopen(PLANS_FILE, "r");
    if (!fp) {
        printf("No saved plans found. Starting fresh.\n");
        return;
    }
    
    int planCount;
    if (fscanf(fp, "%d\n", &planCount) != 1) {
        fclose(fp);
        return;
    }
    
    for (int i = 0; i < planCount; i++) {
        int id;
        char name[100], start[20], end[20];
        float budget;
        
        fscanf(fp, "%d\n", &id);
        fgets(name, sizeof(name), fp);
        name[strcspn(name, "\n")] = 0;
        
        fgets(start, sizeof(start), fp);
        start[strcspn(start, "\n")] = 0;
        
        fgets(end, sizeof(end), fp);
        end[strcspn(end, "\n")] = 0;
        
        fscanf(fp, "%f\n", &budget);
        
        Plan* plan = createPlan(id, name, start, end, budget);
        if (!plan) continue;
        
        // Load BST
        plan->itinerary = loadBSTHelper(fp);
        
        // Load heap
        int heapSize;
        fscanf(fp, "%d\n", &heapSize);
        for (int j = 0; j < heapSize; j++) {
            char activity[100];
            float cost;
            
            fgets(activity, sizeof(activity), fp);
            activity[strcspn(activity, "\n")] = 0;
            
            fscanf(fp, "%f\n", &cost);
            insertHeap(plan->expenses, activity, cost);
        }
        
        // Load destinations
        fscanf(fp, "%d\n", &plan->destCount);
        for (int j = 0; j < plan->destCount; j++) {
            fscanf(fp, "%d\n", &plan->destinations[j]);
        }
        
        insertPlan(head, plan);
    }
    
    fclose(fp);
    printf("Plans loaded successfully! (%d plans)\n", planCount);
}

// Save graph to file
void saveGraph(Graph* graph) {
    FILE* fp = fopen(GRAPH_FILE, "w");
    if (!fp) {
        printf("Error: Could not open file for saving graph.\n");
        return;
    }
    
    fprintf(fp, "%d\n", graph->destCount);
    
    // Save destinations
    for (int i = 0; i < MAX_DESTINATIONS; i++) {
        if (graph->destinations[i].isActive) {
            fprintf(fp, "%d\n", i);
            fprintf(fp, "%s\n", graph->destinations[i].name);
        }
    }
    
    // Save edges
    int edgeCount = 0;
    for (int i = 0; i < MAX_DESTINATIONS; i++) {
        if (!graph->destinations[i].isActive) continue;
        for (int j = i + 1; j < MAX_DESTINATIONS; j++) {
            if (!graph->destinations[j].isActive) continue;
            if (graph->adjMatrix[i][j] != INF && graph->adjMatrix[i][j] != 0) {
                edgeCount++;
            }
        }
    }
    
    fprintf(fp, "%d\n", edgeCount);
    
    for (int i = 0; i < MAX_DESTINATIONS; i++) {
        if (!graph->destinations[i].isActive) continue;
        for (int j = i + 1; j < MAX_DESTINATIONS; j++) {
            if (!graph->destinations[j].isActive) continue;
            if (graph->adjMatrix[i][j] != INF && graph->adjMatrix[i][j] != 0) {
                fprintf(fp, "%d %d %d\n", i, j, graph->adjMatrix[i][j]);
            }
        }
    }
    
    fclose(fp);
    printf("Graph saved successfully!\n");
}

// Load graph from file
void loadGraph(Graph* graph) {
    FILE* fp = fopen(GRAPH_FILE, "r");
    if (!fp) {
        printf("No saved graph found. Starting fresh.\n");
        return;
    }
    
    int destCount;
    fscanf(fp, "%d\n", &destCount);
    
    // Load destinations
    for (int i = 0; i < destCount; i++) {
        int id;
        char name[100];
        
        fscanf(fp, "%d\n", &id);
        fgets(name, sizeof(name), fp);
        name[strcspn(name, "\n")] = 0;
        
        graph->destinations[id].id = id;
        strcpy(graph->destinations[id].name, name);
        graph->destinations[id].isActive = 1;
    }
    graph->destCount = destCount;
    
    // Load edges
    int edgeCount;
    fscanf(fp, "%d\n", &edgeCount);
    
    for (int i = 0; i < edgeCount; i++) {
        int src, dest, cost;
        fscanf(fp, "%d %d %d\n", &src, &dest, &cost);
        graph->adjMatrix[src][dest] = cost;
        graph->adjMatrix[dest][src] = cost;
    }
    
    fclose(fp);
    printf("Graph loaded successfully! (%d destinations, %d edges)\n", 
           destCount, edgeCount);
}

// Save all data
void saveAllData(Plan* head, Graph* graph) {
    savePlans(head);
    saveGraph(graph);
}

// Load all data
void loadAllData(Plan** head, Graph* graph) {
    loadGraph(graph);
    loadPlans(head);
}

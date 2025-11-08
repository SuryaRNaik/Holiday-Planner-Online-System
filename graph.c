#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "graph.h"

Graph* globalGraph = NULL;

// Create a new graph
Graph* createGraph() {
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    if (!graph) {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    
    graph->destCount = 0;
    
    // Initialize all destinations as inactive
    for (int i = 0; i < MAX_DESTINATIONS; i++) {
        graph->destinations[i].isActive = 0;
        graph->destinations[i].id = i;
    }
    
    // Initialize adjacency matrix with INF
    for (int i = 0; i < MAX_DESTINATIONS; i++) {
        for (int j = 0; j < MAX_DESTINATIONS; j++) {
            if (i == j) {
                graph->adjMatrix[i][j] = 0;
            } else {
                graph->adjMatrix[i][j] = INF;
            }
        }
    }
    
    return graph;
}

// Add a destination to the graph
int addDestination(Graph* graph, const char* name) {
    if (graph->destCount >= MAX_DESTINATIONS) {
        printf("Maximum destinations reached!\n");
        return -1;
    }
    
    // Check if destination already exists
    for (int i = 0; i < MAX_DESTINATIONS; i++) {
        if (graph->destinations[i].isActive && 
            strcmp(graph->destinations[i].name, name) == 0) {
            printf("Destination '%s' already exists with ID: %d\n", name, i);
            return i;
        }
    }
    
    // Find first inactive slot
    for (int i = 0; i < MAX_DESTINATIONS; i++) {
        if (!graph->destinations[i].isActive) {
            graph->destinations[i].id = i;
            strcpy(graph->destinations[i].name, name);
            graph->destinations[i].isActive = 1;
            graph->destCount++;
            printf("Destination '%s' added with ID: %d\n", name, i);
            return i;
        }
    }
    
    return -1;
}

// Add an edge between two destinations
void addEdge(Graph* graph, int src, int dest, int cost) {
    if (src >= MAX_DESTINATIONS || dest >= MAX_DESTINATIONS || 
        src < 0 || dest < 0) {
        printf("Invalid destination IDs!\n");
        return;
    }
    
    if (!graph->destinations[src].isActive || !graph->destinations[dest].isActive) {
        printf("One or both destinations don't exist!\n");
        return;
    }
    
    graph->adjMatrix[src][dest] = cost;
    graph->adjMatrix[dest][src] = cost;  // Undirected graph
    printf("Edge added: %s <-> %s (Cost: %d)\n", 
           graph->destinations[src].name, 
           graph->destinations[dest].name, cost);
}

// Display the graph
void displayGraph(Graph* graph) {
    printf("\n========== DESTINATION GRAPH ==========\n");
    printf("Total Destinations: %d\n\n", graph->destCount);
    
    if (graph->destCount == 0) {
        printf("No destinations in the graph.\n");
        return;
    }
    
    printf("Destinations:\n");
    for (int i = 0; i < MAX_DESTINATIONS; i++) {
        if (graph->destinations[i].isActive) {
            printf("  ID %d: %s\n", i, graph->destinations[i].name);
        }
    }
    
    printf("\nConnections (Edges):\n");
    for (int i = 0; i < MAX_DESTINATIONS; i++) {
        if (!graph->destinations[i].isActive) continue;
        
        for (int j = i + 1; j < MAX_DESTINATIONS; j++) {
            if (!graph->destinations[j].isActive) continue;
            
            if (graph->adjMatrix[i][j] != INF && graph->adjMatrix[i][j] != 0) {
                printf("  %s <-> %s : Cost = %d\n", 
                       graph->destinations[i].name,
                       graph->destinations[j].name,
                       graph->adjMatrix[i][j]);
            }
        }
    }
    printf("========================================\n");
}

// Find minimum distance vertex
int minDistance(int dist[], int visited[], int n) {
    int min = INT_MAX, min_index = -1;
    
    for (int v = 0; v < n; v++) {
        if (!visited[v] && dist[v] < min) {
            min = dist[v];
            min_index = v;
        }
    }
    
    return min_index;
}

// Print path from source to destination
void printPath(int parent[], int j, Graph* graph) {
    if (parent[j] == -1) {
        printf("%s", graph->destinations[j].name);
        return;
    }
    
    printPath(parent, parent[j], graph);
    printf(" -> %s", graph->destinations[j].name);
}

// Dijkstra's algorithm to find shortest path
void dijkstra(Graph* graph, int src, int dest) {
    if (src < 0 || dest < 0 || src >= MAX_DESTINATIONS || dest >= MAX_DESTINATIONS) {
        printf("Invalid source or destination!\n");
        return;
    }
    
    if (!graph->destinations[src].isActive || !graph->destinations[dest].isActive) {
        printf("Source or destination doesn't exist!\n");
        return;
    }
    
    int dist[MAX_DESTINATIONS];
    int visited[MAX_DESTINATIONS];
    int parent[MAX_DESTINATIONS];
    
    // Initialize
    for (int i = 0; i < MAX_DESTINATIONS; i++) {
        dist[i] = INT_MAX;
        visited[i] = 0;
        parent[i] = -1;
    }
    
    dist[src] = 0;
    
    // Find shortest path for all vertices
    for (int count = 0; count < graph->destCount; count++) {
        int u = minDistance(dist, visited, MAX_DESTINATIONS);
        
        if (u == -1) break;
        
        visited[u] = 1;
        
        // Update dist values of adjacent vertices
        for (int v = 0; v < MAX_DESTINATIONS; v++) {
            if (!visited[v] && graph->adjMatrix[u][v] != INF && 
                dist[u] != INT_MAX && 
                dist[u] + graph->adjMatrix[u][v] < dist[v]) {
                dist[v] = dist[u] + graph->adjMatrix[u][v];
                parent[v] = u;
            }
        }
    }
    
    // Print result
    printf("\n========== BEST ROUTE (Dijkstra's Algorithm) ==========\n");
    printf("From: %s (ID: %d)\n", graph->destinations[src].name, src);
    printf("To: %s (ID: %d)\n", graph->destinations[dest].name, dest);
    
    if (dist[dest] == INT_MAX) {
        printf("\nNo path exists between these destinations!\n");
    } else {
        printf("\nShortest Distance: %d\n", dist[dest]);
        printf("Path: ");
        printPath(parent, dest, graph);
        printf("\n");
    }
    printf("========================================\n");
}

// Find destination by name
int findDestinationByName(Graph* graph, const char* name) {
    for (int i = 0; i < MAX_DESTINATIONS; i++) {
        if (graph->destinations[i].isActive && 
            strcmp(graph->destinations[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Free graph
void freeGraph(Graph* graph) {
    if (graph) {
        free(graph);
    }
}

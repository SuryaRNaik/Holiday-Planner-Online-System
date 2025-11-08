#ifndef GRAPH_H
#define GRAPH_H

#define MAX_DESTINATIONS 50
#define INF 999999

// Structure for a destination (city)
typedef struct {
    int id;
    char name[100];
    int isActive;  // 1 if destination exists, 0 otherwise
} Destination;

// Graph structure (adjacency matrix)
typedef struct {
    Destination destinations[MAX_DESTINATIONS];
    int adjMatrix[MAX_DESTINATIONS][MAX_DESTINATIONS];
    int destCount;
} Graph;

// Global graph
extern Graph* globalGraph;

// Function prototypes
Graph* createGraph();
int addDestination(Graph* graph, const char* name);
void addEdge(Graph* graph, int src, int dest, int cost);
void displayGraph(Graph* graph);
void dijkstra(Graph* graph, int src, int dest);
int findDestinationByName(Graph* graph, const char* name);
void freeGraph(Graph* graph);

#endif

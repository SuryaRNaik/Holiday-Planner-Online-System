#ifndef FILEIO_H
#define FILEIO_H

#include "plan.h"
#include "graph.h"

#define PLANS_FILE "plans.dat"
#define GRAPH_FILE "graph.dat"

// Function prototypes
void saveAllData(Plan* head, Graph* graph);
void loadAllData(Plan** head, Graph* graph);
void savePlans(Plan* head);
void loadPlans(Plan** head);
void saveGraph(Graph* graph);
void loadGraph(Graph* graph);

#endif

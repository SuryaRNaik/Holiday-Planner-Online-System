# Technical Specifications - Holiday Planner Online System

## System Overview

A CLI-based holiday planning system implementing multiple data structures for efficient management of vacation plans, itineraries, expenses, and destination routing.

---

## Data Structures

### 1. Linked List (Holiday Plans)

**Structure:**
```c
typedef struct Plan {
    int planID;
    char planName[100];
    char startDate[20];
    char endDate[20];
    float budget;
    BSTNode* itinerary;
    MaxHeap* expenses;
    int* destinations;
    int destCount;
    struct Plan* next;
} Plan;
```

**Operations:**
- `createPlan()` - O(1)
- `insertPlan()` - O(n) worst case
- `searchPlanByID()` - O(n)
- `searchPlanByName()` - O(n)
- `displayPlan()` - O(1)
- `freePlan()` - O(1)

**Use Case:** Store and manage multiple holiday plans dynamically

---

### 2. Binary Search Tree (Itinerary)

**Structure:**
```c
typedef struct BSTNode {
    char placeName[100];
    int priority;
    char description[200];
    struct BSTNode* left;
    struct BSTNode* right;
} BSTNode;
```

**Operations:**
- `insertBST()` - O(log n) average, O(n) worst
- `searchBST()` - O(log n) average, O(n) worst
- `inorderTraversal()` - O(n)
- `freeBST()` - O(n)

**Key Feature:** Priority-based ordering (visit sequence)

**Traversal:** Inorder gives sorted priority output

---

### 3. Max Heap (Expenses)

**Structure:**
```c
typedef struct {
    char activityName[100];
    float cost;
} Expense;

typedef struct {
    Expense data[MAX_HEAP_SIZE];
    int size;
} MaxHeap;
```

**Operations:**
- `insertHeap()` - O(log n)
- `heapifyUp()` - O(log n)
- `heapifyDown()` - O(log n)
- `displayTop3Expenses()` - O(1) for top, O(log n) for extraction

**Key Feature:** Maintains max element at root for quick access to highest expenses

**Capacity:** 100 expenses per plan

---

### 4. Graph (Destinations)

**Structure:**
```c
typedef struct {
    int id;
    char name[100];
    int isActive;
} Destination;

typedef struct {
    Destination destinations[MAX_DESTINATIONS];
    int adjMatrix[MAX_DESTINATIONS][MAX_DESTINATIONS];
    int destCount;
} Graph;
```

**Representation:** Adjacency Matrix

**Operations:**
- `addDestination()` - O(1)
- `addEdge()` - O(1)
- `displayGraph()` - O(V²)

**Properties:**
- Undirected graph
- Weighted edges (costs/distances)
- Maximum 50 destinations

---

### 5. Dijkstra's Algorithm

**Implementation:**
```c
void dijkstra(Graph* graph, int src, int dest)
```

**Complexity:** O(V²) using adjacency matrix

**Features:**
- Finds shortest path between two destinations
- Displays complete path and total cost
- Handles disconnected graphs gracefully

**Algorithm Steps:**
1. Initialize distances to infinity
2. Set source distance to 0
3. For each vertex, find minimum distance unvisited vertex
4. Update distances of adjacent vertices
5. Reconstruct path using parent array

---

## File I/O System

### Save Operations

**Plans File (plans.dat):**
```
Format:
- Plan count
- For each plan:
  - Basic info (ID, name, dates, budget)
  - BST structure (preorder traversal)
  - Heap data (all expenses)
  - Destination IDs
```

**Graph File (graph.dat):**
```
Format:
- Destination count
- Destination list (ID, name)
- Edge count
- Edge list (src, dest, cost)
```

**Functions:**
- `savePlans()` - Saves all plans with nested structures
- `loadPlans()` - Reconstructs plans from file
- `saveGraph()` - Saves graph structure
- `loadGraph()` - Reconstructs graph
- `saveBSTHelper()` - Recursive BST serialization
- `loadBSTHelper()` - Recursive BST reconstruction

---

## Memory Management

### Dynamic Allocation

**Plan Creation:**
```c
Plan* newPlan = (Plan*)malloc(sizeof(Plan));
newPlan->expenses = createMaxHeap();
newPlan->destinations = malloc(MAX_DESTINATIONS * sizeof(int));
```

**BST Nodes:**
```c
BSTNode* node = (BSTNode*)malloc(sizeof(BSTNode));
```

**Heap:**
```c
MaxHeap* heap = (MaxHeap*)malloc(sizeof(MaxHeap));
```

**Graph:**
```c
Graph* graph = (Graph*)malloc(sizeof(Graph));
```

### Deallocation

**Cleanup on Exit:**
- `freeAllPlans()` - Frees linked list
- `freeBST()` - Recursive tree deletion
- `freeHeap()` - Frees heap structure
- `freeGraph()` - Frees graph structure

**Memory Safety:**
- All malloc calls checked for NULL
- Proper cleanup before program exit
- No memory leaks in normal operation

---

## Module Breakdown

### main.c (9161 bytes)
- Menu-driven interface
- User input handling
- Function orchestration
- 9 menu options

### plan.c (4552 bytes)
- Linked list operations
- Plan CRUD operations
- Display functions
- 10 functions

### bst.c (2020 bytes)
- BST operations
- Tree traversal
- Node management
- 6 functions

### heap.c (2543 bytes)
- Max heap operations
- Heapify algorithms
- Top-K retrieval
- 6 functions

### graph.c (6621 bytes)
- Graph operations
- Dijkstra's algorithm
- Path reconstruction
- 9 functions

### fileio.c (6886 bytes)
- Serialization
- Deserialization
- File handling
- 10 functions

---

## Complexity Analysis

### Time Complexity

| Operation | Complexity | Notes |
|-----------|-----------|-------|
| Insert Plan | O(n) | Append to linked list |
| Search Plan | O(n) | Linear search |
| Insert Itinerary | O(log n) | BST insertion (avg) |
| Insert Expense | O(log n) | Heap insertion |
| Add Destination | O(1) | Array access |
| Add Edge | O(1) | Matrix update |
| Find Route | O(V²) | Dijkstra with matrix |
| Display Plan | O(n + h) | n=itinerary, h=heap |
| Save Data | O(n × m) | n=plans, m=avg nodes |
| Load Data | O(n × m) | Reconstruction |

### Space Complexity

| Component | Space | Notes |
|-----------|-------|-------|
| Plan Node | O(1) | Fixed size |
| BST | O(n) | n = places |
| Heap | O(n) | n = expenses (max 100) |
| Graph | O(V²) | Adjacency matrix |
| Total | O(P + V² + Σ(Bi + Hi)) | P=plans, V=vertices, B=BST nodes, H=heap size |

---

## Constraints

### System Limits
- Maximum Plans: Unlimited (linked list)
- Maximum Destinations: 50
- Maximum Expenses per Plan: 100
- Maximum String Lengths:
  - Plan Name: 100 chars
  - Place Name: 100 chars
  - Description: 200 chars
  - Destination Name: 100 chars
  - Activity Name: 100 chars
  - Date: 20 chars

### Input Validation
- Plan ID uniqueness checked
- Destination ID bounds checked
- BST priority uniqueness enforced
- Heap capacity checked
- Graph connectivity verified for routes

---

## Error Handling

### File Operations
- File open failures handled gracefully
- Missing files create new data
- Corrupted data skipped with warnings

### Memory Operations
- malloc failures reported
- NULL pointer checks before access
- Safe deallocation

### User Input
- Invalid menu choices rejected
- Type mismatches handled
- Buffer overflow prevention

---

## Compilation

### Compiler Requirements
- GCC 6.3.0 or later
- C99 standard support
- Windows/Linux/macOS compatible

### Compilation Flags
```bash
-Wall          # All warnings
-Wextra        # Extra warnings
-std=c99       # C99 standard
```

### Build Process
```bash
1. Compile each .c file to .o
2. Link all .o files
3. Generate executable
```

---

## Performance Characteristics

### Best Use Cases
- Small to medium datasets (< 1000 plans)
- Moderate destination networks (< 50 cities)
- Interactive CLI usage
- Educational demonstrations

### Scalability Limitations
- O(V²) Dijkstra limits large graphs
- Linked list search is linear
- Adjacency matrix wastes space for sparse graphs

### Optimization Opportunities
- Hash table for plan lookup
- Adjacency list for sparse graphs
- Fibonacci heap for Dijkstra
- Balanced BST (AVL/Red-Black)

---

## Testing Recommendations

### Unit Tests
- Test each data structure independently
- Verify edge cases (empty, full, single element)
- Test memory allocation/deallocation

### Integration Tests
- Test file save/load cycle
- Verify data integrity across operations
- Test menu flow

### Stress Tests
- Maximum capacity scenarios
- Large graph pathfinding
- Many plans with complex data

---

## Future Enhancements

### Potential Features
1. Delete/Update plan operations
2. Multiple route options (K-shortest paths)
3. Date-based filtering
4. Budget optimization
5. Export to CSV/JSON
6. GUI interface
7. Multi-user support
8. Cloud sync

### Algorithm Improvements
1. A* for faster pathfinding
2. AVL tree for balanced itinerary
3. Hash table for O(1) plan lookup
4. Adjacency list for sparse graphs

---

## Dependencies

### Standard Libraries
```c
#include <stdio.h>      // I/O operations
#include <stdlib.h>     // Memory allocation
#include <string.h>     // String operations
#include <limits.h>     // INT_MAX for Dijkstra
```

### No External Dependencies
- Pure C implementation
- No third-party libraries
- Portable across platforms

---

## Code Quality

### Metrics
- Total Lines of Code: ~2,500
- Number of Functions: 50+
- Modular Design: 6 modules
- Comments: Comprehensive
- Code Style: Consistent

### Best Practices
- ✅ Modular architecture
- ✅ Clear function names
- ✅ Comprehensive comments
- ✅ Error handling
- ✅ Memory management
- ✅ Input validation
- ✅ Const correctness

---

## Educational Value

### Concepts Demonstrated
1. **Data Structures:**
   - Linked Lists
   - Binary Search Trees
   - Heaps
   - Graphs

2. **Algorithms:**
   - Tree traversals
   - Heap operations
   - Dijkstra's shortest path
   - Graph algorithms

3. **Programming Concepts:**
   - Modular design
   - File I/O
   - Dynamic memory
   - Pointers
   - Structures
   - Recursion

4. **Software Engineering:**
   - Separation of concerns
   - Header files
   - Makefiles
   - Documentation

---

**Version:** 1.0  
**Language:** C (C99)  
**Platform:** Cross-platform (Windows/Linux/macOS)  
**License:** Educational Use

# Holiday Planner - Complete Usage Guide

## Quick Start

1. **Compile the project:**
   ```bash
   gcc -Wall -Wextra -std=c99 -o holiday_planner.exe main.c plan.c bst.c heap.c graph.c fileio.c
   ```

2. **Run the program:**
   ```bash
   ./holiday_planner.exe
   ```

## Step-by-Step Tutorial

### Example Scenario: Planning a European Vacation

#### Step 1: Create a Holiday Plan

```
Main Menu → Option 1 (Insert New Plan)

Enter Plan ID: 1
Enter Plan Name: European Adventure
Enter Start Date (DD/MM/YYYY): 01/06/2024
Enter End Date (DD/MM/YYYY): 15/06/2024
Enter Budget: $5000
```

**Result:** Plan created with ID 1

---

#### Step 2: Add Destinations to Graph

```
Main Menu → Option 5 (Add Destination + Build Graph) → Option 1

Enter Destination Name: Paris
```

Repeat for more cities:
- London (ID will be 1)
- Rome (ID will be 2)
- Barcelona (ID will be 3)

**Result:** 4 destinations added to the global graph

---

#### Step 3: Connect Destinations (Add Edges)

```
Main Menu → Option 5 → Option 2

Enter Source Destination ID: 0 (Paris)
Enter Destination ID: 1 (London)
Enter Cost/Distance: 350
```

Add more connections:
- Paris (0) ↔ Rome (2): 800
- Paris (0) ↔ Barcelona (3): 650
- London (1) ↔ Rome (2): 900
- Rome (2) ↔ Barcelona (3): 550

**Result:** Graph with weighted edges created

---

#### Step 4: Link Destinations to Your Plan

```
Main Menu → Option 5 → Option 3

Enter Plan ID: 1
Enter Destination ID to add to plan: 0 (Paris)
```

Repeat for destinations: 1 (London), 2 (Rome), 3 (Barcelona)

**Result:** All destinations linked to Plan 1

---

#### Step 5: Add Places to Itinerary (BST)

```
Main Menu → Option 3 (Add Place to Itinerary)

Enter Plan ID: 1
Enter Place Name: Eiffel Tower
Enter Priority (visit order): 1
Enter Description: Iconic landmark in Paris
```

Add more places:
- Priority 2: Louvre Museum - World's largest art museum
- Priority 3: Big Ben - Historic clock tower in London
- Priority 4: Colosseum - Ancient Roman amphitheater
- Priority 5: Sagrada Familia - Gaudi's masterpiece in Barcelona

**Result:** Itinerary stored in BST, will display in priority order

---

#### Step 6: Add Expenses (Max Heap)

```
Main Menu → Option 4 (Add Expense)

Enter Plan ID: 1
Enter Activity Name: Flight Tickets
Enter Cost: $1200
```

Add more expenses:
- Hotel Accommodation: $1500
- Eiffel Tower Tickets: $150
- Museum Passes: $200
- Fine Dining: $400
- Local Transport: $100

**Result:** Expenses tracked in max heap

---

#### Step 7: View Your Complete Plan

```
Main Menu → Option 2 (Search / Display Plan)

Choose: 1 (Search by ID)
Enter Plan ID: 1
```

**Output:**
```
========================================
Plan ID: 1
Plan Name: European Adventure
Start Date: 01/06/2024
End Date: 15/06/2024
Budget: $5000.00
========================================

--- Itinerary (Places to Visit) ---
Priority 1: Eiffel Tower - Iconic landmark in Paris
Priority 2: Louvre Museum - World's largest art museum
Priority 3: Big Ben - Historic clock tower in London
Priority 4: Colosseum - Ancient Roman amphitheater
Priority 5: Sagrada Familia - Gaudi's masterpiece in Barcelona

--- Top 3 Expensive Activities ---
1. Hotel Accommodation - $1500.00
2. Flight Tickets - $1200.00
3. Fine Dining - $400.00

--- Destinations in this Plan ---
1. Paris (ID: 0)
2. London (ID: 1)
3. Rome (ID: 2)
4. Barcelona (ID: 3)
========================================
```

---

#### Step 8: Find Best Route Between Cities

```
Main Menu → Option 6 (Find Best Route)

Enter Source Destination ID: 0 (Paris)
Enter Destination ID: 2 (Rome)
```

**Output:**
```
========== BEST ROUTE (Dijkstra's Algorithm) ==========
From: Paris (ID: 0)
To: Rome (ID: 2)

Shortest Distance: 800
Path: Paris -> Rome
========================================
```

Try another route:
```
Source: 1 (London)
Destination: 3 (Barcelona)

Output:
Shortest Distance: 1450
Path: London -> Rome -> Barcelona
```

---

#### Step 9: View All Plans

```
Main Menu → Option 7 (Display All Plans)
```

Shows summary of all created plans.

---

#### Step 10: View Complete Graph

```
Main Menu → Option 8 (Display Destination Graph)
```

**Output:**
```
========== DESTINATION GRAPH ==========
Total Destinations: 4

Destinations:
  ID 0: Paris
  ID 1: London
  ID 2: Rome
  ID 3: Barcelona

Connections (Edges):
  Paris <-> London : Cost = 350
  Paris <-> Rome : Cost = 800
  Paris <-> Barcelona : Cost = 650
  London <-> Rome : Cost = 900
  Rome <-> Barcelona : Cost = 550
========================================
```

---

#### Step 11: Save and Exit

```
Main Menu → Option 9 (Save & Exit)
```

**Result:** All data saved to `plans.dat` and `graph.dat`

---

## Data Structures in Action

### 1. **Linked List** (Plans)
- Each plan is a node in a singly linked list
- Allows dynamic addition of plans
- Sequential access for searching

### 2. **Binary Search Tree** (Itinerary)
- Places stored by priority (visit order)
- Inorder traversal gives sorted output
- Efficient searching by priority

### 3. **Max Heap** (Expenses)
- Root always contains maximum expense
- Efficiently retrieves top 3 expenses
- O(log n) insertion

### 4. **Graph** (Destinations)
- Adjacency matrix representation
- Weighted edges (costs/distances)
- Supports Dijkstra's algorithm

### 5. **Dijkstra's Algorithm**
- Finds shortest path between destinations
- Greedy approach
- Time complexity: O(V²) with adjacency matrix

---

## File Persistence

### Data Files Created

1. **plans.dat**
   - Stores all plans
   - Includes BST structure (preorder)
   - Includes heap data
   - Includes destination references

2. **graph.dat**
   - Stores all destinations
   - Stores all edges with weights
   - Reconstructed on load

### Auto-Save/Load
- Data automatically loaded on startup
- Data automatically saved on exit (Option 9)
- Manual save not required

---

## Tips and Best Practices

1. **Plan IDs**: Use unique sequential IDs (1, 2, 3...)
2. **Priorities**: Use sequential numbers for itinerary (1, 2, 3...)
3. **Destinations**: Add all destinations before creating edges
4. **Edges**: Ensure both destinations exist before adding edge
5. **Routes**: Graph must be connected for routes to exist

---

## Common Operations

### Create Multiple Plans
You can create multiple vacation plans and manage them separately.

### Search Plans
- By ID: Fast direct access
- By Name: Sequential search through linked list

### Modify Plans
- Add more places to itinerary anytime
- Add more expenses anytime
- Link more destinations anytime

### Graph Operations
- Add destinations dynamically
- Add edges between any two destinations
- Find routes between any connected destinations

---

## Error Handling

The system handles:
- Duplicate Plan IDs
- Invalid destination IDs
- Non-existent plans
- Disconnected graph routes
- Full heap (max 100 expenses)
- Invalid input types

---

## Advanced Features

### Multiple Plans
Create different plans for different trips:
- Plan 1: European Adventure
- Plan 2: Asian Tour
- Plan 3: American Road Trip

Each plan has independent:
- Itinerary (BST)
- Expenses (Heap)
- Destination subset

### Shared Graph
All plans share the same global destination graph, making it easy to:
- Reuse destinations across plans
- Compare routes for different trips
- Build comprehensive travel network

---

## Compilation Options

### Debug Mode
```bash
gcc -Wall -Wextra -std=c99 -g -o holiday_planner.exe main.c plan.c bst.c heap.c graph.c fileio.c
```

### Optimized Build
```bash
gcc -Wall -Wextra -std=c99 -O2 -o holiday_planner.exe main.c plan.c bst.c heap.c graph.c fileio.c
```

### Using Makefile
```bash
make          # Build
make run      # Build and run
make clean    # Remove object files
make cleandata # Remove data files
```

---

## Troubleshooting

### Program won't compile
- Ensure GCC is installed: `gcc --version`
- Check all .c and .h files are present
- Verify file permissions

### Data not saving
- Check write permissions in directory
- Ensure you exit with Option 9 (not Ctrl+C)

### Routes not found
- Verify destinations are connected with edges
- Check destination IDs are correct
- Ensure graph is not disconnected

---

## Project Structure Summary

```
Holiday-Planner-Online-System/
├── main.c          → Menu system and user interface
├── plan.c/h        → Linked list of holiday plans
├── bst.c/h         → Binary search tree for itinerary
├── heap.c/h        → Max heap for expense tracking
├── graph.c/h       → Graph structure and Dijkstra's algorithm
├── fileio.c/h      → Save/load functionality
├── Makefile        → Build automation
├── README.md       → Project overview
└── USAGE_GUIDE.md  → This file
```

---

## Learning Outcomes

This project demonstrates:
- ✅ Linked list implementation and traversal
- ✅ Binary search tree insertion and traversal
- ✅ Max heap operations (insert, heapify)
- ✅ Graph representation (adjacency matrix)
- ✅ Dijkstra's shortest path algorithm
- ✅ File I/O in C
- ✅ Modular programming
- ✅ Dynamic memory management
- ✅ Menu-driven CLI application

---

**Enjoy planning your holidays! 🌍✈️**

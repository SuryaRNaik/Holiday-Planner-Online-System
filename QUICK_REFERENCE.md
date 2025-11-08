# Quick Reference Card - Holiday Planner

## Compilation Commands

```bash
# Full build
gcc -Wall -Wextra -std=c99 -o holiday_planner.exe main.c plan.c bst.c heap.c graph.c fileio.c

# Using Makefile
make              # Compile
make run          # Compile and run
make clean        # Remove object files
make cleandata    # Remove data files
```

## Run Program

```bash
./holiday_planner.exe    # Windows
./holiday_planner        # Linux/Mac
```

---

## Menu Options Quick Guide

| Option | Function | Data Structure Used |
|--------|----------|-------------------|
| 1 | Insert New Plan | Linked List |
| 2 | Search/Display Plan | Linked List |
| 3 | Add Place to Itinerary | BST |
| 4 | Add Expense | Max Heap |
| 5 | Add Destination/Edge | Graph |
| 6 | Find Best Route | Dijkstra's Algorithm |
| 7 | Display All Plans | Linked List |
| 8 | Display Graph | Graph |
| 9 | Save & Exit | File I/O |

---

## Typical Workflow

```
1. Create Plan (Option 1)
   ↓
2. Add Destinations to Graph (Option 5 → 1)
   ↓
3. Connect Destinations (Option 5 → 2)
   ↓
4. Link Destinations to Plan (Option 5 → 3)
   ↓
5. Add Places to Itinerary (Option 3)
   ↓
6. Add Expenses (Option 4)
   ↓
7. View Plan (Option 2)
   ↓
8. Find Routes (Option 6)
   ↓
9. Save & Exit (Option 9)
```

---

## Data Structures Cheat Sheet

### Linked List (Plans)
```
Operation          | Complexity
-------------------|------------
Insert             | O(n)
Search by ID       | O(n)
Search by Name     | O(n)
Display            | O(1)
```

### BST (Itinerary)
```
Operation          | Complexity
-------------------|------------
Insert             | O(log n) avg
Search             | O(log n) avg
Inorder Traversal  | O(n)
```

### Max Heap (Expenses)
```
Operation          | Complexity
-------------------|------------
Insert             | O(log n)
Get Max            | O(1)
Extract Max        | O(log n)
```

### Graph (Destinations)
```
Operation          | Complexity
-------------------|------------
Add Vertex         | O(1)
Add Edge           | O(1)
Dijkstra           | O(V²)
```

---

## File Structure

```
plan.h/c      → Linked list of plans
bst.h/c       → Binary search tree for itinerary
heap.h/c      → Max heap for expenses
graph.h/c     → Graph and Dijkstra's algorithm
fileio.h/c    → Save/load operations
main.c        → Menu interface
```

---

## Key Functions

### Plan Operations
```c
createPlan(id, name, start, end, budget)
insertPlan(&head, newPlan)
searchPlanByID(head, id)
searchPlanByName(head, name)
displayPlan(plan)
```

### BST Operations
```c
createBSTNode(place, priority, desc)
insertBST(root, newNode)
searchBST(root, priority)
inorderTraversal(root)
```

### Heap Operations
```c
createMaxHeap()
insertHeap(heap, activity, cost)
displayTop3Expenses(heap)
```

### Graph Operations
```c
createGraph()
addDestination(graph, name)
addEdge(graph, src, dest, cost)
dijkstra(graph, src, dest)
```

### File I/O
```c
saveAllData(planHead, globalGraph)
loadAllData(&planHead, globalGraph)
```

---

## Common Issues & Solutions

| Problem | Solution |
|---------|----------|
| Plan not found | Check Plan ID is correct |
| Route not found | Ensure destinations are connected |
| Duplicate priority | Use unique priorities for BST |
| Heap full | Max 100 expenses per plan |
| Compilation error | Check all files present |
| Data not saved | Exit with Option 9 |

---

## Input Format Examples

### Plan Details
```
ID: 1
Name: Summer Vacation
Start: 01/06/2024
End: 15/06/2024
Budget: 5000
```

### Itinerary Entry
```
Place: Eiffel Tower
Priority: 1
Description: Iconic Paris landmark
```

### Expense Entry
```
Activity: Flight Tickets
Cost: 1200
```

### Destination
```
Name: Paris
```

### Edge
```
Source ID: 0
Destination ID: 1
Cost: 350
```

---

## Limits

```
Max Plans:           Unlimited
Max Destinations:    50
Max Expenses/Plan:   100
Plan Name:           100 chars
Place Name:          100 chars
Description:         200 chars
```

---

## Data Files

```
plans.dat   → All plans with BST and heap data
graph.dat   → All destinations and edges
```

**Auto-saved on exit (Option 9)**  
**Auto-loaded on startup**

---

## Example Session

```bash
# Start
./holiday_planner.exe

# Create plan
Menu → 1
ID: 1, Name: Euro Trip, Dates: 01/06-15/06, Budget: 5000

# Add destinations
Menu → 5 → 1
Paris, London, Rome

# Add edges
Menu → 5 → 2
Paris-London: 350, Paris-Rome: 800

# Add to itinerary
Menu → 3
Plan 1: Eiffel Tower (Priority 1)

# Add expense
Menu → 4
Plan 1: Hotels - $1500

# View plan
Menu → 2
Shows complete plan details

# Find route
Menu → 6
Paris to Rome: Shows shortest path

# Exit
Menu → 9
Data saved!
```

---

## Keyboard Shortcuts

```
Enter number → Select menu option
Enter → Continue after operation
Ctrl+C → Force quit (data NOT saved)
```

---

## Tips

✅ Always use Option 9 to exit (saves data)  
✅ Use sequential IDs for plans (1, 2, 3...)  
✅ Use sequential priorities for itinerary  
✅ Add all destinations before creating edges  
✅ Check graph display before finding routes  

---

**For detailed information, see:**
- `README.md` - Project overview
- `USAGE_GUIDE.md` - Step-by-step tutorial
- `TECHNICAL_SPECS.md` - Technical details

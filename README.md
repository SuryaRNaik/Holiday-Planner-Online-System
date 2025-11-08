# Holiday Planner Online System

A comprehensive C-based CLI application for managing holiday plans using multiple data structures.

## Features

### Data Structures Implemented
- **Linked List**: Stores holiday plans
- **Binary Search Tree (BST)**: Manages itinerary (places to visit in order)
- **Max Heap**: Tracks expenses and retrieves top 3 most expensive activities
- **Graph**: Represents destinations with weighted edges (distances/costs)
- **Dijkstra's Algorithm**: Finds the shortest/cheapest route between destinations

### Functionality

1. **Insert New Plan**
   - Create a holiday plan with ID, name, dates, and budget
   - Each plan has its own BST, heap, and destination subset

2. **Search/Display Plan**
   - Search by Plan ID or Name
   - View complete plan details including:
     - Basic information
     - Itinerary (inorder BST traversal)
     - Top 3 expenses from max heap
     - Associated destinations

3. **Add Place to Itinerary**
   - Add places to visit with priority
   - Stored in BST for ordered traversal

4. **Add Expense**
   - Track activity costs
   - Max heap automatically maintains top expenses

5. **Add Destination & Build Graph**
   - Add new destinations (cities)
   - Create connections with costs
   - Link destinations to specific plans

6. **Find Best Route**
   - Uses Dijkstra's algorithm
   - Finds shortest path between two destinations
   - Displays route and total cost

7. **File Handling**
   - Auto-save on exit
   - Auto-load on startup
   - Persistent storage for plans and graph

## Project Structure

```
Holiday-Planner-Online-System/
├── main.c          # Menu-driven interface
├── plan.c/h        # Linked list operations
├── bst.c/h         # Binary Search Tree for itinerary
├── heap.c/h        # Max heap for expenses
├── graph.c/h       # Graph and Dijkstra's algorithm
├── fileio.c/h      # File I/O operations
├── Makefile        # Build configuration
└── README.md       # This file
```

## Compilation & Execution

### Using Makefile (Recommended)

```bash
# Compile the project
make

# Run the program
make run

# Clean build files
make clean

# Clean data files
make cleandata
```

### Manual Compilation

```bash
gcc -Wall -Wextra -std=c99 -o holiday_planner main.c plan.c bst.c heap.c graph.c fileio.c
./holiday_planner
```

### Windows

```bash
gcc -Wall -Wextra -std=c99 -o holiday_planner.exe main.c plan.c bst.c heap.c graph.c fileio.c
holiday_planner.exe
```

## Usage Example

1. **Start the program**
   ```
   ./holiday_planner
   ```

2. **Create a new plan**
   - Select option 1
   - Enter plan details (ID, name, dates, budget)

3. **Add destinations to graph**
   - Select option 5 → 1
   - Add cities (e.g., Paris, London, Rome)

4. **Connect destinations**
   - Select option 5 → 2
   - Add edges with costs between cities

5. **Add places to itinerary**
   - Select option 3
   - Add places with priorities (1, 2, 3...)

6. **Add expenses**
   - Select option 4
   - Record activity costs

7. **Find best route**
   - Select option 6
   - Enter source and destination IDs
   - View optimal path and cost

8. **Save and exit**
   - Select option 9
   - All data saved automatically

## Data Files

- `plans.dat`: Stores all holiday plans with itineraries and expenses
- `graph.dat`: Stores destination graph with edges

## Key Concepts Demonstrated

- **Modular Programming**: Separate files for each module
- **Dynamic Memory Management**: malloc/free operations
- **Linked List**: Plan management
- **BST**: Ordered itinerary storage
- **Max Heap**: Priority-based expense tracking
- **Graph Theory**: Destination network
- **Dijkstra's Algorithm**: Shortest path finding
- **File I/O**: Data persistence

## Requirements

- GCC compiler (C99 standard or later)
- Make (optional, for using Makefile)
- Terminal/Command Prompt

## Author

DSA Mini Project - Holiday Planner Online System

## License

Educational project for demonstrating data structures and algorithms in C.

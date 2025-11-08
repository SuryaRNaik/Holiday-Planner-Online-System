# Holiday Planner - Web Version

A modern, browser-based holiday planning system implementing multiple data structures with a beautiful UI.

## 🚀 Quick Start

Simply open `index.html` in your web browser. No installation or server required!

```bash
# Navigate to the web folder
cd web

# Open in browser (Windows)
start index.html

# Or just double-click index.html
```

## ✨ Features

### 📋 Plans Management
- Create unlimited holiday plans
- Track budget, dates, and details
- View all plans in beautiful cards
- Delete plans when needed

### 🗺️ Itinerary (Binary Search Tree)
- Add places to visit with priorities
- Automatic ordering by priority
- View itinerary in sorted order
- Add descriptions for each place

### 💰 Expense Tracking (Max Heap)
- Record all expenses
- Automatically see top 3 most expensive items
- View all expenses sorted by cost
- Track spending per plan

### 🌍 Destination Network (Graph)
- Add destinations (cities)
- Connect destinations with costs/distances
- Visual graph representation
- Interactive canvas display

### 🛣️ Route Finding (Dijkstra's Algorithm)
- Find shortest/cheapest route between destinations
- Visual path display
- Shows total distance/cost
- Handles disconnected graphs

### 💾 Auto-Save
- All data saved to browser localStorage
- Automatic persistence
- No manual save needed
- Data survives browser refresh

## 🎨 UI Features

- **Modern Design**: Clean, professional interface
- **Responsive**: Works on desktop and mobile
- **Interactive**: Smooth animations and transitions
- **Color-Coded**: Different colors for different sections
- **Modal Dialogs**: Clean forms for data entry
- **Real-time Updates**: Instant feedback on all actions

## 📊 Data Structures Implemented

### 1. Linked List
```javascript
class PlanNode {
    id, name, startDate, endDate, budget
    itinerary (BST)
    expenses (MaxHeap)
    destinations (Array)
    next (PlanNode)
}
```

### 2. Binary Search Tree
```javascript
class BSTNode {
    placeName, priority, description
    left, right (BSTNode)
}
```

### 3. Max Heap
```javascript
class MaxHeap {
    heap: Array of {activityName, cost}
    insert(), getTop3(), heapifyUp(), heapifyDown()
}
```

### 4. Graph
```javascript
class Graph {
    destinations: Map (id -> {id, name, x, y})
    adjMatrix: Map of Maps (adjacency matrix)
    dijkstra() - shortest path algorithm
}
```

## 🎯 How to Use

### Creating a Plan
1. Click **"+ New Plan"** button
2. Fill in plan details (name, dates, budget)
3. Click **"Create Plan"**

### Adding Places to Itinerary
1. Go to **"Itinerary"** tab
2. Click **"+ Add Place"**
3. Select plan, enter place name, priority, and description
4. Places automatically sorted by priority

### Adding Expenses
1. Go to **"Expenses"** tab
2. Click **"+ Add Expense"**
3. Select plan, enter activity name and cost
4. Top 3 expenses automatically displayed

### Building Destination Network
1. Go to **"Destinations"** tab
2. Click **"+ Add Destination"** to add cities
3. Click **"+ Add Connection"** to connect cities with costs
4. View visual graph representation

### Finding Best Route
1. Go to **"Routes"** tab
2. Select source and destination
3. Click **"Find Route"**
4. View shortest path and total cost

## 🔧 Technical Details

### File Structure
```
web/
├── index.html    # Main HTML structure
├── styles.css    # All styling and animations
├── app.js        # Data structures and logic
└── README.md     # This file
```

### Browser Compatibility
- ✅ Chrome (recommended)
- ✅ Firefox
- ✅ Edge
- ✅ Safari
- ✅ Opera

### Storage
- Uses browser's localStorage
- Data persists across sessions
- No server required
- Automatic save on changes

### Performance
- Efficient algorithms
- O(log n) BST operations
- O(log n) heap operations
- O(V²) Dijkstra implementation
- Smooth 60fps animations

## 🎨 Color Scheme

- **Primary**: Indigo (#4F46E5)
- **Secondary**: Green (#10B981)
- **Background**: Light Gray (#F9FAFB)
- **Text**: Dark Gray (#111827)
- **Accents**: Various gradients

## 📱 Responsive Design

The application is fully responsive and works on:
- 💻 Desktop (1400px+)
- 💻 Laptop (1024px+)
- 📱 Tablet (768px+)
- 📱 Mobile (320px+)

## 🚀 Advanced Features

### Graph Visualization
- Interactive canvas drawing
- Nodes represent destinations
- Edges show connections with costs
- Random positioning for visual clarity

### Smart Selects
- Dropdowns auto-populate with plans/destinations
- Context-aware options
- Validation for duplicate entries

### Real-time Statistics
- Total plans counter
- Total destinations counter
- Updates automatically

## 🎓 Educational Value

This project demonstrates:
- ✅ Linked List implementation in JavaScript
- ✅ Binary Search Tree with inorder traversal
- ✅ Max Heap with heapify operations
- ✅ Graph with adjacency matrix
- ✅ Dijkstra's shortest path algorithm
- ✅ DOM manipulation
- ✅ Event handling
- ✅ LocalStorage API
- ✅ Canvas API for graphics
- ✅ Modern CSS (Flexbox, Grid)
- ✅ Responsive design

## 🐛 Error Handling

- Validates all form inputs
- Prevents duplicate priorities in BST
- Checks for valid graph connections
- Handles disconnected graphs gracefully
- Confirms destructive actions

## 💡 Tips

1. **Start with Destinations**: Add all destinations before creating plans
2. **Connect Destinations**: Add edges to enable route finding
3. **Use Sequential Priorities**: Use 1, 2, 3... for itinerary priorities
4. **Check Top Expenses**: Monitor your top 3 expenses to stay on budget
5. **Find Routes**: Use route finder to optimize travel costs

## 🔄 Data Persistence

Data is automatically saved to localStorage when:
- Creating/deleting plans
- Adding itinerary items
- Adding expenses
- Adding destinations/edges
- Browser window closes

Data is automatically loaded when:
- Page loads
- Browser refreshes

## 🎉 Try It Now!

1. Open `index.html` in your browser
2. Create a plan (e.g., "European Vacation")
3. Add destinations (Paris, London, Rome)
4. Connect them with costs
5. Add places to itinerary
6. Track expenses
7. Find best routes!

## 📝 Example Workflow

```
1. Create Plan: "Summer Trip 2024"
   Budget: $5000
   Dates: June 1 - June 15

2. Add Destinations:
   - Paris
   - London
   - Rome

3. Add Connections:
   - Paris ↔ London: 350
   - Paris ↔ Rome: 800
   - London ↔ Rome: 900

4. Add Itinerary:
   - Priority 1: Eiffel Tower
   - Priority 2: Louvre Museum
   - Priority 3: Big Ben

5. Add Expenses:
   - Flights: $1200
   - Hotels: $1500
   - Activities: $400

6. Find Route:
   - From: Paris
   - To: Rome
   - Result: Paris → Rome (Cost: 800)
```

## 🌟 Advantages Over CLI Version

- ✅ Beautiful visual interface
- ✅ No compilation needed
- ✅ Interactive graph visualization
- ✅ Real-time updates
- ✅ Better user experience
- ✅ Easier to use
- ✅ Cross-platform (any browser)
- ✅ No terminal required

## 🔮 Future Enhancements

Potential additions:
- Export data to JSON/CSV
- Import existing data
- Multiple route options
- Budget warnings
- Date validation
- Search functionality
- Sorting options
- Print-friendly view
- Dark mode
- Multi-language support

---

**Enjoy planning your holidays with a beautiful web interface! 🌍✈️**

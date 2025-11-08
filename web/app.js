// ============================================
// DATA STRUCTURES IMPLEMENTATION
// ============================================

// Linked List Node for Plans
class PlanNode {
    constructor(id, name, startDate, endDate, budget) {
        this.id = id;
        this.name = name;
        this.startDate = startDate;
        this.endDate = endDate;
        this.budget = budget;
        this.itinerary = null; // BST root
        this.expenses = new MaxHeap(); // Max Heap
        this.destinations = []; // Array of destination IDs
        this.next = null;
    }
}

// Linked List for Plans
class PlanList {
    constructor() {
        this.head = null;
        this.nextId = 1;
    }

    insert(name, startDate, endDate, budget) {
        const newPlan = new PlanNode(this.nextId++, name, startDate, endDate, budget);
        
        if (!this.head) {
            this.head = newPlan;
        } else {
            let current = this.head;
            while (current.next) {
                current = current.next;
            }
            current.next = newPlan;
        }
        
        return newPlan;
    }

    findById(id) {
        let current = this.head;
        while (current) {
            if (current.id === id) return current;
            current = current.next;
        }
        return null;
    }

    getAll() {
        const plans = [];
        let current = this.head;
        while (current) {
            plans.push(current);
            current = current.next;
        }
        return plans;
    }

    delete(id) {
        if (!this.head) return false;

        if (this.head.id === id) {
            this.head = this.head.next;
            return true;
        }

        let current = this.head;
        while (current.next) {
            if (current.next.id === id) {
                current.next = current.next.next;
                return true;
            }
            current = current.next;
        }
        return false;
    }
}

// BST Node for Itinerary
class BSTNode {
    constructor(placeName, priority, description) {
        this.placeName = placeName;
        this.priority = priority;
        this.description = description;
        this.left = null;
        this.right = null;
    }
}

// Binary Search Tree
class BST {
    constructor() {
        this.root = null;
    }

    insert(placeName, priority, description) {
        const newNode = new BSTNode(placeName, priority, description);
        
        if (!this.root) {
            this.root = newNode;
            return true;
        }

        return this._insertNode(this.root, newNode);
    }

    _insertNode(node, newNode) {
        if (newNode.priority < node.priority) {
            if (!node.left) {
                node.left = newNode;
                return true;
            }
            return this._insertNode(node.left, newNode);
        } else if (newNode.priority > node.priority) {
            if (!node.right) {
                node.right = newNode;
                return true;
            }
            return this._insertNode(node.right, newNode);
        }
        return false; // Duplicate priority
    }

    inorderTraversal(node = this.root, result = []) {
        if (node) {
            this.inorderTraversal(node.left, result);
            result.push(node);
            this.inorderTraversal(node.right, result);
        }
        return result;
    }
}

// Max Heap for Expenses
class MaxHeap {
    constructor() {
        this.heap = [];
    }

    insert(activityName, cost) {
        this.heap.push({ activityName, cost });
        this._heapifyUp(this.heap.length - 1);
    }

    _heapifyUp(index) {
        if (index === 0) return;

        const parentIndex = Math.floor((index - 1) / 2);
        
        if (this.heap[index].cost > this.heap[parentIndex].cost) {
            [this.heap[index], this.heap[parentIndex]] = [this.heap[parentIndex], this.heap[index]];
            this._heapifyUp(parentIndex);
        }
    }

    _heapifyDown(index) {
        const leftChild = 2 * index + 1;
        const rightChild = 2 * index + 2;
        let largest = index;

        if (leftChild < this.heap.length && this.heap[leftChild].cost > this.heap[largest].cost) {
            largest = leftChild;
        }

        if (rightChild < this.heap.length && this.heap[rightChild].cost > this.heap[largest].cost) {
            largest = rightChild;
        }

        if (largest !== index) {
            [this.heap[index], this.heap[largest]] = [this.heap[largest], this.heap[index]];
            this._heapifyDown(largest);
        }
    }

    getTop3() {
        const tempHeap = [...this.heap];
        const top3 = [];
        
        for (let i = 0; i < Math.min(3, this.heap.length); i++) {
            if (tempHeap.length === 0) break;
            
            // Find max in temp array
            let maxIndex = 0;
            for (let j = 1; j < tempHeap.length; j++) {
                if (tempHeap[j].cost > tempHeap[maxIndex].cost) {
                    maxIndex = j;
                }
            }
            
            top3.push(tempHeap[maxIndex]);
            tempHeap.splice(maxIndex, 1);
        }
        
        return top3;
    }

    getAll() {
        return [...this.heap].sort((a, b) => b.cost - a.cost);
    }
}

// Graph for Destinations
class Graph {
    constructor() {
        this.destinations = new Map(); // id -> {id, name, x, y}
        this.adjMatrix = new Map(); // Map of Maps for adjacency
        this.nextId = 0;
    }

    addDestination(name) {
        const id = this.nextId++;
        // Random position for visualization
        const x = 100 + Math.random() * 600;
        const y = 100 + Math.random() * 300;
        
        this.destinations.set(id, { id, name, x, y });
        this.adjMatrix.set(id, new Map());
        
        return id;
    }

    addEdge(srcId, destId, cost) {
        if (!this.destinations.has(srcId) || !this.destinations.has(destId)) {
            return false;
        }

        this.adjMatrix.get(srcId).set(destId, cost);
        this.adjMatrix.get(destId).set(srcId, cost); // Undirected
        return true;
    }

    getEdge(srcId, destId) {
        return this.adjMatrix.get(srcId)?.get(destId) || null;
    }

    getAllDestinations() {
        return Array.from(this.destinations.values());
    }

    // Dijkstra's Algorithm
    dijkstra(srcId, destId) {
        if (!this.destinations.has(srcId) || !this.destinations.has(destId)) {
            return null;
        }

        const distances = new Map();
        const previous = new Map();
        const unvisited = new Set();

        // Initialize
        for (const id of this.destinations.keys()) {
            distances.set(id, Infinity);
            previous.set(id, null);
            unvisited.add(id);
        }
        distances.set(srcId, 0);

        while (unvisited.size > 0) {
            // Find minimum distance node
            let minNode = null;
            let minDist = Infinity;
            
            for (const node of unvisited) {
                if (distances.get(node) < minDist) {
                    minDist = distances.get(node);
                    minNode = node;
                }
            }

            if (minNode === null || minDist === Infinity) break;

            unvisited.delete(minNode);

            // Update neighbors
            const neighbors = this.adjMatrix.get(minNode);
            for (const [neighbor, cost] of neighbors) {
                if (unvisited.has(neighbor)) {
                    const alt = distances.get(minNode) + cost;
                    if (alt < distances.get(neighbor)) {
                        distances.set(neighbor, alt);
                        previous.set(neighbor, minNode);
                    }
                }
            }
        }

        // Reconstruct path
        const path = [];
        let current = destId;
        
        while (current !== null) {
            path.unshift(current);
            current = previous.get(current);
        }

        if (path[0] !== srcId) {
            return null; // No path found
        }

        return {
            path: path,
            distance: distances.get(destId)
        };
    }
}

// ============================================
// GLOBAL STATE
// ============================================

const planList = new PlanList();
const graph = new Graph();

// ============================================
// UI FUNCTIONS
// ============================================

// Tab Navigation
document.querySelectorAll('.tab').forEach(tab => {
    tab.addEventListener('click', () => {
        const tabName = tab.dataset.tab;
        
        // Update active tab
        document.querySelectorAll('.tab').forEach(t => t.classList.remove('active'));
        tab.classList.add('active');
        
        // Update active content
        document.querySelectorAll('.tab-content').forEach(content => {
            content.classList.remove('active');
        });
        document.getElementById(`${tabName}-tab`).classList.add('active');
        
        // Refresh content based on tab
        if (tabName === 'plans') displayPlans();
        if (tabName === 'itinerary') updateItinerarySelect();
        if (tabName === 'expenses') updateExpenseSelect();
        if (tabName === 'destinations') drawGraph();
        if (tabName === 'routes') updateRouteSelects();
    });
});

// Modal Functions
function showModal(modalId) {
    document.getElementById(modalId).classList.add('active');
    
    // Update selects in modals
    if (modalId === 'addItineraryModal' || modalId === 'addExpenseModal') {
        updateModalPlanSelects();
    }
    if (modalId === 'addEdgeModal') {
        updateEdgeSelects();
    }
}

function closeModal(modalId) {
    document.getElementById(modalId).classList.remove('active');
}

// Close modal on outside click
document.querySelectorAll('.modal').forEach(modal => {
    modal.addEventListener('click', (e) => {
        if (e.target === modal) {
            modal.classList.remove('active');
        }
    });
});

// ============================================
// PLAN FUNCTIONS
// ============================================

function createPlan(event) {
    event.preventDefault();
    
    const name = document.getElementById('planName').value;
    const startDate = document.getElementById('planStartDate').value;
    const endDate = document.getElementById('planEndDate').value;
    const budget = parseFloat(document.getElementById('planBudget').value);
    
    planList.insert(name, startDate, endDate, budget);
    
    closeModal('createPlanModal');
    event.target.reset();
    displayPlans();
    updateStats();
    showSuccess('Plan created successfully!');
}

function displayPlans() {
    const container = document.getElementById('plansList');
    const plans = planList.getAll();
    
    if (plans.length === 0) {
        container.innerHTML = `
            <div class="empty-state">
                <h3>No plans yet</h3>
                <p>Create your first holiday plan to get started!</p>
            </div>
        `;
        return;
    }
    
    container.innerHTML = plans.map(plan => `
        <div class="plan-card">
            <h3>${plan.name}</h3>
            <div class="plan-info">
                <div class="plan-info-row">
                    <span>📅 ${formatDate(plan.startDate)} - ${formatDate(plan.endDate)}</span>
                </div>
                <div class="plan-info-row">
                    <span>💰 Budget:</span>
                    <span>$${plan.budget.toFixed(2)}</span>
                </div>
                <div class="plan-info-row">
                    <span>📍 Places:</span>
                    <span>${countBSTNodes(plan.itinerary)}</span>
                </div>
                <div class="plan-info-row">
                    <span>💳 Expenses:</span>
                    <span>${plan.expenses.heap.length}</span>
                </div>
            </div>
            <div class="plan-actions">
                <button class="btn btn-secondary" onclick="deletePlan(${plan.id})">Delete</button>
            </div>
        </div>
    `).join('');
}

function deletePlan(id) {
    if (confirm('Are you sure you want to delete this plan?')) {
        planList.delete(id);
        displayPlans();
        updateStats();
        showSuccess('Plan deleted successfully!');
    }
}

function countBSTNodes(root) {
    if (!root) return 0;
    return 1 + countBSTNodes(root.left) + countBSTNodes(root.right);
}

// ============================================
// ITINERARY FUNCTIONS
// ============================================

function updateItinerarySelect() {
    const select = document.getElementById('itineraryPlanSelect');
    const plans = planList.getAll();
    
    select.innerHTML = '<option value="">Select a plan...</option>' +
        plans.map(plan => `<option value="${plan.id}">${plan.name}</option>`).join('');
    
    displayItinerary();
}

function updateModalPlanSelects() {
    const plans = planList.getAll();
    const options = plans.map(plan => `<option value="${plan.id}">${plan.name}</option>`).join('');
    
    document.getElementById('itineraryModalPlanSelect').innerHTML = 
        '<option value="">Select a plan...</option>' + options;
    document.getElementById('expenseModalPlanSelect').innerHTML = 
        '<option value="">Select a plan...</option>' + options;
}

function addItinerary(event) {
    event.preventDefault();
    
    const planId = parseInt(document.getElementById('itineraryModalPlanSelect').value);
    const placeName = document.getElementById('placeName').value;
    const priority = parseInt(document.getElementById('placePriority').value);
    const description = document.getElementById('placeDescription').value;
    
    const plan = planList.findById(planId);
    if (!plan) {
        alert('Plan not found!');
        return;
    }
    
    if (!plan.itinerary) {
        plan.itinerary = new BST();
    }
    
    const success = plan.itinerary.insert(placeName, priority, description);
    
    if (success) {
        closeModal('addItineraryModal');
        event.target.reset();
        displayItinerary();
        showSuccess('Place added to itinerary!');
    } else {
        alert('Priority already exists! Please use a different priority.');
    }
}

function displayItinerary() {
    const planId = parseInt(document.getElementById('itineraryPlanSelect').value);
    const container = document.getElementById('itineraryTree');
    
    if (!planId) {
        container.innerHTML = '<div class="empty-state"><p>Select a plan to view itinerary</p></div>';
        return;
    }
    
    const plan = planList.findById(planId);
    if (!plan || !plan.itinerary || !plan.itinerary.root) {
        container.innerHTML = '<div class="empty-state"><p>No places in itinerary yet</p></div>';
        return;
    }
    
    const places = plan.itinerary.inorderTraversal();
    
    container.innerHTML = places.map(node => `
        <div class="tree-node">
            <span class="tree-node-priority">Priority ${node.priority}</span>
            <div class="tree-node-name">${node.placeName}</div>
            <div class="tree-node-desc">${node.description || 'No description'}</div>
        </div>
    `).join('');
}

// ============================================
// EXPENSE FUNCTIONS
// ============================================

function updateExpenseSelect() {
    const select = document.getElementById('expensePlanSelect');
    const plans = planList.getAll();
    
    select.innerHTML = '<option value="">Select a plan...</option>' +
        plans.map(plan => `<option value="${plan.id}">${plan.name}</option>`).join('');
    
    displayExpenses();
}

function addExpense(event) {
    event.preventDefault();
    
    const planId = parseInt(document.getElementById('expenseModalPlanSelect').value);
    const activityName = document.getElementById('activityName').value;
    const cost = parseFloat(document.getElementById('activityCost').value);
    
    const plan = planList.findById(planId);
    if (!plan) {
        alert('Plan not found!');
        return;
    }
    
    plan.expenses.insert(activityName, cost);
    
    closeModal('addExpenseModal');
    event.target.reset();
    displayExpenses();
    displayPlans();
    showSuccess('Expense added successfully!');
}

function displayExpenses() {
    const planId = parseInt(document.getElementById('expensePlanSelect').value);
    const topContainer = document.getElementById('topExpenses');
    const allContainer = document.getElementById('allExpenses');
    
    if (!planId) {
        topContainer.innerHTML = '<div class="empty-state"><p>Select a plan to view expenses</p></div>';
        allContainer.innerHTML = '';
        return;
    }
    
    const plan = planList.findById(planId);
    if (!plan || plan.expenses.heap.length === 0) {
        topContainer.innerHTML = '<div class="empty-state"><p>No expenses recorded yet</p></div>';
        allContainer.innerHTML = '';
        return;
    }
    
    const top3 = plan.expenses.getTop3();
    const all = plan.expenses.getAll();
    
    topContainer.innerHTML = top3.map((expense, index) => `
        <div class="expense-item top">
            <div>
                <span class="expense-rank">#${index + 1}</span>
                <span class="expense-name">${expense.activityName}</span>
            </div>
            <span class="expense-cost">$${expense.cost.toFixed(2)}</span>
        </div>
    `).join('');
    
    allContainer.innerHTML = all.map(expense => `
        <div class="expense-item">
            <span class="expense-name">${expense.activityName}</span>
            <span class="expense-cost">$${expense.cost.toFixed(2)}</span>
        </div>
    `).join('');
}

// ============================================
// GRAPH/DESTINATION FUNCTIONS
// ============================================

function addDestination(event) {
    event.preventDefault();
    
    const name = document.getElementById('destinationName').value;
    graph.addDestination(name);
    
    closeModal('addDestinationModal');
    event.target.reset();
    drawGraph();
    displayDestinationsList();
    updateStats();
    showSuccess('Destination added successfully!');
}

function updateEdgeSelects() {
    const destinations = graph.getAllDestinations();
    const options = destinations.map(dest => 
        `<option value="${dest.id}">${dest.name}</option>`
    ).join('');
    
    document.getElementById('edgeFrom').innerHTML = options;
    document.getElementById('edgeTo').innerHTML = options;
}

function addEdge(event) {
    event.preventDefault();
    
    const srcId = parseInt(document.getElementById('edgeFrom').value);
    const destId = parseInt(document.getElementById('edgeTo').value);
    const cost = parseInt(document.getElementById('edgeCost').value);
    
    if (srcId === destId) {
        alert('Cannot connect a destination to itself!');
        return;
    }
    
    graph.addEdge(srcId, destId, cost);
    
    closeModal('addEdgeModal');
    event.target.reset();
    drawGraph();
    showSuccess('Connection added successfully!');
}

function drawGraph() {
    const canvas = document.getElementById('graphCanvas');
    const ctx = canvas.getContext('2d');
    
    // Clear canvas
    ctx.clearRect(0, 0, canvas.width, canvas.height);
    
    const destinations = graph.getAllDestinations();
    
    if (destinations.length === 0) {
        ctx.font = '18px Poppins';
        ctx.fillStyle = '#6B7280';
        ctx.textAlign = 'center';
        ctx.fillText('No destinations yet. Add some to see the graph!', canvas.width / 2, canvas.height / 2);
        return;
    }
    
    // Draw edges
    ctx.strokeStyle = '#4F46E5';
    ctx.lineWidth = 2;
    
    for (const src of destinations) {
        const neighbors = graph.adjMatrix.get(src.id);
        for (const [destId, cost] of neighbors) {
            const dest = graph.destinations.get(destId);
            
            // Draw line
            ctx.beginPath();
            ctx.moveTo(src.x, src.y);
            ctx.lineTo(dest.x, dest.y);
            ctx.stroke();
            
            // Draw cost label
            const midX = (src.x + dest.x) / 2;
            const midY = (src.y + dest.y) / 2;
            ctx.fillStyle = '#FFFFFF';
            ctx.fillRect(midX - 15, midY - 10, 30, 20);
            ctx.fillStyle = '#4F46E5';
            ctx.font = 'bold 12px Poppins';
            ctx.textAlign = 'center';
            ctx.fillText(cost, midX, midY + 5);
        }
    }
    
    // Draw nodes
    for (const dest of destinations) {
        // Draw circle
        ctx.fillStyle = '#10B981';
        ctx.beginPath();
        ctx.arc(dest.x, dest.y, 30, 0, 2 * Math.PI);
        ctx.fill();
        
        // Draw border
        ctx.strokeStyle = '#059669';
        ctx.lineWidth = 3;
        ctx.stroke();
        
        // Draw text
        ctx.fillStyle = '#FFFFFF';
        ctx.font = 'bold 12px Poppins';
        ctx.textAlign = 'center';
        ctx.fillText(dest.name, dest.x, dest.y + 4);
    }
}

function displayDestinationsList() {
    const container = document.getElementById('destinationsList');
    const destinations = graph.getAllDestinations();
    
    container.innerHTML = destinations.map(dest => `
        <div class="destination-item">
            ${dest.name}
        </div>
    `).join('');
}

// ============================================
// ROUTE FUNCTIONS
// ============================================

function updateRouteSelects() {
    const destinations = graph.getAllDestinations();
    const options = destinations.map(dest => 
        `<option value="${dest.id}">${dest.name}</option>`
    ).join('');
    
    document.getElementById('routeFrom').innerHTML = 
        '<option value="">Select...</option>' + options;
    document.getElementById('routeTo').innerHTML = 
        '<option value="">Select...</option>' + options;
}

function findBestRoute() {
    const srcId = parseInt(document.getElementById('routeFrom').value);
    const destId = parseInt(document.getElementById('routeTo').value);
    const container = document.getElementById('routeResult');
    
    if (!srcId || !destId) {
        container.innerHTML = '<div class="empty-state"><p>Please select both source and destination</p></div>';
        return;
    }
    
    if (srcId === destId) {
        container.innerHTML = '<div class="empty-state"><p>Source and destination cannot be the same!</p></div>';
        return;
    }
    
    const result = graph.dijkstra(srcId, destId);
    
    if (!result) {
        container.innerHTML = `
            <div class="empty-state">
                <h3>No Route Found</h3>
                <p>There is no connection between these destinations.</p>
            </div>
        `;
        return;
    }
    
    const pathHTML = result.path.map((id, index) => {
        const dest = graph.destinations.get(id);
        return `
            <div class="route-city">${dest.name}</div>
            ${index < result.path.length - 1 ? '<div class="route-arrow">→</div>' : ''}
        `;
    }).join('');
    
    container.innerHTML = `
        <h3 style="text-align: center; margin-bottom: 20px;">Best Route Found!</h3>
        <div class="route-path">${pathHTML}</div>
        <div class="route-distance">
            Total Distance/Cost: ${result.distance}
        </div>
    `;
}

// ============================================
// UTILITY FUNCTIONS
// ============================================

function updateStats() {
    document.getElementById('totalPlans').textContent = planList.getAll().length;
    document.getElementById('totalDestinations').textContent = graph.getAllDestinations().length;
}

function formatDate(dateString) {
    const date = new Date(dateString);
    return date.toLocaleDateString('en-US', { month: 'short', day: 'numeric', year: 'numeric' });
}

function showSuccess(message) {
    // You can implement a toast notification here
    console.log('Success:', message);
}

// ============================================
// LOCAL STORAGE
// ============================================

function saveToLocalStorage() {
    const data = {
        plans: planList.getAll().map(plan => ({
            id: plan.id,
            name: plan.name,
            startDate: plan.startDate,
            endDate: plan.endDate,
            budget: plan.budget,
            itinerary: serializeBST(plan.itinerary?.root),
            expenses: plan.expenses.heap,
            destinations: plan.destinations
        })),
        nextPlanId: planList.nextId,
        destinations: Array.from(graph.destinations.values()),
        edges: serializeEdges(),
        nextDestId: graph.nextId
    };
    
    localStorage.setItem('holidayPlannerData', JSON.stringify(data));
}

function serializeBST(node) {
    if (!node) return null;
    return {
        placeName: node.placeName,
        priority: node.priority,
        description: node.description,
        left: serializeBST(node.left),
        right: serializeBST(node.right)
    };
}

function deserializeBST(data) {
    if (!data) return null;
    const node = new BSTNode(data.placeName, data.priority, data.description);
    node.left = deserializeBST(data.left);
    node.right = deserializeBST(data.right);
    return node;
}

function serializeEdges() {
    const edges = [];
    for (const [srcId, neighbors] of graph.adjMatrix) {
        for (const [destId, cost] of neighbors) {
            if (srcId < destId) { // Avoid duplicates in undirected graph
                edges.push({ srcId, destId, cost });
            }
        }
    }
    return edges;
}

function loadFromLocalStorage() {
    const data = localStorage.getItem('holidayPlannerData');
    if (!data) return;
    
    try {
        const parsed = JSON.parse(data);
        
        // Restore graph
        graph.nextId = parsed.nextDestId || 0;
        parsed.destinations.forEach(dest => {
            graph.destinations.set(dest.id, dest);
            graph.adjMatrix.set(dest.id, new Map());
        });
        
        parsed.edges.forEach(edge => {
            graph.addEdge(edge.srcId, edge.destId, edge.cost);
        });
        
        // Restore plans
        planList.nextId = parsed.nextPlanId || 1;
        parsed.plans.forEach(planData => {
            const plan = new PlanNode(
                planData.id,
                planData.name,
                planData.startDate,
                planData.endDate,
                planData.budget
            );
            
            // Restore BST
            if (planData.itinerary) {
                plan.itinerary = new BST();
                plan.itinerary.root = deserializeBST(planData.itinerary);
            }
            
            // Restore heap
            planData.expenses.forEach(expense => {
                plan.expenses.insert(expense.activityName, expense.cost);
            });
            
            plan.destinations = planData.destinations || [];
            
            // Insert into linked list
            if (!planList.head) {
                planList.head = plan;
            } else {
                let current = planList.head;
                while (current.next) {
                    current = current.next;
                }
                current.next = plan;
            }
        });
        
    } catch (error) {
        console.error('Error loading data:', error);
    }
}

// Auto-save on changes
window.addEventListener('beforeunload', saveToLocalStorage);

// ============================================
// INITIALIZATION
// ============================================

document.addEventListener('DOMContentLoaded', () => {
    loadFromLocalStorage();
    displayPlans();
    updateStats();
    drawGraph();
    displayDestinationsList();
});

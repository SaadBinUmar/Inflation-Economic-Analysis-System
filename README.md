# Firm-Level Inflation and Economic Analysis System

## Project Overview
The Firm-Level Inflation and Economic Analysis System is a menu-driven C++ terminal application designed to manage a firm's product records, current prices, price-change history, operating expenses, and estimated financial performance. It demonstrates practical Data Structures and Algorithms (DSA) in a business-oriented scenario.

## Team
This is a two-member group project.

| Member | Name | Registration Number |
|---|---|---|
| Member 1 | Muskan Dastagir | SP25 – BED - 072 |
| Member 2 | Saad Bin Umar | SP25 – BED - 083 |

## Main Features
- Add, display, update, search, and delete product records.
- Record historical price changes.
- Calculate percentage price increases and decreases.
- Queue requested price updates and process them in FIFO order.
- Undo the latest processed price update using a stack.
- Record operating expenses and generate an estimated financial report.
- Search products using linear search, binary search, a hash table, or a binary search tree.
- Sort products by price using Bubble, Selection, Insertion, Merge, and Quick Sort.
- Display products with the highest most-recent percentage price changes using a Max Heap.

## Data Structures Used
| Structure | Purpose in this project |
|---|---|
| Array | Main storage for up to 500 product records |
| Singly Linked List | Stores price-change history and supports forward traversal |
| Doubly Linked List | Stores price history with forward and backward traversal |
| Stack | Stores previous price updates for undo (LIFO) |
| Queue | Holds pending price updates (FIFO) |
| Binary Search Tree | Indexes product IDs and supports insertion, search, deletion, and inorder traversal |
| Hash Table | Indexes product IDs using a hash function and linear probing |
| Max Heap | Ranks products by their most recently recorded percentage price change |

## Algorithms
### Searching
- Linear Search: checks product records one by one.
- Binary Search: sorts a temporary copy by ID, then searches the sorted copy.
- Hash Search: uses the hash table with linear probing.
- BST Search: follows left/right branches according to ID comparisons.

### Sorting
- Bubble Sort
- Selection Sort
- Insertion Sort
- Merge Sort (recursive)
- Quick Sort (recursive)

The sorting menu sorts a copy of the product array, leaving the main product order unchanged.

## Requirements
- C++ compiler supporting C++17 (for example, g++, Code::Blocks, or Visual Studio).
- Terminal/console environment.

## Compile and Run
Using g++:

```bash
g++ -std=c++17 main.cpp -o firm_analysis
./firm_analysis
```

On Windows with MinGW:

```bash
g++ -std=c++17 main.cpp -o firm_analysis.exe
firm_analysis.exe
```

If the source file has a different name, replace `main.cpp` with that filename.

## Menu Guide
1. Add Product
2. Display All Products
3. Update Product
4. Delete Product
5. Search Product
6. Sort Products
7. View Product Price History
8. Process Next Pending Price Update
9. Show Pending Price Updates
10. Undo Last Price Update
11. Peek at Undo Stack
12. Add Operating Expense
13. Financial Analysis Report
14. Show Products with Highest Price Changes
15. Display BST Inorder Traversal
16. Exit

## Financial Formulas
Percentage price change:

`((New Price - Old Price) / Old Price) * 100`

Estimated revenue:

`Sum of (Current Product Price * Units Sold)`

Estimated profit/loss:

`Estimated Revenue - Total Operating Expenses`

When the old price is zero, the program records a 0% change to avoid division by zero.

## Complexity Summary
| Operation | Complexity |
|---|---|
| Array linear search | O(n) |
| Binary search phase | O(log n), after sorting the temporary copy |
| Bubble / Selection / Insertion Sort | O(n²) |
| Merge Sort | O(n log n) |
| Quick Sort | Average O(n log n), worst O(n²) |
| Linked-list traversal | O(n) |
| Stack push/pop/peek | O(1) |
| Queue enqueue/dequeue | O(1) |
| BST operations | Average O(log n), worst O(n) |
| Hash operations | Average O(1), worst O(n) |
| Bottom-up heap build | O(n) |
| Heap extract maximum | O(log n) |

**Important:** The complete `binarySearchById` function first sorts a temporary copy using insertion sort, so the total cost of that function is O(n²) in this implementation, even though the binary-search phase itself is O(log n).

## Limitations
- Product and expense data are stored in memory and are lost when the program exits.
- The product array has a maximum capacity of 500 records.
- The BST is not self-balancing; a highly skewed tree can take O(n) time per operation.
- The financial report is an estimate based on current price multiplied by units sold. It is not a full accounting system.
- The heap ranks each product by its most recent recorded percentage change, not by a long-term inflation index.

## Testing Checklist
Before submission, run the program and capture genuine screenshots for:
- Main menu
- Adding and displaying products
- Searching a product with at least two methods
- Sorting products
- Queuing and processing a price update
- Undoing a price update
- Viewing price history
- Adding an expense and generating the financial report
- Max Heap output and BST inorder traversal

## Repository
GitHub repository URL: **Add your repository URL here after creating the repository.**

## Academic Note
This README describes the submitted source code. Team members should understand the implementation and be prepared to demonstrate each data structure and algorithm during evaluation.

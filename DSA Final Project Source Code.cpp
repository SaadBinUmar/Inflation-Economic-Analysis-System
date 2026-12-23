#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include <chrono>
#include <cmath>
using namespace std;

const int MAX_PRODUCTS = 500;
const int HASH_SIZE = 1009;

// ======================== PRODUCT RECORD ========================
struct Product {
    int id;
    string name;
    double price;
    int unitsSold;
    double lastChangePercent;
};

// ======================== INPUT HELPERS ========================
int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input. Please enter a whole number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readDouble(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && isfinite(value)) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input. Please enter a valid number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readText(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.get();
}

// ======================== PRICE HISTORY: SINGLY LINKED LIST ========================
struct SNode {
    int productId;
    double oldPrice;
    double newPrice;
    double percentChange;
    SNode* next;
};

class SinglyHistory {
private:
    SNode* head;
public:
    SinglyHistory() : head(nullptr) {}

    void add(int id, double oldP, double newP, double pct) {
        SNode* node = new SNode{id, oldP, newP, pct, nullptr};
        if (!head) {
            head = node;
            return;
        }
        SNode* current = head;
        while (current->next) current = current->next;
        current->next = node;
    }

    void showForProduct(int id) const {
        SNode* current = head;
        bool found = false;
        cout << "\n--- Singly Linked List: Price History ---\n";
        while (current) {
            if (current->productId == id) {
                cout << "Old: " << current->oldPrice
                     << " | New: " << current->newPrice
                     << " | Change: " << current->percentChange << "%\n";
                found = true;
            }
            current = current->next;
        }
        if (!found) cout << "No price history found for this product.\n";
    }

    void removeProduct(int id) {
        while (head && head->productId == id) {
            SNode* temp = head;
            head = head->next;
            delete temp;
        }
        SNode* current = head;
        while (current && current->next) {
            if (current->next->productId == id) {
                SNode* temp = current->next;
                current->next = temp->next;
                delete temp;
            } else current = current->next;
        }
    }

    ~SinglyHistory() {
        while (head) {
            SNode* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

// ======================== PRICE HISTORY: DOUBLY LINKED LIST ========================
struct DNode {
    int productId;
    double oldPrice;
    double newPrice;
    double percentChange;
    DNode* prev;
    DNode* next;
};

class DoublyHistory {
private:
    DNode* head;
    DNode* tail;
public:
    DoublyHistory() : head(nullptr), tail(nullptr) {}

    void add(int id, double oldP, double newP, double pct) {
        DNode* node = new DNode{id, oldP, newP, pct, tail, nullptr};
        if (!head) head = node;
        else tail->next = node;
        tail = node;
    }

    void showForward(int id) const {
        DNode* current = head;
        bool found = false;
        cout << "\n--- Doubly Linked List: Forward History ---\n";
        while (current) {
            if (current->productId == id) {
                cout << current->oldPrice << " -> " << current->newPrice
                     << " (" << current->percentChange << "%)\n";
                found = true;
            }
            current = current->next;
        }
        if (!found) cout << "No price history found.\n";
    }

    void showBackward(int id) const {
        DNode* current = tail;
        bool found = false;
        cout << "\n--- Doubly Linked List: Backward History ---\n";
        while (current) {
            if (current->productId == id) {
                cout << current->oldPrice << " -> " << current->newPrice
                     << " (" << current->percentChange << "%)\n";
                found = true;
            }
            current = current->prev;
        }
        if (!found) cout << "No price history found.\n";
    }

    void removeProduct(int id) {
        DNode* current = head;
        while (current) {
            DNode* nextNode = current->next;
            if (current->productId == id) {
                if (current->prev) current->prev->next = current->next;
                else head = current->next;
                if (current->next) current->next->prev = current->prev;
                else tail = current->prev;
                delete current;
            }
            current = nextNode;
        }
    }

    ~DoublyHistory() {
        while (head) {
            DNode* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

// ======================== STACK: UNDO PRICE UPDATE ========================
struct StackNode {
    int productId;
    double oldPrice;
    double newPrice;
    StackNode* next;
};

class UndoStack {
private:
    StackNode* topNode;
public:
    UndoStack() : topNode(nullptr) {}

    void push(int id, double oldP, double newP) {
        topNode = new StackNode{id, oldP, newP, topNode};
    }

    bool empty() const { return topNode == nullptr; }

    bool pop(int& id, double& oldP, double& newP) {
        if (empty()) return false;
        StackNode* temp = topNode;
        id = temp->productId;
        oldP = temp->oldPrice;
        newP = temp->newPrice;
        topNode = topNode->next;
        delete temp;
        return true;
    }

    void peek() const {
        if (empty()) cout << "Undo stack is empty.\n";
        else cout << "Latest update: Product ID " << topNode->productId
                  << ", " << topNode->oldPrice << " -> " << topNode->newPrice << "\n";
    }

    ~UndoStack() {
        while (topNode) {
            StackNode* temp = topNode;
            topNode = topNode->next;
            delete temp;
        }
    }
};

// ======================== QUEUE: PENDING PRICE UPDATES ========================
struct QueueNode {
    int productId;
    double newPrice;
    QueueNode* next;
};

class UpdateQueue {
private:
    QueueNode* frontNode;
    QueueNode* rearNode;
public:
    UpdateQueue() : frontNode(nullptr), rearNode(nullptr) {}

    void enqueue(int id, double price) {
        QueueNode* node = new QueueNode{id, price, nullptr};
        if (!rearNode) frontNode = rearNode = node;
        else {
            rearNode->next = node;
            rearNode = node;
        }
    }

    bool dequeue(int& id, double& price) {
        if (!frontNode) return false;
        QueueNode* temp = frontNode;
        id = temp->productId;
        price = temp->newPrice;
        frontNode = frontNode->next;
        if (!frontNode) rearNode = nullptr;
        delete temp;
        return true;
    }

    void show() const {
        if (!frontNode) {
            cout << "There are no pending updates.\n";
            return;
        }
        cout << "\nPending updates (FIFO order):\n";
        QueueNode* current = frontNode;
        while (current) {
            cout << "Product ID: " << current->productId
                 << " | New price: " << current->newPrice << "\n";
            current = current->next;
        }
    }

    ~UpdateQueue() {
        int id;
        double price;
        while (dequeue(id, price)) {}
    }
};

// ======================== BINARY SEARCH TREE ========================
struct TreeNode {
    int id;
    TreeNode* left;
    TreeNode* right;
};

class ProductBST {
private:
    TreeNode* root;

    TreeNode* insertNode(TreeNode* node, int id) {
        if (!node) return new TreeNode{id, nullptr, nullptr};
        if (id < node->id) node->left = insertNode(node->left, id);
        else if (id > node->id) node->right = insertNode(node->right, id);
        return node;
    }

    bool searchNode(TreeNode* node, int id) const {
        if (!node) return false;
        if (node->id == id) return true;
        if (id < node->id) return searchNode(node->left, id);
        return searchNode(node->right, id);
    }

    TreeNode* minimumNode(TreeNode* node) {
        while (node && node->left) node = node->left;
        return node;
    }

    TreeNode* deleteNode(TreeNode* node, int id) {
        if (!node) return nullptr;
        if (id < node->id) node->left = deleteNode(node->left, id);
        else if (id > node->id) node->right = deleteNode(node->right, id);
        else {
            if (!node->left) {
                TreeNode* temp = node->right;
                delete node;
                return temp;
            }
            if (!node->right) {
                TreeNode* temp = node->left;
                delete node;
                return temp;
            }
            TreeNode* successor = minimumNode(node->right);
            node->id = successor->id;
            node->right = deleteNode(node->right, successor->id);
        }
        return node;
    }

    void inorderNode(TreeNode* node) const {
        if (!node) return;
        inorderNode(node->left);
        cout << node->id << " ";
        inorderNode(node->right);
    }

    void clearNode(TreeNode* node) {
        if (!node) return;
        clearNode(node->left);
        clearNode(node->right);
        delete node;
    }

public:
    ProductBST() : root(nullptr) {}
    void insert(int id) { root = insertNode(root, id); }
    bool search(int id) const { return searchNode(root, id); }
    void remove(int id) { root = deleteNode(root, id); }
    void displayInorder() const {
        cout << "BST IDs in ascending order: ";
        inorderNode(root);
        cout << "\n";
    }
    ~ProductBST() { clearNode(root); }
};

// ======================== HASH TABLE: LINEAR PROBING ========================
struct HashEntry {
    int id;
    bool occupied;
    bool deleted;
};

class ProductHash {
private:
    HashEntry table[HASH_SIZE];
    int hashFunction(int id) const { return (id % HASH_SIZE + HASH_SIZE) % HASH_SIZE; }
public:
    ProductHash() {
        for (int i = 0; i < HASH_SIZE; i++)
            table[i] = {-1, false, false};
    }

    bool insert(int id) {
        int index = hashFunction(id);
        for (int i = 0; i < HASH_SIZE; i++) {
            int pos = (index + i) % HASH_SIZE;
            if (table[pos].occupied && !table[pos].deleted && table[pos].id == id)
                return true;
            if (!table[pos].occupied || table[pos].deleted) {
                table[pos] = {id, true, false};
                return true;
            }
        }
        return false;
    }

    bool search(int id) const {
        int index = hashFunction(id);
        for (int i = 0; i < HASH_SIZE; i++) {
            int pos = (index + i) % HASH_SIZE;
            if (!table[pos].occupied) return false;
            if (!table[pos].deleted && table[pos].id == id) return true;
        }
        return false;
    }

    void remove(int id) {
        int index = hashFunction(id);
        for (int i = 0; i < HASH_SIZE; i++) {
            int pos = (index + i) % HASH_SIZE;
            if (!table[pos].occupied) return;
            if (!table[pos].deleted && table[pos].id == id) {
                table[pos].deleted = true;
                return;
            }
        }
    }
};

// ======================== MAX HEAP ========================
class ProductMaxHeap {
private:
    struct HeapItem { int id; double percent; };
    HeapItem heap[MAX_PRODUCTS];
    int size;

    void heapifyDown(int index) {
        int largest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        if (left < size && heap[left].percent > heap[largest].percent) largest = left;
        if (right < size && heap[right].percent > heap[largest].percent) largest = right;
        if (largest != index) {
            HeapItem temp = heap[index];
            heap[index] = heap[largest];
            heap[largest] = temp;
            heapifyDown(largest);
        }
    }

public:
    ProductMaxHeap() : size(0) {}

    void build(const Product products[], int count) {
        size = count;
        for (int i = 0; i < count; i++)
            heap[i] = {products[i].id, products[i].lastChangePercent};
        for (int i = size / 2 - 1; i >= 0; i--) heapifyDown(i);
    }

    void showHighest(int howMany) {
        if (size == 0) {
            cout << "No products are available.\n";
            return;
        }
        if (howMany > size) howMany = size;
        cout << "\nProducts with highest recorded percentage increases:\n";
        // Copy the heap so showing results does not destroy the original.
        HeapItem copy[MAX_PRODUCTS];
        int oldSize = size;
        for (int i = 0; i < size; i++) copy[i] = heap[i];
        for (int k = 0; k < howMany; k++) {
            cout << "Product ID: " << heap[0].id
                 << " | Change: " << heap[0].percent << "%\n";
            heap[0] = heap[size - 1];
            size--;
            heapifyDown(0);
        }
        size = oldSize;
        for (int i = 0; i < size; i++) heap[i] = copy[i];
    }
};

// ======================== SEARCHING ALGORITHMS ========================
int linearSearch(const Product products[], int count, int id) {
    for (int i = 0; i < count; i++)
        if (products[i].id == id) return i;
    return -1;
}

int binarySearchById(Product products[], int count, int id) {
    // Sort a copy by ID first, so the original array order is unchanged.
    Product temp[MAX_PRODUCTS];
    for (int i = 0; i < count; i++) temp[i] = products[i];

    // Insertion sort by ID.
    for (int i = 1; i < count; i++) {
        Product key = temp[i];
        int j = i - 1;
        while (j >= 0 && temp[j].id > key.id) {
            temp[j + 1] = temp[j];
            j--;
        }
        temp[j + 1] = key;
    }

    int low = 0, high = count - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (temp[mid].id == id) return linearSearch(products, count, id);
        if (temp[mid].id < id) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

// ======================== SORTING ALGORITHMS (BY PRICE) ========================
void bubbleSort(Product a[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (a[j].price > a[j + 1].price) {
                Product t = a[j]; a[j] = a[j + 1]; a[j + 1] = t;
            }
}

void selectionSort(Product a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++)
            if (a[j].price < a[minIndex].price) minIndex = j;
        Product t = a[i]; a[i] = a[minIndex]; a[minIndex] = t;
    }
}

void insertionSort(Product a[], int n) {
    for (int i = 1; i < n; i++) {
        Product key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j].price > key.price) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

void merge(Product a[], int left, int mid, int right) {
    Product temp[MAX_PRODUCTS];
    int i = left, j = mid + 1, k = left;
    while (i <= mid && j <= right) {
        if (a[i].price <= a[j].price) temp[k++] = a[i++];
        else temp[k++] = a[j++];
    }
    while (i <= mid) temp[k++] = a[i++];
    while (j <= right) temp[k++] = a[j++];
    for (i = left; i <= right; i++) a[i] = temp[i];
}

void mergeSort(Product a[], int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSort(a, left, mid);
    mergeSort(a, mid + 1, right);
    merge(a, left, mid, right);
}

int partitionArray(Product a[], int low, int high) {
    double pivot = a[high].price;
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (a[j].price <= pivot) {
            i++;
            Product t = a[i]; a[i] = a[j]; a[j] = t;
        }
    }
    Product t = a[i + 1]; a[i + 1] = a[high]; a[high] = t;
    return i + 1;
}

void quickSort(Product a[], int low, int high) {
    if (low < high) {
        int pivot = partitionArray(a, low, high);
        quickSort(a, low, pivot - 1);
        quickSort(a, pivot + 1, high);
    }
}

// ======================== MAIN SYSTEM ========================
class FirmAnalysisSystem {
private:
    Product products[MAX_PRODUCTS];
    int count;
    double totalExpenses;
    SinglyHistory singlyHistory;
    DoublyHistory doublyHistory;
    UndoStack undoStack;
    UpdateQueue updateQueue;
    ProductBST bst;
    ProductHash hashTable;
    ProductMaxHeap maxHeap;

    void printProduct(const Product& p) const {
        cout << left << setw(8) << p.id
             << setw(24) << p.name
             << right << setw(12) << fixed << setprecision(2) << p.price
             << setw(12) << p.unitsSold
             << setw(13) << p.lastChangePercent << "%\n";
    }

    void showProducts() const {
        if (count == 0) {
            cout << "No products have been added yet.\n";
            return;
        }
        cout << "\n" << left << setw(8) << "ID" << setw(24) << "Product"
             << right << setw(12) << "Price" << setw(12) << "Units Sold"
             << setw(14) << "Last Change\n";
        cout << string(70, '-') << "\n";
        for (int i = 0; i < count; i++) printProduct(products[i]);
    }

    void rebuildHeap() { maxHeap.build(products, count); }

    void applyPriceUpdate(int id, double newPrice) {
        int index = linearSearch(products, count, id);
        if (index == -1) {
            cout << "Product ID " << id << " was not found. Update skipped.\n";
            return;
        }
        if (newPrice < 0) {
            cout << "Price cannot be negative. Update skipped.\n";
            return;
        }
        double oldPrice = products[index].price;
        double percent = 0;
        if (oldPrice != 0) percent = ((newPrice - oldPrice) / oldPrice) * 100.0;
        undoStack.push(id, oldPrice, newPrice);
        products[index].price = newPrice;
        products[index].lastChangePercent = percent;
        singlyHistory.add(id, oldPrice, newPrice, percent);
        doublyHistory.add(id, oldPrice, newPrice, percent);
        rebuildHeap();
        cout << "Price updated successfully. Change: " << fixed << setprecision(2)
             << percent << "%\n";
    }

    void addProduct() {
        if (count >= MAX_PRODUCTS) {
            cout << "Product storage is full.\n";
            return;
        }
        int id = readInt("Enter unique product ID: ");
        if (linearSearch(products, count, id) != -1) {
            cout << "This product ID already exists.\n";
            return;
        }
        string name = readText("Enter product name: ");
        if (name.empty()) {
            cout << "Product name cannot be empty.\n";
            return;
        }
        double price = readDouble("Enter current price: ");
        int sold = readInt("Enter units sold: ");
        if (price < 0 || sold < 0) {
            cout << "Price and units sold cannot be negative.\n";
            return;
        }
        products[count] = {id, name, price, sold, 0};
        count++;
        bst.insert(id);
        hashTable.insert(id);
        rebuildHeap();
        cout << "Product added and indexed in the BST and Hash Table.\n";
    }

    void updateProduct() {
        int id = readInt("Enter product ID to update: ");
        int index = linearSearch(products, count, id);
        if (index == -1) {
            cout << "Product not found.\n";
            return;
        }
        cout << "1. Update name\n2. Update price (sent to queue)\n3. Update units sold\n";
        int choice = readInt("Choose: ");
        if (choice == 1) {
            string name = readText("Enter new name: ");
            if (!name.empty()) {
                products[index].name = name;
                cout << "Product name updated.\n";
            } else cout << "Name cannot be empty.\n";
        } else if (choice == 2) {
            double price = readDouble("Enter requested new price: ");
            if (price < 0) cout << "Price cannot be negative.\n";
            else {
                updateQueue.enqueue(id, price);
                cout << "Price update added to the queue. Process it from the Queue menu.\n";
            }
        } else if (choice == 3) {
            int sold = readInt("Enter new units sold: ");
            if (sold < 0) cout << "Units sold cannot be negative.\n";
            else {
                products[index].unitsSold = sold;
                cout << "Units sold updated.\n";
            }
        } else cout << "Invalid choice.\n";
    }

    void deleteProduct() {
        int id = readInt("Enter product ID to delete: ");
        int index = linearSearch(products, count, id);
        if (index == -1) {
            cout << "Product not found.\n";
            return;
        }
        for (int i = index; i < count - 1; i++) products[i] = products[i + 1];
        count--;
        bst.remove(id);
        hashTable.remove(id);
        singlyHistory.removeProduct(id);
        doublyHistory.removeProduct(id);
        rebuildHeap();
        cout << "Product and its related history/index entries deleted.\n";
    }

    void searchMenu() {
        int id = readInt("Enter product ID to search: ");
        cout << "1. Linear Search\n2. Binary Search\n3. Hash Table Search\n4. BST Search\n";
        int choice = readInt("Choose search method: ");
        int index = -1;
        if (choice == 1) index = linearSearch(products, count, id);
        else if (choice == 2) index = binarySearchById(products, count, id);
        else if (choice == 3) {
            if (hashTable.search(id)) index = linearSearch(products, count, id);
        } else if (choice == 4) {
            if (bst.search(id)) index = linearSearch(products, count, id);
        } else {
            cout << "Invalid choice.\n";
            return;
        }
        if (index == -1) cout << "Product not found.\n";
        else {
            cout << "\nProduct found:\n";
            cout << "ID: " << products[index].id << "\nName: " << products[index].name
                 << "\nPrice: " << products[index].price
                 << "\nUnits sold: " << products[index].unitsSold << "\n";
        }
    }

    void sortingMenu() {
        if (count == 0) {
            cout << "No products to sort.\n";
            return;
        }
        Product copy[MAX_PRODUCTS];
        for (int i = 0; i < count; i++) copy[i] = products[i];
        cout << "\n1. Bubble Sort\n2. Selection Sort\n3. Insertion Sort\n"
             << "4. Merge Sort\n5. Quick Sort\n";
        int choice = readInt("Choose sorting algorithm (by price, low to high): ");
        auto start = chrono::high_resolution_clock::now();
        if (choice == 1) bubbleSort(copy, count);
        else if (choice == 2) selectionSort(copy, count);
        else if (choice == 3) insertionSort(copy, count);
        else if (choice == 4) mergeSort(copy, 0, count - 1);
        else if (choice == 5) quickSort(copy, 0, count - 1);
        else {
            cout << "Invalid choice.\n";
            return;
        }
        auto end = chrono::high_resolution_clock::now();
        double elapsed = chrono::duration<double, milli>(end - start).count();
        cout << "\nSorted products (original product order is unchanged):\n";
        cout << left << setw(8) << "ID" << setw(24) << "Product"
             << right << setw(12) << "Price" << setw(12) << "Units Sold"
             << setw(14) << "Last Change\n";
        for (int i = 0; i < count; i++) printProduct(copy[i]);
        cout << "Execution time: " << fixed << setprecision(4) << elapsed << " ms\n";
    }

    void historyMenu() {
        int id = readInt("Enter product ID: ");
        if (linearSearch(products, count, id) == -1) {
            cout << "Product not found.\n";
            return;
        }
        cout << "1. Singly linked list history\n2. Doubly linked list (forward)\n"
             << "3. Doubly linked list (backward)\n";
        int choice = readInt("Choose: ");
        if (choice == 1) singlyHistory.showForProduct(id);
        else if (choice == 2) doublyHistory.showForward(id);
        else if (choice == 3) doublyHistory.showBackward(id);
        else cout << "Invalid choice.\n";
    }

    void processQueue() {
        if (!readQueueStatus()) return;
        int id;
        double price;
        if (updateQueue.dequeue(id, price)) {
            cout << "Processing first queued update (FIFO)...\n";
            applyPriceUpdate(id, price);
        }
    }

    bool readQueueStatus() {
        // Displaying the queue also lets the user see the FIFO order.
        updateQueue.show();
        return true;
    }

    void undoUpdate() {
        int id;
        double oldPrice, newPrice;
        if (!undoStack.pop(id, oldPrice, newPrice)) {
            cout << "There is no price update to undo.\n";
            return;
        }
        int index = linearSearch(products, count, id);
        if (index == -1) {
            cout << "The product was deleted, so this update cannot be restored.\n";
            return;
        }
        double current = products[index].price;
        double pct = 0;
        if (current != 0) pct = ((oldPrice - current) / current) * 100.0;
        products[index].price = oldPrice;
        products[index].lastChangePercent = pct;
        singlyHistory.add(id, current, oldPrice, pct);
        doublyHistory.add(id, current, oldPrice, pct);
        rebuildHeap();
        cout << "Undo successful. Price restored to " << oldPrice << ".\n";
    }

    void financialReport() const {
        double revenue = 0;
        for (int i = 0; i < count; i++)
            revenue += products[i].price * products[i].unitsSold;
        double profit = revenue - totalExpenses;
        cout << "\n========== FINANCIAL REPORT ==========\n";
        cout << "Number of products: " << count << "\n";
        cout << "Estimated revenue (price x units sold): " << fixed << setprecision(2) << revenue << "\n";
        cout << "Total operating expenses: " << totalExpenses << "\n";
        cout << "Estimated profit/loss: " << profit << "\n";
        if (profit > 0) cout << "Status: Profit\n";
        else if (profit < 0) cout << "Status: Loss\n";
        else cout << "Status: Break-even\n";
        cout << "Note: Revenue is an estimate based on each product's current price and units sold.\n";
    }

    void addExpense() {
        double amount = readDouble("Enter operating expense amount: ");
        if (amount < 0) cout << "Expense cannot be negative.\n";
        else {
            totalExpenses += amount;
            cout << "Expense recorded. Total expenses: " << totalExpenses << "\n";
        }
    }

public:
    FirmAnalysisSystem() : count(0), totalExpenses(0) {}

    void run() {
        int choice;
        do {
            cout << "\n==============================================\n";
            cout << " FIRM-LEVEL INFLATION AND ECONOMIC ANALYSIS\n";
            cout << "==============================================\n";
            cout << "1. Add Product\n";
            cout << "2. Display All Products\n";
            cout << "3. Update Product\n";
            cout << "4. Delete Product\n";
            cout << "5. Search Product\n";
            cout << "6. Sort Products\n";
            cout << "7. View Product Price History\n";
            cout << "8. Process Next Pending Price Update (Queue)\n";
            cout << "9. Show Pending Price Updates (Queue)\n";
            cout << "10. Undo Last Price Update (Stack)\n";
            cout << "11. Peek at Undo Stack\n";
            cout << "12. Add Operating Expense\n";
            cout << "13. Financial Analysis Report\n";
            cout << "14. Show Products with Highest Price Changes (Max Heap)\n";
            cout << "15. Display BST Inorder Traversal\n";
            cout << "16. Exit\n";
            choice = readInt("Enter your choice: ");

            switch (choice) {
                case 1: addProduct(); break;
                case 2: showProducts(); break;
                case 3: updateProduct(); break;
                case 4: deleteProduct(); break;
                case 5: searchMenu(); break;
                case 6: sortingMenu(); break;
                case 7: historyMenu(); break;
                case 8: processQueue(); break;
                case 9: updateQueue.show(); break;
                case 10: undoUpdate(); break;
                case 11: undoStack.peek(); break;
                case 12: addExpense(); break;
                case 13: financialReport(); break;
                case 14: {
                    rebuildHeap();
                    int n = readInt("How many top products should be displayed? ");
                    if (n <= 0) cout << "Enter a number greater than zero.\n";
                    else maxHeap.showHighest(n);
                    break;
                }
                case 15: bst.displayInorder(); break;
                case 16: cout << "Thank you for using the system. Goodbye!\n"; break;
                default: cout << "Invalid choice. Please try again.\n";
            }
            if (choice != 16) pauseScreen();
        } while (choice != 16);
    }
};

int main() {
    FirmAnalysisSystem system;
    system.run();
    return 0;
}

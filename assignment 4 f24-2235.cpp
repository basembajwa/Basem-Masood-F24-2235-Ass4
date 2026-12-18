// ============================================================================
// University of Haripur - Department of Information Technology
// Data Structures and Algorithms - Assignment 4
// Project: Haripur City Information & Navigation System
// Student Name: Basem Masood
// Roll Number: F24-2235 | Section: A
// File: Source_Code/Assignment4.cpp
// ============================================================================

#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>

using namespace std;

// --------------------- Personalized Student Constants -----------------------
const string STUDENT_NAME = "Basem Masood";
const string ROLL_NUMBER  = "F24-2235";
const string SECTION      = "A";

const int RR = 35;                  // Last two digits of F24-2235
const int T  = RR / 10;             // Tens digit = 3
const int U  = RR % 10;             // Units digit = 5
const int HASH_SIZE = 11 + (RR % 5);// 11 + (35 % 5) = 11
const int NUM_KEYS  = 10;
const int NUM_VERTICES = 7;
const int START_VERTEX = RR % 7;        // 35 % 7 = 0
const int DEST_VERTEX  = (RR + 3) % 7;  // 38 % 7 = 3
const int NUM_COURSES  = 6;
const int INF = 1000000000;

// ------------------------- Helper Functions ---------------------------------
int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(10000, '\n');
            return value;
        }
        cout << "Invalid input. Please enter a valid integer.\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

string readLine(const string& prompt) {
    string text;
    cout << prompt;
    getline(cin, text);
    return text;
}

string toLowerStr(const string& s) {
    string out = s;
    for (size_t i = 0; i < out.size(); i++) {
        if (out[i] >= 'A' && out[i] <= 'Z') {
            out[i] = static_cast<char>(out[i] - 'A' + 'a');
        }
    }
    return out;
}

bool alphaLess(const string& a, const string& b) {
    return toLowerStr(a) < toLowerStr(b);
}

string formatKm(int tenths) {
    return to_string(tenths / 10) + "." + to_string(tenths % 10) + " km";
}

int asciiSum(const string& key) {
    int sum = 0;
    for (size_t i = 0; i < key.size(); i++) {
        sum += static_cast<int>(static_cast<unsigned char>(key[i]));
    }
    return sum;
}

int hashFunction(const string& key) {
    int s = asciiSum(key);
    int idx = (s + RR) % HASH_SIZE;
    if (idx < 0) idx += HASH_SIZE;
    return idx;
}

// --------------------- Mandatory Program Banner -----------------------------
void displayBanner() {
    time_t now = time(nullptr);
    tm localTime{};

#ifdef _MSC_VER
    localtime_s(&localTime, &now);
#elif defined(_WIN32)
    tm* temp = localtime(&now);
    if (temp != nullptr) localTime = *temp;
#else
    localtime_r(&now, &localTime);
#endif

    char dateBuf[32];
    char timeBuf[32];
    strftime(dateBuf, sizeof(dateBuf), "%d-%m-%Y", &localTime);
    strftime(timeBuf, sizeof(timeBuf), "%I:%M:%S %p", &localTime);

    cout << "==========================================================\n";
    cout << "DATA STRUCTURES AND ALGORITHMS\n";
    cout << "ASSIGNMENT 4\n";
    cout << "Student Name: " << STUDENT_NAME << "\n";
    cout << "Roll Number: " << ROLL_NUMBER << "\n";
    cout << "Date : " << dateBuf << "\n";
    cout << "Time : " << timeBuf << "\n";
    cout << "==========================================================\n";
}

void displayParameters() {
    cout << "\n--- Personalized Parameters (" << ROLL_NUMBER << ") ---\n";
    cout << "RR = " << RR << " | T = " << T << " | U = " << U << "\n";
    cout << "Hash Table Size (m) = 11 + (" << RR << " mod 5) = " << HASH_SIZE << "\n";
    cout << "Hash Function: h(key) = (ASCII Sum(key) + " << RR << ") mod " << HASH_SIZE << "\n";
    cout << "BST Keys (i=0..9): ";
    for (int i = 0; i < NUM_KEYS; i++) {
        cout << ((RR + 13 * i) % 100);
        if (i < NUM_KEYS - 1) cout << ", ";
    }
    cout << "\nGraph Start Vertex = " << START_VERTEX
         << " (The University of Haripur)\n";
    cout << "Graph Destination Vertex = " << DEST_VERTEX
         << " (Haripur Hazara Railway Station)\n";
}

// --------------------- Custom Array Queue (No std::queue) -------------------
class IntQueue {
private:
    int data[100];
    int frontIdx;
    int rearIdx;
    int count;

public:
    IntQueue() : frontIdx(0), rearIdx(-1), count(0) {}

    bool isEmpty() const { return count == 0; }

    void enqueue(int val) {
        if (count >= 100) return;
        rearIdx = (rearIdx + 1) % 100;
        data[rearIdx] = val;
        count++;
    }

    int dequeue() {
        int val = data[frontIdx];
        frontIdx = (frontIdx + 1) % 100;
        count--;
        return val;
    }
};

// ---------------- PART 1B: Hash Table (Separate Chaining) -------------------
class HashTableChaining {
private:
    struct Node {
        string key;
        Node* next;
        explicit Node(const string& k) : key(k), next(nullptr) {}
    };

    Node* buckets[HASH_SIZE];
    int storedCount;
    int collidingInsertions;
    int chainNodesTraversed;

public:
    HashTableChaining() : storedCount(0), collidingInsertions(0), chainNodesTraversed(0) {
        for (int i = 0; i < HASH_SIZE; i++) buckets[i] = nullptr;
    }

    ~HashTableChaining() { clear(); }

    void clear() {
        for (int i = 0; i < HASH_SIZE; i++) {
            Node* curr = buckets[i];
            while (curr != nullptr) {
                Node* del = curr;
                curr = curr->next;
                delete del;
            }
            buckets[i] = nullptr;
        }
        storedCount = 0;
        collidingInsertions = 0;
        chainNodesTraversed = 0;
    }

    bool insert(const string& key, bool log = true) {
        int idx = hashFunction(key);
        Node* newNode = new Node(key);
        if (buckets[idx] == nullptr) {
            buckets[idx] = newNode;
            storedCount++;
            if (log) cout << "  Insert \"" << key << "\" -> index " << idx << " (no collision)\n";
            return false;
        } else {
            collidingInsertions++;
            Node* curr = buckets[idx];
            int passed = 1;
            while (curr->next != nullptr) {
                curr = curr->next;
                passed++;
            }
            curr->next = newNode;
            chainNodesTraversed += passed;
            storedCount++;
            if (log) {
                cout << "  Insert \"" << key << "\" -> index " << idx
                     << " (COLLISION! Appended after " << passed << " node(s))\n";
            }
            return true;
        }
    }

    bool search(const string& key, int& foundIdx) const {
        foundIdx = hashFunction(key);
        Node* curr = buckets[foundIdx];
        while (curr != nullptr) {
            if (curr->key == key) return true;
            curr = curr->next;
        }
        return false;
    }

    bool remove(const string& key, int& removedIdx) {
        removedIdx = hashFunction(key);
        Node* curr = buckets[removedIdx];
        Node* prev = nullptr;
        while (curr != nullptr) {
            if (curr->key == key) {
                if (prev == nullptr) buckets[removedIdx] = curr->next;
                else prev->next = curr->next;
                delete curr;
                storedCount--;
                return true;
            }
            prev = curr;
            curr = curr->next;
        }
        return false;
    }

    void display() const {
        cout << "\n--- Separate Chaining Hash Table (m = " << HASH_SIZE << ") ---\n";
        for (int i = 0; i < HASH_SIZE; i++) {
            cout << "  [" << setw(2) << i << "]: ";
            if (buckets[i] == nullptr) {
                cout << "EMPTY\n";
            } else {
                Node* curr = buckets[i];
                while (curr != nullptr) {
                    cout << "\"" << curr->key << "\"";
                    if (curr->next != nullptr) cout << " -> ";
                    curr = curr->next;
                }
                cout << " -> NULL\n";
            }
        }
        cout << fixed << setprecision(4);
        cout << "Stored Keys: " << storedCount
             << " | Load Factor: " << storedCount << "/" << HASH_SIZE
             << " = " << (static_cast<double>(storedCount) / HASH_SIZE) << "\n";
        cout << "Colliding Insertions: " << collidingInsertions
             << " | Existing Chain Nodes Traversed: " << chainNodesTraversed << "\n";
    }
};

// ---------------- PART 1C: Hash Table (Linear Probing) ----------------------
class HashTableLinearProbing {
private:
    string table[HASH_SIZE];
    bool occupied[HASH_SIZE];
    int storedCount;
    int totalCollisions;

public:
    HashTableLinearProbing() : storedCount(0), totalCollisions(0) {
        clear();
    }

    void clear() {
        for (int i = 0; i < HASH_SIZE; i++) {
            table[i] = "";
            occupied[i] = false;
        }
        storedCount = 0;
        totalCollisions = 0;
    }

    bool insert(const string& key, bool log = true) {
        if (storedCount >= HASH_SIZE) {
            cout << "  Table FULL! Cannot insert \"" << key << "\".\n";
            return false;
        }
        int home = hashFunction(key);
        int idx = home;
        int collisions = 0;
        while (occupied[idx]) {
            collisions++;
            idx = (idx + 1) % HASH_SIZE;
        }
        table[idx] = key;
        occupied[idx] = true;
        storedCount++;
        totalCollisions += collisions;
        if (log) {
            cout << "  Insert \"" << key << "\" | home=" << home
                 << " -> final=" << idx << " | collisions=" << collisions;
            if (collisions > 0) cout << " (COLLISION)";
            cout << "\n";
        }
        return true;
    }

    void display() const {
        cout << "\n--- Linear Probing Hash Table (m = " << HASH_SIZE << ") ---\n";
        for (int i = 0; i < HASH_SIZE; i++) {
            cout << "  [" << setw(2) << i << "]: ";
            if (!occupied[i]) {
                cout << "EMPTY\n";
            } else {
                cout << "\"" << table[i] << "\" (home=" << hashFunction(table[i]) << ")\n";
            }
        }
        cout << fixed << setprecision(4);
        cout << "Stored Keys: " << storedCount
             << " | Load Factor: " << (static_cast<double>(storedCount) / HASH_SIZE)
             << " | Total Insertion Collisions (occupied probes): " << totalCollisions << "\n";
    }
};

void runPart1Menu() {
    string keys[NUM_KEYS] = {
        "Home of Basem Masood",
        "University of Haripur",
        "DHQ Hospital",
        "Main Bazar",
        "Haripur Station",
        "Daewoo Terminal",
        "Ayub Park",
        "Hakim Library",
        "Balagujjar Terminal",
        "Khalabat Library"
    };

    HashTableChaining chainTable;
    HashTableLinearProbing probeTable;

    int choice;
    do {
        cout << "\n--- PART 1: HASH TABLE & COLLISION HANDLING ---\n";
        cout << "1. Run Required Assignment 4 Demo (Chaining + Linear Probing)\n";
        cout << "2. Search Key in Chaining Table\n";
        cout << "3. Delete Key from Chaining Table\n";
        cout << "4. Insert Custom Key into Both Tables\n";
        cout << "5. Display Both Tables\n";
        cout << "0. Back to Main Menu\n";
        choice = readInt("Enter choice: ");

        if (choice == 1) {
            chainTable.clear();
            probeTable.clear();

            cout << "\n[Step 1] Hash Index Calculations for 10 Haripur Locations:\n";
            for (int i = 0; i < NUM_KEYS; i++) {
                int s = asciiSum(keys[i]);
                cout << "  " << (i + 1) << ". \"" << keys[i]
                     << "\" | ASCII Sum=" << s
                     << " | (" << s << "+" << RR << ") mod " << HASH_SIZE
                     << " = " << hashFunction(keys[i]) << "\n";
            }

            cout << "\n[Step 2] Inserting into Separate Chaining Table:\n";
            for (int i = 0; i < NUM_KEYS; i++) chainTable.insert(keys[i]);
            chainTable.display();

            cout << "\n[Step 3] Searching Existing & Missing Keys (Chaining):\n";
            int idx = -1;
            string existingKey = "Hakim Library";
            string missingKey  = "Tarbela Dam";
            if (chainTable.search(existingKey, idx))
                cout << "  Search \"" << existingKey << "\": FOUND in bucket " << idx << "\n";
            else
                cout << "  Search \"" << existingKey << "\": NOT FOUND\n";

            if (chainTable.search(missingKey, idx))
                cout << "  Search \"" << missingKey << "\": FOUND in bucket " << idx << "\n";
            else
                cout << "  Search \"" << missingKey << "\": NOT FOUND (checked bucket " << idx << ")\n";

            cout << "\n[Step 4] Deleting Existing Key \"Main Bazar\" from Chaining Table:\n";
            if (chainTable.remove("Main Bazar", idx))
                cout << "  Deleted \"Main Bazar\" from bucket " << idx << ".\n";
            chainTable.display();

            cout << "\n[Step 5] Inserting Same 10 Keys into Linear Probing Table:\n";
            for (int i = 0; i < NUM_KEYS; i++) probeTable.insert(keys[i]);
            probeTable.display();
        } else if (choice == 2) {
            string k = readLine("Enter exact key to search: ");
            int idx = -1;
            if (chainTable.search(k, idx))
                cout << "FOUND in bucket " << idx << ".\n";
            else
                cout << "NOT FOUND (hashed to bucket " << idx << ").\n";
        } else if (choice == 3) {
            string k = readLine("Enter exact key to delete: ");
            int idx = -1;
            if (chainTable.remove(k, idx)) {
                cout << "Deleted from bucket " << idx << ".\n";
                chainTable.display();
            } else {
                cout << "Key not found.\n";
            }
        } else if (choice == 4) {
            string k = readLine("Enter custom English ASCII key: ");
            chainTable.insert(k);
            probeTable.insert(k);
        } else if (choice == 5) {
            chainTable.display();
            probeTable.display();
        } else if (choice != 0) {
            cout << "Invalid option.\n";
        }
    } while (choice != 0);
}

// ---------------- PART 2: Binary Search Tree (BST) --------------------------
class BST {
private:
    struct Node {
        int key;
        Node* left;
        Node* right;
        explicit Node(int k) : key(k), left(nullptr), right(nullptr) {}
    };

    Node* root;

    Node* insertRec(Node* node, int key) {
        if (node == nullptr) return new Node(key);
        if (key < node->key) node->left = insertRec(node->left, key);
        else if (key > node->key) node->right = insertRec(node->right, key);
        return node;
    }

    bool searchRec(Node* node, int key, int& comps) const {
        if (node == nullptr) return false;
        comps++;
        if (key == node->key) return true;
        if (key < node->key) return searchRec(node->left, key, comps);
        return searchRec(node->right, key, comps);
    }

    Node* findMinNode(Node* node) const {
        while (node != nullptr && node->left != nullptr) node = node->left;
        return node;
    }

    Node* deleteRec(Node* node, int key, bool& deleted) {
        if (node == nullptr) return nullptr;
        if (key < node->key) {
            node->left = deleteRec(node->left, key, deleted);
        } else if (key > node->key) {
            node->right = deleteRec(node->right, key, deleted);
        } else {
            deleted = true;
            if (node->left == nullptr && node->right == nullptr) {
                delete node;
                return nullptr;
            } else if (node->left == nullptr) {
                Node* temp = node->right;
                delete node;
                return temp;
            } else if (node->right == nullptr) {
                Node* temp = node->left;
                delete node;
                return temp;
            } else {
                Node* succ = findMinNode(node->right); // Inorder successor
                node->key = succ->key;
                bool dummy = false;
                node->right = deleteRec(node->right, succ->key, dummy);
            }
        }
        return node;
    }

    void inorderRec(Node* node) const {
        if (node == nullptr) return;
        inorderRec(node->left);
        cout << node->key << " ";
        inorderRec(node->right);
    }

    void preorderRec(Node* node) const {
        if (node == nullptr) return;
        cout << node->key << " ";
        preorderRec(node->left);
        preorderRec(node->right);
    }

    void postorderRec(Node* node) const {
        if (node == nullptr) return;
        postorderRec(node->left);
        postorderRec(node->right);
        cout << node->key << " ";
    }

    int heightRec(Node* node) const {
        if (node == nullptr) return -1; // Height in edges
        int lh = heightRec(node->left);
        int rh = heightRec(node->right);
        return (lh > rh ? lh : rh) + 1;
    }

    void printSideways(Node* node, int space) const {
        if (node == nullptr) return;
        space += 6;
        printSideways(node->right, space);
        cout << "\n";
        for (int i = 6; i < space; i++) cout << " ";
        cout << node->key << "\n";
        printSideways(node->left, space);
    }

    void destroyRec(Node* node) {
        if (node == nullptr) return;
        destroyRec(node->left);
        destroyRec(node->right);
        delete node;
    }

public:
    BST() : root(nullptr) {}
    ~BST() { clear(); }

    void clear() {
        destroyRec(root);
        root = nullptr;
    }

    void insert(int key) { root = insertRec(root, key); }

    bool search(int key, int& comps) const {
        comps = 0;
        return searchRec(root, key, comps);
    }

    bool remove(int key) {
        bool deleted = false;
        root = deleteRec(root, key, deleted);
        return deleted;
    }

    int getHeight() const { return heightRec(root); }

    bool getMin(int& val) const {
        if (root == nullptr) return false;
        val = findMinNode(root)->key;
        return true;
    }

    bool getMax(int& val) const {
        if (root == nullptr) return false;
        Node* curr = root;
        while (curr->right != nullptr) curr = curr->right;
        val = curr->key;
        return true;
    }

    void displayTraversals() const {
        cout << "Inorder:   "; inorderRec(root); cout << "\n";
        cout << "Preorder:  "; preorderRec(root); cout << "\n";
        cout << "Postorder: "; postorderRec(root); cout << "\n";
    }

    void displayStructure() const {
        if (root == nullptr) {
            cout << "BST is EMPTY.\n";
            return;
        }
        cout << "(Rotated 90 deg left: Right subtree on top, Root on left, Left subtree below)\n";
        printSideways(root, 0);
        cout << "\n";
    }
};

void runPart2Menu() {
    BST tree;
    int keys[NUM_KEYS];
    for (int i = 0; i < NUM_KEYS; i++) keys[i] = (RR + 13 * i) % 100;

    int choice;
    do {
        cout << "\n--- PART 2: BINARY SEARCH TREE (BST) ---\n";
        cout << "1. Run Required Assignment 4 Demo\n";
        cout << "2. Insert Custom Key\n";
        cout << "3. Search Key\n";
        cout << "4. Delete Key\n";
        cout << "5. Display Tree & Traversals\n";
        cout << "0. Back to Main Menu\n";
        choice = readInt("Enter choice: ");

        if (choice == 1) {
            tree.clear();
            cout << "\n[Step 1] Generated 10 BST Keys (i = 0 to 9):\n  ";
            for (int i = 0; i < NUM_KEYS; i++) {
                cout << "k" << i << "=" << keys[i];
                if (i < NUM_KEYS - 1) cout << ", ";
            }
            cout << "\n";

            cout << "\n[Step 2] Inserting keys in order i = 0..9...\n";
            for (int i = 0; i < NUM_KEYS; i++) tree.insert(keys[i]);

            cout << "\n[Step 3] BST Structure (BEFORE deleting root " << keys[0] << "):\n";
            tree.displayStructure();

            cout << "[Step 4] Traversals:\n";
            tree.displayTraversals();

            int minV = 0, maxV = 0;
            tree.getMin(minV);
            tree.getMax(maxV);
            cout << "\n[Step 5] Height (edges): " << tree.getHeight()
                 << " | Smallest Key: " << minV
                 << " | Largest Key: " << maxV << "\n";

            int comps = 0;
            bool found = tree.search(keys[5], comps);
            cout << "\n[Step 6] Search key_5 (" << keys[5] << "): "
                 << (found ? "FOUND" : "NOT FOUND")
                 << " (" << comps << " comparisons)\n";

            cout << "\n[Step 7] Deleting Root Node key_0 (" << keys[0]
                 << ") using Inorder Successor...\n";
            tree.remove(keys[0]);

            cout << "\n[Step 8] Updated BST Structure (AFTER deleting root " << keys[0] << "):\n";
            tree.displayStructure();
            cout << "Updated Traversals:\n";
            tree.displayTraversals();
            cout << "Updated Height (edges): " << tree.getHeight() << "\n";
        } else if (choice == 2) {
            tree.insert(readInt("Enter integer key to insert: "));
            tree.displayStructure();
        } else if (choice == 3) {
            int k = readInt("Enter key to search: ");
            int comps = 0;
            cout << (tree.search(k, comps) ? "FOUND" : "NOT FOUND")
                 << " (" << comps << " comparisons)\n";
        } else if (choice == 4) {
            int k = readInt("Enter key to delete: ");
            cout << (tree.remove(k) ? "Deleted.\n" : "Key not found.\n");
            tree.displayStructure();
        } else if (choice == 5) {
            tree.displayStructure();
            tree.displayTraversals();
            cout << "Height (edges): " << tree.getHeight() << "\n";
        } else if (choice != 0) {
            cout << "Invalid option.\n";
        }
    } while (choice != 0);
}

// ---------------- PART 4A: Custom Binary Min-Heap ---------------------------
struct HeapElement {
    int distTenths;
    int vertex;
};

bool heapLess(const HeapElement& a, const HeapElement& b) {
    if (a.distTenths != b.distTenths) return a.distTenths < b.distTenths;
    return a.vertex < b.vertex; // Smaller vertex index breaks equal-distance ties
}

class MinHeap {
private:
    HeapElement arr[200];
    int size;

    void swapEl(HeapElement& a, HeapElement& b) {
        HeapElement tmp = a;
        a = b;
        b = tmp;
    }

    void siftUp(int idx) {
        while (idx > 0) {
            int parent = (idx - 1) / 2;
            if (heapLess(arr[idx], arr[parent])) {
                swapEl(arr[idx], arr[parent]);
                idx = parent;
            } else {
                break;
            }
        }
    }

    void siftDown(int idx) {
        while (true) {
            int left = 2 * idx + 1;
            int right = 2 * idx + 2;
            int smallest = idx;

            if (left < size && heapLess(arr[left], arr[smallest])) smallest = left;
            if (right < size && heapLess(arr[right], arr[smallest])) smallest = right;

            if (smallest != idx) {
                swapEl(arr[idx], arr[smallest]);
                idx = smallest;
            } else {
                break;
            }
        }
    }

public:
    MinHeap() : size(0) {}

    bool isEmpty() const { return size == 0; }

    bool insert(int distTenths, int vertex) {
        if (size >= 200) return false;
        arr[size].distTenths = distTenths;
        arr[size].vertex = vertex;
        siftUp(size);
        size++;
        return true;
    }

    bool extractMin(HeapElement& out) {
        if (isEmpty()) return false;
        out = arr[0];
        size--;
        if (size > 0) {
            arr[0] = arr[size];
            siftDown(0);
        }
        return true;
    }

    void display() const {
        if (isEmpty()) {
            cout << "[EMPTY]\n";
            return;
        }
        cout << "[";
        for (int i = 0; i < size; i++) {
            cout << "(" << formatKm(arr[i].distTenths) << ", v" << arr[i].vertex << ")";
            if (i < size - 1) cout << ", ";
        }
        cout << "]\n";
    }
};

// ---------------- PART 3 & 4B: Weighted Graph (Adj List) --------------------
class HaripurGraph {
private:
    struct AdjNode {
        int to;
        int weightTenths; // Road distance in tenths of km (e.g., 53 = 5.3 km)
        AdjNode* next;
        AdjNode(int dest, int w) : to(dest), weightTenths(w), next(nullptr) {}
    };

    string names[NUM_VERTICES];
    AdjNode* adj[NUM_VERTICES];

    void insertNeighborSorted(int u, int v, int wTenths) {
        AdjNode* newNode = new AdjNode(v, wTenths);
        if (adj[u] == nullptr || alphaLess(names[v], names[adj[u]->to])) {
            newNode->next = adj[u];
            adj[u] = newNode;
        } else {
            AdjNode* curr = adj[u];
            while (curr->next != nullptr && alphaLess(names[curr->next->to], names[v])) {
                curr = curr->next;
            }
            newNode->next = curr->next;
            curr->next = newNode;
        }
    }

    void dfsRec(int u, bool visited[], int order[], int& ordIdx) const {
        visited[u] = true;
        order[ordIdx++] = u;
        AdjNode* curr = adj[u];
        while (curr != nullptr) {
            if (!visited[curr->to]) {
                dfsRec(curr->to, visited, order, ordIdx);
            }
            curr = curr->next;
        }
    }

public:
    HaripurGraph() {
        for (int i = 0; i < NUM_VERTICES; i++) adj[i] = nullptr;
        loadHaripurData();
    }

    ~HaripurGraph() {
        for (int i = 0; i < NUM_VERTICES; i++) {
            AdjNode* curr = adj[i];
            while (curr != nullptr) {
                AdjNode* del = curr;
                curr = curr->next;
                delete del;
            }
        }
    }

    void addUndirectedEdge(int u, int v, int wTenths) {
        insertNeighborSorted(u, v, wTenths);
        insertNeighborSorted(v, u, wTenths);
    }

    void loadHaripurData() {
        names[0] = "The University of Haripur";
        names[1] = "DHQ Hospital Haripur";
        names[2] = "Main Bazar Haripur";
        names[3] = "Haripur Hazara Railway Station";
        names[4] = "Daewoo Bus Terminal Haripur";
        names[5] = "Ayub Park";
        names[6] = "Hakim Abdus Salam Library";

        // 12 unique undirected driving road connections (Google Maps, tenths of km)
        addUndirectedEdge(0, 1, 53); // 5.3 km
        addUndirectedEdge(0, 3, 78); // 7.8 km
        addUndirectedEdge(0, 5, 40); // 4.0 km
        addUndirectedEdge(0, 6, 32); // 3.2 km
        addUndirectedEdge(1, 2, 27); // 2.7 km
        addUndirectedEdge(1, 5, 26); // 2.6 km
        addUndirectedEdge(1, 6, 79); // 7.9 km
        addUndirectedEdge(2, 4, 14); // 1.4 km
        addUndirectedEdge(2, 5, 12); // 1.2 km
        addUndirectedEdge(3, 5, 42); // 4.2 km
        addUndirectedEdge(3, 6, 73); // 7.3 km
        addUndirectedEdge(4, 5, 13); // 1.3 km
    }

    void displayVertices() const {
        cout << "\n--- Haripur Graph Vertices (Travel Mode: Driving) ---\n";
        for (int i = 0; i < NUM_VERTICES; i++) {
            cout << "  Vertex " << i << ": " << names[i];
            if (i == START_VERTEX) cout << "  [START]";
            if (i == DEST_VERTEX) cout << "  [DESTINATION]";
            cout << "\n";
        }
    }

    void displayAdjacencyList() const {
        cout << "\n--- Adjacency List (Neighbors in Alphabetical Order) ---\n";
        for (int i = 0; i < NUM_VERTICES; i++) {
            cout << "  " << i << " (" << names[i] << ") -> ";
            AdjNode* curr = adj[i];
            while (curr != nullptr) {
                cout << curr->to << ":" << names[curr->to]
                     << "(" << formatKm(curr->weightTenths) << ")";
                if (curr->next != nullptr) cout << " -> ";
                curr = curr->next;
            }
            cout << "\n";
        }
    }

    void runBFS(int start) const {
        bool visited[NUM_VERTICES];
        for (int i = 0; i < NUM_VERTICES; i++) visited[i] = false;

        IntQueue q;
        visited[start] = true;
        q.enqueue(start);

        cout << "\nBFS Order starting from vertex " << start
             << " (" << names[start] << "):\n  ";
        int step = 0;
        while (!q.isEmpty()) {
            int u = q.dequeue();
            if (step > 0) cout << " -> ";
            cout << u << " (" << names[u] << ")";
            step++;

            AdjNode* curr = adj[u];
            while (curr != nullptr) {
                if (!visited[curr->to]) {
                    visited[curr->to] = true;
                    q.enqueue(curr->to);
                }
                curr = curr->next;
            }
        }
        cout << "\n";
    }

    void runDFS(int start) const {
        bool visited[NUM_VERTICES];
        int order[NUM_VERTICES];
        for (int i = 0; i < NUM_VERTICES; i++) visited[i] = false;

        int ordIdx = 0;
        dfsRec(start, visited, order, ordIdx);

        cout << "\nDFS Order starting from vertex " << start
             << " (" << names[start] << "):\n  ";
        for (int i = 0; i < ordIdx; i++) {
            if (i > 0) cout << " -> ";
            cout << order[i] << " (" << names[order[i]] << ")";
        }
        cout << "\n";
    }

    void runDijkstra(int start, int dest) const {
        int dist[NUM_VERTICES];
        int pred[NUM_VERTICES];
        for (int i = 0; i < NUM_VERTICES; i++) {
            dist[i] = INF;
            pred[i] = -1;
        }

        MinHeap pq;
        int opCount = 0;

        cout << "\n--- Dijkstra's Algorithm (Start=" << start
             << ", Destination=" << dest << ") ---\n";
        cout << "Internal Min-Heap Array After First 5 Successful Operations:\n";

        dist[start] = 0;
        if (pq.insert(0, start)) {
            opCount++;
            if (opCount <= 5) {
                cout << "  Op " << opCount << " [insert(" << formatKm(0)
                     << ", v" << start << ")]: ";
                pq.display();
            }
        }

        while (!pq.isEmpty()) {
            HeapElement cur;
            pq.extractMin(cur);
            opCount++;
            if (opCount <= 5) {
                cout << "  Op " << opCount << " [extractMin() -> ("
                     << formatKm(cur.distTenths) << ", v" << cur.vertex << ")]: ";
                pq.display();
            }

            // Lazy deletion: skip stale entries
            if (cur.distTenths > dist[cur.vertex]) {
                continue;
            }

            AdjNode* edge = adj[cur.vertex];
            while (edge != nullptr) {
                int newDist = dist[cur.vertex] + edge->weightTenths;
                if (newDist < dist[edge->to]) {
                    dist[edge->to] = newDist;
                    pred[edge->to] = cur.vertex;
                    if (pq.insert(newDist, edge->to)) {
                        opCount++;
                        if (opCount <= 5) {
                            cout << "  Op " << opCount << " [insert("
                                 << formatKm(newDist) << ", v" << edge->to << ")]: ";
                            pq.display();
                        }
                    }
                }
                edge = edge->next;
            }
        }

        cout << "\nShortest Distances from Vertex " << start
             << " (" << names[start] << "):\n";
        for (int i = 0; i < NUM_VERTICES; i++) {
            cout << "  To " << i << " (" << names[i] << "): "
                 << formatKm(dist[i]) << " | Predecessor: ";
            if (pred[i] == -1) cout << "None\n";
            else cout << pred[i] << " (" << names[pred[i]] << ")\n";
        }

        // Reconstruct path from start to dest
        int path[NUM_VERTICES];
        int pathLen = 0;
        int curr = dest;
        while (curr != -1 && pathLen < NUM_VERTICES) {
            path[pathLen++] = curr;
            curr = pred[curr];
        }

        cout << "\nComplete Shortest Path (" << start << " -> " << dest << "):\n  ";
        for (int i = pathLen - 1; i >= 0; i--) {
            cout << path[i] << " (" << names[path[i]] << ")";
            if (i > 0) cout << " -> ";
        }
        cout << "\nTotal Distance: " << formatKm(dist[dest]) << "\n";
    }
};

// ---------------- PART 5: Topological Sort & Cycle Detection ----------------
class CourseDAG {
private:
    string courses[NUM_COURSES];
    int adjMatrix[NUM_COURSES][NUM_COURSES];

public:
    CourseDAG() {
        courses[0] = "Programming Fundamentals (PF)";
        courses[1] = "Object-Oriented Programming (OOP)";
        courses[2] = "Data Structures & Algorithms (DSA)";
        courses[3] = "Database Systems (DB)";
        courses[4] = "Operating Systems (OS)";
        courses[5] = "Artificial Intelligence (AI)";
        resetDAG();
    }

    void resetDAG() {
        for (int i = 0; i < NUM_COURSES; i++)
            for (int j = 0; j < NUM_COURSES; j++)
                adjMatrix[i][j] = 0;

        // 7 acyclic dependency edges (A -> B means A before B)
        adjMatrix[0][1] = 1; // PF  -> OOP
        adjMatrix[1][2] = 1; // OOP -> DSA
        adjMatrix[1][3] = 1; // OOP -> DB
        adjMatrix[2][4] = 1; // DSA -> OS
        adjMatrix[2][5] = 1; // DSA -> AI
        adjMatrix[3][5] = 1; // DB  -> AI
        adjMatrix[4][5] = 1; // OS  -> AI
    }

    void addEdge(int u, int v) {
        adjMatrix[u][v] = 1;
    }

    void displayEdges() const {
        cout << "Dependency Edges (A -> B means A before B):\n";
        for (int i = 0; i < NUM_COURSES; i++) {
            for (int j = 0; j < NUM_COURSES; j++) {
                if (adjMatrix[i][j]) {
                    cout << "  " << i << " (" << courses[i] << ") -> "
                         << j << " (" << courses[j] << ")\n";
                }
            }
        }
    }

    void runKahn() const {
        int indeg[NUM_COURSES];
        for (int j = 0; j < NUM_COURSES; j++) {
            indeg[j] = 0;
            for (int i = 0; i < NUM_COURSES; i++) {
                if (adjMatrix[i][j]) indeg[j]++;
            }
        }

        cout << "\nInitial Indegrees:\n";
        for (int i = 0; i < NUM_COURSES; i++) {
            cout << "  " << i << " (" << courses[i] << "): " << indeg[i] << "\n";
        }

        IntQueue q;
        cout << "Vertices initially with indegree 0: ";
        bool anyZero = false;
        for (int i = 0; i < NUM_COURSES; i++) {
            if (indeg[i] == 0) {
                q.enqueue(i);
                cout << i << " ";
                anyZero = true;
            }
        }
        if (!anyZero) cout << "None";
        cout << "\n";

        int order[NUM_COURSES];
        int processed = 0;

        while (!q.isEmpty()) {
            int u = q.dequeue();
            order[processed++] = u;
            for (int v = 0; v < NUM_COURSES; v++) {
                if (adjMatrix[u][v]) {
                    indeg[v]--;
                    if (indeg[v] == 0) {
                        q.enqueue(v);
                    }
                }
            }
        }

        cout << "Processed Vertices: " << processed << " / " << NUM_COURSES << "\n";
        if (processed == NUM_COURSES) {
            cout << "Result: VALID TOPOLOGICAL ORDERING EXISTS (Acyclic DAG):\n  ";
            for (int i = 0; i < processed; i++) {
                if (i > 0) cout << " -> ";
                cout << order[i] << " [" << courses[order[i]] << "]";
            }
            cout << "\n";
        } else {
            cout << "Result: CYCLE DETECTED! No valid topological ordering exists.\n";
        }
    }
};

void runPart5Demo() {
    CourseDAG dag;
    cout << "\n--- PART 5: TOPOLOGICAL SORTING & CYCLE DETECTION ---\n";
    cout << "\n[Step 1] Original Acyclic Course Dependency Graph:\n";
    dag.displayEdges();
    dag.runKahn();

    cout << "\n[Step 2] Adding Reverse Edge 4 (OS) -> 2 (DSA) to Introduce a Cycle:\n";
    dag.addEdge(4, 2);
    dag.displayEdges();
    dag.runKahn();
}

// ------------------------------ main() --------------------------------------
int main() {
    displayBanner();

    HaripurGraph graph;
    int choice;

    do {
        cout << "\n=== HARIPUR CITY INFORMATION & NAVIGATION SYSTEM ===\n";
        cout << "1. View Personalized Parameters\n";
        cout << "2. Part 1: Hash Tables (Chaining & Linear Probing)\n";
        cout << "3. Part 2: Binary Search Tree (BST)\n";
        cout << "4. Part 3: Graph Adjacency List, BFS & DFS\n";
        cout << "5. Part 4: Dijkstra Shortest Path & Custom Min-Heap\n";
        cout << "6. Part 5: Topological Sorting & Cycle Detection\n";
        cout << "7. Redisplay Identification Banner\n";
        cout << "0. Exit\n";
        choice = readInt("Select an option: ");

        switch (choice) {
            case 1: displayParameters(); break;
            case 2: runPart1Menu(); break;
            case 3: runPart2Menu(); break;
            case 4:
                graph.displayVertices();
                graph.displayAdjacencyList();
                graph.runBFS(START_VERTEX);
                graph.runDFS(START_VERTEX);
                break;
            case 5:
                graph.runDijkstra(START_VERTEX, DEST_VERTEX);
                break;
            case 6:
                runPart5Demo();
                break;
            case 7:
                displayBanner();
                break;
            case 0:
                cout << "Exiting Information & Navigation System. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Please select 0 to 7.\n";
        }
    } while (choice != 0);

    return 0;
}
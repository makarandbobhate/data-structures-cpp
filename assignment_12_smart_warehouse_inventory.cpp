// assignment_12_smart_warehouse_inventory.cpp
// Assignment 12: Smart Warehouse Inventory System (Unit IV)
#include <iostream>
#include <string>
#include <queue>
#include <vector>
using namespace std;
struct SKUNode {
    int productId;
    string name;
    int stock;
    int reorderLevel;
    SKUNode *left, *right;
    SKUNode(int id, string n, int s, int rl)
        : productId(id), name(n), stock(s), reorderLevel(rl), left(nullptr), right(nullptr) {}
};
struct RestockAlert {
    int productId;
    string name;
    int currentStock;
};
// Manual Binary Min-Heap: lowest remaining stock has highest restocking urgency
class RestockMinHeap {
    vector<RestockAlert> heap;
    void siftUp(int i) {
        while (i > 0) {
            int p = (i - 1) / 2;
            if (heap[i].currentStock < heap[p].currentStock) {
                swap(heap[i], heap[p]);
                i = p;
            } else break;
        }
    }
    void siftDown(int i) {
        int n = heap.size();
        while (true) {
            int smallest = i, l = 2 * i + 1, r = 2 * i + 2;
            if (l < n && heap[l].currentStock < heap[smallest].currentStock) smallest = l;
            if (r < n && heap[r].currentStock < heap[smallest].currentStock) smallest = r;
            if (smallest != i) { swap(heap[i], heap[smallest]); i = smallest; }
            else break;
        }
    }
public:
    bool empty() { return heap.empty(); }
    void push(RestockAlert alert) {
        heap.push_back(alert);
        siftUp(heap.size() - 1);
    }
    RestockAlert extractMin() {
        RestockAlert top = heap[0];
        heap[0] = heap.back();
        heap.pop_back();
        if (!heap.empty()) siftDown(0);
        return top;
    }
};
class SmartWarehouse {
    SKUNode* root;
    RestockMinHeap restockHeap;
    SKUNode* insert(SKUNode* node, int id, string name, int stock, int rl) {
        if (!node) return new SKUNode(id, name, stock, rl);
        if (id < node->productId) node->left = insert(node->left, id, name, stock, rl);
        else if (id > node->productId) node->right = insert(node->right, id, name, stock, rl);
        return node;
    }
    SKUNode* search(SKUNode* node, int id) {
        if (!node || node->productId == id) return node;
        return (id < node->productId) ? search(node->left, id) : search(node->right, id);
    }
    void preorder(SKUNode* n)  { if (!n) return; cout << n->productId << " "; preorder(n->left); preorder(n->right); }
    void inorder(SKUNode* n)   { if (!n) return; inorder(n->left); cout << n->productId << "(" << n->name << ":" << n->stock << ") "; inorder(n->right); }
    void postorder(SKUNode* n) { if (!n) return; postorder(n->left); postorder(n->right); cout << n->productId << " "; }
public:
    SmartWarehouse() : root(nullptr) {}
    void addSKU(int id, string name, int stock, int reorderLvl) {
        root = insert(root, id, name, stock, reorderLvl);
        if (stock <= reorderLvl) {
            restockHeap.push({id, name, stock});
            cout << "[ALERT] SKU #" << id << " (" << name << ") stock=" << stock << " queued for restock.\n";
        }
    }
    void dispatchShipment(int id, int qty) {
        SKUNode* s = search(root, id);
        if (!s) { cout << "SKU #" << id << " not found.\n"; return; }
        s->stock = max(0, s->stock - qty);
        cout << "Dispatched " << qty << " units of " << s->name << " (Remaining: " << s->stock << ")\n";
        if (s->stock <= s->reorderLevel) {
            restockHeap.push({s->productId, s->name, s->stock});
            cout << "  -> Triggered Urgent Restock Alert for SKU #" << id << "!\n";
        }
    }
    void processRestockQueue(int replenishAmount) {
        cout << "\n=== Processing Urgent Restocking Requests (Min-Heap: Lowest Stock First) ===\n";
        while (!restockHeap.empty()) {
            RestockAlert a = restockHeap.extractMin();
            SKUNode* s = search(root, a.productId);
            if (s) {
                s->stock += replenishAmount;
                cout << "Restocked SKU #" << a.productId << " (" << a.name
                     << ") from " << a.currentStock << " -> " << s->stock << " units.\n";
            }
        }
    }
    void showReports() {
        cout << "\n=== Warehouse BST Inventory Reports ===\n";
        cout << "Preorder   : "; preorder(root);  cout << "\n";
        cout << "Inorder    : "; inorder(root);   cout << "\n";
        cout << "Postorder  : "; postorder(root); cout << "\n";
        cout << "Level-Order: ";
        if (!root) { cout << "\n"; return; }
        queue<SKUNode*> q;
        q.push(root);
        while (!q.empty()) {
            SKUNode* cur = q.front(); q.pop();
            cout << cur->productId << " ";
            if (cur->left)  q.push(cur->left);
            if (cur->right) q.push(cur->right);
        }
        cout << "\n";
    }
};
int main() {
    SmartWarehouse wh;
    wh.addSKU(400, "Arduino UNO", 25, 10);
    wh.addSKU(200, "SSD 1TB", 8, 10);
    wh.addSKU(600, "Cooling Pad", 30, 12);
    wh.addSKU(100, "HDMI Cable", 4, 15);
    wh.addSKU(300, "RAM 16GB", 15, 10);
    wh.dispatchShipment(300, 13); // Drops RAM 16GB to 2 units -> most urgent!
    wh.showReports();
    wh.processRestockQueue(50);
    return 0;
}

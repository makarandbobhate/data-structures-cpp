// assignment_08_ecommerce_product_catalog.cpp
// Assignment 08: E-Commerce Product Catalog and Inventory System (Unit III)
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;
const int TABLE_SIZE = 11; // Prime table size for Open Addressing
struct ProductNode {
    int id;
    string name;
    double price;
    int stock;
    ProductNode* next;
    ProductNode(int i, string n, double p, int s)
        : id(i), name(n), price(p), stock(s), next(nullptr) {}
};
enum SlotState { EMPTY, OCCUPIED, DELETED };
struct HashSlot {
    int key;
    ProductNode* prodPtr;
    SlotState state;
    HashSlot() : key(-1), prodPtr(nullptr), state(EMPTY) {}
};
class EcommerceCatalog {
    ProductNode* head;
    HashSlot table[TABLE_SIZE];
    int activeCount;
    int hashFunc(int id) { return id % TABLE_SIZE; }
    int findSlot(int id) {
        int h = hashFunc(id);
        for (int i = 0; i < TABLE_SIZE; i++) {
            int idx = (h + i) % TABLE_SIZE;
            if (table[idx].state == EMPTY) return -1;
            if (table[idx].state == OCCUPIED && table[idx].key == id) return idx;
        }
        return -1;
    }
public:
    EcommerceCatalog() : head(nullptr), activeCount(0) {}
    void addProduct(int id, string name, double price, int stock) {
        if (activeCount >= TABLE_SIZE) { cout << "Hash Table full!\n"; return; }
        if (findSlot(id) != -1) { cout << "Duplicate Product ID " << id << ".\n"; return; }
        ProductNode* node = new ProductNode(id, name, price, stock);
        node->next = head;
        head = node;
        int h = hashFunc(id);
        int probes = 0;
        for (int i = 0; i < TABLE_SIZE; i++) {
            int idx = (h + i) % TABLE_SIZE;
            probes++;
            if (table[idx].state != OCCUPIED) {
                table[idx].key = id;
                table[idx].prodPtr = node;
                table[idx].state = OCCUPIED;
                activeCount++;
                cout << "Added [" << id << "] " << name << " at slot " << idx
                     << " (probes: " << probes << ")\n";
                return;
            }
        }
    }
    void searchProduct(int id) {
        int slot = findSlot(id);
        if (slot == -1) { cout << "Product ID " << id << " not found.\n"; return; }
        ProductNode* p = table[slot].prodPtr;
        cout << "Found at Slot[" << slot << "]: " << p->name
             << " | Rs." << fixed << setprecision(2) << p->price
             << " | Stock: " << p->stock << "\n";
    }
    void updateProduct(int id, double newPrice, int newStock) {
        int slot = findSlot(id);
        if (slot == -1) { cout << "Product ID " << id << " not found.\n"; return; }
        table[slot].prodPtr->price = newPrice;
        table[slot].prodPtr->stock = newStock;
        cout << "Updated Product #" << id << " -> Rs." << newPrice << ", Stock: " << newStock << "\n";
    }
    void removeProduct(int id) {
        int slot = findSlot(id);
        if (slot == -1) { cout << "Product ID " << id << " not found.\n"; return; }
        // 1. Mark tombstone in Open Addressing table
        table[slot].state = DELETED;
        table[slot].prodPtr = nullptr;
        activeCount--;
        // 2. Unlink from Singly Linked List
        ProductNode *cur = head, *prev = nullptr;
        while (cur && cur->id != id) { prev = cur; cur = cur->next; }
        if (cur) {
            if (prev) prev->next = cur->next; else head = cur->next;
            cout << "Removed Discontinued Product #" << id << " (" << cur->name << ") [Slot " << slot << " -> DELETED]\n";
            delete cur;
        }
    }
    void displayHashTable() {
        cout << "\n--- Open Addressing Table (Linear Probing) ---\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "Slot[" << setw(2) << i << "]: ";
            if (table[i].state == EMPTY) cout << "EMPTY\n";
            else if (table[i].state == DELETED) cout << "<DELETED TOMBSTONE>\n";
            else cout << "ID " << table[i].key << " (" << table[i].prodPtr->name << ")\n";
        }
    }
    void displayCatalog() {
        cout << "\n--- Active E-Commerce Catalog (Linked List) ---\n";
        for (ProductNode* cur = head; cur; cur = cur->next) {
            cout << "#" << cur->id << " | " << left << setw(20) << cur->name
                 << " | Rs." << fixed << setprecision(2) << cur->price
                 << " | Stock: " << cur->stock << "\n";
        }
    }
};
int main() {
    EcommerceCatalog shop;
    shop.addProduct(100, "Wireless Mouse", 499.00, 35);   // 100 % 11 = 1
    shop.addProduct(111, "Laptop Stand", 899.00, 20);     // 111 % 11 = 1 -> probe slot 2
    shop.addProduct(122, "USB-C Hub", 1299.00, 14);       // 122 % 11 = 1 -> probe slot 3
    shop.addProduct(105, "Mechanical Keyboard", 2499.00, 10); // 105 % 11 = 6
    shop.removeProduct(111); // Marks slot 2 as DELETED tombstone
    shop.searchProduct(122); // Still finds 122 at slot 3 by crossing tombstone!
    shop.updateProduct(122, 1199.00, 18);
    shop.displayHashTable();
    shop.displayCatalog();
    return 0;
}

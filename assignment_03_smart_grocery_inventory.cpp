// assignment_03_smart_grocery_inventory.cpp
// Assignment 03: Smart Grocery Inventory Management System (Unit I)
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;
const int MAX_ITEMS = 100;
struct Product {
    int id;
    string name;
    string category;
    double price;
    int quantity;
    string expiryDate; // Format: YYYY-MM-DD
};
class GroceryInventory {
    Product items[MAX_ITEMS];
    int count;
    void heapifyPrice(int n, int i) {
        int largest = i;
        int l = 2 * i + 1, r = 2 * i + 2;
        if (l < n && items[l].price > items[largest].price) largest = l;
        if (r < n && items[r].price > items[largest].price) largest = r;
        if (largest != i) {
            swap(items[i], items[largest]);
            heapifyPrice(n, largest);
        }
    }
    int partitionQty(int low, int high) {
        int pivot = items[high].quantity;
        int i = low - 1;
        for (int j = low; j < high; j++) {
            if (items[j].quantity <= pivot) swap(items[++i], items[j]);
        }
        swap(items[i + 1], items[high]);
        return i + 1;
    }
    void quickSortQty(int low, int high) {
        if (low < high) {
            int p = partitionQty(low, high);
            quickSortQty(low, p - 1);
            quickSortQty(p + 1, high);
        }
    }
    void sortById() {
        for (int i = 1; i < count; i++) {
            Product key = items[i];
            int j = i - 1;
            while (j >= 0 && items[j].id > key.id) {
                items[j + 1] = items[j];
                j--;
            }
            items[j + 1] = key;
        }
    }
public:
    GroceryInventory() : count(0) {}
    void addProduct(int id, string name, string cat, double price, int qty, string exp) {
        if (count >= MAX_ITEMS) { cout << "Inventory full!\n"; return; }
        items[count++] = {id, name, cat, price, qty, exp};
    }
    void sortByPriceHeap() {
        for (int i = count / 2 - 1; i >= 0; i--) heapifyPrice(count, i);
        for (int i = count - 1; i > 0; i--) {
            swap(items[0], items[i]);
            heapifyPrice(i, 0);
        }
        cout << "Sorted by Price ascending (Heap Sort).\n";
    }
    void sortByQuantityQuick() {
        if (count > 1) quickSortQty(0, count - 1);
        cout << "Sorted by Quantity ascending (Quick Sort).\n";
    }
    void sortByExpiry() {
        for (int i = 1; i < count; i++) {
            Product key = items[i];
            int j = i - 1;
            while (j >= 0 && items[j].expiryDate > key.expiryDate) {
                items[j + 1] = items[j];
                j--;
            }
            items[j + 1] = key;
        }
        cout << "Sorted by Expiry Date (FEFO - Insertion Sort).\n";
    }
    int searchById(int id) {
        sortById();
        int l = 0, r = count - 1;
        while (l <= r) {
            int m = l + (r - l) / 2;
            if (items[m].id == id) return m;
            if (items[m].id < id) l = m + 1;
            else r = m - 1;
        }
        return -1;
    }
    int searchByName(const string& name) {
        for (int i = 0; i < count; i++)
            if (items[i].name == name) return i;
        return -1;
    }
    void updateStock(int id, double newPrice, int newQty) {
        int idx = searchById(id);
        if (idx == -1) { cout << "Product ID " << id << " not found.\n"; return; }
        items[idx].price = newPrice;
        items[idx].quantity = newQty;
        cout << "Updated " << items[idx].name << " -> Rs." << newPrice << ", Qty: " << newQty << "\n";
    }
    void deleteProduct(int id) {
        int idx = searchById(id);
        if (idx == -1) { cout << "Product ID " << id << " not found.\n"; return; }
        for (int i = idx; i < count - 1; i++) items[i] = items[i + 1];
        count--;
        cout << "Deleted Product ID " << id << ".\n";
    }
    void display() {
        cout << left << setw(6) << "ID" << setw(18) << "Name" << setw(12) << "Category"
             << setw(10) << "Price" << setw(6) << "Qty" << "Expiry\n";
        cout << string(64, '-') << "\n";
        for (int i = 0; i < count; i++) {
            cout << left << setw(6) << items[i].id << setw(18) << items[i].name
                 << setw(12) << items[i].category << setw(10) << fixed << setprecision(2) << items[i].price
                 << setw(6) << items[i].quantity << items[i].expiryDate << "\n";
        }
    }
};
int main() {
    GroceryInventory store;
    store.addProduct(305, "Peanut Butter", "Pantry", 249.00, 18, "2027-06-15");
    store.addProduct(301, "Whole Wheat Bread", "Bakery", 55.00, 9, "2026-12-12");
    store.addProduct(304, "Amla Juice", "Beverages", 180.00, 25, "2027-03-01");
    store.addProduct(302, "Organic Sprouts", "Produce", 45.00, 6, "2026-12-10");
    store.sortByPriceHeap();
    store.display();
    cout << "\n";
    store.sortByExpiry();
    store.display();
    cout << "\nSearch by Name 'Amla Juice': index " << store.searchByName("Amla Juice") << "\n";
    store.updateStock(301, 60.00, 15);
    store.deleteProduct(302);
    return 0;
}

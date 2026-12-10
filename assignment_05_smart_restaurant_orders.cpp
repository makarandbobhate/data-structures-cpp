// assignment_05_smart_restaurant_orders.cpp
// Assignment 05: Smart Restaurant Order Management System (Unit II)
#include <iostream>
#include <string>
#include <vector>
using namespace std;
struct Order {
    int orderId;
    string customer;
    string dish;
    bool isVIP;
};
struct Node {
    Order data;
    Node* next;
    Node(Order o) : data(o), next(nullptr) {}
};
class LinkedQueue {
    Node *front, *rear;
public:
    LinkedQueue() : front(nullptr), rear(nullptr) {}
    bool isEmpty() { return front == nullptr; }
    void enqueue(Order o) {
        Node* temp = new Node(o);
        if (!rear) { front = rear = temp; return; }
        rear->next = temp;
        rear = temp;
    }
    Order dequeue() {
        Node* temp = front;
        Order o = temp->data;
        front = front->next;
        if (!front) rear = nullptr;
        delete temp;
        return o;
    }
    bool removeById(int id, Order& removed) {
        Node *curr = front, *prev = nullptr;
        while (curr) {
            if (curr->data.orderId == id) {
                removed = curr->data;
                if (!prev) front = curr->next;
                else prev->next = curr->next;
                if (curr == rear) rear = prev;
                delete curr;
                return true;
            }
            prev = curr;
            curr = curr->next;
        }
        return false;
    }
};
class CancelStack {
    Node* top;
public:
    CancelStack() : top(nullptr) {}
    bool isEmpty() { return top == nullptr; }
    void push(Order o) {
        Node* temp = new Node(o);
        temp->next = top;
        top = temp;
    }
    Order pop() {
        Node* temp = top;
        Order o = temp->data;
        top = top->next;
        delete temp;
        return o;
    }
    void display() {
        if (isEmpty()) { cout << "No cancelled orders.\n"; return; }
        cout << "\n--- Cancelled Orders History (Stack: Latest First) ---\n";
        for (Node* curr = top; curr; curr = curr->next) {
            cout << "Order #" << curr->data.orderId << " | " << curr->data.customer
                 << " | " << curr->data.dish << (curr->data.isVIP ? " [VIP]" : "") << "\n";
        }
    }
};
struct MenuNode {
    string name;
    vector<MenuNode> children;
};
void displayMenuRecursive(const MenuNode& node, int level = 0) {
    cout << string(level * 3, ' ') << (level == 0 ? "" : "|- ") << node.name << "\n";
    for (const auto& child : node.children) {
        displayMenuRecursive(child, level + 1);
    }
}
class RestaurantSystem {
    LinkedQueue vipQ, regularQ;
    CancelStack cancelStack;
public:
    void placeOrder(int id, string cust, string dish, bool vip) {
        Order o = {id, cust, dish, vip};
        if (vip) { vipQ.enqueue(o); cout << "[VIP ORDER]     #" << id << " placed by " << cust << " (" << dish << 
")\n"; }
        else     { regularQ.enqueue(o); cout << "[REGULAR ORDER] #" << id << " placed by " << cust << " (" << 
dish << ")\n"; }
    }
    void cancelOrder(int id) {
        Order removed;
        if (vipQ.removeById(id, removed) || regularQ.removeById(id, removed)) {
            cancelStack.push(removed);
            cout << "Cancelled Order #" << id << " -> Pushed to Cancel Stack.\n";
        } else {
            cout << "Order #" << id << " not found in pending queues.\n";
        }
    }
    void undoLastCancel() {
        if (cancelStack.isEmpty()) { cout << "Nothing to restore.\n"; return; }
        Order o = cancelStack.pop();
        if (o.isVIP) vipQ.enqueue(o);
        else regularQ.enqueue(o);
        cout << "Restored Order #" << o.orderId << " (" << o.dish << ") back to kitchen queue.\n";
    }
    void serveNextOrder() {
        Order o;
        if (!vipQ.isEmpty()) o = vipQ.dequeue();
        else if (!regularQ.isEmpty()) o = regularQ.dequeue();
        else { cout << "Kitchen queue empty.\n"; return; }
        cout << "Kitchen Serving -> Order #" << o.orderId << " | " << o.customer
             << " | " << o.dish << (o.isVIP ? " [VIP PRIORITY]" : " [REGULAR]") << "\n";
    }
    void showCancelled() { cancelStack.display(); }
};
int main() {
    MenuNode menu = {"Restaurant Menu", {
        {"Starters", {{"Paneer Tikka - Rs.220", {}}, {"Veg Manchurian - Rs.180", {}}}},
        {"Main Course", {{"Dal Tadka - Rs.190", {}}, {"Veg Biryani - Rs.260", {}}}}
    }};
    cout << "=== Recursive Menu Navigation ===\n";
    displayMenuRecursive(menu);
    cout << "\n=== Order Processing ===\n";
    RestaurantSystem rs;
    rs.placeOrder(501, "Riya", "Veg Biryani", false);
    rs.placeOrder(502, "Siddharth", "Paneer Tikka", true);
    rs.placeOrder(503, "Meera", "Dal Tadka", false);
    rs.placeOrder(504, "Kabir", "Veg Manchurian", true);
    rs.cancelOrder(503);
    rs.showCancelled();
    cout << "\n=== Kitchen Dispatch ===\n";
    rs.serveNextOrder();
    rs.serveNextOrder();
    rs.undoLastCancel();
    rs.serveNextOrder();
    rs.serveNextOrder();
    return 0;
}

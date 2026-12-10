// assignment_04_smart_customer_service_calls.cpp
// Assignment 04: Smart Customer Service and Call Management System (Unit II)
#include <iostream>
#include <string>
using namespace std;
const int MAX = 50;
struct CallRequest {
    int id;
    string customer;
    string issue;
    int priority; // 1: Normal, 2: High, 3: Critical
};
class CircularQueue {
    CallRequest data[MAX];
    int frontIdx, rearIdx, size;
public:
    CircularQueue() : frontIdx(0), rearIdx(-1), size(0) {}
    bool isEmpty() { return size == 0; }
    bool isFull()  { return size == MAX; }
    void enqueue(CallRequest c) {
        if (isFull()) { cout << "Regular Queue Overflow!\n"; return; }
        rearIdx = (rearIdx + 1) % MAX;
        data[rearIdx] = c;
        size++;
    }
    CallRequest dequeue() {
        CallRequest c = data[frontIdx];
        frontIdx = (frontIdx + 1) % MAX;
        size--;
        return c;
    }
};
class PriorityQueue {
    CallRequest data[MAX];
    int size;
public:
    PriorityQueue() : size(0) {}
    bool isEmpty() { return size == 0; }
    void enqueue(CallRequest c) {
        if (size == MAX) { cout << "Priority Queue Overflow!\n"; return; }
        int i = size - 1;
        while (i >= 0 && data[i].priority < c.priority) {
            data[i + 1] = data[i];
            i--;
        }
        data[i + 1] = c;
        size++;
    }
    CallRequest dequeue() {
        CallRequest highest = data[0];
        for (int i = 0; i < size - 1; i++) data[i] = data[i + 1];
        size--;
        return highest;
    }
};
class ResolvedStack {
    CallRequest data[MAX];
    int top;
public:
    ResolvedStack() : top(-1) {}
    bool isEmpty() { return top == -1; }
    void push(CallRequest c) {
        if (top == MAX - 1) { cout << "History Stack Overflow!\n"; return; }
        data[++top] = c;
    }
    void displayLatestHistory() {
        if (isEmpty()) { cout << "No resolved calls yet.\n"; return; }
        cout << "\n--- Recently Resolved Calls (LIFO Stack) ---\n";
        for (int i = top; i >= 0; i--) {
            cout << "#" << data[i].id << " | " << data[i].customer
                 << " | " << data[i].issue << " | Priority: " << data[i].priority << "\n";
        }
    }
};
// Recursive IVR Navigation Simulation
void navigateIVR(const string& menuPath, int depth) {
    string indent(depth * 2, ' ');
    cout << indent << "[IVR Level " << depth << "] Entering: " << menuPath << "\n";
    if (depth == 2) {
        cout << indent << "  -> Base Case Reached: Routing call to Specialist Agent.\n";
        return;
    }
    if (menuPath == "Main Menu") {
        navigateIVR("Technical Support", depth + 1);
    } else if (menuPath == "Technical Support") {
        navigateIVR("Broadband Outage Desk", depth + 1);
    }
    cout << indent << "[IVR Level " << depth << "] Returning from: " << menuPath << "\n";
}
class CallCenter {
    CircularQueue regularQ;
    PriorityQueue urgentQ;
    ResolvedStack history;
public:
    void receiveCall(int id, string name, string issue, int prio) {
        CallRequest c = {id, name, issue, prio};
        if (prio > 1) {
            urgentQ.enqueue(c);
            cout << "[URGENT P" << prio << "] Queued Call #" << id << " (" << name << ")\n";
        } else {
            regularQ.enqueue(c);
            cout << "[NORMAL]    Queued Call #" << id << " (" << name << ")\n";
        }
    }
    void handleNextCall() {
        CallRequest c;
        if (!urgentQ.isEmpty()) {
            c = urgentQ.dequeue();
            cout << "Serving URGENT Call #" << c.id << " - " << c.customer << " (" << c.issue << ")\n";
        } else if (!regularQ.isEmpty()) {
            c = regularQ.dequeue();
            cout << "Serving NORMAL Call #" << c.id << " - " << c.customer << " (" << c.issue << ")\n";
        } else {
            cout << "No pending calls.\n";
            return;
        }
        history.push(c);
    }
    void showHistory() { history.displayLatestHistory(); }
};
int main() {
    CallCenter cc;
    cout << "=== Automated IVR Traversal (Recursion) ===\n";
    navigateIVR("Main Menu", 0);
    cout << "\n=== Incoming Calls ===\n";
    cc.receiveCall(101, "Amit", "Plan inquiry", 1);
    cc.receiveCall(102, "Priya", "Account hacked", 3);
    cc.receiveCall(103, "Vikram", "Billing copy", 1);
    cc.receiveCall(104, "Neha", "Service down", 2);
    cout << "\n=== Processing Order ===\n";
    for (int i = 0; i < 4; i++) cc.handleNextCall();
    cc.showHistory();
    return 0;
}

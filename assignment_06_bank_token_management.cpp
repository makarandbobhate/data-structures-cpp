// assignment_06_bank_token_management.cpp
// Assignment 06: Bank Token Management System (Unit II)
#include <iostream>
#include <string>
#include <queue>
#include <stack>
using namespace std;
struct Token {
    int tokenNo;
    string name;
    string service;
    int priority; // 3: Differently-Abled, 2: Senior Citizen, 1: Regular
    int arrivalSeq;
};
// Comparator for max-heap priority queue (higher priority first; earlier arrival on tie)
struct TokenCompare {
    bool operator()(const Token& a, const Token& b) {
        if (a.priority != b.priority) return a.priority < b.priority;
        return a.arrivalSeq > b.arrivalSeq;
    }
};
class BankTokenSystem {
    queue<Token> regularQueue;
    priority_queue<Token, vector<Token>, TokenCompare> priorityQueue;
    stack<Token> servedHistory;
    int nextTokenNo;
    int seqCounter;
    string categoryLabel(int p) {
        if (p == 3) return "Differently-Abled";
        if (p == 2) return "Senior Citizen";
        return "Regular";
    }
public:
    BankTokenSystem() : nextTokenNo(1001), seqCounter(0) {}
    void issueToken(string name, string service, int priority) {
        Token t = {nextTokenNo++, name, service, priority, seqCounter++};
        if (priority > 1) priorityQueue.push(t);
        else regularQueue.push(t);
        cout << "Issued Token #" << t.tokenNo << " | " << t.name
             << " | " << categoryLabel(priority) << " | Service: " << t.service << "\n";
    }
    void serveNextCustomer() {
        Token t;
        if (!priorityQueue.empty()) {
            t = priorityQueue.top();
            priorityQueue.pop();
            cout << "[COUNTER CALL - PRIORITY] Token #" << t.tokenNo
                 << " (" << t.name << " - " << categoryLabel(t.priority) << ")\n";
        } else if (!regularQueue.empty()) {
            t = regularQueue.front();
            regularQueue.pop();
            cout << "[COUNTER CALL - REGULAR]  Token #" << t.tokenNo
                 << " (" << t.name << " - " << t.service << ")\n";
        } else {
            cout << "No customers waiting.\n";
            return;
        }
        servedHistory.push(t);
    }
    void showRecentlyServed() {
        if (servedHistory.empty()) { cout << "No customers served yet.\n"; return; }
        cout << "\n--- Recently Served Customers (LIFO Stack) ---\n";
        stack<Token> temp = servedHistory;
        while (!temp.empty()) {
            Token t = temp.top();
            temp.pop();
            cout << "Token #" << t.tokenNo << " | " << t.name
                 << " | " << t.service << " [" << categoryLabel(t.priority) << "]\n";
        }
    }
    void showQueueCounts() {
        cout << "Waiting -> Priority: " << priorityQueue.size()
             << " | Regular: " << regularQueue.size()
             << " | Served: " << servedHistory.size() << "\n";
    }
};
int main() {
    BankTokenSystem bank;
    bank.issueToken("Suresh Deshmukh", "Cash Deposit", 1);
    bank.issueToken("Meena Joshi", "Pension Withdrawal", 2);
    bank.issueToken("Rahul Patil", "Account Opening", 1);
    bank.issueToken("Aarti Kulkarni", "Loan Inquiry", 3);
    bank.issueToken("Gopal Rao", "Passbook Update", 2);
    cout << "\n";
    bank.showQueueCounts();
    cout << "\n=== Serving Customers at Counter ===\n";
    for (int i = 0; i < 5; i++) bank.serveNextCustomer();
    bank.showRecentlyServed();
    return 0;
}

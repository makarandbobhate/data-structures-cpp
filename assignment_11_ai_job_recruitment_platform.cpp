// assignment_11_ai_job_recruitment_platform.cpp
// Assignment 11: AI Based Job Recruitment Platform (Unit IV)
#include <iostream>
#include <string>
#include <queue>
#include <vector>
#include <iomanip>
using namespace std;
struct Candidate {
    int id;
    string name;
    double skillScore;
    double interviewScore;
    double composite;
    Candidate *left, *right;
    Candidate(int i, string n, double sk, double iv)
        : id(i), name(n), skillScore(sk), interviewScore(iv),
          composite(0.6 * sk + 0.4 * iv), left(nullptr), right(nullptr) {}
};
class RecruitmentBST {
    Candidate* root;
    Candidate* insert(Candidate* node, int id, string name, double sk, double iv) {
        if (!node) return new Candidate(id, name, sk, iv);
        if (id < node->id) node->left = insert(node->left, id, name, sk, iv);
        else if (id > node->id) node->right = insert(node->right, id, name, sk, iv);
        else cout << "Candidate ID " << id << " already exists.\n";
        return node;
    }
    Candidate* search(Candidate* node, int id) {
        if (!node || node->id == id) return node;
        return (id < node->id) ? search(node->left, id) : search(node->right, id);
    }
    Candidate* minNode(Candidate* node) {
        while (node && node->left) node = node->left;
        return node;
    }
    Candidate* remove(Candidate* node, int id) {
        if (!node) return nullptr;
        if (id < node->id) node->left = remove(node->left, id);
        else if (id > node->id) node->right = remove(node->right, id);
        else {
            if (!node->left)  { Candidate* r = node->right; delete node; return r; }
            if (!node->right) { Candidate* l = node->left;  delete node; return l; }
            Candidate* succ = minNode(node->right);
            node->id = succ->id; node->name = succ->name;
            node->skillScore = succ->skillScore; node->interviewScore = succ->interviewScore;
            node->composite = succ->composite;
            node->right = remove(node->right, succ->id);
        }
        return node;
    }
    void preorder(Candidate* n)  { if (!n) return; cout << n->id << "(" << n->name << ") "; preorder(n->left); 
preorder(n->right); }
    void inorder(Candidate* n)   { if (!n) return; inorder(n->left); cout << n->id << "(" << n->name << ") "; 
inorder(n->right); }
    void postorder(Candidate* n) { if (!n) return; postorder(n->left); postorder(n->right); cout << n->id << "(" 
<< n->name << ") "; }
    void collectAll(Candidate* n, vector<Candidate*>& list) {
        if (!n) return;
        list.push_back(n);
        collectAll(n->left, list);
        collectAll(n->right, list);
    }
    void heapify(vector<Candidate*>& h, int n, int i) {
        int largest = i, l = 2 * i + 1, r = 2 * i + 2;
        if (l < n && h[l]->composite > h[largest]->composite) largest = l;
        if (r < n && h[r]->composite > h[largest]->composite) largest = r;
        if (largest != i) { swap(h[i], h[largest]); heapify(h, n, largest); }
    }
public:
    RecruitmentBST() : root(nullptr) {}
    void addCandidate(int id, string name, double sk, double iv) {
        root = insert(root, id, name, sk, iv);
    }
    void updateScores(int id, double sk, double iv) {
        Candidate* c = search(root, id);
        if (!c) { cout << "Candidate #" << id << " not found.\n"; return; }
        c->skillScore = sk; c->interviewScore = iv;
        c->composite = 0.6 * sk + 0.4 * iv;
        cout << "Updated #" << id << " (" << c->name << ") -> Composite: "
             << fixed << setprecision(1) << c->composite << "\n";
    }
    void removeCandidate(int id) {
        root = remove(root, id);
        cout << "Removed Candidate #" << id << ".\n";
    }
    void showTraversals() {
        cout << "Preorder   : "; preorder(root);  cout << "\n";
        cout << "Inorder    : "; inorder(root);   cout << "\n";
        cout << "Postorder  : "; postorder(root); cout << "\n";
        cout << "Level-Order: ";
        if (!root) { cout << "\n"; return; }
        queue<Candidate*> q;
        q.push(root);
        while (!q.empty()) {
            Candidate* cur = q.front(); q.pop();
            cout << cur->id << "(" << cur->name << ") ";
            if (cur->left)  q.push(cur->left);
            if (cur->right) q.push(cur->right);
        }
        cout << "\n";
    }
    void shortlistTopK(int k) {
        vector<Candidate*> heap;
        collectAll(root, heap);
        int n = heap.size();
        for (int i = n / 2 - 1; i >= 0; i--) heapify(heap, n, i);
        cout << "\n=== AI Top-" << k << " Shortlisted Candidates (Binary Max-Heap) ===\n";
        cout << left << setw(6) << "Rank" << setw(8) << "ID" << setw(16) << "Name"
             << setw(10) << "Skill" << setw(12) << "Interview" << "AI Score\n";
        cout << string(62, '-') << "\n";
        for (int rank = 1; rank <= k && n > 0; rank++) {
            Candidate* top = heap[0];
            cout << left << setw(6) << rank << setw(8) << top->id << setw(16) << top->name
                 << setw(10) << fixed << setprecision(1) << top->skillScore
                 << setw(12) << top->interviewScore << top->composite << "\n";
            heap[0] = heap[--n];
            heapify(heap, n, 0);
        }
    }
};
int main() {
    RecruitmentBST hr;
    hr.addCandidate(504, "Tanvi", 88, 90);
    hr.addCandidate(502, "Rohan", 92, 85);
    hr.addCandidate(507, "Ishaan", 79, 82);
    hr.addCandidate(501, "Aditi", 95, 94);
    hr.addCandidate(505, "Varun", 84, 91);
    cout << "=== Candidate BST Reports ===\n";
    hr.showTraversals();
    cout << "\n";
    hr.updateScores(507, 93, 95);
    hr.removeCandidate(505);
    hr.shortlistTopK(3);
    return 0;
}

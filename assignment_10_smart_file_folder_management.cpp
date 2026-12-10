// assignment_10_smart_file_folder_management.cpp
// Assignment 10: Smart File and Folder Management System (Unit IV)
#include <iostream>
#include <string>
#include <queue>
#include <vector>
using namespace std;
struct FileNode {
    string name;
    bool isFolder;
    int sizeKB;
    FileNode *left, *right;
    FileNode(string n, bool f, int sz)
        : name(n), isFolder(f), sizeKB(sz), left(nullptr), right(nullptr) {}
};
class FileBST {
    FileNode* root;
    FileNode* insert(FileNode* node, string name, bool isFolder, int sz) {
        if (!node) return new FileNode(name, isFolder, sz);
        if (name < node->name) node->left = insert(node->left, name, isFolder, sz);
        else if (name > node->name) node->right = insert(node->right, name, isFolder, sz);
        else cout << "Entry '" << name << "' already exists.\n";
        return node;
    }
    FileNode* minNode(FileNode* node) {
        while (node && node->left) node = node->left;
        return node;
    }
    FileNode* remove(FileNode* node, const string& name) {
        if (!node) return nullptr;
        if (name < node->name) node->left = remove(node->left, name);
        else if (name > node->name) node->right = remove(node->right, name);
        else {
            if (!node->left)  { FileNode* r = node->right; delete node; return r; }
            if (!node->right) { FileNode* l = node->left;  delete node; return l; }
            FileNode* succ = minNode(node->right);
            node->name = succ->name;
            node->isFolder = succ->isFolder;
            node->sizeKB = succ->sizeKB;
            node->right = remove(node->right, succ->name);
        }
        return node;
    }
    FileNode* search(FileNode* node, const string& name) {
        if (!node || node->name == name) return node;
        return (name < node->name) ? search(node->left, name) : search(node->right, name);
    }
    void preorder(FileNode* n)  { if (!n) return; cout << n->name << "  "; preorder(n->left); preorder(n->right); }
    void inorder(FileNode* n)   { if (!n) return; inorder(n->left); cout << n->name << "  "; inorder(n->right); }
    void postorder(FileNode* n) { if (!n) return; postorder(n->left); postorder(n->right); cout << n->name << "  "; }
public:
    FileBST() : root(nullptr) {}
    void createEntry(string name, bool isFolder, int sz) { root = insert(root, name, isFolder, sz); }
    void deleteEntry(const string& name) { root = remove(root, name); cout << "Deleted '" << name << "'.\n"; }
    void findEntry(const string& name) {
        FileNode* f = search(root, name);
        if (!f) cout << "Search '" << name << "': NOT FOUND\n";
        else cout << "Found: " << f->name << (f->isFolder ? " [Folder]" : " [File, " + to_string(f->sizeKB) + " KB]") << "\n";
    }
    void showAllTraversals() {
        cout << "Preorder  (Root-L-R): "; preorder(root);  cout << "\n";
        cout << "Inorder   (Sorted)  : "; inorder(root);   cout << "\n";
        cout << "Postorder (L-R-Root): "; postorder(root); cout << "\n";
        cout << "Level-Order (BFS)   : ";
        if (!root) { cout << "\n"; return; }
        queue<FileNode*> q;
        q.push(root);
        while (!q.empty()) {
            FileNode* cur = q.front(); q.pop();
            cout << cur->name << "  ";
            if (cur->left)  q.push(cur->left);
            if (cur->right) q.push(cur->right);
        }
        cout << "\n";
    }
};
// Manual Binary Max-Heap for High-Priority OS Tasks / Frequently Accessed Files
struct PriorityTask {
    string name;
    int frequencyScore;
};
class TaskMaxHeap {
    vector<PriorityTask> heap;
    void siftUp(int i) {
        while (i > 0) {
            int p = (i - 1) / 2;
            if (heap[p].frequencyScore < heap[i].frequencyScore) {
                swap(heap[p], heap[i]);
                i = p;
            } else break;
        }
    }
    void siftDown(int i) {
        int n = heap.size();
        while (true) {
            int largest = i, l = 2 * i + 1, r = 2 * i + 2;
            if (l < n && heap[l].frequencyScore > heap[largest].frequencyScore) largest = l;
            if (r < n && heap[r].frequencyScore > heap[largest].frequencyScore) largest = r;
            if (largest != i) { swap(heap[i], heap[largest]); i = largest; }
            else break;
        }
    }
public:
    void pushTask(string name, int score) {
        heap.push_back({name, score});
        siftUp(heap.size() - 1);
    }
    void executeTopTask() {
        if (heap.empty()) { cout << "Heap empty.\n"; return; }
        PriorityTask top = heap[0];
        heap[0] = heap.back();
        heap.pop_back();
        if (!heap.empty()) siftDown(0);
        cout << "[HEAP DISPATCH] " << top.name << " (Priority/Access Score: " << top.frequencyScore << ")\n";
    }
};
int main() {
    FileBST fs;
    fs.createEntry("Documents", true, 0);
    fs.createEntry("Assignments", true, 0);
    fs.createEntry("Projects", true, 0);
    fs.createEntry("Resume.pdf", false, 240);
    fs.createEntry("Notes.txt", false, 45);
    fs.createEntry("Code.cpp", false, 18);
    cout << "=== Directory BST Traversals ===\n";
    fs.showAllTraversals();
    cout << "\n";
    fs.findEntry("Resume.pdf");
    fs.deleteEntry("Documents");
    cout << "After deleting root 'Documents' (Inorder): \n";
    fs.showAllTraversals();
    cout << "\n=== Frequently Accessed Files / OS Task Scheduler (Max-Heap) ===\n";
    TaskMaxHeap scheduler;
    scheduler.pushTask("Code.cpp", 85);
    scheduler.pushTask("KernelBackup.sys", 99);
    scheduler.pushTask("Notes.txt", 40);
    scheduler.pushTask("Resume.pdf", 92);
    for (int i = 0; i < 4; i++) scheduler.executeTopTask();
    return 0;
}

// assignment_07_smart_hospital_patient_records.cpp
// Assignment 07: Smart Hospital Patient Record Management System (Unit III)
#include <iostream>
#include <string>
using namespace std;
const int TABLE_SIZE = 7; // Prime bucket count to demonstrate collisions clearly
struct PatientNode {
    int id;
    string name;
    int age;
    string ailment;
    string ward;
    PatientNode *prev, *next;
    PatientNode(int i, string n, int a, string ail, string w)
        : id(i), name(n), age(a), ailment(ail), ward(w), prev(nullptr), next(nullptr) {}
};
struct HashEntry {
    int key;
    PatientNode* recordPtr;
    HashEntry* next;
    HashEntry(int k, PatientNode* ptr) : key(k), recordPtr(ptr), next(nullptr) {}
};
class HospitalSystem {
    PatientNode *head, *tail;
    HashEntry* buckets[TABLE_SIZE];
    int hashFunc(int id) { return id % TABLE_SIZE; }
public:
    HospitalSystem() : head(nullptr), tail(nullptr) {
        for (int i = 0; i < TABLE_SIZE; i++) buckets[i] = nullptr;
    }
    PatientNode* findPatient(int id) {
        int idx = hashFunc(id);
        for (HashEntry* cur = buckets[idx]; cur; cur = cur->next) {
            if (cur->key == id) return cur->recordPtr;
        }
        return nullptr;
    }
    void registerPatient(int id, string name, int age, string ailment, string ward) {
        if (findPatient(id)) {
            cout << "Patient ID " << id << " already exists!\n";
            return;
        }
        // 1. Insert into Doubly Linked List tail
        PatientNode* node = new PatientNode(id, name, age, ailment, ward);
        if (!head) head = tail = node;
        else { tail->next = node; node->prev = tail; tail = node; }
        // 2. Insert into Hash Table (Separate Chaining at bucket head)
        int idx = hashFunc(id);
        HashEntry* entry = new HashEntry(id, node);
        entry->next = buckets[idx];
        buckets[idx] = entry;
        cout << "Registered Patient #" << id << " (" << name << ") -> Bucket [" << idx << "]\n";
    }
    void updatePatient(int id, string newAilment, string newWard) {
        PatientNode* p = findPatient(id);
        if (!p) { cout << "Patient #" << id << " not found.\n"; return; }
        p->ailment = newAilment;
        p->ward = newWard;
        cout << "Updated Patient #" << id << " (" << p->name << ") -> " << newWard << "\n";
    }
    void dischargePatient(int id) {
        int idx = hashFunc(id);
        HashEntry *cur = buckets[idx], *prevE = nullptr;
        while (cur && cur->key != id) { prevE = cur; cur = cur->next; }
        if (!cur) { cout << "Patient #" << id << " not found.\n"; return; }
        // 1. Unlink PatientNode from DLL in O(1)
        PatientNode* node = cur->recordPtr;
        if (node->prev) node->prev->next = node->next; else head = node->next;
        if (node->next) node->next->prev = node->prev; else tail = node->prev;
        cout << "Discharged Patient #" << node->id << " (" << node->name << ")\n";
        delete node;
        // 2. Unlink HashEntry from chain
        if (prevE) prevE->next = cur->next; else buckets[idx] = cur->next;
        delete cur;
    }
    void displayAllPatients() {
        cout << "\n--- Active Hospital Patients (Doubly Linked List) ---\n";
        if (!head) { cout << "No admitted patients.\n"; return; }
        for (PatientNode* cur = head; cur; cur = cur->next) {
            cout << "ID: " << cur->id << " | " << cur->name << " (Age " << cur->age
                 << ") | " << cur->ailment << " | Ward: " << cur->ward << "\n";
        }
    }
    void displayHashTable() {
        cout << "\n--- Hash Table Buckets (Separate Chaining) ---\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "Bucket[" << i << "]: ";
            for (HashEntry* cur = buckets[i]; cur; cur = cur->next)
                cout << "[" << cur->key << ":" << cur->recordPtr->name << "] -> ";
            cout << "NULL\n";
        }
    }
};
int main() {
    HospitalSystem hosp;
    hosp.registerPatient(101, "Ramesh Pawar", 54, "Fever", "General-A");
    hosp.registerPatient(108, "Kavita Shinde", 32, "Fracture", "Ortho-2");   // 108 % 7 == 3 (same as 101!)
    hosp.registerPatient(105, "Arjun Verma", 41, "Migraine", "Neuro-1");
    hosp.registerPatient(115, "Pooja Nair", 29, "Observation", "ICU-1");     // 115 % 7 == 3 (collision chain!)
    hosp.displayHashTable();
    hosp.updatePatient(108, "Post-Op Recovery", "Ortho-VIP");
    hosp.dischargePatient(101);
    hosp.displayAllPatients();
    return 0;
}

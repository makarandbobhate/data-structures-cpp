// assignment_09_university_student_registration.cpp
// Assignment 09: University Student Registration and Course Enrollment System (Unit III)
#include <iostream>
#include <string>
using namespace std;
const int BUCKETS = 7;
struct CourseNode {
    string code;
    string title;
    CourseNode* next;
    CourseNode(string c, string t) : code(c), title(t), next(nullptr) {}
};
struct StudentNode {
    int rollNo;
    string name;
    string branch;
    CourseNode* coursesHead;
    StudentNode *prev, *next;
    StudentNode(int r, string n, string b)
        : rollNo(r), name(n), branch(b), coursesHead(nullptr), prev(nullptr), next(nullptr) {}
};
struct HashNode {
    int rollNo;
    StudentNode* studentPtr;
    HashNode* next;
    HashNode(int r, StudentNode* s) : rollNo(r), studentPtr(s), next(nullptr) {}
};
class UniversitySystem {
    StudentNode *head, *tail;
    HashNode* table[BUCKETS];
    int hashRoll(int roll) { return roll % BUCKETS; }
    void freeCourses(CourseNode* c) {
        while (c) {
            CourseNode* nxt = c->next;
            delete c;
            c = nxt;
        }
    }
public:
    UniversitySystem() : head(nullptr), tail(nullptr) {
        for (int i = 0; i < BUCKETS; i++) table[i] = nullptr;
    }
    StudentNode* findStudent(int roll) {
        int idx = hashRoll(roll);
        for (HashNode* cur = table[idx]; cur; cur = cur->next)
            if (cur->rollNo == roll) return cur->studentPtr;
        return nullptr;
    }
    void registerStudent(int roll, string name, string branch) {
        if (findStudent(roll)) { cout << "Roll " << roll << " already registered.\n"; return; }
        StudentNode* s = new StudentNode(roll, name, branch);
        if (!head) head = tail = s;
        else { tail->next = s; s->prev = tail; tail = s; }
        int idx = hashRoll(roll);
        HashNode* h = new HashNode(roll, s);
        h->next = table[idx];
        table[idx] = h;
        cout << "Registered Roll " << roll << " (" << name << ") -> Hash Bucket [" << idx << "]\n";
    }
    void updateStudent(int roll, string newName, string newBranch) {
        StudentNode* s = findStudent(roll);
        if (!s) { cout << "Roll " << roll << " not found.\n"; return; }
        s->name = newName; s->branch = newBranch;
        cout << "Updated Roll " << roll << " -> " << newName << " (" << newBranch << ")\n";
    }
    void enrollCourse(int roll, string code, string title) {
        StudentNode* s = findStudent(roll);
        if (!s) { cout << "Roll " << roll << " not found.\n"; return; }
        for (CourseNode* c = s->coursesHead; c; c = c->next) {
            if (c->code == code) { cout << "Already enrolled in " << code << ".\n"; return; }
        }
        CourseNode* nc = new CourseNode(code, title);
        nc->next = s->coursesHead;
        s->coursesHead = nc;
        cout << "Enrolled " << s->name << " in [" << code << "] " << title << "\n";
    }
    void withdrawCourse(int roll, string code) {
        StudentNode* s = findStudent(roll);
        if (!s) { cout << "Roll " << roll << " not found.\n"; return; }
        CourseNode *cur = s->coursesHead, *prev = nullptr;
        while (cur && cur->code != code) { prev = cur; cur = cur->next; }
        if (!cur) { cout << s->name << " is not enrolled in " << code << ".\n"; return; }
        if (prev) prev->next = cur->next; else s->coursesHead = cur->next;
        cout << "Withdrew " << s->name << " from [" << code << "] " << cur->title << "\n";
        delete cur;
    }
    void removeStudent(int roll) {
        int idx = hashRoll(roll);
        HashNode *cur = table[idx], *prevH = nullptr;
        while (cur && cur->rollNo != roll) { prevH = cur; cur = cur->next; }
        if (!cur) { cout << "Roll " << roll << " not found.\n"; return; }
        StudentNode* s = cur->studentPtr;
        freeCourses(s->coursesHead);
        if (s->prev) s->prev->next = s->next; else head = s->next;
        if (s->next) s->next->prev = s->prev; else tail = s->prev;
        cout << "Removed Student Roll " << roll << " (" << s->name << ") and freed enrolled courses.\n";
        delete s;
        if (prevH) prevH->next = cur->next; else table[idx] = cur->next;
        delete cur;
    }
    void displayAll() {
        cout << "\n=== University Student Registrations & Courses ===\n";
        for (StudentNode* s = head; s; s = s->next) {
            cout << "Roll " << s->rollNo << " | " << s->name << " (" << s->branch << ") -> Courses: ";
            if (!s->coursesHead) cout << "None";
            for (CourseNode* c = s->coursesHead; c; c = c->next)
                cout << "[" << c->code << ":" << c->title << "] ";
            cout << "\n";
        }
    }
};
int main() {
    UniversitySystem uni;
    uni.registerStudent(2608, "Aarav Mehta", "AI&DS"); // 2608 % 7 == 2601 % 7 (Collision!)
    uni.registerStudent(2603, "Diya Shah", "CSE");
    uni.enrollCourse(2601, "26AIML01", "Data Structures");
    uni.enrollCourse(2601, "26AIML02", "Discrete Math");
    uni.enrollCourse(2608, "26AIML01", "Data Structures");
    uni.enrollCourse(2603, "26CS01", "OOP in C++");
    uni.withdrawCourse(2601, "26AIML02");
    uni.updateStudent(2608, "Aarav Mehta", "AI&ML");
    uni.removeStudent(2603);
    uni.displayAll();
    return 0;
}

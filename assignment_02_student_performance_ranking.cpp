// assignment_02_student_performance_ranking.cpp
// Assignment 02: Student Performance and Ranking Management System (Unit I)
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;
const int MAX_STUDENTS = 100;
struct Student {
    int rollNo;
    string name;
    string program;
    float marks[3];
    float total;
    void computeTotal() {
        total = marks[0] + marks[1] + marks[2];
    }
};
class StudentSystem {
    Student arr[MAX_STUDENTS];
    int n;
    void mergeByMarks(int l, int m, int r) {
        int n1 = m - l + 1, n2 = r - m;
        Student L[MAX_STUDENTS], R[MAX_STUDENTS];
        for (int i = 0; i < n1; i++) L[i] = arr[l + i];
        for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];
        int i = 0, j = 0, k = l;
        while (i < n1 && j < n2) {
            if (L[i].total >= R[j].total) arr[k++] = L[i++];
            else arr[k++] = R[j++];
        }
        while (i < n1) arr[k++] = L[i++];
        while (j < n2) arr[k++] = R[j++];
    }
    void mergeSortMarks(int l, int r) {
        if (l < r) {
            int m = l + (r - l) / 2;
            mergeSortMarks(l, m);
            mergeSortMarks(m + 1, r);
            mergeByMarks(l, m, r);
        }
    }
public:
    StudentSystem() : n(0) {}
    void addStudent(int roll, string name, string prog, float m1, float m2, float m3) {
        if (n >= MAX_STUDENTS) { cout << "Storage full!\n"; return; }
        Student s = {roll, name, prog, {m1, m2, m3}, 0};
        s.computeTotal();
        arr[n++] = s;
    }
    void sortByRollBubble() {
        for (int i = 0; i < n - 1; i++) {
            bool swapped = false;
            for (int j = 0; j < n - i - 1; j++) {
                if (arr[j].rollNo > arr[j + 1].rollNo) {
                    swap(arr[j], arr[j + 1]);
                    swapped = true;
                }
            }
            if (!swapped) break;
        }
    }
    void sortByNameSelection() {
        for (int i = 0; i < n - 1; i++) {
            int minIdx = i;
            for (int j = i + 1; j < n; j++) {
                if (arr[j].name < arr[minIdx].name) minIdx = j;
            }
            if (minIdx != i) swap(arr[i], arr[minIdx]);
        }
    }
    int searchByRoll(int roll) {
        sortByRollBubble();
        int low = 0, high = n - 1;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (arr[mid].rollNo == roll) return mid;
            else if (arr[mid].rollNo < roll) low = mid + 1;
            else high = mid - 1;
        }
        return -1;
    }
    void updateMarks(int roll, float m1, float m2, float m3) {
        int idx = searchByRoll(roll);
        if (idx == -1) { cout << "Roll " << roll << " not found.\n"; return; }
        arr[idx].marks[0] = m1; arr[idx].marks[1] = m2; arr[idx].marks[2] = m3;
        arr[idx].computeTotal();
        cout << "Updated marks for " << arr[idx].name << " (New Total: " << arr[idx].total << ")\n";
    }
    void deleteStudent(int roll) {
        int idx = searchByRoll(roll);
        if (idx == -1) { cout << "Roll " << roll << " not found.\n"; return; }
        for (int i = idx; i < n - 1; i++) arr[i] = arr[i + 1];
        n--;
        cout << "Deleted student with Roll No " << roll << ".\n";
    }
    void generateMeritList() {
        if (n > 1) mergeSortMarks(0, n - 1);
        cout << "\n=== COLLEGE MERIT LIST (Sorted by Total Marks - Merge Sort) ===\n";
        cout << left << setw(6) << "Rank" << setw(8) << "Roll" << setw(18) << "Name"
             << setw(10) << "Program" << setw(10) << "Total/300" << "Percent\n";
        cout << string(62, '-') << "\n";
        for (int i = 0; i < n; i++) {
            cout << left << setw(6) << (i + 1) << setw(8) << arr[i].rollNo
                 << setw(18) << arr[i].name << setw(10) << arr[i].program
                 << setw(10) << fixed << setprecision(1) << arr[i].total
                 << setprecision(2) << (arr[i].total / 3.0f) << "%\n";
        }
    }
    void displayAll() {
        cout << left << setw(8) << "Roll" << setw(18) << "Name"
             << setw(10) << "Program" << "Total\n";
        cout << string(44, '-') << "\n";
        for (int i = 0; i < n; i++) {
            cout << left << setw(8) << arr[i].rollNo << setw(18) << arr[i].name
                 << setw(10) << arr[i].program << arr[i].total << "\n";
        }
    }
};
int main() {
    StudentSystem sys;
    sys.addStudent(204, "Rohan Joshi", "AI&DS", 88, 91, 85);
    sys.addStudent(201, "Ananya Patel", "AI&DS", 94, 92, 96);
    sys.addStudent(202, "Sneha Kulkarni", "CSE", 78, 82, 80);
    cout << "[Records Sorted Alphabetically by Name - Selection Sort]\n";
    sys.sortByNameSelection();
    sys.displayAll();
    sys.updateMarks(204, 92, 93, 91);
    sys.deleteStudent(202);
    sys.generateMeritList();
    return 0;
}

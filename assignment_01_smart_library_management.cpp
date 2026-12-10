// assignment_01_smart_library_management.cpp
// Assignment 01: Smart Library Book Management System (Unit I)
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;
const int MAX_BOOKS = 100;
struct Book {
    int id;
    string title;
    string author;
    string department;
    bool available;
};
class SmartLibrary {
    Book books[MAX_BOOKS];
    int count;
    int partitionById(int low, int high) {
        int pivot = books[high].id;
        int i = low - 1;
        for (int j = low; j < high; j++) {
            if (books[j].id <= pivot) {
                i++;
                swap(books[i], books[j]);
            }
        }
        swap(books[i + 1], books[high]);
        return i + 1;
    }
    void quickSortById(int low, int high) {
        if (low < high) {
            int pi = partitionById(low, high);
            quickSortById(low, pi - 1);
            quickSortById(pi + 1, high);
        }
    }
public:
    SmartLibrary() : count(0) {}
    void addBook(int id, string title, string author, string dept, bool avail = true) {
        if (count >= MAX_BOOKS) {
            cout << "Library capacity full!\n";
            return;
        }
        for (int i = 0; i < count; i++) {
            if (books[i].id == id) {
                cout << "Duplicate Book ID " << id << " rejected.\n";
                return;
            }
        }
        books[count++] = {id, title, author, dept, avail};
        cout << "Book added: [" << id << "] " << title << "\n";
    }
    void sortById() {
        if (count > 1) quickSortById(0, count - 1);
        cout << "Books sorted by Book ID (Quick Sort).\n";
    }
    void sortByTitle() {
        for (int i = 1; i < count; i++) {
            Book key = books[i];
            int j = i - 1;
            while (j >= 0 && books[j].title > key.title) {
                books[j + 1] = books[j];
                j--;
            }
            books[j + 1] = key;
        }
        cout << "Books sorted by Title (Insertion Sort).\n";
    }
    int binarySearchById(int targetId) {
        if (count > 1) quickSortById(0, count - 1);
        int low = 0, high = count - 1;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (books[mid].id == targetId) return mid;
            if (books[mid].id < targetId) low = mid + 1;
            else high = mid - 1;
        }
        return -1;
    }
    int linearSearchByTitle(const string& title) {
        for (int i = 0; i < count; i++) {
            if (books[i].title == title) return i;
        }
        return -1;
    }
    void deleteBook(int id) {
        int idx = binarySearchById(id);
        if (idx == -1) {
            cout << "Book ID " << id << " not found.\n";
            return;
        }
        for (int i = idx; i < count - 1; i++) books[i] = books[i + 1];
        count--;
        cout << "Book ID " << id << " deleted successfully.\n";
    }
    void displayBooks(bool reverseOrder = false) {
        if (count == 0) { cout << "No books in library.\n"; return; }
        cout << left << setw(8) << "ID" << setw(28) << "Title"
             << setw(18) << "Author" << setw(10) << "Dept" << "Status\n";
        cout << string(74, '-') << "\n";
        if (!reverseOrder) {
            for (int i = 0; i < count; i++) printRow(books[i]);
        } else {
            for (int i = count - 1; i >= 0; i--) printRow(books[i]);
        }
    }
    void departmentReport(const string& dept) {
        cout << "\n--- Available Books in Department: " << dept << " ---\n";
        bool found = false;
        for (int i = 0; i < count; i++) {
            if (books[i].department == dept && books[i].available) {
                printRow(books[i]);
                found = true;
            }
        }
        if (!found) cout << "No available books found in " << dept << ".\n";
    }
    void printRow(const Book& b) {
        cout << left << setw(8) << b.id << setw(28) << b.title
             << setw(18) << b.author << setw(10) << b.department
             << (b.available ? "Available" : "Issued") << "\n";
    }
};
int main() {
    SmartLibrary lib;
    lib.addBook(105, "Data Structures in C++", "Horowitz", "AI&DS", true);
    lib.addBook(102, "Algorithm Design", "Kleinberg", "CSE", true);
    lib.addBook(109, "Discrete Mathematics", "Rosen", "AI&DS", false);
    lib.addBook(101, "Artificial Intelligence", "Russell", "AI&DS", true);
    cout << "\n[Sorted by Book ID - Forward Traversal]\n";
    lib.sortById();
    lib.displayBooks(false);
    int pos = lib.binarySearchById(105);
    cout << "\nBinary Search for ID 105: "
         << (pos != -1 ? "Found at index " + to_string(pos) : "Not Found") << "\n";
    lib.departmentReport("AI&DS");
    lib.deleteBook(102);
    cout << "\n[Sorted by Title - Reverse Traversal]\n";
    lib.sortByTitle();
    lib.displayBooks(true);
    return 0;
}

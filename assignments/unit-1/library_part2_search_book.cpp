// assignments/unit-1/library_part2_search_book.cpp
// Smart Library Book Management System - Part 2: Search for a Book
#include <iostream>
using namespace std;

int main()
{
    int book[5];
    int searchID;

    cout << "Enter 5 Book IDs:\n";
    for (int i = 0; i < 5; i++)
    {
        cin >> book[i];
    }

    cout << "\nEnter Book ID to search: ";
    cin >> searchID;

    for (int i = 0; i < 5; i++)
    {
        if (book[i] == searchID)
        {
            cout << "Book Found!";
            return 0;
        }
    }

    cout << "Book Not Found!";
    return 0;
}

// assignments/unit-2/restaurant_part1_order_queue.cpp
// Smart Restaurant Order Management System - Part 1: Process Customer Orders via Queue
#include <iostream>
using namespace std;

int main()
{
    int queue[5];
    int front = 0;
    int rear = 0;

    // Add orders
    cout << "Enter 5 customer order numbers:\n";
    for (int i = 0; i < 5; i++)
    {
        cin >> queue[rear];
        rear++;
    }

    // Process orders
    cout << "\nProcessing Orders:\n";
    while (front < rear)
    {
        cout << "Processing Order: " << queue[front] << endl;
        front++;
    }

    return 0;
}

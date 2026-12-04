// assignments/unit-2/bank_part1_token_queue.cpp
// Bank Token Management System - Part 1: Serve Customer Tokens via Queue
#include <iostream>
using namespace std;

int main()
{
    int queue[5];
    int front = 0;
    int rear = 0;

    cout << "Enter 5 customer token numbers:\n";
    for (int i = 0; i < 5; i++)
    {
        cin >> queue[rear];
        rear++;
    }

    cout << "\n===== CUSTOMER SERVICE =====\n";
    while (front < rear)
    {
        cout << "Serving Token: " << queue[front] << endl;
        front++;
    }

    return 0;
}

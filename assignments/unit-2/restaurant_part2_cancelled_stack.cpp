// assignments/unit-2/restaurant_part2_cancelled_stack.cpp
// Smart Restaurant Order Management System - Part 2: Cancelled Orders via Stack
#include <iostream>
using namespace std;

int main()
{
    int stack[5];
    int top = -1;

    cout << "Enter 5 cancelled order numbers:\n";
    for (int i = 0; i < 5; i++)
    {
        cin >> stack[++top];
    }

    cout << "\nRecently Cancelled Orders:\n";
    while (top >= 0)
    {
        cout << stack[top] << endl;
        top--;
    }

    return 0;
}

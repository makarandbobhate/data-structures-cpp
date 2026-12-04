// assignments/unit-2/bank_part2_service_history_stack.cpp
// Bank Token Management System - Part 2: Service History via Stack
#include <iostream>
using namespace std;

int main()
{
    int stack[5];
    int top = -1;

    cout << "Enter 5 served customer token numbers:\n";
    for (int i = 0; i < 5; i++)
    {
        top++;
        cin >> stack[top];
    }

    cout << "\n===== SERVICE HISTORY =====\n";
    while (top >= 0)
    {
        cout << "Token: " << stack[top] << endl;
        top--;
    }

    return 0;
}

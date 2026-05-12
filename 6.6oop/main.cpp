#include "Stack.hpp"
#include <iostream>
#include <string>

using namespace std;

int main() {
    try {
        cout << "=== Testing Stack<int> ===" << endl;

        int n;
        cout << "How many integers? : ";
        cin >> n;

        Stack<int> intStack(n);

        for (int i = 0; i < n; i++) {
            cout << "Enter value #" << i + 1 << ": ";
            cin >> intStack;
        }

        cout << "\nStack content: " << intStack << endl;
        cout << "Current size: " << intStack.size() << endl;
        cout << "Capacity: " << intStack.capacity() << endl;

        if (!intStack.empty()) {
            cout << "Top element: " << intStack.top() << endl;
            intStack.pop();
            cout << "After pop(): " << intStack << endl;
        }

        cout << "\n------------------------------------------\n";
        cout << "=== Testing Stack<double> ===" << endl;

        Stack<double> doubleStack(2); 

        int m;
        cout << "How many double? : ";
        cin >> m;

        for (int i = 0; i < m; i++) {
            cout << "Value: ";
            cin >> doubleStack;
        }

        cout << "\nDouble Stack: " << doubleStack << endl;
        cout << "Iterating through stack: ";
        for (auto it = doubleStack.begin(); it != doubleStack.end(); ++it) {
            cout << *it << " | ";
        }
        cout << endl;

        cout << "Clearing stack..." << endl;
        doubleStack.clear();
        cout << "Is stack empty? " << (doubleStack.empty() ? "Yes" : "No") << endl;

    }
    catch (const exception& e) {
        cerr << "\nEXCEPTION: " << e.what() << endl;
    }

    cout << "\nPress Enter to exit...";
    cin.get();
    cin.get();

    return 0;
}
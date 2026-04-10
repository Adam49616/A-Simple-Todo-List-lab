#include <iostream>
#include "TodoList.h"
using namespace std;

int main() {
    TodoList list;

    list.add("Buy milk");
    list.add("Buy eggs");
    list.add("Study for exam");
    list.add("Workout");

    list.complete("Buy eggs");

    cout << "All tasks:\n";
    for (auto& t : list.all()) {
        cout << t << endl;
    }

    cout << "\nCompleted tasks:\n";
    for (auto& t : list.complete()) {
        cout << t << endl;
    }

    cout << "\nIncomplete tasks:\n";
    for (auto& t : list.incomplete()) {
        cout << t << endl;
    }

    list.clear();

    cout << "\nAfter clearing:\n";
    if (list.all().empty()) {
        cout << "List is empty.\n";
    }

    return 0;
}
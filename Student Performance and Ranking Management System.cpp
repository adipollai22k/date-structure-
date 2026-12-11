#include <iostream>
#include <algorithm>
#include <string>

using namespace std;

struct Student {
    int roll;
    string name, program;
    float marks;
};

int findByRoll(Student students[], int n, int roll) {
    for (int i = 0; i < n; i++)
        if (students[i].roll == roll) return i;
    return -1;
}

void display(Student students[], int n) {
    cout << "\nRoll\tName\tProgram\tMarks\n";
    for (int i = 0; i < n; i++)
        cout << students[i].roll << '\t' << students[i].name << '\t'
             << students[i].program << '\t' << students[i].marks << '\n';
}

int main() {
    const int MAX = 100;
    Student students[MAX];
    int n = 0, choice, roll;

    do {
        cout << "\n1. Add  2. Update  3. Delete  4. Search by roll";
        cout << "\n5. Search by name  6. Sort by roll  7. Merit list";
        cout << "\n8. Display all  0. Exit\nChoice: ";
        cin >> choice;

        if (choice == 1) {
            if (n == MAX) {
                cout << "Storage full.\n";
                continue;
            }
            cout << "Roll number: ";
            cin >> roll;
            if (findByRoll(students, n, roll) != -1) {
                cout << "Roll number already exists.\n";
                continue;
            }
            students[n].roll = roll;
            cout << "Name (one word): ";
            cin >> students[n].name;

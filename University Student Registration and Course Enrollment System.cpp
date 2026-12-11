
#include <iostream>
#include <string>
using namespace std;

const int TABLE_SIZE = 11;

struct Student {
    int roll;
    string name, course;
    Student* next;
};

struct HashNode {
    int roll;
    Student* student;
    HashNode* next;
};

Student* head = nullptr;
HashNode* table[TABLE_SIZE] = {};

int hashFunction(int roll) {
    return roll % TABLE_SIZE;
}

Student* searchStudent(int roll) {
    for (HashNode* p = table[hashFunction(roll)]; p; p = p->next)
        if (p->roll == roll)
            return p->student;

    return nullptr;
}

void insertHash(Student* s) {
    int i = hashFunction(s->roll);
    table[i] = new HashNode{s->roll, s, table[i]};
}

void deleteHash(int roll) {
    int i = hashFunction(roll);
    HashNode *p = table[i], *prev = nullptr;

    while (p) {
        if (p->roll == roll) {
            if (prev)
                prev->next = p->next;
            else
                table[i] = p->next;

            delete p;
            return;
        }

        prev = p;
        p = p->next;
    }
}

void registerStudent() {
    int roll;
    string name, course;

    cout << "Roll number: ";
    cin >> roll;

    if (searchStudent(roll)) {
        cout << "Roll number already exists.\n";
        return;
    }

    cout << "Name: ";
    cin >> name;

    cout << "Course to enroll: ";
    cin >> course;

    Student* s = new Student{roll, name, course, nullptr};

    if (!head)
        head = s;
    else {
        Student* t = head;
        while (t->next)
            t = t->next;

        t->next = s;
    }

    insertHash(s);

    cout << "Student registered and enrolled.\n";
}

void removeStudent(int roll) {
    Student *p = head, *prev = nullptr;

    while (p && p->roll != roll) {
        prev = p;
        p = p->next;
    }

    if (!p) {
        cout << "Student not found.\n";
        return;
    }

    if (prev)
        prev->next = p->next;
    else
        head = p->next;

    deleteHash(roll);
    delete p;

    cout << "Student record and enrollment removed.\n";
}

int main() {
    int choice, roll;

    do {
        cout << "\n1. Register/enroll  2. Update information";
        cout << "\n3. Withdraw/remove  4. Search by roll  5. Display all";
        cout << "\n0. Exit\nChoice: ";

        cin >> choice;

        if (choice == 1) {
            registerStudent();
        }

        else if (choice == 2) {
            cout << "Roll number: ";
            cin >> roll;

            Student* s = searchStudent(roll);

            if (!s)
                cout << "Student not found.\n";
            else {
                cout << "New name and course: ";
                cin >> s->name >> s->course;

                cout << "Information updated.\n";
            }
        }

        else if (choice == 3) {
            cout << "Roll number: ";
            cin >> roll;

            removeStudent(roll);
        }

        else if (choice == 4) {
            cout << "Roll number: ";
            cin >> roll;

            Student* s = searchStudent(roll);

            if (s)
                cout << s->roll << " " << s->name
                     << " " << s->course << '\n';
            else
                cout << "Student not found.\n";
        }

        else if (choice == 5) {
            if (!head)
                cout << "No student records.\n";

            for (Student* s = head; s; s = s->next)
                cout << s->roll << " " << s->name
                     << " " << s->course << '\n';
        }

    } while (choice != 0);

    return 0;
}


#include <iostream>
#include <string>
using namespace std;

const int TABLE_SIZE = 10;

struct Patient {
    int id, age;
    string name, disease;
    Patient* next;
};

struct HashNode {
    int id;
    Patient* record;
    HashNode* next;
};

Patient* head = nullptr;
HashNode* table[TABLE_SIZE] = {};

int hashFunction(int id) {
    return id % TABLE_SIZE;
}

void addToHash(Patient* p) {
    int index = hashFunction(p->id);
    HashNode* node = new HashNode{p->id, p, table[index]};
    table[index] = node;
}

void removeFromHash(int id) {
    int index = hashFunction(id);
    HashNode *cur = table[index], *prev = nullptr;

    while (cur) {
        if (cur->id == id) {
            if (prev)
                prev->next = cur->next;
            else
                table[index] = cur->next;

            delete cur;
            return;
        }

        prev = cur;
        cur = cur->next;
    }
}

Patient* searchPatient(int id) {
    int index = hashFunction(id);

    for (HashNode* p = table[index]; p; p = p->next)
        if (p->id == id)
            return p->record;

    return nullptr;
}

void registerPatient() {
    int id, age;
    string name, disease;

    cout << "Patient ID: ";
    cin >> id;

    if (searchPatient(id)) {
        cout << "Patient ID already exists.\n";
        return;
    }

    cout << "Name: ";
    cin >> name;

    cout << "Age: ";
    cin >> age;

    cout << "Disease: ";
    cin >> disease;

    Patient* p = new Patient{id, age, name, disease, nullptr};

    if (!head)
        head = p;
    else {
        Patient* t = head;
        while (t->next)
            t = t->next;
        t->next = p;
    }

    addToHash(p);

    cout << "Patient registered.\n";
}

void deletePatient(int id) {
    Patient *cur = head, *prev = nullptr;

    while (cur && cur->id != id) {
        prev = cur;
        cur = cur->next;
    }

    if (!cur) {
        cout << "Patient not found.\n";
        return;
    }

    if (prev)
        prev->next = cur->next;
    else
        head = cur->next;

    removeFromHash(id);
    delete cur;

    cout << "Patient discharged and record deleted.\n";
}

void displayPatients() {
    if (!head) {
        cout << "No patient records.\n";
        return;
    }

    for (Patient* p = head; p; p = p->next)
        cout << p->id << " | " << p->name << " | "
             << p->age << " | " << p->disease << '\n';
}

int main() {
    int choice, id;

    do {
        cout << "\n1. Register patient  2. Update patient  3. Discharge patient";
        cout << "\n4. Search by ID  5. Display all  0. Exit\nChoice: ";

        cin >> choice;

        if (choice == 1) {
            registerPatient();
        }

        else if (choice == 2) {
            cout << "Patient ID: ";
            cin >> id;

            Patient* p = searchPatient(id);

            if (!p)
                cout << "Patient not found.\n";
            else {
                cout << "New age and disease: ";
                cin >> p->age >> p->disease;
                cout << "Record updated.\n";
            }
        }

        else if (choice == 3) {
            cout << "Patient ID: ";
            cin >> id;
            deletePatient(id);
        }

        else if (choice == 4) {
            cout << "Patient ID: ";
            cin >> id;

            Patient* p = searchPatient(id);

            if (p)
                cout << p->id << " " << p->name << " "
                     << p->age << " " << p->disease << '\n';
            else
                cout << "Patient not found.\n";
        }

        else if (choice == 5) {
            displayPatients();
        }

    } while (choice != 0);

    return 0;
}

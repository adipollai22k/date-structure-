#include <iostream>
#include <algorithm>
#include <string>

using namespace std;

struct Product {
    int id, quantity;
    string name, category, expiryDate; // Use YYYY-MM-DD for date sorting.
    float price;
};

int findProduct(Product p[], int n, int id) {
    for (int i = 0; i < n; i++)
        if (p[i].id == id) return i;
    return -1;
}

void display(Product p[], int n) {
    cout << "\nID\tName\tCategory\tPrice\tQty\tExpiry\n";
    for (int i = 0; i < n; i++)
        cout << p[i].id << '\t' << p[i].name << '\t' << p[i].category
             << '\t' << p[i].price << '\t' << p[i].quantity
             << '\t' << p[i].expiryDate << '\n';
}

int main() {
    Product p[100];
    int n = 0, choice, id;

    do {
        cout << "\n1. Add product  2. Update  3. Delete  4. Search by ID";
        cout << "\n5. Search by name  6. Sort by price  7. Sort by quantity";
        cout << "\n8. Sort by expiry  9. Display all  0. Exit\nChoice: ";
        cin >> choice;

        if (choice == 1) {
            if (n == 100) {
                cout << "Inventory full.\n";
                continue;
            }
            cout << "Product ID: ";
            cin >> id;
            if (findProduct(p, n, id) != -1) {
                cout << "Product ID already exists.\n";
                continue;
            }
            p[n].id = id;
            cout << "Name: ";
            cin >> p[n].name;
            cout << "Category: ";
            cin >> p[n].category;
            cout << "Price: ";
            cin >> p[n].price;
            cout << "Quantity: ";
            cin >> p[n].quantity;
            cout << "Expiry date (YYYY-MM-DD): ";
            cin >> p[n].expiryDate;
            n++;
        } else if (choice == 2) {
            cout << "Product ID: ";
            cin >> id;
            int i = findProduct(p, n, id);
            if (i == -1) {
                cout << "Product not found.\n";
            } else {
                cout << "New price and quantity: ";
                cin >> p[i].price >> p[i].quantity;
                cout << "New expiry date: ";
                cin >> p[i].expiryDate;
            }
        } else if (choice == 3) {
            cout << "Product ID: ";
            cin >> id;
            int i = findProduct(p, n, id);
            if (i == -1) {
                cout << "Product not found.\n";
            } else {
                for (int j = i; j < n - 1; j++) p[j] = p[j + 1];
                n--;
                cout << "Product deleted.\n";
            }
        } else if (choice == 4) {
            cout << "Product ID: ";
            cin >> id;
            int i = findProduct(p, n, id);
            if (i == -1) {
                cout << "Product not found.\n";
            } else {
                Product one[1] = {p[i]};
                display(one, 1);
            }
        } else if (choice == 5) {
            string name;
            cout << "Product name: ";
            cin >> name;
            bool found = false;
            for (int i = 0; i < n; i++) {
                if (p[i].name == name) {
                    Product one[1] = {p[i]};
                    display(one, 1);
                    found = true;
                }
            }
            if (!found) cout << "Product not found.\n";
        } else if (choice >= 6 && choice <= 8) {
            if (choice == 6)
                sort(

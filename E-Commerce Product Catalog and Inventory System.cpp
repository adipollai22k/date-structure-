
#include <iostream>
#include <string>
using namespace std;

const int TABLE_SIZE = 10;

struct Product {
    int id, quantity;
    string name;
    float price;
    Product* next;
};

struct HashNode {
    int id;
    Product* product;
    HashNode* next;
};

Product* head = nullptr;
HashNode* table[TABLE_SIZE] = {};

int hashFunction(int id) {
    return id % TABLE_SIZE;
}

Product* findProduct(int id) {
    for (HashNode* p = table[hashFunction(id)]; p; p = p->next)
        if (p->id == id)
            return p->product;

    return nullptr;
}

void addHash(Product* p) {
    int i = hashFunction(p->id);
    table[i] = new HashNode{p->id, p, table[i]};
}

void removeHash(int id) {
    int i = hashFunction(id);
    HashNode *p = table[i], *prev = nullptr;

    while (p) {
        if (p->id == id) {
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

void addProduct() {
    int id, quantity;
    string name;
    float price;

    cout << "Product ID: ";
    cin >> id;

    if (findProduct(id)) {
        cout << "ID already exists.\n";
        return;
    }

    cout << "Name: ";
    cin >> name;

    cout << "Price and quantity: ";
    cin >> price >> quantity;

    Product* p = new Product{id, quantity, name, price, nullptr};

    if (!head)
        head = p;
    else {
        Product* t = head;
        while (t->next)
            t = t->next;

        t->next = p;
    }

    addHash(p);

    cout << "Product added.\n";
}

void removeProduct(int id) {
    Product *p = head, *prev = nullptr;

    while (p && p->id != id) {
        prev = p;
        p = p->next;
    }

    if (!p) {
        cout << "Product not found.\n";
        return;
    }

    if (prev)
        prev->next = p->next;
    else
        head = p->next;

    removeHash(id);
    delete p;

    cout << "Product removed.\n";
}

void displayProducts() {
    if (!head)
        cout << "Catalog is empty.\n";

    for (Product* p = head; p; p = p->next)
        cout << p->id << " | " << p->name << " | Rs. "
             << p->price << " | Qty: " << p->quantity << '\n';
}

int main() {
    int choice, id;

    do {
        cout << "\n1. Add product  2. Update product  3. Remove product";
        cout << "\n4. Search product  5. Display all  0. Exit\nChoice: ";

        cin >> choice;

        if (choice == 1) {
            addProduct();
        }

        else if (choice == 2) {
            cout << "Product ID: ";
            cin >> id;

            Product* p = findProduct(id);

            if (!p)
                cout << "Product not found.\n";
            else {
                cout << "New price and quantity: ";
                cin >> p->price >> p->quantity;

                cout << "Product updated.\n";
            }
        }

        else if (choice == 3) {
            cout << "Product ID: ";
            cin >> id;

            removeProduct(id);
        }

        else if (choice == 4) {
            cout << "Product ID: ";
            cin >> id;

            Product* p = findProduct(id);

            if (p)
                cout << p->id << " " << p->name << " "
                     << p->price << " " << p->quantity << '\n';
            else
                cout << "Product not found.\n";
        }

        else if (choice == 5) {
            displayProducts();
        }

    } while (choice != 0);

    return 0;
}

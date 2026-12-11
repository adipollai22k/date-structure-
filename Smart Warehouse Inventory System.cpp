
#include <iostream>
#include <string>
#include <queue>
using namespace std;

struct Product {
    int id, quantity;
    string name;
    Product *left, *right;
};

Product* insertProduct(Product* root, int id, string name, int quantity) {
    if (!root)
        return new Product{id, quantity, name, nullptr, nullptr};

    if (id < root->id)
        root->left = insertProduct(root->left, id, name, quantity);
    else if (id > root->id)
        root->right = insertProduct(root->right, id, name, quantity);
    else
        root->quantity = quantity;

    return root;
}

Product* searchProduct(Product* root, int id) {
    if (!root || root->id == id)
        return root;

    if (id < root->id)
        return searchProduct(root->left, id);

    return searchProduct(root->right, id);
}

void preorder(Product* r) {
    if (!r)
        return;

    cout << r->id << " " << r->name
         << " Qty: " << r->quantity << '\n';

    preorder(r->left);
    preorder(r->right);
}

void inorder(Product* r) {
    if (!r)
        return;

    inorder(r->left);

    cout << r->id << " " << r->name
         << " Qty: " << r->quantity << '\n';

    inorder(r->right);
}

void postorder(Product* r) {
    if (!r)
        return;

    postorder(r->left);
    postorder(r->right);

    cout << r->id << " " << r->name << '\n';
}

void levelOrder(Product* root) {
    if (!root)
        return;

    queue<Product*> q;
    q.push(root);

    while (!q.empty()) {
        Product* p = q.front();
        q.pop();

        cout << p->id << " " << p->name
             << " Qty: " << p->quantity << '\n';

        if (p->left)
            q.push(p->left);

        if (p->right)
            q.push(p->right);
    }
}

int main() {
    Product* root = nullptr;

    priority_queue<pair<int, string>> restock;

    int choice, id, quantity;
    string name;

    do {
        cout << "\n1. Add/update product  2. Search product";
        cout << "\n3. Preorder  4. Inorder  5. Postorder  6. Level-order";
        cout << "\n7. Add restocking request  8. Process urgent request";
        cout << "\n0. Exit\nChoice: ";

        cin >> choice;

        if (choice == 1) {
            cout << "Product ID, name and quantity: ";
            cin >> id >> name >> quantity;

            root = insertProduct(root, id, name, quantity);
        }

        else if (choice == 2) {
            cout << "Product ID: ";
            cin >> id;

            Product* p = searchProduct(root, id);

            if (p)
                cout << p->id << " " << p->name
                     << " Qty: " << p->quantity << '\n';
            else
                cout << "Product not found.\n";
        }

        else if (choice == 3) {
            preorder(root);
        }

        else if (choice == 4) {
            inorder(root);
        }

        else if (choice == 5) {
            postorder(root);
        }

        else if (choice == 6) {
            levelOrder(root);
        }

        else if (choice == 7) {
            cout << "Item name and urgency (higher = more urgent): ";
            cin >> name >> quantity;

            restock.push({quantity, name});
        }

        else if (choice == 8) {
            if (restock.empty()) {
                cout << "No restocking requests.\n";
            }
            else {
                cout << "Restock: "
                     << restock.top().second << '\n';

                restock.pop();
            }
        }

    } while (choice != 0);

    return 0;
}

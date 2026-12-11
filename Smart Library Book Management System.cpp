#include <iostream>
#include <string>

using namespace std;

struct Book {
    int id;
    string title, author, department;
    Book *left, *right;
};

Book* createBook(int id, string title, string author, string department) {
    Book* node = new Book{id, title, author, department, nullptr, nullptr};
    return node;
}

Book* insertBook(Book* root, int id, string title,
                 string author, string department) {
    if (root == nullptr)
        return createBook(id, title, author, department);
    if (id < root->id)
        root->left = insertBook(root->left, id, title, author, department);
    else if (id > root->id)
        root->right = insertBook(root->right, id, title, author, department);
    else
        cout << "Book ID already exists.\n";
    return root;
}

Book* searchBook(Book* root, int id) {
    if (root == nullptr || root->id == id)
        return root;
    if (id < root->id)
        return searchBook(root->left, id);
    return searchBook(root->right, id);
}

Book* minimumNode(Book* root) {
    while (root != nullptr && root->left != nullptr)
        root = root->left;
    return root;
}

Book* deleteBook(Book* root, int id) {
    if (root == nullptr) return nullptr;
    if (id < root->id)
        root->left = deleteBook(root->left, id);
    else if (id > root->id)
        root->right = deleteBook(root->right, id);
    else {
        if (root->left == nullptr) {
            Book* temp = root->right;
            delete root;
            return temp;
        }
        if (root->right == nullptr) {
            Book* temp = root->left;
            delete root;
            return temp;
        }
        Book* temp = minimumNode(root->right);
        root->id = temp->id;
        root->title = temp->title;
        root->author = temp->author;
        root->department = temp->department;
        root->right = deleteBook(root->right, temp->id);
    }
    return root;
}

void inorder(Book* root) {
    if (root == nullptr) return;
    inorder(root->left);
    cout << root->id << " | " << root->title << " | "
         << root->author << " | " << root->department << '\n';
    inorder(root->right);
}

void preorder(Book* root) {
    if (root == nullptr) return;
    cout << root->id << " " << root->title << '\n';
    preorder(root->left);
    preorder(root->right);
}

void postorder(Book* root) {
    if (root == nullptr) return;
    postorder(root->left);
    postorder(root->right);
    cout << root->id << " " << root->title << '\n';
}

int main() {
    Book* root = nullptr;
    int choice, id;
    string title, author, department;

    do {
        cout << "\n1. Add book  2. Search book  3. Delete book\n";
        cout << "4. Display books by ID  5. Preorder  6. Postorder  0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Book ID: ";
            cin >> id;
            cin.ignore();
            cout << "Title: ";
            getline(cin, title);
            cout << "Author: ";
            getline(cin, author);
            cout << "Department/category: ";
            getline(cin, department);
            root = insertBook(root, id, title, author, department);
        } else if (choice == 2) {
            cout << "Enter Book ID: ";
            cin >> id;
            Book* found = searchBook(root, id);
            if (found)
                cout << found->id << " | " << found->title << " | "
                     << found->author << " | " << found->department << '\n';
            else
                cout << "Book not found.\n";
        } else if (choice == 3) {
            cout << "Enter Book ID to delete: ";
            cin >> id;
            if (searchBook(root, id)) {
                root = deleteBook(root, id);
                cout << "Book deleted.\n";
            } else {
                cout << "Book not found.\n";
            }
        } else if (choice == 4) {
            cout << "ID | Title | Author | Category\n";
            inorder(root);
        } else if (choice == 5) {
            preorder(root);
        } else if (choice == 6) {
            postorder(root);
        }
    } while (choice != 0);

    return 0;
}

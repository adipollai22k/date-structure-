
#include <iostream>
#include <vector>
#include <string>
#include <queue>
using namespace std;

struct FileNode {
    string name;
    FileNode *left, *right;

    FileNode(string n) : name(n), left(nullptr), right(nullptr) {}
};

struct Folder {
    string name;
    vector<Folder*> children;
    FileNode* files;

    Folder(string n) : name(n), files(nullptr) {}
};

FileNode* insertFile(FileNode* root, string name) {
    if (!root)
        return new FileNode(name);

    if (name < root->name)
        root->left = insertFile(root->left, name);
    else if (name > root->name)
        root->right = insertFile(root->right, name);

    return root;
}

bool searchFile(FileNode* root, string name) {
    if (!root)
        return false;

    if (root->name == name)
        return true;

    return name < root->name
        ? searchFile(root->left, name)
        : searchFile(root->right, name);
}

void fileInorder(FileNode* root) {
    if (!root)
        return;

    fileInorder(root->left);
    cout << root->name << "  ";
    fileInorder(root->right);
}

void showFolders(Folder* folder, int depth = 0) {
    for (int i = 0; i < depth; i++)
        cout << "  ";

    cout << "[" << folder->name << "]\n";

    for (Folder* child : folder->children)
        showFolders(child, depth + 1);
}

int main() {
    Folder* root = new Folder("Root");

    priority_queue<pair<int, string>> tasks;

    int choice, priority;
    string folderName, fileName;

    do {
        cout << "\n1. Create folder  2. Add file to root  3. Search file";
        cout << "\n4. Display directory tree  5. Display root files";
        cout << "\n6. Add urgent task  7. Process highest-priority task";
        cout << "\n0. Exit\nChoice: ";

        cin >> choice;

        if (choice == 1) {
            cout << "New folder name: ";
            cin >> folderName;

            root->children.push_back(new Folder(folderName));
        }

        else if (choice == 2) {
            cout << "File name: ";
            cin >> fileName;

            root->files = insertFile(root->files, fileName);
        }

        else if (choice == 3) {
            cout << "File name: ";
            cin >> fileName;

            cout << (searchFile(root->files, fileName)
                ? "File found.\n"
                : "File not found.\n");
        }

        else if (choice == 4) {
            showFolders(root);
        }

        else if (choice == 5) {
            fileInorder(root->files);
            cout << '\n';
        }

        else if (choice == 6) {
            cout << "Task description: ";
            cin >> fileName;

            cout << "Priority (higher number = more urgent): ";
            cin >> priority;

            tasks.push({priority, fileName});
        }

        else if (choice == 7) {
            if (tasks.empty()) {
                cout << "No pending tasks.\n";
            }
            else {
                cout << "Processing: "
                     << tasks.top().second << '\n';

                tasks.pop();
            }
        }

    } while (choice != 0);

    return 0;
}

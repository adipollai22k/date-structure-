
#include <iostream>
#include <string>
#include <queue>
using namespace std;

struct Candidate {
    int id, score;
    string name, role;
    Candidate *left, *right;
};

Candidate* insertCandidate(Candidate* root, int id, string name,
                           string role, int score) {
    if (!root)
        return new Candidate{id, score, name, role, nullptr, nullptr};

    if (id < root->id)
        root->left = insertCandidate(root->left, id, name, role, score);
    else if (id > root->id)
        root->right = insertCandidate(root->right, id, name, role, score);
    else
        cout << "Candidate ID already exists.\n";

    return root;
}

Candidate* searchCandidate(Candidate* root, int id) {
    if (!root || root->id == id)
        return root;

    if (id < root->id)
        return searchCandidate(root->left, id);

    return searchCandidate(root->right, id);
}

void preorder(Candidate* r) {
    if (!r)
        return;

    cout << r->id << " " << r->name << " " << r->score << '\n';

    preorder(r->left);
    preorder(r->right);
}

void inorder(Candidate* r) {
    if (!r)
        return;

    inorder(r->left);

    cout << r->id << " " << r->name << " " << r->role
         << " Score: " << r->score << '\n';

    inorder(r->right);
}

void postorder(Candidate* r) {
    if (!r)
        return;

    postorder(r->left);
    postorder(r->right);

    cout << r->id << " " << r->name << '\n';
}

int main() {
    Candidate* root = nullptr;

    priority_queue<pair<int, string>> ranking;

    int choice, id, score;
    string name, role;

    do {
        cout << "\n1. Add candidate  2. Search candidate";
        cout << "\n3. Preorder  4. Inorder  5. Postorder";
        cout << "\n6. Add candidate to ranking heap  7. Show top-ranked";
        cout << "\n0. Exit\nChoice: ";

        cin >> choice;

        if (choice == 1) {
            cout << "ID, name, role and skill score: ";
            cin >> id >> name >> role >> score;

            root = insertCandidate(root, id, name, role, score);
        }

        else if (choice == 2) {
            cout << "Candidate ID: ";
            cin >> id;

            Candidate* c = searchCandidate(root, id);

            if (c)
                cout << c->id << " " << c->name << " "
                     << c->role << " " << c->score << '\n';
            else
                cout << "Candidate not found.\n";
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
            cout << "Candidate name and score: ";
            cin >> name >> score;

            ranking.push({score, name});
        }

        else if (choice == 7) {
            if (ranking.empty()) {
                cout << "Ranking heap is empty.\n";
            }
            else {
                cout << "Top candidate: "
                     << ranking.top().second
                     << " Score: " << ranking.top().first << '\n';
            }
        }

    } while (choice != 0);

    return 0;
}


#include <iostream>
#include <queue>
#include <stack>
#include <string>
using namespace std;

struct Customer {
    int token;
    string name;
};

struct PriorityCustomer {
    int priority;
    Customer customer;

    bool operator<(const PriorityCustomer& other) const {
        return priority < other.priority;
    }
};

int main() {
    queue<Customer> normalQueue;
    priority_queue<PriorityCustomer> priorityQueue;
    stack<Customer> servedHistory;

    int choice, nextToken = 101;

    do {
        cout << "\n1. Issue normal token  2. Issue priority token";
        cout << "\n3. Serve next customer  4. Show served history";
        cout << "\n5. Show waiting count  0. Exit\nChoice: ";

        cin >> choice;

        if (choice == 1 || choice == 2) {
            Customer c;
            c.token = nextToken++;

            cout << "Customer name: ";
            cin >> c.name;

            if (choice == 1)
                normalQueue.push(c);
            else
                priorityQueue.push({1, c});

            cout << "Token issued: " << c.token << '\n';
        }

        else if (choice == 3) {
            Customer c;

            if (!priorityQueue.empty()) {
                c = priorityQueue.top().customer;
                priorityQueue.pop();
            }
            else if (!normalQueue.empty()) {
                c = normalQueue.front();
                normalQueue.pop();
            }
            else {
                cout << "No customers waiting.\n";
                continue;
            }

            cout << "Serving token " << c.token
                 << " - " << c.name << '\n';

            servedHistory.push(c);
        }

        else if (choice == 4) {
            if (servedHistory.empty()) {
                cout << "No service history.\n";
            }
            else {
                stack<Customer> copy = servedHistory;

                while (!copy.empty()) {
                    Customer c = copy.top();
                    copy.pop();

                    cout << c.token << " - "
                         << c.name << '\n';
                }
            }
        }

        else if (choice == 5) {
            cout << "Normal queue: " << normalQueue.size()
                 << ", Priority queue: "
                 << priorityQueue.size() << '\n';
        }

    } while (choice != 0);

    return 0;
}
